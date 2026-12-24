#include "spy.h"
#include <afxvisualmanageroffice2003.h>
#include <afxvisualmanageroffice2007.h>
PROBE_APP
template<class B> struct Vm : B {
    void OnHighlightMenuItem(CDC* d, CMFCToolBarMenuButton* b, CRect r, COLORREF& c) override { COLORREF o = c; B::OnHighlightMenuItem(d, b, r, c); Log("vm.OnHighlightMenuItem %d,%d,%d,%d changed %d", R4(r), o != c); }
    COLORREF GetHighlightedMenuItemTextColor(CMFCToolBarMenuButton* b) override { Log("vm.GetHighlightedMenuItemTextColor"); return B::GetHighlightedMenuItemTextColor(b); }
    BOOL IsHighlightWholeMenuItem() override { Log("vm.IsHighlightWholeMenuItem"); return B::IsHighlightWholeMenuItem(); }
    COLORREF GetMenuItemTextColor(CMFCToolBarMenuButton* b, BOOL h, BOOL d) override { Log("vm.GetMenuItemTextColor hi %d dis %d", h, d); return B::GetMenuItemTextColor(b, h, d); }
    void OnDrawMenuCheck(CDC* d, CMFCToolBarMenuButton* b, CRect r, BOOL h, BOOL k) override { Log("vm.OnDrawMenuCheck %d,%d,%d,%d hi %d radio %d", R4(r), h, k); B::OnDrawMenuCheck(d, b, r, h, k); }
    void OnDrawMenuItemButton(CDC* d, CMFCToolBarMenuButton* b, CRect r, BOOL h, BOOL k) override { Log("vm.OnDrawMenuItemButton %d,%d,%d,%d hi %d dis %d", R4(r), h, k); B::OnDrawMenuItemButton(d, b, r, h, k); }
    COLORREF OnDrawMenuLabel(CDC* d, CRect r) override { Log("vm.OnDrawMenuLabel %d,%d,%d,%d", R4(r)); return B::OnDrawMenuLabel(d, r); }
    void OnDrawButtonBorder(CDC* d, CMFCToolBarButton* b, CRect r, CMFCVisualManager::AFX_BUTTON_STATE s) override { Log("vm.OnDrawButtonBorder %d,%d,%d,%d state %d", R4(r), s); B::OnDrawButtonBorder(d, b, r, s); }
    void OnFillButtonInterior(CDC* d, CMFCToolBarButton* b, CRect r, CMFCVisualManager::AFX_BUTTON_STATE s) override { Log("vm.OnFillButtonInterior %d,%d,%d,%d state %d", R4(r), s); B::OnFillButtonInterior(d, b, r, s); }
};
struct V0 : Vm<CMFCVisualManager> { DECLARE_DYNCREATE(V0) }; IMPLEMENT_DYNCREATE(V0, CMFCVisualManager)
struct V3 : Vm<CMFCVisualManagerOffice2003> { DECLARE_DYNCREATE(V3) }; IMPLEMENT_DYNCREATE(V3, CMFCVisualManagerOffice2003)
SpyFrame* f; bool g_rec = true;
int CALLBACK Rec(HDC, HANDLETABLE*, const ENHMETARECORD* r, int, LPARAM) {
    if (r->iType == EMR_EXTTEXTOUTW) { auto* t = (EMREXTTEXTOUTW*)r; Log("   text '%.*ls' at %d,%d clip %d,%d,%d,%d", (int)t->emrtext.nChars, (LPCWSTR)((BYTE*)r + t->emrtext.offString), t->emrtext.ptlReference.x, t->emrtext.ptlReference.y, R4(t->emrtext.rcl)); }
    else if (r->iType != EMR_HEADER && r->iType != EMR_EOF && r->iType != EMR_GDICOMMENT) { std::string s; char b[20]; for (DWORD i = 0; i < (r->nSize - 8) / 4 && i < 10; ++i) { sprintf(b, " %ld", (long)r->dParm[i]); s += b; } Log("   rec %lu:%s", r->iType, s.c_str()); } return 1; }
