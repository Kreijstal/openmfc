#include "ol.h"
AppT app; struct SD : DocT<COleServerDoc> { COleServerItem* OnGetEmbeddedItem() override { return nullptr; } };
int main(int c, char** v) { Start(app); g_quiet = true; CString a = g_dir + L"a.dat"; { CFile f(a, CFile::modeCreate | CFile::modeWrite); } COleObjectFactory fac(kDoc, RUNTIME_CLASS(LDoc), FALSE, L"T.D"); LT t; 
  { LDoc& d = Make(t); printf("ext %d\n", d.m_dwRef); for (const IID* i : {&IID_IUnknown, &IID_IPersistFile, &IID_IOleItemContainer, &IID_IOleContainer, &IID_IPersist, &IID_IParseDisplayName, &IID_IDispatch}) Try([&] { IUnknown* u = nullptr; HRESULT h = d.ExternalQueryInterface(i, (void**)&u); printf("qi %x %d same%d\n", h, !!u, u == &d.m_xPersistFile); IUnknown* w = d.GetInterface(i); printf("  gi %d pf%d ic%d\n", !!w, w == &d.m_xPersistFile, w == &d.m_xOleItemContainer); });
    CComPtr<IRunningObjectTable> r; GetRunningObjectTable(0, &r); CComPtr<IMoniker> m; CreateFileMoniker(a, &m); DWORD k = 0; Try([&] { printf("rot %x\n", r->Register(0, &d.m_xPersistFile, m, &k)); }); }
  { SD s; Try([&] { printf("server %d\n", s.Register(&fac, a)); }); }
  Stop(); }
