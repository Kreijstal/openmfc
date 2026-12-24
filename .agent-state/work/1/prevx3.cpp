#include "pp.h"
#include <afxribbonres.h>
struct App:CWinAppEx{ using CWinApp::SetRegistryKey; } app; bool lg=true;
#define L(...) do{ if(lg) printf(__VA_ARGS__);}while(0)
const char* N(CObject*o){ return o?o->GetRuntimeClass()->m_lpszClassName:"0"; }
struct V:CView{ CPreviewViewEx*pv=0; int pages=1,last=5; bool acc=true;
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

struct TB:CMFCPrintPreviewToolBar{ using CMFCPrintPreviewToolBar::OnToolHitTest; INT_PTR Base(CPoint p,TOOLINFO*t){return CMFCToolBar::OnToolHitTest(p,t);} using CMFCPrintPreviewToolBar::OnContextMenu;using CMFCToolBar::m_bShowShortcutKeys; using CMFCPrintPreviewToolBar::OnDestroy; using CMFCPrintPreviewToolBar::AllowShowOnPaneMenu; using CMFCToolBar::m_uiOriginalResID; using CMFCToolBar::m_bLocked; using CMFCToolBar::m_bLargeIconsAreEnbaled; };
struct RS:CMFCRibbonStatusBar{ using CMFCRibbonStatusBar::m_strInfo; };
struct RF:CFrameWndEx{ CMFCRibbonBar rb; CMFCRibbonStatusBar rs; CStatusBar cs; CMFCStatusBar ms; Doc doc; void PostNcDestroy()override{} };
struct CF:CFrameWnd{ CStatusBar cs; Doc doc; void PostNcDestroy()override{} };
struct RB:CMFCRibbonBar{ using CMFCRibbonBar::m_bPrintPreviewMode; using CMFCRibbonBar::m_pPrintPreviewCategory; using CMFCRibbonBar::m_bIsPrintPreview; };
void Cat(CMFCRibbonBar&r){ RB&b=(RB&)r; printf(" ribbon mode %d cat %d isprev %d count %d active '%ls'\n",b.m_bPrintPreviewMode,b.m_pPrintPreviewCategory!=0,b.m_bIsPrintPreview,r.GetCategoryCount(),r.GetActiveCategory()?r.GetActiveCategory()->GetName():L"-"); if(b.m_pPrintPreviewCategory){ CMFCRibbonCategory*c=b.m_pPrintPreviewCategory; for(int i=0;i<c->GetPanelCount();++i){ CMFCRibbonPanel*p=c->GetPanel(i); printf("  panel '%ls'\n",p->GetName()); for(int k=0;k<p->GetCount();++k){ CMFCRibbonBaseElement*e=p->GetElement(k); printf("   %hs id %x '%ls' keys %ls dis %d\n",N(e),e->GetID(),(LPCWSTR)e->GetText(),e->GetKeys(),e->IsDisabled()); } } } }
template<class F> V* Make(F&f){ V*v=new V; CCreateContext c; c.m_pCurrentDoc=&f.doc; v->Create(0,0,WS_CHILD|WS_VISIBLE|WS_BORDER,CRect(0,0,10,10),&f,AFX_IDW_PANE_FIRST,&c); f.SetActiveView(v); f.RecalcLayout(TRUE); f.ShowWindow(SW_SHOW); f.UpdateWindow(); lg=false; Pump(); lg=true; return v; }

struct MF:CMDIFrameWndEx{ CMFCRibbonBar rb; CMFCStatusBar ms; void PostNcDestroy()override{} BOOL OnCreateClient(LPCREATESTRUCT c,CCreateContext*)override{ return CreateClient(c,0);} };
struct CH:CMDIChildWndEx{ Doc doc; void PostNcDestroy()override{} };
struct PX:PV{ PX(){puts(" PX");} ~PX(){puts(" ~PX");} void OnDisplayPageNumber(UINT a,UINT b)override{ printf(" display %u %u\n",a,b); CPreviewViewEx::OnDisplayPageNumber(a,b);} DECLARE_DYNCREATE(PX) }; IMPLEMENT_DYNCREATE(PX,CPreviewViewEx)
int main(int argc,char**){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); app.SetRegistryKey(L"omfcprobe"); app.InitContextMenuManager(); Hook(); UINT ind[]={ID_SEPARATOR,ID_INDICATOR_CAPS};
 { puts("== hidden ribbon"); RF f; f.Create(0,L"frame",WS_OVERLAPPEDWINDOW,CRect(10,10,810,610)); app.m_pMainWnd=&f; f.rb.Create(&f); f.rb.AddCategory(L"Home",0,0)->AddPanel(L"P")->Add(new CMFCRibbonButton(1234,L"Button")); V*v=Make(f); f.rb.ShowPane(FALSE,FALSE,FALSE); Cat(f.rb); AFXPrintPreview(v); Info(*(PV*)f.GetActiveView()); Cat(f.rb); f.SendMessage(WM_COMMAND,AFX_ID_PREVIEW_CLOSE); f.DestroyWindow(); }
 { puts("== standalone class + destroy while preview"); RF f; f.Create(0,L"frame",WS_OVERLAPPEDWINDOW,CRect(10,10,810,610)); app.m_pMainWnd=&f; f.rb.Create(&f); f.rb.AddCategory(L"Home",0,0)->AddPanel(L"P")->Add(new CMFCRibbonButton(1234,L"Button")); V*v=Make(f); struct Q:CView{ using CView::DoPrintPreview; }; CPrintPreviewState*s=new CPrintPreviewState; ((Q*)v)->DoPrintPreview(IDD_AFXBAR_RES_PRINT_PREVIEW,v,RUNTIME_CLASS(PX),s); f.DestroyWindow(); Cat(f.rb); }
 for(int k=0;k<2;++k){ printf("== mdi ribbon %d\n",k); MF f; f.CFrameWnd::Create(0,L"mdi",WS_OVERLAPPEDWINDOW,CRect(10,10,810,610)); app.m_pMainWnd=&f; if(k==0){ f.rb.Create(&f); f.rb.AddCategory(L"Home",0,0)->AddPanel(L"P")->Add(new CMFCRibbonButton(1234,L"Button"));} f.ms.Create(&f); f.ms.SetIndicators(ind,2); f.ShowWindow(SW_SHOW); CH ch; ch.Create(0,L"child",WS_CHILD|WS_VISIBLE|WS_OVERLAPPEDWINDOW,CRect(0,0,300,200),&f); V*v=Make(ch); if(k==0)Cat(f.rb); AFXPrintPreview(v); printf("main %hs child %hs\n",N(f.GetActiveView()),N(ch.GetActiveView())); PV*p=(PV*)ch.GetActiveView(); if(p->IsKindOf(RUNTIME_CLASS(CPreviewViewEx))) Info(*p); if(k==0)Cat(f.rb); Tree(f); ch.SendMessage(WM_COMMAND,AFX_ID_PREVIEW_CLOSE); if(k==0)Cat(f.rb); f.DestroyWindow(); }
 { puts("== toolbar"); CF f; f.Create(0,L"frame",WS_OVERLAPPEDWINDOW,CRect(10,10,810,610)); app.m_pMainWnd=&f; V*v=Make(f); AFXPrintPreview(v); PV&pv=*(PV*)f.GetActiveView(); TB&t=(TB&)pv.m_wndToolBar; for(int c=0;c<2;++c){ TB::m_bShowShortcutKeys=c; for(int i=0;i<t.GetCount();++i){ CPoint p=((CMFCToolBarButton*)t.GetButton(i))->Rect().CenterPoint(); for(int b=0;b<2;++b){ TOOLINFO ti; memset(&ti,0,sizeof ti); ti.cbSize=sizeof ti; int h=b?t.Base(p,&ti):t.OnToolHitTest(p,&ti); printf(" %d %hs %x '%ls'\n",i,b?"base":"own",h,ti.lpszText); } } } 
   CImageList il; CMFCToolBarImages&im=*t.GetImages(); printf("images %d size %d %d count %d cold %d large %d button %d %d\n",0,im.GetImageSize().cx,im.GetImageSize().cy,im.GetCount(),0,t.IsLargeIcons(),t.GetButtonSize().cx,t.GetButtonSize().cy);
   puts("sizes"); for(int w:{100,30,700}){ f.SetWindowPos(0,0,0,w,300,SWP_NOMOVE|SWP_NOZORDER); CRect r,q; pv.m_pToolBar->GetWindowRect(&r); t.GetWindowRect(&q); printf(" %d: bar %dx%d tb %dx%d recent %d %d\n",w,r.Width(),r.Height(),q.Width(),q.Height(),pv.m_recentToolbarSize.cx,pv.m_recentToolbarSize.cy);} f.DestroyWindow(); }
 puts("end"); TerminateProcess(GetCurrentProcess(),0); }
