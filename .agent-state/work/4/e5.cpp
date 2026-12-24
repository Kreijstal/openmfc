#include "mdi.h"
struct Au : CMFCTabCtrl { using CMFCTabCtrl::m_arAutoColors; };
void P(CMFCTabCtrl* t) { DumpTab(t, 0, true); CSize z = t->GetImageSize(); L("      img size %d,%d ctt %d tip %d font %d h %d", z.cx, z.cy, 0, 0, 0, t->GetTabsHeight()); }
START {
  for (int s = 0; s < 8; ++s) { L("#### style %d", s);
    Frame f; f.Open(TRUE, 1000, 700); CMDITabInfo i; i.m_style = (CMFCTabCtrl::Style)s; i.m_nTabBorderSize = s == 0 ? 0 : s == 1 ? 1 : s == 2 ? -1 : 7; i.m_bTabCloseButton = s & 1; i.m_bActiveTabCloseButton = s & 2; i.m_bAutoColor = s & 1; i.m_bDocumentMenu = s & 4; i.m_bEnableTabSwap = s & 1; i.m_bFlatFrame = s & 2; i.m_bTabCustomTooltips = s & 1; i.m_tabLocation = s & 4 ? CMFCTabCtrl::LOCATION_BOTTOM : CMFCTabCtrl::LOCATION_TOP; i.m_bTabIcons = s & 1;
    f.EnableMDITabbedGroups(TRUE, i);
    Child* c[8]; const char* n[] = { "A","B","C" }; for (int k = 0; k < 3; ++k) { c[k] = new Child(n[k]); c[k]->Open(f); } Upd(f); AreaX* a = AreaOf(f);
    P(G(f, 0)); S(f, "opened");
    CMDITabInfo j; j.m_nTabBorderSize = 4; f.EnableMDITabbedGroups(TRUE, j); Pump(); P(G(f, 0)); S(f, "changed to default+border4");
    a->MDITabNewGroup(TRUE); Pump(); P(G(f, 1)); 
    if (s == 0) { f.EnableMDITabs(TRUE, TRUE); Pump(); S(f, "to tabs"); P(&a->m_wndTab); f.EnableMDITabbedGroups(TRUE, i); Pump(); S(f, "to groups"); Upd(f); S(f, "to groups upd"); }
    if (s == 1) { f.EnableMDITabbedGroups(FALSE, i); Pump(); S(f, "off"); f.EnableMDITabbedGroups(TRUE, i); Pump(); S(f, "on again"); Upd(f); S(f, "upd"); f.EnableMDITabbedGroups(FALSE, i); f.EnableMDITabs(TRUE, FALSE); Pump(); S(f, "tabs after"); f.EnableMDITabs(FALSE); Pump(); S(f, "none"); }
    f.DestroyWindow(); }
  for (int s = 0; s < 8; ++s) { L("#### tabs style %d", s); Frame f; f.Open(TRUE, 1000, 700); f.EnableMDITabs(TRUE, s & 1, s & 1 ? CMFCTabCtrl::LOCATION_BOTTOM : CMFCTabCtrl::LOCATION_TOP, s & 2, (CMFCTabCtrl::Style)s, s & 1, s & 4);
    Child* c[8]; const char* n[] = { "A","B","C" }; for (int k = 0; k < 3; ++k) { c[k] = new Child(n[k]); c[k]->Open(f); } Upd(f); AreaX* a = AreaOf(f); P(&a->m_wndTab); S(f, "x");
    if (s == 3) { c[0]->MDIMaximize(); Pump(); S(f, "max"); f.EnableMDITabs(FALSE); Pump(); S(f, "off"); c[1]->MDIRestore(); Pump(); S(f, "rest"); 
      AreaX* q = a; CMDITabInfo i; i.m_nTabBorderSize = 6; i.m_bDocumentMenu = TRUE; i.m_bAutoColor = TRUE; i.m_bEnableTabSwap = FALSE; i.m_bFlatFrame = FALSE; q->EnableMDITabs(TRUE, i); Pump(); P(&a->m_wndTab); S(f, "area enable"); f.RecalcLayout(); S(f, "recalc"); f.EnableMDITabs(FALSE); f.EnableMDITabs(TRUE, FALSE); Pump(); P(&a->m_wndTab); S(f, "again"); }
    f.DestroyWindow(); }
}
FINISH
