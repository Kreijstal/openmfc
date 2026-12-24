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
START
    RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\OmfcProbe"); struct A2 : CWinAppEx { using CWinAppEx::SetRegistryKey; }; ((A2&)app).SetRegistryKey(L"OmfcProbe"); o1.v = 0x11; o2.v = 0x22;
    for (int mode = 0; mode < 4; ++mode) { L("######## mode %d", mode); BOOL sv = 0; CString key; key.Format(L"Software\\OmfcProbe\\P%d", mode); CByteArray dummy; std::vector<BYTE> data;
      { LF f; f.Open(TRUE, 1000, 700); Fill(f, false); CMDITabInfo i; i.m_bTabIcons = TRUE; if (!mode) f.EnableMDITabs(FALSE); if (mode == 1) f.EnableMDITabs(TRUE, FALSE, CMFCTabCtrl::LOCATION_TOP, TRUE); if (mode >= 2) { f.EnableMDITabbedGroups(TRUE, i); Upd(f); AreaX* a = AreaOf(f); a->MDITabNewGroup(mode == 2); Pump(); a->MoveWindowToTabGroup(G(f, 0), G(f, 1), 1); a->SetActiveTab(f.MDIGetActive()->m_hWnd); G(f, 0)->SetTabBkColor(1, RGB(1, 2, 3)); } else if (mode == 0) { f.MDIGetActive()->ShowWindow(SW_MINIMIZE); }
        Pump(); S(f, "before save"); sv = f.SaveMDIState(key); L("saved %d", sv); CMemFile m; { CArchive ar(&m, CArchive::store); AreaOf(f)->Serialize(ar); } data.resize((size_t)m.GetLength()); m.SeekToBegin(); m.Read(data.data(), (UINT)data.size()); if (mode == 0) Hex(data.data(), data.size()); while (CWnd* c = f.MDIGetActive()) c->DestroyWindow(); f.DestroyWindow(); }
      if (mode == 0) Reg(HKEY_CURRENT_USER, L"Software\\OmfcProbe");
      { LF f; f.Open(TRUE, 1000, 700); L("load missing %d", f.LoadMDIState(L"Software\\OmfcProbe\\None")); L("loading"); BOOL b = f.LoadMDIState(key); L("load %d", b); S(f, "loaded"); Pump(); Upd(f); S(f, "updated"); L("docs %d", (int)AreaOf(f)->m_lstLoadedTabDocuments.GetCount());
        L("load again"); b = f.LoadMDIState(key); L("load %d", b); Pump(); S(f, "again"); while (CWnd* c = f.MDIGetActive()) c->DestroyWindow(); f.DestroyWindow(); }
      if (mode == 2) { LF f; f.Open(TRUE, 1000, 700); f.give = false; BOOL b = f.LoadMDIState(key); L("no windows: load %d", b); S(f, "loaded"); Pump(); S(f, "pump"); f.DestroyWindow(); }
      if (mode == 2) for (size_t cut : { size_t(0), size_t(20), size_t(56), size_t(80), data.size() - 1 }) { LF f; f.Open(TRUE, 1000, 700); CMemFile m(data.data(), (UINT)cut); try { CArchive ar(&m, CArchive::load); f.EnableMDITabs(FALSE), AreaOf(f)->Serialize(ar); L("cut %d ok", (int)cut); } catch (CException* e) { L("cut %d: %hs", (int)cut, e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } Pump(); S(f, "cut"); while (CWnd* c = f.MDIGetActive()) c->DestroyWindow(); f.DestroyWindow(); }
    }
FINISH
