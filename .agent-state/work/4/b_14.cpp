#include "btn.h"
struct TX:CMFCToolBar{ static CMFCToolBarImages& Menu(){return m_MenuImages;} static CMFCToolBarImages& Im(){return m_Images;} static CMFCToolBarImages& Cold(){return m_ColdImages;} };
static void T(const char*t){ for(int k=0;k<4;k++){ B b(500,1,_T("us")); if(k==1)b.m_iImage=-1; if(k==2)b.m_iImage=30; if(k==3){b.m_bUserButton=1;b.m_iUserImage=1;} S s(110,30); s.dc.SelectObject(&afxGlobalData.fontRegular); s.dc.SetBkMode(TRANSPARENT); int r=-1; try{r=b.OnDrawOnCustomizeList(&s.dc,CRect(2,3,102,25),0);}catch(CException*e){printf(" throws"); s.Show();return;} CRect q(100,100,0,0); GdiFlush(); for(int y=0;y<30;y++)for(int x=3;x<24;x++)if(s.p[y*110+x]!=0xf5f5f5&&y>3&&y<24){q.left=__min(q.left,x);q.top=__min(q.top,y);q.right=__max(q.right,x+1);q.bottom=__max(q.bottom,y+1);} printf("%s k%d r%d %x img %ld,%ld,%ld,%ld\n",t,k,r,s.H(),q.left,q.top,q.right,q.bottom);} }
int main(int ac,char**){ START AfxOleInit(); Fr*f=new Fr; theApp.m_pMainWnd=f; T("none"); puts("");
 CMFCToolBarImages*u=new CMFCToolBarImages; u->SetImageSize(CSize(16,15)); u->AddImage(Mk(48,15,24,0,8),TRUE); printf("su %d\n",CMFCToolBar::SetUserImages(u)); T("user"); 
 CMFCToolBar::SetSizes(CSize(23,22),CSize(16,15)); TX::Im().SetImageSize(CSize(16,15)); TX::Im().AddImage(Mk(64,15,24,0,4),TRUE); T("im"); 
 TX::Menu().SetImageSize(CSize(12,11)); TX::Menu().AddImage(Mk(24,11,24,0,4),TRUE); T("menu"); CMFCToolBar::SetMenuSizes(CSize(20,20),CSize(12,11)); T("sizes"); CMFCToolBar::SetMenuSizes(CSize(24,24),CSize(18,18)); T("sizes18"); { B b(500,-1,_T("us")); for(CRect r:{CRect(0,0,20,40),CRect(5,5,60,10)}){S s(110,40);printf("rc %d",b.OnDrawOnCustomizeList(&s.dc,r,1));printf(" %x\n",s.H());} }
 CMFCToolBar::SetUserImages(0); T("nouser"); 
 DONE }
