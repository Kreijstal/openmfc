#include "dlg.h"
#include <afxpriv.h>
App theApp; unsigned seed = 1; unsigned rnd(unsigned n) { seed = seed * 1103515245 + 12345; return (seed >> 8) % n; }
struct T : CDialogTemplate { using CDialogTemplate::CDialogTemplate; using CDialogTemplate::GetFontSizeField; using CDialogTemplate::GetTemplateSize; using CDialogTemplate::SetTemplate; };
void dump(const void* p, UINT n) { auto* w = (const WORD*)p; for (UINT i = 0; i < n / 2; ++i) if (w[i] >= 32 && w[i] < 127) printf("%c.", w[i]); else printf("%x.", w[i]); if (n & 1) printf("+"); printf("\n"); }
void info(const char* n, T& t, bool bytes) { UINT total = t.m_hTemplate ? (UINT)GlobalSize(t.m_hTemplate) : 0; printf("%s: h %d size %lu sys %d has %d", n, t.m_hTemplate != 0, t.m_dwTemplateSize, t.m_bSystemFont, t.m_hTemplate ? t.HasFont() : -1);
    if (t.m_hTemplate) { CString f = L"-"; WORD s = 99; BOOL r = t.GetFont(f, s); SIZE a{-1, -1}, b{-1, -1}; t.GetSizeInDialogUnits(&a); Guard("pixels", [&] { t.GetSizeInPixels(&b); }); printf(" font %d '%ls' %d units %d,%d pixels %d,%d flags %x ", r, (LPCWSTR)f, s, a.cx, a.cy, b.cx, b.cy, GlobalFlags(t.m_hTemplate)); } printf("\n");
    if (bytes && t.m_hTemplate) { dump(GlobalLock(t.m_hTemplate), t.m_dwTemplateSize); GlobalUnlock(t.m_hTemplate); } }
std::vector<WORD> make(bool ex, int menu, int cls, const wchar_t* title, bool font, int items) {
    std::vector<WORD> d; auto w = [&](WORD v) { d.push_back(v); }; auto dw = [&](DWORD v) { w(LOWORD(v)); w(HIWORD(v)); }; auto s = [&](const wchar_t* t) { for (; *t; ++t) w(*t); w(0); }; auto al = [&] { while (d.size() & 1) w(0); };
    auto oz = [&](int k, const wchar_t* t) { if (k == 0) w(0); else if (k == 1) { w(0xffff); w(77); } else s(t); };
    DWORD style = WS_POPUP | WS_CAPTION | (font ? (rnd(4) ? DS_SETFONT : DS_SHELLFONT) : 0) | (rnd(3) ? 0 : DS_3DLOOK) | (rnd(4) ? 0 : WS_VSCROLL) | (rnd(4) ? 0 : DS_CONTROL);
    if (ex) { w(1); w(0xffff); dw(5); dw(rnd(2) ? WS_EX_CLIENTEDGE : 0); dw(style); w(items); } else { dw(style); dw(rnd(2) ? WS_EX_CLIENTEDGE : 0); w(items); } w(1); w(2); w(100 + rnd(100)); w(50 + rnd(50));
    oz(menu, L"menu"); oz(cls, L"#32770"); s(title); if (font) { w(rnd(20)); if (ex) { w(700); w(MAKEWORD(1, 2)); } s(rnd(2) ? L"Tahoma" : L"MS Shell Dlg 2"); }
    for (int i = 0; i < items; ++i) { al(); if (ex) { dw(1); dw(0); dw(WS_CHILD); } else { dw(WS_CHILD); dw(0); } w(1); w(2); w(3); w(4); if (ex) dw(100 + i); else w(100 + i); if (rnd(2)) { w(0xffff); w(0x80 + rnd(6)); } else s(rnd(2) ? L"Edit" : L"SysListView32"); if (rnd(3)) s(rnd(2) ? L"" : L"Text"); else { w(0xffff); w(5); } int extra = rnd(3) ? 0 : 1 + rnd(9); if (ex) { w(extra); for (int k = 0; k < extra; k += 2) w(0x4141); } else { w(extra ? extra + 0 : 0); for (int k = 0; k + 2 < extra; k += 2) w(0x4242); if (extra & 1 && extra > 2) w(0x4343); } }
    return d; }
int main() {
    Start(); { T e; info("empty", e, 1); T n((HGLOBAL) nullptr); info("null h", n, 1); printf("detach %p\n", e.Detach()); }
    for (int i = 0; i < 60; ++i) { bool ex = rnd(2), font = rnd(3); int items = rnd(4); if (i >= 30) items = 0; auto d = make(ex, rnd(3), rnd(3), rnd(2) ? L"" : L"Title", font, items); auto* p = (const DLGTEMPLATE*)d.data();
        printf("--- %d ex %d font %d items %d bytes %d: size %u field %d\n", i, ex, font, items, (int)d.size() * 2, T::GetTemplateSize(p), (int)(T::GetFontSizeField(p) - (BYTE*)p));
        CString f = L"-"; WORD z = 99; printf("static %d", CDialogTemplate::GetFont(p, f, z)); printf(" '%ls' %d\n", (LPCWSTR)f, z);
        T t(p); info("ptr", t, 0); bool b = i < 12 || i >= 50; printf("set %d ", t.SetFont(L"Arial", 9)); info("Arial", t, b); printf("set %d ", t.SetFont(L"A much longer font name", 12)); info("long", t, b); printf("sys %d ", t.SetSystemFont(0)); info("sys", t, b); printf("sys %d ", t.SetSystemFont(14)); info("sys14", t, 0);
        HGLOBAL h = t.Detach(); info("detached", t, 0); { T u(h); info("handle", u, 0); GlobalFree(u.Detach()); }
        T v(p); printf("shorter %d ", v.SetFont(L"X", 7)); info("X", v, b); printf("reset %d ", v.SetTemplate(p, T::GetTemplateSize(p))); info("again", v, 0); }
    { auto d = make(true, 0, 0, L"", true, 0); T t((DLGTEMPLATE*)d.data()); printf("%d ", t.SetFont(L"", 0)); info("empty name", t, 1); printf("%d ", t.SetFont(L"0123456789012345678901234567890123456789", 65535)); info("40 chars", t, 1); printf("load %d %d\n", t.Load(L"nothing"), t.Load(MAKEINTRESOURCE(30721))); info("after load", t, 0); T u; printf("load %d\n", u.Load(MAKEINTRESOURCE(30721))); info("find", u, 0); }
    Stop();
}
