#include "tbmake.h"
static int wid[16]; static bool on;
static LRESULT CALLBACK Cnt(HWND h,UINT m,WPARAM w,LPARAM l){ if(on)Args(m,w,l); return CallWindowProcW(gSuper,h,m,w,l); }
static void Run(TB&t,const char*n,const char*s,int style){ gLog=on=true; auto d=Make(s); for(auto&b:d) if(!(b.fsStyle&1))b.fsStyle|=style; printf("%s: size\n",n); CSize z=t.CalcSize(d.data(),d.size()); printf("= %d %d\n wrap ",z.cx,z.cy); 
 for(int w:{30,50,75,1000}){ int r=t.WrapToolBar(d.data(),d.size(),w); on=gLog=false; z=t.CalcSize(d.data(),d.size()); on=gLog=true; printf("wrap %d rows %d %d %d\n",w,r,z.cx,z.cy); } gLog=on=false; }
int main(){ CFrameWnd*f=Init(); TB t; t.CreateEx(f); gSuper=t.m_pfnSuper; t.m_pfnSuper=Cnt;
 UINT ids[]={100,101,102,103}; t.SetButtons(ids,4); t.SetSizes(CSize(40,30),CSize(16,15)); t.SetButtonText(1,L"a long text for it"); t.SetButtonText(2,L"x"); t.SetButtonStyle(1,TBBS_AUTOSIZE); t.SetButtonStyle(2,TBBS_AUTOSIZE); t.SetButtonStyle(3,TBBS_DROPDOWN); CRect r; for(int i=0;i<4;++i){t.GetItemRect(i,&r); printf("%d %d %d %d\n",r.left,r.top,r.right,r.bottom);}
 Run(t,"plain","bbbb",0); Run(t,"autosize","bbbb",TBSTYLE_AUTOSIZE); Run(t,"dropdown","bbbb",TBSTYLE_DROPDOWN); Run(t,"whole","bbbb",BTNS_WHOLEDROPDOWN); Run(t,"noprefix","bbsb",TBSTYLE_NOPREFIX); Run(t,"showtext","bbbb",BTNS_SHOWTEXT);
 t.GetToolBarCtrl().SetExtendedStyle(TBSTYLE_EX_DRAWDDARROWS);
 Run(t,"x plain","bbbb",0); Run(t,"x autosize","bbbb",TBSTYLE_AUTOSIZE); Run(t,"x dropdown","bbbb",TBSTYLE_DROPDOWN); Run(t,"x dropdown1","Dbbb",0); Run(t,"x whole","bbbb",BTNS_WHOLEDROPDOWN); Run(t,"x both","bbbb",TBSTYLE_DROPDOWN|TBSTYLE_AUTOSIZE); Run(t,"x sepdrop","bsbb",0); 
 { auto d=Make("sb"); d[0].fsStyle|=TBSTYLE_DROPDOWN; CSize z=t.CalcSize(d.data(),2); printf("sep dropdown %d %d\n",z.cx,z.cy); }
 t.GetToolBarCtrl().SetExtendedStyle(0x81); Run(t,"x81 dropdown","bbbb",TBSTYLE_DROPDOWN); t.GetToolBarCtrl().SetExtendedStyle(0x80); Run(t,"x80 dropdown","bbbb",TBSTYLE_DROPDOWN);
 t.GetToolBarCtrl().SetExtendedStyle(TBSTYLE_EX_DRAWDDARROWS); for(int i=0;i<4;++i){t.GetItemRect(i,&r); printf("%d %d %d %d\n",r.left,r.top,r.right,r.bottom);} t.CalcFixedLayout(0,1); { CSize z=t.CalcFixedLayout(0,1); printf("%d %d\n",z.cx,z.cy);}
 printf("sm %d %d %d\n",GetSystemMetrics(SM_CXMENUCHECK),GetSystemMetrics(SM_CXVSCROLL),GetSystemMetrics(SM_CYMENUCHECK));
 END; }
