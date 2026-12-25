#define OLEMAPS
#define ITEMBASE COleDocObjectItem
#define DOCITEM
#include "ipm.h"
static const GUID CMDGROUP = {0x12345678, 1, 2, {1, 2, 3, 4, 5, 6, 7, 8}};
const AFX_OLECMDMAP* MapFor(const char* who, const AFX_OLECMDMAP* (PASCAL* base)()) {
    Log("map(%s)", who); const char* names[] = {"docu", "view", "main", "doc", "app"}; static AFX_OLECMDMAP_ENTRY e[5][4]; static AFX_OLECMDMAP m[5]; int n = 0; while (strcmp(names[n], who)) ++n;
    e[n][0] = {nullptr, ULONG(n + 1), UINT(401 + n)}; e[n][1] = {nullptr, 9, UINT(406 + n)}; e[n][2] = {&CMDGROUP, ULONG(n + 1), UINT(411 + n)}; e[n][3] = {nullptr, 0, 0}; m[n].lpEntries = e[n]; struct X : CCmdTarget { static const AFX_OLECMDMAP* PASCAL F() { return CCmdTarget::GetThisCommandMap(); } }; m[n].pfnGetBaseMap = &X::F; return &m[n]; }
int main(int, char**) {
    Init();
    Kinds([](Setup& s) { VARS logFrames = false; CComQIPtr<IOleCommandTarget> t(f), u(d);
        struct Text { OLECMDTEXT t; WCHAR more[80]; };
        auto q = [&](const char* what, ULONG id, DWORD flag, int buf, DWORD in = 0xffffffff, const GUID* g = nullptr, int n = 1) { OLECMD c[3] = {{id, in}, {id, in}, {id, in}}; Text x; memset(&x, 'z', sizeof x); x.t.cmdtextf = flag; x.t.cwActual = 77; x.t.cwBuf = buf; x.t.rgwz[0] = L'?'; x.t.rgwz[1] = 0; HRESULT h = t->QueryStatus(g, n, c, flag == 99 ? nullptr : &x.t); printf("%s id%lu %08lx cmdf %lx,%lx text f%lx act%lu '%s'", what, id, h, c[0].cmdf, c[1].cmdf, x.t.cmdtextf, x.t.cwActual, Narrow(std::wstring(x.t.rgwz, buf).c_str()).c_str()); Flush(""); };
        for (DWORD in : {0u, 0xffffffffu, 1u, 2u, 4u, 8u}) { q("nohandler", 2, 99, 0, in); q("unknown", 77, 99, 0, in); }
        for (int mode = 0; mode < 9; ++mode) { viewCmd = [&](UINT id, int c, void* e, AFX_CMDHANDLERINFO* i) { if (id != 402) return -1; if (c == CN_UPDATE_COMMAND_UI) { CCmdUI* u = (CCmdUI*)e; if (i) return 1; switch (mode) { case 0: return 0; case 1: u->Enable(TRUE); break; case 2: u->Enable(FALSE); break; case 3: u->SetCheck(1); break; case 4: u->SetCheck(2); break; case 5: u->SetCheck(0); break; case 6: u->SetText(L"Text\nTip"); break; case 7: u->SetRadio(TRUE); break; case 8: u->Enable(TRUE); u->SetCheck(1); u->SetText(L"abcdefghij"); break; } Log("ui(id%u idx%u max%u)", u->m_nID, u->m_nIndex, u->m_nIndexMax); return 1; } if (i) return 1; Log("EXEC(%d)", e != 0); return 1; };
            printf("mode %d\n", mode); q("q", 2, 99, 0); q("name", 2, OLECMDTEXTF_NAME, 40); q("status", 2, OLECMDTEXTF_STATUS, 40); if (mode == 8 || mode == 6) { q("short", 2, OLECMDTEXTF_NAME, 5); q("one", 2, OLECMDTEXTF_NAME, 1); q("none", 2, OLECMDTEXTF_NONE, 40); q("three", 2, OLECMDTEXTF_NAME, 40, 0, nullptr, 3); } if (mode == 0 || mode == 1) q("name0", 2, OLECMDTEXTF_NAME, 40, 0);
            for (DWORD opt : {0u, 1u, 2u, 3u}) CALL(t->Exec(0, 2, opt, 0, 0)); }
        viewCmd = nullptr; CALL(t->Exec(0, 77, 3, 0, 0)); CALL(t->Exec(0, 77, 0, 0, 0)); CComVariant a(3), b; CALL(t->Exec(0, 2, 0, &a, &b));
        CALL(t->QueryStatus(0, 0, 0, 0)); { OLECMD c{2, 0}; CALL(t->QueryStatus(0, 0, &c, 0)); }
        { CView* sv = s.view; (docFrame ? docFrame : mainFrame)->SetActiveView(nullptr); trace.clear(); CALL(t->Exec(0, 2, 0, 0, 0)); (docFrame ? docFrame : mainFrame)->SetActiveView(sv); }
    }, {0});
    Done();
}
