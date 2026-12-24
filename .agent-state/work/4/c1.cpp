#include "img.h"
int main(){ START CFrameWnd*fw=new CFrameWnd; fw->Create(0,_T("x")); theApp.m_pMainWnd=fw; printf("main %d hw %d\n",AfxGetMainWnd()==fw,fw->m_hWnd!=0); 
 for(int d:{24,32}){I a; Reset(a,d,2,3,2,3,3); printf("%d",a.CopyImageToClipboard(1)); printf(" err%lu",GetLastError()); if(OpenClipboard(0)){ printf(" fmt"); for(UINT f=0;(f=EnumClipboardFormats(f));)printf(" %u",f); Bmp("",(HBITMAP)GetClipboardData(CF_BITMAP),1); printf("owner %d",GetClipboardOwner()==fw->m_hWnd); CloseClipboard(); } puts(""); }
 { I a; Reset(a,24,2,3,2,3,3); CAfxDrawState ds; a.PrepareDrawImage(ds); a.CopyImageToClipboard(1); a.EndDrawImage(ds); if(OpenClipboard(0)){Bmp("prep",(HBITMAP)GetClipboardData(CF_BITMAP),1);CloseClipboard();} }
 DONE }
