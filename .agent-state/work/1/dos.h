#define NOMINMAX
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxdocob.h>
#include <afxpriv.h>
#include <atlbase.h>
#include <cstdio>
#include <vector>
#include <functional>
#include <map>
#include <string>
inline bool g_quiet=false;
inline void P(const char*f,...){ if(g_quiet)return; va_list a; va_start(a,f); vprintf(f,a); va_end(a); }
inline std::function<void()> g_t0;
#define T(...) (P("    " __VA_ARGS__), (g_t0?g_t0():void()), P("\n"))
inline HWND (*g_viewWnd)()=nullptr;
inline CString R(LPCRECT r){ CString s; if(!r) s=L"null"; else s.Format(L"(%d,%d,%d,%d)",r->left,r->top,r->right,r->bottom); return s; }
inline std::map<std::string,HRESULT> g_hr;   // results to return
inline std::function<void(const char*)> g_hook;
inline HRESULT Hr(const char*n,HRESULT d=S_OK){ if(g_hook) g_hook(n); auto i=g_hr.find(n); return i==g_hr.end()?d:i->second; }
template<class... I> struct Obj : I... { ULONG refs=1; STDMETHODIMP_(ULONG) AddRef() override {return ++refs;} STDMETHODIMP_(ULONG) Release() override {return --refs;} };
struct Win : Obj<IOleInPlaceFrame> { const char*n; HWND h=0; bool main; Win(const char*x,bool m):n(x),main(m){}
 STDMETHODIMP QueryInterface(REFIID i,void**o) override { *o=0; if(i!=IID_IUnknown&&i!=IID_IOleWindow&&i!=IID_IOleInPlaceUIWindow&&!(main&&i==IID_IOleInPlaceFrame)) return E_NOINTERFACE; *o=this; AddRef(); return S_OK; }
 STDMETHODIMP GetWindow(HWND*r) override { *r=h; return S_OK; } STDMETHODIMP ContextSensitiveHelp(BOOL b) override { T("%s.CSH %d",n,b); return S_OK; }
 STDMETHODIMP GetBorder(LPRECT r) override { T("%s.GetBorder",n); SetRect(r,0,0,600,400); return S_OK; }
 STDMETHODIMP RequestBorderSpace(LPCBORDERWIDTHS w) override { T("%s.RequestBorderSpace %S",n,R(w).GetString()); return S_OK; }
 STDMETHODIMP SetBorderSpace(LPCBORDERWIDTHS w) override { T("%s.SetBorderSpace %S",n,R(w).GetString()); return S_OK; }
 STDMETHODIMP SetActiveObject(IOleInPlaceActiveObject*o,LPCOLESTR s) override { T("%s.SetActiveObject %d '%S'",n,o!=0,s?s:L"null"); return S_OK; }
 STDMETHODIMP InsertMenus(HMENU m,LPOLEMENUGROUPWIDTHS w) override { T("%s.InsertMenus",n); AppendMenuW(m,MF_STRING,101,L"File"); AppendMenuW(m,MF_STRING,102,L"Window"); w->width[0]=w->width[4]=1; return S_OK; }
 STDMETHODIMP SetMenu(HMENU m,HOLEMENU,HWND) override { T("%s.SetMenu %d",n,m!=0); return S_OK; }
 STDMETHODIMP RemoveMenus(HMENU m) override { T("%s.RemoveMenus",n); while(RemoveMenu(m,0,MF_BYPOSITION)){} return S_OK; }
 STDMETHODIMP SetStatusText(LPCOLESTR) override { return S_OK; } STDMETHODIMP EnableModeless(BOOL) override { return S_OK; } STDMETHODIMP TranslateAccelerator(LPMSG,WORD) override { return S_FALSE; } };
