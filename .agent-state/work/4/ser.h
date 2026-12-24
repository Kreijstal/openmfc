#include "mdi.h"
class Obj : public CObject { DECLARE_SERIAL(Obj) public: int v = 0; void Serialize(CArchive& a) override { if (a.IsStoring()) a << v; else a >> v; } };
IMPLEMENT_SERIAL(Obj, CObject, 1)
void Hex(const BYTE* p, size_t n) { std::string s; char b[8]; for (size_t i = 0; i < n; ++i) { sprintf(b, "%02x", p[i]); s += b; if (i % 4 == 3) s += ' '; if (i % 32 == 31) { L("    %s", s.c_str()); s.clear(); } } if (s.size()) L("    %s", s.c_str()); }
template<class F> void Arch(const char* w, F fn) { CMemFile m; CArchive a(&m, CArchive::store); fn(a); a.Close(); UINT n = (UINT)m.GetLength(); L("## %s: %u bytes", w, n); BYTE* p = m.Detach(); Hex(p, n); free(p); }
void Reg(HKEY k, CString path) { HKEY h; if (RegOpenKeyExW(k, path, 0, KEY_READ, &h)) return; wchar_t n[256]; for (DWORD i = 0;; ++i) { DWORD l = 256, t, c = 0; if (RegEnumValueW(h, i, n, &l, 0, &t, 0, &c)) break; std::vector<BYTE> d(c + 1); RegQueryValueExW(h, n, 0, 0, d.data(), &c); L("  reg %ls | %ls type %u size %u", (LPCWSTR)path, n, t, c); Hex(d.data(), c); } for (DWORD i = 0;; ++i) { DWORD l = 256; if (RegEnumKeyExW(h, i, n, &l, 0, 0, 0, 0)) break; Reg(k, path + L"\\" + n); } RegCloseKey(h); }
