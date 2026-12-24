#include "o3.h"
#include <afxribbonslider.h>
CWinApp theApp;
struct D5:M3{ void OnFillHighlightedArea(CDC*d,CRect r,CBrush*b,CMFCToolBarButton*p)override{ printf("  >OnFillHighlightedArea (%d,%d,%d,%d)\n",r.left,r.top,r.right,r.bottom); M3::OnFillHighlightedArea(d,r,b,p); }
 COLORREF RibbonCategoryColorToRGB(AFX_RibbonCategoryColor c)override{ printf("  >ColorToRGB %d\n",(int)c); return M3::RibbonCategoryColorToRGB(c); }
 void GetRibbonSliderColors(CMFCRibbonSlider*p,BOOL a,BOOL b,BOOL c,COLORREF&l,COLORREF&f)override{ printf("  >GetRibbonSliderColors %d %d %d\n",a,b,c); M3::GetRibbonSliderColors(p,a,b,c,l,f); } };
template<class B>struct El:B{ using B::B; void Set(int h,int p,int d,int dr,int c,int f){ this->m_bIsHighlighted=h;this->m_bIsPressed=p;this->m_bIsDisabled=d;this->m_bIsDroppedDown=dr;this->m_bIsChecked=c;this->m_bIsFocused=f; } void Place(CRect r){ this->SetRect(r); this->m_bQuickAccessMode=FALSE; Set(0,0,0,0,0,0);} };
struct TB:CMFCRibbonBaseElement{ AFX_RibbonCategoryColor color=AFX_CategoryColor_None; BOOL trunc=0; int full=0; CSize GetRegularSize(CDC*)override{return CSize(0,0);} void OnDraw(CDC*)override{} };
struct Tab:El<TB>{ operator CMFCRibbonTab*(){ return (CMFCRibbonTab*)(CMFCRibbonBaseElement*)this; } };
struct Cap:El<CMFCRibbonButton>{ AFX_RibbonCategoryColor color=AFX_CategoryColor_None; UINT ctx=0; int right=0; operator CMFCRibbonContextCaption*(){ return (CMFCRibbonContextCaption*)(CMFCRibbonButton*)this; } };
struct Pane:El<CMFCRibbonStatusBarPane>{ using El::El; void Ext(int a,int b){m_bIsExtended=a;m_bIsStatic=b;} };
struct Bar:CMFCRibbonBar{ void Hide(DWORD f){m_dwHideFlags=f;} void Trunc(int r){m_nTabTruncateRatio=r;} };
struct Grp:CMFCRibbonButtonsGroup{ };
struct Dummy{};
#define GO(txt,...) do{ printf("%s\n",txt); COLORREF rr=0; Guard([&]{ Meta d; d.SetTextColor(0x777); rr=(COLORREF)(m.__VA_ARGS__); d.Done(); }); if(rr!=0)printf("  ret %s\n",N(rr).c_str()); }while(0)
int main(){ Start(); D5 m; m.Mark(); Setup(m); int P=getenv("PART")?atoi(getenv("PART")):0; srand(7); char b[200]; auto T=[&](const char*f,CRect r,int a=0,int e=0,int h=0,int k=0,int l=0){ sprintf(b,"%s (%d,%d,%d,%d) %d %d %d %d %d",f,r.left,r.top,r.right,r.bottom,a,e,h,k,l); return b; };
 std::vector<CRect> rs={CRect(10,10,40,30),CRect(10,10,21,31),CRect(10,10,20,31),CRect(5,6,6,7),CRect(5,5,5,5)}; for(int i=0;i<6;++i){ int x=rand()%40,y=rand()%30; rs.push_back(CRect(x,y,x+rand()%60+1,y+rand()%35+1)); }
 CMFCRibbonSlider sl;
 if(P==0){ for(auto r:rs){ GO(T("Channel",r),OnDrawRibbonSliderChannel(&d,&sl,r),0); GO(T("Channel null",r),OnDrawRibbonSliderChannel(&d,0,r),0);
   for(int s=0;s<8;++s){ GO(T("Thumb hot pr dis",r,s&1,(s>>1)&1,s>>2),OnDrawRibbonSliderThumb(&d,&sl,r,s&1,(s>>1)&1,s>>2),0); for(int z=0;z<2;++z) GO(T("Zoom out hot pr dis",r,z,s&1,(s>>1)&1,s>>2),OnDrawRibbonSliderZoomButton(&d,&sl,r,z,s&1,(s>>1)&1,s>>2),0); }
   GO(T("Progress",r),OnDrawRibbonProgressBar(&d,0,r,CRect(r.left,r.top,r.left+5,r.bottom),0),0); GO(T("Progress inf",r),OnDrawRibbonProgressBar(&d,0,r,CRect(0,0,0,0),1),0); GO(T("Progress inf chunk",r),OnDrawRibbonProgressBar(&d,0,r,CRect(r.left+4,r.top,r.left+12,r.bottom),1),0); GO(T("Group",r),OnDrawRibbonButtonsGroup(&d,0,r)); CMFCRibbonButtonsGroup g; GO(T("Group obj",r),OnDrawRibbonButtonsGroup(&d,&g,r)); } }
 if(P==1){ Pane p(5,L"Pane"); GO("Pane null",OnDrawRibbonStatusBarPane(&d,0,0)); for(auto r:rs) for(int s=0;s<64;++s){ p.Place(r); p.Set(s&1,(s>>1)&1,(s>>2)&1,0,(s>>3)&1,0); p.Ext((s>>4)&1,s>>5); GO(T("Pane hot pr dis chk ext",r,s&1,(s>>1)&1,(s>>2)&1,(s>>3)&1,s>>4),OnDrawRibbonStatusBarPane(&d,0,&p)); } }
 if(P==2){ Bar bar; auto*pl=bar.AddCategory(L"Plain",0,0); CMFCRibbonCategory*cx[8]; for(int i=0;i<8;++i)cx[i]=bar.AddContextCategory(L"C",L"T",20+i,(AFX_RibbonCategoryColor)i,0,0); Tab t; 
   for(auto r:rs) for(int c=-1;c<8;c+=(r==rs[0]?1:3)) for(int s=0;s<16;++s) for(int f=0;f<4;++f){ if(c>1&&s>3&&f)continue; t.Place(r); t.Set(s&1,(s>>1)&1,0,(s>>2)&1,0,s>>3); t.SetParentCategory(c<0?pl:cx[c]); t.color=(AFX_RibbonCategoryColor)((c+3)%8); bar.Hide(f==1?1:f==3?2:0); bar.Trunc(f==2?rand()%101:f==3?100:0); for(int a=0;a<2;++a){ GO(T("Tab hot press drop foc col",r,s&1,(s>>1)&1,(s>>2)&1,s>>3,c),OnDrawRibbonCategoryTab(&d,t,a)); printf("  = act %d mode %d\n",a,f); } } }
 if(P==3){ Cap c; for(auto r:rs)for(int k=0;k<8;++k)for(int s=0;s<3;++s){ c.Place(r); c.Set(s==1,s==2,0,0,0,0); c.color=(AFX_RibbonCategoryColor)k; GO(T("Caption",r,k,s),OnDrawRibbonCategoryCaption(&d,c)); } GO("null",OnDrawRibbonCategoryCaption(&d,0)); GO("Tab null",OnDrawRibbonCategoryTab(&d,0,1)); }
 puts("END"); Quit(); }
