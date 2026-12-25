#include "srv.h"
#include "ctx.h"
void Run() { for (int mode = 0; mode < 2; ++mode) { Ctx c(mode); auto* it = c.it; g_on = false; it->CreateNewItem(kClass); g.activate = true; auto p = [&](const char* n) { printf("%s: main %d child %d\n", n, !!c.main->m_pNotifyHook, !!c.frame->m_pNotifyHook); };
  it->DoVerb(0, c.view); p("ip"); g.ui = true; it->DoVerb(0, c.view); p("ui"); it->DeactivateUI(); p("ui off"); it->Deactivate(); p("ip off"); g.ui = false; it->Release(); }
  { Ctx c(0); auto* it = c.it; auto* v = c.view; g_on = false; it->CreateNewItem(kClass); g_on = true; g.activate = false;
    Safe("show item no view, hidden", [&] { c.main->ShowWindow(SW_HIDE); it->OnShowItem(); L("visible %d", c.main->IsWindowVisible()); it->State(); });
    Doc d2; auto* i2 = new Item(&d2); Safe("show item doc without view", [&] { i2->OnShowItem(); }); }
  // clipboard formats, each alone
  auto put = [](UINT f) { OpenClipboard(nullptr); EmptyClipboard(); if (f == CF_BITMAP) SetClipboardData(f, CreateBitmap(4, 4, 1, 1, nullptr)); else if (f == CF_PALETTE) { LOGPALETTE lp{0x300, 1}; SetClipboardData(f, CreatePalette(&lp)); } else if (f == CF_ENHMETAFILE) { HDC e = CreateEnhMetaFileW(nullptr, nullptr, nullptr, nullptr); Rectangle(e, 0, 0, 5, 5); SetClipboardData(f, CloseEnhMetaFile(e)); } else SetClipboardData(f, GlobalAlloc(GHND, 100)); CloseClipboard(); };
  g_objs.clear();
  for (UINT f = 1; f < 18; ++f) { if (f == CF_METAFILEPICT) continue; put(f); printf("%u: %d %d\n", f, COleClientItem::CanPaste(), COleClientItem::CanPasteLink()); }
  for (auto n : {L"Embedded Object", L"Embed Source", L"Link Source", L"Object Descriptor", L"Link Source Descriptor", L"FileName", L"FileNameW", L"OwnerLink", L"ObjectLink", L"Native", L"Rich Text Format", L"DataObject", L"Custom Link Source", L"FileGroupDescriptorW", L"Shell IDList Array", L"UniformResourceLocatorW", L"Ole Private Data", L"RichEdit Text and Objects"}) { put(RegisterClipboardFormatW(n)); printf("%S: %d %d\n", n, COleClientItem::CanPaste(), COleClientItem::CanPasteLink()); }
  OpenClipboard(nullptr); EmptyClipboard(); for (auto n : {L"OwnerLink", L"Native"}) SetClipboardData(RegisterClipboardFormatW(n), GlobalAlloc(GHND, 100)); CloseClipboard(); printf("ole1: %d %d\n", COleClientItem::CanPaste(), COleClientItem::CanPasteLink());
}
MAIN
