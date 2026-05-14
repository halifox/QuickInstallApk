#pragma once
#include <windows.h>
#include <shlobj.h>
#include <string>
#include <vector>
#include "AdbHelper.h"

class ShellExt : public IContextMenu, public IShellExtInit {
public:
    ShellExt();
    virtual ~ShellExt() noexcept;

    // IUnknown
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv);
    STDMETHODIMP_(ULONG) AddRef();
    STDMETHODIMP_(ULONG) Release();

    // IShellExtInit
    STDMETHODIMP Initialize(LPCITEMIDLIST pidlFolder, IDataObject* pDataObj, HKEY hkeyProgID);

    // IContextMenu
    STDMETHODIMP QueryContextMenu(HMENU hmenu, UINT indexMenu, UINT idCmdFirst, UINT idCmdLast, UINT uFlags);
    STDMETHODIMP InvokeCommand(LPCMINVOKECOMMANDINFO pici);
    STDMETHODIMP GetCommandString(UINT_PTR idCmd, UINT uType, UINT* pReserved, CHAR* pszName, UINT cchMax);

private:
    LONG m_refCount;
    std::wstring m_apkPath;
    std::vector<AdbDevice> m_devices;
    UINT m_firstCmdId;

    void InstallApkAsync(const std::wstring& deviceSerial, const std::wstring& deviceName);
};
