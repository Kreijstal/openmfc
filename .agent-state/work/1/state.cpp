#include "mdi.h"
// documents through a template, state saved and loaded, veto, full screen, windows dialog
static int restore = 0;
struct Doc : CDocument { DECLARE_DYNCREATE(Doc) public: static BOOL veto; BOOL OnNewDocument() override { return CDocument::OnNewDocument(); } BOOL OnOpenDocument(LPCTSTR p) override { L("OnOpenDocument %ls", wcsrchr(p, '\\') ? wcsrchr(p, '\\') + 1 : p); return TRUE; } BOOL SaveModified() override { L("SaveModified"); return !veto; } };
IMPLEMENT_DYNCREATE(Doc, CDocument) BOOL Doc::veto = FALSE;
struct View : CView { DECLARE_DYNCREATE(View) public: void OnDraw(CDC*) override {} };
IMPLEMENT_DYNCREATE(View, CView)
struct ChildF : CMDIChildWndEx { DECLARE_DYNCREATE(ChildF) };
IMPLEMENT_DYNCREATE(ChildF, CMDIChildWndEx)
struct Tool : CMFCToolBar { void PostNcDestroy() override {} };
struct Pane : CDockablePane { void PostNcDestroy() override {} };
struct F : Frame { CMDIChildWndEx* CreateDocumentWindow(LPCTSTR n, CObject* o) override { L("CreateDocumentWindow %ls", n ? wcsrchr(n, 92) : L"-"); if (!restore) return nullptr; bool l = g_log; g_log = false; CDocument* d = AfxGetApp()->OpenDocumentFile(n); g_log = l; if (!d) return nullptr; POSITION p = d->GetFirstViewPosition(); return p ? DYNAMIC_DOWNCAST(CMDIChildWndEx, d->GetNextView(p)->GetParentFrame()) : nullptr; } Tool t; Pane p; using CMDIFrameWndEx::OnWindowNew; using CMDIFrameWndEx::OnClose; void Make() { EnableDocking(CBRS_ALIGN_ANY); t.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_SIZE_DYNAMIC, CRect(1,1,1,1), 0xe800); t.EnableDocking(CBRS_ALIGN_ANY); p.Create(L"Pane", this, CRect(0, 0, 130, 100), TRUE, 701, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); p.EnableDocking(CBRS_ALIGN_ANY); }
  int OnCreate(LPCREATESTRUCT s) { if (CMDIFrameWndEx::OnCreate(s)) return -1; Make(); DockPane(&t); DockPane(&p); return 0; } DECLARE_MESSAGE_MAP() };
BEGIN_MESSAGE_MAP(F, CMDIFrameWndEx) ON_WM_CREATE() END_MESSAGE_MAP()
void Kids(Frame& f) { int n = 0; std::string s; for (HWND h = GetTopWindow(f.m_hWndMDIClient); h; h = GetNextWindow(h, GW_HWNDNEXT), ++n) { char t[60]; GetWindowTextA(h, t, 60); s += "["; s += t; s += "] "; } CWnd* a = f.MDIGetActive(); CString x; if (a) a->GetWindowText(x); int ty; f.AreMDITabs(&ty); L("  kids %d %s active '%ls' tabs %d type %d groups %d", n, s.c_str(), (LPCWSTR)x, f.GetMDITabs().m_hWnd ? f.GetMDITabs().GetTabsNum() : -1, ty, (int)f.GetMDITabGroups().GetCount()); }
void Bars(F& f) { CRect a, b, c; f.t.GetWindowRect(a); f.p.GetWindowRect(b); f.GetWindowRect(c); L("  tool vis %d float %d | pane vis %d float %d w %d | frame %s zoomed %d", f.t.IsVisible(), f.t.IsFloating(), f.p.IsVisible(), f.p.IsFloating(), b.Width(), R(c).c_str(), f.IsZoomed()); }
int main() {
    Start(); app.InitContextMenuManager(); wchar_t dir[MAX_PATH]; GetTempPathW(MAX_PATH, dir); CString p1 = CString(dir) + L"one.tst", p2 = CString(dir) + L"two.tst"; for (auto* p : {&p1, &p2}) CloseHandle(CreateFileW(*p, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0));
    auto* t = new CMultiDocTemplate(IDR, RUNTIME_CLASS(Doc), RUNTIME_CLASS(ChildF), RUNTIME_CLASS(View)); app.AddDocTemplate(t);
    for (int mode = 0; mode < 2; ++mode) {
        CMDITabInfo info; L("#### mode %d", mode);
        { g_log = false; F f; app.m_pMainWnd = &f; f.logMessages = false; f.LoadFrame(IDR); mode ? f.EnableMDITabbedGroups(TRUE, info) : f.EnableMDITabs(); f.ShowWindow(SW_SHOW); f.SetWindowPos(0, 40, 30, 800, 600, SWP_NOZORDER); g_log = true;
          CMDIChildWndEx* w = f.CreateNewWindow(p1, nullptr); L("window %d", w != nullptr); g_log = false; app.OpenDocumentFile(p2); Pump(); g_log = true; Kids(f); 
          L("window new"); g_log = false; f.OnWindowNew(); Pump(); g_log = true; Kids(f); L("send new %d", (int)f.SendMessage(WM_COMMAND, ID_WINDOW_NEW, 0)); g_log = false; Pump(); g_log = true; Kids(f);
          if (mode) { g_log = false; f.MDITabNewGroup(TRUE); Pump(); g_log = true; Kids(f); } 
          g_log = false; f.p.ShowPane(FALSE, FALSE, FALSE); f.t.FloatPane(CRect(200, 200, 260, 240)); Pump(); g_log = true; Bars(f); L("save %d", f.SaveMDIState(L"Test"));
          L("veto"); Doc::veto = TRUE; f.SendMessage(WM_CLOSE); L("window %d closing %d", f.m_hWnd != 0, f.m_bClosing); Doc::veto = FALSE; L("full"); g_log = false; f.EnableFullScreenMode(0x7999); f.ShowFullScreen(); Pump(); g_log = true; L("is %d", f.IsFullScreen()); { CRect r; f.GetWindowRect(r); L(" %s zoomed %d tool %d", R(r).c_str(), f.IsZoomed(), f.t.IsWindowVisible()); } g_log = false; f.ShowFullScreen(); Pump(); g_log = true; L("is %d", f.IsFullScreen()); Bars(f);
          L("close"); f.SendMessage(WM_CLOSE); L("window %d", f.m_hWnd != 0); g_log = false; if (f.m_hWnd) f.DestroyWindow(); Pump(); g_log = true; }
        { g_log = false; F f; app.m_pMainWnd = &f; f.logMessages = false; f.LoadFrame(IDR); mode ? f.EnableMDITabbedGroups(TRUE, info) : f.EnableMDITabs(); f.ShowWindow(SW_SHOW); Pump(); g_log = true; L("reloaded"); Bars(f); restore = 1; L("load %d", f.LoadMDIState(L"Test")); restore = 0; g_log = false; Pump(); g_log = true; Kids(f); L("load missing %d", f.LoadMDIState(L"Nothing")); g_log = false; f.SendMessage(WM_CLOSE); if (f.m_hWnd) f.DestroyWindow(); Pump(); g_log = true; }
    }
    Done();
}
