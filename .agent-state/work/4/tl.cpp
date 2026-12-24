#include "dlg.h"
App theApp; struct TC : CTypeLibCache { using CTypeLibCache::m_cRef; } cache;
struct A : CCmdTarget { CTypeLibCache* GetTypeLibCache() override { printf(" cache(ref %d)", cache.m_cRef); return &cache; } ~A() { printf(" ~A(ref %d)", cache.m_cRef); } using CCmdTarget::OnFinalRelease; using CCmdTarget::EnableTypeLib; };
int main() { Start(); CoInitialize(0); A* a = new A; printf("enable"); a->EnableTypeLib(); printf(" ref %d\nfinal", cache.m_cRef); a->OnFinalRelease(); printf(" ref %d\n", cache.m_cRef); { A b; printf("stack"); b.EnableTypeLib(); } printf(" ref %d\n", cache.m_cRef); a = new A; printf("none"); a->OnFinalRelease(); printf(" ref %d\n", cache.m_cRef); Stop(); }
