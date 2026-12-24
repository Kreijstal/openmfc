#include "dlg.h"
#include <afxctl.h>
#include <afxdb.h>
App theApp;
struct Disp : IDispatch { VARIANT v{}; HRESULT hr = S_OK; HRESULT name = S_OK;
    STDMETHODIMP QueryInterface(REFIID i, void** p) override { if (i == IID_IUnknown || i == IID_IDispatch) { *p = this; return S_OK; } *p = nullptr; return E_NOINTERFACE; }
    STDMETHODIMP_(ULONG) AddRef() override { return 2; } STDMETHODIMP_(ULONG) Release() override { return 1; }
    STDMETHODIMP GetTypeInfoCount(UINT* n) override { *n = 0; return S_OK; } STDMETHODIMP GetTypeInfo(UINT, LCID, ITypeInfo**) override { return E_NOTIMPL; }
    STDMETHODIMP GetIDsOfNames(REFIID, LPOLESTR* n, UINT, LCID, DISPID* d) override { printf(" ids(%ls)", *n); *d = 7; return name; }
    STDMETHODIMP Invoke(DISPID, REFIID, LCID, WORD f, DISPPARAMS* a, VARIANT* r, EXCEPINFO*, UINT*) override {
        if (f & DISPATCH_PROPERTYPUT) { VARIANT s{}; VariantChangeType(&s, &a->rgvarg[0], 0, VT_BSTR); printf(" put(vt %d '%ls')", a->rgvarg[0].vt, s.bstrVal ? s.bstrVal : L"?"); } else { printf(" get"); if (r) VariantCopy(r, &v); } return hr; } } disp, disp2;
