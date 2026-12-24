#include "ol.h"
#include "ost.h"
AppT app;
struct SIt : COleServerItem { SIt(COleServerDoc* d) : COleServerItem(d, FALSE) {} BOOL OnDraw(CDC*, CSize&) override { return TRUE; } };
struct IStub : Stub {}; struct It : Dirty { using Dirty::Dirty; };
std::string Mon(IMoniker* m) { if (!m) return "null"; LPOLESTR s = nullptr; CComPtr<IBindCtx> b; CreateBindCtx(0, &b); DWORD k = 0; m->IsSystemMoniker(&k); HRESULT h = m->GetDisplayName(b, nullptr, &s); char x[80]; sprintf(x, "sys%u ", k); return x + N(s); }
int main() { Start(app); Reg reg; CString a = g_dir + L"a.dat", b = g_dir + L"b.dat"; COleObjectFactory fac(kDoc, RUNTIME_CLASS(LDoc), FALSE, L"T.D");
  for (int f = 0; f < 2; ++f) for (int comp = 0; comp < 2; ++comp) { printf("######## fac%d comp%d\n", f, comp); LT t(f ? &fac : nullptr); LDoc& d = Make(t); d.EnableCompoundFile(comp); auto& p = d.m_xPersistFile; CLSID c = kObj; LPOLESTR s;
    auto cur = [&] { s = (LPOLESTR)1; Try([&] { HRESULT h = p.GetCurFile(&s); printf(" cur %x '%s'\n", h, s == (LPOLESTR)1 ? "untouched" : P(s).c_str()); }); };
    Step("GetClassID", [&] { HRESULT h = p.GetClassID(&c); printf(" =%x %08x\n", h, c.Data1); }); cur(); d.OnNewDocument(); d.SetTitle(L"Tit"); Step("GetClassID", [&] { HRESULT h = p.GetClassID(&c); printf(" =%x %08x\n", h, c.Data1); }); cur(); 
    if (!comp) Step("save null", [&] { printf(" =%x\n", p.Save(nullptr, TRUE)); }); d.State();
    d.CDocument::SetModifiedFlag(TRUE); Step("dirty", [&] { printf(" =%x\n", p.IsDirty()); }); Step("save a remember", [&] { printf(" =%x\n", p.Save(a, TRUE)); }); d.State(); d.LS(); cur(); Step("dirty", [&] { printf(" =%x\n", p.IsDirty()); }); d.CDocument::SetModifiedFlag(TRUE);
    Step("completed", [&] { printf(" =%x\n", p.SaveCompleted(a)); }); d.State(); Step("save b copy", [&] { printf(" =%x\n", p.Save(b, FALSE)); }); d.State(); Step("completed b", [&] { printf(" =%x\n", p.SaveCompleted(b)); }); d.State(); d.LS(); cur(); Step("completed null", [&] { printf(" =%x\n", p.SaveCompleted(nullptr)); }); if (!comp) Step("save null named", [&] { printf(" =%x\n", p.Save(nullptr, TRUE)); }); if (!comp) Step("save null named copy", [&] { printf(" =%x\n", p.Save(nullptr, FALSE)); }); d.State();
    g_fail = 3; Step("save fails", [&] { printf(" =%x\n", p.Save(b, FALSE)); }); d.State(); Step("load fails", [&] { printf(" =%x\n", p.Load(b, STGM_READ)); }); d.State(); d.LS(); g_fail = 2;  Step("load fails", [&] { printf(" =%x\n", p.Load(b, 0)); }); g_fail = 0;
    for (int u = 0; u < 2; ++u) { AfxOleSetUserCtrl(u); d.CDocument::SetModifiedFlag(TRUE); Step("load a", [&] { printf(" =%x", p.Load(a, STGM_READWRITE)); printf(" user%d\n", AfxOleGetUserCtrl()); }); d.State(); d.LS(); } Step("load none", [&] { printf(" =%x\n", p.Load(g_dir + L"none", 0)); }); d.State(); Step("load null", [&] { printf(" =%x\n", p.Load(nullptr, 0)); }); d.State(); d.LS(); 
    if (f && comp) { LT t2(&fac); LDoc& e = Make(t2); p.Load(a, 0); Step("load twice", [&] { printf(" =%x\n", e.m_xPersistFile.Load(a, 0)); }); e.LS(); e.State(); e.OnCloseDocument(); } d.OnCloseDocument(); }
  reg.~Reg(); Stop(); }
