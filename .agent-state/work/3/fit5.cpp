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
int main(){ Start(); srand(7); { M3 m0; } M3 m; Hooks(); AFX_GLOBAL_DATA&g=*GetGlobalData(); 
#define X(n) G.push_back({#n,0x808080});
 GCOL(X) GBR(X) GPEN(X)
#undef X
 auto show=[&](COLORREF a,const char*o){ PutG(); g.m_nBitsPerPixel=32; m.OnUpdateSystemColors(); Out r=Get(m); COLORREF b=r[o]; double h,s,l; D::RGBtoHSL(a,&h,&s,&l); double h2,s2,l2; D::RGBtoHSL(b,&h2,&s2,&l2); double v,v2,sv,sv2; D::RGBtoHSV(a,&h,&sv,&v); D::RGBtoHSV(b,&h2,&sv2,&v2); printf(" %3d %3d %3d -> %3d %3d %3d  hsl %.4f %.3f %.3f -> %.4f %.3f %.3f  sv %.3f %.3f -> %.3f %.3f\n",GetRValue(a),GetGValue(a),GetBValue(a),GetRValue(b),GetGValue(b),GetBValue(b),h,s,l,h2,s2,l2,sv,v,sv2,v2); };

 m.theme=(M3::WinXpTheme)3; COLORREF t[][3]={{0x808080,0x808080,0x808080},{0x404040,0x808080,0x808080},{0x808080,0x404040,0x808080},{0x808080,0x808080,0x404040},{0xff,0x808080,0x808080},{0x808080,0xff,0x808080},{0x808080,0x808080,0xff},{0x4060a0,0x4060a0,0x4060a0},{0xffffff,0xffffff,0xffffff},{0x404040,0xffffff,0xffffff},{0x404040,0x404040,0xffffff},{0xff,0xffffff,0xffffff},{0xffffff,0xff,0xffffff},{0xff,0xff,0xffffff},{0x80,0x8000,0x800000},{0xff,0xff,0xff}};
 for(auto&c:t){ inTheme[29]=c[0]; inTheme[15]=c[1]; inTheme[5]=c[2]; inTheme[20]=rand(); printf("%06lx %06lx %06lx:",c[0],c[1],c[2]); show(c[0],"g.clrBarFace"); printf("    dark %06lx light %06lx\n",m.m_clrToolBarGradientDark,m.m_clrBarGradientLight); }
 Quit(); }
