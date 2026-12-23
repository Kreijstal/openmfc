// The page list of CMFCPropertySheet: EnsureVisible and OnSendCommand are private exports.
#include "tt.h"
#include <afxpropertysheet.h>
#ifndef PH
#define PH 60
#endif
App app;
extern "C" void Ensure(void*, int) __asm__("?EnsureVisible@CMFCOutlookBarPaneList@@AEAAXH@Z");
extern "C" int Send(void*, const void*) __asm__("?OnSendCommand@CMFCOutlookBarPaneList@@EEAAHPEBVCMFCToolBarButton@@@Z");
struct Page : CMFCPropertyPage { int n; bool refuse = false; Page(int i, UINT t = 0) : n(i) { m_psp.dwSize = sizeof(m_psp); } BOOL OnKillActive() override { P("  page %d kill\n", n); return refuse ? FALSE : TRUE; } BOOL OnSetActive() override { P("  page %d set\n", n); return CMFCPropertyPage::OnSetActive(); } };
struct Sheet : CMFCPropertySheet { using CMFCPropertySheet::CMFCPropertySheet; void OnActivatePage(CPropertyPage* p) override { P("  OnActivatePage %d\n", p ? ((Page*)p)->n : -1); CMFCPropertySheet::OnActivatePage(p); }
    using CMFCPropertySheet::m_wndOutlookBar; using CMFCPropertySheet::m_wndPane1; };
struct Acc : CMFCOutlookBarPane { using CMFCToolBar::OnSendCommand; using CMFCOutlookBarPane::m_iFirstVisibleButton; using CMFCOutlookBarPane::m_iScrollOffset; using CMFCOutlookBarPane::m_btnUp; using CMFCOutlookBarPane::m_btnDown; using CMFCOutlookBarPane::m_nSize; };
static std::vector<WORD> tmpl() { std::vector<WORD> v; auto d = [&](DWORD x) { v.push_back(LOWORD(x)); v.push_back(HIWORD(x)); }; d(WS_CHILD | WS_CAPTION); d(0); v.insert(v.end(), {0, 0, 0, 150, PH, 0, 0}); for (wchar_t c : std::wstring(L"Page")) v.push_back(c); v.push_back(0); return v; }
int main() {
    Init(); Watch(8000); static Frame f; f.Create(nullptr, L"f", WS_POPUP | WS_VISIBLE, CRect(0, 0, 600, 500));
    static auto t = tmpl(); Sheet s(L"Sheet", &f); s.SetLook(CMFCPropertySheet::PropSheetLook_OutlookBar, 100); static CImageList il; il.Create(16, 16, ILC_COLOR24, 9, 1); { CClientDC dc(&f); CBitmap bm; bm.CreateCompatibleBitmap(&dc, 144, 16); il.Add(&bm, (CBitmap*)0); } s.SetIconsList(il.GetSafeHandle()); std::vector<Page*> pg; for (int i = 0; i < 9; ++i) { auto* p = new Page(i); p->m_psp.dwFlags |= PSP_DLGINDIRECT; p->m_psp.pResource = (LPCDLGTEMPLATE)t.data(); pg.push_back(p); s.AddPage(p); }
    P("create %d\n", s.Create(&f, WS_POPUP | WS_VISIBLE | WS_CAPTION, 0)); P("created\n"); s.UpdateWindow();
    auto* pane = (Acc*)(CMFCOutlookBarPane*)&s.m_wndPane1; CRect r; pane->GetClientRect(r); P("x\n");
    P("class %s pane %d count %d rect %s id %d\n", ((CObject*)pane)->GetRuntimeClass()->m_lpszClassName, pane->m_hWnd != 0, pane->GetCount(), R(r).c_str(), pane->GetDlgCtrlID());
    auto dump = [&] { P(" active %d first %d offset %d up %d/%d down %d/%d :", s.GetActiveIndex(), pane->m_iFirstVisibleButton, pane->m_iScrollOffset, pane->m_btnUp.IsWindowVisible(), pane->m_btnUp.IsWindowEnabled(), pane->m_btnDown.IsWindowVisible(), pane->m_btnDown.IsWindowEnabled()); for (int i = 0; i < pane->GetCount(); ++i) { auto* b = pane->GetButton(i); P(" %x%s%s", b->m_nID, b->m_nStyle & TBBS_CHECKED ? "*" : "", R(b->Rect()).c_str()); } P("\n"); };
    dump();
    for (int i : {3, 8, 0, 8, 8}) { P("send %d\n", i); int r2; TR(r2 = pane->OnSendCommand(pane->GetButton(i))); P("=%d\n", r2); dump(); }
    P("null\n"); CMFCToolBarButton other(77, 0), same(pane->GetButton(2)->m_nID, 0); P("foreign %d\n", pane->OnSendCommand(&other)); dump(); P("same id %d\n", pane->OnSendCommand(&same)); dump();
    pg[s.GetActiveIndex()]->refuse = true; P("refused %d\n", pane->OnSendCommand(pane->GetButton(5))); dump(); pg[s.GetActiveIndex()]->refuse = false;
    for (int i : {0, 8, 7, 6, 5, 4, 2, 1, 0, 1, 2, 3, 4, 5, 8, 0, 6, 1, 5, 2, 8}) { P("ensure %d\n", i); trace = true; Ensure(pane, i); trace = false; dump(); }
    s.SetActivePage(8); P("set active page\n"); dump(); s.SetActivePage(0); dump();
    s.DestroyWindow(); DONE;
}
