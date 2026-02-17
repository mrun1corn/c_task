#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>

using RtlGetVersionPtr = LONG(WINAPI*)(PRTL_OSVERSIONINFOW);

// Convert WinAPI architecture constant to readable text.
static std::wstring architecture_to_string(WORD arch) {
    switch (arch) {
        case PROCESSOR_ARCHITECTURE_AMD64:
            return L"x64";
        case PROCESSOR_ARCHITECTURE_INTEL:
            return L"x86";
        case PROCESSOR_ARCHITECTURE_ARM64:
            return L"ARM64";
        default:
            return L"Unknown";
    }
}

int wmain() {
    // Resolve RtlGetVersion dynamically for reliable Windows version data.
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    if (!ntdll) {
        std::wcerr << L"Error: unable to load ntdll.dll\n";
        return 1;
    }

    auto rtl_get_version = reinterpret_cast<RtlGetVersionPtr>(GetProcAddress(ntdll, "RtlGetVersion"));
    if (!rtl_get_version) {
        std::wcerr << L"Error: unable to resolve RtlGetVersion\n";
        return 1;
    }

    RTL_OSVERSIONINFOW version_info{};
    version_info.dwOSVersionInfoSize = sizeof(version_info);

    if (rtl_get_version(&version_info) != 0) {
        std::wcerr << L"Error: failed to query OS version\n";
        return 1;
    }

    // Query RAM statistics.
    MEMORYSTATUSEX mem{};
    mem.dwLength = sizeof(mem);
    if (!GlobalMemoryStatusEx(&mem)) {
        std::wcerr << L"Error: failed to read memory information\n";
        return 1;
    }

    // Query native CPU architecture.
    SYSTEM_INFO si{};
    GetNativeSystemInfo(&si);

    // Optional user and computer name fields.
    wchar_t user_name[256];
    DWORD user_name_size = 256;
    const bool has_user = GetUserNameW(user_name, &user_name_size) != 0;

    wchar_t computer_name[256];
    DWORD computer_name_size = 256;
    const bool has_machine = GetComputerNameW(computer_name, &computer_name_size) != 0;

    // Convert bytes to GB for display.
    const double total_gb = static_cast<double>(mem.ullTotalPhys) / (1024.0 * 1024.0 * 1024.0);
    const double avail_gb = static_cast<double>(mem.ullAvailPhys) / (1024.0 * 1024.0 * 1024.0);

    std::wcout << L"Operating System: Windows "
               << version_info.dwMajorVersion << L"."
               << version_info.dwMinorVersion << L" (Build "
               << version_info.dwBuildNumber << L")\n";
    std::wcout << L"Total Physical Memory: " << total_gb << L" GB\n";
    std::wcout << L"Available Memory: " << avail_gb << L" GB\n";
    std::wcout << L"CPU Architecture: " << architecture_to_string(si.wProcessorArchitecture) << L"\n";

    if (has_user) {
        std::wcout << L"Current User: " << user_name;
    }
    if (has_machine) {
        std::wcout << L"Machine Name: " << computer_name << L"\n";
    }

    return 0;
}

#else
int main() {
    std::cout << "This task is Windows-specific and requires WinAPI (windows.h).\n";
    std::cout << "Please compile and run this file on Windows.\n";
    return 0;
}
#endif
