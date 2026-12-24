#include "sd.h"
template<class T> struct Q { T* p = nullptr; Q(IUnknown* u) { if (u) u->QueryInterface(__uuidof(T), (void**)&p); } ~Q() { if (p) p->Release(); } T* operator->() { return p; } operator T*() { return p; } };
MAIN({
    Fixture f;
    SECTION("bare"); {
        Doc* d = new Doc; d->m_bAutoDelete = FALSE; d->State("new");
        IUnknown* u = d->GetControllingUnknown();
        struct { const char* n; const IID* i; } ids[] = {{"Unknown", &IID_IUnknown}, {"PersistStorage", &IID_IPersistStorage}, {"PersistFile", &IID_IPersistFile}, {"Persist", &IID_IPersist}, {"OleObject", &IID_IOleObject}, {"DataObject", &IID_IDataObject}, {"OleWindow", &IID_IOleWindow}, {"InPlaceObject", &IID_IOleInPlaceObject}, {"InPlaceActive", &IID_IOleInPlaceActiveObject}, {"Container", &IID_IOleContainer}, {"ItemContainer", &IID_IOleItemContainer}, {"Parse", &IID_IParseDisplayName}, {"Dispatch", &IID_IDispatch}, {"DocView", &IID_IOleDocumentView}, {"Document", &IID_IOleDocument}, {"CmdTarget", &IID_IOleCommandTarget}, {"Print", &IID_IPrint}, {"ViewObject", &IID_IViewObject}};
        for (auto& i : ids) { IUnknown* p = nullptr; HRESULT h = u->QueryInterface(*i.i, (void**)&p); L("QI %s %08lx off%lld", i.n, h, p ? (long long)((char*)p - (char*)d) : -1); if (p) L("rel %lu", p->Release()); }
        d->State("after qi");
    }
    SECTION("ole object without site"); {
        Doc* d = f.Make(); d->State("made"); d->value = 5;
        IOleObject* o = &d->m_xOleObject; IDataObject* dt = &d->m_xDataObject; IPersistStorage* ps = &d->m_xPersistStorage; IOleInPlaceObject* ip = &d->m_xOleInPlaceObject; IOleInPlaceActiveObject* ao = &d->m_xOleInPlaceActiveObject;
        SI(o->AddRef());
        CLSID c{}; DWORD dw = 77; LPOLESTR s = nullptr; SIZEL sz{1, 2}; HWND w = (HWND)5; IOleClientSite* cs = (IOleClientSite*)5; IDataObject* cd = nullptr; IMoniker* mk = nullptr; IEnumOLEVERB* ev = nullptr; IEnumSTATDATA* es = nullptr; IEnumFORMATETC* ef = nullptr;
        SAFE(SH(o->GetClientSite(&cs))); SI(cs == nullptr);
        SAFE(SH(ps->GetClassID(&c))); SI(c == kClsid);
        SAFE(SH(ps->IsDirty()));
        SAFE(SH(o->GetUserClassID(&c)));
        for (DWORD k = 0; k < 5; ++k) { s = nullptr; HRESULT h = o->GetUserType(k, &s); L("GetUserType %lu %08lx %ls", k, h, s ? s : L"null"); CoTaskMemFree(s); }
        SAFE(SH(o->GetExtent(DVASPECT_CONTENT, &sz))); L("%ld %ld", sz.cx, sz.cy);
        SAFE(SH(o->GetExtent(DVASPECT_ICON, &sz))); L("%ld %ld", sz.cx, sz.cy);
        d->State("item?");
        SAFE(SH(o->SetExtent(DVASPECT_CONTENT, &sz))); SAFE(SH(o->SetExtent(DVASPECT_ICON, &sz)));
        for (DWORD k : {1, 2, 4, 8, 0, 3}) { dw = 77; HRESULT h = o->GetMiscStatus(k, &dw); L("GetMiscStatus %lu %08lx %lu", k, h, dw); }
        SAFE(SH(o->EnumVerbs(&ev))); SI(ev != nullptr); if (ev) ev->Release();
        SAFE(SH(o->Update())); SAFE(SH(o->IsUpToDate()));
        SAFE(SH(o->SetColorScheme(nullptr))); LOGPALETTE lp{0x300, 1}; SAFE(SH(o->SetColorScheme(&lp)));
        SAFE(SH(o->GetMoniker(1, 3, &mk))); SI(mk != nullptr); SAFE(SH(o->GetMoniker(1, 1, &mk))); SAFE(SH(o->GetMoniker(2, 2, &mk)));
        SAFE(SH(o->SetMoniker(3, nullptr))); SAFE(SH(o->SetMoniker(1, nullptr)));
        SAFE(SH(o->InitFromData(nullptr, TRUE, 0))); 
        SAFE(SH(o->GetClipboardData(0, &cd))); SI(cd != nullptr); SAFE(SH(o->InitFromData(cd, TRUE, 0))); SAFE(SH(o->InitFromData(cd, FALSE, 0))); if (cd) SI(cd->Release()); cd = nullptr;
        SAFE(SH(o->GetClipboardData(5, &cd))); if (cd) cd->Release();
        SAFE(SH(o->SetHostNames(L"App", L"Obj"))); d->State("hosted"); SAFE(SH(o->SetHostNames(nullptr, nullptr))); d->State("hosted"); SAFE(SH(o->SetHostNames(L"App", nullptr))); d->State("hosted");
        Sink sink; dw = 0; SAFE(SH(o->EnumAdvise(&es))); SI(es != nullptr); if (es) es->Release(); es = nullptr; SAFE(SH(o->Unadvise(1))); SAFE(SH(o->Advise(&sink, &dw))); SI(dw); SAFE(SH(o->EnumAdvise(&es))); SI(es != nullptr); if (es) es->Release();
        SAFE(d->NotifyChanged()); SAFE(d->NotifySaved()); SAFE(d->NotifyClosed()); SAFE(d->NotifyRename(L"C:\\x\\y.xyz")); SAFE(d->NotifyRename(nullptr)); SAFE(d->NotifyRename(L""));
        SAFE(SH(o->Unadvise(dw))); SAFE(SH(o->Unadvise(99)));
        FORMATETC fe{CF_METAFILEPICT, nullptr, DVASPECT_CONTENT, -1, TYMED_MFPICT}, fo{CF_TEXT, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL}, fq{}; STGMEDIUM m{};
        SAFE(SH(dt->QueryGetData(&fe))); SAFE(SH(dt->QueryGetData(&fo))); SAFE(SH(dt->GetData(&fe, &m))); SI(m.tymed); ReleaseStgMedium(&m); m = {}; SAFE(SH(dt->GetData(&fo, &m))); SAFE(SH(dt->GetDataHere(&fo, &m))); SAFE(SH(dt->GetCanonicalFormatEtc(&fe, &fq))); SI(fq.cfFormat); SAFE(SH(dt->SetData(&fo, &m, FALSE)));
        SAFE(SH(dt->EnumFormatEtc(DATADIR_GET, &ef))); SI(ef != nullptr); if (ef) ef->Release(); ef = nullptr; SAFE(SH(dt->EnumFormatEtc(DATADIR_SET, &ef))); SI(ef != nullptr); if (ef) ef->Release();
        es = nullptr; SAFE(SH(dt->EnumDAdvise(&es))); SI(es != nullptr); dw = 0; SAFE(SH(dt->DAdvise(&fe, 0, &sink, &dw))); SI(dw); d->NotifyChanged(); SAFE(SH(dt->DUnadvise(dw))); SAFE(SH(dt->DUnadvise(99)));
        SAFE(SH(ip->GetWindow(&w))); SI((LONG_PTR)w); w = (HWND)5; SAFE(SH(ao->GetWindow(&w))); SI((LONG_PTR)w);
        SAFE(SH(ip->ContextSensitiveHelp(TRUE))); SAFE(SH(ip->UIDeactivate())); SAFE(SH(ip->InPlaceDeactivate())); SAFE(SH(ip->ReactivateAndUndo())); RECT r{1, 2, 3, 4}; SAFE(SH(ip->SetObjectRects(&r, &r)));
        SAFE(SH(ao->ContextSensitiveHelp(TRUE))); SAFE(SH(ao->OnFrameWindowActivate(TRUE))); SAFE(SH(ao->OnFrameWindowActivate(FALSE))); SAFE(SH(ao->OnDocWindowActivate(TRUE))); SAFE(SH(ao->ResizeBorder(&r, nullptr, TRUE))); SAFE(SH(ao->EnableModeless(TRUE))); MSG msg{}; SAFE(SH(ao->TranslateAccelerator(&msg)));
        SAFE(SI(d->ActivateInPlace())); SAFE(SI(d->DeactivateAndUndo())); SAFE(SI(d->DiscardUndoState())); SAFE(SI(d->ScrollContainerBy(CSize(1, 2)))); SAFE(d->RequestPositionChange(&r)); SAFE(d->ActivateDocObject()); SAFE(d->SaveEmbedding());
        d->State("before close");
        SAFE(SH(o->Close(OLECLOSE_NOSAVE)));
        if (Doc::last == d) { d->State("after close"); SI(o->Release()); }
    }
})
