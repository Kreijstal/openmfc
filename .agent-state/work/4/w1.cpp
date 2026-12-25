#include "mdi.h"
#include <afxvisualmanageroffice2003.h>
#include <afxvisualmanageroffice2007.h>
#include <afxvisualmanagervs2005.h>
#include <afxvisualmanagerwindows7.h>
#include <afxvisualmanagerwindows.h>
START
 Frame f; f.Open(TRUE,1000,700); CMDITabInfo i; i.m_bAutoColor=TRUE; i.m_bTabCloseButton=TRUE; f.EnableMDITabbedGroups(TRUE,i);
 Child* c[4]; const char* n[]={"A","B","C","D"}; for(int k=0;k<4;++k){c[k]=new Child(n[k]); c[k]->Open(f);} Upd(f);
 AreaX* a=AreaOf(f); a->MDITabNewGroup(TRUE); Upd(f);
 auto show=[&](const char* w){ Upd(f); std::string s; for(int g=0;g<2;++g){ CMFCTabCtrl* t=G(f,g); CRect r=RP(t->m_hWnd); char b[200]; CRect q=RP(t->GetTabWnd(t->GetActiveTab())->m_hWnd); sprintf(b," " RF " page " RF " border %d h %d col %x %x;",RA(r),RA(q),t->GetTabBorderSize(),t->GetTabsHeight(),(unsigned)t->GetTabBkColor(0),(unsigned)t->GetTabBkColor(t->GetTabsNum()-1)); s+=b;} L("%-10s%s",w,s.c_str()); };
 auto theme=[&](CRuntimeClass* r,const char* w){ CMFCVisualManager::SetDefaultManager(r); ::RedrawWindow(f.m_hWnd,0,0,RDW_ALLCHILDREN|RDW_INVALIDATE|RDW_UPDATENOW|RDW_FRAME|RDW_ERASE); show(w); f.RecalcLayout(); show(" recalc"); };
 show("start"); theme(RUNTIME_CLASS(CMFCVisualManagerOffice2003),"2003"); theme(RUNTIME_CLASS(CMFCVisualManagerVS2005),"2005"); theme(RUNTIME_CLASS(CMFCVisualManagerOffice2007),"2007"); theme(RUNTIME_CLASS(CMFCVisualManagerWindows7),"win7"); theme(RUNTIME_CLASS(CMFCVisualManagerWindows),"windows"); theme(RUNTIME_CLASS(CMFCVisualManager),"base");
 while(CWnd* w=f.MDIGetActive()) w->DestroyWindow(); f.DestroyWindow();
FINISH
