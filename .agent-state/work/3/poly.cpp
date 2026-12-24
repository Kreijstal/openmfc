#include "o3.h"
CWinApp theApp;
static std::string Rg(HRGN h){ std::string s; DWORD n=GetRegionData(h,0,0); std::vector<BYTE> b(n); auto*g=(RGNDATA*)b.data(); GetRegionData(h,n,g); auto*q=(RECT*)g->Buffer; char t[60]; for(DWORD i=0;i<g->rdh.nCount;++i){ sprintf(t,"(%ld,%ld,%ld,%ld)",q[i].left,q[i].top,q[i].right,q[i].bottom); s+=t; } return s; }
int main(){ Start(); M3 m; 
 for(CRect r:{CRect(10,10,40,30),CRect(3,5,15,40),CRect(20,7,33,16)}) for(int h=0;h<2;++h){ CDC d; d.CreateCompatibleDC(0); CBitmap b; b.CreateBitmap(64,64,1,32,0); d.SelectObject(&b); std::string want; { struct S:CDC{ }; }
   // the region: pixels that a painted button covers
   DWORD*bits; BITMAPINFO bi{}; bi.bmiHeader={sizeof(BITMAPINFOHEADER),64,-64,1,32,0}; HBITMAP hb=CreateDIBSection(d.m_hDC,&bi,0,(void**)&bits,0,0); HGDIOBJ o=SelectObject(d.m_hDC,hb); for(int i=0;i<4096;++i)bits[i]=0xfe00fe; m.DrawCustomizeButton(&d,r,h,M3::ButtonsIsRegular,FALSE,FALSE); GdiFlush();
   auto mask=[&](HRGN g){ std::vector<bool> v(4096); for(int y=0;y<64;++y)for(int x=0;x<64;++x)v[y*64+x]=PtInRegion(g,x,y); return v; };
   std::vector<bool> w(4096); for(int i=0;i<4096;++i)w[i]=(bits[i]&0xffffff)!=0xfe00fe; printf("rect %d,%d,%d,%d horz %d\n",r.left,r.top,r.right,r.bottom,h);
   for(int y=0;y<64;++y){ int a=-1; std::string s; for(int x=0;x<=64;++x){ bool k=x<64&&w[y*64+x]; if(k&&a<0)a=x; if(!k&&a>=0){ s+=" "+std::to_string(a)+"-"+std::to_string(x); a=-1; } } if(!s.empty()&&(y<r.top+5||y>r.bottom-6))printf("  y%d:%s\n",y,s.c_str()); }
   int n=0; for(int a=-1;a<5;++a)for(int e=-1;e<5;++e)for(int c=-1;c<5;++c)for(int f=-1;f<5;++f)for(int s=0;s<4;++s){ int R=r.right-(s&1),B=r.bottom-(s>>1); POINT p[6]; if(h){ POINT q[]={{r.left,r.top},{r.left+a,r.top+e},{r.left+c,B-f},{r.left,B},{R,B},{R,r.top}}; memcpy(p,q,sizeof p);} else { POINT q[]={{r.left,r.top},{r.left+a,r.top+e},{R-c,r.top+f},{R,r.top},{R,B},{r.left,B}}; memcpy(p,q,sizeof p);} HRGN g=CreatePolygonRgn(p,6,ALTERNATE); if(mask(g)==w&&n++<6)printf("  match a%d,%d c%d,%d s%d\n",a,e,c,f,s); DeleteObject(g); }
 } Quit(); }
