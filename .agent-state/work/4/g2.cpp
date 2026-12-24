#include "o7.h"
TheApp app;
int main(){ NODWM START; char n[199]; auto&m=*new F7; Use(&m); m.OnUpdateSystemColors(); m.Fake(); m.ShowParts();
 for(UINT id:{(UINT)SC_CLOSE,(UINT)SC_RESTORE,(UINT)SC_MAXIMIZE,(UINT)SC_MINIMIZE,(UINT)SC_CONTEXTHELP,7u,(UINT)HTCLOSE,(UINT)HTMAXBUTTON}) for(int st=0;st<3;++st)for(int k=0;k<8;++k){ if((id!=SC_CLOSE)&&k>3)continue; if(id!=SC_CLOSE&&id!=SC_RESTORE&&st)continue; Pic(FMT("btn id%x state%d small%d act%d mdi%d",id,st,k&1,k>>1&1,k>>2),CRect(4,5,27,28),[&](CDC*d){m.DrawNcBtn(d,CRect(4,5,27,28),id,(CMFCVisualManager::AFX_BUTTON_STATE)st,k&1,k>>1&1,k>>2);}); }
 DONE }
