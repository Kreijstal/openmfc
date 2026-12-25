#include "mdi.h"
struct FF : Frame { BOOL answer=FALSE; BOOL OnShowMDITabContextMenu(CPoint, DWORD a, BOOL d) override { L("  menu %x %d", a, d); return answer; } };
void St(FF& f) { AreaX* a = AreaOf(f); std::string s; for (int k=0;k<a->m_lstTabbedGroups.GetCount();++k){ auto* t=G(f,k); char b[60]; CRect r=RP(t->m_hWnd); sprintf(b," " RF "[",RA(r)); s+=b; for(int i=0;i<t->GetTabsNum();++i){CString l;t->GetTabLabel(i,l); if(i==t->GetActiveTab())s+='*'; s+=CStringA(l);} s+="]"; } CString t; if(auto*c=f.MDIGetActive())c->GetWindowText(t); L("  active %ls%s",(LPCWSTR)t,s.c_str()); }
void Run(BOOL vert, int groups, int from, int to, BOOL answer) {
    L("## vert %d groups %d from %d to %d answer %d",vert,groups,from,to,answer);
    FF f; f.answer=answer; f.Open(TRUE, 1000, 700); CMDITabInfo i; f.EnableMDITabbedGroups(TRUE, i);
    Child* c[6]; const char* n[] = { "A","B","C","D","E","F" };
    for (int k = 0; k < 6; ++k) { c[k] = new Child(n[k]); c[k]->Open(f); }
    Upd(f); AreaX* a = AreaOf(f);
    for (int g=1;g<groups;++g){ a->MDITabNewGroup(vert); Upd(f); f.MDIActivate(c[0]); }
    f.MDIActivate(c[1]); if(groups>1) a->MDITabMoveToNextGroup(TRUE); Upd(f); St(f);
    CMFCTabCtrl* t=G(f,from); int x=t->GetActiveTab(); Mouse(t,WM_LBUTTONDOWN,TabMid(t,x));
    CRect r; ::GetWindowRect(G(f,to)->m_hWnd,r); CPoint p(r.left+13,r.top+8); t->ScreenToClient(&p); Mouse(t,WM_MOUSEMOVE,p); CRect q=a->m_rectNewTabGroup; a->ScreenToClient(q); L("  outline " RF, RA(q)); Mouse(t,WM_LBUTTONUP,p,0); Upd(f); St(f);
    while (CWnd* c = f.MDIGetActive()) c->DestroyWindow(); f.DestroyWindow();
}
START
Run(1,1,0,0,FALSE); Run(0,1,0,0,TRUE); Run(1,2,0,1,FALSE); Run(1,2,1,0,FALSE); Run(1,2,0,1,TRUE); Run(0,2,0,1,FALSE); Run(1,3,0,2,FALSE); Run(1,3,2,0,FALSE); Run(1,2,0,0,FALSE);
FINISH
