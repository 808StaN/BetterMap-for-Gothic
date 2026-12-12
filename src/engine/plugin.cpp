#include <Windows.h>
#include <detours.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/bsp_capture.hpp"
#include "engine/hud.hpp"

#include <cstdio>

namespace BETTERMAP_ENGINE_NAMESPACE {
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

enum Stage { AttachOnly, Loads, Render, EndFrame, Capture, Hud, EndFrameWithoutRender };
#ifdef GOTHIC_MINIMAP_DIAG
Stage stage = AttachOnly;
constexpr bool diagnostic = true;

void read_stage() noexcept {
    wchar_t path[32768];
    if (!system_path(path, ARRAYSIZE(path), L"GothicMinimapDiag.mode")) return;
    const auto file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        if (GetLastError() != ERROR_FILE_NOT_FOUND) log_line("diag: cannot open mode file; using mode 0");
        return;
    }
    char text[16];
    DWORD size{};
    const bool read = ReadFile(file, text, sizeof(text), &size, nullptr) != FALSE;
    CloseHandle(file);
    if (read && size > 0 && size < sizeof(text) && text[0] >= '0' && text[0] <= '6') {
        DWORD i = 1;
        while (i < size && (text[i] == '\r' || text[i] == '\n' || text[i] == ' ' || text[i] == '\t')) ++i;
        if (i == size) { stage = static_cast<Stage>(text[0] - '0'); return; }
    }
    log_line("diag: invalid mode file; using mode 0");
}
#else
constexpr Stage stage = Hud;
constexpr bool diagnostic = false;
#endif

bool captures_map() noexcept { return stage == Capture || stage == Hud; }

struct Trace {
    const char* after;
    Trace(const char* before, const char* after, bool enabled = true) : after(diagnostic && enabled ? after : nullptr) {
        if (this->after) log_line(before);
    }
    ~Trace() { if (after) log_line(after); }
};

bool first_call(bool& seen) noexcept {
    if (!diagnostic || seen) return false;
    seen = true;
    return true;
}

void __fastcall on_init(oCGame* self, void*) {
    Trace trace("Init: before original", "Init: completed");
    game_init(self);
    log_line("v" GOTHIC_MINIMAP_VERSION " active: G2A oCGame::Init returned");
    hud_enabled = !zoptions || !zoptions->Parm(zSTRING("NoGothicMinimapHud"));
    set_flat_minimap(zoptions && zoptions->Parm(zSTRING("GothicMinimapFlat")));
    if (!hud_enabled) log_line("HUD disabled on the command line; BSP diagnostics remain active");
}

void __fastcall on_render(oCGame* self, void*) {
    static bool seen_render{}, seen_capture{};
    struct RenderScope {
        oCGame* previous = rendering_game;
        explicit RenderScope(oCGame* game) { rendering_game = game; }
        ~RenderScope() { rendering_game = previous; }
    };
    {
        RenderScope scope(self);
        Trace trace("Render: before original", "Render: after original", first_call(seen_render));
        game_render(self);
    }
    if (captures_map() && self == ogame) {
        Trace trace("Capture: before", "Capture: after", first_call(seen_capture));
        capture_minimap_frame(*self);
    }
}

void __fastcall on_end_frame(zCRnd_D3D* self, void*) {
    static bool seen_end{}, seen_hud{};
    if (stage == Hud && hud_enabled && rendering_game && rendering_game == ogame && !minimap_is_loading()) {
        Trace trace("HUD: before first draw check", "HUD: after first draw check", first_call(seen_hud));
        draw_minimap_hud(*rendering_game, *self);
    }
    Trace trace("EndFrame: before original", "EndFrame: after original", first_call(seen_end));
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
    LoadScope() { if (captures_map()) begin_minimap_load(); }
    ~LoadScope() { if (captures_map()) end_minimap_load(); }
};

void __fastcall on_load_new(oCGame* self, void*, int slot, const zSTRING& level) {
    Trace load_trace("LoadGame: enter hook", "LoadGame: leave hook");
    LoadScope load;
    Trace original("LoadGame: before original", "LoadGame: after original");
    load_new(self, slot, level);
}

