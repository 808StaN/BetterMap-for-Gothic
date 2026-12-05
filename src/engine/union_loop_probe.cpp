#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"

namespace UnionCore {

using TAppFunc = void (__cdecl*)();

// Union 1.0m SDK, Core/CApplication/CApplication.h: 1.0k overload.
// Only the static import is used; no CApplication instance is accessed.
class __declspec(dllimport) CApplication {
public:
    static CApplication* __cdecl CreateRefApplication(
        TAppFunc entry, TAppFunc init, TAppFunc exit,
        TAppFunc preloop, TAppFunc loop, TAppFunc postloop, TAppFunc menuloop,
        TAppFunc save_begin, TAppFunc save_end,
        TAppFunc load_begin_newgame, TAppFunc load_end_newgame,
        TAppFunc load_begin_savegame, TAppFunc load_end_savegame,
        TAppFunc load_begin_changelevel, TAppFunc load_end_changelevel,
        TAppFunc load_begin_trigger, TAppFunc load_end_trigger,
        TAppFunc pause, TAppFunc unpause, TAppFunc define_externals, TAppFunc apply_options);
};

} // namespace UnionCore

namespace {

void __cdecl on_game_loop() {
    static LONG seen{};
    if (InterlockedCompareExchange(&seen, 1, 0) == 0) {
        log_line("union-loop: first Game_Loop callback");
    }
}

// The Union SDK template registers its application during DLL CRT initialization.
const bool recognized_engine = GetGameVersion() == Engine_G2A;
auto* const application = recognized_engine ? UnionCore::CApplication::CreateRefApplication(
    nullptr, nullptr, nullptr,
    nullptr, &on_game_loop, nullptr, nullptr,
    nullptr, nullptr,
    nullptr, nullptr,
    nullptr, nullptr,
    nullptr, nullptr,
    nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr) : nullptr;

} // namespace

BOOL WINAPI DllMain(HMODULE, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        log_line("union-loop: DLL_PROCESS_ATTACH; no plugin detours installed");
        if (!recognized_engine) log_line("union-loop: registration skipped; engine is not recognized as G2A");
        else log_line(application ? "union-loop: registration returned an application"
                                  : "union-loop: registration returned null");
    }
    return TRUE;
}
