#include "mfs.h"
struct U:CCmdUI{ int e=9,c=9; void Enable(BOOL b)override{e=b;CCmdUI::Enable(b);} void SetCheck(int b)override{c=b;} };
int main(){ World w; SetUnhandledExceptionFilter(Crash); auto&a=w.a; Mgr&m=w.fr.m(); CString cu(L"C"); m.EnablePaneContextMenu(TRUE,7,cu); logging=false;
 for(int ex:{0,1})for(int hi:{0,1})for(int sh:{0,1}){ CMenu k; k.CreatePopupMenu(); m.BuildPanesMenu(k,FALSE); m.m_bControlBarsMenuIsShown=sh; U u; u.m_nID=100; u.m_nIndexMax=1; AFX_CMDHANDLERINFO h{0,0}; BOOL v=a.IsVisible(); BOOL r=m.ProcessPaneContextMenuCommand(100,CN_COMMAND,ex?&u:0,hi?&h:0); printf("extra %d info %d shown %d: %d toggled %d enable %d\n",ex,hi,sh,r,v!=a.IsVisible(),u.e); }
 m.OnPaneContextMenu(CPoint(300,300)); BOOL v=a.IsVisible(); U u; u.m_nID=100; u.m_nIndexMax=1; printf("doupdate %d ",u.DoUpdate(&w.fr,TRUE)); printf("enable %d check %d changed %d toggled %d\n",u.e,u.c,u.m_bEnableChanged,v!=a.IsVisible());
 Done(); }
