#include "Registry.h"
#include "Guid.h"
#include <shlobj_core.h>
#include <shlwapi.h>
#include <strsafe.h>

#pragma comment(lib, "shlwapi.lib")

static HRESULT SetRegKey(HKEY root, const wchar_t* subKey, const wchar_t* name, const wchar_t* data) {
    HKEY hKey;
    LONG r = RegCreateKeyExW(root, subKey, 0, nullptr, REG_OPTION_NON_VOLATILE, KEY_WRITE, nullptr, &hKey, nullptr);
    if (r != ERROR_SUCCESS) return HRESULT_FROM_WIN32(r);

    r = RegSetValueExW(hKey, name, 0, REG_SZ, (const BYTE*)data, (wcslen(data) + 1) * sizeof(wchar_t));
    RegCloseKey(hKey);
    return HRESULT_FROM_WIN32(r);
}

HRESULT RegisterServer(const wchar_t* dllPath) {
    constexpr size_t KEY_SIZE = 256;
    wchar_t clsid[KEY_SIZE], inproc[KEY_SIZE];

    if (FAILED(StringCchPrintfW(clsid, KEY_SIZE, L"CLSID\\%s", CLSID_STRING)))
        return E_FAIL;
    if (FAILED(StringCchPrintfW(inproc, KEY_SIZE, L"%s\\InprocServer32", clsid)))
        return E_FAIL;

    HRESULT hr = SetRegKey(HKEY_CLASSES_ROOT, clsid, nullptr, L"QuickInstallApk Shell Extension");
    if (FAILED(hr)) return hr;

    hr = SetRegKey(HKEY_CLASSES_ROOT, inproc, nullptr, dllPath);
    if (FAILED(hr)) return hr;

    hr = SetRegKey(HKEY_CLASSES_ROOT, inproc, L"ThreadingModel", L"Apartment");
    if (FAILED(hr)) return hr;

    hr = SetRegKey(HKEY_CLASSES_ROOT, L".apk\\shellex\\ContextMenuHandlers\\QuickInstallApk", nullptr, CLSID_STRING);
    if (FAILED(hr)) return hr;

    wchar_t progId[KEY_SIZE] = {0};
    DWORD size = sizeof(progId);
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CLASSES_ROOT, L".apk", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        RegQueryValueExW(hKey, nullptr, nullptr, nullptr, (LPBYTE)progId, &size);
        RegCloseKey(hKey);
        if (progId[0]) {
            constexpr size_t FULL_KEY_SIZE = 512;
            wchar_t key[FULL_KEY_SIZE];
            if (SUCCEEDED(StringCchPrintfW(key, FULL_KEY_SIZE, L"%s\\shellex\\ContextMenuHandlers\\QuickInstallApk", progId))) {
                SetRegKey(HKEY_CLASSES_ROOT, key, nullptr, CLSID_STRING);
            }
        }
    }

    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, nullptr, nullptr);
    return S_OK;
}

HRESULT UnregisterServer() {
    SHDeleteKeyW(HKEY_CLASSES_ROOT, L".apk\\shellex\\ContextMenuHandlers\\QuickInstallApk");

    constexpr size_t PROGID_SIZE = 256;
    wchar_t progId[PROGID_SIZE] = {0};
    DWORD size = sizeof(progId);
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CLASSES_ROOT, L".apk", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        RegQueryValueExW(hKey, nullptr, nullptr, nullptr, (LPBYTE)progId, &size);
        RegCloseKey(hKey);
        if (progId[0]) {
            constexpr size_t KEY_SIZE = 512;
            wchar_t key[KEY_SIZE];
            if (SUCCEEDED(StringCchPrintfW(key, KEY_SIZE, L"%s\\shellex\\ContextMenuHandlers\\QuickInstallApk", progId))) {
                SHDeleteKeyW(HKEY_CLASSES_ROOT, key);
            }
        }
    }

    constexpr size_t CLSID_SIZE = 256;
    wchar_t clsid[CLSID_SIZE];
    if (SUCCEEDED(StringCchPrintfW(clsid, CLSID_SIZE, L"CLSID\\%s", CLSID_STRING))) {
        SHDeleteKeyW(HKEY_CLASSES_ROOT, clsid);
    }

    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, nullptr, nullptr);
    return S_OK;
}
