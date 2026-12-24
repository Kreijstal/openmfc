// failures, odd states, MDI, accelerators
#include "pp.h"
CWinApp app; bool lg=true; int accepts=1; 
#define L(...) do{ if(lg) printf(__VA_ARGS__);}while(0)
const char* N(CObject*o){ return o?o->GetRuntimeClass()->m_lpszClassName:"0"; }
struct V:CView{ int id=0; CPreviewView*pv=0;
 void PostNcDestroy()override{ L(" V ncdestroy\n"); if(m_bAutoDel) delete this; } bool m_bAutoDel=false;
 void OnDraw(CDC*dc)override{ }
 BOOL OnPreparePrinting(CPrintInfo*i)override{ L(" prepare\n"); if(accepts==2) AfxThrowUserException(); if(!accepts) return FALSE; i->SetMaxPage(3); i->m_nNumPreviewPages=1; i->m_strPageDesc=L"Page %u\nPages %u-%u\n"; printer=i->m_pPD->m_pd.hDC=::CreateDCW(L"DISPLAY",0,0,0); return TRUE; }
 void OnBeginPrinting(CDC*dc,CPrintInfo*i)override{ L(" begin\n");} 
 void OnEndPrinting(CDC*dc,CPrintInfo*i)override{ L(" end\n");} 
 void OnActivateView(BOOL a,CView*n,CView*o)override{ L(" activate %d new %hs old %hs\n",a,N(n),N(o)); CView::OnActivateView(a,n,o);} 
 void OnActivateFrame(UINT n,CFrameWnd*f)override{ L(" activateframe %u %hs\n",n,N(f)); }
 void OnEndPrintPreview(CDC*dc,CPrintInfo*i,POINT p,CPreviewView*v)override{ L(" endpreview\n"); CView::OnEndPrintPreview(dc,i,p,v); }
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_SHOWWINDOW)L(" V show %d\n",(int)w); return CView::WindowProc(m,w,l);} 
 using CView::DoPrintPreview; void Prev(){ OnFilePrintPreview(); }
 DECLARE_DYNCREATE(V) DECLARE_MESSAGE_MAP() };
