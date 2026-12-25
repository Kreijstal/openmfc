#include "mdi.h"
struct F : Frame { BOOL CreateClient(LPCREATESTRUCT s, CMenu* m) override { V("CreateClient cs %d menu %d", s != nullptr, m != nullptr); return CMDIFrameWndEx::CreateClient(s, m); } };
int main() {
    Start(); F f; app.m_pMainWnd = &f; g_log = false; f.logMessages = false; f.LoadFrame(IDR); f.ShowWindow(SW_SHOWNORMAL); f.SetWindowPos(0, 100, 60, 500, 400, SWP_NOZORDER); Pump(); g_log = true;
    CRect r(10, 20, 200, 300); L("calc 0"); ((CWnd&)f.m_wndClientArea).CalcWindowRect(r, 0); L("%s", R(r).c_str()); r = CRect(10, 20, 200, 300); L("calc 1"); ((CWnd&)f.m_wndClientArea).CalcWindowRect(r, 1); L("%s", R(r).c_str());
    L("recalc"); f.RecalcLayout(); f.EnableMDITabs(); L("tabs, recalc"); f.RecalcLayout(); Child c; g_log = false; c.Open(f, L"x"); Pump(); g_log = true; L("child, recalc"); f.RecalcLayout(); 
    L("calc 0"); r = CRect(10, 20, 200, 300); ((CWnd&)f.m_wndClientArea).CalcWindowRect(r, 0); L("%s", R(r).c_str()); 
    { F g; app.m_pMainWnd = &g; g.m_bDoSubclass = FALSE; L("no subclass"); g.logMessages = false; g.LoadFrame(IDR); L("client %d", g.m_wndClientArea.m_hWnd != 0); L("recalc"); g.RecalcLayout(); CRect q; GetWindowRect(g.m_hWndMDIClient, q); L("%s", R(q).c_str()); g_log = false; g.DestroyWindow(); g_log = true; }
    { F g; app.m_pMainWnd = &g; L("before window"); g.AdjustClientArea(); g.RecalcLayout(); g.AdjustDockingLayout(nullptr); L("mdi %d", (int)(INT_PTR)g.MDIGetActive()); }
    g_log = false; Done();
}
