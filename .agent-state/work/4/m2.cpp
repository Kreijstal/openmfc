#include "mdi.h"
struct MF : Frame { using CMDIFrameWndEx::m_hmenuWindow; int lg = 0; BOOL ret = -1; CMFCMenuBar mb; HMENU other = 0;
  const char* M(HMENU h) { return !h ? "null" : h == bar.GetSafeHmenu() ? "bar" : h == win.GetSafeHmenu() ? "win" : h == other ? "other" : mb.GetSafeHwnd() && h == mb.GetDefaultMenu() ? "mbdefault" : "?"; }
  BOOL OnSetMenu(HMENU h) override { BOOL r = CMDIFrameWndEx::OnSetMenu(h); if (lg) L("  OnSetMenu %s = %d", M(h), r); return r; }
  HMENU GetWindowMenuPopup(HMENU h) override { HMENU r = CMDIFrameWndEx::GetWindowMenuPopup(h); if (lg) L("  GetWindowMenuPopup %s = %s", M(h), M(r)); return r; } 
  void OnUpdateFrameMenu(HMENU h) override { if (lg) L("  OnUpdateFrameMenu %s", M(h)); CMDIFrameWndEx::OnUpdateFrameMenu(h); }
  int OnCreate(LPCREATESTRUCT c) { int r = CMDIFrameWndEx::OnCreate(c); if (useBar) { L("bar %d", mb.Create(this, WS_CHILD | WS_VISIBLE | CBRS_TOP)); mb.EnableDocking(CBRS_ALIGN_ANY); } return r; } bool useBar = false; DECLARE_MESSAGE_MAP() };
BEGIN_MESSAGE_MAP(MF, Frame) ON_WM_CREATE() END_MESSAGE_MAP()
START
for (int v = 0; v < 2; ++v) { L("#### %d", v); MF f; f.useBar = v; f.Open(TRUE, 1000, 700); if (v) { f.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&f.mb); f.RecalcLayout(); Pump(); } f.EnableMDITabs(TRUE, FALSE); HMENU o = f.other = CreateMenu(), op = CreatePopupMenu(); AppendMenu(op, MF_STRING, 7, L"x"); AppendMenu(o, MF_POPUP, (UINT_PTR)op, L"P"); AppendMenu(o, MF_STRING, 9, L"y");
  f.lg = 1; HWND c = f.m_hWndMDIClient; auto St = [&](const char* w) { L(" %s: GetMenu %s, count %d, hmenuWindow %s mbcount %d", w, f.M(::GetMenu(f)), GetMenuItemCount(f.win), f.M(f.m_hmenuWindow), f.mb.GetSafeHwnd() ? f.mb.GetCount() : -1); };
  St("start"); L("refresh"); LRESULT r = ::SendMessage(c, WM_MDIREFRESHMENU, 0, 0); L(" = %s", f.M((HMENU)r)); St("after");
  L("open doc"); Child* a = new Child("A"); a->Open(f); Pump(); St("after"); L("refresh"); r = ::SendMessage(c, WM_MDIREFRESHMENU, 0, 0); L(" = %s", f.M((HMENU)r)); 
  L("setmenu other,op"); r = ::SendMessage(c, WM_MDISETMENU, (WPARAM)o, (LPARAM)op); L(" = %s", f.M((HMENU)r)); St("after"); L(" op items %d", GetMenuItemCount(op));
  L("setmenu null,null"); r = ::SendMessage(c, WM_MDISETMENU, 0, 0); L(" = %s", f.M((HMENU)r)); St("after");
  L("setmenu null,win"); r = ::SendMessage(c, WM_MDISETMENU, 0, (LPARAM)f.win.m_hMenu); L(" = %s", f.M((HMENU)r)); St("after");
  L("setmenu bar,win"); r = ::SendMessage(c, WM_MDISETMENU, (WPARAM)f.bar.m_hMenu, (LPARAM)f.win.m_hMenu); L(" = %s", f.M((HMENU)r)); St("after"); 
  L("close"); a->SendMessage(WM_CLOSE); Pump(); St("closed"); f.lg = 0; f.DestroyWindow(); }
FINISH
