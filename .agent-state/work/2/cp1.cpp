#include "cp.h"
#include <crtdbg.h>
template<class F> void Try(const char* n, F f) { printf(" %s:", n); __try { f(); } __except (1) { printf("CRASH"); } }
BYTE buf[4096];
void One(DWORD t, const void* value) {
    auto* mem = new BYTE[1024]; memset(mem, 0xcc, 1024);
    auto* p = new (mem) CProperty; printf("%04x", t);
    Try("set", [&] { printf("%d", p->Set(7, (LPVOID)value, t)); });
    printf(" id%d type%x raw%d", p->GetID(), p->GetType(), !!p->GetRawValue());
    DWORD cb = 0x7777; void* g = nullptr;
    Try("get", [&] { g = p->Get(&cb); printf("%d cb=%x ", !!g, cb); if (cb < 1000) Hex(g, cb); if (g && p->GetRawValue()) printf(" off%d", int((BYTE*)g - (BYTE*)p->GetRawValue())); });
    Try("get0", [&] { printf("%d", g == p->Get()); });
    auto s = Open({});
    Try("write", [&] { printf("%d ", p->WriteToStream(s)); });
    Bytes b = All(s); Hex(b.data(), b.size());
    s->Seek(LARGE_INTEGER{}, 0, nullptr);
    auto* q = new (new BYTE[1024]) CProperty;
    Try("read", [&] { printf("%d", q->ReadFromStream(s)); });
    LARGE_INTEGER z{}; ULARGE_INTEGER at{}; s->Seek(z, STREAM_SEEK_CUR, &at);
    printf(" at%d id%d type%x", (int)at.QuadPart, q->GetID(), q->GetType());
    cb = 0x7777; Try("get", [&] { g = q->Get(&cb); printf("%d cb=%x ", !!g, cb); if (cb < 1000) Hex(g, cb); });
    printf("\n");
}
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    for (int i = 0; i < 4096; ++i) buf[i] = BYTE(i + 1);
    for (DWORD t = 0; t <= 80; ++t) {
        if (t == VT_LPSTR || t == VT_LPWSTR || t == VT_BSTR || t == VT_BLOB || t == VT_CF || (t >= 65 && t <= 71) || t == VT_STREAMED_OBJECT) continue;
        if (t > 32 && t < 64) continue;
        One(t, buf);
    }
    One(VT_LPSTR, L"wide"); One(VT_LPSTR, "ansi\0\0\0"); One(VT_LPWSTR, L"wide"); One(VT_BSTR, L"wide"); One(VT_LPSTR, L""); One(VT_LPWSTR, L"");One(VT_LPWSTR, L"abc");One(VT_BSTR, L"\x20ac\xe4z");One(VT_LPSTR, L"\x20ac\xe4z");One(VT_LPWSTR, L"\x20ac\xe4z");
    struct { DWORD n; BYTE d[8]; } blob = {5, {1,2,3,4,5,6,7,8}};
    for (DWORD t : {65, 66, 67, 68, 69, 70, 71}) One(t, &blob);
    blob.n = 0; One(VT_BLOB, &blob);
    return TerminateProcess(GetCurrentProcess(), 0);
}
