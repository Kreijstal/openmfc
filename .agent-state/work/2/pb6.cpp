#include "pbobj.h"
struct B2 : Bag { int mode = 0; std::function<void()> at; 
    STDMETHODIMP Read(LPCOLESTR n, VARIANT* v, IErrorLog* l) { if (at) at(); if (v->vt == VT_UNKNOWN && v->punkVal) { v->punkVal->AddRef(); printf("  refs at read %lu\n", v->punkVal->Release());
        CComQIPtr<IPersistStream> ps(v->punkVal); CLSID c; ps->GetClassID(&c); printf("  class %08lx\n", c.Data1); CComPtr<IStream> s; CreateStreamOnHGlobal(0, TRUE, &s);
        const BYTE d[] = {5,0,0,0,1,2,3,4,5,6,7,8,9}; const BYTE z[4] = {}; const BYTE sh[] = {9,0,0,0,1};
        if (mode == 0) s->Write(d, sizeof d, 0); if (mode == 1) s->Write(z, 4, 0); if (mode == 2) s->Write(sh, 5, 0); if (mode == 3) s->Write(sh, 2, 0);
        LARGE_INTEGER q{}; s->Seek(q, 0, 0); HRESULT h = mode < 4 ? ps->Load(s) : S_OK; printf("  load %08lx\n", h); if (mode == 5) return E_FAIL; if (mode == 6) { s->Write(d, sizeof d, 0); s->Seek(q, 0, 0); ps->Load(s); return E_FAIL; } if (mode == 7) { s->Write(d, sizeof d, 0); s->Seek(q, 0, 0); ps->Load(s); return S_FALSE; }
      } return S_OK; } };
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AfxWinInit(GetModuleHandle(0), 0, L"", 0); AfxOleInit(); AfxEnableControlContainer();
    for (int m = 0; m < 8; ++m) { B2 b; b.mode = m; CPropbagPropExchange px(&b, 0, TRUE, 0); HGLOBAL h = MakeBlob(2), d = MakeBlob(3, 4); HGLOBAL old = h; bool freed = false; b.at = [&] { printf("  handle at read %d\n", h == nullptr ? 0 : h == old ? 1 : 2); }; printf("mode %d\n", m); Try("blob", [&] { return PX_Blob(&px, L"b", h, d); }); printf(" %s\n", Hex(h).c_str()); 
       Try("blob nodef", [&] { return PX_Blob(&px, L"b", h, nullptr); }); printf(" %s\n", Hex(h).c_str()); }
    { B2 b; b.result = E_FAIL; Obj o("old"); o.refs = 2; LPUNKNOWN u = (IPersistStream*)&o; b.at = [&] { printf("  at read u %d refs %ld\n", u != 0, o.refs); }; b.mode = 9; CPropbagPropExchange px(&b, 0, TRUE, 0); 
      struct F : Bag { std::function<void()> at; STDMETHODIMP Read(LPCOLESTR, VARIANT*, IErrorLog*) { at(); return E_FAIL; } } f; f.at = b.at; CPropbagPropExchange py(&f, 0, TRUE, 0); Try("unk", [&] { return PX_IUnknown(&py, L"b", u, IID_IUnknown); }); printf(" %d %ld\n", u != 0, o.refs);
      CFontHolder h(nullptr); h.InitializeFont(&fd); LPFONT was = h.m_pFont; f.at = [&] { printf("  font at read %d\n", h.m_pFont == was); }; Try("font", [&] { return PX_Font(&py, L"b", h); }); puts("");
      // blob default forms
      HGLOBAL z = MakeBlob(0), sh = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 2), r = nullptr; f.at = [] {}; Try("def0", [&] { return PX_Blob(&py, L"b", r, z); }); printf(" %s\n", Hex(r).c_str()); 
      r = z; Try("def self", [&] { return PX_Blob(&py, L"b", r, r); }); puts("");
      Try("two reads", [&] { return PX_Blob(&py, L"b", r, z); }); puts(""); }
    { // throwing default QI failing etc: version from save/load through archive of a control
      Bag b; CPropbagPropExchange px(&b, 0, FALSE, FALSE); for (long l : {0L}) Try("l", [&] { return PX_Long(&px, L"l", l, 0); }); puts(""); }
    TerminateProcess(GetCurrentProcess(), 0);
}
