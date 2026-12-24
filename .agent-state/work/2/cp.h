#include <afxctl.h>
#include <afxole.h>
#include <cstdio>
#include <cstring>
#include <vector>
#define IMP __declspec(dllimport)
struct Peek;
class IMP CProperty {
public:
    CProperty(); CProperty(DWORD, const LPVOID, DWORD); ~CProperty();
    BOOL Set(DWORD, const LPVOID, DWORD); BOOL Set(const LPVOID, DWORD); BOOL Set(const LPVOID);
    LPVOID Get(DWORD*); LPVOID Get(); DWORD GetType(); void SetType(DWORD); DWORD GetID(); void SetID(DWORD); LPVOID GetRawValue();
    BOOL WriteToStream(IStream*); BOOL ReadFromStream(IStream*);
private:
    LPVOID AllocValue(ULONG); void FreeValue();
    friend struct Peek;
public:
    DWORD a, b; void* v; void* extra[6];
};
struct Peek { static void* Alloc(CProperty& p, ULONG n) { return p.AllocValue(n); } static void Free(CProperty& p) { p.FreeValue(); } };
using Bytes = std::vector<BYTE>;
inline CComPtr<IStream> Open(const Bytes& b) { CComPtr<IStream> s; CreateStreamOnHGlobal(nullptr, TRUE, &s); ULARGE_INTEGER z; z.QuadPart = b.size(); s->SetSize(z); if (!b.empty()) s->Write(b.data(), (ULONG)b.size(), nullptr); s->Seek(LARGE_INTEGER{}, 0, nullptr); return s; }
inline Bytes All(IStream* s) { STATSTG t{}; s->Stat(&t, STATFLAG_NONAME); Bytes b((size_t)t.cbSize.QuadPart); s->Seek(LARGE_INTEGER{}, 0, nullptr); ULONG r = 0; if (!b.empty()) s->Read(b.data(), (ULONG)b.size(), &r); return b; }
inline void Hex(const void* p, size_t n) { if (!p) { printf("null"); return; } if (n > 96) { printf("[%zu]", n); n = 96; } for (size_t i = 0; i < n; ++i) printf("%02x", ((const BYTE*)p)[i]); }
