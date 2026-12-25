#include <initializer_list>
#include <afxwin.h>
#include <afxext.h>
#include <cstdio>
#include <cstdlib>
CWinApp app;
struct M : CMetaFileDC { using CMetaFileDC::SetOutputDC; using CMetaFileDC::ReleaseOutputDC; using CMetaFileDC::AdjustCP; };
static HDC g_attr;
static int CALLBACK ERec(HDC,HANDLETABLE*,const ENHMETARECORD*r,int,LPARAM){ if(r->iType==1||r->iType==14)return 1; printf("  E%lu/%lu:",r->iType,r->nSize); for(DWORD i=0;i<(r->nSize-8)/4&&i<60;++i){ if(r->iType==84&&(i==5||i==6||i==4||i<4)) continue; printf(" %ld",(long)r->dParm[i]);} puts(""); return 1; }
static int CALLBACK WRec(HDC,HANDLETABLE*,METARECORD*r,int,LPARAM){ printf("  W%04x:",r->rdFunction); for(DWORD i=0;i+3<r->rdSize&&i<60;++i)printf(" %x",r->rdParm[i]); puts(""); return 1; }
inline void DumpW(HMETAFILE f){ if(!f){puts("  no wmf");return;} EnumMetaFile(0,f,(MFENUMPROC)WRec,0); DeleteMetaFile(f);}
inline void DumpE(HENHMETAFILE f){ if(!f){puts("  no emf");return;} EnumEnhMetaFile(0,f,(ENHMFENUMPROC)ERec,0,0); DeleteEnhMetaFile(f);}
inline void State(const char*n,HDC d){ if(!d){printf("  %s null\n",n);return;} POINT o={},p={},w={};SIZE v={},we={}; GetViewportOrgEx(d,&o);GetViewportExtEx(d,&v);GetWindowOrgEx(d,&w);GetWindowExtEx(d,&we);GetCurrentPositionEx(d,&p); printf("  %s vo %ld,%ld ve %ld,%ld wo %ld,%ld we %ld,%ld cp %ld,%ld mm %d al %x tc %lx bc %lx bm %d\n",n,o.x,o.y,v.cx,v.cy,w.x,w.y,we.cx,we.cy,p.x,p.y,GetMapMode(d),GetTextAlign(d),GetTextColor(d),GetBkColor(d),GetBkMode(d)); }
#define P(e) do{ __try2([&]{ long long v=(long long)(e); printf("%s = %lld\n",#e,v); },#e); }while(0)
template<class F> void Guard(F f,const char*n){ __try{ f(); }__except(EXCEPTION_EXECUTE_HANDLER){ printf("%s CRASH %lx\n",n,GetExceptionCode()); } }
template<class F> void __try2(F f,const char*n){ Guard([&]{ try{ f(); }catch(CException*e){ printf("%s threw %s\n",n,e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } },n); }
inline void Pt(const char*n,CPoint p){printf("%s = %ld,%ld\n",n,p.x,p.y);} inline void Sz(const char*n,CSize p){printf("%s = %ld,%ld\n",n,p.cx,p.cy);}
#define PT(e) __try2([&]{Pt(#e,e);},#e)
#define SZ(e) __try2([&]{Sz(#e,e);},#e)
#define V(e) __try2([&]{e; puts(#e);},#e)
#define RUN(e) __try2([&]{e;},#e)
inline void R(const char*n,const RECT&r){printf("  %s %ld,%ld,%ld,%ld\n",n,r.left,r.top,r.right,r.bottom);}
#define END TerminateProcess(GetCurrentProcess(),0)