void __fastcall on_load_save(oCGame* self, void*, int slot, int globals) {
    Trace load_trace("LoadSavegame: enter hook", "LoadSavegame: leave hook");
    LoadScope load;
    Trace original("LoadSavegame: before original", "LoadSavegame: after original");
    load_save(self, slot, globals);
}

void __fastcall on_change_level(oCGame* self, void*, const zSTRING& level, const zSTRING& start) {
    Trace load_trace("ChangeLevel: enter hook", "ChangeLevel: leave hook");
    LoadScope load;
    Trace original("ChangeLevel: before original", "ChangeLevel: after original");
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
    if (stage >= Render && stage <= Hud) set_hook(game_render, &on_render);
    if (captures_map()) set_hook(game_done, &on_done);
    if (stage >= EndFrame) set_hook(end_frame, &on_end_frame);
    set_hook(load_new, &on_load_new);
    set_hook(load_save, &on_load_save);
    set_hook(change_level, &on_change_level);
    if (status == NO_ERROR) return DetourTransactionCommit() == NO_ERROR;
    DetourTransactionAbort();
    return false;
}

} // namespace
} // namespace BETTERMAP_ENGINE_NAMESPACE

BOOL WINAPI DllMain(HMODULE, DWORD reason, LPVOID reserved) {
    using namespace BETTERMAP_ENGINE_NAMESPACE;
    if (reason == DLL_PROCESS_ATTACH) {
#ifdef GOTHIC_MINIMAP_DIAG
        log_line("diag v" GOTHIC_MINIMAP_VERSION ": DLL_PROCESS_ATTACH");
        read_stage();
        char mode[] = "diag: mode 0";
        mode[sizeof(mode) - 2] += static_cast<char>(stage);
        log_line(mode);
        if (stage == AttachOnly) { log_line("diag: attach only; no hooks installed"); return TRUE; }
#endif
        if (GetGameVersion() != Engine_G2A) {
            if (diagnostic) log_line("diag: rejected by plugin: engine is not recognized as G2A");
            return FALSE;
        }
        const auto* base = reinterpret_cast<const BYTE*>(GetModuleHandleW(nullptr));
        const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
        const auto* pe = reinterpret_cast<const IMAGE_NT_HEADERS32*>(base + dos->e_lfanew);
        if (reinterpret_cast<ULONG_PTR>(base) != pe->OptionalHeader.ImageBase) {
            if (diagnostic) log_line("diag: rejected by plugin: executable relocated");
            return FALSE;
        }

        game_init = reinterpret_cast<GameCall>(SIGNATURE_OF(&oCGame::Init));
        game_render = reinterpret_cast<GameCall>(SIGNATURE_OF(&oCGame::Render));
        game_done = reinterpret_cast<GameCall>(SIGNATURE_OF(&oCGame::Done));
        end_frame = reinterpret_cast<decltype(end_frame)>(SIGNATURE_OF(&zCRnd_D3D::EndFrame));
        load_new = reinterpret_cast<decltype(load_new)>(SIGNATURE_OF(&oCGame::LoadGame));
        load_save = reinterpret_cast<decltype(load_save)>(SIGNATURE_OF(&oCGame::LoadSavegame));
        change_level = reinterpret_cast<decltype(change_level)>(SIGNATURE_OF(&oCGame::ChangeLevel));
        if (diagnostic) log_line("diag: before hook transaction");
        hooks_installed = configure_hooks(true);
        if (!hooks_installed) {
            if (diagnostic) log_line("diag: hook transaction failed");
            OutputDebugStringA("GothicMinimap: could not install G2A hooks\n");
            return FALSE;
        }
        if (diagnostic) log_line("diag: hook transaction committed");
    } else if (reason == DLL_PROCESS_DETACH && !reserved && hooks_installed) {
        configure_hooks(false);
    }
    return TRUE;
}
