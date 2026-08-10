#pragma once
#include <Windows.h>
#include <WinInet.h>
#include <string>
#include <vector>
#include <stdexcept>

// Ensure the WinINet library is linked automatically by the linker
#pragma comment(lib, "wininet.lib")

inline std::vector<unsigned char> downloadFile(const std::wstring& url) {
    std::vector<unsigned char> data;

    // 1. Initialize the Internet session
    HINTERNET hInternet = InternetOpenW(
        L"Mozilla/5.0 (Windows NT 10.0; Win64; x64)", // User-Agent
        INTERNET_OPEN_TYPE_DIRECT,
        NULL,
        NULL,
        0
    );

    if (!hInternet) {
        throw std::runtime_error("InternetOpenW failed: " + std::to_string(GetLastError()));
    }

    // 2. Open the URL handle
    // INTERNET_FLAG_HYPERLINK forces a reload instead of pulling from local cache
    HINTERNET hUrl = InternetOpenUrlW(
        hInternet,
        url.c_str(),
        NULL,
        0,
        INTERNET_FLAG_HYPERLINK | INTERNET_FLAG_RESYNCHRONIZE,
        0
    );

    if (!hUrl) {
        InternetCloseHandle(hInternet);
        throw std::runtime_error("InternetOpenUrlW failed: " + std::to_string(GetLastError()));
    }

    // 3. Read the file stream into the buffer
    BYTE buffer[4096];
    DWORD bytesRead = 0;

    while (InternetReadFile(hUrl, buffer, sizeof(buffer), &bytesRead) && bytesRead > 0) {
        data.insert(data.end(), buffer, buffer + bytesRead);
    }

    // 4. Clean up handles
    InternetCloseHandle(hUrl);
    InternetCloseHandle(hInternet);

    if (data.empty()) {
        throw std::runtime_error("Downloaded payload is empty or connection failed.");
    }

    return data;
}
