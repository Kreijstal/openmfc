#include <afxwin.h>
#include <afxext.h>
#include <afxrich.h>
#include <cstdio>
#include <vector>
CWinApp app; struct Doc:CRichEditDoc{ CRichEditCntrItem*CreateClientItem(REOBJECT*)const override{return 0;} };
struct R:CRichEditView{ void PostNcDestroy()override{} using CRichEditView::m_aPageStart; LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ LRESULT r=CRichEditView::WindowProc(m,w,l); if(m==EM_FORMATRANGE){ if(l){FORMATRANGE*f=(FORMATRANGE*)l; printf("   format %d rc %d %d %d %d page %d %d %d %d chars %d %d -> %d\n",(int)w,f->rc.left,f->rc.top,f->rc.right,f->rc.bottom,f->rcPage.left,f->rcPage.top,f->rcPage.right,f->rcPage.bottom,f->chrg.cpMin,f->chrg.cpMax,(int)r);} else puts("   format end"); } return r; } };
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); struct F:CFrameWnd{ void PostNcDestroy()override{} } f; f.Create(0,L"f"); Doc d; R v; CCreateContext c; c.m_pCurrentDoc=&d; v.Create(0,0,WS_CHILD|WS_VISIBLE,CRect(0,0,400,300),&f,AFX_IDW_PANE_FIRST,&c); CString t; for(int i=0;i<260;++i){ CString s; s.Format(L"This is line number %d of a longer text\r\n",i); t+=s; } v.SetWindowText(t);
 CDC dc; dc.CreateDC(L"DISPLAY",0,0,0); printf("len %d\n",v.GetRichEditCtrl().GetTextLengthEx(GTL_NUMCHARS)); long p=0; for(int i=0;i<8;++i){ long n=v.PrintPage(&dc,p,-1); printf("PrintPage %ld -> %ld\n",p,n); p=n; } CRect r(0,0,12240,3000); printf("inside %ld bottom %d\n",v.PrintInsideRect(&dc,r,0,-1,TRUE),r.bottom); r.SetRect(0,0,12240,3000); printf("inside to end %ld\n",v.PrintInsideRect(&dc,r,0,t.GetLength(),FALSE)); TerminateProcess(GetCurrentProcess(),0); }
