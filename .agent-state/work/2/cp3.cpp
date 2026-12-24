#include "cp.h"
template<class F> void Try(const char* n, F f) { printf(" %s:", n); __try { f(); } __except (1) { printf("CRASH"); } }
void Show(CProperty& p) {
    printf(" id%d type%x raw%d", p.GetID(), p.GetType(), !!p.GetRawValue()); DWORD cb = 0x7777; void* g = nullptr;
    Try("get", [&] { g = p.Get(&cb); printf("%d cb=%x ", !!g, cb); if (g && cb < 1000) Hex(g, cb); });
}
Bytes B(std::initializer_list<int> l) { Bytes b; for (int x : l) b.push_back((BYTE)x); return b; }
void Read(const char* n, const Bytes& b, bool old = true) {
    auto* p = new CProperty; long v = 0x55667788; if (old) p->Set(9, &v, VT_I4);
    auto s = Open(b); printf("read %s", n); Try("", [&] { printf("%d", p->ReadFromStream(s)); });
    ULARGE_INTEGER at{}; s->Seek(LARGE_INTEGER{}, STREAM_SEEK_CUR, &at); printf(" at%d", (int)at.QuadPart); 
    if (strstr(n, "part")) { DWORD cb = 0x7777; printf(" type%x raw%d", p->GetType(), !!p->GetRawValue()); void* g = p->Get(&cb); printf(" get%d cb%x\n", !!g, cb); } else { Show(*p); printf("\n"); }
}
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    { CProperty p; Show(p); printf("\n"); }
    { long v = 5; CProperty p(3, &v, VT_I4); Show(p); v = 6; Try("Set1", [&] { printf("%d", p.Set(&v)); }); Show(p); short w = 9; Try("Set2", [&] { printf("%d", p.Set(&w, VT_I2)); }); Show(p); p.SetID(8); p.SetType(VT_R8); printf("\n  settype"); Show(p); p.SetType(VT_I4);
      Try("null", [&] { printf("%d", p.Set(nullptr)); }); Show(p); printf("\n"); }
    for (DWORD t : {0, 1, 2, 3, 8, 30, 31, 64, 65, 66, 70, 71, 72, 0x1002, 0x1008, 0x101e, 0x101f, 0x1041}) {
        auto& p = *new CProperty; printf("novalue %x", t); long v = 5; p.Set(1, &v, VT_I4);
        Try("setnull", [&] { printf("%d", p.Set(2, nullptr, t)); }); Show(p);
        auto& q = *new CProperty; q.SetType(t); printf(" |"); Show(q); Try("write", [&] { auto s = Open({}); printf("%d ", q.WriteToStream(s)); auto b = All(s); Hex(b.data(), b.size()); }); printf("\n");
    }
    { CProperty p; printf("bad"); long v = 5; p.Set(1, &v, VT_I4); p.Set(1, &v, 1); Show(p); p.Set(1, &v, VT_I4); p.Set(1, &v, 0); Show(p); printf("\n"); }
    { CProperty p; void* m = Peek::Alloc(p, 20); printf("alloc %d %d", !!m, m == p.GetRawValue()); void* n = Peek::Alloc(p, 0); printf(" zero %d %d", !!n, n == p.GetRawValue()); Peek::Free(p); printf(" free %d", !!p.GetRawValue()); Peek::Free(p); p.SetType(VT_I4); Peek::Alloc(p, 4); Peek::Free(p); printf(" type%x\n", p.GetType()); }
    Read("empty", {}); Read("type3", B({3,0,0})); Read("type4", B({3,0,0,0})); Read("type1", B({1,0,0,0,5,6,7,8})); Read("type99", B({0x99,0,0,0,5,6,7,8})); Read("ok0", B({0,0,0,0,1}));
    Read("ref", B({3,0x40,0,0,1,2,3,4})); Read("hi", B({3,0,1,0,1,2,3,4}));
    Read("part i4", B({3,0,0,0,1,2})); Read("part i8", B({5,0,0,0,1,2,3,4})); 
    Read("part vec", B({2,0x10,0,0,3,0,0,0,1,2,3,4})); Read("part vec0", B({2,0x10,0,0,3,0}));
    Read("part lpstr", B({30,0,0,0,9,0,0,0,'a','b'})); Read("part lpstr0", B({30,0,0,0,9,0})); Read("part bstr", B({8,0,0,0,9,0,0,0,'a','b'}));
    Read("part blob", B({65,0,0,0,9,0,0,0,'a','b'})); Read("part lpwstr", B({31,0,0,0,9,0,0,0,'a','b'}));
    Read("zero lpstr", B({30,0,0,0,0,0,0,0,'a','b'})); Read("zero bstr", B({8,0,0,0,0,0,0,0,'a','b'})); Read("zero lpwstr", B({31,0,0,0,0,0,0,0,'a','b'}));
    Read("open lpstr", B({30,0,0,0,2,0,0,0,'a','b','c'})); Read("open bstr", B({8,0,0,0,2,0,0,0,'a','b','c'}));
    Read("mbcs bstr", B({8,0,0,0,5,0,0,0,0x80,0xe4,0,'x',0,1,2,3}));
    Read("vec lpstr", B({30,0x10,0,0,2,0,0,0,2,0,0,0,'a',0,0,0,2,0,0,0,'b',0,0,0,9,9}));
    Read("vec part lpstr", B({30,0x10,0,0,2,0,0,0,2,0,0,0,'a',0,0,0,2,0,0,0,'b'}));
    Read("vec part2 lpstr", B({30,0x10,0,0,2,0,0,0,2,0,0,0,'a',0,0,0}));
    Read("huge blob part", B({65,0,0,0,0xff,0xff,0xff,0xff,1,2,3}));
    Read("huge2 blob part", B({65,0,0,0,0xff,0xff,0xff,0x7f,1,2,3}));
    Read("huge lpstr part", B({30,0,0,0,0xff,0xff,0xff,0x7f,1,2,3}));
    Read("huge bstr part", B({8,0,0,0,0xff,0xff,0xff,0x7f,1,2,3}));
    Read("huge lpwstr part", B({31,0,0,0,0xff,0xff,0xff,0x7f,1,2,3}));
    Read("wrap lpwstr part", B({31,0,0,0,0,0,0,0x80,1,2,3}));
    Read("huge vec part", B({2,0x10,0,0,0xff,0xff,0xff,0x7f,1,2,3}));
    Read("huge vec clsid part", B({72,0x10,0,0,0xff,0xff,0xff,0x7f,1,2,3}));
    return TerminateProcess(GetCurrentProcess(), 0);
}
