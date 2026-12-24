#include "o3.h"
CWinApp theApp; std::vector<POINT> dots;
int CALLBACK R2(HDC,HANDLETABLE*,const ENHMETARECORD*r,int,LPARAM){ if(r->iType==EMR_EXTTEXTOUTW){ auto*t=(const EMREXTTEXTOUTW*)r; dots.push_back({t->emrtext.rcl.left,t->emrtext.rcl.top}); if(t->emrtext.rcl.right-t->emrtext.rcl.left!=2)dots.push_back({-99,t->emrtext.rcl.right-t->emrtext.rcl.left}); } else if(r->iType==EMR_POLYLINE16||r->iType==EMR_LINETO)dots.push_back({-77,0}); return 1; }
struct TB:CMFCToolBar{ void Dl(int d){m_bIsDlgControl=d;} };
int main(){ Start(); M3 m; m.Mark(); Setup(m); CFrameWnd f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,500,300)); TB tb; tb.Create(&f); CMFCMenuBar mb; mb.Create(&f); CMFCToolBar st; srand(3);
 std::vector<CRect> rs; for(int i=0;i<40;++i){ int x=rand()%20,y=rand()%20; rs.push_back(i&1?CRect(x,y,x+rand()%60+1,y+rand()%14+3):CRect(x,y,x+rand()%14+3,y+rand()%60+1)); }
 CBasePane*ps[]={0,&tb,&mb,&st}; const char*n[]={"none","toolbar","menubar","unmade"};
 for(int big=0;big<2;++big){ CMFCToolBar::SetLargeIcons(big); for(int p=0;p<4;++p)for(int h=0;h<2;++h)for(auto r:rs){ dots.clear(); Guard([&]{ CDC d; d.Attach(CreateEnhMetaFile(0,0,0,0)); m.OnDrawBarGripper(&d,r,h,ps[p]); HENHMETAFILE e=CloseEnhMetaFile(d.Detach()); EnumEnhMetaFile(0,e,(ENHMFENUMPROC)R2,0,0); DeleteEnhMetaFile(e); }); printf("grip big%d %s h%d (%d,%d,%d,%d) n%d",big,n[p],h,r.left,r.top,r.right,r.bottom,(int)dots.size()/2); if(dots.size()){ printf(" first %d,%d last %d,%d",dots[1].x,dots[1].y,dots.back().x,dots.back().y); } puts(""); } }
 puts("END"); Quit(); }
