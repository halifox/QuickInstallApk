#pragma once
#include <windows.h>

HRESULT RegisterServer(const wchar_t* dllPath);
HRESULT UnregisterServer();
