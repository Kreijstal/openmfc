#include "mdi.h"
void Run(int mode, int variant) {
    L("######## mode %d variant %d", mode, variant);
    Frame f; f.Open(); Dump(f, "empty", true);
    CMDITabInfo i; i.m_bTabCustomTooltips = TRUE; i.m_bTabIcons = variant & 1; if (variant & 2) i.m_tabLocation = CMFCTabCtrl::LOCATION_BOTTOM; if (variant & 4) { i.m_style = CMFCTabCtrl::STYLE_3D_ONENOTE; i.m_nTabBorderSize = 5; i.m_bActiveTabCloseButton = TRUE; }
    if (mode == 0) f.EnableMDITabs(TRUE, i.m_bTabIcons, i.m_tabLocation, i.m_bTabCloseButton, i.m_style, TRUE, i.m_bActiveTabCloseButton);
    else f.EnableMDITabbedGroups(TRUE, i);
    Pump(); Dump(f, "enabled", true);
    Child* a = new Child("A"); a->Open(f); Pump(); Dump(f, "one", true);
    Child* b = new Child("B"); b->Open(f); Pump(); Dump(f, "two", true);
    Child* c = new Child("C"); c->can = FALSE; c->Open(f); Pump(); Dump(f, "C not shown");
    f.MDIActivate(a); Pump(); Dump(f, "activate A");
    b->SetWindowText(L"Beta"); Pump(); Dump(f, "text");
    a->SendMessage(WM_CLOSE); Pump(); Dump(f, "close A");
    b->SendMessage(WM_CLOSE); Pump(); Dump(f, "close B");
    if (mode == 0) f.EnableMDITabs(FALSE); else f.EnableMDITabbedGroups(FALSE, i);
    Pump(); Dump(f, "disabled", true);
    f.DestroyWindow();
}
START
Run(0, 0); Run(1, 0); Run(0, 7); Run(1, 7);
FINISH
