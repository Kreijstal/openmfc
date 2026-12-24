#include "pp.h"
#include <afxribbonres.h>
struct App:CWinAppEx{ using CWinApp::SetRegistryKey; } app; bool lg=true;
#define L(...) do{ if(lg) printf(__VA_ARGS__);}while(0)
const char* N(CObject*o){ return o?o->GetRuntimeClass()->m_lpszClassName:"0"; }
struct V:CView{ int pages=1,last=5; bool acc=true;
 void PostNcDestroy()override{ L(" V ncdestroy\n"); }
 void OnDraw(CDC*dc)override{ }
 BOOL OnPreparePrinting(CPrintInfo*i)override{ L(" prepare\n"); if(!acc)return FALSE; i->SetMaxPage(last); i->m_nNumPreviewPages=pages; i->m_strPageDesc=L"Page %u\nPages %u-%u\n"; printer=i->m_pPD->m_pd.hDC=::CreateDCW(L"DISPLAY",0,0,0); return TRUE; }
 void OnBeginPrinting(CDC*dc,CPrintInfo*i)override{ L(" begin\n");} void OnEndPrinting(CDC*dc,CPrintInfo*i)override{ L(" end\n");} 
 void OnPrint(CDC*dc,CPrintInfo*i)override{ L(" print %u\n",i->m_nCurPage);} 
 void OnActivateView(BOOL a,CView*n,CView*o)override{ L(" activate %d new %hs old %hs\n",a,N(n),N(o)); CView::OnActivateView(a,n,o);} 
 DECLARE_DYNCREATE(V) DECLARE_MESSAGE_MAP() };
IMPLEMENT_DYNCREATE(V,CView)
BEGIN_MESSAGE_MAP(V,CView) ON_COMMAND(ID_FILE_PRINT,&V::OnFilePrint) END_MESSAGE_MAP()
struct Doc:CDocument{ };
struct Frame:CFrameWndEx{ CMFCToolBar tb; CMFCStatusBar sb; Doc doc; using CFrameWnd::m_hAccelTable;using CFrameWnd::m_hMenuDefault; using CFrameWnd::m_lpfnCloseProc; bool own=true;
 void PostNcDestroy()override{}
 void OnSetPreviewMode(BOOL b,CPrintPreviewState*s)override{ L(" setpreviewmode %d\n",b); CFrameWndEx::OnSetPreviewMode(b,s); }
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_COMMAND) L(" WM_COMMAND %x\n",LOWORD(w)); if(m==WM_SETMESSAGESTRING&&l) L(" message '%ls'\n",(LPCWSTR)l); return CFrameWndEx::WindowProc(m,w,l);} };
struct PV:CPreviewViewEx{ using CPreviewViewEx::m_wndToolBar;using CPreviewViewEx::m_pWndStatusBar;using CPreviewViewEx::m_pWndRibbonBar;using CPreviewViewEx::m_pNumPageButton;using CPreviewViewEx::m_iOnePageImageIndex;using CPreviewViewEx::m_iTwoPageImageIndex;using CPreviewViewEx::m_iPagesBtnIndex;using CPreviewViewEx::m_nSimpleType;using CPreviewViewEx::m_bIsStatusBarSimple;using CPreviewViewEx::m_recentToolbarSize; using CPreviewViewEx::m_pToolBar; using CPreviewViewEx::m_nPages; using CPreviewViewEx::m_nZoomState; using CPreviewViewEx::m_nCurrentPage; };
void Info(PV&p){ printf(" toolbar %d status %d ribbon %d num %d idx one %d two %d btn %d simple %d issimple %d size %d %d | pages %u zoom %u cur %u\n",p.m_wndToolBar.m_hWnd!=0,p.m_pWndStatusBar!=0,p.m_pWndRibbonBar!=0,p.m_pNumPageButton!=0,p.m_iOnePageImageIndex,p.m_iTwoPageImageIndex,p.m_iPagesBtnIndex,p.m_nSimpleType,p.m_bIsStatusBarSimple,p.m_recentToolbarSize.cx,p.m_recentToolbarSize.cy,p.m_nPages,p.m_nZoomState,p.m_nCurrentPage);
 if(p.m_wndToolBar.m_hWnd) for(int i=0;i<p.m_wndToolBar.GetCount();++i){ CMFCToolBarButton*b=p.m_wndToolBar.GetButton(i); CRect r=b->Rect(); printf("  [%d] %hs id %x style %x img %d text '%ls' showtext %d showimg %d rect %d %d %d %d\n",i,N(b),b->m_nID,b->m_nStyle,b->GetImage(),(LPCWSTR)b->m_strText,b->m_bText,b->m_bImage,r.left,r.top,r.right,r.bottom);} }
int main(int argc,char**){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); app.SetRegistryKey(L"omfcprobe"); app.InitContextMenuManager(); Hook(); 
 Frame f; f.Create(0,L"frame",WS_OVERLAPPEDWINDOW|FWS_ADDTOTITLE,CRect(10,10,810,610)); app.m_pMainWnd=&f; 
 f.tb.Create(&f,AFX_DEFAULT_TOOLBAR_STYLE,2000); f.sb.Create(&f); UINT ind[]={ID_SEPARATOR,ID_INDICATOR_CAPS}; f.sb.SetIndicators(ind,2); f.EnableDocking(CBRS_ALIGN_ANY); 
 V v; CCreateContext c; c.m_pCurrentDoc=&f.doc; f.doc.SetTitle(L"doc"); v.Create(0,0,WS_CHILD|WS_VISIBLE|WS_BORDER,CRect(0,0,10,10),&f,AFX_IDW_PANE_FIRST,&c); f.SetActiveView(&v); f.RecalcLayout(TRUE); f.ShowWindow(SW_SHOW); f.UpdateWindow(); lg=false; Pump(); lg=true; 
 puts("before"); Tree(f);
 puts("preview"); AFXPrintPreview(&v); puts("returned"); Tree(f); CView*p=f.GetActiveView(); if(!p->IsKindOf(RUNTIME_CLASS(CPreviewView))){puts("no preview");TerminateProcess(GetCurrentProcess(),0);} PV&pv=*(PV*)p; Info(pv); lg=false; Pump(); lg=true; Info(pv); Tree(f);
 for(UINT id:{(UINT)AFX_ID_PREVIEW_NEXT,(UINT)AFX_ID_PREVIEW_NUMPAGE,(UINT)AFX_ID_PREVIEW_PREV,(UINT)AFX_ID_PREVIEW_ZOOMIN,(UINT)AFX_ID_PREVIEW_ZOOMOUT,(UINT)AFX_ID_PREVIEW_NUMPAGE}){ printf("-- cmd %x\n",id); f.SendMessage(WM_COMMAND,id); lg=false; Pump(); lg=true; Info(pv); }
 puts("size"); f.SetWindowPos(0,0,0,500,400,SWP_NOMOVE|SWP_NOZORDER); lg=false;Pump();lg=true; Tree(f); Info(pv);
 puts("close"); f.SendMessage(WM_CLOSE); puts("returned"); lg=false; Pump(); lg=true; Tree(f);
 puts("rejected"); v.acc=false; AFXPrintPreview(&v); puts("ret"); printf("%hs\n",N(f.GetActiveView()));
 TerminateProcess(GetCurrentProcess(),0); }
