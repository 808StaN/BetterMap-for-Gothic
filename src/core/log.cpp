#include "core/log.hpp"

#include <Windows.h>
#include <cstdio>
#include <cwchar>

bool system_path(wchar_t* out, unsigned capacity, const wchar_t* name) noexcept {
    const auto length = GetModuleFileNameW(nullptr, out, capacity);
    if (!length || length >= capacity) return false;
    auto* slash = std::wcsrchr(out, L'\\');
    if (!slash) return false;
    auto* filename = slash + 1;
    return wcscpy_s(filename, capacity - (filename - out), name) == 0;
}

void log_line(const char* line) noexcept {
    SYSTEMTIME time{};
    GetLocalTime(&time);
    char record[1536];
    const int count = std::snprintf(record, sizeof(record),
        "%04u-%02u-%02u %02u:%02u:%02u [%lu] GothicMinimap: %.1400s\r\n",
        time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond,
        GetCurrentProcessId(), line);
    if (count < 0 || count >= sizeof(record)) return;
#ifndef GOTHIC_MINIMAP_UNION_LOOP
    OutputDebugStringA(record);
#endif

    wchar_t path[32768];
#if defined(GOTHIC_MINIMAP_UNION_HUD)
    if (!system_path(path, ARRAYSIZE(path), L"GothicMinimapUnionHud.log")) return;
#elif defined(GOTHIC_MINIMAP_UNION_PAIR)
    if (!system_path(path, ARRAYSIZE(path), L"GothicMinimapUnionPair.log")) return;
#elif defined(GOTHIC_MINIMAP_UNION_BMP)
    if (!system_path(path, ARRAYSIZE(path), L"GothicMinimapUnionBmp.log")) return;
#elif defined(GOTHIC_MINIMAP_UNION_BSP)
    if (!system_path(path, ARRAYSIZE(path), L"GothicMinimapUnionBsp.log")) return;
#elif defined(GOTHIC_MINIMAP_UNION_LOOP)
    if (!system_path(path, ARRAYSIZE(path), L"GothicMinimapUnionLoop.log")) return;
#elif defined(GOTHIC_MINIMAP_DIAG)
    if (!system_path(path, ARRAYSIZE(path), L"GothicMinimapDiag.log")) return;
#else
    if (!system_path(path, ARRAYSIZE(path), L"GothicMinimap.log")) return;
#endif
    const auto file = CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
        nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return;
    DWORD written;
    WriteFile(file, record, static_cast<DWORD>(count), &written, nullptr);
    CloseHandle(file);
}
