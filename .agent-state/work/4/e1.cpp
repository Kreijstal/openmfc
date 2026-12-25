#include "e2e.h"
std::wstring Tmp(const wchar_t* n) { wchar_t t[MAX_PATH]; GetTempPathW(MAX_PATH, t); return std::wstring(t) + n; }
void Run() {
  for (int comp = 0; comp < 2; ++comp) { printf("######## compound %d\n", comp); Box b(comp); auto* it = new CItem(b.doc); auto path = Tmp(comp ? L"e1c.dat" : L"e1f.dat");
    Safe("insert", [&] { L("= %d", it->CreateNewItem(kSrv)); it->S(); }); 
    Safe("show", [&] { L("= %d", it->DoVerb(OLEIVERB_SHOW, b.view)); it->S(); auto* s = Last(); auto* f = (IPF2*)(s ? s->m_pInPlaceFrame : nullptr); L("frame %d", !!f); if (f) { DumpMenu(f->m_hSharedMenu, "shared"); auto* w = f->m_menuWidths.width; L("w %ld %ld %ld %ld %ld %ld", w[0], w[1], w[2], w[3], w[4], w[5]); L("pos %s clip %s accel %d parent %d", R(&f->m_rectPos), R(&f->m_rectClip), f->m_frameInfo.cAccelEntries, f->GetParent() == b.view); CRect r; f->GetClientRect(&r); L("client %s", R(&r)); } Idle(b.main); b.Bar("bar"); L("active %d", b.doc->GetInPlaceActiveItem(b.view) == it); });
    Safe("size", [&] { auto* s = Last(); auto* f = (IPF2*)s->m_pInPlaceFrame; CRect r(0, 0, 150, 90); f->SendMessage(0x369, 0, (LPARAM)&r); L("pos %s item %s", R(&f->m_rectPos), R(it->pos)); it->SetItemRects(CRect(5, 6, 105, 66)); L("pos %s", R(&f->m_rectPos)); });
    Safe("status, key", [&] { auto* f = (IPF2*)Last()->m_pInPlaceFrame; L("a"); f->SendMessage(WM_SETMESSAGESTRING, 0, (LPARAM)L"text"); });
    Safe("change", [&] { Last()->text = L"changed"; Last()->SetModifiedFlag(); Last()->NotifyChanged(); it->S(); });
    Safe("deactivate ui", [&] { it->DeactivateUI(); it->S(); Idle(b.main); b.Bar("bar"); }); Safe("deactivate", [&] { it->Deactivate(); it->S(); });
    Safe("save", [&] { L("= %d", b.doc->OnSaveDocument(path.c_str())); it->S(); L("doc modified %d", b.doc->IsModified()); it->Close(); it->S("closed"); });
    Safe("load", [&] { Box n(comp, false); L("= %d", n.doc->OnOpenDocument(path.c_str())); L("n %d", n.Count()); auto* i = n.First(); i->S("loaded"); L("rect %s", R(i->pos)); L("run %d", i->DoVerb(OLEIVERB_SHOW, n.view)); if (Last()) L("text %S", Last()->text.GetString()); Last()->text = L"again"; Last()->SetModifiedFlag(); Last()->NotifyChanged(); i->Close(OLECLOSE_SAVEIFDIRTY); L("save %d", n.doc->OnSaveDocument(path.c_str())); n.Close(); Box k(comp, false); L("= %d", k.doc->OnOpenDocument(path.c_str())); i = k.First(); i->DoVerb(OLEIVERB_SHOW, k.view); L("text %S", Last()->text.GetString()); k.Close(); });
    Safe("copy paste", [&] { it->CopyToClipboard(); L("can %d", COleClientItem::CanPaste()); auto* p = new CItem(b.doc); L("= %d", p->CreateFromClipboard()); p->S("pasted"); p->DoVerb(OLEIVERB_SHOW, b.view); L("text %S", Last()->text.GetString()); p->Close(); COleDataSource::FlushClipboard(); OpenClipboard(nullptr); EmptyClipboard(); CloseClipboard(); L("n %d", b.Count()); p->Delete(); L("n %d", b.Count()); });
    Safe("clone", [&] { auto* p = new CItem(b.doc); L("= %d", p->CreateCloneFrom(it)); p->S("clone"); p->Delete(); });
    Safe("iconic", [&] { L("%d", it->SetIconicMetafile(nullptr)); it->SetDrawAspect(DVASPECT_ICON); it->S(); it->SetDrawAspect(DVASPECT_CONTENT); });
    Safe("open", [&] { L("= %d", it->DoVerb(OLEIVERB_OPEN, b.view)); it->S(); L("server frame %d", Last() && Last()->GetFirstViewPosition()); it->Close(); it->S(); });
    Safe("server closes itself", [&] { it->S(); it->DoVerb(OLEIVERB_SHOW, b.view); it->S(); if (Last()) Last()->OnClose(OLECLOSE_NOSAVE); it->S(); Idle(b.main); b.Bar("bar"); });
    Safe("convert", [&] { L("= %d", it->ConvertTo(kClass)); it->S(); });
    Safe("delete", [&] { it->Delete(); L("n %d", b.Count()); }); Safe("end", [&] { b.Close(); L("servers %d locks %ld", !!Last(), AfxGetModuleState()->m_nObjectCount); }); DeleteFileW(path.c_str()); }
}
E2E
