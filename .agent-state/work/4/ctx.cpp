#include "sheet_common.h"
#include <psapi.h>
#pragma comment(lib, "psapi.lib")
void mods(const char* w) { HMODULE m[200]; DWORD n; EnumProcessModules(GetCurrentProcess(), m, sizeof m, &n); printf("%s:", w); for (DWORD i = 0; i < n / 8; ++i) { wchar_t f[300]; GetModuleFileNameW(m[i], f, 300); if (wcsstr(f, L"omctl32")) printf(" %ls", f); } printf("\n"); }
int main() { Start(); on = false; mods("start"); HMODULE h = GetModuleHandle(L"mfc140u.dll"); if (!h) h = GetModuleHandle(L"openmfc.dll"); for (int i = 1; i < 5; ++i) printf(" manifest %d: %d", i, FindResource(h, MAKEINTRESOURCE(i), RT_MANIFEST) != 0); printf("\n");
  { CDialog d; Tpl t(WS_POPUP, 0, 0, 9, 9); d.CreateIndirect(t.get()); mods("dialog"); d.DestroyWindow(); } P a("a", L"A"); S s; s.AddPage(&a); s.Create(nullptr); mods("sheet"); s.DestroyWindow(); Stop(); }
