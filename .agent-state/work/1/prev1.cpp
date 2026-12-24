#include "pp.h"
CWinApp app; bool lg=true;
#define L(...) do{ if(lg) printf(__VA_ARGS__);}while(0)
struct V:CView{ bool accept=true; int last=5; bool ends=false;
 void PostNcDestroy()override{ L(" V ncdestroy\n"); }
 void OnDraw(CDC*dc)override{ }
 BOOL OnPreparePrinting(CPrintInfo*i)override{ L(" prepare prev %d direct %d docobj %d cur %u pages %u min %u max %u flags %x hdc %d cont %d user %p\n",i->m_bPreview,i->m_bDirect,i->m_bDocObject,i->m_nCurPage,i->m_nNumPreviewPages,i->GetMinPage(),i->GetMaxPage(),i->m_pPD->m_pd.Flags,i->m_pPD->m_pd.hDC!=0,i->m_bContinuePrinting,i->m_lpUserData); if(!accept) return FALSE; i->SetMaxPage(last); i->m_nNumPreviewPages=1; i->m_strPageDesc=L"Page %u\nPages %u-%u\n"; printer=i->m_pPD->m_pd.hDC=::CreateDCW(L"DISPLAY",0,0,0); return TRUE; }
 void OnBeginPrinting(CDC*dc,CPrintInfo*i)override{ L(" begin %hs prev %d\n",dc->GetRuntimeClass()->m_lpszClassName,i->m_bPreview);} 
 void OnEndPrinting(CDC*dc,CPrintInfo*i)override{ L(" end %hs prev %d attrib %d out %d page %u\n",dc->GetRuntimeClass()->m_lpszClassName,i->m_bPreview,dc->m_hAttribDC==printer,dc->m_hDC!=0,i->m_nCurPage);} 
 void OnPrint(CDC*dc,CPrintInfo*i)override{ L(" print %u\n",i->m_nCurPage);} 
 void OnActivateView(BOOL a,CView*n,CView*o)override{ L(" activate %d new %hs old %hs\n",a,n?n->GetRuntimeClass()->m_lpszClassName:"0",o?o->GetRuntimeClass()->m_lpszClassName:"0"); CView::OnActivateView(a,n,o);} 
 void OnEndPrintPreview(CDC*dc,CPrintInfo*i,POINT p,CPreviewView*v)override{ L(" endpreview dc %hs page %u %d %d view %hs\n",dc?dc->GetRuntimeClass()->m_lpszClassName:"0",i->m_nCurPage,p.x,p.y,v->GetRuntimeClass()->m_lpszClassName); CView::OnEndPrintPreview(dc,i,p,v); L(" endpreview returns\n"); }
 void Prev(){ OnFilePrintPreview(); }
 DECLARE_DYNCREATE(V) DECLARE_MESSAGE_MAP() };
