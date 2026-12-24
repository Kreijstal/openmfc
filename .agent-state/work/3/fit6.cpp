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

typedef CDrawingManager D;
int main(){ Start(); srand(7); 
 { M3 m0; } M3 m; hn[0]="NULL"; Hooks();
#define X(n) G.push_back({#n,0});
 GCOL(X) GBR(X) GPEN(X)
#undef X
 AFX_GLOBAL_DATA&g=*GetGlobalData(); int only=GetEnvironmentVariableA("CASE",0,0)?atoi(getenv("CASE")):-1;
 int cs[]={0,1,2,3}; for(int th:cs){ m.theme=(M3::WinXpTheme)th; std::vector<Out> S; std::vector<std::string> in={"5","15","16","20","21","22","29","H0","H1","H2","H3","H4"};
  int hk[]={103823,203823,1803821,203822,153823};
  for(int k=0;k<60;++k){ for(auto&x:inSys)x=Rc(); for(auto&x:inTheme)x=Rc(); if(k%3==0)for(auto&x:inTheme)x=(x>>1)&0x7f7f7f; if(k%3==1)for(auto&x:inTheme)x|=0x808080; for(int h:hk)inHint[h]=Rc(); for(auto&x:G)x.second=Rc(); PutG(); g.m_nBitsPerPixel=32; m.OnUpdateSystemColors(); Out o=Get(m); o["tone"]=m.GetSmartDockingHighlightToneColor(); for(int j:{5,15,16,20,21,22,29})o[std::to_string(j)]=inTheme[j]; for(int j=0;j<5;++j)o["H"+std::to_string(j)]=inHint[hk[j]]; o["white"]=0xffffff; S.push_back(o); }
  printf("=== theme %d\n",th); std::vector<std::string> outs; for(auto&k:S[0]){ if(std::find(in.begin(),in.end(),k.first)!=in.end()||k.first=="white")continue; bool c=true,un=false; for(auto&s:S)if(s[k.first]!=S[0][k.first])c=false; if(k.first[0]=='g'&&k.first.substr(0,6)!="g.clrB"&&k.first.substr(0,6)!="g.brBa")continue; if(c){ printf(" %s const %06lx\n",k.first.c_str(),k.second); continue;} outs.push_back(k.first); }
  std::vector<std::string> cand=in; cand.push_back("white"); for(auto&o:outs)cand.push_back(o);
  auto col=[&](const std::string&n){ std::vector<COLORREF> v; for(auto&s:S)v.push_back(s[n]); return v; };
  std::map<std::string,std::vector<COLORREF>> V; for(auto&c:cand)V[c]=col(c);

  std::vector<std::vector<COLORREF>> seen; for(auto&c:in)seen.push_back(V[c]);
  // canonical order: the class's own colours by header order after the global ones
  std::vector<std::string> ord={"tone"}; std::vector<std::string> ordx={"g.clrBarFace","m_clrBarGradientLight","m_clrToolBarGradientLight","m_clrBarGradientDark","m_clrToolBarGradientDark","m_clrToolbarDisabled","m_clrToolBarGradientVertDark","m_clrCustomizeButtonGradientLight","m_clrCustomizeButtonGradientDark","m_clrToolBarBottomLine","m_clrTaskPaneGroupCaptionSpecDark","m_clrGripper","m_clrHighlightMenuItem","m_clrHighlightGradientLight","m_clrHighlightGradientDark","m_clrHighlightDnGradientLight","m_clrHighlightCheckedGradientDark","m_colorToolBarCornerTop","m_colorToolBarCornerBottom","m_penSeparator","m_penSeparatorLight","m_brFloatToolBarBorder","m_brTabBack","g.clrBarShadow","g.clrBarDkShadow","g.clrBarHilite","g.clrBarLight"};
  std::vector<std::string> prev=in; prev.push_back("white"); for(auto&k:S[0]){ if(k.first=="tone")continue; bool c=true; for(auto&x:S)if(x[k.first]!=S[0][k.first])c=false; if(!c&&!V.count(k.first)){ V[k.first]=col(k.first); } if(!c)prev.push_back(k.first); }
  for(auto&o:ord){ if(!V.count(o))continue; auto&T=V[o]; int found=0; auto test=[&](auto f){ for(size_t i=0;i<T.size();++i)if(f(i)!=T[i])return false; return true; };
   std::string eq; for(auto&c:prev)if(V[c]==T){ eq=c; break; } if(!eq.empty()){ printf(" %s = %s\n",o.c_str(),eq.c_str()); continue; }
   printf(" %s:",o.c_str());
   for(auto&c:prev){ auto&A=V[c]; for(int p=1;p<500&&found<6;++p)if(p!=100&&test([&](size_t i){return D::PixelAlpha(A[i],p);})){ printf(" PA(%s,%d)",c.c_str(),p); ++found; } }
   if(!found)for(auto&c:prev)for(auto&d:prev)if(c!=d&&found<4){ auto&A=V[c]; auto&B=V[d]; for(int p=1;p<100;++p)if(test([&](size_t i){return D::PixelAlpha(A[i],B[i],p);})){ printf(" MIX(%s,%s,%d)",c.c_str(),d.c_str(),p); ++found; } }
   if(0)for(auto&c:prev)for(auto&d:prev)if(found<4){ auto&A=V[c]; auto&B=V[d]; for(int l=10;l<=300;++l)for(int x=1;x<=6;++x)for(int y=1;y<=6;++y)if((x==1&&y==1)||x!=y)if(test([&](size_t i){return D::SmartMixColors(A[i],B[i],l/100.,x,y);})){ printf(" SM(%s,%s,%.2f,%d,%d)",c.c_str(),d.c_str(),l/100.,x,y); ++found; } }
   if(!found){ printf(" ??? samples"); for(int i=0;i<4;++i)printf(" %06lx",T[i]); }
   puts(""); prev.push_back(o); }
 }
 Quit(); }