struct P : COlePropertyPage { std::function<void(CDataExchange*)> f; P() : COlePropertyPage(0, 0) {} ~P() {} void DoDataExchange(CDataExchange* p) override { if (f) f(p); } using COlePropertyPage::m_arrayDDP; };
P* pg;
void ex(const char* n, BOOL save, std::function<void(CDataExchange*)> g) {
    printf("%s %d:", n, save); CDataExchange x(pg, save); 
    Guard(n, [&] { try { g(&x); } catch (CException* e) { printf(" %s", e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } }); printf(" | last %u pending %d\n", x.m_idLastControl, (int)pg->m_arrayDDP.GetSize());
}
template<class T> void one(const char* n, T v, const VARIANT& got) {
    disp.v = got; ex(n, 0, [&](CDataExchange* p) { DDP_Text(p, 100, v, L"Prop"); }); CString s; if constexpr (std::is_same_v<T, CString>) printf("  '%ls'\n", (LPCWSTR)v); else printf("  %g\n", (double)v);
    ex(n, 1, [&](CDataExchange* p) { DDP_Text(p, 100, v, L"Prop"); printf(" then"); if constexpr (std::is_same_v<T, CString>) v = L"new"; else v = 9; DDP_PostProcessing(p); });
}
int main() {
    Start(); CoInitialize(nullptr);
    Guard("page", [&] { pg = new P; Tpl t(WS_POPUP | WS_VISIBLE | DS_SETFONT, 0, 0, 200, 100, L"T", L"MS Shell Dlg", 8);
        t.item(L"EDIT", L"5", WS_TABSTOP, 100, 5, 5, 100, 12).item(L"BUTTON", L"c", BS_AUTOCHECKBOX, 102, 5, 40, 50, 12).item(L"BUTTON", L"r1", WS_GROUP | BS_AUTORADIOBUTTON, 110, 5, 60, 50, 12).item(L"BUTTON", L"r2", BS_AUTORADIOBUTTON, 111, 5, 72, 50, 12);
        printf("create %d\n", pg->CDialog::CreateIndirect(t.get(), nullptr)); IUnknown* o[2] = {&disp, &disp2}; printf("set %lx\n", pg->m_xPropertyPage.SetObjects(1, o)); });
    VARIANT i{}; i.vt = VT_I4; i.lVal = 42; VARIANT s{}; s.vt = VT_BSTR; s.bstrVal = SysAllocString(L"text"); VARIANT b{}; b.vt = VT_BOOL; b.boolVal = -1;
    one<BYTE>("byte", 1, i); one<short>("short", 1, i); one<int>("int", 1, i); one<UINT>("uint", 1, i); one<long>("long", 1, i); one<DWORD>("dword", 1, i); one<float>("float", 1, i); one<double>("double", 1.5, i); one<CString>("str", L"o", s); 
    int v = 0; disp.v = b; ex("check", 0, [&](CDataExchange* p) { DDP_Check(p, 102, v, L"C"); }); printf("  %d\n", v); for (int k : {0, 1, 2}) { v = k; ex("check", 1, [&](CDataExchange* p) { DDP_Check(p, 102, v, L"C"); DDP_PostProcessing(p); }); }
    disp.v = i; ex("radio", 0, [&](CDataExchange* p) { DDP_Radio(p, 110, v, L"R"); }); printf("  %d\n", v); for (int k : {-1, 1}) { v = k; ex("radio", 1, [&](CDataExchange* p) { DDP_Radio(p, 110, v, L"R"); DDP_PostProcessing(p); }); }
    v = 3; int w = 4; ex("two", 1, [&](CDataExchange* p) { DDP_Text(p, 100, v, L"A"); DDP_Text(p, 100, w, L"B"); DDP_Check(p, 999, w, L"C"); DDP_PostProcessing(p); }); ex("post again", 1, [&](CDataExchange* p) { DDP_PostProcessing(p); }); ex("post load", 0, [&](CDataExchange* p) { DDP_PostProcessing(p); });
    ex("pend", 1, [&](CDataExchange* p) { DDP_Text(p, 100, v, L"A"); }); ex("pend load", 0, [&](CDataExchange* p) { DDP_PostProcessing(p); }); ex("pend more", 1, [&](CDataExchange* p) { DDP_Text(p, 100, w, L"B"); DDP_PostProcessing(p); });
    disp.hr = E_FAIL; ex("fail", 0, [&](CDataExchange* p) { DDP_Text(p, 100, v, L"A"); }); printf("  %d\n", v); ex("fail", 1, [&](CDataExchange* p) { DDP_Text(p, 100, v, L"A"); DDP_Text(p, 100, w, L"B"); DDP_PostProcessing(p); }); ex("after", 1, [&](CDataExchange* p) { DDP_PostProcessing(p); });
    disp.hr = S_OK; disp.name = E_FAIL; ex("name", 0, [&](CDataExchange* p) { DDP_Text(p, 100, v, L"A"); }); printf("  %d\n", v); ex("name", 1, [&](CDataExchange* p) { DDP_Text(p, 100, v, L"A"); DDP_PostProcessing(p); }); disp.name = S_OK;
    HMODULE m = GetModuleHandle(L"mfc140u.dll"); if (!m) m = GetModuleHandle(L"openmfc.dll");
    auto End = [&](const char* n, int ord, void* val, int id = 100) { auto f = (void(*)(CDataExchange*, int, void*, LPCTSTR))GetProcAddress(m, MAKEINTRESOURCEA(ord)); if (!f) { printf("no %s\n", n); return; } for (int save : {0, 1}) ex(n, save, [&](CDataExchange* p) { f(p, id, val, L"E"); }); };
    BYTE y = 1; short h = 2; double d = 1.5; float fl = 2.5f; CString cs = L"cs"; long l = 6; v = 7; UINT u = 8; DWORD dw = 9;
    void* vals[] = {&v, &v, &y, &h, &v, &u, &l, &dw, &fl, &d, &cs}; const char* names[] = {"EndCheck", "EndRadio", "EndByte", "EndShort", "EndInt", "EndUint", "EndLong", "EndDword", "EndFloat", "EndDouble", "EndString"};
    for (int k = 0; k < 11; ++k) End(names[k], 3557 + k, vals[k]); End("missing text", 3561, &v, 999); End("missing check", 3557, &v, 999);
    pg->SetControlStatus(100, FALSE); End("clean text", 3561, &v); End("clean check", 3557, &v); End("clean radio", 3558, &v); printf("st %d\n", pg->GetControlStatus(100)); pg->SetControlStatus(100, TRUE); End("dirty text", 3561, &v); printf("st %d missing %d\n", pg->GetControlStatus(100), pg->GetControlStatus(999));
    disp.hr = E_FAIL; End("fail text", 3561, &v); disp.hr = S_OK; pg->m_xPropertyPage.SetObjects(0, nullptr); End("no obj", 3561, &v);
    { IUnknown* o[2] = {&disp, &disp2}; pg->m_xPropertyPage.SetObjects(2, o); }
    ex("null name", 1, [&](CDataExchange* p) { DDP_Text(p, 100, v, L""); DDP_PostProcessing(p); }); ex("empty check", 1, [&](CDataExchange* p) { DDP_Check(p, 100, v, L""); DDP_PostProcessing(p); }); ex("empty load", 0, [&](CDataExchange* p) { DDP_Text(p, 100, v, L""); });
    CDialog plain; Tpl t2(WS_POPUP, 0, 0, 10, 10); plain.CreateIndirect(t2.get()); { CDataExchange x(&plain, 0); Guard("not a page", [&] { try { DDP_PostProcessing(&x); printf("plain load ok\n"); } catch (CException* e) { printf("%s\n", e->GetRuntimeClass()->m_lpszClassName); } }); }
    Stop();
}