struct IPSite : Obj<IOleInPlaceSite> { HWND h=0; Win*frame; Win*doc; const char*n="ip"; RECT pos{10,20,210,120},clip{0,0,500,300};
 STDMETHODIMP QueryInterface(REFIID i,void**o) override { *o=0; if(i==IID_IUnknown||i==IID_IOleWindow||i==IID_IOleInPlaceSite)*o=this; const char*s=i==IID_IUnknown?"IUnknown":i==IID_IOleInPlaceSite?"IOleInPlaceSite":i==IID_IOleDocumentSite?"IOleDocumentSite":i==IID_IOleClientSite?"IOleClientSite":i==IID_IOleWindow?"IOleWindow":"?"; T("%s.QI %s",n,s); if(!*o) return E_NOINTERFACE; AddRef(); return S_OK; }
 STDMETHODIMP GetWindow(HWND*r) override { T("%s.GetWindow",n); *r=h; return Hr("GetWindow"); } STDMETHODIMP ContextSensitiveHelp(BOOL b) override { return S_OK; }
 STDMETHODIMP CanInPlaceActivate() override { T("%s.CanInPlaceActivate",n); return Hr("CanInPlaceActivate"); }
 STDMETHODIMP OnInPlaceActivate() override { T("%s.OnInPlaceActivate",n); return Hr("OnInPlaceActivate"); } STDMETHODIMP OnUIActivate() override { T("%s.OnUIActivate",n); return Hr("OnUIActivate"); }
 STDMETHODIMP GetWindowContext(IOleInPlaceFrame**f,IOleInPlaceUIWindow**d,LPRECT p,LPRECT c,LPOLEINPLACEFRAMEINFO i) override { T("%s.GetWindowContext cb %u",n,i->cb); *f=0;*d=0; HRESULT hr=Hr("GetWindowContext"); if(FAILED(hr)) return hr; (*f=frame)->AddRef(); if(doc)(*d=doc)->AddRef(); *p=pos; *c=clip; i->fMDIApp=FALSE; i->hwndFrame=frame->h; i->haccel=0; i->cAccelEntries=0; return hr; }
 STDMETHODIMP Scroll(SIZE s) override { T("%s.Scroll",n); return S_OK; } STDMETHODIMP OnUIDeactivate(BOOL b) override { T("%s.OnUIDeactivate %d",n,b); return Hr("OnUIDeactivate"); }
 STDMETHODIMP OnInPlaceDeactivate() override { T("%s.OnInPlaceDeactivate focus %s",n,::GetFocus()==h?"inner":g_viewWnd&&::GetFocus()==g_viewWnd()?"view":"?"); return Hr("OnInPlaceDeactivate"); } STDMETHODIMP DiscardUndoState() override { return S_OK; } STDMETHODIMP DeactivateAndUndo() override { return S_OK; } STDMETHODIMP OnPosRectChange(LPCRECT r) override { T("%s.OnPosRectChange %S",n,R(r).GetString()); return S_OK; } };
struct DocSite : Obj<IOleDocumentSite> { std::function<HRESULT(IOleDocumentView*)> act; STDMETHODIMP QueryInterface(REFIID i,void**o) override { *o=0; if(i==IID_IUnknown||i==IID_IOleDocumentSite){*o=this;AddRef();return S_OK;} T("docsite.QI ?"); return E_NOINTERFACE; }
 STDMETHODIMP ActivateMe(IOleDocumentView*v) override { T("docsite.ActivateMe %d",v!=0); HRESULT h=Hr("ActivateMe"); if(FAILED(h)) return h; return act?act(v):h; } };
struct Site : Obj<IOleClientSite> { IPSite*ip=0; DocSite*ds=0; std::function<HRESULT()> save;
 STDMETHODIMP QueryInterface(REFIID i,void**o) override { *o=0; if(i==IID_IUnknown||i==IID_IOleClientSite){*o=this;AddRef();return S_OK;} if(ip&&(i==IID_IOleInPlaceSite||i==IID_IOleWindow)) return ip->QueryInterface(i,o); if(ds&&i==IID_IOleDocumentSite) return ds->QueryInterface(i,o); return E_NOINTERFACE; }
 STDMETHODIMP SaveObject() override { T("site.SaveObject"); return save?save():Hr("SaveObject"); } STDMETHODIMP GetMoniker(DWORD a,DWORD w,IMoniker**m) override { T("site.GetMoniker %lu %lu",a,w); *m=0; return E_NOTIMPL; } STDMETHODIMP GetContainer(IOleContainer**c) override { *c=0; return E_NOINTERFACE; }
 STDMETHODIMP ShowObject() override { T("site.ShowObject"); return S_OK; } STDMETHODIMP OnShowWindow(BOOL b) override { T("site.OnShowWindow %d",b); return S_OK; } STDMETHODIMP RequestNewObjectLayout() override { return E_NOTIMPL; } };
