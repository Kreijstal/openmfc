#pragma once
#include <windows.h>
#include <cstring>
// Sends calls of a system function to another function.
inline void Hook(const wchar_t* dll, const char* name, void* to) {
    auto* at = (BYTE*)::GetProcAddress(::LoadLibraryW(dll), name); DWORD old;
    if (!at) { printf("no %s\n", name); return; }
    BYTE code[12] = {0x48, 0xb8, 0, 0, 0, 0, 0, 0, 0, 0, 0xff, 0xe0}; std::memcpy(code + 2, &to, 8);
    ::VirtualProtect(at, 12, PAGE_EXECUTE_READWRITE, &old); std::memcpy(at, code, 12); ::VirtualProtect(at, 12, old, &old);
}
