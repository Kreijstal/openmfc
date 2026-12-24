#include "o3.h"
CWinApp theApp;
struct X:CMFCVisualManagerOfficeXP{ X():CMFCVisualManagerOfficeXP(TRUE){} using CMFCVisualManagerOfficeXP::OnUpdateSystemColors; mutable int n=0; COLORREF GetWindowColor()const override{ ++n; return RGB(10,200,90); } void P(){ printf("item %06lx pen %06lx hl %06lx light %06lx wincalls %d\n",m_clrMenuItemBorder,PC(m_penMenuItemBorder.m_hObject),m_clrHighlight,m_clrMenuLight,n); } };
int main(){ Start(); X x; AFX_GLOBAL_DATA&g=*GetGlobalData(); for(COLORREF c:{0xeeb8e1,0x123456,0xffffff,0xc8c8c8,0xcccccc,0xcdcdcd,0xe0f0ff}){ g.clrHilite=c; x.OnUpdateSystemColors(); x.P(); } srand(4); int light=0; for(int i=0;i<60;++i){ g.clrHilite=RGB(200+rand()%56,200+rand()%56,200+rand()%56); x.OnUpdateSystemColors(); printf("%06lx: ",g.clrHilite); x.P(); } Quit(); }