enum { ID_MINE=0x8001, ID_CHECKED, ID_DIS, ID_TEXT, ID_NOHAND };
const GUID kGroup={0x12345678,1,2,{3,4,5,6,7,8,9,10}}, kGroup2={0x12345679,1,2,{3,4,5,6,7,8,9,10}};
struct View : CView { DECLARE_DYNCREATE(View) static inline View* last=0; static inline int alive=0; int pages=3; bool refuse=false; bool cont=true; HDC dc=0; int abortAt=0; bool thr=false; View(){last=this;alive++;} ~View(){ if(last==this)last=0; alive--; }
 void OnDraw(CDC*) override {}
 void Info(const char*n,CDC*d,CPrintInfo*i){ T("view.%s dc %d info prev %d dir %d cont %d cur %u page '%S' min %u max %u from %u to %u docobj %d flags %lx offs %d rect %S hdc %d",n,d!=0,i->m_bPreview,i->m_bDirect,i->m_bContinuePrinting,i->m_nCurPage,i->m_strPageDesc.IsEmpty()?L"":L"desc",i->GetMinPage(),i->GetMaxPage(),i->GetFromPage(),i->GetToPage(),i->m_bDocObject,i->m_dwFlags,i->m_nOffsetPage,n[0]=='P'?L"":R(i->m_rectDraw).GetString(),i->m_pPD?(int)(i->m_pPD->m_pd.hDC!=0):-1); if(g_hook) g_hook(n); }
 BOOL OnPreparePrinting(CPrintInfo*i) override { Info("Prepare",0,i); if(refuse) return FALSE; i->SetMinPage(1); if(pages>0) i->SetMaxPage(pages); BOOL r=DoPreparePrinting(i); Info("Prepared",0,i); T("-> %d",r); return r; }
 void OnBeginPrinting(CDC*d,CPrintInfo*i) override { Info("Begin",d,i); } void OnEndPrinting(CDC*d,CPrintInfo*i) override { Info("End",d,i); }
 void OnPrepareDC(CDC*d,CPrintInfo*i) override { if(!i) return; Info("PrepareDC",d,i); CView::OnPrepareDC(d,i); if(abortAt&&(int)i->m_nCurPage>=abortAt) i->m_bContinuePrinting=FALSE; }
 void OnPrint(CDC*d,CPrintInfo*i) override { Info("Print",d,i); if(thr) AfxThrowUserException(); d->Rectangle(10,10,100,100); }
 void OnActivateView(BOOL a,CView*x,CView*y) override { T("view.OnActivateView %d",a); CView::OnActivateView(a,x,y); }
 afx_msg void OnMine(){ T("view.OnMine"); } afx_msg void OnUMine(CCmdUI*u){ T("view.upd mine idx %u max %u id %u",u->m_nIndex,u->m_nIndexMax,u->m_nID); u->Enable(TRUE); } afx_msg void OnUCheck(CCmdUI*u){ u->Enable(); u->SetCheck(1); u->SetText(L"Checked text"); } afx_msg void OnUDis(CCmdUI*u){ u->Enable(FALSE); u->SetText(L"Dis text"); } afx_msg void OnUText(CCmdUI*u){ u->SetText(L"Only text"); } afx_msg void OnNo(){ T("view.cmd %x",0); }
 DECLARE_MESSAGE_MAP() DECLARE_OLECMD_MAP() };
