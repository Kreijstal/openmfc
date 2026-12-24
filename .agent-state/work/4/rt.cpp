#include "dlg.h"
#include <afxole.h>
#include <afxtempl.h>
App theApp;
struct A : CCmdTarget { A() { EnableAutomation(); } ~A() { printf(" ~A(state %d)", AfxGetModuleState() == m_pModuleState); } using CCmdTarget::GetDispEntry; using CCmdTarget::OnFinalRelease; using CCmdTarget::GetTypeLibCache; using CCmdTarget::GetTypeInfoCount; using CCmdTarget::OnCreateAggregates; using CCmdTarget::m_dwRef; using CCmdTarget::m_pModuleState; long p = 0; void f() {} void g(long) {}
    BOOL V(LPMSG m, HWND h, LPCRECT r) { printf(" V(%d,%d,%d)", m != 0, h != 0, r != 0); return 7; } BOOL V2(LPMSG, HWND, LPCRECT) { printf(" V2"); return 0; } BOOL VS(LPMSG, HWND, LPCRECT) { printf(" VS"); return 3; } DECLARE_DISPATCH_MAP() DECLARE_MESSAGE_MAP() };
BEGIN_DISPATCH_MAP(A, CCmdTarget) DISP_FUNCTION(A, "f", A::f, VT_EMPTY, VTS_NONE) DISP_FUNCTION_ID(A, "g", 5, A::g, VT_EMPTY, VTS_I4) DISP_PROPERTY(A, "p", p, VT_I4) DISP_PROPERTY_ID(A, "q", 2, p, VT_I4) DISP_FUNCTION_ID(A, "neg", -5, A::g, VT_EMPTY, VTS_I4) DISP_DEFVALUE(A, "p") END_DISPATCH_MAP()
BEGIN_MESSAGE_MAP(A, CCmdTarget) ON_OLEVERB(0xF000, A::V) ON_COMMAND(5, &A::f) ON_STDOLEVERB(-3, A::VS) ON_OLEVERB(0xF001, A::V2) ON_STDOLEVERB(1, A::VS) END_MESSAGE_MAP()
struct B : A { void h() {} DECLARE_DISPATCH_MAP() DECLARE_MESSAGE_MAP() };
BEGIN_DISPATCH_MAP(B, A) DISP_FUNCTION(B, "h", B::h, VT_EMPTY, VTS_NONE) DISP_FUNCTION_ID(B, "h5", 5, B::h, VT_EMPTY, VTS_NONE) DISP_FUNCTION_ID(B, "h10001", 0x10001, B::h, VT_EMPTY, VTS_NONE) END_DISPATCH_MAP()
BEGIN_MESSAGE_MAP(B, A) ON_OLEVERB(0xF123, B::V2) ON_OLEVERB(0x1111, B::V) END_MESSAGE_MAP()
struct S0 : CObject { DECLARE_SERIAL(S0) }; IMPLEMENT_SERIAL(S0, CObject, 3) struct S1 : CObject { DECLARE_DYNCREATE(S1) }; IMPLEMENT_DYNCREATE(S1, CObject) struct S2 : CObject { DECLARE_SERIAL(S2) }; IMPLEMENT_SERIAL(S2, CObject, VERSIONABLE_SCHEMA | 1)
int main() {
    Start(); OleInitialize(0);
    { A a; B b; for (A* t : {&a, (A*)&b}) { printf("disp"); for (long id : {0L, 1L, 2L, 3L, 4L, 5L, 6L, 7L, -1L, -5L, -6L, 0x10000L, 0x10001L, 0x10002L, 0x10003L, 0x10005L, 0x10006L, 0x20001L, 0x20000L, 0x7fffffffL, (long)0x80010001L}) { auto* e = t->GetDispEntry(id); printf(" %lx:%ls/%d", id, e ? e->lpszName ? e->lpszName : L"(noname)" : L"-", e ? e->vt : 0); } printf("\n");
        printf("verbs"); for (long v : {0L, 1L, 2L, 3L, 4L, 5L, -1L, -3L, 77L}) { MSG m{}; RECT r{}; try { BOOL x = t->DoOleVerb(v, v ? &m : 0, 0, v ? &r : 0); printf(" [%ld=%d]", v, x); } catch (CException* e) { TCHAR w[200]; printf(" [%ld %s %lx]", v, e->GetRuntimeClass()->m_lpszClassName, e->IsKindOf(RUNTIME_CLASS(COleException)) ? ((COleException*)e)->m_sc : 0); e->Delete(); } } printf("\nenum"); IEnumOLEVERB* e = (IEnumOLEVERB*)5; BOOL x = t->EnumOleVerbs(&e); printf(" %d", x); if (x && e) { OLEVERB o; while (e->Next(1, &o, 0) == S_OK) { printf(" (%ld %x %x '%ls')", o.lVerb, o.fuFlags, o.grfAttribs, o.fuFlags == 0 ? o.lpszVerbName : L"?"); CoTaskMemFree(o.lpszVerbName); } printf(" rel %lu", e->Release()); } printf("\n"); }
        printf("misc %d %u %d\n", a.GetTypeLibCache() != 0, a.GetTypeInfoCount(), a.OnCreateAggregates()); }
    { struct N : CCmdTarget {} n; IEnumOLEVERB* e = (IEnumOLEVERB*)5; printf("noverbs %d", n.EnumOleVerbs(&e)); printf(" %d", e == 0); try { printf(" do %d\n", n.DoOleVerb(0, 0, 0, 0)); } catch (CException* x) { printf(" %s\n", x->GetRuntimeClass()->m_lpszClassName); } }
    { A* a = new A; printf("final"); a->OnFinalRelease(); printf("\nrelease"); A* c = new A; printf(" %lu", c->InternalRelease()); printf("\n"); }
    for (auto* s : {L"", L"a", L"abc", L"\u0100\uffff", L"Some longer text with \u00e9"}) printf("hash %u\n", HashKey<LPCWSTR>(s)); Guard("hash0", [] { try { printf("hash null %u\n", HashKey<LPCWSTR>(nullptr)); } catch (CException* e) { printf("%s\n", e->GetRuntimeClass()->m_lpszClassName); } });
    { S0 a; S1 b; S2 c; CObject* o[] = {&a, &b, &c}; for (auto* p : o) printf("ser %d", p->IsSerializable()); struct CT : CCmdTarget {} t; printf(" %d %d\n", t.IsSerializable(), theApp.IsSerializable()); }
    { CSimpleStringT<wchar_t, true> s(L"x", AfxGetStringManager()); CSimpleStringT<wchar_t, false>& r = s; printf("same %d\n", (void*)&r == (void*)&s); }
    // window classes
    auto reg = [](const wchar_t* n, HINSTANCE h, UINT st = 0) { WNDCLASS w{}; w.lpszClassName = n; w.hInstance = h; w.lpfnWndProc = ::DefWindowProc; w.style = st; SetLastError(0); BOOL r = -1; Guard("reg", [&] { r = AfxRegisterClass(&w); }); WNDCLASS q{}; printf("reg %ls = %d exists %d style %x err %lu\n", n, r, GetClassInfo(h, n, &q) != 0, q.style, GetLastError()); };
    HINSTANCE h = AfxGetInstanceHandle(); auto* ms = AfxGetModuleState(); printf("dll %d\n", ms->m_bDLL); reg(L"One", h); reg(L"One", h, CS_DBLCLKS); reg(L"", h); reg(L"Two", h, 0xffffffff); ms->m_bDLL = TRUE; auto un = [&] { printf("  unreg '"); for (auto* p = (LPCWSTR)ms->m_strUnregisterList; *p; ++p) if (*p == '\n') printf("|"); else printf("%lc", *p); printf("'\n"); }; un(); reg(L"One", h); un(); reg(L"Three", h); un(); reg(L"Three", h); un(); reg(L"Four", h); un(); reg(L"Bad", h, 0xffffffff); un(); ms->m_strUnregisterList.Empty(); ms->m_bDLL = FALSE;
    Stop();
}
