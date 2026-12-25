#include "am.h"
void Run() {
  Safe("bindinfo members", [&] { Mon mon("mon"); mon.async = true; Host h(&mon); Err e; AF f; f.Open((IMoniker*)&mon, &h, &e); for (int size : {128, 136, 200}) { BYTE b[256]; memset(b, 0xcc, sizeof b); auto* i = (BINDINFO*)b; i->cbSize = size; DWORD d; L("%x", h.cb->GetBindInfo(&d, i)); std::string s; for (int k = 0; k < 256; ++k) if (b[k] != 0xcc) { char t[20]; sprintf(t, "%d=%x ", k, b[k]); s += t; } L("%s", s.c_str()); } L("ext %d med %d", (int)offsetof(BINDINFO, szExtraInfo), (int)offsetof(BINDINFO, stgmedData)); g_throw = 2; BYTE b[128]; memset(b, 0xcc, 128); auto* i = (BINDINFO*)b; i->cbSize = 128; DWORD d; L("%x", h.cb->GetBindInfo(&d, i)); L("ext %d", !!i->szExtraInfo); g_throw = 0; });
  for (int cause : {0, 1, 3}) for (int os : {-1, 0, 5}) for (int url = 0; url < 2; ++url) Safe("old error", [&] { printf("cause %d os %d url %d\n", cause, os, url); Mon mon("mon"); mon.async = true; Host h(&mon); Err e; e.m_cause = cause; e.m_lOsError = os; AF f; L("= %d", url ? f.Open(L"file:///c:/x", &h, &e) : f.Open((IMoniker*)&mon, &h, &e)); e.Show(); f.State(); });
}
MAIN
