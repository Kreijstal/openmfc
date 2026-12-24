#include "dp.h"
#include <shlwapi.h>
static void Reg(HKEY root, std::wstring path, int ind = 0) { HKEY k; if (::RegOpenKeyExW(root, path.c_str(), 0, KEY_READ, &k)) return; for (DWORD i = 0;; ++i) { wchar_t n[200]; DWORD c = 200; if (::RegEnumKeyExW(k, i, n, &c, 0, 0, 0, 0)) break; Log("%*s[%ls]", ind, "", n); Reg(root, path + L"\\" + n, ind + 1); } for (DWORD i = 0;; ++i) { wchar_t n[200]; BYTE d[400]; DWORD c = 200, s = 400, t; if (::RegEnumValueW(k, i, n, &c, 0, &t, d, &s)) break; std::string h; for (DWORD j = 0; j < s && j < 60; ++j) { char b[4]; sprintf(b, "%02x", d[j]); h += b; } Log("%*s%ls type %d size %d %s", ind, "", n, t, s, h.c_str()); } ::RegCloseKey(k); }
static std::string Ser(P& p) { CMemFile f; { CArchive ar(&f, CArchive::store); p.Serialize(ar); } UINT n = (UINT)f.GetLength(); BYTE* b = f.Detach(); std::string s; for (UINT i = 0; i < n; ++i) { char c[4]; sprintf(c, "%02x%s", b[i], i % 4 == 3 ? " " : ""); s += c; } free(b); char c[20]; sprintf(c, " (%d)", n); return s + c; }
static void Copy(P& from, P& to) { CMemFile f; { CArchive ar(&f, CArchive::store); from.Serialize(ar); } f.SeekToBegin(); CArchive ar(&f, CArchive::load); to.Serialize(ar); }
int main() {
    F* f = Start(); f->EnableDocking(CBRS_ALIGN_ANY); f->EnableAutoHidePanes(CBRS_ALIGN_ANY); f->ShowWindow(SW_SHOWNOACTIVATE); ::SetCursorPos(1000, 700); ::SHDeleteKeyW(HKEY_CURRENT_USER, L"Software\\DP"); ++quiet;
    P a, b, c; names[&a] = "a"; names[&b] = "b"; names[&c] = "c"; a.Create(L"Pane a", f, CSize(103, 97), TRUE, 200, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); b.Create(L"b", f, CSize(100, 90), TRUE, 201, WS_CHILD | WS_VISIBLE | CBRS_BOTTOM);
    c.Create(L"c", f, CSize(100, 90), TRUE, 202, WS_CHILD | WS_VISIBLE | CBRS_BOTTOM); for (P* p : {&a, &b, &c}) { p->EnableDocking(CBRS_ALIGN_ANY); } --quiet;
    P u; Try("nowin", [&] { Log("no window %s", Ser(u).c_str()); }); Log("undocked %s", Ser(a).c_str()); ++quiet; f->DockPane(&a); f->DockPane(&b); --quiet; Log("docked %s", Ser(a).c_str());
    a.m_rectRestored = CRect(1, 2, 3, 4); a.m_bEnableAutoHideAll = 0; a.SetLastPercentInPaneContainer(33); a.m_nSlideStep = 5; a.m_dwSCBStyle = 77; a.SetMinSize(CSize(12, 13)); Log("changed %s", Ser(a).c_str()); a.Dump("");
    P d; ++quiet; d.Create(L"d", f, CSize(80, 70), TRUE, 300, WS_CHILD | WS_VISIBLE | CBRS_TOP); --quiet; Copy(a, d); d.Dump("loaded");
    ++quiet; P e; e.Create(L"e", f, CSize(80, 70), TRUE, 300, WS_CHILD | WS_VISIBLE | CBRS_TOP); e.Dump(""); --quiet; e.CopyState(&a); e.Dump("copied"); e.Tail("copied"); 
    Log("save %d", a.SaveState(L"Software\\DP\\", 5)); a.Dump("saved"); Reg(HKEY_CURRENT_USER, L"Software\\DP"); Log("save -1 %d", a.SaveState(L"Software\\DP2\\", -1, 7)); Reg(HKEY_CURRENT_USER, L"Software\\DP2"); ::SHDeleteKeyW(HKEY_CURRENT_USER, L"Software\\DP2");
    ++quiet; P g; g.Create(L"g", f, CSize(80, 70), TRUE, 300, WS_CHILD | WS_VISIBLE | CBRS_TOP); g.Dump(""); --quiet; Log("load %d", g.LoadState(L"Software\\DP\\", 5)); g.Dump("loaded"); Log("load missing %d", g.LoadState(L"Software\\DPX\\", 5)); g.Dump("missing"); g.Place("g");
    ++quiet; a.FloatPane(CRect(200, 200, 350, 340)); --quiet; Log("float %s", Ser(a).c_str()); Log("save float %d", a.SaveState(L"Software\\DP\\", 6)); a.Dump("saved"); Reg(HKEY_CURRENT_USER, L"Software\\DP");
    ++quiet; a.DockToFrameWindow(CBRS_ALIGN_LEFT); a.SetAutoHideMode(TRUE, CBRS_ALIGN_LEFT); PumpFor(300); --quiet; Log("ah %s", Ser(a).c_str()); Log("save ah %d", a.SaveState(L"Software\\DP\\", 7)); a.Dump("saved"); Reg(HKEY_CURRENT_USER, L"Software\\DP"); Log("load ah %d", g.LoadState(L"Software\\DP\\", 7)); g.Dump("load ah"); g.Place("g");
    ++quiet; CDockablePane* t = nullptr; c.AttachToTabWnd(&b, DM_SHOW, TRUE, &t); --quiet; Log("tabbed %s", Ser(c).c_str()); Log("save tab %d", c.SaveState(L"Software\\DP3\\", 7)); Reg(HKEY_CURRENT_USER, L"Software\\DP3"); ::SHDeleteKeyW(HKEY_CURRENT_USER, L"Software\\DP3"); ::SHDeleteKeyW(HKEY_CURRENT_USER, L"Software\\DP");
    Done();
}
