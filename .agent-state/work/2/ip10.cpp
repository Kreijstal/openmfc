#define OLEMAPS
#include "ipm.h"
static const GUID CMDGROUP = {0x12345678, 1, 2, {1, 2, 3, 4, 5, 6, 7, 8}};
const AFX_OLECMDMAP* MapFor(const char* who, const AFX_OLECMDMAP* (PASCAL* base)()) {
    Log("map(%s)", who); const char* names[] = {"docu", "view", "main", "doc", "app"}; static AFX_OLECMDMAP_ENTRY e[5][4]; static AFX_OLECMDMAP m[5]; int n = 0; while (strcmp(names[n], who)) ++n;
    e[n][0] = {nullptr, ULONG(n + 1), UINT(401 + n)}; e[n][1] = {nullptr, 9, UINT(406 + n)}; e[n][2] = {&CMDGROUP, ULONG(n + 1), UINT(411 + n)}; e[n][3] = {nullptr, 0, 0}; m[n].lpEntries = e[n]; struct X : CCmdTarget { static const AFX_OLECMDMAP* PASCAL F() { return CCmdTarget::GetThisCommandMap(); } }; m[n].pfnGetBaseMap = &X::F; return &m[n]; }
int main(int, char**) {
    Init();
    Kinds([](Setup& s) { VARS logFrames = false; CComQIPtr<IOleCommandTarget> t(f), u(d);
        for (IOleCommandTarget* x : {t.p, u.p}) if (x) { puts(x == t ? "main target" : "doc target"); OLECMD c[10]; for (int i = 0; i < 10; ++i) c[i] = {(ULONG)i, 9}; HRESULT h = x->QueryStatus(0, 10, c, 0); printf("query %08lx:", h); for (auto& q : c) printf(" %lx", q.cmdf); Flush("");
          h = x->QueryStatus(&CMDGROUP, 6, c, 0); printf("group %08lx:", h); for (auto& q : c) printf(" %lx", q.cmdf); Flush("");
          for (int id = 0; id < 10; ++id) { h = x->Exec(0, id, 0, 0, 0); printf("exec %d %08lx ", id, h); Flush(""); } for (int id : {1, 5, 6}) { h = x->Exec(&CMDGROUP, id, 0, 0, 0); printf("exec group %d %08lx ", id, h); Flush(""); } CALL(x->Exec(0, 2, OLECMDEXECOPT_SHOWHELP, 0, 0)); CALL(x->Exec(0, 3, OLECMDEXECOPT_DODEFAULT, 0, 0)); }
    }, {0, 1});
    Done();
}
