#include "ipf.h"
void Run() {
  Safe("ctor", [&] { auto* f = new IPF; f->Dump("new"); L("class %s size %d", f->GetRuntimeClass()->m_lpszClassName, (int)sizeof(COleIPFrameWnd)); L("style"); delete f; });
  Env e; 
  Safe("load", [&] { e.Load(0); });
  Safe("load again bad id", [&] { auto* f = new IPF; CCreateContext c{}; c.m_pCurrentDoc = e.doc; BOOL b = f->LoadFrame(12345, WS_CHILD | WS_BORDER | WS_CLIPSIBLINGS, &e.host, &c); L("= %d", b); });
  Safe("null ctx", [&] { auto* f = new IPF; BOOL b = f->LoadFrame(0, WS_CHILD, &e.host, nullptr); L("= %d", b); if (b) f->Dump("null ctx"); });
  Safe("bars", [&] { L("%d %d", e.f->OnCreateControlBars((CFrameWnd*)nullptr, (CFrameWnd*)nullptr), e.f->OnCreateControlBars((CWnd*)nullptr, (CWnd*)nullptr)); });
  Safe("base bars", [&] { L("%d", e.f->COleIPFrameWnd::OnCreateControlBars((CWnd*)nullptr, (CWnd*)nullptr)); L("%d", e.f->COleIPFrameWnd::OnCreateControlBars((CWnd*)&e.host, (CWnd*)&e.host)); L("%d", e.f->COleIPFrameWnd::OnCreateControlBars((CFrameWnd*)nullptr, (CFrameWnd*)nullptr)); });
  Safe("reposition", [&] { e.f->RepositionFrame(CRect(20, 20, 120, 90), CRect(0, 0, 1000, 1000)); e.f->Dump("pos"); });
  Safe("reposition clip", [&] { e.f->RepositionFrame(CRect(20, 20, 120, 90), CRect(30, 30, 80, 70)); e.f->Dump("pos"); });
  Safe("reposition null clip", [&] { e.f->RepositionFrame(CRect(25, 25, 120, 90), nullptr); e.f->Dump("pos"); });
  Safe("reposition clip outside", [&] { e.f->RepositionFrame(CRect(20, 20, 120, 90), CRect(200, 200, 300, 300)); e.f->Dump("pos"); });
  Safe("reposition null pos", [&] { e.f->RepositionFrame(nullptr, CRect(0, 0, 500, 500)); e.f->Dump("pos"); });
  Safe("reposition", [&] { e.f->RepositionFrame(CRect(20, 20, 120, 90), CRect(0, 0, 1000, 1000)); });
  Safe("recalc", [&] { e.f->RecalcLayout(); e.f->Dump("recalc"); }); 
  Safe("recalc 0", [&] { e.f->RecalcLayout(FALSE); });
  Safe("size", [&] { e.f->SetWindowPos(nullptr, 5, 5, 200, 200, SWP_NOZORDER); e.f->Dump("size"); });
  Safe("size direct", [&] { e.f->OnSize(0, 10, 10); });
  Safe("size minimized", [&] { e.f->OnSize(SIZE_MINIMIZED, 0, 0); });
  Safe("resizechild", [&] { RECT r{-10, -10, 150, 100}; L("%d", (int)e.f->SendMessage(0x369, 0, (LPARAM)&r)); e.f->Dump("resizechild"); });
  Safe("resizechild w", [&] { RECT r{-10, -10, 150, 100}; L("%d", (int)e.f->SendMessage(0x369, 7, (LPARAM)&r)); });
  Safe("recalcparent", [&] { RECT r{-10, -10, 150, 100}; L("%d", (int)e.f->SendMessage(0x368, 0, (LPARAM)&r)); e.f->Dump("recalcparent"); });
  Safe("recalcparent 0", [&] { L("%d", (int)e.f->SendMessage(0x368, 0, 0)); e.f->Dump("recalcparent"); });
  Safe("recalcparent view", [&] { RECT r{-10, -10, 150, 100}; L("%d", (int)e.f->SendMessage(0x368, (WPARAM)e.view->m_hWnd, (LPARAM)&r)); });
  Safe("request", [&] { RECT r{1, 2, 3, 4}; e.f->BaseRequest(&r); });
  Safe("inside recalc", [&] { e.f->m_bInsideRecalc = TRUE; RECT r{1, 2, 3, 4}; e.f->SendMessage(0x368, 0, (LPARAM)&r); e.f->SendMessage(0x369, 0, (LPARAM)&r); e.f->RecalcLayout(); e.f->RepositionFrame(&r, &r); e.f->m_bInsideRecalc = FALSE; });
  Safe("menu", [&] { L("in place menu %d", e.f->GetInPlaceMenu() != nullptr); L("= %d", e.f->BuildSharedMenu()); e.f->Dump("menu"); });
  Safe("build", [&] { e.f->m_lpFrame = &e.cont; L("= %d", e.f->BuildSharedMenu()); e.f->Dump("menu"); if (e.f->m_hSharedMenu) DumpMenu(e.f->m_hSharedMenu, "shared"); auto& w = e.f->m_menuWidths; L("%ld %ld %ld %ld %ld %ld", w.width[0], w.width[1], w.width[2], w.width[3], w.width[4], w.width[5]); });
  Safe("destroy menu", [&] { e.f->DestroySharedMenu(); e.f->Dump("menu"); });
  Safe("destroy menu", [&] { e.f->m_lpFrame = &e.cont; e.f->DestroySharedMenu(); e.f->Dump("menu"); });
  e.cont.insert = E_FAIL; Safe("build fails", [&] { e.f->m_lpFrame = &e.cont; L("= %d", e.f->BuildSharedMenu()); e.f->Dump("menu"); }); e.cont.insert = S_OK;
  Safe("no menu", [&] { HMENU m = e.t->m_hMenuInPlaceServer; e.t->m_hMenuInPlaceServer = nullptr; e.f->m_lpFrame = &e.cont; L("%d", e.f->GetInPlaceMenu() != nullptr); L("= %d", e.f->BuildSharedMenu()); e.f->Dump("menu"); if (e.f->m_hSharedMenu) DumpMenu(e.f->m_hSharedMenu, "shared"); e.f->DestroySharedMenu(); e.t->m_hMenuInPlaceServer = m; });
  Safe("message string", [&] { e.f->m_lpFrame = &e.cont; L("%d", (int)e.f->SendMessage(WM_SETMESSAGESTRING, 0, (LPARAM)L"hello")); L("%d", (int)e.f->SendMessage(WM_SETMESSAGESTRING, AFX_IDS_IDLEMESSAGE, 0)); L("%d", (int)e.f->SendMessage(WM_SETMESSAGESTRING, 0xE100, 0)); L("%d", (int)e.f->SendMessage(WM_SETMESSAGESTRING, 0, 0)); L("last %d track %d", e.f->m_nIDLastMessage, e.f->m_nIDTracking); L("popmsg %d", (int)e.f->SendMessage(WM_POPMESSAGESTRING, AFX_IDS_IDLEMESSAGE, 0)); e.f->m_lpFrame = nullptr; });
  Safe("message string no frame", [&] { L("%d", (int)e.f->SendMessage(WM_SETMESSAGESTRING, 0, (LPARAM)L"hello")); });
  Safe("idle", [&] { L("%d", (int)e.f->SendMessage(WM_IDLEUPDATECMDUI, 1, 0)); }); Safe("idle", [&] { L("%d", (int)e.f->SendMessage(WM_IDLEUPDATECMDUI, 0, 0)); });
  Safe("barcheck", [&] { L("%d", e.f->OnBarCheck(AFX_IDW_TOOLBAR)); L("cmd %d", e.f->OnCmdMsg(ID_VIEW_TOOLBAR, CN_COMMAND, nullptr, nullptr)); L("cmd %d", e.f->OnCmdMsg(ID_VIEW_STATUS_BAR, CN_COMMAND, nullptr, nullptr)); struct UI : CCmdUI { void Enable(BOOL b) override { L("Enable %d", b); m_bEnableChanged = TRUE; } void SetCheck(int n) override { L("SetCheck %d", n); } } ui; ui.m_nID = ID_VIEW_TOOLBAR; L("upd %d", e.f->OnCmdMsg(ID_VIEW_TOOLBAR, CN_UPDATE_COMMAND_UI, &ui, nullptr)); ui.m_nID = 0xE804; L("upd %d", e.f->OnCmdMsg(0xE804, CN_UPDATE_COMMAND_UI, &ui, nullptr)); L("%d", e.f->OnCmdMsg(0xE804, CN_COMMAND, nullptr, nullptr)); });
  Safe("context help", [&] { e.f->OnContextHelp(); L("help %d", e.f->m_bHelpMode); e.f->m_lpFrame = &e.cont; e.f->OnContextHelp(); L("help %d", e.f->m_bHelpMode); e.f->m_lpFrame = nullptr; });
  Safe("pretranslate", [&] { MSG m{e.view->m_hWnd, WM_KEYDOWN, 'A', 1}; L("%d", e.f->PreTranslateMessage(&m)); e.f->m_lpFrame = &e.cont; L("%d", e.f->PreTranslateMessage(&m)); e.cont.accel = S_OK; L("%d", e.f->PreTranslateMessage(&m)); MSG m2{e.view->m_hWnd, WM_MOUSEMOVE, 0, 0}; L("%d", e.f->PreTranslateMessage(&m2)); MSG m3{e.view->m_hWnd, WM_CHAR, 'A', 1}; L("%d", e.f->PreTranslateMessage(&m3)); MSG m4{e.view->m_hWnd, WM_SYSKEYDOWN, VK_F4, 1}; L("%d", e.f->PreTranslateMessage(&m4)); MSG m5{e.view->m_hWnd, WM_KEYUP, 'A', 1}; L("%d", e.f->PreTranslateMessage(&m5)); ACCEL a{FVIRTKEY, 'Z', 100}; e.f->m_frameInfo.haccel = CreateAcceleratorTableW(&a, 1); e.f->m_frameInfo.cAccelEntries = 1; e.f->m_frameInfo.cb = sizeof(OLEINPLACEFRAMEINFO); L("%d", e.f->PreTranslateMessage(&m)); m.wParam = 'Z'; L("%d", e.f->PreTranslateMessage(&m)); e.cont.accel = S_FALSE; L("%d", e.f->PreTranslateMessage(&m)); e.f->m_lpFrame = nullptr; });
  Safe("border", [&] { e.f->Borders(); });
  Safe("destroy", [&] { e.f->m_lpFrame = &e.cont; e.f->m_lpDocFrame = &e.cont2; e.f->DestroyWindow(); L("refs %ld %ld", e.cont.refs, e.cont2.refs); });
}
MAIN
