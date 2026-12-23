#include "tab.h"
#include "rib.h"
#include <afxpaneframewnd.h>
#include <afxvisualmanagerofficexp.h>
TheApp app;
struct AB:CMFCButton{ };
int main(){ START; static M m; Watch(&m); char n[199]; const CRect r(20,12,75,34);
 auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP|WS_VISIBLE,CRect(0,0,300,200)); Tabs&t3=MakeTabs(&fr,0,1),&tf=MakeTabs(&fr,1,1),&tv=MakeTabs(&fr,5,1); auto&bt=*new CMFCButton; bt.Create(L"x",WS_CHILD,CRect(0,0,20,20),&t3,44); KnownColors();
 for(int dlg=0;dlg<2;++dlg)for(Tabs*t:{&t3,&tf,&tv,(Tabs*)0}){ if(t)t->m_bIsDlgControl=dlg; int k=t==&t3?0:t==&tf?1:t==&tv?5:9; S(FMT("erase tabs btn s%d dlg%d",k,dlg), m.OnEraseTabsButton(d,r,&bt,t)); for(UINT st:{0u,(UINT)ODS_SELECTED,(UINT)ODS_DISABLED,(UINT)ODS_FOCUS,(UINT)(ODS_SELECTED|ODS_FOCUS)}){ CRect q=r; S(FMT("tabs btn border s%d dlg%d st%x",k,dlg,st), q=r;m.OnDrawTabsButtonBorder(d,q,&bt,st,t)); if(q!=r)printf("%d,%d,%d,%d\n",RC(q)); }
  if(t){ COLORREF v[6]; CBrush*f=0,*b=0; m.GetTabFrameColors(t,v[0],v[1],v[2],v[3],v[4],v[5],f,b); LOGBRUSH x={},y={}; if(f)f->GetLogBrush(&x); if(b)b->GetLogBrush(&y); printf("colors s%d dlg%d %s %s %s %s %s %s | %s %s\n",k,dlg,N(v[0]).c_str(),N(v[1]).c_str(),N(v[2]).c_str(),N(v[3]).c_str(),N(v[4]).c_str(),N(v[5]).c_str(),f?N(x.lbColor).c_str():"null",b?N(y.lbColor).c_str():"null"); S(FMT("frame s%d dlg%d",k,dlg), m.OnEraseTabsFrame(d,r,t)); } }
 for(int i=0;i<4;++i){ struct P:CMFCButton{ using CMFCButton::m_bPushed; using CMFCButton::m_bHighlighted; using CMFCButton::m_bChecked; }; P&p=static_cast<P&>(bt); p.m_bPushed=i&1; p.m_bHighlighted=i>>1; CRect q=r; S(FMT("tabs btn push%d hot%d",i&1,i>>1), q=r;m.OnDrawTabsButtonBorder(d,q,&bt,0,&t3)); if(q!=r)printf("%d,%d,%d,%d\n",RC(q)); }
 for(int i=0;i<8;++i) S(FMT("close btn hot%d push%d dis%d",B(i,0),B(i,1),B(i,2)), m.OnDrawTabCloseButton(d,r,&t3,B(i,0),B(i,1),B(i,2)));
 { CImageList il; il.Create(16,16,ILC_COLOR32,1,1); struct Pt{int w,h;}; 
  // group icon and rectangles of different heights
  auto&tp=*new CMFCTasksPane; tp.Create(L"tasks",&fr,CRect(0,0,150,150),TRUE,78,WS_CHILD); int g1=tp.AddGroup(L"Special",FALSE,TRUE,LoadIcon(0,IDI_APPLICATION)); tp.AddTask(g1,L"One &two three four",0,3); tp.AddLabel(g1,L"A label that is long",0); KnownColors(); auto*p=tp.GetTaskGroup(g1); printf("icon %d %d\n",(int)p->m_sizeIcon.cx,(int)p->m_sizeIcon.cy);
  auto box=[&](const DrawFn&f){ Canvas a(200,100),b(200,100); f(&a.dc); GdiFlush(); int L=999,T=999,R=-1,Bo=-1; for(int y=0;y<100;++y)for(int x=0;x<200;++x)if((a.bits[y*200+x]^b.bits[y*200+x])&0xffffff){ L=__min(L,x);T=__min(T,y);R=__max(R,x);Bo=__max(Bo,y);} printf("%d,%d,%d,%d",L,T,R+1,Bo+1); };
  for(int hh:{20,25,33,40})for(int off:{0,5,9}){ p->m_rect=CRect(14,30,170,30+hh); printf("grpicon h%d off%d: ",hh,off); box([&](CDC*d){ m.OnDrawTasksGroupIcon(d,p,off,0,0,0); }); puts(""); }
  for(int bs=0;bs<2;++bs)for(int bot=0;bot<2;++bot){ p->m_bIsSpecial=bs; p->m_bIsBottom=bot; p->m_rect=CRect(14,15,170,55); S(FMT("grp special%d bottom%d",bs,bot), m.OnDrawTasksGroupCaption(d,p,0,0,0)); }
  p->m_bIsSpecial=0; p->m_bIsBottom=0; HICON ic=p->m_hIcon; p->m_hIcon=0; for(int hh:{9,10,11,16,19,20,24,25,26,33}){ p->m_rect=CRect(14,15,170,15+hh); S(FMT("grp h%d",hh), m.OnDrawTasksGroupCaption(d,p,1,0,1)); }
  p->m_rect=CRect(14,15,170,45); tp.SetGroupCaptionHorzOffset(20); tp.SetGroupCaptionVertOffset(3); S("grp offsets", m.OnDrawTasksGroupCaption(d,p,1,0,1)); CMFCTasksPanePropertyPage*pg=p->m_pPage; p->m_pPage=0; S("grp nopage", m.OnDrawTasksGroupCaption(d,p,1,0,1)); p->m_pPage=pg; tp.SetGroupCaptionHorzOffset(-1); tp.SetGroupCaptionVertOffset(-1);
  LOGFONT lf; GetGlobalData()->fontRegular.GetLogFont(&lf); lf.lfHeight=-15; static CFont fn; fn.CreateFontIndirect(&lf); tp.SendMessage(WM_SETFONT,(WPARAM)fn.m_hObject,0); S("grp font", m.OnDrawTasksGroupCaption(d,p,1,0,1)); 
  auto*t=tp.GetTask(g1,0); auto*l=tp.GetTask(g1,1); HIMAGELIST hh=ImageList_Create(16,16,ILC_COLOR32,2,1); ImageList_AddIcon(hh,LoadIcon(0,IDI_APPLICATION)); CImageList&im=*CImageList::FromHandle(hh);
  for(int k=0;k<4;++k){ if(k==1)tp.EnableWrapTasks(); if(k==2)tp.EnableWrapLabels(); if(k==3){ tp.SetTasksIconHorzOffset(11); tp.SetTasksIconVertOffset(9); tp.SetTasksHorzOffset(7);} for(auto*q:{t,l})for(int b=0;b<2;++b){ q->m_bIsBold=b; q->m_rect=CRect(14,15,90,60); S(FMT("task mode%d label%d bold%d",k,q==l,b), m.OnDrawTask(d,q,&im,1,0)); S(FMT("task noimg mode%d label%d bold%d",k,q==l,b), m.OnDrawTask(d,q,0,1,0)); } }
  tp.SendMessage(WM_SETFONT,0,0); S("task regular", m.OnDrawTask(d,t,&im,0,0)); CMFCTasksPaneTaskGroup*gg=t->m_pGroup; t->m_pGroup=0; S("task nogroup", m.OnDrawTask(d,t,&im,1,0)); t->m_pGroup=gg; for(int sp=0;sp<2;++sp){ gg->m_bIsSpecial=sp; t->m_nIcon=-1; S(FMT("task noicon special%d",sp), m.OnDrawTask(d,t,&im,1,0)); }
 }
 DONE }