void Run() {
    f = NewFrame(); g_messages = false; CClientDC screen(f);
    { CFont big; big.CreateFont(-30, 0, 0, 0, 400, 0, 0, 0, DEFAULT_CHARSET, 0, 0, 0, 0, L"Tahoma"); CMFCPopupMenuBar pb; CMFCToolBar tb; for (int bigf = 0; bigf < 2; ++bigf) { CFont* old = screen.SelectObject(bigf ? &big : &GetGlobalData()->fontRegular); CRect r; screen.DrawText(L"Fg", r, DT_CALCRECT | DT_SINGLELINE); TEXTMETRIC tm; screen.GetTextMetrics(&tm); printf("font height %d ext %d avg %d\n", r.Height(), tm.tmHeight, tm.tmAveCharWidth);
        for (int par = 0; par < 3; ++par) for (CSize d : {CSize(18, 17), CSize(23, 22), CSize(40, 50), CSize(4, 4)}) { SpyButton b(101, nullptr, -1, L"&File"); b.m_bText = TRUE; b.m_bMenuMode = TRUE; if (par) b.OnChangeParentWnd(par == 1 ? (CWnd*)&pb : &tb); b.m_bMenuMode = TRUE; SIZE s = b.OnCalculateSize(&screen, d, TRUE); printf("par %d def %dx%d -> %dx%d\n", par, d.cx, d.cy, s.cx, s.cy); }
        screen.SelectObject(old); } }
    { ACCEL a[] = {{FVIRTKEY | FCONTROL, 'O', 101}, {FVIRTKEY | FALT | FSHIFT, VK_F4, 102}}; HACCEL h = CreateAcceleratorTable(a, 2); struct F : CFrameWnd { using CFrameWnd::m_hAccelTable; }; ((F*)f)->m_hAccelTable = h; }
    g_quiet = true; auto* p = new SpyPopup("p"); HMENU m = SampleMenu(1); AppendMenuW(m, MF_STRING, 106, L"With\tShift+X"); AppendMenuW(m, MF_STRING, 107, L"Tail\t"); p->Create(f, 100, 100, m); Pump(50); g_quiet = false; p->Windows("accelerators"); for (int i = 0; i < p->GetMenuItemCount(); ++i) { auto* b = p->GetMenuBar()->GetButton(i); printf("item %d text '%ls' class %s mode %d\n", i, (LPCWSTR)b->m_strText, b->GetRuntimeClass()->m_lpszClassName, 0); }
    p->GetMenuBar()->SetToolBarBtnText(0, L"x");
    for (int vm = 0; vm < 2; ++vm) { CMFCVisualManager::SetDefaultManager(vm ? RUNTIME_CLASS(V3) : RUNTIME_CLASS(V0)); printf("#### vm %d\n", vm);
      for (int k = 0; k < 12; ++k) { const char* n[] = {"plain", "hot", "disabled", "disabled hot", "checked", "radio", "sub", "sub hot", "tab", "default", "customize hot", "checked hot"}; Section(n[k]); SpyButton b(k == 6 || k == 7 ? -1 : 101, k == 6 || k == 7 ? m : nullptr, -1, k == 8 ? L"&File\tCtrl+X" : L"&File"); b.m_bText = TRUE; b.OnChangeParentWnd(p->GetMenuBar()); b.m_nStyle = k == 2 || k == 3 ? TBBS_DISABLED : k == 4 || k == 5 || k == 11 ? TBBS_CHECKED : 0; if (k == 5) b.SetRadio(); CRect r(0, 23, 132, 45); b.SetRect(r);
        CDC d; d.Attach(CreateEnhMetaFile(0, 0, 0, 0)); d.SelectObject(&GetGlobalData()->fontRegular); d.SetAttribDC(d.m_hDC); BOOL hot = k == 1 || k == 3 || k == 7 || k == 10 || k == 11; b.OnDraw(&d, r, nullptr, TRUE, k == 10, hot, TRUE, TRUE); HENHMETAFILE e = CloseEnhMetaFile(d.Detach()); if (g_rec) EnumEnhMetaFile(0, e, (ENHMFENUMPROC)Rec, 0, 0); Log("arrow %d,%d,%d,%d button %d,%d,%d,%d", R4(b.m_rectArrow), R4(b.m_rectButton)); } 
      Section("toolbar mode"); static CMFCToolBar tb; if (!tb.m_hWnd) { g_quiet = true; tb.Create(f, WS_CHILD | WS_VISIBLE | CBRS_TOP, 1001); g_quiet = false; } for (int k = 0; k < 6; ++k) { printf("k%d hot %d horz %d arrow %d\n", k, k & 1, k < 4, k >= 2); SpyButton b(k >= 2 ? -1 : 101, k >= 2 ? m : nullptr, -1, L"&File"); b.m_bText = TRUE; b.OnChangeParentWnd(&tb); CRect r(10, 0, 50, 22); if (k >= 4) r = CRect(0, 10, 23, 50); b.SetRect(r); CDC d; d.Attach(CreateEnhMetaFile(0, 0, 0, 0)); d.SelectObject(&GetGlobalData()->fontRegular); d.SetAttribDC(d.m_hDC); b.OnDraw(&d, r, nullptr, k < 4, FALSE, k & 1, TRUE, TRUE); HENHMETAFILE e = CloseEnhMetaFile(d.Detach()); EnumEnhMetaFile(0, e, (ENHMFENUMPROC)Rec, 0, 0); Log("arrow %d,%d,%d,%d button %d,%d,%d,%d", R4(b.m_rectArrow), R4(b.m_rectButton)); } }
}
PROBE_MAIN()
