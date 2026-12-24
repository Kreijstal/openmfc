#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxcmn.h>
#include <afxcontrolbars.h>
#include <afxvisualmanageroffice2003.h>
#include <uxtheme.h>
#include <cstdio>
#include <algorithm>
#include <cstdlib>
#include <vector>
#include <map>
#include <string>
typedef CMFCVisualManagerOffice2003 B3;
#define PALETTE(X) X(m_clrBarGradientDark) X(m_clrBarGradientLight) X(m_clrToolBarGradientDark) X(m_clrToolBarGradientLight) X(m_clrToolbarDisabled) X(m_clrToolBarGradientVertLight) X(m_clrToolBarGradientVertDark) X(m_clrCustomizeButtonGradientDark) X(m_clrCustomizeButtonGradientLight) X(m_clrToolBarBottomLine) X(m_colorToolBarCornerTop) X(m_colorToolBarCornerBottom) X(m_clrHighlightMenuItem) X(m_clrHighlightGradientLight) X(m_clrHighlightGradientDark) X(m_clrHighlightDnGradientLight) X(m_clrHighlightDnGradientDark) X(m_clrHighlightCheckedGradientLight) X(m_clrHighlightCheckedGradientDark) X(m_clrCaptionBarGradientLight) X(m_clrCaptionBarGradientDark) X(m_clrTaskPaneGradientDark) X(m_clrTaskPaneGradientLight) X(m_clrTaskPaneGroupCaptionDark) X(m_clrTaskPaneGroupCaptionLight) X(m_clrTaskPaneGroupCaptionSpecDark) X(m_clrTaskPaneGroupCaptionSpecLight) X(m_clrTaskPaneGroupAreaLight) X(m_clrTaskPaneGroupAreaDark) X(m_clrTaskPaneGroupAreaSpecLight) X(m_clrTaskPaneGroupAreaSpecDark) X(m_clrTaskPaneGroupBorder) X(m_clrBarBkgnd) X(m_clrMenuRarelyUsed) X(m_clrMenuLight) X(m_clrInactiveTabText) X(m_clrHighlight) X(m_clrHighlightDn) X(m_clrHighlightChecked) X(m_clrPressedButtonBorder) X(m_clrSeparator) X(m_clrPaneBorder) X(m_clrMenuBorder) X(m_clrMenuItemBorder) X(m_clrMenuShadowBase)
#define BRUSHES(X) X(m_brGripperHorz) X(m_brGripperVert) X(m_brBarBkgnd) X(m_brMenuRarelyUsed) X(m_brMenuLight) X(m_brTabBack) X(m_brHighlight) X(m_brHighlightDn) X(m_brHighlightChecked) X(m_brFloatToolBarBorder) X(m_brTearOffCaption) X(m_brFace)
#define PENS(X) X(m_penSeparator) X(m_penMenuItemBorder) X(m_penBottomLine) X(m_penSeparatorLight) X(m_penTaskPaneGroupBorder)
#define GCOL(X) X(clrBtnFace) X(clrBtnShadow) X(clrBtnHilite) X(clrBtnText) X(clrWindowFrame) X(clrBtnDkShadow) X(clrBtnLight) X(clrGrayedText) X(clrHilite) X(clrTextHilite) X(clrHotLinkNormalText) X(clrHotLinkHoveredText) X(clrHotLinkVisitedText) X(clrBarWindow) X(clrBarFace) X(clrBarShadow) X(clrBarHilite) X(clrBarDkShadow) X(clrBarLight) X(clrBarText) X(clrWindow) X(clrWindowText) X(clrCaptionText) X(clrMenuText) X(clrActiveCaption) X(clrInactiveCaption) X(clrInactiveCaptionText) X(clrActiveCaptionGradient) X(clrInactiveCaptionGradient) X(clrActiveBorder) X(clrInactiveBorder)
#define GBR(X) X(brBtnFace) X(brHilite) X(brLight) X(brBlack) X(brActiveCaption) X(brInactiveCaption) X(brWindow) X(brBarFace)
#define GPEN(X) X(penHilite) X(penBarFace) X(penBarShadow)
inline std::map<COLORREF,std::string> names;
inline std::string N(COLORREF c){ auto i=names.find(c); if(i!=names.end())return i->second; char b[32]; if(c==CLR_INVALID)return "none"; sprintf(b,"%06lx",c); return b; }
inline COLORREF BC(HGDIOBJ h){ LOGBRUSH l{}; if(!h)return CLR_INVALID; if(!GetObject(h,sizeof l,&l))return 0xdead; return l.lbStyle==BS_SOLID?l.lbColor:0xbad0000|l.lbStyle; }
inline COLORREF PC(HGDIOBJ h){ LOGPEN l{}; if(!h)return CLR_INVALID; if(!GetObject(h,sizeof l,&l))return 0xdead; return l.lopnColor; }
struct M3:B3{
#define X(n) using B3::n;
  PALETTE(X) BRUSHES(X) PENS(X) X(m_clrGripper) X(m_WinXPTheme) X(m_bIsStandardWinXPTheme) X(m_hThemeWindow) X(m_hThemeButton) X(m_bDrawLastTabLine) X(m_bConnectMenuToParent)
  X(m_nGroupCaptionHorzOffset) X(m_nGroupCaptionVertOffset) X(m_nTasksIconHorzOffset) X(m_nGroupCaptionHeight) X(m_nMenuShadowDepth) X(m_bEnableToolbarButtonFill)
  using CMFCVisualManagerOfficeXP::OnDrawMenuShadow; using CMFCVisualManagerOfficeXP::GetHighlightedMenuItemTextColor;
#undef X
  COLORREF& XPGrip(){ return CMFCVisualManagerOfficeXP::m_clrGripper; }
  WinXpTheme theme=WinXpTheme_None; int asked=0; bool useOwn=true;
  WinXpTheme GetStandardWindowsTheme() override { ++asked; return useOwn?theme:B3::GetStandardWindowsTheme(); }
  // the pressed gripper colour of the base is hidden by the class's own
  void Dump(const char*t){ printf("[%s] theme %d std %d\n",t,(int)m_WinXPTheme,m_bIsStandardWinXPTheme);
#define X(n) printf(" %s=%s\n",#n,N(n).c_str());
   PALETTE(X) X(m_clrGripper) printf(" XP::m_clrGripper=%s\n",N(CMFCVisualManagerOfficeXP::m_clrGripper).c_str());
#undef X
#define X(n) printf(" %s=%s\n",#n,N(BC(n.m_hObject)).c_str());
   BRUSHES(X)
#undef X
#define X(n) printf(" %s=%s\n",#n,N(PC(n.m_hObject)).c_str());
   PENS(X)
#undef X
  }
  void Handles(){ struct{const char*n;HTHEME h;}a[]={{"Window",m_hThemeWindow},{"Button",m_hThemeButton},{"ToolBar",m_hThemeToolBar},{"Rebar",m_hThemeRebar},{"ComboBox",m_hThemeComboBox},{"Header",m_hThemeHeader},{"Tab",m_hThemeTab},{"StartPanel",m_hThemeStartPanel},{"ExplorerBar",m_hThemeExplorerBar},{"TaskBand",m_hThemeTaskBand},{"TaskBar",m_hThemeTaskBar},{"StatusBar",m_hThemeStatusBar}}; printf("H"); for(auto&x:a)printf(" %s=%p",x.n,x.h); printf(" asked %d\n",asked); }
  void Mark(){ AFX_GLOBAL_DATA&g=*GetGlobalData(); int k=0; names.clear(); auto mk=[&](const char*n,int r){ ++k; COLORREF c=RGB(k*3%256,r,k*7%256); names[c]=n; return c; };
#define X(n) n=mk(#n,101);
   PALETTE(X) X(m_clrGripper) CMFCVisualManagerOfficeXP::m_clrGripper=mk("XPgripper",101);
#undef X
#define X(n) n.DeleteObject(); n.CreateSolidBrush(mk(#n,102));
   BRUSHES(X)
#undef X
#define X(n) n.DeleteObject(); n.CreatePen(PS_SOLID,1,mk(#n,103));
   PENS(X)
#undef X
#define X(n) g.n=mk(#n,104);
   GCOL(X)
#undef X
#define X(n) g.n.DeleteObject(); g.n.CreateSolidBrush(mk(#n,105));
   GBR(X)
#undef X
#define X(n) g.n.DeleteObject(); g.n.CreatePen(PS_SOLID,1,mk(#n,106));
   GPEN(X)
#undef X
  }
};
inline int CALLBACK RecP(HDC,HANDLETABLE*,const ENHMETARECORD*r,int,LPARAM){ const DWORD*p=r->dParm; auto R=[&](int i){ printf(" (%ld,%ld,%ld,%ld)",(long)p[i],(long)p[i+1],(long)p[i+2],(long)p[i+3]);};
 switch(r->iType){
 case EMR_HEADER: case EMR_EOF: case EMR_GDICOMMENT: return 1;
 case EMR_CREATEPEN: printf("  pen%lu %s st%lu w%ld\n",p[0],N(p[4]).c_str(),p[1],(long)p[2]); return 1;
 case EMR_CREATEBRUSHINDIRECT: printf("  brush%lu st%lu %s\n",p[0],p[1],N(p[2]).c_str()); return 1;
 case EMR_SELECTOBJECT: printf("  sel %lx\n",p[0]); return 1; case EMR_DELETEOBJECT: printf("  del %lu\n",p[0]); return 1;
 case EMR_SETBKCOLOR: printf("  bk %s\n",N(p[0]).c_str()); return 1; case EMR_SETTEXTCOLOR: printf("  text %s\n",N(p[0]).c_str()); return 1;
 case EMR_MOVETOEX: printf("  move %ld,%ld\n",(long)p[0],(long)p[1]); return 1; case EMR_LINETO: printf("  line %ld,%ld\n",(long)p[0],(long)p[1]); return 1;
 case EMR_SETPIXELV: printf("  pixel %ld,%ld %s\n",(long)p[0],(long)p[1],N(p[2]).c_str()); return 1;
 case EMR_BITBLT: printf("  blt"); R(0); printf(" at %ld,%ld %ldx%ld rop%lx\n",(long)p[4],(long)p[5],(long)p[6],(long)p[7],p[8]); if(p[19]){ unsigned h=0; const BYTE*b=(const BYTE*)r; for(DWORD i=p[21];i<p[21]+p[22]&&i<r->nSize;++i)h=h*31+b[i]; printf("   bits %08x\n",h);} return 1;
 case EMR_EXTTEXTOUTW: { auto*t=(const EMREXTTEXTOUTW*)r; printf("  textout %ld,%ld opt%lx (%ld,%ld,%ld,%ld) '%.*ls'\n",(long)t->emrtext.ptlReference.x,(long)t->emrtext.ptlReference.y,t->emrtext.fOptions,(long)t->emrtext.rcl.left,(long)t->emrtext.rcl.top,(long)t->emrtext.rcl.right,(long)t->emrtext.rcl.bottom,(int)t->emrtext.nChars,(const wchar_t*)((const BYTE*)r+t->emrtext.offString)); return 1; }
 case EMR_GRADIENTFILL: { printf("  gradient"); R(0); DWORD nv=p[4]; printf(" v%lu t%lu m%lu",nv,p[5],p[6]); auto*v=(const TRIVERTEX*)(p+7); for(DWORD i=0;i<nv&&i<8;++i) printf(" [%ld,%ld %s]",(long)v[i].x,(long)v[i].y,N(RGB(v[i].Red>>8,v[i].Green>>8,v[i].Blue>>8)).c_str()); puts(""); return 1; }
 }
 DWORD n=(r->nSize-8)/4; printf("  #%lu:",r->iType); if(n<=24)for(DWORD i=0;i<n;++i)printf(" %ld",(long)p[i]); else { unsigned h=0; for(DWORD i=0;i<n;++i)h=h*31+p[i]; printf(" n%lu h%08x",n,h);} puts(""); return 1; }
