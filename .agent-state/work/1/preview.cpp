#include "mdi.h"
struct Bar : CMFCMenuBar { void PostNcDestroy() override {} };
struct Rib : CMFCRibbonBar { Rib(BOOL c) : CMFCRibbonBar(c) {} using CMFCRibbonBar::m_bIsPrintPreview; using CMFCRibbonBar::m_bPrintPreviewMode; void PostNcDestroy() override {} };
struct Tool : CMFCToolBar { void PostNcDestroy() override {} };
struct Pane : CDockablePane { void PostNcDestroy() override {} };
struct Doc : CDocument {}; struct View : CView { void OnDraw(CDC*) override {} void PostNcDestroy() override {} };
struct PFrame : CFrameWndEx { void PostNcDestroy() override {} };
void S(Frame& f, const char* w, Tool& t, Pane& p, Bar& b, Rib& r) { CRect m(0,0,0,0); ::GetWindowRect(f.m_hWndMDIClient, m); f.ScreenToClient(m); L("%s: preview %d frame %d mdi %s vis %d id %x | tool %d pane %d bar %d rib %d | tab %d | menu %d accel %d | menubaravail %d first %x saved %x", w, f.IsPrintPreview(), f.m_pPrintPreviewFrame == &f ? 2 : f.m_pPrintPreviewFrame != nullptr, R(m).c_str(), ::IsWindowVisible(f.m_hWndMDIClient), GetDlgCtrlID(f.m_hWndMDIClient), t.IsWindowVisible(), p.IsWindowVisible(), b.m_hWnd ? b.IsWindowVisible() : -1, r.m_hWnd ? r.IsWindowVisible() : -1, f.GetMDITabs().m_hWnd ? ::IsWindowVisible(f.GetMDITabs()) : -1, ::GetMenu(f) != 0, f.m_hAccelTable != 0, f.IsMenuBarAvailable(), 0, 0); }
LRESULT CALLBACK Hook(int c, WPARAM w, LPARAM l) { auto* m = (MSG*)l; if (c >= 0 && m->message == AFX_WM_POSTSETPREVIEWFRAME && w) L("posted AFX_WM_POSTSETPREVIEWFRAME %d %d", (int)m->wParam, (int)m->lParam); return CallNextHookEx(0, c, w, l); }
int main() {
    Start(); SetWindowsHookExW(WH_GETMESSAGE, Hook, nullptr, GetCurrentThreadId());
    for (int kind = 0; kind < 4; ++kind) { 
        L("######## kind %d", kind); g_log = false; Frame f; Bar b; Rib r(kind == 2); Tool t; Pane p; app.m_pMainWnd = &f; f.logMessages = false; f.LoadFrame(IDR); f.EnableDocking(CBRS_ALIGN_ANY); if (kind == 1) { b.Create(&f); b.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&b); } if (kind >= 2) r.Create(&f);
        t.CreateEx(&f, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_SIZE_DYNAMIC, CRect(1,1,1,1), 0xe800); t.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&t); p.Create(L"Pane", &f, CRect(0, 0, 100, 100), TRUE, 701, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); p.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&p); f.ShowWindow(SW_SHOW); if (kind == 1) f.EnableMDITabs(); Child c; c.Open(f, L"one"); Pump(); g_log = true;
        S(f, "before", t, p, b, r); CPrintPreviewState st; st.nIDMainPane = AFX_IDW_PANE_FIRST; L("state %x bars %lx", st.nIDMainPane, st.dwStates); L("on"); f.OnSetPreviewMode(TRUE, &st); L("state hmenu %d bars %lx accel %d", st.hMenu != 0, st.dwStates, st.hAccelTable != 0); S(f, "on", t, p, b, r); Pump(); S(f, "pumped", t, p, b, r); L("again"); f.OnSetPreviewMode(TRUE, &st); S(f, "again", t, p, b, r);
        L("off"); f.OnSetPreviewMode(FALSE, &st); S(f, "off", t, p, b, r); Pump(); S(f, "pumped", t, p, b, r); L("post %d %d", (int)f.SendMessage(AFX_WM_POSTSETPREVIEWFRAME, TRUE, 0), (int)f.SendMessage(AFX_WM_POSTSETPREVIEWFRAME, FALSE, 0)); S(f, "posted", t, p, b, r);
        g_log = false; c.DestroyWindow(); f.DestroyWindow(); g_log = true; }
    g_log = false; Done();
}
