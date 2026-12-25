#pragma once
#include "bag.h"
CWinApp app;
template<class F> int Try(const char* n, F f) {
    int r = -1;
    try { r = f(); printf("%s -> %d", n, r); }
    catch (COleException* e) { printf("%s threw ole %08lx", n, e->m_sc); e->Delete(); }
    catch (CException* e) { printf("%s threw %s", n, e->GetRuntimeClass()->m_lpszClassName); e->Delete(); }
    return r;
}
Log lg;
std::string Hex(HGLOBAL h, int max = 24) { if (!h) return "null"; SIZE_T n = GlobalSize(h); BYTE* p = (BYTE*)GlobalLock(h); std::string s = Fmt("%d[", (int)n); for (SIZE_T i = 0; i < n && i < max; ++i) s += Fmt("%02x", p[i]); GlobalUnlock(h); return s + "]"; }
void Dump(VARIANT* v) {
    if (v->vt != VT_UNKNOWN && v->vt != VT_DISPATCH) return;
    IUnknown* u = v->punkVal; if (!u) return;
    u->AddRef(); ULONG r = u->Release(); printf("   refs %lu", r);
    CComQIPtr<IPersistStream> ps(u); CComQIPtr<IPersistStreamInit> psi(u); CComQIPtr<IDispatch> di(u); CComQIPtr<IFont> fo(u); CComQIPtr<IPicture> pi(u); CComQIPtr<IPersistPropertyBag> pb(u);
    printf(" ps%d psi%d disp%d font%d pic%d ppb%d", ps != 0, psi != 0, di != 0, fo != 0, pi != 0, pb != 0);
    if (ps) { CLSID c{}; HRESULT h = ps->GetClassID(&c); printf(" class %08lx %08lx dirty %08lx", h, c.Data1, ps->IsDirty()); ULARGE_INTEGER z{}; h = ps->GetSizeMax(&z); printf(" size %08lx %lu", h, z.LowPart);
        HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 0); CComPtr<IStream> st; CreateStreamOnHGlobal(g, FALSE, &st); h = ps->Save(st, TRUE); STATSTG q{}; st->Stat(&q, 1); printf(" save %08lx %lu %s", h, q.cbSize.LowPart, Hex(g, q.cbSize.LowPart < 40 ? q.cbSize.LowPart : 40).c_str()); GlobalFree(g); }
    puts("");
}
HGLOBAL MakeBlob(DWORD count, DWORD extra = 0) {
    HGLOBAL b = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 4 + count + extra); BYTE* p = (BYTE*)GlobalLock(b); memcpy(p, &count, 4); for (DWORD i = 0; i < count; ++i) p[4 + i] = BYTE(i + 1); GlobalUnlock(b); return b;
}
struct Obj : IPersistStream, IDispatch {
    LONG refs = 1; const char* n; bool stream = true, disp = false; HRESULT qi = S_OK;
    Obj(const char* n_) : n(n_) {}
    STDMETHODIMP QueryInterface(REFIID i, void** o) { *o = 0; if (i == IID_IUnknown) *o = (IPersistStream*)this; else if (stream && (i == IID_IPersistStream || i == IID_IPersist)) *o = (IPersistStream*)this; else if (disp && i == IID_IDispatch) *o = (IDispatch*)this;
        LPOLESTR t; StringFromIID(i, &t); printf("   %s QI %s %s\n", n, Narrow(t).c_str(), *o ? "ok" : "no"); CoTaskMemFree(t); if (!*o) return E_NOINTERFACE; ++refs; return S_OK; }
    STDMETHODIMP_(ULONG) AddRef() { return ++refs; }
    STDMETHODIMP_(ULONG) Release() { return --refs; }
    STDMETHODIMP GetClassID(CLSID* c) { *c = CLSID_StdFont; return S_OK; }
    STDMETHODIMP IsDirty() { return S_OK; } STDMETHODIMP Load(IStream*) { printf("   %s Load\n", n); return S_OK; } STDMETHODIMP Save(IStream* s, BOOL) { printf("   %s Save\n", n); return s->Write("abc", 3, 0); } STDMETHODIMP GetSizeMax(ULARGE_INTEGER* u) { u->QuadPart = 3; return S_OK; }
    STDMETHODIMP GetTypeInfoCount(UINT*) { return E_NOTIMPL; } STDMETHODIMP GetTypeInfo(UINT, LCID, ITypeInfo**) { return E_NOTIMPL; } STDMETHODIMP GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) { return E_NOTIMPL; } STDMETHODIMP Invoke(DISPID, REFIID, LCID, WORD, DISPPARAMS*, VARIANT*, EXCEPINFO*, UINT*) { return E_NOTIMPL; }
};
std::string FontText(CFontHolder& h) { if (!h.m_pFont) return "nofont"; BSTR b = 0; h.m_pFont->get_Name(&b); CY c; h.m_pFont->get_Size(&c); BOOL bo; h.m_pFont->get_Bold(&bo); short cs; h.m_pFont->get_Charset(&cs); std::string s = Fmt("%s %lld bold%d cs%d", Narrow(b).c_str(), c.int64, bo, cs); SysFreeString(b); return s; }
FONTDESC fd = {sizeof(fd), (LPOLESTR)L"Arial", {{100000}}, 700, 0, 0, 0, 0};