struct Meta:CDC{ Meta(){ Attach(CreateEnhMetaFile(0,0,0,0)); } void Done(){ HENHMETAFILE f=CloseEnhMetaFile(Detach()); EnumEnhMetaFile(0,f,(ENHMFENUMPROC)RecP,0,0); DeleteEnhMetaFile(f);} };
enum{ CW=120, CH=80 };
struct Can:CDC{ DWORD*bits; HBITMAP bm; HGDIOBJ old; Can(){ BITMAPINFO i{}; i.bmiHeader={sizeof(BITMAPINFOHEADER),CW,-CH,1,32,BI_RGB}; CreateCompatibleDC(0); bm=::CreateDIBSection(m_hDC,&i,0,(void**)&bits,0,0); old=::SelectObject(m_hDC,bm); Clear(); }
 ~Can(){ ::SelectObject(m_hDC,old); ::DeleteObject(bm); }
 void Clear(){ GdiFlush(); for(int i=0;i<CW*CH;++i)bits[i]=0xff00ff; } COLORREF At(int x,int y){ GdiFlush(); DWORD v=bits[y*CW+x]; return RGB(BYTE(v>>16),BYTE(v>>8),BYTE(v)); }
 unsigned Hash(){ GdiFlush(); unsigned h=0; for(int i=0;i<CW*CH;++i)h=h*16777619^(bits[i]&0xffffff); return h; }
 // run length text of the painted rows, equal rows joined
 void Show(){ std::string last; int from=0; auto fl=[&](int y){ if(!last.empty())printf("   y%d-%d: %s\n",from,y-1,last.c_str()); }; for(int y=0;y<CH;++y){ std::string s; for(int x=0;x<CW;){ COLORREF c=At(x,y); int e=x; while(e<CW&&At(e,y)==c)++e; if(c!=RGB(255,0,255)){ char b[24]; sprintf(b,"%d+%d ",x,e-x); s+=b+N(c)+"; "; } x=e; } if(s!=last){ fl(y); last=s; from=y; } } fl(CH); }
};
extern CWinApp theApp;
inline void Start(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); }
inline void Quit(){ TerminateProcess(GetCurrentProcess(),0); }
