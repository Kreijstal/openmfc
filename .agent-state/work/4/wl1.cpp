#include "mf.h"
class CWindowlessDC : public CDC { public: __declspec(dllimport) CWindowlessDC(HDC,CPoint&); __declspec(dllimport) HDC Detach(); POINT p; };
static void Mem(const char*n,void*b){ long*l=(long*)b; printf("  %s after CDC: %ld,%ld | %lx %lx\n",n,l[8],l[9],l[10],l[11]); }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
 for(int k=0;k<6;++k){ printf("### %d\n",k); HDC h=k==4?0:CreateCompatibleDC(0); if(k==5) SetGraphicsMode(h,GM_ADVANCED); SetViewportOrgEx(h,3,4,0); if(k==5){ SetMapMode(h,MM_ANISOTROPIC); SetWindowExtEx(h,2,2,0); SetViewportExtEx(h,6,8,0);} int s0=SaveDC(h); RestoreDC(h,-1); alignas(16) char b[96]; memset(b,0xcc,96); CPoint pt(10,20); CWindowlessDC*d=new(b) CWindowlessDC(h,pt); printf("pt %ld,%ld\n",pt.x,pt.y); Mem("ctor",b); P(d->m_hDC==h);P(d->m_hAttribDC==h);P(d->m_bPrinting); State("dc",h); P(CDC::FromHandle(h)==d); printf("class %s\n",d->GetRuntimeClass()->m_lpszClassName); printf("saved %d\n",SaveDC(h)-s0); RestoreDC(h,-1);
  if(k==1){ d->SetViewportOrg(100,100); P(d->Detach()==h); P(d->m_hDC); State("detached",h); Mem("det",b); P(d->Detach()); State("again",h); }
  if(k==2){ d->OffsetViewportOrg(7,7); d->SetAttribDC(0); P(d->Detach()==h); State("detached",h); P(d->m_hAttribDC); }
  if(k==3){ HDC o=CreateCompatibleDC(0); P(d->CDC::Detach()==h); State("cdc detached",h); d->Attach(o); P(d->Detach()==o); State("o",o); }
  ((CObject*)b)->~CObject(); printf("destroyed type %lu\n",GetObjectType(h)); if(GetObjectType(h)) State("after",h); }
 END; }
