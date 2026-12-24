// who receives the page number
#include "pp.h"
#include <afxribbonres.h>
struct App:CWinAppEx{ using CWinApp::SetRegistryKey; } app; 
struct V:CView{ int pages=1; void PostNcDestroy()override{} void OnDraw(CDC*)override{} BOOL OnPreparePrinting(CPrintInfo*i)override{ i->SetMaxPage(5); i->m_nNumPreviewPages=pages; i->m_strPageDesc=L"Page %u\nPages %u-%u\n"; printer=i->m_pPD->m_pd.hDC=::CreateDCW(L"DISPLAY",0,0,0); return TRUE; } };
struct Doc:CDocument{ };
struct CS:CStatusBar{ LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_SETTEXT||m==SB_SETTEXTW) printf(" cstatus %x %x '%ls'\n",m,(int)w,(LPCWSTR)l); return CStatusBar::WindowProc(m,w,l);} };
struct MS_:CMFCStatusBar{ LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_SETTEXT||m>=WM_USER&&m<WM_USER+30) printf(" mstatus %x %x '%ls'\n",m,(int)w,m==WM_SETTEXT&&l?(LPCWSTR)l:L""); return CMFCStatusBar::WindowProc(m,w,l);} };
struct RS:CMFCRibbonStatusBar{ LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_SETTEXT||m>=WM_USER&&m<WM_USER+30) printf(" rstatus %x %x '%ls'\n",m,(int)w,m==WM_SETTEXT&&l?(LPCWSTR)l:L""); return CMFCRibbonStatusBar::WindowProc(m,w,l);} };
template<class B> struct F:B{ CS cs; MS_ ms; RS rs; Doc doc; void PostNcDestroy()override{} LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_SETMESSAGESTRING) printf(" frame message %x '%ls'\n",(int)w,l?(LPCWSTR)l:L"null"); return B::WindowProc(m,w,l);} };
template<class T> void Run(T&f,int pages){ f.ShowWindow(SW_SHOW); V v; v.pages=pages; CCreateContext c; c.m_pCurrentDoc=&f.doc; v.Create(0,0,WS_CHILD|WS_VISIBLE,CRect(0,0,10,10),&f,AFX_IDW_PANE_FIRST,&c); f.SetActiveView(&v); f.RecalcLayout(TRUE); Pump(); puts("preview"); AFXPrintPreview(&v); puts("next"); f.SendMessage(WM_COMMAND,AFX_ID_PREVIEW_NEXT); f.GetActiveView()->UpdateWindow(); puts("numpage"); f.SendMessage(WM_COMMAND,AFX_ID_PREVIEW_NUMPAGE); f.GetActiveView()->UpdateWindow(); puts("close"); f.SendMessage(WM_COMMAND,AFX_ID_PREVIEW_CLOSE); puts("closed"); f.DestroyWindow(); }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); app.SetRegistryKey(L"omfcprobe"); app.InitContextMenuManager(); Hook(); UINT ind[]={ID_SEPARATOR,ID_INDICATOR_CAPS};
 for(int p=1;p<3;++p){ printf("=== pages %d\n",p); { puts("== classic"); F<CFrameWnd> f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,500,400)); app.m_pMainWnd=&f; f.cs.Create(&f); f.cs.SetIndicators(ind,2); Run(f,p);} 
 { puts("== ex classic"); F<CFrameWndEx> f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,500,400)); app.m_pMainWnd=&f; f.cs.Create(&f); f.cs.SetIndicators(ind,2); Run(f,p);} 
 { puts("== ex mfc"); F<CFrameWndEx> f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,500,400)); app.m_pMainWnd=&f; f.ms.Create(&f); f.ms.SetIndicators(ind,2); Run(f,p);} 
 { puts("== ex mfc narrow"); F<CFrameWndEx> f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,500,400)); app.m_pMainWnd=&f; f.ms.Create(&f); f.ms.SetIndicators(ind,2); f.ms.SetPaneInfo(0,ID_SEPARATOR,SBPS_NOBORDERS,50); Run(f,p); }
 { puts("== ex ribbon"); F<CFrameWndEx> f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,500,400)); app.m_pMainWnd=&f; f.rs.Create(&f); Run(f,p); } }
 { puts("== own"); F<CFrameWndEx> f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,500,400)); app.m_pMainWnd=&f; Run(f,1); } puts("end"); TerminateProcess(GetCurrentProcess(),0); }
