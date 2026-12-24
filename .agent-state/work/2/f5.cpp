#include "ol.h"
#include "ost.h"
AppT app;
std::string Mon(IMoniker* m) { if (!m) return "null"; LPOLESTR s = nullptr; CComPtr<IBindCtx> b; CreateBindCtx(0, &b); DWORD k = 0; m->IsSystemMoniker(&k); m->GetDisplayName(b, nullptr, &s); char x[80]; sprintf(x, "sys%u ", k); return x + N(s); }
struct SIt : COleServerItem { SIt(COleServerDoc* d) : COleServerItem(d, FALSE) {} BOOL OnDraw(CDC*, CSize&) override { return TRUE; } };
struct RStub : Stub, IRunnableObject { bool running = false; HRESULT run = S_OK; STDMETHODIMP QueryInterface(REFIID i, void** o) override { if (i == IID_IRunnableObject) { *o = (IRunnableObject*)this; AddRef(); return S_OK; } if (i == IID_IStorage) printf("   qi storage\n"); return Stub::QueryInterface(i, o); } STDMETHODIMP_(ULONG) AddRef() override { return Stub::AddRef(); } STDMETHODIMP_(ULONG) Release() override { return Stub::Release(); } STDMETHODIMP GetRunningClass(LPCLSID) override { return E_FAIL; } STDMETHODIMP Run(LPBINDCTX) override { printf("   Run\n"); if (run == S_OK) running = true; return run; } STDMETHODIMP_(BOOL) IsRunning() override { return running; } STDMETHODIMP LockRunning(BOOL b, BOOL) override { printf("   LockRunning %d\n", b); return S_OK; } STDMETHODIMP SetContainedObject(BOOL) override { return S_OK; } };
int main() { Start(app); Reg reg; g_quiet = true; CComPtr<IBindCtx> b; CreateBindCtx(0, &b);
  { LT t; LDoc& d = Make(t); auto& c = d.m_xOleItemContainer; for (BOOL k : {TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE}) { HRESULT h = c.LockContainer(k); printf("lock%d %x ref%d lock%d\n", k, h, d.m_dwRef, d.m_bVisibleLock); } }
  LT t; LDoc& d = Make(t); auto& c = d.m_xOleItemContainer; Item *x = new Item(&d); x->extra = 1; RStub s; x->m_dwItemNumber = 1; x->m_lpObject = (Stub*)&s; 
  for (int run = 0; run < 2; ++run) { s.running = run; for (LPCWSTR n : {L"!Embedding 1", L"!Embedding 1!rest", L"Embedding 1/z", L"!!Embedding 1"}) { ULONG e = 77; IMoniker* k = (IMoniker*)1; HRESULT h = c.ParseDisplayName(b, (LPOLESTR)n, &e, &k); printf(" '%s' =%x eaten%u %s\n", N(n).c_str(), h, e, k == (IMoniker*)1 ? "untouched" : Mon(k).c_str()); } }
  g_quiet = true; printf("delims:"); for (int k = 1; k < 256; ++k) { wchar_t n[5] = {'a', (wchar_t)k, 'b', 0}; ULONG e = 0; IMoniker* m; c.ParseDisplayName(b, n, &e, &m); if (e != 3) printf(" %x(%u)", k, e); } printf("\n");
  std::wstring big(400, L'q'); ULONG e = 0; IMoniker* m = nullptr; Try([&] { printf("long %x", c.ParseDisplayName(b, big.data(), &e, &m)); printf(" eaten %u\n", e); });
  Try([&] { IMoniker* m = nullptr; printf("null eaten %x\n", c.ParseDisplayName(b, (LPOLESTR)L"!Embedding 1", nullptr, &m)); }); Try([&] { ULONG e; printf("null name %x\n", c.ParseDisplayName(b, nullptr, &e, &m)); });
  x->m_lpObject = nullptr; reg.~Reg(); Stop(); }
