#include "rib.h"
#include <afxpropertygridctrl.h>
#include <afxpaneframewnd.h>
TheApp app;
struct Hdr:CMFCHeaderCtrl{ using CMFCHeaderCtrl::m_bIsDlgControl; };
struct Btn:CMFCCaptionButton{ Btn(UINT h):CMFCCaptionButton(h){} CRect GetRect()const override{return CRect(12,13,30,29);} };
struct TP:CMFCTasksPane{ };
int main(){ START; static M m; Watch(&m); const CRect r(10,12,40,31), r2(14,15,170,60); char n[299]; COLORREF c;
 auto&fr=*new Fr; fr.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(0,0,300,200)); auto&dp=*new CDockablePane; dp.Create(L"pane",&fr,CRect(0,0,50,50),TRUE,77,WS_CHILD);
 auto&h=*new Hdr; h.Create(WS_CHILD|HDS_BUTTONS,CRect(0,0,99,20),&fr,33); auto&tp=*new TP; tp.Create(L"tasks",&fr,CRect(0,0,150,150),TRUE,78,WS_CHILD); auto&grid=*new CMFCPropertyGridCtrl; grid.Create(WS_CHILD,CRect(0,0,99,99),&fr,79);
 auto&mf=*new CPaneFrameWnd; mf.Create(L"mini",WS_POPUP|WS_CAPTION,CRect(0,0,120,120),&fr); auto&sb=*new CMFCStatusBar; sb.Create(&fr); UINT ids[]={0,1}; sb.SetIndicators(ids,2);
 auto&dv=*new CPaneDivider; dv.CreateEx(0,CPaneDivider::SS_HORZ|WS_CHILD,CRect(0,0,50,5),&fr,90,0); auto&dv2=*new CPaneDivider(TRUE,&fr); dv2.CreateEx(0,CPaneDivider::SS_VERT|WS_CHILD,CRect(0,0,5,50),&fr,91,0); auto&bar=*new RBar; bar.Create(&fr); KnownColors();
 for(int g=0;g<2;++g){ h.m_bIsDlgControl=g; S(FMT("header fill dlg%d",g), m.OnFillHeaderCtrlBackground(&h,d,r)); for(int i=0;i<4;++i){ CRect q=r; S(FMT("header border dlg%d press%d hot%d",g,i&1,i>>1), q=r;m.OnDrawHeaderCtrlBorder(&h,d,q,i&1,i>>1)); if(q!=r)printf("%d,%d,%d,%d\n",RC(q)); }
 for(int i=0;i<2;++i){ CRect q=r; S(FMT("header arrow dlg%d up%d",g,i), q=r;m.OnDrawHeaderCtrlSortArrow(&h,d,q,i)); if(q!=r)printf("%d,%d,%d,%d\n",RC(q)); } }
 for(int i=0;i<2;++i){ S(FMT("divider horz autohide%d",i), m.OnDrawPaneDivider(d,&dv,r,i)); S(FMT("divider vert autohide%d",i), m.OnDrawPaneDivider(d,&dv2,r,i)); S(FMT("divider narrow autohide%d",i), m.OnDrawPaneDivider(d,&dv2,CRect(4,5,8,50),i)); }
 for(UINT hit:{(UINT)HTCLOSE,(UINT)AFX_HTMAXBUTTON,(UINT)AFX_HTMINBUTTON,(UINT)HTSYSMENU,(UINT)HTMAXBUTTON,(UINT)HTMINBUTTON,(UINT)AFX_HTLEFTBUTTON,(UINT)AFX_HTRIGHTBUTTON,5u}){ for(int i=0;i<16;++i){ Btn b(hit); S(FMT("capbtn %u act%d horz%d max%d dis%d",hit,B(i,0),B(i,1),B(i,2),B(i,3)), m.OnDrawCaptionButton(d,&b,B(i,0),B(i,1),B(i,2),B(i,3),-1)); } }
 for(int i=0;i<128;++i){ Btn b(HTCLOSE); b.m_bPushed=B(i,0); b.m_bFocused=B(i,1); b.m_bDroppedDown=B(i,2); b.m_bEnabled=!B(i,3); b.SetMiniFrameButton(B(i,4)); b.m_clrForeground=B(i,5)?RGB(9,99,9):-1; S(FMT("capstate push%d focus%d drop%d dis%d mini%d clr%d act%d",B(i,0),B(i,1),B(i,2),B(i,3),B(i,4),B(i,5),B(i,6)), m.OnDrawCaptionButton(d,&b,B(i,6),1,0,0,-1)); }
 { Btn b(HTCLOSE); S("capimg", m.OnDrawCaptionButton(d,&b,1,1,0,0,CMenuImages::IdArrowUp)); }
 { CWnd&w=*new CWnd; w.Create(L"EDIT",L"",WS_CHILD|WS_VISIBLE|WS_BORDER,CRect(5,5,60,30),&fr,95); for(DWORD ex:{0ul,(DWORD)WS_EX_CLIENTEDGE,(DWORD)WS_EX_STATICEDGE}){ w.ModifyStyleEx(WS_EX_CLIENTEDGE|WS_EX_STATICEDGE,ex,SWP_FRAMECHANGED); m.OnDrawControlBorder(&w); HDC s=GetWindowDC(w); printf("ctlborder %x:",ex); for(int i=0;i<4;++i)printf(" %s",N(GetPixel(s,10,i)).c_str()); for(int i=0;i<4;++i)printf(" %s",N(GetPixel(s,i,10)).c_str()); for(int i=21;i<25;++i)printf(" %s",N(GetPixel(s,10,i)).c_str());for(int i=51;i<55;++i)printf(" %s",N(GetPixel(s,i,10)).c_str()); puts(""); ReleaseDC(w,s);} }
 for(int g=0;g<2;++g){ struct G:CMFCPropertyGridCtrl{using CMFCPropertyGridCtrl::m_bControlBarColors;}; static_cast<G&>(grid).m_bControlBarColors=g; printf("grid bar%d %s %s\n",g,N(m.GetPropertyGridGroupColor(&grid)).c_str(),N(m.GetPropertyGridGroupTextColor(&grid)).c_str()); }
 for(int i=0;i<2;++i){ S(FMT("miniframe cap act%d",i), c=m.OnFillMiniFrameCaption(d,r,&mf,i)); puts(N(c).c_str()); S(FMT("miniborder %d",i), m.OnDrawMiniFrameBorder(d,&mf,r2,CRect(i+3,i+1,2,1))); }
 { CMFCStatusBarPaneInfo pi; for(int i=0;i<8;++i){ pi.clrText=B(i,0)?RGB(1,90,9):-1; pi.nStyle=(B(i,1)?SBPS_DISABLED:0)|(B(i,2)?SBPS_POPOUT:0); printf("panetext clr%d dis%d pop%d %s\n",B(i,0),B(i,1),B(i,2),N(m.GetStatusBarPaneTextColor(&sb,&pi)).c_str()); } }
 int g0=tp.AddGroup(L"Group"), g1=tp.AddGroup(L"Special",FALSE,TRUE,LoadIcon(0,IDI_APPLICATION)); tp.AddTask(g0,L"Task one",0,1); tp.AddTask(g0,L"&Bold",-1,2); tp.AddLabel(g0,L"Label",-1,TRUE); tp.AddSeparator(g0); KnownColors();
 for(int g=0;g<2;++g){ auto*p=tp.GetTaskGroup(g); p->m_rect=r2; for(int cl=0;cl<2;++cl)for(int co=0;co<2;++co){ p->m_clrText=co?RGB(1,90,9):-1; p->m_clrTextHot=co?RGB(91,90,9):-1; p->m_bIsCollapsed=cl; for(int i=0;i<8;++i){ S(FMT("group %d coll%d clr%d hot%d sel%d can%d",g,cl,co,B(i,0),B(i,1),B(i,2)), m.OnDrawTasksGroupCaption(d,p,B(i,0),B(i,1),B(i,2))); S(FMT("grpicon %d coll%d clr%d hot%d sel%d can%d",g,cl,co,B(i,0),B(i,1),B(i,2)), m.OnDrawTasksGroupIcon(d,p,5,B(i,0),B(i,1),B(i,2))); } } }
 CImageList il; il.Create(16,16,ILC_COLOR32,1,1); il.Add(LoadIcon(0,IDI_APPLICATION));
 for(int t=0;t<4;++t){ auto*p=tp.GetTask(0,t); p->m_rect=r2; for(int en=0;en<2;++en)for(int co=0;co<2;++co)for(int i=0;i<4;++i){ p->m_bEnabled=en; p->m_clrText=co?RGB(1,90,9):-1; p->m_clrTextHot=co?RGB(91,90,9):-1; S(FMT("task %d en%d clr%d hot%d sel%d",t,en,co,i&1,i>>1), m.OnDrawTask(d,p,&il,i&1,i>>1)); } }
 DONE }