IMPLEMENT_DYNCREATE(V,CView)
BEGIN_MESSAGE_MAP(V,CView) ON_COMMAND(ID_FILE_PRINT_PREVIEW,&V::Prev) END_MESSAGE_MAP()
struct Doc:CDocument{ };
void state(const char*n,CPrintPreviewState*s){ if(!s){L("  %s null\n",n);return;} L("  %s pane %x menu %d states %lx old %hs proc %d accel %d\n",n,s->nIDMainPane,s->hMenu!=0,s->dwStates,N(s->pViewActiveOld),s->lpfnCloseProc!=0,s->hAccelTable!=0); }
template<class B> struct FrameT:B{ using B::m_hAccelTable;using B::m_hMenuDefault; using B::m_lpfnCloseProc;
 void PostNcDestroy()override{}
 void OnSetPreviewMode(BOOL b,CPrintPreviewState*s)override{ L(" %hs setpreviewmode %d\n",N(this),b); state("in",s); B::OnSetPreviewMode(b,s); state("out",s);  }
 void RecalcLayout(BOOL n)override{ L(" %hs recalc %d\n",N(this),n); B::RecalcLayout(n);} 
 BOOL DestroyWindow()override{ L(" %hs destroy\n",N(this)); return B::DestroyWindow(); }
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_CLOSE) L(" WM_CLOSE\n"); if(m==WM_COMMAND) L(" WM_COMMAND %x\n",LOWORD(w)); if(m==WM_SETMESSAGESTRING) L(" setmessage %x '%ls'\n",(UINT)w,l?(LPCWSTR)l:L"null"); if(m==WM_SETREDRAW)L(" setredraw %d\n",(int)w); if(m==WM_IDLEUPDATECMDUI)L(" idleupdate %d\n",(int)w); if(m==WM_SETFOCUS)L(" setfocus\n"); return B::WindowProc(m,w,l);} };
typedef FrameT<CFrameWnd> Frame; struct MFrame:FrameT<CMDIFrameWnd>{ BOOL OnCreateClient(LPCREATESTRUCT c,CCreateContext*)override{ return CreateClient(c,0);} }; typedef FrameT<CMDIChildWnd> Child;
template<class F> void Show(F&f){ CView*a=f.GetActiveView(); printf(" active %hs menu %d proc %d accel %d focus %x\n",N(a),::GetMenu(f)!=0,f.m_lpfnCloseProc!=0,f.m_hAccelTable!=0,GetFocus()?GetDlgCtrlID(GetFocus()):0); Tree(f); }
struct PV:CPreviewView{ PV(){L(" PV\n");} ~PV(){L(" ~PV\n");} BOOL okCreate=TRUE; static int mode; BOOL PreCreateWindow(CREATESTRUCT&c)override{ L(" PV precreate style %x ex %x id %x parent %d rect %d %d %d %d ctx %d\n",c.style,c.dwExStyle,(UINT)(UINT_PTR)c.hMenu,c.hwndParent!=0,c.x,c.y,c.cx,c.cy,c.lpCreateParams!=0); if(c.lpCreateParams){CCreateContext*x=(CCreateContext*)c.lpCreateParams; L("  ctx newclass %d doc %d templ %d last %hs frame %hs\n",x->m_pNewViewClass!=0,x->m_pCurrentDoc!=0,x->m_pNewDocTemplate!=0,N(x->m_pLastView),N(x->m_pCurrentFrame));} if(mode==1) return FALSE; return CPreviewView::PreCreateWindow(c);} void OnInitialUpdate()override{L(" PV initial\n");} void OnActivateView(BOOL a,CView*n,CView*o)override{ L(" PV activate %d new %hs old %hs\n",a,N(n),N(o)); CPreviewView::OnActivateView(a,n,o);} 
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_PAINT) L(" PV paint\n"); if(m==WM_DESTROY)L(" PV destroy\n"); return CPreviewView::WindowProc(m,w,l);} DECLARE_DYNCREATE(PV) }; int PV::mode=0; IMPLEMENT_DYNCREATE(PV,CPreviewView)
void Keys(HACCEL a){ ACCEL k[64]; int n=CopyAcceleratorTable(a,k,64); for(int i=0;i<n;++i) printf("  key %x flags %x cmd %x\n",k[i].key,k[i].fVirt&0x7f,k[i].cmd); }
int CALLBACK none(CFrameWnd*){return 0;}
int main(int argc,char**){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); Hook(); printer=0; Doc doc; doc.SetTitle(L"doc"); doc.m_bAutoDelete=FALSE;
 CMenu m; m.CreateMenu(); m.AppendMenu(0,1234,L"File"); ACCEL ac{FVIRTKEY,VK_F5,1234}; HACCEL acc=CreateAcceleratorTable(&ac,1);
 { Frame f; f.Create(0,L"frame",WS_OVERLAPPEDWINDOW|FWS_ADDTOTITLE,CRect(10,10,810,610)); app.m_pMainWnd=&f; f.SetMenu(&m); f.m_hMenuDefault=m;  f.m_hAccelTable=acc;
 V v; CCreateContext c; c.m_pCurrentDoc=&doc; v.Create(0,0,WS_CHILD|WS_VISIBLE|WS_BORDER,CRect(0,0,10,10),&f,AFX_IDW_PANE_FIRST,&c); f.SetActiveView(&v); f.RecalcLayout(TRUE); f.ShowWindow(SW_SHOW); f.UpdateWindow(); lg=false; Pump(); lg=true;
 puts("-- normal"); auto*s=new CPrintPreviewState; printf("%d\n",v.DoPrintPreview(AFX_IDD_PREVIEW_TOOLBAR,&v,RUNTIME_CLASS(PV),s)); Keys(f.m_hAccelTable); printf("focus %x\n",GetDlgCtrlID(GetFocus())); { MSG k{f,WM_KEYDOWN,VK_ESCAPE,0}; } PostMessage(GetFocus(),WM_KEYDOWN,VK_ESCAPE,1); puts("esc"); Pump(); printf("view %hs\n",N(f.GetActiveView())); if(f.GetActiveView()!=&v) f.SendMessage(WM_CLOSE); 
 puts("-- twice"); s=new CPrintPreviewState; v.DoPrintPreview(AFX_IDD_PREVIEW_TOOLBAR,&v,RUNTIME_CLASS(PV),s); puts("close cmd"); f.SendMessage(WM_COMMAND,AFX_ID_PREVIEW_CLOSE); printf("%hs\n",N(f.GetActiveView()));
 puts("-- syscommand close"); s=new CPrintPreviewState; v.DoPrintPreview(AFX_IDD_PREVIEW_TOOLBAR,&v,RUNTIME_CLASS(PV),s); f.SendMessage(WM_SYSCOMMAND,SC_CLOSE); printf("%hs\n",N(f.GetActiveView()));
 puts("-- bad toolbar"); s=new CPrintPreviewState; int r=v.DoPrintPreview(999,&v,RUNTIME_CLASS(PV),s); printf("ret %d\n",r); if(!r) {state("mine",s); delete s;} Show(f);
 if(argc>1){ puts("-- bad view"); PV::mode=1; s=new CPrintPreviewState; r=v.DoPrintPreview(AFX_IDD_PREVIEW_TOOLBAR,&v,RUNTIME_CLASS(PV),s); printf("ret %d\n",r); if(!r) {state("mine",s); delete s;} PV::mode=0; Show(f); }
 puts("-- no class"); s=new CPrintPreviewState; r=v.DoPrintPreview(AFX_IDD_PREVIEW_TOOLBAR,&v,RUNTIME_CLASS(CObject),s); printf("ret %d\n",r); if(!r){state("mine",s);delete s;}
 puts("-- refuse"); accepts=0; s=new CPrintPreviewState; r=v.DoPrintPreview(AFX_IDD_PREVIEW_TOOLBAR,&v,RUNTIME_CLASS(PV),s); printf("ret %d\n",r); accepts=1; printf("%hs\n",N(f.GetActiveView()));
 puts("-- noactive"); f.SetActiveView(0); s=new CPrintPreviewState; r=v.DoPrintPreview(AFX_IDD_PREVIEW_TOOLBAR,&v,RUNTIME_CLASS(PV),s); printf("ret %d\n",r); f.SendMessage(WM_CLOSE); printf("%hs\n",N(f.GetActiveView())); f.SetActiveView(&v);
 puts("-- state"); s=new CPrintPreviewState; s->dwStates=0; s->nIDMainPane=0; s->lpfnCloseProc=0; r=v.DoPrintPreview(AFX_IDD_PREVIEW_TOOLBAR,&v,RUNTIME_CLASS(PV),s); printf("ret %d\n",r); Show(f); f.SendMessage(WM_COMMAND,AFX_ID_PREVIEW_CLOSE); Show(f);
 puts("-- destroy frame in preview"); s=new CPrintPreviewState; v.DoPrintPreview(AFX_IDD_PREVIEW_TOOLBAR,&v,RUNTIME_CLASS(PV),s); f.m_hMenuDefault=0; f.DestroyWindow(); puts("gone"); }
 { puts("== MDI"); m.Detach(); m.CreateMenu(); CMenu sub; sub.CreatePopupMenu(); m.AppendMenu(MF_POPUP,(UINT_PTR)sub.Detach(),L"Window"); MFrame f; f.CFrameWnd::Create(0,L"mdi",WS_OVERLAPPEDWINDOW,CRect(10,10,810,610)); f.SetMenu(&m); f.m_hMenuDefault=m; app.m_pMainWnd=&f; f.m_hAccelTable=0; Child ch; ch.Create(0,L"child",WS_CHILD|WS_VISIBLE|WS_OVERLAPPEDWINDOW,CRect(0,0,300,200),&f);
  V v; CCreateContext c; c.m_pCurrentDoc=&doc; v.Create(0,0,WS_CHILD|WS_VISIBLE|WS_BORDER,CRect(0,0,10,10),&ch,AFX_IDW_PANE_FIRST,&c); ch.SetActiveView(&v); ch.RecalcLayout(TRUE); f.ShowWindow(SW_SHOW); lg=false; Pump(); lg=true; Show(f);
  auto*s=new CPrintPreviewState; printf("%d\n",v.DoPrintPreview(AFX_IDD_PREVIEW_TOOLBAR,&v,RUNTIME_CLASS(PV),s)); Show(f); printf("child active %hs\n",N(ch.GetActiveView())); f.SendMessage(WM_CLOSE); Show(f); printf("child active %hs\n",N(ch.GetActiveView())); ch.DestroyWindow(); f.DestroyWindow(); }
 puts("end"); TerminateProcess(GetCurrentProcess(),0); }
