#include "ip.h"
int main() { Init(); auto p = [](const char* w) { printf("%s %d\n", w, AfxOleCanExitApp()); }; p("start"); { Setup s(0); p("setup"); COleFrameHook* h = new COleFrameHook(mainFrame, s.item); p("hook"); IOleInPlaceFrame* f; h->ExternalQueryInterface(&IID_IOleInPlaceFrame, (void**)&f); p("ext ref"); f->Release(); h->InternalRelease(); p("hook gone");
 s.item->DoVerb(OLEIVERB_SHOW, s.view); p("active"); s.item->DeactivateUI(); p("ui off"); s.item->Close(); p("closed"); s.srv.site.Release(); p("site"); delete s.item; p("item gone");  p("doc gone"); }
 { COleDocument* d = new Doc; p("doc"); COleClientItem* i = new COleClientItem(d); p("item"); delete i; p("gone"); delete d; p("doc gone"); } Done(); }
