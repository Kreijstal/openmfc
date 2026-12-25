// COleControl through IPersistPropertyBag
#include "pbobj.h"
struct Ctl : COleControl {
    HRESULT GetClassID(LPCLSID c) override { *c = CLSID_StdFont; return S_OK; } UINT GetUserTypeNameID() override { return 0; } DWORD GetMiscStatus() override { return 0; }
    short sh = 1; CString text = L"t"; CY cy{}; double d = 0; float f = 0; OLE_COLOR col = 0; HGLOBAL blob = 0; CFontHolder font{nullptr}; CPictureHolder pic; BOOL throwIt = FALSE; DWORD ver = 0x10005;
    void DoPropExchange(CPropExchange* p) override { printf(" DoPropExchange loading %d\n", p->IsLoading()); ExchangeVersion(p, ver, FALSE); COleControl::DoPropExchange(p); printf(" version %lx\n", p->GetVersion());
        PX_Short(p, L"Sh", sh, 7); PX_String(p, L"Text", text, L"dflt"); CY z; z.int64 = 1; PX_Currency(p, L"Cy", cy, z); PX_Double(p, L"D", d, 1.5); PX_Float(p, L"F", f, 2.5f); PX_Color(p, L"Col", col, 0x112233); PX_Blob(p, L"Blob", blob); PX_Font(p, L"Font2", font, &fd); PX_Picture(p, L"Pic", pic); if (throwIt) { if (throwIt == 3) throwIt = 0; if (throwIt == 4) AfxThrowMemoryException(); AfxThrowOleException(0x80041234); } }
    void OnResetState() override { puts(" OnResetState"); COleControl::OnResetState(); }
    void Show() { printf(" %d %s %lld %g %g %lx %s %s pic%d mod %d\n", sh, Narrow(text).c_str(), cy.int64, d, f, col, Hex(blob).c_str(), FontText(font).c_str(), pic.m_pPict ? pic.GetType() : -9, IsModified()); int a, b; GetControlSize(&a, &b); printf(" size %d %d\n", a, b); }
};
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AfxWinInit(GetModuleHandle(0), 0, L"", 0); AfxOleInit(); AfxEnableControlContainer();
    Ctl* c = new Ctl; CComPtr<IPersistPropertyBag> pb; c->ExternalQueryInterface(&IID_IPersistPropertyBag, (void**)&pb); printf("%d\n", pb != 0);
    printf("init %08lx\n", pb->InitNew()); c->Show();
    Bag b; c->sh = 9; c->text = L"hey"; c->pic.CreateFromIcon(LoadIcon(0, IDI_APPLICATION)); c->blob = MakeBlob(3); c->SetModifiedFlag();
    for (int all : {0, 1}) for (int clear : {0, 1}) { printf("save clear%d all%d %08lx\n", clear, all, pb->Save(&b, clear, all)); c->Show(); }
    printf("null %08lx %08lx\n", pb->Load(0, 0), pb->Save(0, 0, 0));
    Bag l; l.values = b.values; l.values[L"Sh"] = 22L; l.coerce = false; l.values[L"_ExtentX"] = 4000L; l.values[L"_ExtentY"] = 2000L; printf("load %08lx\n", pb->Load(&l, &lg)); c->Show();
    l.values[L"_ExtentX"] = 5L; l.values[L"_StockProps"] = 0L; l.values[L"_Version"] = 0x20001L; printf("load newer %08lx\n", pb->Load(&l, 0)); c->Show();
    Bag e; printf("load empty %08lx\n", pb->Load(&e, 0)); c->Show();
    c->throwIt = TRUE;  printf("save throw %08lx\n", pb->Save(&e, TRUE, TRUE)); c->throwIt = FALSE;
    c->sh = 55; c->SetModifiedFlag(); c->throwIt = 3; printf("load throw once %08lx\n", pb->Load(&e, 0)); c->Show(); CComPtr<IPersistStreamInit> ps; c->ExternalQueryInterface(&IID_IPersistStreamInit, (void**)&ps); CComPtr<IStream> st; CreateStreamOnHGlobal(0, TRUE, &st); c->sh = 56; ps->Save(st, TRUE); LARGE_INTEGER z{}; st->Seek(z, 0, 0); c->throwIt = 3; c->SetModifiedFlag(); printf("stream throw once %08lx\n", ps->Load(st)); c->Show();
    c->SetModifiedFlag(); c->throwIt = 4; printf("save mem %08lx mod %d\n", pb->Save(&e, TRUE, TRUE), c->IsModified()); printf("mod now %d\n", c->IsModified()); printf("load mem %08lx mod %d\n", pb->Load(&e, 0), c->IsModified()); c->throwIt = 0;
    c->SetModifiedFlag(); c->throwIt = 4; pb->Save(&e, FALSE, TRUE); c->throwIt = 0; printf("no clear %d\n", c->IsModified());
    e.result = E_ACCESSDENIED; printf("save fail %08lx\n", pb->Save(&e, TRUE, TRUE)); printf("bag refs %d %d %d\n", b.refs, l.refs, e.refs);
    TerminateProcess(GetCurrentProcess(), 0);
}
