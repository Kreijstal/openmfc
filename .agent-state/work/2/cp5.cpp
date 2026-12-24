#include "cp.h"
template<class F> void Try(const char* n, F f) { printf(" %s:", n); __try { f(); } __except (1) { printf("CRASH"); } }
void One(DWORD t, const BYTE* in) { auto* v = new BYTE[4096]; memset(v, 0, 4096); memcpy(v, in, 32); auto& p = *new CProperty; printf("%x ", t); Try("set", [&] { printf("%d", p.Set(1, v, t)); }); printf(" raw "); if (p.GetRawValue()) Hex(p.GetRawValue(), 32);
  DWORD cb = 0x7777; void* g = p.Get(&cb); printf(" get%d cb%d ", !!g, cb); auto s = Open({}); p.WriteToStream(s); auto b = All(s); Hex(b.data(), b.size()); printf("\n"); }
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    BYTE c[][32] = {{0,0,0,0,'a',0,'b',0}, {1,0,0,0,'a',0,'b',0}, {4,0,0,0,'a',0,'b',0,'c',0,0,0}, {'a',0,'b',0,0,0}, {'a','b',0}, {3,0,0,0,'a','b',0}, {'a',0,0,0}};
    for (DWORD t : {66, 73, 74, 75}) for (auto& x : c) One(t, x);
    return TerminateProcess(GetCurrentProcess(), 0);
}
