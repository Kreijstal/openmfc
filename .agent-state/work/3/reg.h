static void DumpKey(HKEY root, std::wstring path, int d = 0) {
    HKEY k; if (::RegOpenKeyExW(root, path.c_str(), 0, KEY_READ, &k)) { P("  no key %S\n", path.c_str()); return; }
    for (DWORD i = 0;; ++i) { wchar_t n[256]; DWORD c = 256, t, s = 0; BYTE* v = new BYTE[65536]; s = 65536; if (::RegEnumValueW(k, i, n, &c, 0, &t, v, &s)) { delete[] v; break; } P("%*s%S type %lu size %lu:", d * 2 + 4, "", n, t, s); for (DWORD j = 0; j < s && j < 400; ++j) P("%s%02x", j % 4 ? "" : " ", v[j]); P("\n"); delete[] v; }
    std::vector<std::wstring> subs; for (DWORD i = 0;; ++i) { wchar_t n[256]; DWORD c = 256; if (::RegEnumKeyExW(k, i, n, &c, 0, 0, 0, 0)) break; subs.push_back(n); }
    ::RegCloseKey(k); for (auto& s : subs) { P("%*s[%S]\n", d * 2 + 2, "", s.c_str()); DumpKey(root, path + L"\\" + s, d + 1); }
}
static const wchar_t* Root = L"Software\\OpenMFC outlook bar probe";
static void ClearReg() { ::RegDeleteTreeW(HKEY_CURRENT_USER, Root); }
