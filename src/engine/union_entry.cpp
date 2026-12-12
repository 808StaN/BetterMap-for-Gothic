#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"

namespace Gothic_I_Classic { bool register_better_map(); }
namespace Gothic_II_Addon { bool register_better_map(); }

namespace {
const char* register_application() {
#if defined(GOTHIC_MINIMAP_UNION_BSP) || defined(GOTHIC_MINIMAP_UNION_BMP)
    const auto* base = reinterpret_cast<const BYTE*>(GetModuleHandleW(nullptr));
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    const auto* pe = reinterpret_cast<const IMAGE_NT_HEADERS32*>(base + dos->e_lfanew);
    if (reinterpret_cast<ULONG_PTR>(base) != pe->OptionalHeader.ImageBase)
        return "union-loop: registration skipped; executable relocated";
#endif
    switch (GetGameVersion()) {
#ifdef __G1
    case Engine_G1:
        return Gothic_I_Classic::register_better_map() ? "union-loop: registered G1" : "union-loop: G1 registration failed";
#endif
#ifdef __G2A
    case Engine_G2A:
        return Gothic_II_Addon::register_better_map() ? "union-loop: registered G2A" : "union-loop: G2A registration failed";
#endif
    default:
        return "union-loop: registration skipped; unsupported engine";
    }
}

// Union registers its application during DLL CRT initialization, before DllMain.
const char* const registration = register_application();
}

BOOL WINAPI DllMain(HMODULE, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) log_line(registration);
    return TRUE;
}
