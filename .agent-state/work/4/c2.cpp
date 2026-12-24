#include "img.h"
static void RG(HRGN h){ if(!h){puts("rgn null");return;} DWORD n=GetRegionData(h,0,0); std::vector<BYTE> v(n); RGNDATA*r=(RGNDATA*)v.data(); GetRegionData(h,n,r); RECT b=r->rdh.rcBound; printf("rgn %lu rects %ld,%ld,%ld,%ld #%x\n",r->rdh.nCount,b.left,b.top,b.right,b.bottom,Hash(r->Buffer,r->rdh.nCount*16)); }
int main(){ START
CFrameWnd*fw=new CFrameWnd; fw->Create(0,_T("x")); theApp.m_pMainWnd=fw;
 for(int d:{4,24,32})for(COLORREF t:{(COLORREF)0xc0c0c0,(COLORREF)-1}){ I a; Reset(a,d,2,5,4,3,3); a.SetTransparentColor(t); for(int i:{0,1,2,-1}){ {SetLastError(0);int q=a.CopyImageToClipboard(i);printf("clip %d e%lu n%d idx%d",q,GetLastError(),a.m_iCount,i);} if(OpenClipboard(0)){ Bmp("",(HBITMAP)GetClipboardData(CF_BITMAP)); EmptyClipboard(); CloseClipboard(); } puts(""); } }
 DONE }