#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "engine/world_texture.hpp"

#include <algorithm>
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
    if (compiled.empty() || compiled.find(':') != std::string::npos) return {};
    if (compiled.ends_with(".TGA") || compiled.ends_with(".DDS") || compiled.ends_with(".BMP"))
        compiled.replace(compiled.size() - 4, 4, "-C.TEX");
    else if (compiled.find('.') == std::string::npos) compiled += "-C.TEX";
    else if (!compiled.ends_with(".TEX")) return {};
    return compiled;
}

minimap::Texture read_world_texture(const zCTexture& source) {
    return read_compiled_world_texture(compiled_world_texture_name(source));
}

minimap::Texture read_compiled_world_texture(const std::string& compiled, const char** failure, unsigned target_side) {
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
    using Seek = int (__cdecl*)(int, int);
    const auto open = reinterpret_cast<Open>(GetProcAddress(vdfs, "vdf_fopen"));
    const auto close = reinterpret_cast<HandleOp>(GetProcAddress(vdfs, "vdf_fclose"));
    const auto size = reinterpret_cast<HandleOp>(GetProcAddress(vdfs, "vdf_ffilesize"));
    const auto read = reinterpret_cast<Read>(GetProcAddress(vdfs, "vdf_fread"));
    const auto seek = reinterpret_cast<Seek>(GetProcAddress(vdfs, "vdf_fseek"));
    const auto tell = reinterpret_cast<HandleOp>(GetProcAddress(vdfs, "vdf_ftell"));
    if (!open || !close || !size || !read) return fail("VDFS functions unavailable");
    constexpr int virtual_files = 1, physical_files = 2;
    constexpr int physical_first = 4;
    const int systems = virtual_files | physical_files | (zFILE_VDFS::s_physical_first ? physical_first : 0);
    const auto lookup = [&](const std::string& name) {
        int handle = open(name.c_str(), systems);
        if (handle == -1) handle = open(("_WORK\\DATA\\TEXTURES\\_COMPILED\\" + name).c_str(), systems);
        return handle;
    };
    int handle = lookup(compiled);
    if (handle == -1 && compiled.ends_with("-C.TEX"))
        handle = lookup(compiled.substr(0, compiled.size() - 6) + ".TEX");
    else if (handle == -1 && compiled.ends_with(".TEX"))
        handle = lookup(compiled.substr(0, compiled.size() - 4) + "-C.TEX");
    if (handle == -1) return fail("VDFS open failed");
    struct File { int handle; HandleOp close; ~File() { close(handle); } } file{handle, close};
    const auto bytes = size(handle);
    if (bytes < 0) return fail("VDFS size failed");
    int position = 0;
    return minimap::Texture::read_ztex(bytes, [&](std::size_t offset, std::span<std::uint8_t> out) {
        if (offset != std::size_t(position)) {
            if (seek && tell) {
                seek(handle, int(offset));
                if (tell(handle) != int(offset)) return false;
                position = int(offset);
            } else {
                // Older providers can still read the ascending mip chain sequentially.
                std::uint8_t skip[4096];
                while (position < int(offset)) {
                    const int count = (std::min)(int(sizeof(skip)), int(offset) - position);
                    if (read(handle, skip, count) != count) return false;
                    position += count;
                }
                if (position != int(offset)) return false;
            }
        }
        if (read(handle, out.data(), int(out.size())) != int(out.size())) return false;
        position += int(out.size());
        return true;
    }, target_side, failure);
}

}
