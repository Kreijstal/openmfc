#include "ipf.h"
struct M : COleIPFrameWnd { static void Go() { auto* m = COleIPFrameWnd::GetThisMessageMap(); for (int k = 0; k < 2; ++k) { printf("map %d\n", k); std::vector<std::string> v; for (auto* e = m->lpEntries; e->nSig; ++e) { char b[90]; sprintf(b, "%x %x %x %x sig%d", e->nMessage, e->nCode, e->nID, e->nLastID, (int)e->nSig); v.push_back(b); } if (k) std::sort(v.begin(), v.end()); for (auto& s : v) puts(s.c_str()); m = m->pfnGetBaseMap(); } } };
void Run() { M::Go(); }
MAIN