struct Frm : CFrameWnd { DECLARE_DYNCREATE(Frm) };
struct IPF : COleDocIPFrameWnd { DECLARE_DYNCREATE(IPF) static inline IPF*last=0; static inline int alive=0; IPF(){last=this;alive++;} ~IPF(){ if(last==this)last=0; alive--; } using COleDocIPFrameWnd::m_bUIActive;
 void RepositionFrame(LPCRECT a,LPCRECT b) override { T("ipf.RepositionFrame %S %S",R(a).GetString(),R(b).GetString()); COleDocIPFrameWnd::RepositionFrame(a,b); }
 static inline bool logCmd=false; BOOL OnCmdMsg(UINT i,int c,void*e,AFX_CMDHANDLERINFO*h) override { if(logCmd) T("ipf.OnCmdMsg %x %d %d %d",i,c,e!=0,h!=0); BOOL r=COleDocIPFrameWnd::OnCmdMsg(i,c,e,h); if(logCmd) T("ipf.OnCmdMsg -> %d",r); return r; }
 BOOL OnCreateControlBars(CFrameWnd*a,CFrameWnd*b) override { T("ipf.OnCreateControlBars"); return COleDocIPFrameWnd::OnCreateControlBars(a,b); }
 void OnRequestPositionChange(LPCRECT r) override { T("ipf.OnRequestPositionChange %S",R(r).GetString()); COleDocIPFrameWnd::OnRequestPositionChange(r); } };
struct Srv; struct Doc; 
struct Item : CDocObjectServerItem { Item(COleServerDoc*d):CDocObjectServerItem(d,TRUE){} BOOL OnDraw(CDC*,CSize&s) override { s=CSize(1000,1000); return TRUE; } BOOL OnGetExtent(DVASPECT a,CSize&s) override { s=CSize(2540,1270); return a==DVASPECT_CONTENT; }
 void OnShow() override { T("item.OnShow"); CDocObjectServerItem::OnShow(); } void OnHide() override { T("item.OnHide"); CDocObjectServerItem::OnHide(); } void OnOpen() override { T("item.OnOpen"); CDocObjectServerItem::OnOpen(); } void OnDoVerb(LONG v) override { T("item.OnDoVerb %ld",v); CDocObjectServerItem::OnDoVerb(v); } };
struct Srv : CDocObjectServer { static inline int alive=0; static inline Srv*last=0; Srv(COleServerDoc*d,IOleDocumentSite*s):CDocObjectServer(d,s){alive++;last=this;} ~Srv(){alive--; if(last==this)last=0;} bool own=false; HRESULT over=S_OK;
 using CCmdTarget::m_pModuleState; using CDocObjectServer::m_pDocSite; using CDocObjectServer::m_pOwner; using CDocObjectServer::m_nFirstPage; using CDocObjectServer::m_pContinueCallback; using CDocObjectServer::m_pViewSite; using CDocObjectServer::OnExecOleCmd; using CDocObjectServer::OnSetItemRects; using CDocObjectServer::DoPreparePrinting; using CDocObjectServer::DoPrepareDC; using CDocObjectServer::DoPrint; using CDocObjectServer::DoBeginPrinting; using CDocObjectServer::DoEndPrinting;
 void OnApplyViewState(CArchive&a) override { T("srv.OnApplyViewState"); int x=0; if(own){ a>>x; T("value %x",x); } CDocObjectServer::OnApplyViewState(a); } void OnSaveViewState(CArchive&a) override { T("srv.OnSaveViewState"); if(own) a<<(int)0x1234; CDocObjectServer::OnSaveViewState(a); }
 HRESULT OnActivateView() override { T("srv.OnActivateView"); HRESULT h=Hr("OnActivateView"); if(FAILED(h)) return h; h=CDocObjectServer::OnActivateView(); T("srv.OnActivateView -> %08lx",h); return h; } void OnCloseDocument() override { T("srv.OnCloseDocument"); CDocObjectServer::OnCloseDocument(); } };
