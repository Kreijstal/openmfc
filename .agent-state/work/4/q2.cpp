#include "srv.h"
#include "ctx.h"
void Run() {
  Ctx c(0); auto* it = c.it; auto quiet = [&](auto f) { bool on = g_on; g_on = false; f(); g_on = on; }; quiet([&] { it->CreateNewItem(kClass); });
  g.noLink = false; auto* li = new Item(c.doc); quiet([&] { li->CreateNewItem(kClass2); }); g.noLink = true; auto* st = new Item(c.doc); g.misc = OLEMISC_STATIC; quiet([&] { st->CreateNewItem(kClass, OLERENDER_NONE); }); new Item(c.doc);
  Safe("title", [&] { c.doc->SetTitle(L"new title"); });
  Safe("path", [&] { c.doc->SetPathName(L"C:\\a\\b.c", FALSE); });
  Safe("path same", [&] { c.doc->SetPathName(L"C:\\a\\b.c", FALSE); });
  { auto* x = new Item(c.doc); quiet([&] { c.doc->SetTitle(L"T2"); }); g.misc = 0; Safe("create", [&] { x->CreateNewItem(kClass, OLERENDER_NONE); }); }
  AfxGetApp()->m_pszAppName = L"Nice"; Safe("path 2", [&] { c.doc->SetPathName(L"C:\\a\\d.c", FALSE); });
  { COleDataSource s; Safe("ds drag", [&] { L("%lu", s.DoDragDrop()); }); Safe("ds drag rect", [&] { CRect r(0,0,1,1); L("%lu", s.DoDragDrop(3, &r)); }); Safe("ds drag", [&] { COleDropSource d; L("%lu", s.DoDragDrop(3, nullptr, &d)); });}
}
MAIN
