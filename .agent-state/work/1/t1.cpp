#include "pc.h"
struct Tab : CTabbedPane { DECLARE_SERIAL(Tab)
public:
    void Serialize(CArchive& ar) override { ar.Flush(); printf("Tab.Serialize %s store %d at %d\n", N(this), ar.IsStoring(), ar.IsStoring() ? (int)ar.GetFile()->GetPosition() : -1); CTabbedPane::Serialize(ar); }
    void SerializeTabWindow(CArchive& ar) override { if (ar.IsStoring()) ar.Flush(); printf("Tab.SerializeTabWindow %d at %d wnd %d\n", ar.IsStoring(), ar.IsStoring() ? (int)ar.GetFile()->GetPosition() : -1, m_hWnd != 0); CTabbedPane::SerializeTabWindow(ar); }
    void SaveSiblingBarIDs(CArchive& ar) override { ar.Flush(); printf("Tab.SaveSiblingBarIDs at %d\n", (int)ar.GetFile()->GetPosition()); CTabbedPane::SaveSiblingBarIDs(ar); }
    BOOL Create(LPCTSTR t, CWnd* p, const RECT& r, BOOL g, UINT id, DWORD st, DWORD tst, DWORD cst, CCreateContext* c) override { printf("Tab.Create '%S' parent %s %s grip %d id %d style %x tab %x cb %x ctx %d\n", t ? t : L"(null)", N(p), R0(r).c_str(), g, (int)id, (int)st, (int)tst, (int)cst, c != 0); return CTabbedPane::Create(t, p, r, g, id, st, tst, cst, c); }
    BOOL CreateEx(DWORD x, LPCTSTR t, CWnd* p, const RECT& r, BOOL g, UINT id, DWORD st, DWORD tst, DWORD cst, CCreateContext* c) override { printf("Tab.CreateEx %x\n", (int)x); return CTabbedPane::CreateEx(x, t, p, r, g, id, st, tst, cst, c); }
    void ApplyRestoredTabInfo(BOOL b) override { printf("Tab.Apply %d\n", b); CTabbedPane::ApplyRestoredTabInfo(b); }
    BOOL LoadState(LPCTSTR a, int i, UINT u) override { puts("Tab.LoadState"); return CTabbedPane::LoadState(a, i, u); }
    void SetPaneAlignment(DWORD d) override { printf("Tab.SetPaneAlignment %x\n", (int)d); CTabbedPane::SetPaneAlignment(d); }
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_SHOWWINDOW) printf("Tab show %d\n", (int)w); return CTabbedPane::WindowProc(m, w, l); }
};
IMPLEMENT_SERIAL(Tab, CTabbedPane, 1)
void App::Main() {
    SETUP
    g_log = false; Tab* t = new Tab; g_names[t] = "TAB"; t->Create(L"tabs", g_frame, CRect(10, 300, 210, 420), TRUE, 333, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | CBRS_LEFT | CBRS_FLOAT_MULTI, AFX_CBRS_REGULAR_TABS, AFX_DEFAULT_DOCKING_PANE_STYLE, NULL);
    t->AddTab(a); t->AddTab(b); t->EnableDocking(CBRS_ALIGN_ANY); g_log = true;
    CMemFile file; Cont* c = MakeCont("C", &m, t, e, s);
    auto Bytes = [&](int from) { file.Flush(); int n = (int)file.GetLength(); std::vector<BYTE> v(n); file.Seek(0, 0); file.Read(v.data(), n); file.SeekToEnd(); printf("%d bytes:", n - from); for (int i = from; i < n; ++i) printf(" %02x", v[i]); printf("\n"); };
    { CArchive ar(&file, CArchive::store); printf("style %x\n", (int)t->GetStyle()); TRY(c->SaveTabbedPane(ar, t)); ar.Close(); Bytes(0); } int n1 = (int)file.GetLength();
    { CArchive ar(&file, CArchive::store); TRY(c->SaveTabbedPane(ar, e)); ar.Close(); Bytes(n1); } int n2 = (int)file.GetLength();
    { CArchive ar(&file, CArchive::store); TRY(c->SaveTabbedPane(ar, 0)); ar.Close(); Bytes(n2); }
    m.m_pDockSite = g_frame;
    for (int k = 0; k < 3; ++k) { printf("## load %d\n", k); file.Seek(0, 0); CArchive ar(&file, CArchive::load); int id = 0; if (k < 2) ar >> id; printf("id %d\n", id); CList<UINT, UINT> ids; ids.AddTail(9); if (k == 1) c->m_pContainerManager = 0; CDockablePane* p = 0; TRY(p = c->LoadTabbedPane(ar, ids)); c->m_pContainerManager = &m;
        printf("ids"); for (POSITION q = ids.GetHeadPosition(); q;) printf(" %u", ids.GetNext(q)); printf("\n"); if (p) { g_names[p] = "NEWTAB"; printf("%s id %d style %x %s parent %s cb %x tabs %d vis %d align %x en %x pctrl %x\n", p->GetRuntimeClass()->m_lpszClassName, p->m_hWnd ? p->GetDlgCtrlID() : -1, p->m_hWnd ? (int)p->GetStyle() : 0, R(WR(p)).c_str(), p->m_hWnd ? N(p->GetParent()) : "", (int)p->GetControlBarStyle(), ((Tab*)p)->GetTabsNum(), p->IsVisible(), (int)p->GetCurrentAlignment(), (int)p->GetEnabledAlignment(), (int)p->GetPaneStyle()); CString cap; if (p->m_hWnd) p->GetWindowText(cap); printf("cap '%S' slider %d\n", (LPCWSTR)cap, ((Pane*)p)->m_hDefaultSlider != 0); } ar.Abort(); }
}
