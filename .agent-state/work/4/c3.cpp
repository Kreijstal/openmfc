#include "tab.h"
TheApp app;
static int CALLBACK Rgn(HDC,HANDLETABLE*,const ENHMETARECORD*r,int,LPARAM p){ static int seen; if(p){seen=0;return 1;} if(r->iType==EMR_EXTSELECTCLIPRGN&&((EMREXTSELECTCLIPRGN*)r)->cbRgnData&&!seen++){ auto d=(RGNDATA*)((EMREXTSELECTCLIPRGN*)r)->RgnData; auto q=(RECT*)d->Buffer; for(DWORD i=0;i<d->rdh.nCount;++i)printf(" %ld..%ld@%ld-%ld",q[i].left,q[i].right,q[i].top,q[i].bottom); puts(""); } return 1; }
int main(){ START; static M m; Watch(&m); auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP|WS_VISIBLE,CRect(0,0,300,200)); KnownColors();
 for(int s:{6})for(int l=0;l<2;++l){ Tabs&w=MakeTabs(&fr,s,l); w.fixed=1; w.area=CRect(17,0,217,40); for(int h:{0,1,2,3,4,5,6,7,8,9,11}){ CRect r(100,100,160,100+h); std::string t=Records([&](CDC*d){ m.OnDrawTab(d,r,1,0,&w); }); 
  printf("s%d l%d h%d:",s,l,h); if(s==6){ size_t p=0; int x,y,X,Y; while((p=t.find("  move ",p))!=t.npos){ sscanf(t.c_str()+p,"  move %d,%d",&x,&y); size_t q=t.find("line ",p); sscanf(t.c_str()+q,"line %d,%d",&X,&Y); printf(" %d,%d>%d,%d",x,y,X,Y); p=q; } } puts("");
  CDC d; d.Attach(CreateEnhMetaFile(0,0,0,0)); m.OnDrawTab(&d,r,1,0,&w); HENHMETAFILE f=CloseEnhMetaFile(d.Detach()); Rgn(0,0,0,0,1); EnumEnhMetaFile(0,f,(ENHMFENUMPROC)Rgn,0,0); } }
 DONE }
