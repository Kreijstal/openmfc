#include "btn.h"
#undef START
#define START
#define main main9
#include "b_9.cpp"
#undef main
struct TX:CMFCToolBar{ static CMFCToolBarImages& Menu(){return m_MenuImages;} static CMFCToolBarImages& Im(){return m_Images;} };
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); Fr*f=new Fr; theApp.m_pMainWnd=f; CMFCToolBar::SetSizes(CSize(23,22),CSize(16,15)); 
 puts("a");for(int st=0;st<3;st++){ if(st==0){ TX::Im().Clear();TX::Im().SetImageSize(CSize(16,15)); TX::Im().AddImage(Mk(64,15,24,0,4),TRUE); } if(st==2){ CMFCToolBar::SetMenuSizes(CSize(20,20),CSize(12,11)); TX::Menu().SetImageSize(CSize(12,11)); TX::Menu().AddImage(Mk(24,11,24,0,4),TRUE); CMFCToolBarImages*u=new CMFCToolBarImages; u->SetImageSize(CSize(16,15)); u->AddImage(Mk(48,15,24,0,8),TRUE); CMFCToolBar::SetUserImages(u); }
  for(int k=0;k<10;k++)for(int sel:{0,1}){ B b(500,k&1?1:3,k&2?_T("T&ex\tCtrl+X"):_T("")); if(k&4)b.m_strTextCustom=_T("Cust&om"); if(k==8){b.m_bUserButton=1;b.m_iUserImage=1;b.m_strText=_T("us");} if(k==9){b.m_bImage=0;b.m_strText=_T("no");} CDC mf; mf.Attach(CreateEnhMetaFile(0,0,0,0)); mf.SelectObject(&afxGlobalData.fontRegular); int r=-1;try{r=b.OnDrawOnCustomizeList(&mf,CRect(2,3,102,25),sel);}catch(CException*e){printf("mf throws %s",(const char*)e->GetRuntimeClass()->m_lpszClassName);} HENHMETAFILE e=CloseEnhMetaFile(mf.Detach()); S s(110,30); s.dc.SelectObject(&afxGlobalData.fontRegular); s.dc.SetBkMode(TRANSPARENT); try{b.OnDrawOnCustomizeList(&s.dc,CRect(2,3,102,25),sel);}catch(CException*e){puts("throws");} printf("\nst%d k%d sel%d r%d %x:",st,k,sel,r,s.H()); EnumEnhMetaFile(0,e,(ENHMFENUMPROC)Rec,0,0); puts(""); } }
 DONE }
