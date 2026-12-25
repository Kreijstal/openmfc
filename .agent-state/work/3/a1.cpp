#include "fx.h"
struct Child : CMDIChildWndEx {
    void PostNcDestroy() override {}
    void Show(const char* t) {
        const CFrameImpl& i = m_Impl;
        P("%s: mdiframe %d frame %d dock %d mdichild %d border %d hadcap %d loadds %d defres %u utf %d\n", t, GetMDIFrameWndEx() != 0, i.*(&ImplPeek::m_pFrame) == this, i.*(&ImplPeek::m_pDockManager) == &m_dockManager,
          i.*(&ImplPeek::m_bIsMDIChildFrame), i.*(&ImplPeek::m_bHasBorder), i.*(&ImplPeek::m_bHadCaption), i.*(&ImplPeek::m_bLoadDockState), i.*(&ImplPeek::m_nIDDefaultResource), i.*(&ImplPeek::m_uiUserToolbarFirst));
        P("  dock parent %d preview %d adj %d minis %d ah %x ole %d sdm %d\n", GetDockingManager()->GetDockSiteFrameWnd() == this ? 1 : GetDockingManager()->GetDockSiteFrameWnd() ? 2 : 0, GetDockingManager()->IsPrintPreviewValid(), GetDockingManager()->IsInAdjustLayout(), (int)GetDockingManager()->GetMiniFrames().GetCount(), GetDockingManager()->GetEnabledAutoHideAlignment(), GetDockingManager()->IsOLEContainerMode(), GetDockingManager()->GetSmartDockingManagerPermanent() != 0);
        R("  client", GetDockingManager()->GetClientAreaBounds()); R("  outer", GetDockingManager()->GetOuterEdgeBounds());
        P("  tabbed %d group %d reg %d clip %d destroyed %d max %d min %d activating %d oncreate %d proxy %d enableadj %d lock %d sizeframe %d\n", IsTabbedPane(), GetRelatedTabGroup() != 0, IsRegisteredWithTaskbarTabs(), IsTaskbarThumbnailClipRectEnabled(), m_bToBeDestroyed, m_bWasMaximized, m_bIsMinimized, m_bActivating, m_bInOnCreate, GetTabProxyWnd()->GetSafeHwnd() != 0,
          GetDockingManager()->m_bEnableAdjustLayout, GetDockingManager()->m_bLockUpdate, GetDockingManager()->m_bSizeFrame);
        R("  orig", m_rectOriginal);
    }
};
struct Frame : CMDIFrameWndEx {
    void PostNcDestroy() override {}
    BOOL PreCreateWindow(CREATESTRUCT& c) override { return CMDIFrameWnd::PreCreateWindow(c); }
};
struct FEx : CFrameWndEx {
    void PostNcDestroy() override {}
    void Show(const char* t) {
        const CFrameImpl& i = m_Impl;
        P("%s: frame %d dock %d mdichild %d border %d hadcap %d loadds %d defres %u menu %d rgn %d btn %d\n", t, i.*(&ImplPeek::m_pFrame) == this, i.*(&ImplPeek::m_pDockManager) == &m_dockManager,
          i.*(&ImplPeek::m_bIsMDIChildFrame), i.*(&ImplPeek::m_bHasBorder), i.*(&ImplPeek::m_bHadCaption), i.*(&ImplPeek::m_bLoadDockState), GetDefaultResId(), IsMenuBarAvailable(), i.HasRegion(), (int)(i.*(&ImplPeek::m_lstCaptionSysButtons)).GetCount());
        P("  dock parent %d preview %d minis %d ah %x full %d pm %u pp %d enableadj %d wasmax %d ismin %d help %d prev %d tearoff %d ribbon %d popup %d\n", GetDockingManager()->GetDockSiteFrameWnd() == this ? 1 : GetDockingManager()->GetDockSiteFrameWnd() ? 2 : 0, GetDockingManager()->IsPrintPreviewValid(), (int)GetDockingManager()->GetMiniFrames().GetCount(), GetDockingManager()->GetEnabledAutoHideAlignment(),
          IsFullScreen(), GetPaneMenuEntryID(), IsPrintPreview(), GetDockingManager()->m_bEnableAdjustLayout, m_bWasMaximized, m_bIsMinimized, m_bContextHelp, m_pPrintPreviewFrame != 0, (int)GetTearOffBars().GetCount(), GetRibbonBar() != 0, GetActivePopup() != 0);
        R("  client", GetDockingManager()->GetClientAreaBounds()); R("  outer", GetDockingManager()->GetOuterEdgeBounds());
    }
};
int main() {
    Start(L"A1Test");
    P("%d %d %d %d\n", (int)sizeof(CMDIChildWndEx), (int)sizeof(CFrameWndEx), (int)sizeof(CMDITabProxyWnd), (int)sizeof(CDockingManager));
    Frame f; Child c; FEx x;
    c.Show("ctor"); x.Show("xctor");
    CMenu bar, win; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); bar.AppendMenuW(MF_POPUP, (UINT_PTR)win.GetSafeHmenu(), L"W");
    theApp.m_pMainWnd = &f;
    P("cr %d\n", f.CreateEx(0, AfxRegisterWndClass(0), L"F", WS_OVERLAPPEDWINDOW, 0, 0, 800, 600, nullptr, bar.GetSafeHmenu()));
    f.ShowWindow(SW_SHOW);
    P("ch %d\n", c.Create(nullptr, L"Doc", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(10, 10, 300, 250), &f));
    PumpAll();
    c.Show("created");
    P("ed %d\n", c.EnableDocking(CBRS_ALIGN_ANY)); c.Show("docking");
    P("eah %d\n", c.EnableAutoHidePanes(CBRS_ALIGN_LEFT)); c.Show("autohide");
    c.SetWindowPos(nullptr, 0, 0, 350, 280, SWP_NOZORDER | SWP_NOMOVE); c.Show("sized");
    c.ShowWindow(SW_MAXIMIZE); c.Show("max"); c.ShowWindow(SW_RESTORE); c.Show("rest"); c.ShowWindow(SW_MINIMIZE); c.Show("min"); c.ShowWindow(SW_RESTORE);
    c.ModifyStyle(WS_SYSMENU, 0); c.Show("nosys"); R(" pb", PB(c)); c.ModifyStyle(0, WS_SYSMENU); R(" pb", PB(c));
    P("destroy %d\n", c.DestroyWindow()); c.Show("destroyed");
    P("xc %d\n", x.Create(nullptr, L"X", WS_OVERLAPPEDWINDOW, CRect(20, 20, 420, 320))); x.Show("xcreated");
    x.EnableDocking(CBRS_ALIGN_ANY); x.EnableAutoHidePanes(CBRS_ALIGN_TOP); x.Show("xdock");
    x.ShowWindow(SW_SHOW); PumpAll(); x.Show("xshown"); x.ShowWindow(SW_MAXIMIZE); x.Show("xmax"); x.ShowWindow(SW_MINIMIZE); x.Show("xmin"); x.ShowWindow(SW_RESTORE); x.Show("xrest");
    x.EnableFullScreenMode(777); x.ShowFullScreen(); x.Show("xfull"); x.ShowFullScreen(); x.Show("xunfull");
    x.DestroyWindow(); x.Show("xdestroyed"); f.DestroyWindow();
    End();
}
