#include "rib.h"
#include <uxtheme.h>
TheApp app;
struct T:M{ using CMFCBaseVisualManager::m_hThemeToolTip; };
static int CALLBACK Raw(HDC,HANDLETABLE*,const ENHMETARECORD*r,int,LPARAM){ printf(" %lu:",r->iType); for(DWORD i=0;i<(r->nSize-8)/4&&i<12;++i)printf(" %lx",(long)r->dParm[i]); puts(""); return 1; }
void RawRec(const char*w,DrawFn f){ puts(w); CDC d; d.Attach(CreateEnhMetaFile(0,0,0,0)); f(&d); HENHMETAFILE m=CloseEnhMetaFile(d.Detach()); EnumEnhMetaFile(0,m,(ENHMFENUMPROC)Raw,0,0); }
int main(){ START; static M m; Watch(&m); char n[199]; const CRect r(10,12,40,31); COLORREF a,b; auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP,CRect(0,0,300,200)); KnownColors();
 RawRec("cmdlist",[&](CDC*d){m.OnFillCommandsListBackground(d,r,1);}); RawRec("check2",[&](CDC*d){m.OnDrawCheckBoxEx(d,r,2,0,0,1);}); RawRec("focus",[&](CDC*d){d->DrawFocusRect(r);}); RawRec("rarely",[&](CDC*d){m.OnHighlightRarelyUsedMenuItems(d,r);});
 HANDLE&h=((T&)m).m_hThemeToolTip; printf("theme %d active %d\n",h!=0,IsThemeActive()); HANDLE s=h; h=0; a=1;b=2; S("tip no theme", m.OnFillToolTip(d,0,r,a,b)); printf("%s %s\n",N(a).c_str(),N(b).c_str()); { RBtn e; for(int i=0;i<8;i+=4){ Flags(e,i); S(FMT("keytip no theme %d",i), m.OnDrawRibbonKeyTip(d,&e,r,L"q")); } S("keytip long", m.OnDrawRibbonKeyTip(d,&e,r,L"&Ab\nc")); } h=s;
 { CMFCToolTipInfo t; for(UINT ty:{0u,1u,2u,3u,4u,(UINT)-1}){ memset(&t,0x33,sizeof t); int ret=m.GetToolTipInfo(t,ty); printf("info %d ret %d:",ty,ret); for(int i=0;i<sizeof(t)/4;++i)printf(" %x",((int*)&t)[i]); puts(""); } }
 for(int bpp:{4,8,16,24}) for(int bl=0;bl<2;++bl)for(int wh=0;wh<2;++wh){ AFX_GLOBAL_DATA&g=*GetGlobalData(); g.m_nBitsPerPixel=bpp; g.m_bIsBlackHighContrast=bl; g.m_bIsWhiteHighContrast=wh; auto&btn=*new CMFCToolBarButton(1,-1,L"x"); btn.m_nStyle=TBBS_CHECKED; char q[50]; sprintf(q,"bpp%d black%d white%d",bpp,bl,wh);
  S(FMT("fill %s",q), m.OnFillButtonInterior(d,&btn,r,M::ButtonsIsPressed)); S(FMT("rarely %s",q), m.OnHighlightRarelyUsedMenuItems(d,r)); { RBtn e; e.m_rect=r; e.m_bIsChecked=1; S(FMT("ribfill %s",q), m.OnFillRibbonButton(d,&e)); } S(FMT("colorbox %s",q), m.OnDrawRibbonColorPaletteBox(d,0,0,RGB(7,77,7),r,1,1,1,0,0)); S(FMT("scroll %s",q), m.OnDrawScrollButtons(d,r,1,0,1)); { REdit e; e.m_rect=r; e.m_rectCommand=r; S(FMT("edit %s",q), m.OnFillRibbonButton(d,&e)); } S(FMT("progress %s",q), m.OnDrawStatusBarProgress(d,0,r,10,4,RGB(1,1,1),RGB(200,2,2),RGB(3,3,3),0)); S(FMT("menushadow %s",q), m.OnDrawMenuShadow(d,r,CRect(0,0,0,0),6,100,50,0,0,0)); S(FMT("arrow %s",q), m.OnDrawMenuArrowOnCustomizeList(d,r,1)); }
 DONE }