IMPLEMENT_DYNCREATE(V,CView)
BEGIN_MESSAGE_MAP(V,CView) ON_COMMAND(ID_FILE_PRINT_PREVIEW,&V::Prev) ON_COMMAND(ID_FILE_PRINT,&V::OnFilePrint) END_MESSAGE_MAP()
struct Doc:CDocument{ };
struct Frame:CFrameWnd{ CToolBar tb; CStatusBar sb; V*v=0; Doc doc; using CFrameWnd::m_hAccelTable;using CFrameWnd::m_hMenuDefault; using CFrameWnd::m_lpfnCloseProc; CPrintPreviewState*st=0;
 void PostNcDestroy()override{}
 void state(const char*n,CPrintPreviewState*s){ if(!s){L("  %s null\n",n);return;} L("  %s pane %x menu %d states %lx old %hs proc %d accel %d\n",n,s->nIDMainPane,s->hMenu!=0,s->dwStates,s->pViewActiveOld?s->pViewActiveOld->GetRuntimeClass()->m_lpszClassName:"0",s->lpfnCloseProc!=0,s->hAccelTable!=0); }
 void OnSetPreviewMode(BOOL b,CPrintPreviewState*s)override{ st=s; L(" setpreviewmode %d active %hs menu %d\n",b,GetActiveView()?GetActiveView()->GetRuntimeClass()->m_lpszClassName:"0",::GetMenu(m_hWnd)!=0); state("in",s); CFrameWnd::OnSetPreviewMode(b,s); state("out",s); L("  frame proc %d accel %d defmenu %d menu %d\n",m_lpfnCloseProc!=0,m_hAccelTable!=0,m_hMenuDefault!=0,::GetMenu(m_hWnd)!=0); }
 void RecalcLayout(BOOL n)override{ L(" recalc\n"); CFrameWnd::RecalcLayout(n);} 
 BOOL SetMenuBarState(DWORD d)override{ L(" menubarstate %lx\n",d); return CFrameWnd::SetMenuBarState(d);} 
 void SetMenuBarVisibility(DWORD d)override{ L(" menubarvis %lx\n",d); return CFrameWnd::SetMenuBarVisibility(d);} 
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_CLOSE) L(" WM_CLOSE\n"); if(m==WM_COMMAND) L(" WM_COMMAND %x\n",LOWORD(w)); if(m==WM_SETMESSAGESTRING&&l) L(" message '%ls'\n",(LPCWSTR)l); return CFrameWnd::WindowProc(m,w,l);} };
void Show(Frame&f){ CView*a=f.GetActiveView(); printf(" active %hs menu %d proc %d accel %d focus %x tracking %x\n",a?a->GetRuntimeClass()->m_lpszClassName:"0",::GetMenu(f)!=0,f.m_lpfnCloseProc!=0,f.m_hAccelTable!=0,GetFocus()?GetDlgCtrlID(GetFocus()):0,0); Tree(f); }
struct PV:CPreviewView{ using CPreviewView::m_pPreviewState; using CPreviewView::m_pToolBar; using CPreviewView::m_pOrigView; using CPreviewView::m_pPrintView; using CPreviewView::m_nPages; using CPreviewView::m_nZoomState; using CPreviewView::m_nCurrentPage; using CPreviewView::m_hMagnifyCursor; };
int main(int argc,char**){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); Hook(); 
 Frame f; f.Create(0,L"frame",WS_OVERLAPPEDWINDOW|FWS_ADDTOTITLE,CRect(10,10,810,610)); app.m_pMainWnd=&f; CMenu m; m.CreateMenu(); CMenu sub; sub.CreatePopupMenu(); sub.AppendMenu(0,1234,L"x"); m.AppendMenu(MF_POPUP,(UINT_PTR)sub.m_hMenu,L"File"); f.SetMenu(&m); f.m_hMenuDefault=m; ACCEL ac{FVIRTKEY,VK_F5,1234}; f.m_hAccelTable=CreateAcceleratorTable(&ac,1);
 f.tb.CreateEx(&f); f.sb.Create(&f); UINT ind[]={ID_SEPARATOR,ID_INDICATOR_CAPS}; f.sb.SetIndicators(ind,2);
 V v; f.v=&v; CCreateContext c; c.m_pCurrentDoc=&f.doc; f.doc.SetTitle(L"doc"); v.Create(0,0,WS_CHILD|WS_VISIBLE|WS_BORDER,CRect(0,0,10,10),&f,AFX_IDW_PANE_FIRST,&c); f.SetActiveView(&v); f.RecalcLayout(TRUE); f.ShowWindow(SW_SHOW); f.UpdateWindow(); lg=false; Pump(); lg=true; f.SetForegroundWindow();
 puts("before"); Show(f);
 puts("preview"); v.SendMessage(WM_COMMAND,ID_FILE_PRINT_PREVIEW); puts("returned"); Show(f); CView*p=f.GetActiveView(); if(!p->IsKindOf(RUNTIME_CLASS(CPreviewView))){puts("no preview");TerminateProcess(GetCurrentProcess(),0);} PV&pv=*(PV*)p; printf("state same %d toolbar %hs orig %d print %d pages %u zoom %u page %u doc %d\n",pv.m_pPreviewState==f.st,pv.m_pToolBar?pv.m_pToolBar->GetRuntimeClass()->m_lpszClassName:"0",pv.m_pOrigView==&v,pv.m_pPrintView==&v,pv.m_nPages,pv.m_nZoomState,pv.m_nCurrentPage,pv.GetDocument()==&f.doc);
 puts("pump"); Pump(); Show(f);
 for(UINT id:{(UINT)AFX_ID_PREVIEW_NEXT,(UINT)AFX_ID_PREVIEW_NUMPAGE,(UINT)AFX_ID_PREVIEW_PREV,(UINT)AFX_ID_PREVIEW_ZOOMIN,(UINT)AFX_ID_PREVIEW_ZOOMOUT}){ printf("-- cmd %x\n",id); HWND b=GetDlgItem(*pv.m_pToolBar,id); if(b) ::SendMessage(b,BM_CLICK,0,0); lg=false; Pump(); lg=true; printf("pages %u zoom %u page %u\n",pv.m_nPages,pv.m_nZoomState,pv.m_nCurrentPage); for(HWND h=GetWindow(*pv.m_pToolBar,GW_CHILD);h;h=GetWindow(h,GW_HWNDNEXT)) { WCHAR t[40]; GetWindowText(h,t,40); printf("  %x en %d '%ls'\n",GetDlgCtrlID(h),IsWindowEnabled(h),t);} }
 puts("close by frame"); f.SendMessage(WM_CLOSE); puts("returned"); printf("alive %d\n",IsWindow(f)); lg=false; Pump(); lg=true; Show(f);
 puts("rejected"); v.accept=false; v.SendMessage(WM_COMMAND,ID_FILE_PRINT_PREVIEW); puts("returned"); lg=false;Pump();lg=true; Show(f);
 puts("print from preview"); v.accept=true; v.SendMessage(WM_COMMAND,ID_FILE_PRINT_PREVIEW); lg=false;Pump();lg=true; puts("click"); f.GetActiveView()->SendMessage(WM_COMMAND,AFX_ID_PREVIEW_PRINT); puts("end"); lg=false;Pump();lg=true; Show(f);
 TerminateProcess(GetCurrentProcess(),0); }
