#include "pbobj.h"
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AfxWinInit(GetModuleHandle(0), 0, L"", 0); AfxOleInit(); AfxEnableControlContainer();
    Bag store; store.onWrite = Dump;
    for (int all : {1, 0}) { printf("===== save %d\n", all);
        CPropbagPropExchange px(&store, 0, FALSE, all); CPropExchange* p = &px;
        HGLOBAL b5 = MakeBlob(5), b0 = MakeBlob(0), bx = MakeBlob(3, 9), same = MakeBlob(5), nul = 0;
        Try("blob5", [&] { return PX_Blob(p, L"blob5", b5); }); puts("");
        Try("blob5 same", [&] { return PX_Blob(p, L"blob5s", b5, same); }); puts("");
        Try("blob5 self", [&] { return PX_Blob(p, L"blob5t", b5, b5); }); puts("");
        Try("blob5 other", [&] { return PX_Blob(p, L"blob5o", b5, bx); }); puts("");
        Try("blob0", [&] { return PX_Blob(p, L"blob0", b0); }); puts(""); Try("blob0 d", [&] { return PX_Blob(p, L"blob0d", b0, b0); }); puts("");
        Try("blobx", [&] { return PX_Blob(p, L"blobx", bx); }); puts("");
        Try("blobnull", [&] { return PX_Blob(p, L"blobnull", nul); }); puts(""); Try("blobnull d", [&] { return PX_Blob(p, L"blobnulld", nul, b5); }); puts("");
        Try("blobnull 0", [&] { return PX_Blob(p, L"blobnull0", nul, b0); }); puts(""); 
        Try("noname", [&] { return PX_Blob(p, nullptr, b5); }); puts(""); Try("nophandle", [&] { return px.ExchangeBlobProp(L"q", nullptr, 0); }); puts("");
        CFontHolder f(nullptr); Try("font none", [&] { return PX_Font(p, L"fontnone", f); }); puts(""); f.InitializeFont(&fd);
        Try("font", [&] { return PX_Font(p, L"font", f); }); puts(""); Try("font same", [&] { return PX_Font(p, L"fonts", f, &fd); }); puts("");
        FONTDESC g = fd; g.lpstrName = (LPOLESTR)L"ARIAL"; Try("font case", [&] { return PX_Font(p, L"fontc", f, &g); }); puts(""); g = fd; g.fItalic = 1; Try("font it", [&] { return PX_Font(p, L"fonti", f, &g); }); puts(""); g = fd; g.lpstrName = 0;  Try("font noname", [&] { return PX_Font(p, L"fontn", f, &g); }); puts("");
        g = fd; g.sWeight = 701; Try("font w", [&] { return PX_Font(p, L"fontw", f, &g); }); puts("");
        CFontHolder a(nullptr); a.InitializeFont(&fd); CComQIPtr<IFontDisp> ad(a.m_pFont); Try("font amb same", [&] { return PX_Font(p, L"fonta", f, nullptr, ad); }); puts(""); a.m_pFont->put_Italic(TRUE); Try("font amb diff", [&] { return PX_Font(p, L"fontb", f, &fd, ad); }); puts("");
        CFontHolder def(nullptr); def.InitializeFont(); printf("%s\n", FontText(def).c_str()); Try("font def", [&] { return PX_Font(p, L"fontd", def); }); puts("");
        Try("font null name", [&] { return PX_Font(p, nullptr, def); }); puts("");
        CPictureHolder pic; Try("pic none", [&] { return PX_Picture(p, L"picnone", pic); }); puts(""); pic.CreateEmpty(); Try("pic empty", [&] { return PX_Picture(p, L"picempty", pic); }); puts(""); pic.CreateFromIcon(LoadIcon(0, IDI_APPLICATION)); Try("pic icon", [&] { return PX_Picture(p, L"picicon", pic); }); puts(""); Try("pic icon d", [&] { return PX_Picture(p, L"picicond", pic, pic); }); puts("");
        Obj o("o"), o2("o2"), od("od"), nn("nn"); od.disp = true; nn.stream = false; LPUNKNOWN u = (IPersistStream*)&o, u2 = (IPersistStream*)&o2, un = nullptr, ud = (IPersistStream*)&od, unn = (IPersistStream*)&nn;
        for (REFIID iid : {IID_IUnknown, IID_IPersistStream, IID_IDispatch}) {
            printf("  iid %08lx\n", iid.Data1);
            Try("unk", [&] { return PX_IUnknown(p, L"unk", u, iid); }); puts(""); Try("unk same", [&] { return PX_IUnknown(p, L"unks", u, iid, u); }); puts(""); Try("unk other", [&] { return PX_IUnknown(p, L"unko", u, iid, u2); }); puts("");
            Try("unk null", [&] { return PX_IUnknown(p, L"unkn", un, iid); }); puts(""); Try("unk null d", [&] { return PX_IUnknown(p, L"unknd", un, iid, u2); }); puts(""); Try("unk disp", [&] { return PX_IUnknown(p, L"unkd", ud, iid); }); puts(""); Try("unk nostream", [&] { return PX_IUnknown(p, L"unkns", unn, iid); }); puts("");
        }
        Try("null name", [&] { return PX_IUnknown(p, nullptr, u, IID_IUnknown); }); puts(""); Try("null pp", [&] { return px.ExchangePersistentProp(L"z", nullptr, IID_IUnknown, nullptr); }); puts("");
        store.values.clear(); printf("refs %ld %ld %ld %ld\n", o.refs, o2.refs, od.refs, nn.refs);
        store.result = E_FAIL; Try("fail blob", [&] { return PX_Blob(p, L"b", b5); }); puts(""); Try("fail font", [&] { return PX_Font(p, L"b", f); }); puts(""); Try("fail unk", [&] { return PX_IUnknown(p, L"b", u, IID_IUnknown); }); puts(""); store.result = S_OK;
        printf("refs %ld\n", o.refs);
    }
    TerminateProcess(GetCurrentProcess(), 0);
}
