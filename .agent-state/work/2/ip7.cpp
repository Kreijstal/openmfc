#include "ipm.h"
static const GUID CMDGROUP = {0x12345678, 1, 2, {1, 2, 3, 4, 5, 6, 7, 8}};
int main(int, char**) {
    Init();
    Kinds([](Setup& s) { VARS auto titles = [&](const char* w) { CString t, u; main->GetWindowText(t); if (doc) doc->GetWindowText(u); printf("   %s '%s' '%s' refs %ld hookrefs %ld,%ld\n", w, Narrow(t).c_str(), Narrow(u).c_str(), v.refs, hook->m_dwRef, dh ? dh->m_dwRef : -1); };
        puts("-- active object"); Srv o("two"); titles("start"); s.f0 ? s.f0->Members() : s.f1->Members();
        CALL(f->SetActiveObject(0, 0)); titles("null"); CALL(f->SetActiveObject(0, L"Named")); titles("null named"); CALL(f->SetActiveObject(&v, 0)); titles("unnamed"); CALL(f->SetActiveObject(&v, L"")); titles("empty"); CALL(f->SetActiveObject(&v, L"New")); titles("New"); CALL(f->SetActiveObject(&v, L"New")); titles("again"); CALL(f->SetActiveObject(&o, L"Other")); titles("other"); printf("two %ld\n", o.refs); CALL(f->SetActiveObject(&v, L"Name")); titles("back"); printf("two %ld\n", o.refs);
        v.logQI = o.logQI = true; CALL(f->SetActiveObject(&o, L"Other")); CALL(f->SetActiveObject(&v, L"Name")); v.logQI = false;
        if (d) { CALL(d->SetActiveObject(0, 0)); titles("doc null"); CALL(d->SetActiveObject(&v, L"DocName")); titles("doc name"); CALL(d->SetActiveObject(&o, 0)); titles("doc unnamed"); CALL(d->SetActiveObject(&v, L"Name")); }
        puts("-- interfaces"); void* p = 0; for (const IID* i : {&IID_IUnknown, &IID_IOleWindow, &IID_IOleInPlaceUIWindow, &IID_IOleInPlaceFrame, &IID_IOleCommandTarget, &IID_IDispatch, &IID_IOleInPlaceSite}) { HRESULT h = f->QueryInterface(*i, &p); printf("  %lx %08lx same%d\n", i->Data1, h, p == f); if (SUCCEEDED(h)) ((IUnknown*)p)->Release(); if (d) { h = d->QueryInterface(*i, &p); printf("  doc %lx %08lx same%d\n", i->Data1, h, p == d); if (SUCCEEDED(h)) ((IUnknown*)p)->Release(); } }
        printf("refs %lu %lu\n", f->AddRef(), f->Release());
        logFrames = false; puts("-- set menu"); CMenu* before = main->GetMenu(); CMenu own; own.Attach(MakeMenu({L"One", L"Two"}, 950));
        auto menu = [&](const char* w) { main->UpdateWindow(); printf("   %s frame(%s)\n", w, MenuText(::GetMenu(main->m_hWnd)).c_str()); };
        CALL(f->SetMenu(0, 0, 0)); menu("null"); CALL(f->SetMenu(own, 0, 0)); menu("own"); CALL(f->SetMenu(own, 0, v.wnd)); CALL(f->SetMenu(v.shared, v.desc, v.wnd)); menu("shared"); if (!doc) { CALL(f->SetMenu((HMENU)0x1234, 0, 0)); menu("bad"); } CALL(f->SetMenu(v.shared, v.desc, v.wnd)); CALL(f->SetMenu(0, v.desc, v.wnd)); menu("null+desc"); CALL(f->SetMenu(v.shared, v.desc, v.wnd));
        puts("-- insert"); OLEMENUGROUPWIDTHS w{{7, 7, 7, 7, 7, 7}}; HMENU h = CreateMenu(); AppendMenuW(h, MF_STRING, 5, L"First"); CALL(f->InsertMenus(h, &w)); printf("%ld %ld %ld %ld %ld %ld %s\n", w.width[0], w.width[1], w.width[2], w.width[3], w.width[4], w.width[5], MenuText(h).c_str()); CALL(f->RemoveMenus(h)); printf("%s\n", MenuText(h).c_str()); CALL(f->RemoveMenus(0)); CALL(f->RemoveMenus((HMENU)0x1234));
        CALL(f->InsertMenus(0, &w)); { CMenu* tmp = 0; }
        puts("-- commands"); CComQIPtr<IOleCommandTarget> t(f); if (t) { OLECMD c[3] = {{OLECMDID_OPEN, 9}, {OLECMDID_COPY, 9}, {999, 9}}; struct { OLECMDTEXT t; WCHAR more[80]; } x{}; x.t.cmdtextf = OLECMDTEXTF_NAME; x.t.cwBuf = 80; CALL(t->QueryStatus(0, 3, c, 0)); printf("%lx %lx %lx\n", c[0].cmdf, c[1].cmdf, c[2].cmdf); CALL(t->QueryStatus(0, 1, c, &x.t)); printf("%lu %s\n", x.t.cwActual, Narrow(x.t.rgwz).c_str()); CALL(t->QueryStatus(&CMDGROUP, 3, c, 0)); CALL(t->QueryStatus(0, 0, 0, 0)); CALL(t->QueryStatus(0, 1, 0, 0)); for (int id : {1, 12, 3, 999}) { CALL(t->Exec(0, id, 0, 0, 0)); } CALL(t->Exec(&CMDGROUP, 1, 0, 0, 0)); 
          v.commands = true; CALL(t->QueryStatus(0, 3, c, 0)); CALL(t->Exec(0, OLECMDID_OPEN, 0, 0, 0)); }
    }, {0, 1});
    Done();
}
