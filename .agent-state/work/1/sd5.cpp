#include "sdg.h"
#include <algorithm>
static int CALLBACK Rec(HDC,HANDLETABLE*,const ENHMETARECORD*r,int,LPARAM){ if(r->iType==1||r->iType==14)return 1; printf("    %lu:",r->iType); for(DWORD i=0;i<(r->nSize-8)/4&&i<24;++i)printf(" %lx",(long)r->dParm[i]); puts(""); return 1; }
template<class F2> void Meta(F2 f){ CDC d; d.Attach(CreateEnhMetaFile(0,0,0,0)); d.SetAttribDC(d.m_hDC); f(d); HENHMETAFILE m=CloseEnhMetaFile(d.Detach()); EnumEnhMetaFile(0,m,(ENHMFENUMPROC)Rec,0,0); DeleteEnhMetaFile(m);}
struct GM:CSmartDockingGroupGuidesManager{ using CSmartDockingGroupGuidesManager::m_arMarkers; using CSmartDockingGroupGuidesManager::m_Wnd; Gg&g(int i){return (Gg&)m_arMarkers[i];} void d(){CRect r;GetWindowRect(r);printf("  GM cr%d mid%d lay%d",m_bCreated,m_bMiddleIsOn,m_bLayered);PR(" w",r);puts("");} };
struct Gd:Gg{ using CSmartDockingGroupGuide::Draw; };
void Px(HWND h){ CRect r;GetWindowRect(h,r); HDC d=GetDC(h); unsigned long long s=1469598103934665603ull; for(int y=0;y<r.Height();++y)for(int x=0;x<r.Width();++x){s^=GetPixel(d,x,y);s*=1099511628211ull;} ReleaseDC(h,d); printf("  pixels %llx\n",s);} 
int wmain(int c,wchar_t**v){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); app.InitInstance(); 
 CFrameWnd f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,40,750,540)); app.m_pMainWnd=&f; HMODULE rm=ResModule(); AfxSetResourceHandle(rm);
 CSmartDockingInfo d0; 
 for(int k=0;k<8;++k){ printf("######## params %d\n",k); CSmartDockingInfo p;
  if(k>=1&&k<=6)for(int i=0;i<5;++i)p.m_uiMarkerBmpResID[i]=200+i; if(k>=2&&k<=6)for(int i=0;i<5;++i)p.m_uiMarkerLightBmpResID[i]=205+i; if(k==3){p.m_clrToneSrc=RGB(0,0,160);p.m_clrToneDest=RGB(200,30,20);} if(k==4)p.m_bIsAlphaMarkers=TRUE; if(k==5){p.m_uiBaseBmpResID=211;p.m_nCentralGroupOffset=9;p.m_sizeTotal=CSize(120,130);} if(k==6){p.m_clrTransparent=RGB(255,255,255);p.m_uiMarkerBmpResID[1]=999;p.m_uiMarkerBmpResID[2]=0;} if(k==7){p.m_sizeTotal=CSize(150,101);p.m_clrToneSrc=RGB(65,112,202);p.m_clrToneDest=RGB(200,30,20);p.m_bUseThemeColorInShading=TRUE;p.m_nCentralGroupOffset=0;}
  CDockingManager::SetSmartDockingParams(p); if(k<7&&0)CDockingManager::SetDockingMode(DT_SMART,AFX_SDT_VS2005);
  for(int i:{0,1,2,3,4,8}){ S s; printf("-- side %d\n",i); Guard([&]{s.Create((P)i,&f);}); s.d(); s.AdjustPos(CRect(100,100,401,402)); s.Show(); if(s.W().m_hWnd){CRect r;s.W().GetWindowRect(r);printf("  pt %d %d %d %d %d\n",s.IsPtIn(r.TopLeft()),s.IsPtIn(r.TopLeft()+CPoint(2,2)),s.IsPtIn(CPoint(r.left,r.bottom-1)),s.IsPtIn(r.CenterPoint()),s.IsPtIn(CPoint(r.right-1,r.bottom-1)));} s.Highlight(); s.d(); }
  GM g; Guard([&]{g.Create(&f);}); g.d(); for(int i=0;i<5;++i)g.g(i).d(); g.Show(); g.AdjustPos(CRect(100,100,401,402),1); g.d(); Px(g.m_Wnd);
  { CRect r;g.GetWindowRect(r); std::string m[5]; for(int i=0;i<5;++i){int n=0,l=0;CRect b(999,999,-1,-1);for(int y=r.top;y<r.bottom;++y)for(int x=r.left;x<r.right;++x)if(g.g(i).IsPtIn(CPoint(x,y))){++n;b.left=(std::min)(b.left,(LONG)x-r.left);b.top=(std::min)(b.top,(LONG)y-r.top);b.right=(std::max)(b.right,(LONG)x-r.left);b.bottom=(std::max)(b.bottom,(LONG)y-r.top);} printf("  hit%d n%d",i,n);PR("",b);puts("");} }
  for(int i=0;i<5;++i)for(int a=0;a<2;++a){ if(k==1||k==4||k==7||k==0){printf("  draw %d alpha%d\n",i,a);Meta([&](CDC&dc){((Gd&)g.g(i)).Draw(dc,a);}); g.g(i).Highlight(); puts("   hot");Meta([&](CDC&dc){((Gd&)g.g(i)).Draw(dc,a);});if(!a)Px(g.m_Wnd);g.g(i).Highlight(FALSE);} }
 }
 TerminateProcess(GetCurrentProcess(),0);}
