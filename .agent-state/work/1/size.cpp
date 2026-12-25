#include "mdi.h"
struct VM : CMFCVisualManager { DECLARE_DYNCREATE(VM) public: static BOOL owner; BOOL IsOwnerDrawCaption() override { return owner; }
  BOOL OnSetWindowRegion(CWnd* w, CSize s) override { L("OnSetWindowRegion %dx%d", s.cx, s.cy); return FALSE; }
  BOOL OnNcPaint(CWnd* w, const CObList& l, CRect r) override { L("OnNcPaint buttons %d %s", (int)l.GetCount(), R(r).c_str()); return TRUE; } 
  void OnActivateApp(CWnd* w, BOOL b) override { L("vm OnActivateApp %d", b); } BOOL OnNcActivate(CWnd* w, BOOL b) override { L("vm OnNcActivate %d", b); return FALSE; } };
IMPLEMENT_DYNCREATE(VM, CMFCVisualManager) BOOL VM::owner = FALSE;
struct F : Frame { using CMDIFrameWndEx::OnSize; LRESULT DefWindowProc(UINT m, WPARAM w, LPARAM l) override { if (g_log && !Quiet(m)) L("def %s", MsgName(m)); return CMDIFrameWndEx::DefWindowProc(m, w, l); } 
 void State() { L("  = max %d min %d", m_bWasMaximized, m_bIsMinimized); } };
int main() {
    Start(); F f; app.m_pMainWnd = &f; g_log = false; f.LoadFrame(IDR); f.ShowWindow(SW_SHOWNORMAL); Pump(); g_log = true; f.logMessages = false;
    for (int owner = 0; owner < 2; ++owner) for (int hidden = 0; hidden < 2; ++hidden) {
        L("==== owner %d hidden %d", owner, hidden); VM::owner = owner; CMFCVisualManager::SetDefaultManager(owner ? RUNTIME_CLASS(VM) : nullptr); if (hidden) f.ShowWindow(SW_HIDE); else f.ShowWindow(SW_SHOW); Pump();
        for (int wasmax = 0; wasmax < 2; ++wasmax) for (int min = 0; min < 2; ++min) for (UINT t = 0; t < 5; ++t) { f.m_bWasMaximized = wasmax; f.m_bIsMinimized = min; L("type %u wasmax %d min %d", t, wasmax, min); { In i; f.OnSize(t, 300, 200); } f.State(); }
        for (int wasmax = 0; wasmax < 2; ++wasmax) { f.m_bWasMaximized = wasmax; f.m_bIsMinimized = 0; L("zero size"); { In i; f.OnSize(0, 0, 0); } f.State(); }
        f.m_bClosing = TRUE; L("closing"); { In i; f.OnSize(0, 300, 200); } f.State(); f.m_bClosing = FALSE;
    }
    VM::owner = TRUE; f.ShowWindow(SW_SHOW); f.logMessages = true; Pump(); L("==== real"); 
    L("size"); f.SetWindowPos(0, 0, 0, 700, 500, SWP_NOMOVE | SWP_NOZORDER); L("move"); f.SetWindowPos(0, 10, 10, 0, 0, SWP_NOSIZE | SWP_NOZORDER); L("frame"); f.SetWindowPos(0, 10, 10, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_FRAMECHANGED);
    L("max"); f.ShowWindow(SW_MAXIMIZE); f.State(); L("restore"); f.ShowWindow(SW_RESTORE); f.State(); L("min"); f.ShowWindow(SW_MINIMIZE); f.State(); L("restore"); f.ShowWindow(SW_RESTORE); f.State(); 
    L("text"); f.SetWindowText(L"new"); 
    CRect c = f.m_Impl.HasRegion() ? CRect(1,1,1,1) : CRect(0,0,0,0); L("rgn %d", c.left); L("UpdateCaption"); f.UpdateCaption(); Done();
}
