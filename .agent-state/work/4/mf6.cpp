#include "mf.h"
#include <utility>
// Replaces Windows functions in this process: a font with an overhang does not exist in Wine.
static void Patch(const char*dll,const char*fn,void*to){ BYTE*p=(BYTE*)GetProcAddress(GetModuleHandleA(dll),fn); DWORD old; VirtualProtect(p,16,PAGE_EXECUTE_READWRITE,&old); p[0]=0x48;p[1]=0xb8; *(void**)(p+2)=to; p[10]=0xff;p[11]=0xe0; }
static HDC gOut,gAt; static const char*N(HDC h){return h==gOut?"out":h==gAt?"attr":h?"?":"null";}
static int failTM,failEx,okOut=1; static long OV=5; static int trace=1;
BOOL WINAPI TM(HDC h,TEXTMETRICW*t){ memset(t,0,sizeof *t); t->tmHeight=20;t->tmAveCharWidth=10;t->tmMaxCharWidth=33;t->tmOverhang=OV;t->tmExternalLeading=3; if(trace)printf("  GetTextMetrics %s\n",N(h)); return !failTM; }
BOOL WINAPI EX(HDC h,LPCWSTR s,int n,SIZE*z){ z->cx=n*100;z->cy=77; if(trace)printf("  Extent32 %s %d\n",N(h),n); return !failEx; }
BOOL WINAPI EX1(HDC h,LPCWSTR s,int n,SIZE*z){ z->cx=n*100;z->cy=77; if(trace)printf("  Extent %s %d\n",N(h),n); return !failEx; }
BOOL WINAPI TO(HDC h,int x,int y,LPCWSTR s,int n){ if(trace)printf("  TextOut %s %d,%d %d\n",N(h),x,y,n); return okOut; }
BOOL WINAPI ETO(HDC h,int x,int y,UINT f,const RECT*r,LPCWSTR s,UINT n,const INT*d){ if(trace)printf("  ExtTextOut %s %d,%d %x %u\n",N(h),x,y,f,n); return okOut; }
int WINAPI DT(HDC h,LPCWSTR s,int n,LPRECT r,UINT f){ printf("  DrawText %s %d %x %ld,%ld,%ld,%ld\n",N(h),n,f,r->left,r->top,r->right,r->bottom); if(f&DT_CALCRECT){r->left+=1;r->right=r->left+300;r->bottom=99;} return h==gOut?okOut*41:42; }
int WINAPI DTX(HDC h,LPWSTR s,int n,LPRECT r,UINT f,LPDRAWTEXTPARAMS p){ printf("  DrawTextEx %s %d %x %ld,%ld,%ld,%ld p %d\n",N(h),n,f,r->left,r->top,r->right,r->bottom,p!=0); if(f&DT_CALCRECT){r->left+=1;r->right=r->left+300;r->bottom=99;} return h==gOut?okOut*41:42; }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
 gAt=CreateCompatibleDC(0); M m; m.Create(); gOut=m.m_hDC; m.SetAttribDC(gAt); m.SetTextAlign(1);
 Patch("gdi32","GetTextMetricsW",(void*)&TM);Patch("gdi32","GetTextExtentPoint32W",(void*)&EX);Patch("gdi32","GetTextExtentPointW",(void*)&EX1);Patch("gdi32","TextOutW",(void*)&TO);Patch("gdi32","ExtTextOutW",(void*)&ETO);Patch("user32","DrawTextW",(void*)&DT);Patch("user32","DrawTextExW",(void*)&DTX);
 auto cp=[&]{POINT p;GetCurrentPositionEx(gAt,&p);printf("  cp %ld,%ld\n",p.x,p.y);MoveToEx(gAt,0,0,0);};
 int d[]={1,2,3}; 
 for(int k=0;k<6;++k){ printf("######## %d\n",k); failTM=k==1; failEx=k==2; okOut=k!=3; m.m_hAttribDC=k==5?0:gAt; ::SetTextAlign(gAt,k!=4);
  CRect r(0,0,50,50); P(m.TextOut(1,2,L"abc",3)); cp(); P(m.ExtTextOut(1,2,ETO_CLIPPED,r,L"abc",3,d)); cp(); P(m.ExtTextOut(1,2,0,0,L"abc",3,0));cp(); P(m.ExtTextOut(1,2,ETO_PDY,0,L"abc",1,d));cp(); P(m.DrawText(L"abc",3,r,DT_WORDBREAK));R("r",r);cp(); P(m.DrawText(L"abc",3,r,DT_CALCRECT));R("r",r);cp(); r=CRect(0,0,50,50); wchar_t b[]=L"abc"; P(m.DrawTextEx(b,3,r,DT_WORDBREAK,0));R("r",r);cp(); P(m.DrawTextEx(b,3,r,DT_CALCRECT,0));R("r",r);cp();
  SZ(m.TabbedTextOut(7,2,L"a\tbc\td",6,0,0,0));cp(); int t[]={150,400}; SZ(m.TabbedTextOut(7,2,L"a\tbc\td\te",8,2,t,0));cp(); }
 trace=0; m.m_hAttribDC=gAt; okOut=1; failTM=failEx=0;
 // tab positions
 trace=1; int t[8]={0,0}; SZ(m.TabbedTextOut(7,2,L"a\tb",3,1,t,0)); int u[]={300,200,-500,900}; for(int n:{1,2,3,4}) for(int o:{0,-37,500}){ printf("n %d o %d\n",n,o); SZ(m.TabbedTextOut(7,2,L"\ta\tb\tcc\t\t\td",11,n,u,o)); } SZ(m.TabbedTextOut(7,2,L"a\tb",3,2,(LPINT)0,0));
 END; }
