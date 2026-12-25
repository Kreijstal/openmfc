#include "ipf.h"
struct SD2 : SDoc { using COleServerDoc::m_pDocObjectServer; using COleServerDoc::m_pInPlaceFrame; };
void Run() { Env e; g_on = false; delete e.doc; auto* doc = new SD2; e.doc = doc; e.t->AddDocument(doc); e.Load(0); g_on = true; auto* f = e.f; f->logmsg = 0; f->m_lpFrame = &e.cont;
  doc->m_pDocObjectServer = new CDocObjectServer(doc); Safe("resizechild", [&] { RECT r{0, 0, 9, 9}; long x = f->SendMessage(0x369, 0, (LPARAM)&r); L("= %ld %s", x, R(&r)); });
  Safe("inside", [&] { f->m_bInsideRecalc = TRUE; CRect p(5, 6, 70, 80), c(1, 2, 300, 200); f->RepositionFrame(p, c); f->m_bInsideRecalc = FALSE; f->Dump("inside"); }); doc->m_pDocObjectServer = nullptr;
  Safe("message, last", [&] { f->m_lpFrame = nullptr; long x = f->SendMessage(WM_SETMESSAGESTRING, 77, 0); L("= %ld last %u track %u", x, f->m_nIDLastMessage, f->m_nIDTracking); x = f->SendMessage(WM_SETMESSAGESTRING, 0, (LPARAM)L"a\nb"); L("= %ld last %u track %u", x, f->m_nIDLastMessage, f->m_nIDTracking); f->m_lpFrame = &e.cont; x = f->SendMessage(WM_SETMESSAGESTRING, 0, (LPARAM)L"a\nb"); L("= %ld last %u track %u", x, f->m_nIDLastMessage, f->m_nIDTracking); });
  Safe("remove menus", [&] { HMENU m = e.t->m_hMenuInPlaceServer; e.t->m_hMenuInPlaceServer = nullptr; L("= %d", f->BuildSharedMenu()); f->Dump("no menu"); f->DestroySharedMenu(); f->Dump("destroyed"); e.t->m_hMenuInPlaceServer = m; });
  Safe("recalc no pane", [&] { if (e.view) e.view->DestroyWindow(); CRect p(5, 6, 70, 80), c(1, 2, 300, 200); f->RepositionFrame(p, c); f->Dump("no pane"); RECT r{0, 0, 9, 9}; long x = f->SendMessage(0x369, 0, (LPARAM)&r); L("= %ld %s", x, R(&r)); });
  Safe("context help command", [&] { L("= %d", f->OnCmdMsg(ID_CONTEXT_HELP, 0, nullptr, nullptr)); }); f->m_lpFrame = nullptr; }
MAIN
