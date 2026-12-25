static const GUID CMDGROUP = {0x12345678, 1, 2, {1, 2, 3, 4, 5, 6, 7, 8}};
const AFX_OLECMDMAP* MapFor(const char* who, const AFX_OLECMDMAP* (PASCAL* base)()) {
    Log("map(%s)", who); const char* names[] = {"docu", "view", "main", "doc", "app"}; static AFX_OLECMDMAP_ENTRY e[5][4]; static AFX_OLECMDMAP m[5]; int n = 0; while (strcmp(names[n], who)) ++n;
    e[n][0] = {nullptr, ULONG(n + 1), UINT(401 + n)}; e[n][1] = {nullptr, 9, UINT(406 + n)}; e[n][2] = {&CMDGROUP, ULONG(n + 1), UINT(411 + n)}; e[n][3] = {nullptr, 0, 0}; m[n].lpEntries = e[n]; struct X : CCmdTarget { static const AFX_OLECMDMAP* PASCAL F() { return CCmdTarget::GetThisCommandMap(); } }; m[n].pfnGetBaseMap = &X::F; return &m[n]; }
