#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "engine/world_texture.hpp"

#include <string>

namespace BETTERMAP_ENGINE_NAMESPACE {

std::string compiled_world_texture_name(const zCTexture& source) {
    return compiled_texture_name(source.GetObjectName().ToChar());
}

std::string compiled_texture_name(const char* name) {
    if (!name || !*name) return {};
    std::string compiled(name);
    const auto separator = compiled.find_last_of("/\\");
    if (separator != std::string::npos) compiled.erase(0, separator + 1);
    for (auto& ch : compiled) if (ch >= 'a' && ch <= 'z') ch = char(ch - 'a' + 'A');
    if (compiled.ends_with(".TGA")) compiled.replace(compiled.size() - 4, 4, "-C.TEX");
    else if (!compiled.ends_with("-C.TEX")) return {};
    return compiled;
}

minimap::Texture read_world_texture(const zCTexture& source) {
    return read_compiled_world_texture(compiled_world_texture_name(source));
}

minimap::Texture read_compiled_world_texture(const std::string& compiled, const char** failure, bool detailed) {
    if (failure) *failure = nullptr;
    const auto fail = [failure](const char* reason) {
        if (failure) *failure = reason;
        return minimap::Texture{};
    };
    if (compiled.empty()) return fail("no compiled name");
    // Use the already-mounted VDFS. Unlike zFILE_VDFS::Open, the raw lookup
    // does not resolve against the engine's current directory or show a dialog.
    const auto vdfs = GetModuleHandleW(L"Vdfs32g.dll");
    if (!vdfs) return fail("VDFS module unavailable");
    using Open = int (__cdecl*)(const char*, int);
    using HandleOp = int (__cdecl*)(int);
    using Read = int (__cdecl*)(int, void*, int);
    const auto open = reinterpret_cast<Open>(GetProcAddress(vdfs, "vdf_fopen"));
    const auto close = reinterpret_cast<HandleOp>(GetProcAddress(vdfs, "vdf_fclose"));
    const auto size = reinterpret_cast<HandleOp>(GetProcAddress(vdfs, "vdf_ffilesize"));
    const auto read = reinterpret_cast<Read>(GetProcAddress(vdfs, "vdf_fread"));
    if (!open || !close || !size || !read) return fail("VDFS functions unavailable");
    constexpr int virtual_files = 1, physical_files = 2;
    constexpr int physical_first = 4;
    const int systems = virtual_files | physical_files | (zFILE_VDFS::s_physical_first ? physical_first : 0);
    const int handle = open(compiled.c_str(), systems);
    if (handle == -1) return fail("VDFS open failed");
    struct File { int handle; HandleOp close; ~File() { close(handle); } } file{handle, close};
    const auto bytes = size(handle);
    if (bytes < 36 || bytes > 4 * 1024 * 1024) return fail("compiled size out of range");
    std::vector<std::uint8_t> data(bytes);
    if (read(handle, data.data(), bytes) != bytes) return fail("VDFS short read");
    auto texture = minimap::Texture::decode_ztex(data, detailed);
    if (texture.empty()) return fail("ZTEX decode failed");
    return texture;
}

}
