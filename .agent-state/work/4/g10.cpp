#include "o7.h"
#include <uxtheme.h>
#include <vssym32.h>
#pragma comment(lib,"uxtheme")
TheApp app;
int main(){ START; char n[199]; auto&w=*new CMFCVisualManagerWindows7; Use(&w); w.OnUpdateSystemColors(); const CRect r(10,10,33,33); HTHEME th=OpenThemeData(GetDesktopWindow(),L"WINDOW"); printf("theme %d\n",th!=0);
 std::map<unsigned,std::string> known; auto hash=[&](DrawFn f){ return Pixels(f); }; known[hash([](CDC*){})]="nothing";
 for(int p=1;p<=25;++p)for(int s=1;s<=5;++s){ unsigned h=hash([&](CDC*d){ DrawThemeBackground(th,d->m_hDC,p,s,CRect(r),0); }); if(!known.count(h))known[h]=FMT("part%d state%d",p,s); }
 for(UINT id:{(UINT)SC_CLOSE,(UINT)SC_RESTORE,(UINT)SC_MAXIMIZE,(UINT)SC_MINIMIZE,(UINT)SC_CONTEXTHELP})for(int st=0;st<3;++st)for(int k=0;k<8;++k){ unsigned h=hash([&](CDC*d){ w.DrawNcBtn(d,r,id,(CMFCVisualManager::AFX_BUTTON_STATE)st,k&1,k>>1&1,k>>2); }); printf("id%x st%d small%d act%d mdi%d: %s\n",id,st,k&1,k>>1&1,k>>2,known.count(h)?known[h].c_str():FMT("?%08x",h)); }
 { CRect q(10,5,100,28); S("rec close", w.DrawNcBtn(d,r,SC_CLOSE,(CMFCVisualManager::AFX_BUTTON_STATE)0,0,1,0)); }
 DONE }
