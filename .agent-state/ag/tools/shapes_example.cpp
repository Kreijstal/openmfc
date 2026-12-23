#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxvisualmanagerofficexp.h>
#include <cstdio>
CWinApp app; struct M:CMFCVisualManagerOfficeXP{ using CMFCVisualManagerOfficeXP::OnDrawPaneCaption; using CMFCVisualManagerOfficeXP::OnDrawMenuBorder; M():CMFCVisualManagerOfficeXP(TRUE){} };
static int CALLBACK Rec(HDC,HANDLETABLE*,const ENHMETARECORD*r,int,LPARAM){ printf(" %lu:",r->iType); for(DWORD i=0;i<(r->nSize-8)/4&&i<9;++i)printf(" %ld",(long)r->dParm[i]); puts(""); return 1; }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); M m; for(int a=0;a<2;++a){ CDC d; d.Attach(CreateEnhMetaFile(0,0,0,0)); m.OnDrawPaneCaption(&d,0,a,CRect(10,10,40,30),CRect(10,10,40,30)); HENHMETAFILE f=CloseEnhMetaFile(d.Detach()); printf("active %d\n",a); EnumEnhMetaFile(0,f,(ENHMFENUMPROC)Rec,0,0);} TerminateProcess(GetCurrentProcess(),0); }
