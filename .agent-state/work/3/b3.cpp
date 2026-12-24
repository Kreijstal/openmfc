#include "mi.h"
typedef CMenuImages C; typedef C::IMAGES_IDS I; typedef C::IMAGE_STATE S;
struct G:AFX_GLOBAL_DATA{ using AFX_GLOBAL_DATA::m_dblRibbonImageScale; };
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
 Cv c; CDC d; d.Attach(c.d); char t[80]; const I Mx=C::IdMaximize; auto*g=(G*)GetGlobalData();
 auto all=[&](const char*n){ CSize s=C::Size(); printf("## %s size %d %d ribbonscale %g\n",n,s.cx,s.cy,g->GetRibbonImageScale()); St("l"); for(I i:{C::IdArrowDown,C::IdArrowLeft,Mx,C::IdClose,C::IdArrowBack}){ c.fill(0xff00); C::Draw(&d,i,CPoint(20,20)); sprintf(t,"%d",i); c.show(t);} for(int st=0;st<6;++st){c.fill(0xff00); C::Draw(&d,Mx,CPoint(20,20),(S)st); sprintf(t,"state %d",st); c.show(t);} c.fill(0xff00); C::Draw(&d,Mx,CRect(20,20,50,50)); c.show("rect"); c.fill(0xff00); C::Draw(&d,Mx,CRect(20,20,50,50),C::ImageBlack,CSize(9,9)); c.show("rect 9"); };
 for(double k:{1.25,1.5,2.0,3.0}){ C::CleanUp(); g->m_dblRibbonImageScale=k; g->EnableRibbonImageScale(TRUE); all("scale"); }
 g->EnableRibbonImageScale(FALSE); C::CleanUp(); all("disabled scale"); g->EnableRibbonImageScale(TRUE); g->m_dblRibbonImageScale=2; g->m_bUseBuiltIn32BitIcons=FALSE; C::CleanUp(); all("scale 4bit"); g->m_dblRibbonImageScale=1; g->m_bUseBuiltIn32BitIcons=TRUE;
 C::CleanUp(); C::Size(); g->m_dblRibbonImageScale=2; { CSize s=C::Size(); printf("late %d\n",s.cx);} C::SetColor(C::ImageGray,RGB(1,2,3)); St("late setcolor"); g->m_dblRibbonImageScale=1;
 C::CleanUp(); CMFCToolBarImages::EnableRTL(TRUE); all("rtl"); C::SetColor(C::ImageGray,RGB(1,2,3)); c.fill(0xff00); C::Draw(&d,C::IdArrowLeft,CPoint(20,20)); c.show("black left"); c.fill(0xff00); C::Draw(&d,C::IdArrowLeft,CPoint(20,20),C::ImageGray); c.show("gray left"); C::SetColor(C::ImageBlack,RGB(4,4,4)); c.fill(0xff00); C::Draw(&d,C::IdArrowLeft,CPoint(20,20)); c.show("black left"); CMFCToolBarImages::EnableRTL(FALSE); C::CleanUp();
 for(int m=1;m<4;++m){ g->m_bIsBlackHighContrast=m&1; g->m_bIsWhiteHighContrast=m>>1; C::CleanUp(); all("contrast"); } g->m_bIsBlackHighContrast=g->m_bIsWhiteHighContrast=0;
 g->m_nBitsPerPixel=8; C::CleanUp(); all("8 bits");
 g->m_nBitsPerPixel=32; C::CleanUp(); puts("null dc"); C::Draw(0,Mx,CPoint(1,1)); puts("survived");
 fflush(stdout); TerminateProcess(GetCurrentProcess(),0);}
