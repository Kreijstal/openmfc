#include "mdi.h"
void Members(Frame& f) {
    L("members menu '%ls' hwin %d id %u cust %d help %d sub %d always %d hb %d conv %d wasmax %d min %d closing %d fid %d prev %d", (LPCWSTR)f.m_strWindowsDlgMenuText, f.m_hmenuWindow != 0, f.m_uiWindowsDlgMenuId, f.m_bIsTlbCustMode, f.m_bContextHelp,
      f.m_bDoSubclass, f.m_bShowWindowsDlgAlways, f.m_bShowWindowsDlgHelpButton, f.m_bCanConvertControlBarToMDIChild, f.m_bWasMaximized, f.m_bIsMinimized, f.m_bClosing, f.m_nFrameID, f.m_pPrintPreviewFrame != nullptr);
    L("menubar %d ribbon %d res %u tear %d preview %d full %d entry %u client %d tabs %d groups %d same %d", f.IsMenuBarAvailable(), f.GetRibbonBar() != 0, f.GetDefaultResId(), (int)f.GetTearOffBars().GetCount(), f.IsPrintPreview(), f.IsFullScreen(), f.GetPaneMenuEntryID(),
      f.m_wndClientArea.m_hWnd != 0, f.AreMDITabs(), (int)f.GetMDITabGroups().GetCount(), f.m_wndClientArea.m_hWnd == f.m_hWndMDIClient);
}
int main() {
    Start();
    printf("sizes %zu %zu %zu %zu %zu\n", sizeof(CMDIFrameWndEx), sizeof(CMDIClientAreaWnd), sizeof(CDockingManager), sizeof(CFrameImpl), sizeof(CMDIChildWndEx));
    for (int mode = 0; mode < 2; ++mode) {
        printf("---- mode %d\n", mode);
        Frame f; app.m_pMainWnd = &f;
        Members(f);
        BOOL ok = mode ? f.LoadFrame(IDR, WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, nullptr, nullptr)
                       : f.Create(nullptr, L"Frame", WS_OVERLAPPEDWINDOW, CRect(0, 0, 600, 400), nullptr, MAKEINTRESOURCEW(IDR));
        L("created %d", ok);
        Members(f);
        L("client ex %lx style %lx id %x menu %d", GetWindowLongW(f.m_hWndMDIClient, GWL_EXSTYLE), GetWindowLongW(f.m_hWndMDIClient, GWL_STYLE), GetDlgCtrlID(f.m_hWndMDIClient), GetMenu(f) != 0);
        L("-- show"); f.ShowWindow(SW_SHOW); Pump();
        L("-- child"); Child c, d; c.Open(f, L"one"); Pump();
        L("-- child 2"); d.Open(f, L"two"); Pump();
        L("-- maximize"); f.MDIMaximize(&d); Pump();
        L("-- restore"); f.MDIRestore(&d); Pump();
        L("-- close child"); d.SendMessage(WM_CLOSE); Pump();
        L("-- size"); f.SetWindowPos(nullptr, 0, 0, 500, 300, SWP_NOZORDER | SWP_NOMOVE); Pump();
        L("-- zoom"); f.ShowWindow(SW_MAXIMIZE); Pump(); Members(f);
        L("-- icon"); f.ShowWindow(SW_MINIMIZE); Pump(); Members(f);
        L("-- back"); f.ShowWindow(SW_RESTORE); Pump(); Members(f);
        L("-- close"); f.SendMessage(WM_CLOSE); 
        L("window %d", f.m_hWnd != 0); Members(f);
        if (f.m_hWnd) f.DestroyWindow();
        MSG m; L("quit %d", PeekMessageW(&m, nullptr, WM_QUIT, WM_QUIT, PM_REMOVE));
    }
    Done();
}
