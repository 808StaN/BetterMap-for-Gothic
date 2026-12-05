#pragma once

// Resolves paths beside Gothic2.exe, independent of the engine's working directory.
bool system_path(wchar_t* out, unsigned capacity, const wchar_t* name) noexcept;
void log_line(const char* line) noexcept;
