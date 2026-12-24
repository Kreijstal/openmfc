#include "o3.h"
#include <afxmenuimages.h>
CWinApp theApp;
int main(){ Start(); M3 m; m.Mark(); { Can c; CMenuImages::Draw(&c,CMenuImages::IdArrowDown,CRect(10,10,40,30)); c.Show(); } { Meta c; CMenuImages::Draw(&c,CMenuImages::IdArrowDown,CRect(10,10,40,30)); c.Done(); }
 for(int a=0;a<2;++a)for(int b=0;b<2;++b)for(int s=0;s<2;++s){ m.m_clrHighlight=a?0xffffff:0; m.m_clrHighlightMenuItem=b?0xffffff:0; m.m_bIsStandardWinXPTheme=s; Can c; printf("hl %d item %d std %d: sel %06lx nosel %06lx\n",a,b,s,m.OnFillCommandsListBackground(&c,CRect(10,10,40,30),1),m.OnFillCommandsListBackground(&c,CRect(10,10,40,30),0)); } Quit(); }
