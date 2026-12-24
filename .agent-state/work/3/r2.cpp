#include "rb.h"
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit();
 Fr*f=new Fr; app.m_pMainWnd=f; f->Create(0,L"t",WS_OVERLAPPEDWINDOW,CRect(0,0,400,300)); f->ShowWindow(SW_SHOW); Pump();
 CBitmap bm; bm.CreateBitmap(8,8,1,32,0);
 RB r; r.Create(f); 
 TB t1; P("mk %d\n",t1.Mk(f)); TS("t1 before",t1); gLog=true; P("add %d\n",r.AddBar(&t1)); gLog=false; TS("t1 after",t1); Style("r",r); Bands(r);
 CEdit e; e.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,50,20),f,77); gLog=true; P("add edit %d\n",r.AddBar(&e,RGB(1,2,3),RGB(4,5,6),L"Text",RBBS_GRIPPERALWAYS)); gLog=false; Style("r",r); Bands(r);
 TB t2; t2.Mk(f,TBSTYLE_FLAT,WS_CHILD|WS_VISIBLE|CBRS_BOTTOM|CBRS_TOOLTIPS|CBRS_FLYBY|CBRS_SIZE_DYNAMIC,3,901); gLog=true; P("add t2 %d\n",r.AddBar(&t2,L"Two",&bm,RBBS_FIXEDBMP|RBBS_NOGRIPPER|RBBS_BREAK)); gLog=false; TS("t2",t2); Bands(r);
 TB t3; t3.Mk(f,TBSTYLE_FLAT,WS_CHILD|CBRS_TOP,30,902); gLog=true; P("add hidden t3 %d\n",r.AddBar(&t3,L"T",0,RBBS_USECHEVRON|RBBS_GRIPPERALWAYS)); gLog=false; TS("t3",t3); Bands(r);
 CMFCStatusBar sb; sb.Create(f); P("add status %d\n",r.AddBar(&sb,L"x")); Style("r",r);
 CStatic s; s.Create(L"st",WS_CHILD,CRect(0,0,30,40),f,78); P("add hidden static %d\n",r.AddBar(&s,L"x")); Bands(r);
 gLog=true; f->RecalcLayout(); Pump(); gLog=false; Style("layout",r); Bands(r);
 for(int b=0;b<2;++b)for(int h=0;h<2;++h){ CSize z=r.CalcFixedLayout(b,h); P("calc %d %d -> %d %d\n",b,h,z.cx,z.cy);} Style("after calc",r);
 for(DWORD a:{(DWORD)CBRS_ALIGN_LEFT,(DWORD)CBRS_ALIGN_TOP,(DWORD)CBRS_ALIGN_BOTTOM}){ r.SetPaneAlignment(a); Style("align",r); }
 END; }
