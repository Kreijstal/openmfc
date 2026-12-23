#include "tab.h"
TheApp app;
int main(){ START; static M m; Watch(&m); char n[199];
 auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP|WS_VISIBLE,CRect(0,0,300,200)); 
 const char*sn[]={"3d","flat","shared","scroll","onenote","vs2005","round","roundscroll"}; Tabs* t[8][2]; for(int s=0;s<8;++s)for(int l=0;l<2;++l)t[s][l]=&MakeTabs(&fr,s,l); KnownColors();
 for(int s=0;s<8;++s)for(int l=0;l<2;++l){ Tabs&w=*t[s][l]; for(int i=0;i<3;++i){ CRect q; w.GetTabRect(i,q); printf("%s %d tab%d %d,%d,%d,%d\n",sn[s],l,i,RC(q)); } S(FMT("draw %s %d",sn[s],l), w.OnDraw(d)); }
 DONE }
