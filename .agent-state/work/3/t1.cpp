#include "ob.h"
App app; struct G : AFX_GLOBAL_DATA { static void Go() { printf("text %d scale %d on %d font %d size %d h %d\n", (int)offsetof(G, m_nTextHeightHorz), (int)offsetof(G, m_dblRibbonImageScale), (int)offsetof(G, m_bIsRibbonImageScale), (int)offsetof(G, fontRegular), (int)sizeof(AFX_GLOBAL_DATA), GetGlobalData()->GetTextHeight()); } };
int main() { Init(); G::Go(); DONE; }
