#include <Windows.h>
#include <detours.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/bsp_capture.hpp"
#include "engine/hud.hpp"

namespace Gothic_II_Addon {
namespace {

using GameCall = void (__thiscall*)(oCGame*);
GameCall game_init{}, game_render{}, game_done{};
void (__thiscall* end_frame)(zCRnd_D3D*) = nullptr;
void (__thiscall* load_new)(oCGame*, int, const zSTRING&) = nullptr;
void (__thiscall* load_save)(oCGame*, int, int) = nullptr;
void (__thiscall* change_level)(oCGame*, const zSTRING&, const zSTRING&) = nullptr;
bool hooks_installed{};
bool hud_enabled = true;
oCGame* rendering_game{};

void __fastcall on_init(oCGame* self, void*) {
    game_init(self);
    log_line("v" GOTHIC_MINIMAP_VERSION " active: G2A oCGame::Init returned");
    hud_enabled = !zoptions || !zoptions->Parm(zSTRING("NoGothicMinimapHud"));
    set_flat_minimap(zoptions && zoptions->Parm(zSTRING("GothicMinimapFlat")));
    if (!hud_enabled) log_line("HUD disabled on the command line; BSP diagnostics remain active");
}

void __fastcall on_render(oCGame* self, void*) {
    struct RenderScope {
        oCGame* previous = rendering_game;
        explicit RenderScope(oCGame* game) { rendering_game = game; }
        ~RenderScope() { rendering_game = previous; }
    };
    {
        RenderScope scope(self);
        game_render(self);
    }
    if (self == ogame) capture_minimap_frame(*self);
}

void __fastcall on_end_frame(zCRnd_D3D* self, void*) {
    if (hud_enabled && rendering_game && rendering_game == ogame && !minimap_is_loading())
        draw_minimap_hud(*rendering_game, *self);
    end_frame(self);
}

void __fastcall on_done(oCGame* self, void*) {
    if (self == ogame) {
        reset_minimap_capture();
        release_minimap_hud();
    }
    game_done(self);
}

struct LoadScope {
    LoadScope() { begin_minimap_load(); }
    ~LoadScope() { end_minimap_load(); }
};

void __fastcall on_load_new(oCGame* self, void*, int slot, const zSTRING& level) {
    LoadScope load;
    load_new(self, slot, level);
}

void __fastcall on_load_save(oCGame* self, void*, int slot, int globals) {
    LoadScope load;
    load_save(self, slot, globals);
}

void __fastcall on_change_level(oCGame* self, void*, const zSTRING& level, const zSTRING& start) {
    LoadScope load;
    change_level(self, level, start);
}

bool configure_hooks(bool install) noexcept {
    if (DetourTransactionBegin() != NO_ERROR) return false;
    auto status = DetourUpdateThread(GetCurrentThread());
    const auto set_hook = [&](auto& original, auto replacement) {
        if (status != NO_ERROR) return;
        auto* target = reinterpret_cast<void**>(&original);
        auto* hook = reinterpret_cast<void*>(replacement);
        status = install ? DetourAttach(target, hook) : DetourDetach(target, hook);
    };
    set_hook(game_init, &on_init);
    set_hook(game_render, &on_render);
    set_hook(game_done, &on_done);
    set_hook(end_frame, &on_end_frame);
    set_hook(load_new, &on_load_new);
    set_hook(load_save, &on_load_save);
    set_hook(change_level, &on_change_level);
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

        game_init = reinterpret_cast<GameCall>(SIGNATURE_OF(&oCGame::Init));
        game_render = reinterpret_cast<GameCall>(SIGNATURE_OF(&oCGame::Render));
        game_done = reinterpret_cast<GameCall>(SIGNATURE_OF(&oCGame::Done));
        end_frame = reinterpret_cast<decltype(end_frame)>(SIGNATURE_OF(&zCRnd_D3D::EndFrame));
        load_new = reinterpret_cast<decltype(load_new)>(SIGNATURE_OF(&oCGame::LoadGame));
        load_save = reinterpret_cast<decltype(load_save)>(SIGNATURE_OF(&oCGame::LoadSavegame));
        change_level = reinterpret_cast<decltype(change_level)>(SIGNATURE_OF(&oCGame::ChangeLevel));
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
