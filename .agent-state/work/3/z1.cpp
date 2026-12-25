#include "fx.h"
bool on = false; int depth = 0; void L(const char* f, ...) { if (!on) return; std::printf("%*s", 2 + depth * 2, ""); va_list a; va_start(a, f); std::vprintf(f, a); va_end(a); } struct D { D() { ++depth; } ~D() { --depth; } };
struct Look : CMFCVisualManager { DECLARE_DYNCREATE(Look) static BOOL own; BOOL IsOwnerDrawCaption() override { return own; } BOOL OnSetWindowRegion(CWnd*, CSize s) override { L("region %dx%d\n", s.cx, s.cy); return FALSE; } }; BOOL Look::own = FALSE; IMPLEMENT_DYNCREATE(Look, CMFCVisualManager)
struct Frame : CFrameWndEx { void PostNcDestroy() override {} using CFrameWndEx::m_Impl; using CFrameWndEx::m_bWasMaximized; using CFrameWndEx::m_bIsMinimized;
  COleClientItem* GetInPlaceActiveItem() override { L("GetInPlaceActiveItem\n"); return CFrameWndEx::GetInPlaceActiveItem(); }
  void RecalcLayout(BOOL b) override { L("RecalcLayout %d\n", b); D d; CFrameWndEx::RecalcLayout(b); } void AdjustDockingLayout(HDWP h) override { L("AdjustDockingLayout\n"); D d; CFrameWndEx::AdjustDockingLayout(h); }
  void AdjustClientArea() override { L("AdjustClientArea\n"); D d; CFrameWndEx::AdjustClientArea(); } void ActiveItemRecalcLayout() { }
  LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_SIZE) { L("size %d %d,%d\n", (int)w, LOWORD(l), HIWORD(l)); D d; LRESULT r = CFrameWndEx::WindowProc(m, w, l); L("max %d min %d\n", m_bWasMaximized, m_bIsMinimized); return r; } return CFrameWndEx::WindowProc(m, w, l); } };
int main() {
    Start(L"Z1Test"); CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(Look));
    for (int own = 0; own < 2; ++own) for (int view = 0; view < 2; ++view) { Look::own = own; P("own %d view %d\n", own, view); Frame f; CWnd v; theApp.m_pMainWnd = &f; f.Create(nullptr, L"F", WS_OVERLAPPEDWINDOW, CRect(50, 60, 450, 360)); if (view) v.Create(L"STATIC", L"v", WS_CHILD | WS_VISIBLE, CRect(0, 0, 50, 40), &f, AFX_IDW_PANE_FIRST);
        f.EnableDocking(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); PumpAll(); on = true; P("recalc\n"); f.RecalcLayout(TRUE); P("send\n"); for (WPARAM w : {SIZE_RESTORED, SIZE_MAXIMIZED, SIZE_MAXIMIZED, SIZE_RESTORED, SIZE_RESTORED, SIZE_MINIMIZED, SIZE_MAXIMIZED, SIZE_MINIMIZED, SIZE_RESTORED, SIZE_MAXSHOW}) f.SendMessage(WM_SIZE, w, MAKELPARAM(300, 200));
        P("pos\n"); f.SetWindowPos(nullptr, 0, 0, 380, 280, SWP_NOMOVE | SWP_NOZORDER); P("max\n"); f.ShowWindow(SW_MAXIMIZE); P("rest\n"); f.ShowWindow(SW_RESTORE); P("min\n"); f.ShowWindow(SW_MINIMIZE); P("rest\n"); f.ShowWindow(SW_RESTORE); on = false; f.DestroyWindow(); }
    { Frame f; CMFCRibbonBar r; CMFCRibbonStatusBar s; theApp.m_pMainWnd = &f; f.Create(nullptr, L"F", WS_OVERLAPPEDWINDOW, CRect(50, 60, 450, 360)); r.Create(&f); s.Create(&f); P("ribbon %d status %d\n", f.m_Impl.*(&ImplPeek::m_pRibbonBar) == &r, f.m_Impl.*(&ImplPeek::m_pRibbonStatusBar) == &s); f.AddPane(&s); P("ribbon %d status %d\n", f.m_Impl.*(&ImplPeek::m_pRibbonBar) == &r, f.m_Impl.*(&ImplPeek::m_pRibbonStatusBar) == &s); f.DestroyWindow(); }
    CMFCVisualManager::SetDefaultManager(nullptr); End();
}
