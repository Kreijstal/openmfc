#include "cp.h"
template<class F> void Try(const char* n, F f) { printf(" %s:", n); __try { f(); } __except (1) { printf("CRASH"); } }
struct Limited : IStream { // accepts a number of bytes
    int left; HRESULT end; int writes = 0; Limited(int n, HRESULT h) : left(n), end(h) {}
    STDMETHODIMP QueryInterface(REFIID, void**) { return E_NOINTERFACE; } STDMETHODIMP_(ULONG) AddRef() { return 1; } STDMETHODIMP_(ULONG) Release() { return 1; }
    STDMETHODIMP Read(void* p, ULONG n, ULONG* r) { ULONG k = (int)n < left ? n : left; memset(p, 4, k); left -= k; if (r) *r = k; return k < n ? end : S_OK; }
    STDMETHODIMP Write(const void* p, ULONG n, ULONG* r) { ++writes; ULONG k = (int)n < left ? n : left; left -= k; if (r) *r = k; return k < n ? end : S_OK; }
    STDMETHODIMP Seek(LARGE_INTEGER, DWORD, ULARGE_INTEGER*) { printf("seek"); return E_FAIL; } STDMETHODIMP SetSize(ULARGE_INTEGER) { return E_FAIL; }
    STDMETHODIMP CopyTo(IStream*, ULARGE_INTEGER, ULARGE_INTEGER*, ULARGE_INTEGER*) { return E_FAIL; } STDMETHODIMP Commit(DWORD) { return S_OK; } STDMETHODIMP Revert() { return S_OK; }
    STDMETHODIMP LockRegion(ULARGE_INTEGER, ULARGE_INTEGER, DWORD) { return E_FAIL; } STDMETHODIMP UnlockRegion(ULARGE_INTEGER, ULARGE_INTEGER, DWORD) { return E_FAIL; } STDMETHODIMP Stat(STATSTG*, DWORD) { return E_FAIL; } STDMETHODIMP Clone(IStream**) { return E_FAIL; }
};
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    for (DWORD t : {73, 74, 75}) { auto& p = *new CProperty; Try("set", [&] { printf("%d", p.Set(1, (void*)L"text\xe4", t)); }); DWORD cb; void* g = p.Get(&cb); printf(" %d cb%d off%d ", !!g, cb, int((BYTE*)g - (BYTE*)p.GetRawValue())); auto s = Open({}); p.WriteToStream(s); auto b = All(s); Hex(b.data(), b.size()); s->Seek(LARGE_INTEGER{}, 0, nullptr); CProperty q; printf(" read%d ", q.ReadFromStream(s)); g = q.Get(&cb); Hex(g, cb); printf("\n"); }
    for (HRESULT h : {S_OK, S_FALSE, STG_E_MEDIUMFULL}) for (int n : {0, 3, 4, 5, 7, 8, 11, 12, 13, 14, 16, 20}) {
        long v = 5; CProperty a(1, &v, VT_I2), b(1, (void*)"abcde", VT_LPSTR), c(1, (void*)L"abcde", VT_BSTR), d(1, &v, VT_EMPTY), e(1, (void*)L"abcde", VT_LPWSTR);
        printf("%x/%d", h, n); for (CProperty* p : {&a, &b, &c, &d, &e}) { Limited l(n, h); printf(" %d", p->WriteToStream(&l)); } printf("\n");
    }
    { CProperty p(1, (void*)L"loop", VT_LPWSTR); }
    return TerminateProcess(GetCurrentProcess(), 0);
}