struct Doc : COleServerDoc { DECLARE_DYNCREATE(Doc) static inline int alive=0; static inline Doc*last=0; bool noserver=false; HRESULT exec=E_NOTIMPL; Doc(){alive++;last=this;} ~Doc(){alive--; T("~Doc"); if(last==this)last=0;} 
 COleServerItem*OnGetEmbeddedItem() override { return new Item(this); } BOOL GetFileTypeString(CString&t) override { t=L"Test"; return TRUE; }
 CDocObjectServer*GetDocObjectServer(LPOLEDOCUMENTSITE s) override { T("doc.GetDocObjectServer"); return noserver?nullptr:new Srv(this,s); }
 COleIPFrameWnd*IP(){return m_pInPlaceFrame;} CDocObjectServer*Server(){return m_pDocObjectServer;} using CCmdTarget::m_pModuleState; using COleServerDoc::m_pDocObjectServer; using COleServerDoc::m_pInPlaceFrame; using COleServerDoc::m_lpClientSite; using CDocument::m_bAutoDelete;
 HRESULT OnExecOleCmd(const GUID*g,DWORD c,DWORD o,VARIANTARG*i,VARIANTARG*u) override { T("doc.OnExecOleCmd %d %lu %lu %d %d",g==0?0:*g==kGroup?1:*g==kGroup2?2:3,c,o,i!=0,u!=0); if(exec==0x1234) return COleServerDoc::OnExecOleCmd(g,c,o,i,u); return exec; }
 void OnSetItemRects(LPCRECT a,LPCRECT b) override { T("doc.OnSetItemRects %S %S",R(a).GetString(),R(b).GetString()); COleServerDoc::OnSetItemRects(a,b); }
 void OnDeactivate() override { T("doc.OnDeactivate"); COleServerDoc::OnDeactivate(); } void OnDeactivateUI(BOOL b) override { T("doc.OnDeactivateUI %d",b); COleServerDoc::OnDeactivateUI(b); } void OnShowDocument(BOOL b) override { T("doc.OnShowDocument %d",b); COleServerDoc::OnShowDocument(b); }
 void OnClose(OLECLOSE c) override { T("doc.OnClose %d",c); COleServerDoc::OnClose(c); } void OnCloseDocument() override { T("doc.OnCloseDocument"); COleServerDoc::OnCloseDocument(); }
 COleIPFrameWnd*CreateInPlaceFrame(CWnd*w) override { T("doc.CreateInPlaceFrame %d",w!=0); auto*f=COleServerDoc::CreateInPlaceFrame(w); T("doc.CreateInPlaceFrame ->%d",f!=0); return f; } void DestroyInPlaceFrame(COleIPFrameWnd*f) override { T("doc.DestroyInPlaceFrame vis %d focus in %d",(int)::IsWindowVisible(f->m_hWnd),(int)::IsChild(f->m_hWnd,::GetFocus())); COleServerDoc::DestroyInPlaceFrame(f); }
 void OnFrameWindowActivate(BOOL b) override { T("doc.OnFrameWindowActivate %d",b); COleServerDoc::OnFrameWindowActivate(b); } void OnDocWindowActivate(BOOL b) override { T("doc.OnDocWindowActivate %d",b); COleServerDoc::OnDocWindowActivate(b); } void OnShowControlBars(CFrameWnd*f,BOOL b) override { T("doc.OnShowControlBars %d %d",f!=0,b); COleServerDoc::OnShowControlBars(f,b); } void OnResizeBorder(LPCRECT r,LPOLEINPLACEUIWINDOW w,BOOL b) override { T("doc.OnResizeBorder %S %d %d",R(r).GetString(),w!=0,b); COleServerDoc::OnResizeBorder(r,w,b); }
 afx_msg void OnDocCmd(){ T("doc.OnDocCmd"); } afx_msg void OnUPrint(CCmdUI*u){ u->Enable(); } DECLARE_MESSAGE_MAP() DECLARE_OLECMD_MAP() };
