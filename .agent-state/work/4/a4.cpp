#include "vmrec.h"
TheApp app;
int main(){ START; auto im=[&](const char*n){ PrepareImages(); S(n, CMenuImages::Draw(d,CMenuImages::IdClose,CPoint(1,2),CMenuImages::ImageGray)); };
 KnownColors(); AFX_GLOBAL_DATA&g=*GetGlobalData(); im("known"); COLORREF s; 
#define T(x) s=g.x; g.x=0; im(#x); g.x=s;
 GCOLORS(T)
 int b=g.m_nBitsPerPixel; printf("%d %d %d\n",b,g.m_bIsBlackHighContrast,g.m_bIsWhiteHighContrast);
 int i[]={COLOR_BTNTEXT}; COLORREF v[]={0}; SetSysColors(1,i,v); im("sysbtntext"); DONE }
