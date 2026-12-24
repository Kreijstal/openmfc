#include "btn.h"
#undef START
#define START
#define main main9
#include "b_9.cpp"
#undef main
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); Fr*f=new Fr; theApp.m_pMainWnd=f; CFont ft[5]; for(int i=0;i<5;i++)ft[i].CreateFont(-9-i*5,0,0,0,i==3?700:400,0,0,0,0,0,0,0,0,_T("Tahoma")); 
 for(int i=0;i<5;i++)for(int below:{0,1})for(int hz:{1,0}){ CDC mf; mf.Attach(CreateEnhMetaFile(0,0,0,0)); mf.SelectObject(&ft[i]); TEXTMETRIC tm; mf.GetTextMetrics(&tm); printf("h%ld+%ld ext%ld ",tm.tmHeight,tm.tmExternalLeading,mf.GetTextExtent(_T("Tex")).cy); B b(500,-1,_T("T&ex")); b.m_bText=1; b.m_bTextBelow=below; b.OnDraw(&mf,CRect(0,0,100,100),0,hz); HENHMETAFILE e=CloseEnhMetaFile(mf.Detach()); EnumEnhMetaFile(0,e,(ENHMFENUMPROC)Rec,0,0); puts(""); }
 DONE }
