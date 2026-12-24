#pragma once
#include "sd.h"
struct Bed { Fixture f; Doc* d; IOleObject* o; IOleInPlaceObject* ip; IPersistStorage* ps; Sink sink; DWORD ck = 0;
  Bed(bool site = true, bool init = true, bool advise = true) { g_on = false; d = f.Make(); o = &d->m_xOleObject; ip = &d->m_xOleInPlaceObject; ps = &d->m_xPersistStorage; o->AddRef(); if (init) ps->InitNew(f.stg); if (site) o->SetClientSite(&f.site); d->GetEmbeddedItem(); if (advise) o->Advise(&sink, &ck); d->SetModifiedFlag(FALSE); f.site.persist = ps; f.site.storage = f.stg; g_on = true; }
  bool Alive() { return Doc::last == d; }
  void St(const char* n) { if (Alive()) d->State(n); else L("%s: deleted", n); f.site.Refs(); }
  void End() { g_on = false; g_depth = 0; if (Alive()) { d->SetModifiedFlag(FALSE); d->m_bAutoDelete = TRUE; o->Close(OLECLOSE_NOSAVE); } if (Alive()) o->Release(); g_on = true; IPFrame::s_failbars = IPFrame::s_failmenu = false; } };
