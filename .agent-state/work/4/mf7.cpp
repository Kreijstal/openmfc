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
 { int u[]={107,200,30,900}; for(int n:{-2,-1,1,2,3}) for(int v:{107,106,-20,0}){ u[0]=v; printf("n %d first %d\n",n,v); SZ(m.TabbedTextOut(7,2,L"a\tb\tc",5,n,u,0)); } }
 for(int c:{-1,0,1}) { printf("cnt %d\n",c); SZ(m.TabbedTextOut(7,2,L"a\tb",c,0,0,0)); }
 OV=0; { M q; HDC o=CreateMetaFile(0); q.SetAttribDC(gAt); P(q.m_hAttribDC==gAt); q.SetAttribDC(0); P(q.m_hAttribDC==gAt); q.SetAttribDC(gAt); q.Attach(o); q.SetAttribDC(0); P(q.m_hAttribDC==0); }
 END; }
