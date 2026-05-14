#pragma once
#include <windows.h>
#include <shlobj.h>
#include <string>
#include <vector>
#include "AdbHelper.h"

class ShellExt : public IContextMenu3, public IShellExtInit {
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

    // IContextMenu2
    STDMETHODIMP HandleMenuMsg(UINT uMsg, WPARAM wParam, LPARAM lParam);

    // IContextMenu3
    STDMETHODIMP HandleMenuMsg2(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT* plResult);

private:
    LONG m_refCount;
    std::wstring m_apkPath;
    std::vector<AdbDevice> m_devices;
    UINT m_firstCmdId;
    HMENU m_subMenu;
    HANDLE m_queryThread;
    CRITICAL_SECTION m_cs;
    volatile bool m_queryComplete;

    void InstallApkAsync(const std::wstring& deviceSerial, const std::wstring& deviceName);
    void StartDeviceQuery();
    void PopulateDeviceMenu();
    static DWORD WINAPI QueryDevicesThread(LPVOID param);
};
