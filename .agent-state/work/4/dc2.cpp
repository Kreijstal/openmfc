#include "mf.h"
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
 CDC d; d.CreateCompatibleDC(0); HDC o=CreateMetaFile(0), h=d.m_hDC; for(int k=0;k<2;++k){ if(k)d.m_hDC=o; for(int mm=1;mm<=8;++mm)for(int z:{0,1}){ d.SetMapMode(mm); if(mm>6){ d.SetWindowExt(z?-300:70,41); d.SetViewportExt(33,z?-77:18); } if(z){d.SetWindowOrg(5,9); d.SetViewportOrg(33,2);} else {d.SetWindowOrg(0,0); d.SetViewportOrg(0,0);} for(CSize s:{CSize(100,200),CSize(-100,7),CSize(0,-3)}){ CSize t; printf("%d mm%d z%d %ld,%ld:",k,mm,z,s.cx,s.cy);
#define C(f) t=s; d.f(&t); printf(" %ld,%ld",t.cx,t.cy);
 C(DPtoLP) C(LPtoDP) C(DPtoHIMETRIC) C(LPtoHIMETRIC) C(HIMETRICtoDP) C(HIMETRICtoLP) printf(" mode %d\n",GetMapMode(h)); } } }
 DumpW(CloseMetaFile(o)); d.m_hDC=h; END; }
