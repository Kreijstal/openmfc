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
int main(){ Start(); srand(5); for(auto&x:inSys)x=Rc(); for(auto&x:inTheme)x=Rc();
 { M3 m0; hn[m0.m_hThemeWindow]="Window"; } 
 M3 m; hn[m.m_hThemeWindow]="Window"; hn[m.m_hThemeButton]="Button"; hn[0]="NULL"; Hooks();
#define X(n) G.push_back({#n,Rc()});
 GCOL(X) GBR(X) GPEN(X)
#undef X
 AFX_GLOBAL_DATA&g=*GetGlobalData();
 struct C{ int def,th,depth,hc,glob; } cs[]={{1,1,32,0,0},{1,2,32,0,0},{1,3,32,0,0},{1,0,32,0,0},{1,-1,32,0,0},{0,1,32,0,0},{1,1,8,0,0},{1,1,32,1,0},{1,1,32,2,0},{1,0,8,0,0},{1,0,32,1,0},{1,0,32,2,0}};
 for(auto&c:cs){ m.theme=(M3::WinXpTheme)c.th; if(m.IsDefaultWinXPColorsEnabled()!=c.def)m.SetDefaultWinXPColors(c.def); g.m_nBitsPerPixel=c.depth; 
  auto run=[&]{ PutG(); g.m_nBitsPerPixel=c.depth; g.m_bIsBlackHighContrast=c.hc==1; g.m_bIsWhiteHighContrast=c.hc==2; m.OnUpdateSystemColors(); return Get(m); };
  printf("=== default %d theme %d depth %d hc %d\n",c.def,c.th,c.depth,c.hc); logCalls=true; Out base=run(); logCalls=false; printf(" now theme %d std %d depth %d hc %d %d\n",m.m_WinXPTheme,m.m_bIsStandardWinXPTheme,g.m_nBitsPerPixel,g.m_bIsBlackHighContrast,g.m_bIsWhiteHighContrast);
  std::map<std::string,std::string> dep; auto cmp=[&](std::string nm){ Out o=run(); for(auto&k:base)if(o[k.first]!=k.second)dep[k.first]+=" "+nm; };
  for(int i=0;i<31;++i){ auto s=inSys[i]; inSys[i]=s^0x5a3c69; cmp("sys"+std::to_string(i)); inSys[i]=s; s=inTheme[i]; inTheme[i]=s^0x5a3c69; cmp("th"+std::to_string(i)); inTheme[i]=s; }
  for(auto&h:inHint){ auto s=h.second; h.second=s^0x5a3c69; cmp("hint"+std::to_string(h.first)); h.second=s; }
  for(auto&h:G){ auto s=h.second; h.second=s^0x5a3c69; cmp("g."+h.first); h.second=s; }
  for(auto&k:base){ if(k.first[0]=='g'){ bool same=false; for(auto&h:G)if("g."+h.first==k.first&&h.second==k.second)same=true; if(same)continue; } printf(" %s=%06lx <-%s\n",k.first.c_str(),k.second,dep[k.first].c_str()); }
 }
 Quit(); }
