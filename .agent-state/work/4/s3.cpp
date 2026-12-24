#include <vector>
#include "ser.h"
int pn = 0;
struct Pane : CDockablePane { ~Pane() {} void PostNcDestroy() override {} };
struct LF : Frame {
    int mk = 0; bool give = true;
    Child* Make(LPCTSTR n, CObject* o) { static char nm[60][20]; static int k; CString s(n); int p = s.ReverseFind('\\'); sprintf(nm[k], "%ls", (LPCWSTR)(p >= 0 ? s.Mid(p + 1) : s)); Child* c = new Child(nm[k++]); c->path = s; c->obj = o; c->Open(*this); return c; }
    CMDIChildWndEx* CreateDocumentWindow(LPCTSTR n, CObject* o) override { L("  CreateDocumentWindow '%ls' obj %x", n, o ? ((Obj*)o)->v : -1); return give ? Make(n, o) : nullptr; }
    CMDIChildWndEx* CreateNewWindow(LPCTSTR n, CObject* o) override { L("  CreateNewWindow '%ls' obj %x", n, o ? ((Obj*)o)->v : -1); return give ? Make(n, o) : nullptr; }
    BOOL LoadMDIState(LPCTSTR p) override { return CMDIFrameWndEx::LoadMDIState(p); }
};
Obj o1, o2;
void Fill(LF& f, bool dup) { const char* n[] = { "A","B","C","D","E","F" }; Child* c[6]; for (int k = 0; k < 6; ++k) { c[k] = new Child(n[k]); c[k]->path.Format(L"c:\\%hs", n[k]); c[k]->Open(f, 0, WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(10 * k, 20 * k, 200 + 10 * k, 150 + 15 * k)); } c[1]->obj = &o1; c[3]->path = L""; c[4]->path = L"C:\\a"; Upd(f); f.MDIActivate(c[2]); Pump(); }
struct Stub : Child { bool veto = false; using Child::Child; LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_CLOSE || m == WM_DESTROY || m == WM_MDIDESTROY || m == WM_COMMAND || m == WM_SYSCOMMAND) L("   %s msg %x %x", nm, m, (int)w); if (m == WM_CLOSE && veto) return 0; return Child::WindowProc(m, w, l); } };
void Close(LF& f) { while (CWnd* c = f.MDIGetActive()) c->DestroyWindow(); f.DestroyWindow(); }
START
    RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\OmfcProbe"); struct A2 : CWinAppEx { using CWinAppEx::SetRegistryKey; }; ((A2&)app).SetRegistryKey(L"OmfcProbe"); o1.v = 0x11; o2.v = 0x22;
    for (int mode = 0; mode < 3; ++mode) { L("#### mode %d", mode); LF f; f.Open(TRUE, 1000, 700); CMDITabInfo i; if (!mode) f.EnableMDITabs(FALSE); if (mode == 1) f.EnableMDITabs(TRUE, FALSE); if (mode == 2) f.EnableMDITabbedGroups(TRUE, i);
      Stub* s[4]; const char* n[] = { "A","B","C","D" }; for (int k = 0; k < 4; ++k) { s[k] = new Stub(n[k]); s[k]->path = L"c:\\same"; s[k]->Open(f); } s[2]->path = L"c:\\Same"; s[3]->obj = &o1; Upd(f); if (mode == 2) { f.MDIActivate(s[1]); AreaOf(f)->MDITabNewGroup(TRUE); Pump(); }
      AreaX* a = AreaOf(f); L("save %d", a->SaveState(L"Software\\OmfcProbe\\X\\", -1)); Reg(HKEY_CURRENT_USER, L"Software\\OmfcProbe"); RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\OmfcProbe");
      a->SaveState(L"Software\\OmfcProbe\\Y", 7);
      L("load missing %d", a->LoadState(L"Software\\OmfcProbe\\None", 7)); S(f, "still"); s[1]->veto = true; L("load %d", a->LoadState(L"Software\\OmfcProbe\\Y", 7)); Pump(); S(f, "loaded with veto"); for (POSITION p = a->m_lstLoadedTabDocuments.GetHeadPosition(); p;) L(" doc '%ls'", (LPCWSTR)a->m_lstLoadedTabDocuments.GetNext(p));
      Close(f); }
    { L("#### panes"); LF f; f.Open(TRUE, 1000, 700); CMDITabInfo i; f.EnableMDITabbedGroups(TRUE, i); Child* c = new Child("A"); c->path = L"c:\\A"; c->Open(f);
      Pane p[2]; for (int k = 0; k < 2; ++k) { names[&p[k]] = k ? "p1" : "p0"; CString t; t.Format(L"Pane%d", k); L("pane %d", p[k].Create(t, &f, CRect(0, 0, 150, 150), TRUE, 900 + k, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT | CBRS_FLOAT_MULTI)); p[k].EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&p[k]); }
      CMDIChildWndEx* d = f.ControlBarToTabbedDocument(&p[0]); L("doc %s", d ? "yes" : "no"); if (d) names[d] = "D0"; Pump(); Upd(f); S(f, "pane doc");
      Arch("serialize", [&](CArchive& ar) { AreaOf(f)->Serialize(ar); });
      AreaX* a = AreaOf(f); L("save %d", a->SaveState(L"Software\\OmfcProbe\\Z", 7)); f.EnableMDITabbedGroups(FALSE, i); Arch("serialize no groups", [&](CArchive& ar) { AreaOf(f)->Serialize(ar); }); f.EnableMDITabbedGroups(TRUE, i); Pump();
      if (d) names.erase(d); L("load %d", a->LoadState(L"Software\\OmfcProbe\\Z", 7)); Pump(); S(f, "loaded"); L("pane parent %s mditabbed %d", ::GetParent(p[0].m_hWnd) == f.m_hWnd ? "frame" : "other", p[0].IsMDITabbed()); }
FINISH
