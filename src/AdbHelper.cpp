#include "AdbHelper.h"
#include <sstream>
#include <strsafe.h>

namespace {
    constexpr DWORD CMD_BUFFER_SIZE = 4096;
    constexpr DWORD READ_BUFFER_SIZE = 4096;
    constexpr DWORD PROCESS_TIMEOUT_MS = 5000;

    std::wstring ExecCmd(const wchar_t* cmd) {
        SECURITY_ATTRIBUTES sa = { sizeof(sa), nullptr, TRUE };
        HANDLE hRead = nullptr, hWrite = nullptr;
        if (!CreatePipe(&hRead, &hWrite, &sa, 0)) return L"";

        STARTUPINFOW si = { sizeof(si) };
        si.dwFlags = STARTF_USESHOWWINDOW | STARTF_USESTDHANDLES;
        si.wShowWindow = SW_HIDE;
        si.hStdOutput = hWrite;
        si.hStdError = hWrite;

        PROCESS_INFORMATION pi = {};
        wchar_t cmdLine[CMD_BUFFER_SIZE];
        if (FAILED(StringCchCopyW(cmdLine, CMD_BUFFER_SIZE, cmd))) {
            CloseHandle(hRead);
            CloseHandle(hWrite);
            return L"";
        }

        if (!CreateProcessW(nullptr, cmdLine, nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
            CloseHandle(hRead);
            CloseHandle(hWrite);
            return L"";
        }

        CloseHandle(hWrite);

        std::string output;
        char buffer[READ_BUFFER_SIZE];
        DWORD bytesRead;
        while (ReadFile(hRead, buffer, sizeof(buffer) - 1, &bytesRead, nullptr) && bytesRead > 0) {
            buffer[bytesRead] = 0;
            output += buffer;
        }

        WaitForSingleObject(pi.hProcess, PROCESS_TIMEOUT_MS);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        CloseHandle(hRead);

        int wideSize = MultiByteToWideChar(CP_UTF8, 0, output.c_str(), -1, nullptr, 0);
        if (wideSize <= 0) return L"";

        std::wstring result(wideSize, 0);
        MultiByteToWideChar(CP_UTF8, 0, output.c_str(), -1, &result[0], wideSize);
        return result;
    }
}

std::vector<AdbDevice> GetConnectedDevices() {
    std::vector<AdbDevice> devices;
    std::wstring output = ExecCmd(L"adb.exe devices -l");
    std::wstringstream stream(output);
    std::wstring line;

    while (std::getline(stream, line)) {
        if (line.find(L"device") == std::wstring::npos || line.find(L"List of devices") != std::wstring::npos)
            continue;

        size_t spacePos = line.find(L' ');
        if (spacePos == std::wstring::npos) continue;

        AdbDevice device;
        device.serial = line.substr(0, spacePos);

        size_t modelPos = line.find(L"model:");
        if (modelPos != std::wstring::npos) {
            size_t start = modelPos + 6;
            size_t end = line.find(L' ', start);
            device.model = line.substr(start, end - start);
        }

        size_t devicePos = line.find(L"device:");
        if (devicePos != std::wstring::npos) {
            size_t start = devicePos + 7;
            size_t end = line.find(L' ', start);
            device.name = line.substr(start, end - start);
        }

        if (device.name.empty())
            device.name = device.model.empty() ? device.serial : device.model;

        devices.push_back(device);
    }

    return devices;
}

bool InstallApk(const std::wstring& serial, const std::wstring& apk) {
    constexpr size_t CMD_SIZE = 2048;
    wchar_t cmd[CMD_SIZE];
    if (FAILED(StringCchPrintfW(cmd, CMD_SIZE, L"adb.exe -s %s install -r \"%s\"", serial.c_str(), apk.c_str())))
        return false;
    return ExecCmd(cmd).find(L"Success") != std::wstring::npos;
}
