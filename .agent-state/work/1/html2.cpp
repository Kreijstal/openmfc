#include "../src/tests/ole_test_control.h"
#include <afxext.h>
#include <afxhtml.h>
#include "commock.h"
Mock browser("browser"),doc("doc"); Control object; int siteMode=0; int slotNav,slotDoc,slotDesign,slotNav2;
struct View : CHtmlEditView {
  LPCTSTR startdoc=L"start"; bool log=false; int depth=0;
  using CHtmlView::m_pBrowserApp;
  LPCTSTR GetStartDocument() override { puts(" GetStartDocument"); return startdoc; }
  void PostNcDestroy() override {puts(" ncdestroy");}
  BOOL DestroyWindow() override { puts(" DestroyWindow"); return CHtmlEditView::DestroyWindow(); }
  BOOL CreateControlSite(COleControlContainer*c,COleControlSite**s,UINT id,REFCLSID cl) override { printf(" site %d\n",cl==CLSID_WebBrowser); if(siteMode) return FALSE; *s=new COleControlSite(c); (*s)->m_pObject=&object; object.AddRef(); return TRUE; }
  LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if(log) printf(" msg %x\n", m); return CHtmlEditView::WindowProc(m,w,l);} 
  LRESULT DefWindowProc(UINT m, WPARAM w, LPARAM l) override { if(log) printf(" def %x\n", m); return CHtmlEditView::DefWindowProc(m,w,l);} 
  void OnPaintDraw(){}
  void OnPrepareDC(CDC*dc,CPrintInfo*i) override { if(log) puts(" preparedc"); CHtmlEditView::OnPrepareDC(dc,i);} 
  void OnDraw(CDC*) override { if(log) puts(" draw"); }
  UINT GetDHtmlCommandMapping(UINT id,BOOL&f,UINT&t) override { printf(" [map %u]",id); return id==101?7:id==102?(f=TRUE,8):~0u; }
  BOOL ExecHandler(UINT id) override { printf(" [exec %u]",id); return 0; }
  void On101(){ puts(" on101"); }
  DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(View,CHtmlEditView) ON_COMMAND(101,&View::On101) ON_COMMAND(102,&View::On101) ON_COMMAND(103,&View::On101) END_MESSAGE_MAP()
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit();
 object.provider=browser.As<IUnknown>();
 int last=0; browser.call=[&](int i,void**a){last=i;return E_NOTIMPL;}; browser.As<IWebBrowser2>()->Navigate(0,0,0,0,0); slotNav=last;browser.As<IWebBrowser2>()->Navigate2(0,0,0,0,0); slotNav2=last; browser.As<IWebBrowser2>()->get_Document(0); slotDoc=last;
 browser.query=[&](REFIID id,void**o)->HRESULT{ if(id==IID_IWebBrowser2){*o=&browser;browser.refs++;return S_OK;} return E_NOINTERFACE;};
 browser.call=[&](int i,void**a)->HRESULT{ if(i==slotNav||i==slotNav2){ printf(" Navigate%s",i==slotNav2?"2":""); if(i==slotNav) printf(" %ls",a[0]?(wchar_t*)a[0]:L"null"); for(int k=i==slotNav?1:0;k<5;++k){VARIANT*v=(VARIANT*)a[k]; if(!v)printf(" null");else printf(" vt%d:%d",v->vt,v->vt==VT_I4?v->lVal:v->vt==VT_BSTR?(int)SysStringLen(v->bstrVal):0);} puts(""); return E_FAIL;} printf(" browser slot %d\n",i); return E_FAIL;};
 CFrameWnd f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,300,200));
 for(LPCTSTR s:{L"start",L"",(LPCWSTR)0}) for(int m=0;m<2;++m){ siteMode=m; printf("== %ls %d\n",s?s:L"null",m); View v; v.startdoc=s; BOOL r=v.Create(0,L"title",WS_CHILD|WS_VISIBLE,CRect(1,2,103,104),&f,77); printf("create %d hwnd %d app %d\n",r,v.m_hWnd!=0,v.m_pBrowserApp.p==(void*)&browser); if(r){ CRect c; v.GetWindowRect(&c); f.ScreenToClient(&c); printf("rect %d %d %d %d style %x id %d\n",c.left,c.top,c.right,c.bottom,v.GetStyle(),v.GetDlgCtrlID());
   MSG q; while(PeekMessage(&q,0,0,0,PM_REMOVE)) DispatchMessage(&q);
   v.log=true; f.ShowWindow(SW_SHOW); v.Invalidate(); puts("update"); v.UpdateWindow(); printf("pending %d\n",GetUpdateRect(v,0,0)); v.Invalidate(); puts("OnPaint"); v.OnPaint(); printf("pending %d\n",GetUpdateRect(v,0,0)); v.log=false; 
   for(int id:{101,102,103}) { BOOL r=v.OnCmdMsg(id,CN_COMMAND,0,0); printf("cmd %d %d\n",id,r);} 
   v.DestroyWindow(); } v.m_pBrowserApp.Release(); printf("refs %d %d\n",browser.refs,object.refs); }
 TerminateProcess(GetCurrentProcess(),0); }
