#include "sdg.h"
#include <algorithm>
static int CALLBACK Rec(HDC,HANDLETABLE*,const ENHMETARECORD*r,int,LPARAM){ if(r->iType==1||r->iType==14)return 1; printf("    %lu:",r->iType); for(DWORD i=0;i<(r->nSize-8)/4&&i<24;++i)printf(" %lx",(long)r->dParm[i]); puts(""); return 1; }
template<class F2> void Meta(F2 f){ CDC d; d.Attach(CreateEnhMetaFile(0,0,0,0)); d.SetAttribDC(d.m_hDC); f(d); HENHMETAFILE m=CloseEnhMetaFile(d.Detach()); EnumEnhMetaFile(0,m,(ENHMFENUMPROC)Rec,0,0); DeleteEnhMetaFile(m);}
struct GM:CSmartDockingGroupGuidesManager{ using CSmartDockingGroupGuidesManager::m_arMarkers; using CSmartDockingGroupGuidesManager::m_Wnd; Gg&g(int i){return (Gg&)m_arMarkers[i];} void d(){CRect r;GetWindowRect(r);printf("  GM cr%d mid%d lay%d",m_bCreated,m_bMiddleIsOn,m_bLayered);PR(" w",r);puts("");} };
struct Gd:Gg{ using CSmartDockingGroupGuide::Draw; };
void Px(HWND h){ CRect r;GetWindowRect(h,r); HDC d=GetDC(h); unsigned long long s=1469598103934665603ull; for(int y=0;y<r.Height();++y)for(int x=0;x<r.Width();++x){s^=GetPixel(d,x,y);s*=1099511628211ull;} ReleaseDC(h,d); printf("  pixels %llx\n",s);} 

int wmain(int c,wchar_t**v){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); app.InitInstance(); 
 CFrameWnd f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,40,750,540)); app.m_pMainWnd=&f; HMODULE rm=ResModule(); AfxSetResourceHandle(rm);
 for(int k=0;k<7;++k){ CSmartDockingInfo p; 
  if(k>=1&&k<5)for(int i=0;i<5;++i)p.m_uiMarkerBmpResID[i]=200+i;
  if(k==0){p.m_sizeTotal=CSize(150,101);p.m_nCentralGroupOffset=0;p.m_clrToneSrc=RGB(65,112,202);p.m_clrToneDest=RGB(200,30,20);}
  if(k==1)p.m_uiMarkerBmpResID[1]=999; if(k==2)p.m_uiMarkerBmpResID[2]=0; if(k==3){p.m_clrTransparent=RGB(255,255,255);} if(k==4){p.m_uiMarkerBmpResID[0]=0;p.m_bIsAlphaMarkers=TRUE;}
  if(k==5){p.m_uiMarkerLightBmpResID[0]=205;p.m_clrBaseBorder=RGB(1,2,3);p.m_clrBaseBackground=RGB(3,2,1);} if(k==6)CDockingManager::SetDockingMode(DT_SMART,AFX_SDT_VS2008);
  CDockingManager::SetSmartDockingParams(p); auto&q=CDockingManager::GetSmartDockingParams(); printf("######## %d: total %dx%d off%d tr%06x ids %u %u %u %u %u lt %u\n",k,q.m_sizeTotal.cx,q.m_sizeTotal.cy,q.m_nCentralGroupOffset,q.m_clrTransparent,q.m_uiMarkerBmpResID[0],q.m_uiMarkerBmpResID[1],q.m_uiMarkerBmpResID[2],q.m_uiMarkerBmpResID[3],q.m_uiMarkerBmpResID[4],q.m_uiMarkerLightBmpResID[0]);
  GM g; Guard([&]{g.Create(&f);}); g.d(); for(int i=0;i<5;++i)g.g(i).d(); 
  if(k==6||k==4)for(int i=0;i<5;i+=2)for(int a=0;a<2;++a){printf("  draw %d alpha%d\n",i,a);Meta([&](CDC&dc){((Gd&)g.g(i)).Draw(dc,a);}); g.g(i).Highlight(); puts("   hot");Meta([&](CDC&dc){((Gd&)g.g(i)).Draw(dc,a);});g.g(i).Highlight(FALSE);}
  if(k==6){ puts("group guide calls"); auto&x=g.g(1); x.d(); x.Show(FALSE); x.d(); x.Show(TRUE);x.Show(7);x.d(); x.SetVisible(FALSE); x.d(); x.SetVisible(5,FALSE);x.d();x.AdjustPos(CRect(1,2,300,400));x.d();x.Highlight(4);x.d();x.DestroyImages();x.d();x.DestroyImages();x.Destroy();x.d(); Guard([&]{((CSmartDockingStandaloneGuide&)x).Create((P)2,&f);}); x.d(); }
  puts("destroy"); g.Destroy(); g.d(); g.g(2).d();
 }
 puts("lone"); { Gg x; x.d(); Guard([&]{x.SetVisible(FALSE);});x.d();Guard([&]{x.Highlight();});x.d();Guard([&]{x.Show();});Guard([&]{x.AdjustPos(CRect(1,2,3,4));}); Guard([&]{printf("%d\n",x.IsPtIn(CPoint(1,1)));}); Guard([&]{((CSmartDockingStandaloneGuide&)x).Create((P)1,&f);}); x.d(); Guard([&]{((Gd&)x).Create((P)5,(CSmartDockingGroupGuidesManager*)0);}); x.d(); Guard([&]{x.Destroy();}); x.d(); }
 TerminateProcess(GetCurrentProcess(),0);}
