#include "ctl.h"
#include "ctlimpl.h"
void T::Run() {
    SEC("map");
    { auto* m = Ctl::B_i(); for (auto* e = m->pEntry; e->piid; ++e) { LPOLESTR s; StringFromIID(*(IID*)e->piid, &s); Log("%ls %zu", s, e->nOffset); CoTaskMemFree(s); } }
    { auto* m = Ctl::B_e(); Log("base%d entries%d mask%d", m->pfnGetBaseMap != nullptr, m->lpEntries != nullptr, m->lpStockEventMask != nullptr); if (m->lpEntries) Log("%d %ld %d", m->lpEntries->flags, m->lpEntries->dispid, m->lpEntries->pszName != nullptr); if (m->lpStockEventMask) Log("%lx", *m->lpStockEventMask); }
    { auto* m = Ctl::B_c(); for (auto* e = m->pEntry; e->piid; ++e) { LPOLESTR s; StringFromIID(*(IID*)e->piid, &s); Log("conn %ls %zu", s, e->nOffset); CoTaskMemFree(s); } Log("end %lld", (long long)m->pEntry[1].nOffset); }
    { auto* m = Ctl::B_d(); Log("disp entries%d", m->lpEntries != nullptr); if (m->lpEntries) for (auto* e = m->lpEntries; e->nPropOffset != (size_t)-1; ++e) Log("  %ls %ld vt%d", e->lpszName, e->lDispID, e->vt); }
    { int n = 0; auto* m = Ctl::B_m(); for (auto* e = m->lpEntries; e->nSig; ++e) Log("msg %x %x %x %x sig%llu", e->nMessage, e->nCode, e->nID, e->nLastID, (long long)e->nSig); }
    SEC("ctor");
    auto* c = new Ctl; c->Show(); c->Props(); SHOW(c->GetStockEventMask()); SHOW(c->GetStockPropMask()); SHOW(c->m_dwRef); SHOW(c->m_piidPrimary == &PRID);
    SHOW(c->m_pDefIUnknown != nullptr); SHOW(c->m_pAdviseInfo != nullptr); SHOW(c->m_pUIActiveInfo != nullptr); SHOW(c->m_pDataSource != nullptr); SHOW(c->m_frameInfo.cb); SHOW(c->m_xInnerUnknown); SHOW(c->m_rcBounds.right); 
    SEC("QI");
    IUnknown* u = c->Unk();
    const struct { const char* n; const IID* i; } q[] = {{"unk", &IID_IUnknown}, {"disp", &IID_IDispatch}, {"prim", &PRID}, {"ev", &EVID}, {"ole", &IID_IOleObject}, {"view", &IID_IViewObject}, {"view2", &IID_IViewObject2}, {"viewex", &IID_IViewObjectEx}, {"data", &IID_IDataObject}, {"cache", &IID_IOleCache}, {"cache2", &IID_IOleCache2}, {"window", &IID_IOleWindow}, {"ipo", &IID_IOleInPlaceObject}, {"ipow", &IID_IOleInPlaceObjectWindowless}, {"ipao", &IID_IOleInPlaceActiveObject}, {"ctl", &IID_IOleControl}, {"pci", &IID_IProvideClassInfo}, {"pci2", &IID_IProvideClassInfo2}, {"pages", &IID_ISpecifyPropertyPages}, {"ppb", &IID_IPerPropertyBrowsing}, {"persist", &IID_IPersist}, {"pstg", &IID_IPersistStorage}, {"pstm", &IID_IPersistStream}, {"psi", &IID_IPersistStreamInit}, {"pmem", &IID_IPersistMemory}, {"bag", &IID_IPersistPropertyBag}, {"quick", &IID_IQuickActivate}, {"inactive", &IID_IPointerInactive}, {"cpc", &IID_IConnectionPointContainer}, {"notify", &IID_IPropertyNotifySink}, {"run", &IID_IRunnableObject}, {"link", &IID_IOleLink}, {"extconn", &IID_IExternalConnection}, {"cmd", &IID_IOleCommandTarget}, {"cachectl", &IID_IOleCacheControl}, {"pfile", &IID_IPersistFile}, {"marshal", &IID_IMarshal}, {"std", &IID_IStdMarshalInfo}};
    for (auto& e : q) { IUnknown* p = nullptr; HRESULT h = u->QueryInterface(*e.i, (void**)&p); long off = p ? (long)((BYTE*)p - (BYTE*)c) : -1; Log("%s %lx off %ld ref%ld", e.n, h, p ? (off > 0 && off < (long)sizeof(COleControl) ? off : -2) : -1, c->m_dwRef); if (p) p->Release(); }
    { CComPtr<IUnknown> x; u->QueryInterface(IID_IDispatch, (void**)&x); CComPtr<IUnknown> y; if (x) x->QueryInterface(IID_IUnknown, (void**)&y); SHOW(y == u); }
    SEC("no site");
    c->OnFrameClose(); 
    SHOW(c->GetClientSite() == nullptr); SHOW(c->IsModified()); SHOW(c->GetHwnd()); SHOW(c->GetActivationPolicy()); SHOW(c->COleControl::GetControlFlags()); SHOW(c->GetWindowlessDropTarget() == nullptr); SHOW(c->IsInvokeAllowed(1)); c->m_bInitialized = TRUE; SHOW(c->IsInvokeAllowed(1)); SHOW(c->OnGetViewStatus()); SHOW(c->WillAmbientsBeValidDuringLoad()); SHOW(c->GetExtendedControl() == nullptr); SHOW(c->LockInPlaceActive(TRUE)); c->ControlInfoChanged(); SHOW(c->GetOuterWindow() == c);
    SHOW(c->GetAmbientDispatchDriver() == nullptr); SHOW(c->GetDataSource() != nullptr); c->OnEventAdvise(1); SHOW(c->OnCreateAggregates());
    { IID i{}; SHOW(c->GetDispatchIID(&i)); SHOW(i == PRID); COleControl* k = c; }
    { WCHAR b[300] = L"x"; c->GetUserType(b); Log("usertype '%ls'", b); }
    { CPtrArray a; SHOW(c->GetExtraConnectionPoints(&a)); SHOW(a.GetSize()); if (a.GetSize()) SHOW((BYTE*)a[0] - (BYTE*)c); SHOW(c->GetConnectionHook(EVID) ? (BYTE*)c->GetConnectionHook(EVID) - (BYTE*)c : -1); SHOW(c->GetConnectionHook(IID_IDispatch) != nullptr); SHOW(c->GetConnectionHook(IID_IPropertyNotifySink) != nullptr); }
    { DISPID d = 5; auto* e = c->GetEventMapEntry(L"Custom", &d); SHOW(e != nullptr); SHOW(d); e = c->GetEventMapEntry(L"custom", &d); SHOW(e != nullptr); SHOW(d); e = c->GetEventMapEntry(L"Click", &d); SHOW(e != nullptr); SHOW(d); e = c->GetEventMapEntry(L"None", &d); SHOW(e != nullptr); SHOW(d); }
    c->EnableSimpleFrame(); c->Props(); c->ResetVersion(0x33); c->Props();
    SHOW(&c->InternalGetFont() == &c->m_font);
    { ULONG n = 9; auto* p = c->COleControl::GetPropPageIDs(n); SHOW(p != nullptr); SHOW(n); }
    { CString s(L"?"); c->GetMessageString(0, s); Log("'%ls'", s.GetString()); c->GetMessageString(AFX_IDS_IDLEMESSAGE, s); Log("'%ls'", s.GetString()); c->GetMessageString(0xF000 + 5, s); }
    c->ExternalRelease(); SHOW(Ctl::count);
}
