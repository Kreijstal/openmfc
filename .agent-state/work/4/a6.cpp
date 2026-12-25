#include "am.h"
struct H : AF { static void Go() { IBindHost* h = CreateBindHost(); L("%d", !!h); L("%lu", h->AddRef()); L("%lu", h->Release()); L("%lu", h->Release()); } };
void Run() { Safe("host", [&] { H::Go(); }); Safe("size", [&] { L("%d %d", (int)sizeof(CAsyncMonikerFile), RUNTIME_CLASS(CAsyncMonikerFile)->m_nObjectSize); }); }
MAIN
