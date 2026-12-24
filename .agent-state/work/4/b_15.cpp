#include "btn.h"
#undef START
#define START
#define main main9
#include "b_9.cpp"
#undef main
struct TX:CMFCToolBar{ static CMFCToolBarImages& Menu(){return m_MenuImages;} static CMFCToolBarImages& Im(){return m_Images;} };
static void T(const char*t,CRect rc=CRect(2,3,102,25)){ for(int sel:{0,1})for(int k=0;k<4;k++){ B b(500,1,_T("us")); if(k==1)b.m_iImage=-1; if(k==2)b.m_bImage=0; if(k==3){b.m_bUserButton=1;b.m_iUserImage=1;} CDC mf; mf.Attach(CreateEnhMetaFile(0,0,0,0)); mf.SelectObject(&afxGlobalData.fontRegular); int r=-1; try{r=b.OnDrawOnCustomizeList(&mf,rc,sel);}catch(CException*){printf("throws ");} HENHMETAFILE e=CloseEnhMetaFile(mf.Detach()); printf("%s k%d sel%d r%d",t,k,sel,r); if(!sel||k<2)EnumEnhMetaFile(0,e,(ENHMFENUMPROC)Rec,0,0); puts(""); } }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); Fr*f=new Fr; theApp.m_pMainWnd=f; TB*bar=Bar(f); TX::Im().Clear();TX::Menu().Clear();
 TX::Im().SetImageSize(CSize(16,15)); TX::Im().AddImage(Mk(64,15,24,0,4),TRUE); T("im only"); TX::Menu().SetImageSize(CSize(12,11)); TX::Menu().AddImage(Mk(24,11,24,0,4),TRUE); T("im+menu"); TX::Im().Clear(); T("menu only"); 
 CMFCToolBarImages*u=new CMFCToolBarImages; u->SetImageSize(CSize(16,15)); u->AddImage(Mk(48,15,24,0,8),TRUE); CMFCToolBar::SetUserImages(u); TX::Im().SetImageSize(CSize(24,24)); TX::Im().AddImage(Mk(96,24,24,0,4),TRUE); T("im24+user"); CMFCToolBar::SetSizes(CSize(32,32),CSize(24,24)); T("im24+user sizes"); CMFCToolBar::SetMenuSizes(CSize(20,20),CSize(12,11)); T("menu12"); T("rc",CRect(0,0,31,45)); T("rcs",CRect(0,0,200,10));
 DONE }
