#pragma once
#include "sd.h"
int depth=0;
#define LOGI printf("%*s",depth*2,"")
struct Info:CSmartDockingInfo{};
class G:public CSmartDockingStandaloneGuide{ DECLARE_DYNCREATE(G) public:
 G(){printf("G()\n");dump();} ~G(){printf("~G side %d\n",m_nSideNo);}
 void dump(){ printf("  G side=%d wnd=%d cx=%d cy=%d hi=%d lay=%d def=%d img=%d hot=%d rgn=%d ",m_nSideNo,m_wndBmp.m_hWnd!=0,m_cx,m_cy,m_bHiLited,m_bLayered,m_bIsDefaultImage,m_Image.GetCount(),m_ImageHot.GetCount(),m_Rgn.m_hObject!=0);
  if(m_Rgn.m_hObject){CRect r;int t=m_Rgn.GetRgnBox(r);printf("t%d ",t);PR("rg",r);} printf(" isz %dx%d hsz %dx%d",m_Image.GetImageSize().cx,m_Image.GetImageSize().cy,m_ImageHot.GetImageSize().cx,m_ImageHot.GetImageSize().cy);
  if(m_wndBmp.m_hWnd){CRect r;m_wndBmp.GetWindowRect(r);PR(" w",r);printf(" st %08x ex %08x vis %d own %p par%d",m_wndBmp.GetStyle(),m_wndBmp.GetExStyle(),m_wndBmp.IsWindowVisible(),(void*)0,::GetWindow(m_wndBmp,GW_OWNER)==AfxGetMainWnd()->GetSafeHwnd());
   HRGN h=CreateRectRgn(0,0,0,0);int t=GetWindowRgn(m_wndBmp,h);RECT b{};GetRgnBox(h,&b);printf(" wr%d",t);PR("",b);DeleteObject(h);
   BYTE a;COLORREF k;DWORD f; if(GetLayeredWindowAttributes(m_wndBmp,&k,&a,&f))printf(" lwa %06x %d %d",k,a,f);
   wchar_t cn[99];GetClassName(m_wndBmp,cn,99); WNDCLASS wc; GetClassInfo(AfxGetInstanceHandle(),cn,&wc); printf(" cls%.0s txt '%S'",wc.style,(LPCWSTR)[&]{CString s;m_wndBmp.GetWindowText(s);return s;}()); }
  printf(" face %d trans %06x\n",m_Image.GetImageWell()!=0,m_Image.GetTransparentColor()); }
 void Create(SDMarkerPlace n,CWnd*p)override{LOGI;printf("G.Create %d %d\n",n,p==AfxGetMainWnd());depth++;CSmartDockingStandaloneGuide::Create(n,p);depth--;dump();}
 void Destroy()override{LOGI;printf("G.Destroy %d\n",m_nSideNo);depth++;CSmartDockingStandaloneGuide::Destroy();depth--;dump();}
 void Show(BOOL b)override{LOGI;printf("G.Show %d (%d)\n",m_nSideNo,b);CSmartDockingStandaloneGuide::Show(b);}
 void AdjustPos(CRect r)override{LOGI;printf("G.Adj %d ",m_nSideNo);PR("",r);CSmartDockingStandaloneGuide::AdjustPos(r);if(m_wndBmp.m_hWnd){m_wndBmp.GetWindowRect(r);PR("->",r);}puts("");}
 void Highlight(BOOL b)override{LOGI;printf("G.Hi %d (%d) was %d\n",m_nSideNo,b,m_bHiLited);CSmartDockingStandaloneGuide::Highlight(b);}
 BOOL IsPtIn(CPoint p)const override{BOOL b=CSmartDockingStandaloneGuide::IsPtIn(p);LOGI;printf("G.Pt %d (%d,%d)=%d\n",m_nSideNo,p.x,p.y,b);return b;}
 void InitImages(CSmartDockingInfo&i)override{LOGI;printf("G.Init %d same=%d\n",m_nSideNo,&i==&CDockingManager::GetSmartDockingParams());CSmartDockingStandaloneGuide::InitImages(i);}
}; IMPLEMENT_DYNCREATE(G,CSmartDockingStandaloneGuide)
class C:public CSmartDockingGroupGuidesManager{ DECLARE_DYNCREATE(C) public:
 C(){puts("C()");} ~C(){puts("~C");}
 void Create(CWnd*p)override{LOGI;printf("C.Create\n");depth++;CSmartDockingGroupGuidesManager::Create(p);depth--;}
 void Destroy()override{LOGI;printf("C.Destroy\n");depth++;CSmartDockingGroupGuidesManager::Destroy();depth--;}
 void Show(BOOL b)override{LOGI;printf("C.Show %d\n",b);CSmartDockingGroupGuidesManager::Show(b);}
 BOOL AdjustPos(CRect r,int m)override{LOGI;printf("C.Adj ");PR("",r);BOOL b=CSmartDockingGroupGuidesManager::AdjustPos(r,m);GetWindowRect(r);printf(" m%d =%d",m,b);PR(" w",r);puts("");return b;}
 CSmartDockingGroupGuide*GetGuide(CSmartDockingStandaloneGuide::SDMarkerPlace n)override{LOGI;printf("C.Get %d\n",n);return CSmartDockingGroupGuidesManager::GetGuide(n);}
 void dump(){printf("  C cr%d mid%d lay%d vis",m_bCreated,m_bMiddleIsOn,m_bLayered);for(auto&g:m_arMarkers)printf(" %d",g.IsVisible());if(m_Wnd.m_hWnd)printf(" shown%d st %08x ex %08x",m_Wnd.IsWindowVisible(),m_Wnd.GetStyle(),m_Wnd.GetExStyle());puts("");}
}; IMPLEMENT_DYNCREATE(C,CSmartDockingGroupGuidesManager)
struct H:CSmartDockingHighlighterWnd{void dump(){printf("  H wnd%d tab%d shown%d dock%d theme%d ",m_hWnd!=0,m_bTabbed,m_bShown,m_pDockingWnd!=0,m_bUseThemeColorInShading);PR("last",m_rectLast);PR("tab",m_rectTab);if(m_hWnd){CRect r;GetWindowRect(r);PR("w",r);printf("vis%d",IsWindowVisible());}puts("");}};
class M:public CSmartDockingManager{public:
 void dump(){printf("M st%d cr%d sh%d cg%d own%d dw%d al%x hi%d ",m_bStarted,m_bCreated,m_bShown,m_bCentralGroupShown,m_pwndOwner!=0,m_pDockingWnd!=0,m_dwEnabledAlignment,m_nHiliteSideNo);PR("out",m_rcOuter);printf(" mk");for(auto p:m_arMarkers)printf("%d",p!=0);printf(" cen%d\n",m_pCentralGroup!=0);((H&)m_wndPlaceMarker).dump(); if(m_pCentralGroup&&m_pCentralGroup->IsKindOf(RUNTIME_CLASS(C)))((C*)m_pCentralGroup)->dump();}
 using CSmartDockingManager::m_arMarkers;using CSmartDockingManager::m_pCentralGroup;
};
#define DO(x) do{printf("> %s\n",#x);Guard([&]{x;});depth=0;m.dump();}while(0)
