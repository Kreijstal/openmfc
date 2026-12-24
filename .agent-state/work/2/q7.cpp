#include "bed.h"
MAIN({ for (int k = 0; k < 8; ++k) { bool comp = k & 1; bool emb = !(k & 2); bool site = !(k & 4); L("--- compound%d embedded%d site%d", comp, emb, site); Bed b(site); g_on = false; b.d->EnableCompoundFile(comp); b.ps->HandsOffStorage(); b.d->CDocument::m_bEmbedded = emb; g_on = true;
 b.d->SetModifiedFlag(TRUE); SAFE(SH(b.ps->Save(b.f.stg, TRUE))); b.St("same"); SAFE(SH(b.ps->Save(nullptr, FALSE))); b.St("other"); SAFE(SI(b.d->OnSaveDocument(nullptr))); b.St("direct"); 
 g_on = false; b.d->CDocument::m_bEmbedded = TRUE; b.End(); g_on = true; } })
