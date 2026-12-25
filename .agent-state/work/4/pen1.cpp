#include "mf.h"
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
#define O(T,...) __try2([&]{ T x(__VA_ARGS__); printf("%s: class %s map %d",#__VA_ARGS__,x.GetRuntimeClass()->m_lpszClassName, CGdiObject::FromHandle(x.m_hObject)==&x); LOGBRUSH lb={}; LOGPEN lp={}; if(!strcmp(#T,"CPen")){ GetObject(x.m_hObject,sizeof lp,&lp); printf(" %u %ld %lx\n",lp.lopnStyle,lp.lopnWidth.x,lp.lopnColor);} else { GetObject(x.m_hObject,sizeof lb,&lb); printf(" %u %lx\n",lb.lbStyle,lb.lbColor);} },#__VA_ARGS__)
 LOGBRUSH l={BS_SOLID,5,0}; DWORD st[]={3,4}; O(CPen,PS_DOT,1,RGB(1,2,3)); O(CPen,99,1,RGB(1,2,3)); O(CPen,PS_GEOMETRIC,3,&l,0,0); O(CPen,PS_COSMETIC,3,&l,0,0); O(CPen,PS_GEOMETRIC|PS_USERSTYLE,3,&l,2,st);
 O(CBrush,RGB(1,2,3)); O(CBrush,HS_CROSS,RGB(1,2,3)); O(CBrush,77,RGB(1,2,3)); CBitmap b; b.CreateBitmap(8,8,1,1,0); O(CBrush,&b); CBitmap n; O(CBrush,&n);
 O(CBrush,HS_CROSS,RGB(1,2,3)); END; }
