#include "cp.h"
template<class F> void Try(const char* n, F f) { printf(" %s:", n); __try { f(); } __except (1) { printf("CRASH"); } }
void One(const char* what, DWORD t, const Bytes& in, bool nul = false) {
    auto value = new BYTE[4096]; memset(value, 0, 4096); if (!in.empty()) memcpy(value, in.data(), in.size());
    auto* p = new CProperty; printf("%s %04x", what, t);
    Try("set", [&] { printf("%d", p->Set(7, nul ? nullptr : value, t)); });
    printf(" type%x raw", p->GetType()); if (p->GetRawValue()) Try("", [&] { Hex(p->GetRawValue(), 48); });
    DWORD cb = 0x7777; void* g = nullptr;
    Try("\n    get", [&] { g = p->Get(&cb); printf("%d cb=%x ", !!g, cb); if (g && cb < 1000) Hex(g, cb); if (g && p->GetRawValue()) printf(" off%d", int((BYTE*)g - (BYTE*)p->GetRawValue())); });
    auto s = Open({});
    Try("\n    write", [&] { printf("%d ", p->WriteToStream(s)); });
    Bytes b = All(s); Hex(b.data(), b.size());
    s->Seek(LARGE_INTEGER{}, 0, nullptr);
    auto* q = new CProperty;
    Try("\n    read", [&] { printf("%d", q->ReadFromStream(s)); });
    LARGE_INTEGER z{}; ULARGE_INTEGER at{}; s->Seek(z, STREAM_SEEK_CUR, &at);
    printf(" at%d type%x", (int)at.QuadPart, q->GetType());
    cb = 0x7777; Try("get", [&] { g = q->Get(&cb); printf("%d cb=%x ", !!g, cb); if (cb < 1000) Hex(g, cb); }); printf(" raw"); if (q->GetRawValue()) Hex(q->GetRawValue(), 64);
    printf("\n");
}
Bytes B(std::initializer_list<int> l) { Bytes b; for (int x : l) b.push_back((BYTE)x); return b; }
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    Bytes three = B({3,0,0,0}); for (int i = 0; i < 60; ++i) three.push_back(BYTE(i + 0x11));
    for (DWORD t : {0, 1, 2, 3, 4, 5, 6, 7, 9, 10, 11, 12, 13, 16, 17, 20, 64, 72}) One("vec", 0x1000 | t, three);
    One("zero", 0x1002, B({0,0,0,0}));
    // strings behind each other
    Bytes text = B({2,0,0,0,'a','b','c',0,'d','e',0,0,'f',0,0,0,0});
    Bytes wide = B({2,0,0,0,'a',0,'b',0,'c',0,0,0,'d',0,'e',0,0,0,0,0,'f',0,0,0,0,0});
    Bytes count = B({2,0,0,0,4,0,0,0,'a','b','c',0,3,0,0,0,'d','e',0,0,'f',0,0,0});
    Bytes wcount = B({2,0,0,0,4,0,0,0,'a',0,'b',0,'c',0,0,0,3,0,0,0,'d',0,'e',0,0,0,0,0,'f',0,0,0});
    for (DWORD t : {8, 30, 31, 66, 67, 68, 69, 65, 70, 71, 73}) { One("text", 0x1000 | t, text); One("wide", 0x1000 | t, wide); One("count", 0x1000 | t, count); One("wcount", 0x1000 | t, wcount); }
    return TerminateProcess(GetCurrentProcess(), 0);
}
