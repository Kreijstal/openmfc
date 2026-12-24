#include "o3.h"
#include "hook.h"
CWinApp theApp;
typedef std::map<std::string,COLORREF> Out;
static Out Get(M3&m){ Out o; AFX_GLOBAL_DATA&g=*GetGlobalData();
#define X(n) o[#n]=m.n;
 PALETTE(X) X(m_clrGripper) o["XP::grip"]=m.XPGrip();
#undef X
#define X(n) o[#n]=BC(m.n.m_hObject);
 BRUSHES(X)
#undef X
#define X(n) o[#n]=PC(m.n.m_hObject);
 PENS(X)
#undef X
#define X(n) o["g." #n]=g.n;
 GCOL(X)
#undef X
#define X(n) o["g." #n]=BC(g.n.m_hObject);
 GBR(X)
#undef X
#define X(n) o["g." #n]=PC(g.n.m_hObject);
 GPEN(X)
#undef X
 return o; }
std::vector<std::pair<std::string,COLORREF>> G;
static void PutG(){ AFX_GLOBAL_DATA&g=*GetGlobalData(); int i=0;
#define X(n) g.n=G[i++].second;
 GCOL(X)
#undef X
#define X(n) g.n.DeleteObject(); g.n.CreateSolidBrush(G[i++].second);
 GBR(X)
#undef X
#define X(n) g.n.DeleteObject(); g.n.CreatePen(PS_SOLID,1,G[i++].second);
 GPEN(X)
#undef X
}
static COLORREF Rc(){ return RGB(rand()&255,rand()&255,rand()&255); }


struct B:M3{ int mode=0; COLORREF base=0; 
 COLORREF GetBaseThemeColor()override{ COLORREF r=M3::GetBaseThemeColor(); if(mode==9)printf(" base->%06lx std %d\n",r,m_bIsStandardWinXPTheme); return mode==1?base:r; }
 COLORREF GetWindowColor()const override{ return mode==2?base:M3::GetWindowColor(); }
 void ModifyGlobalColors()override{ if(mode!=3)M3::ModifyGlobalColors(); } };
static BOOL WINAPI hNo(){ return FALSE; }
static HRESULT WINAPI hFail(HTHEME,int,int,int,COLORREF*){ return E_FAIL; }
int main(){ Start(); srand(7); { M3 m0; } B m; Hooks(); AFX_GLOBAL_DATA&g=*GetGlobalData(); 
#define X(n) G.push_back({#n,0});
 GCOL(X) GBR(X) GPEN(X)
#undef X
 for(auto&x:G)x.second=Rc(); for(auto&x:inSys)x=Rc(); for(auto&x:inTheme)x=Rc(); int hk[]={103823,203823,1803821,203822,153823}; for(int h:hk)inHint[h]=Rc();
 auto run=[&](int d=32){ PutG(); g.m_nBitsPerPixel=d; m.OnUpdateSystemColors(); return Get(m); };
 auto diff=[&](const char*t,Out&a,Out&b){ printf(" %s:",t); int n=0; for(auto&k:a)if(b[k.first]!=k.second){ if(++n<40)printf(" %s %06lx>%06lx",k.first.c_str(),k.second,b[k.first]); } puts(""); };
 for(int th:{0,1,2,3}){ m.theme=(M3::WinXpTheme)th; printf("== theme %d 29=%06lx 15=%06lx 5=%06lx\n",th,inTheme[29],inTheme[15],inTheme[5]); m.mode=9; Out a=run(); m.mode=0;
  B3::SetUseGlobalTheme(0); Out b=run(); diff("global 0",a,b); B3::SetUseGlobalTheme(1); m.mode=1; m.base=0x123456; b=run(); diff("base",a,b); m.mode=2; b=run(); diff("window",a,b); m.mode=3; b=run(); diff("no modify",a,b); m.mode=0; printf(" toolbar disabled etc: base %06lx win %06lx smart %06lx group %06lx grouptext %06lx\n",m.GetBaseThemeColor(),m.GetWindowColor(),m.GetSmartDockingHighlightToneColor(),m.GetPropertyGridGroupColor(0),m.GetPropertyGridGroupTextColor(0)); COLORREF p=1,q=2; m.GetSmartDockingBaseGuideColors(p,q); printf(" guide %s=%06lx %06lx disabled %06lx menuitem %06lx\n","",p,q,m.GetToolbarDisabledColor(),m.GetHighlightMenuItemColor()); }
 puts("themes gone"); HookFn(L"uxtheme","IsThemeActive",(void*)hNo); HookFn(L"uxtheme","IsAppThemed",(void*)hNo); logCalls=true; for(int th:{0,1}){ m.theme=(M3::WinXpTheme)th; Out a=run(); printf(" theme %d handles %p %p std %d thm %d\n",th,m.m_hThemeWindow,m.m_hThemeButton,m.m_bIsStandardWinXPTheme,m.m_WinXPTheme); for(auto&k:a)if(k.first[0]=='m'&&k.first[2]=='c')printf(" %s=%06lx\n",k.first.c_str(),k.second); }
 Quit(); }