inline CRuntimeClass*g_viewClass=nullptr;
struct Tmpl : CSingleDocTemplate { Tmpl():CSingleDocTemplate(0,RUNTIME_CLASS(Doc),RUNTIME_CLASS(Frm),RUNTIME_CLASS(View)){ m_pOleFrameClass=RUNTIME_CLASS(IPF); m_pOleViewClass=RUNTIME_CLASS(View); } void LoadTemplate() override {}
 BOOL GetDocString(CString&t,DocStringIndex i) const override { return AfxExtractSubString(t,L"Window\nName\nTest\nFilter (*.xyz)\n.xyz\nTest\nTest",i); }
 CFrameWnd*CreateNewFrame(CDocument*d,CFrameWnd*) override { auto*f=new Frm; f->Create(nullptr,L"Server",WS_OVERLAPPEDWINDOW,CRect(0,0,300,200)); CCreateContext c; c.m_pCurrentDoc=d; c.m_pNewViewClass=g_viewClass?g_viewClass:RUNTIME_CLASS(View); f->CreateView(&c,AFX_IDW_PANE_FIRST); return f; } };
extern Tmpl*g_t; inline std::function<Tmpl*()> g_make=[]{ return new Tmpl; };
struct Host { HWND top,inner; Win frame{"frame",true},docw{"docw",false}; IPSite ip,ip2; DocSite ds; Site site; Doc*doc; CComPtr<IOleObject> obj; CComPtr<IPersistStorage> ps; CComPtr<IOleDocument> od; CComPtr<IOleDocumentView> ov; CComPtr<IOleCommandTarget> ct; CComPtr<IPrint> pr;
 template<class I> HRESULT Q(CComPtr<I>&p){ return doc->ExternalQueryInterface(&__uuidof(I),(void**)&p); }
 Host(bool docsite=true){ top=CreateWindowExW(0,L"STATIC",L"",WS_POPUP|WS_VISIBLE|WS_CLIPCHILDREN,0,0,640,480,0,0,0,0); inner=CreateWindowExW(0,L"STATIC",L"",WS_CHILD|WS_VISIBLE|WS_CLIPCHILDREN,20,40,500,300,top,0,0,0); frame.h=top; docw.h=inner; ip.h=ip2.h=inner; ip.frame=ip2.frame=&frame; ip.doc=ip2.doc=&docw; ip2.n="ip2"; site.ip=&ip; site.ds=docsite?&ds:nullptr;
   bool q=g_quiet; g_quiet=true; g_t=g_make(); AfxGetApp()->AddDocTemplate(g_t); doc=(Doc*)g_t->OpenDocumentFile(nullptr,FALSE); g_quiet=q; Q(obj); Q(ps); CComPtr<ILockBytes> lb; CComPtr<IStorage> st; CreateILockBytesOnHGlobal(0,TRUE,&lb); StgCreateDocfileOnILockBytes(lb,STGM_CREATE|STGM_READWRITE|STGM_SHARE_EXCLUSIVE,0,&st); ps->InitNew(st); doc->SetModifiedFlag(FALSE); }
 void Attach(){ HRESULT h=obj->SetClientSite(&site); P("SetClientSite %08lx\n",h); Q(od); Q(ov); Q(ct); Q(pr); }
 CString Refs(){ CString s; s.Format(L"doc%ld ip%lu ip2:%lu ds%lu site%lu frame%lu docw%lu",Doc::last?Doc::last->m_dwRef:-1,ip.refs,ip2.refs,ds.refs,site.refs,frame.refs,docw.refs); return s; }
 void State(){ P("  state %S ipf %d ui %d vis %d parent %d",Refs().GetString(),IPF::alive,IPF::last?(int)IPF::last->m_bUIActive:-1,IPF::last?(int)::IsWindowVisible(IPF::last->m_hWnd):-1,IPF::last?(int)(::GetParent(IPF::last->m_hWnd)==inner):-1); if(IPF::last){ RECT r; ::GetWindowRect(IPF::last->m_hWnd,&r); MapWindowPoints(0,inner,(POINT*)&r,2); P(" rect %S pos %S clip %S",R(&r).GetString(),L"",L""); } { HWND f=::GetFocus(),a=::GetActiveWindow(); auto nm=[&](HWND w)->const char*{ return !w?"0":View::last&&w==View::last->m_hWnd?"view":IPF::last&&w==IPF::last->m_hWnd?"ipf":w==top?"top":w==inner?"inner":View::last&&w==::GetAncestor(View::last->m_hWnd,GA_ROOT)?"frm":"other"; }; P(" focus %s active %s",nm(f),nm(a)); } if(Srv::last) P(" vs %s first %ld",Srv::last->m_pViewSite==&ip?"ip":Srv::last->m_pViewSite==&ip2?"ip2":Srv::last->m_pViewSite?"other":"0",Srv::last->m_nFirstPage); P("\n"); }
};
inline HRESULT Run(const std::function<HRESULT()>&f){ return f(); }
__declspec(noinline) inline HRESULT Seh(const std::function<HRESULT()>&f){ __try { return Run(f); } __except(GetExceptionCode()==EXCEPTION_ACCESS_VIOLATION?1:0){ printf(" CRASH\n"); return 0xdead; } }
inline HRESULT Safe(const std::function<HRESULT()>&f){ try { return Seh(f); } catch(CException*e){ printf(" EXCEPTION\n"); e->Delete(); return 0xeeee; } }
#define CALL(x) do{ P("%s\n",#x); HRESULT h_=Safe([&]()->HRESULT{ return (x); }); P(" = %08lx\n",h_); }while(0)
#define DOS_IMPL IMPLEMENT_DYNCREATE(View,CView) IMPLEMENT_DYNCREATE(Frm,CFrameWnd) IMPLEMENT_DYNCREATE(IPF,COleDocIPFrameWnd) IMPLEMENT_DYNCREATE(Doc,COleServerDoc) \
 BEGIN_MESSAGE_MAP(View,CView) ON_COMMAND(ID_MINE,&ThisClass::OnMine) ON_UPDATE_COMMAND_UI(ID_MINE,&ThisClass::OnUMine) ON_COMMAND(ID_CHECKED,&ThisClass::OnMine) ON_UPDATE_COMMAND_UI(ID_CHECKED,&ThisClass::OnUCheck) ON_COMMAND(ID_DIS,&ThisClass::OnMine) ON_UPDATE_COMMAND_UI(ID_DIS,&ThisClass::OnUDis) ON_COMMAND(ID_TEXT,&ThisClass::OnMine) ON_UPDATE_COMMAND_UI(ID_TEXT,&ThisClass::OnUText) END_MESSAGE_MAP() \
 BEGIN_OLECMD_MAP(View,CView) ON_OLECMD(&kGroup,7,ID_MINE) ON_OLECMD(NULL,OLECMDID_STOP,ID_MINE) END_OLECMD_MAP() \
 BEGIN_MESSAGE_MAP(Doc,COleServerDoc) ON_COMMAND(ID_EDIT_COPY,&ThisClass::OnDocCmd) ON_COMMAND(ID_FILE_PRINT,&ThisClass::OnDocCmd) ON_UPDATE_COMMAND_UI(ID_FILE_PRINT,&ThisClass::OnUPrint) END_MESSAGE_MAP() \
 BEGIN_OLECMD_MAP(Doc,COleServerDoc) ON_OLECMD_COPY() ON_OLECMD_PRINT() ON_OLECMD(&kGroup,1,ID_MINE) ON_OLECMD(&kGroup,2,ID_CHECKED) ON_OLECMD(&kGroup,3,ID_DIS) ON_OLECMD(&kGroup,4,ID_TEXT) ON_OLECMD(&kGroup,5,ID_NOHAND) END_OLECMD_MAP() \
 Tmpl*g_t;
const CLSID kDocClass={0x7a6d1c31,0x4d10,0x4b0c,{0x9a,0x11,0x61,0x22,0x5b,0x0c,0x3d,0x56}};
struct App : CWinApp { int DoMessageBox(LPCTSTR t,UINT,UINT) override { T("MessageBox '%S'",t); return IDNO; } };
inline void Init(){ g_viewWnd=[]()->HWND{ return View::last?View::last->m_hWnd:nullptr; }; setvbuf(stdout,nullptr,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); OleInitialize(0); AfxOleInit(); AfxGetApp()->m_pszAppName=_tcsdup(L"App"); AfxGetModuleState()->m_lpszCurrentAppName=AfxGetApp()->m_pszAppName; g_t=new Tmpl; AfxGetApp()->AddDocTemplate(g_t); }
#define DONE TerminateProcess(GetCurrentProcess(),0)
