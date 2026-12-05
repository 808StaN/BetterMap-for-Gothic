#include <Windows.h>
#include <detours.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"

namespace Gothic_II_Addon {
namespace {

using Init = void (__thiscall*)(oCGame*);
Init game_init{};
bool hooks_installed{};

void __fastcall on_init(oCGame* self, void*) {
    game_init(self);
    log_line("v" GOTHIC_MINIMAP_VERSION " active: G2A oCGame::Init returned");
}

bool configure_hooks(bool install) noexcept {
    if (DetourTransactionBegin() != NO_ERROR) return false;
    auto status = DetourUpdateThread(GetCurrentThread());
    if (status == NO_ERROR) {
        auto* target = reinterpret_cast<void**>(&game_init);
        auto* hook = reinterpret_cast<void*>(&on_init);
        status = install ? DetourAttach(target, hook) : DetourDetach(target, hook);
    }
    if (status == NO_ERROR) return DetourTransactionCommit() == NO_ERROR;
    DetourTransactionAbort();
    return false;
}

} // namespace
} // namespace Gothic_II_Addon

BOOL WINAPI DllMain(HMODULE, DWORD reason, LPVOID reserved) {
    using namespace Gothic_II_Addon;
    if (reason == DLL_PROCESS_ATTACH) {
        if (GetGameVersion() != Engine_G2A) return FALSE;
        const auto* base = reinterpret_cast<const BYTE*>(GetModuleHandleW(nullptr));
        const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
        const auto* pe = reinterpret_cast<const IMAGE_NT_HEADERS32*>(base + dos->e_lfanew);
        if (reinterpret_cast<ULONG_PTR>(base) != pe->OptionalHeader.ImageBase) return FALSE;

        game_init = reinterpret_cast<Init>(SIGNATURE_OF(&oCGame::Init));
        hooks_installed = configure_hooks(true);
        if (!hooks_installed) {
            OutputDebugStringA("GothicMinimap: could not install G2A hooks\n");
            return FALSE;
        }
    } else if (reason == DLL_PROCESS_DETACH && !reserved && hooks_installed) {
        configure_hooks(false);
    }
    return TRUE;
}
