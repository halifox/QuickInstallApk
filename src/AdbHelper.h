#pragma once
#include <windows.h>
#include <string>
#include <vector>

struct AdbDevice {
    std::wstring serial;
    std::wstring model;
    std::wstring name;
};

std::vector<AdbDevice> GetConnectedDevices();
bool InstallApk(const std::wstring& deviceSerial, const std::wstring& apkPath);
