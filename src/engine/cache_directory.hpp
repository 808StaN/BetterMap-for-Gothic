#pragma once

#include <Windows.h>
#include <filesystem>

namespace BETTERMAP_ENGINE_NAMESPACE {
inline void migrate_cache_directory(const std::filesystem::path& destination, const wchar_t* old_name) {
    if (GetFileAttributesW(destination.c_str()) != INVALID_FILE_ATTRIBUTES || GetLastError() != ERROR_FILE_NOT_FOUND)
        return;
    const auto source = destination.parent_path() / old_name;
    const auto flags = GetFileAttributesW(source.c_str());
    if (flags != INVALID_FILE_ATTRIBUTES && (flags & FILE_ATTRIBUTE_DIRECTORY) && !(flags & FILE_ATTRIBUTE_REPARSE_POINT))
        MoveFileW(source.c_str(), destination.c_str()); // Same parent, never replace an existing cache.
}
}
