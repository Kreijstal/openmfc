#include "pbobj.h"
class IMPORTED CBlobProperty : public IPersistStream { public: CBlobProperty(HGLOBAL); HGLOBAL GetBlob();
 STDMETHOD(QueryInterface)(REFIID, void**); STDMETHOD_(ULONG, AddRef)(); STDMETHOD_(ULONG, Release)(); STDMETHOD(GetClassID)(LPCLSID); STDMETHOD(IsDirty)(); STDMETHOD(Load)(LPSTREAM); STDMETHOD(Save)(LPSTREAM, BOOL); STDMETHOD(GetSizeMax)(ULARGE_INTEGER*); long pad[40]; };
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    auto alive = [](HGLOBAL h) { return GlobalFlags(h) != GMEM_INVALID_HANDLE; };
    HGLOBAL h = MakeBlob(4, 3); CBlobProperty* p = new CBlobProperty(h); printf("same %d\n", p->GetBlob() == h); p->Release(); printf("alive after release %d\n", alive(h));
    // after Load, the handle of the object
    h = MakeBlob(2); p = new CBlobProperty(h); CComPtr<IStream> s; CreateStreamOnHGlobal(0, TRUE, &s); BYTE d[] = {1,0,0,0,7}; s->Write(d, 5, 0); LARGE_INTEGER q{}; s->Seek(q, 0, 0); printf("load %08lx\n", p->Load(s)); HGLOBAL n = p->GetBlob(); printf("same %d old alive %d %s\n", n == h, alive(h), Hex(n).c_str()); p->Release(); printf("new alive %d\n", alive(n));
    p = new CBlobProperty(nullptr); s->Seek(q, 0, 0); p->Load(s); n = p->GetBlob(); p->Release(); printf("loaded alive %d\n", alive(n));
    // what the bag gets on saving
    struct F : Bag { HGLOBAL got = 0; IUnknown* kept = 0; bool keep = false; STDMETHODIMP Write(LPCOLESTR, VARIANT* v) { got = static_cast<CBlobProperty*>(static_cast<IPersistStream*>(v->punkVal))->GetBlob(); if (keep) { kept = v->punkVal; kept->AddRef(); } return S_OK; } } f; CPropbagPropExchange px(&f, 0, FALSE, TRUE); h = MakeBlob(3);
    PX_Blob(&px, L"b", h); printf("bag sees same handle %d, alive %d bag's %d\n", f.got == h, alive(h), alive(f.got)); f.keep = true; PX_Blob(&px, L"b", h); GlobalFree(h); printf("kept %d %s refs %lu\n", f.got == h, alive(f.got) ? Hex(f.got).c_str() : "dead", f.kept->Release()); printf("%d\n", alive(f.got));
    TerminateProcess(GetCurrentProcess(), 0);
}
