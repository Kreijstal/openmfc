#include "pbobj.h"
// An object that is not the blob class but persists bytes.
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AfxWinInit(GetModuleHandle(0), 0, L"", 0); AfxOleInit(); AfxEnableControlContainer();
    Bag src; { CPropbagPropExchange px(&src, 0, FALSE, TRUE); HGLOBAL h = MakeBlob(5); PX_Blob(&px, L"blob5", h); h = MakeBlob(0); PX_Blob(&px, L"blob0", h); h = 0; PX_Blob(&px, L"blobnull", h); CFontHolder f(nullptr); f.InitializeFont(&fd); PX_Font(&px, L"font", f); CPictureHolder p; p.CreateFromIcon(LoadIcon(0, IDI_APPLICATION)); PX_Picture(&px, L"pic", p); }
    Obj o("o"), d("d"); d.disp = true; Obj dfl("dfl");
    { CComVariant v; v.vt = VT_UNKNOWN; v.punkVal = 0; src.values[L"unk0"] = v; v.vt = VT_DISPATCH; src.values[L"disp0"] = v; v.vt = VT_EMPTY; src.values[L"empty"] = v; v.vt = VT_NULL; src.values[L"vnull"] = v; v.vt = VT_EMPTY; }
    { CComVariant v; v.vt = VT_UNKNOWN; v.punkVal = (IPersistStream*)&o; o.AddRef(); src.values[L"obj"] = v; } { CComVariant v; v.vt = VT_DISPATCH; v.pdispVal = &d; d.AddRef(); src.values[L"disp"] = v; }
    { CFontHolder f(nullptr); f.InitializeFont(&fd); src.values[L"fontdisp"] = CComVariant(CComQIPtr<IFontDisp>(f.m_pFont)); }
    puts("");
    for (int fail : {0, 1}) { src.result = fail ? S_FALSE : S_OK; if (fail) puts("##### S_FALSE");
    for (const wchar_t* n : {L"missing", L"blob5", L"blob0", L"blobnull", L"font", L"fontdisp", L"pic", L"unk0", L"disp0", L"empty", L"vnull", L"obj", L"disp"}) {
        printf("=== %s\n", Narrow(n).c_str()); 
        CPropbagPropExchange px(&src, &lg, TRUE, FALSE);
        bool foreign = false;
        for (int k = 0; k < 4; ++k) { HGLOBAL b = k & 1 ? MakeBlob(2) : nullptr, def = k & 2 ? MakeBlob(3, 4) : nullptr; if (Try("blob", [&] { return PX_Blob(&px, n, b, def); }) >= 0) printf(" %s %d", Hex(b).c_str(), b == def); puts(""); }
        printf(" o %ld d %ld\n", o.refs, d.refs); if (!wcscmp(n, L"unk0") || !wcscmp(n, L"disp0") || !wcscmp(n, L"empty") || !wcscmp(n, L"vnull")) continue;
        for (int k = 0; k < 8; ++k) { CFontHolder f(nullptr), a(nullptr); a.InitializeFont(&fd); a.m_pFont->put_Italic(1); if (k & 1) f.InitializeFont(&fd); LPFONT was = f.m_pFont; CComQIPtr<IFontDisp> ad(k & 4 ? a.m_pFont : nullptr); Try("font", [&] { return PX_Font(&px, n, f, k & 2 ? &fd : nullptr, ad); }); BOOL it = 9; if (f.m_pFont) f.m_pFont->get_Italic(&it); printf(" %s it%d was%d amb%d\n", FontText(f).c_str(), it, was == f.m_pFont, a.m_pFont == f.m_pFont); }
        for (int k = 0; k < 4; ++k) { CPictureHolder p, q; q.CreateEmpty(); if (k & 1) p.CreateEmpty(); IPicture* was = p.m_pPict; if (k & 2) Try("pic", [&] { return PX_Picture(&px, n, p, q); }); else Try("pic", [&] { return PX_Picture(&px, n, p); }); printf(" %d was%d def%d\n", p.m_pPict ? p.GetType() : -99, was == p.m_pPict, p.m_pPict == q.m_pPict); }
        for (REFIID iid : {IID_IUnknown, IID_IPersistStream, IID_IDispatch}) for (int k = 0; k < 4; ++k) { Obj old("old"); LPUNKNOWN u = nullptr; if (k & 1) { u = (IPersistStream*)&old; u->AddRef(); } Try("unk", [&] { return PX_IUnknown(&px, n, u, iid, k & 2 ? (IPersistStream*)&dfl : nullptr); }); 
            printf(" iid %lx old refs %ld: %s dfl %ld o %ld d %ld\n", iid.Data1, old.refs, !u ? "null" : u == (IPersistStream*)&dfl ? "dfl" : u == (IPersistStream*)&old ? "old" : u == (IPersistStream*)&o ? "o" : u == (IPersistStream*)&d ? "d" : u == (IDispatch*)&d ? "d.disp" : "other", dfl.refs, o.refs, d.refs); if (u && u != (IPersistStream*)&old) u->Release(); if (u == (IPersistStream*)&old) u->Release(); }
    } }
    CPropbagPropExchange px(&src, 0, TRUE, 0); Obj q("q"); LPUNKNOWN u = (IPersistStream*)&q; Try("null name", [&] { return PX_IUnknown(&px, nullptr, u, IID_IUnknown); }); printf(" %d\n", u == 0); HGLOBAL b = MakeBlob(2); Try("null name", [&] { return PX_Blob(&px, nullptr, b); }); printf(" %d\n", b == 0); CFontHolder f(nullptr); Try("null name", [&] { return PX_Font(&px, nullptr, f); }); printf(" %d\n", f.m_pFont == 0); Try("null", [&] { return px.ExchangeBlobProp(L"a", 0, 0); }); Try("null", [&] { return px.ExchangePersistentProp(L"a", 0, IID_IUnknown, 0); });
    TerminateProcess(GetCurrentProcess(), 0);
}
