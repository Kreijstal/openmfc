#include "dlg.h"
#include <afxpriv.h>
App theApp;
struct P : CPropertyPage { using CPropertyPage::PreProcessPageTemplate; using CPropertyPage::m_hDialogTemplate; using CPropertyPage::m_psp; };
DWORD Style(const DLGTEMPLATE* t) { auto* w = (const WORD*)t; return w[1] == 0xffff ? *(DWORD*)(w + 6) : t->style; } DWORD Ex(const DLGTEMPLATE* t) { auto* w = (const WORD*)t; return w[1] == 0xffff ? *(DWORD*)(w + 4) : t->dwExtendedStyle; }
void one(const char* n, const Tpl& t, bool wiz, int times = 1) { P p; p.m_psp.dwFlags |= PSP_DLGINDIRECT; p.m_psp.pResource = t.get(); PROPSHEETPAGE psp = p.m_psp; auto keep = t.d;
    for (int i = 0; i < times; ++i) { if (i) psp = p.m_psp; printf("%s wiz %d:", n, wiz); Guard(n, [&] { try { p.PreProcessPageTemplate(psp, wiz); CString f = L"-"; WORD s = 0; BOOL r = CDialogTemplate::GetFont(psp.pResource, f, s); auto* o = psp.pResource; int x = 0; { CDialogTemplate c(o); SIZE u; c.GetSizeInDialogUnits(&u); printf(" size %d,%d", u.cx, u.cy); } printf(" font %d '%ls' %d style %lx (was %lx) ex %lx flags %lx copy %d keep %d member %d same %d lock %d\n", r, (LPCWSTR)f, s, Style(o), Style(t.get()), Ex(o), psp.dwFlags, o != t.get(), t.d == keep, p.m_hDialogTemplate != 0, (void*)p.m_hDialogTemplate == (void*)o, p.m_hDialogTemplate ? GlobalFlags(p.m_hDialogTemplate) : -1); } catch (CException* e) { printf(" %s\n", e->GetRuntimeClass()->m_lpszClassName); } }); } }
int main() {
    Start(); for (bool e : {false, true}) for (bool w : {false, true}) { printf("== ex %d\n", e);
        struct { const wchar_t* f; WORD s; } fonts[] = {{L"MS Shell Dlg", 8}, {L"MS Sans Serif", 8}, {L"Tahoma", 9}, {L"MS Shell Dlg 2", 8}, {L"MS Shell Dlg", 10}, {L"Arial", 12}, {L"Helv", 8}, {L"ms shell dlg", 8}, {L"System", 10}};
        for (auto& f : fonts) { char b[40]; sprintf(b, "%ls %d", f.f, f.s); one(b, Tpl(WS_CHILD | WS_CAPTION | DS_SETFONT, 0, 0, 200, 100, L"T", f.f, f.s, e).item(L"EDIT", L"a", 0, 100, 1, 2, 30, 12), w, 2); }
        one("nofont", Tpl(WS_CHILD, 0, 0, 200, 100, L"T", nullptr, 0, e).item(L"EDIT", L"a", 0, 100, 1, 2, 30, 12), w);
        for (DWORD st : std::initializer_list<DWORD>{WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_VISIBLE | WS_THICKFRAME, WS_CHILD | WS_BORDER | WS_DISABLED | WS_VSCROLL, WS_POPUP | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | DS_MODALFRAME | DS_3DLOOK | DS_CENTER | DS_ABSALIGN | DS_SYSMODAL | DS_LOCALEDIT | DS_NOIDLEMSG | DS_CONTEXTHELP, WS_CHILD | WS_TABSTOP | DS_CONTROL | DS_FIXEDSYS | WS_CLIPCHILDREN, 0ul}) one("style", Tpl(st | DS_SETFONT, 0, 0, 200, 100, L"T", L"MS Shell Dlg", 8, e, 0xffffffff), w); }
    Stop();
}
