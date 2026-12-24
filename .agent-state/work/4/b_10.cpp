#include "btn.h"
#undef START
#define START
#define main main9
#include "b_9.cpp"
#undef main
#undef START
#define START setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
int main(){ START AfxOleInit(); Fr*f=new Fr; theApp.m_pMainWnd=f; I im; im.SetImageSize(CSize(9,6)); im.AddImage(Mk(27,6,24,0,5),TRUE); 
 for(CRect r:{CRect(0,0,41,31),CRect(5,7,60,40),CRect(2,1,33,34)})for(int m:{1,2,3,7,10,11})for(auto x:{L"T&ex",L"one\nt&&wo",L"&",L"a\tb"})for(int sz=0;sz<2;sz++){ if(m==1&&x[0]!='T')continue; B b(500,m&1?1:-1,x); b.m_bImage=m&1; b.m_bText=(m&2)!=0; b.m_bTextBelow=(m&4)!=0; CDC mf; mf.Attach(CreateEnhMetaFile(0,0,0,0)); mf.SelectObject(&afxGlobalData.fontRegular); {CClientDC dc(f);dc.SelectObject(&afxGlobalData.fontRegular);b.OnCalculateSize(&dc,CSize(15,14),!(m&8));} if(sz)b.m_sizeText=CSize(11,5); CAfxDrawState ds; im.PrepareDrawImage(ds); b.OnDraw(&mf,r,&im,!(m&8)); im.EndDrawImage(ds); HENHMETAFILE e=CloseEnhMetaFile(mf.Detach()); printf("m%x r%ld sz%d:",m,r.right,sz); EnumEnhMetaFile(0,e,(ENHMFENUMPROC)Rec,0,0); puts(""); }
 DONE }
