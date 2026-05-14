#include "ShellExt.h"
#include "Guid.h"
#include <shlwapi.h>
#include <strsafe.h>

#pragma comment(lib, "shlwapi.lib")

ShellExt::ShellExt() : m_refCount(1), m_firstCmdId(0) {
}

ShellExt::~ShellExt() noexcept {
}

STDMETHODIMP ShellExt::QueryInterface(REFIID riid, void** ppv) {
    if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IContextMenu))
        *ppv = static_cast<IContextMenu*>(this);
    else if (IsEqualIID(riid, IID_IShellExtInit))
        *ppv = static_cast<IShellExtInit*>(this);
    else {
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    AddRef();
    return S_OK;
}

STDMETHODIMP_(ULONG) ShellExt::AddRef() {
    return InterlockedIncrement(&m_refCount);
}

STDMETHODIMP_(ULONG) ShellExt::Release() {
    LONG refCount = InterlockedDecrement(&m_refCount);
    if (refCount == 0) delete this;
    return refCount;
}

STDMETHODIMP ShellExt::Initialize(LPCITEMIDLIST pidlFolder, IDataObject* pDataObj, HKEY hkeyProgID) {
    if (!pDataObj) return E_INVALIDARG;

    FORMATETC fmt = { CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL };
    STGMEDIUM stg = { TYMED_HGLOBAL };
    if (FAILED(pDataObj->GetData(&fmt, &stg))) return E_INVALIDARG;

    HDROP hDrop = (HDROP)GlobalLock(stg.hGlobal);
    if (hDrop && DragQueryFileW(hDrop, 0xFFFFFFFF, nullptr, 0) == 1) {
        wchar_t path[MAX_PATH];
        if (DragQueryFileW(hDrop, 0, path, MAX_PATH))
            m_apkPath = path;
        GlobalUnlock(stg.hGlobal);
    }
    ReleaseStgMedium(&stg);

    return m_apkPath.empty() ? E_FAIL : S_OK;
}

STDMETHODIMP ShellExt::QueryContextMenu(HMENU hmenu, UINT indexMenu, UINT idCmdFirst, UINT idCmdLast, UINT uFlags) {
    if (uFlags & CMF_DEFAULTONLY) return MAKE_HRESULT(SEVERITY_SUCCESS, 0, 0);

    m_firstCmdId = idCmdFirst;
    m_devices = GetConnectedDevices();

    HMENU sub = CreatePopupMenu();
    if (m_devices.empty()) {
        InsertMenuW(sub, 0, MF_STRING | MF_GRAYED, idCmdFirst, L"No device connected");
    } else {
        for (size_t i = 0; i < m_devices.size(); i++) {
            std::wstring txt = m_devices[i].name;
            if (!m_devices[i].model.empty() && m_devices[i].model != m_devices[i].name)
                txt += L" (" + m_devices[i].model + L")";
            InsertMenuW(sub, i, MF_STRING, idCmdFirst + i, txt.c_str());
        }
    }

    MENUITEMINFOW mii = { sizeof(mii) };
    mii.fMask = MIIM_SUBMENU | MIIM_STRING | MIIM_ID;
    mii.wID = idCmdFirst + m_devices.size();
    mii.hSubMenu = sub;
    mii.dwTypeData = (LPWSTR)L"Install to Android device";
    InsertMenuItemW(hmenu, indexMenu, TRUE, &mii);

    return MAKE_HRESULT(SEVERITY_SUCCESS, 0, m_devices.size() + 1);
}

namespace {
    DWORD WINAPI InstallThread(LPVOID param) {
        auto* p = (std::pair<std::wstring, std::wstring>*)param;
        InstallApk(p->first, p->second);
        delete p;
        return 0;
    }
}

void ShellExt::InstallApkAsync(const std::wstring& deviceSerial, const std::wstring& deviceName) {
    auto* p = new std::pair<std::wstring, std::wstring>(deviceSerial, m_apkPath);
    HANDLE hThread = CreateThread(nullptr, 0, InstallThread, p, 0, nullptr);
    if (hThread) {
        CloseHandle(hThread);
    } else {
        delete p;
    }
}

STDMETHODIMP ShellExt::InvokeCommand(LPCMINVOKECOMMANDINFO pici) {
    if (HIWORD(pici->lpVerb)) return E_INVALIDARG;

    UINT id = LOWORD(pici->lpVerb);
    if (id >= m_devices.size()) return m_devices.empty() ? S_OK : E_INVALIDARG;

    InstallApkAsync(m_devices[id].serial, m_devices[id].name);
    return S_OK;
}

STDMETHODIMP ShellExt::GetCommandString(UINT_PTR idCmd, UINT uType, UINT* pReserved, CHAR* pszName, UINT cchMax) {
    if (idCmd >= m_devices.size()) return E_INVALIDARG;

    if (uType == GCS_VERBW) {
        StringCchPrintfW((LPWSTR)pszName, cchMax, L"install_%s", m_devices[idCmd].serial.c_str());
    } else if (uType == GCS_HELPTEXTW) {
        StringCchPrintfW((LPWSTR)pszName, cchMax, L"Install APK to %s", m_devices[idCmd].name.c_str());
    } else {
        return E_INVALIDARG;
    }
    return S_OK;
}
