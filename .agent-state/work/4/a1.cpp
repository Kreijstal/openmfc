#include "am.h"
void Run() {
  Mon mon("mon"); Str str("str"), s2("s2"); str.data = "hello world"; s2.data = "second"; str.rd = s2.rd = E_PENDING; Bnd b("bind"); Host host(&mon); Err e;
  Safe("new", [&] { AF f; f.State("new"); L("info %lx pri %ld", f.GetBindInfo(), f.GetPriority()); f.Close(); f.State("closed"); f.EndCallbacks(); });
  auto* f = new AF;
  Safe("open async", [&] { mon.async = true; host.bind = MK_S_ASYNCHRONOUS; L("= %d", f->Open((IMoniker*)&mon, &host, &e)); e.Show(); f->State("opened"); L("getmoniker %d refs %ld", f->GetMoniker() == &mon, mon.refs); });
  auto* c = host.cb;
  Safe("callback qi", [&] { for (const IID* i : {&IID_IUnknown, &__uuidof(IBindStatusCallback), &IID_IServiceProvider, &__uuidof(IHttpNegotiate), &IID_IDispatch}) { void* p = nullptr; HRESULT h = c->QueryInterface(*i, &p); L("%s %x %d", IID_(*i), h, !!p); if (p) ((IUnknown*)p)->Release(); } c->AddRef(); L("refs %lu", c->Release()); });
  Safe("bind info", [&] { DWORD d = 99; BINDINFO i; memset(&i, 0xcc, sizeof i); i.cbSize = sizeof i; HRESULT h = c->GetBindInfo(&d, &i); L("%x flags %lx cb%lu verb%lx ext%d opt%lx", h, d, i.cbSize, i.dwBindVerb, !!i.szExtraInfo, i.dwOptions); i.cbSize = 40; i.dwBindVerb = 7; L("%x cb%lu verb%lx", c->GetBindInfo(&d, &i), i.cbSize, i.dwBindVerb); });
  Safe("priority", [&] { LONG p = 77; L("%x %ld", c->GetPriority(&p), p); });
  Safe("start", [&] { L("%x", c->OnStartBinding(0, &b)); f->State(); L("binding refs %ld %d", b.refs, f->GetBinding() == &b); });
  Safe("progress", [&] { L("%x", c->OnProgress(1, 2, BINDSTATUS_CONNECTING, L"text")); L("%x", c->OnProgress(1, 2, 3, nullptr)); }); Safe("low", [&] { L("%x", c->OnLowResource(0)); }); Safe("object", [&] { L("%x", c->OnObjectAvailable(IID_IUnknown, &b)); L("%x", c->OnObjectAvailable(IID_IUnknown, nullptr)); });
  Safe("data", [&] { Data(c, BSCF_FIRSTDATANOTIFICATION, 11, &str); f->State(); L("str refs %ld", str.refs); str.data += "!more"; Data(c, BSCF_INTERMEDIATEDATANOTIFICATION, 16, &str); L("str refs %ld", str.refs); Data(c, BSCF_LASTDATANOTIFICATION, 16, &str, nullptr); L("fmt %d", !!f->GetFormatEtc()); Data(c, 0, 5, &s2); L("refs %ld %ld", str.refs, s2.refs); L("got %s", f->got.c_str()); });
  Safe("stop", [&] { L("%x", c->OnStopBinding(S_OK, L"done")); f->State(); L("binding refs %ld", b.refs); });
  Safe("after stop", [&] { L("%x", c->OnProgress(3, 4, 5, L"x")); Data(c, 0, 5, &str); L("%x", c->OnStopBinding(E_FAIL, nullptr)); f->State(); });
  Safe("close", [&] { f->Close(); f->State(); L("refs str %ld s2 %ld mon %ld host %ld", str.refs, s2.refs, mon.refs, host.refs); });
  Safe("after close", [&] { DWORD d = 99; BINDINFO i{sizeof i}; LONG p = 77; L("info %x", c->GetBindInfo(&d, &i)); L("%lx", d); L("pri %x", c->GetPriority(&p)); L("%ld", p); L("start %x", c->OnStartBinding(0, &b)); L("prog %x", c->OnProgress(1, 2, 3, nullptr)); L("low %x", c->OnLowResource(0)); Data(c, 0, 5, &str); L("stop %x", c->OnStopBinding(S_OK, nullptr)); L("binding refs %ld", b.refs); f->State(); });
  Safe("delete", [&] { L("release %lu", c->Release()); host.cb = nullptr; f->State(); delete f; });
}
MAIN
