// Model of the missing bar functions, on top of CBaseTabbedPane.
struct TabCtrlAccess : CMFCBaseTabCtrl { using CMFCBaseTabCtrl::m_bAutoDestroyWindow; using CMFCBaseTabCtrl::m_bEnableWrapping; };
static bool usedIds[100];
static const UINT FirstPage = 0xf000;
struct MBar : CMFCOutlookBar {
    void SetMode2003(BOOL b = TRUE) { if (!m_hWnd) m_bMode2003 = b; }
    CMFCOutlookBarTabCtrl* OutlookTabs() { return DYNAMIC_DOWNCAST(CMFCOutlookBarTabCtrl, GetUnderlyingWindow()); }
    UINT FindAvailablePageID() { for (UINT i = 0; i < 100; ++i) if (!usedIds[i]) return FirstPage + i; return 0xffff; }
    BOOL Create(LPCTSTR a, CWnd* p, const RECT& r, UINT id, DWORD s, DWORD cs = AFX_CBRS_RESIZE, CCreateContext* c = NULL) override {
        m_strBarName = a;
        if (!CBaseTabbedPane::Create(a, p, r, FALSE, id, s, AFX_CBRS_REGULAR_TABS, cs & ~AFX_CBRS_FLOAT, c)) return FALSE;
        auto* m = afxGlobalUtils.GetDockingManager(GetDockSiteFrameWnd()); if (m) m->AddPane(this);
        if (cs & AFX_CBRS_RESIZE) { EnableDocking(CBRS_ALIGN_ANY); if (m) DockPaneUsingRTTI(FALSE); }
        return TRUE;
    }
    int OnCreate(LPCREATESTRUCT cs) {
        if (CBaseTabbedPane::OnCreate(cs) == -1) return -1;
        m_pTabbedControlBarRTC = RUNTIME_CLASS(CMFCOutlookBar);
        CRect r; GetClientRect(r); 
        auto* t = new CMFCOutlookBarTabCtrl; m_pTabWnd = t;
        t->m_bEnableWrapping = TRUE; t->SetDockingBarWrapperRTC(RUNTIME_CLASS(CMFCOutlookBarPaneAdapter));
        if (!t->Create(r, this, 101)) return -1;
        t->HideSingleTab(CanFloat());
        return 0;
    }
    CMFCOutlookBarPane* NewPage(CMFCOutlookBarTabCtrl* tabs, UINT id, DWORD cbs) {
        auto* page = new CMFCOutlookBarPane;
        if (!page->Create(tabs, AFX_DEFAULT_TOOLBAR_STYLE, id, cbs)) { delete page; return nullptr; }
        page->SetOwner(GetOwner());
        usedIds[id - FirstPage] = true; m_lstCustomPages.AddTail(page); return page;
    }
    CMFCOutlookBarPane* CreateCustomPage(LPCTSTR n, BOOL act = TRUE, DWORD en = CBRS_ALIGN_ANY, BOOL text = TRUE) {
        if (m_bMode2003) return nullptr;
        auto* tabs = OutlookTabs(); UINT id = FindAvailablePageID(); if (!tabs || id == 0xffff) return nullptr;
        auto* page = NewPage(tabs, id, AFX_CBRS_FLOAT); if (!page) return nullptr;
        page->EnableTextLabels(text); page->EnableDocking(en);
        tabs->AddTab(page, n, UINT(-1), TRUE);
        if (act) tabs->SetActiveTab(tabs->GetTabsNum() - 1);
        return page;
    }
    BOOL RemoveCustomPage(UINT n, CMFCOutlookBarTabCtrl* target) {
        if (m_bMode2003) return FALSE;
        auto* tabs = OutlookTabs(); if (!tabs) return FALSE;
        auto* page = DYNAMIC_DOWNCAST(CMFCOutlookBarPane, target->GetTabWndNoWrapper(n)); if (!page) return FALSE;
        POSITION pos = m_lstCustomPages.Find(page); if (!pos) return FALSE;
        usedIds[page->GetDlgCtrlID() - FirstPage] = false; m_lstCustomPages.RemoveAt(pos);
        BOOL a = target->IsAutoDestroyWindow(); target->AutoDestroyWindow(TRUE);
        target->RemoveTab(n, TRUE); target->AutoDestroyWindow(a); delete page;
        return TRUE;
    }
    CString Section(LPCTSTR profile, int index, UINT id) {
        CString path = AFXGetRegPath(L"MFCOutlookBars", profile), s; if (index == -1) index = GetDlgCtrlID();
        if (id == UINT(-1)) s.Format(L"%sMFCOutlookBar-%d", (LPCTSTR)path, index); else s.Format(L"%sMFCOutlookBar-%d%x", (LPCTSTR)path, index, id); return s;
    }
    BOOL SaveState(LPCTSTR profile, int index, UINT id) override {
        CBaseTabbedPane::SaveState(profile, index, id);
        auto* tabs = OutlookTabs(); if (!tabs) return FALSE;
        CMemFile f; { CArchive ar(&f, CArchive::store);
            ar << (int)m_lstCustomPages.GetCount();
            for (POSITION p = m_lstCustomPages.GetHeadPosition(); p;) { auto* page = (CMFCOutlookBarPane*)m_lstCustomPages.GetNext(p); UINT n = page->GetDlgCtrlID(); CString s; page->GetWindowText(s); ar << n << s; page->SaveState(profile, -1, n); }
            ar << tabs->GetVisiblePageButtons(); }
        UINT size = (UINT)f.GetLength(); BYTE* d = f.Detach(); CSettingsStoreSP sp; CSettingsStore& reg = sp.Create(FALSE, FALSE);
        BOOL ok = reg.CreateKey(Section(profile, index, id)) && reg.Write(L"MFCOutlookCustomPages", d, size); free(d); return ok;
    }
    BOOL LoadState(LPCTSTR profile, int index, UINT id) override {
        CBaseTabbedPane::LoadState(profile, index, id);
        CSettingsStoreSP sp; CSettingsStore& reg = sp.Create(FALSE, TRUE); BYTE* d = nullptr; UINT size = 0;
        if (!reg.Open(Section(profile, index, id)) || !reg.Read(L"MFCOutlookCustomPages", &d, &size)) return FALSE;
        auto* tabs = OutlookTabs(); BOOL ok = tabs != nullptr;
        if (tabs) try { CMemFile f(d, size); CArchive ar(&f, CArchive::load); int n; ar >> n;
            for (int i = 0; i < n; ++i) { UINT pid; CString s; ar >> pid >> s; if (pid - FirstPage >= 100) continue; auto* page = NewPage(tabs, pid, 0); if (!page) continue; page->LoadState(profile, -1, pid); tabs->AddTab(page, s, UINT(-1), TRUE); }
            int v; ar >> v; tabs->SetVisiblePageButtons(v);
        } catch (CArchiveException* e) { e->Delete(); }
        delete[] d; return ok;
    }
    BOOL CanAcceptPane(const CBasePane* p) const override {
        if (m_bMode2003 || !p) return FALSE;
        if (CanFloat()) return CBaseTabbedPane::CanAcceptPane(p);
        return p->IsKindOf(RUNTIME_CLASS(CMFCOutlookBarPane)) || p->IsKindOf(RUNTIME_CLASS(CMFCOutlookBar)) || p->IsKindOf(RUNTIME_CLASS(CMFCOutlookBarPaneAdapter));
    }
    void SetButtonsFont(CFont* f, BOOL redraw = TRUE) { m_pFontButtons = f; if (redraw) RedrawWindow(0, 0, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_UPDATENOW | RDW_ALLCHILDREN); }
    void GetTabArea(CRect& a, CRect& b) const override {
        a.SetRectEmpty(); b.SetRectEmpty();
        if (!CanFloat()) { GetWindowRect(a); return; }
        if (m_pTabWnd) m_pTabWnd->GetTabArea(a, b);
    }
    void OnPaint() { CPaintDC dc(this); CRect r; GetClientRect(r); CMFCVisualManager::GetInstance()->OnFillBarBackground(&dc, this, r, r); }
    BOOL FloatTab(CWnd* w, int n, AFX_DOCK_METHOD m, BOOL h) override { auto* t = GetUnderlyingWindow(); if (!t || (t->GetTabsNum() <= 1)) return FALSE; return CBaseTabbedPane::FloatTab(w, n, m, h); }
    AFX_CS_STATUS GetDockingStatus(CPoint p, int sens) override { if (m_pTabWnd && !m_pTabWnd->GetVisibleTabsNum()) return CS_DELAY_DOCK_TO_TAB; int n = sens;
        int hit = HitTest(p, TRUE); if (n < 0) n = 0; CRect a, b; GetTabArea(a, b); if (!a.IsRectEmpty()) a.bottom += n; if (!b.IsRectEmpty()) b.top -= n;
        if (a.PtInRect(p) || b.PtInRect(p) || hit == HTCAPTION) return CS_DELAY_DOCK_TO_TAB;
        AFX_CS_STATUS s = CBaseTabbedPane::GetDockingStatus(p, sens);
        return CanFloat() ? s : CS_NOTHING;
    }
    ~MBar() { while (!m_lstCustomPages.IsEmpty()) delete m_lstCustomPages.RemoveHead(); }
    DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(MBar, CBaseTabbedPane) ON_WM_CREATE() ON_WM_PAINT() END_MESSAGE_MAP()
