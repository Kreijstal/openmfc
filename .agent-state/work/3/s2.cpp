#include "o3.h"
CWinApp theApp;
int main(){ Start(); M3 m; AFX_GLOBAL_DATA&g=*GetGlobalData(); for(int b:{32,8,99,98})for(int gl=0;gl<2;++gl)for(int d=0;d<2;++d)for(int t=-1;t<5;++t){ g.m_nBitsPerPixel=b>=98?32:b; g.m_bIsBlackHighContrast=b==99; g.m_bIsWhiteHighContrast=b==98; M3::m_bUseGlobalTheme=gl; M3::m_bDefaultWinXPColors=d; m.theme=(M3::WinXpTheme)t; m.OnUpdateSystemColors(); printf("b%d global%d default%d theme%d -> %d std%d\n",b,gl,d,t,(int)m.m_WinXPTheme,m.m_bIsStandardWinXPTheme); } puts("END"); Quit(); }
