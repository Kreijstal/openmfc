#include <afxwin.h>
#include <afxext.h>
#include <afxhtml.h>
#include <afxpriv.h>
#include <vector>
#include <atlbase.h>
#include <mshtmcid.h>
#include "commock.h"
CWinApp app;
struct View : CHtmlEditView {
  bool log=false; int execResult=1;
  UINT GetDHtmlCommandMapping(UINT id,BOOL&f,UINT&t) override { printf(" [map %u f%d t%u]",id,f,t); if(id<100||id>=104) return id==105?0:CHtmlEditView::GetDHtmlCommandMapping(id,f,t); f=id==103; t=id==103?0:id-100; return id+1000; }
  BOOL ExecHandler(UINT id) override { printf(" [exec %u]",id); return execResult; }
  using CHtmlView::m_pBrowserApp;
  void PostNcDestroy() override {}
  LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if(log) printf(" msg %x\n", m); return CHtmlEditView::WindowProc(m,w,l);} 
  LRESULT DefWindowProc(UINT m, WPARAM w, LPARAM l) override { if(log) printf(" def %x\n", m); return CHtmlEditView::DefWindowProc(m,w,l);} 
};
struct UI:CCmdUI{ void Enable(BOOL b)override{printf(" enable %d",b);} void SetCheck(int c)override{printf(" check %d",c);} void SetRadio(BOOL b)override{printf(" radio %d",b);} void SetText(LPCTSTR)override{printf(" text");} };
HRESULT docqi=S_OK; HRESULT getdoc=S_OK; bool nulldoc=false; OLECMDF flags=(OLECMDF)0; HRESULT qs=S_OK, ex=S_OK; bool notarget=false;
int slotDesign,slotDoc;
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); AfxEnableControlContainer();
 Mock browser("browser"),doc("doc"),target("target");
 doc.query=[&](REFIID id,void**o){ if(id==IID_IHTMLDocument2){ if(docqi!=S_OK)return docqi; *o=&doc;doc.refs++;return S_OK;} if(id==IID_IOleCommandTarget){puts(" qi target"); if(notarget) return E_NOINTERFACE; *o=&target;target.refs++;return S_OK;} if(id==IID_IDispatch){*o=&doc;doc.refs++;return S_OK;} LPOLESTR s;StringFromIID(id,&s);printf(" doc qi %ls\n",s);return E_NOINTERFACE;};
 browser.query=[&](REFIID id,void**o){ *o=&browser;browser.refs++;return S_OK;};
 int last=0; doc.call=[&](int i,void**a){last=i;return E_NOTIMPL;}; doc.As<IHTMLDocument2>()->put_designMode(nullptr); slotDesign=last;
 browser.call=[&](int i,void**a){last=i;return E_NOTIMPL;}; browser.As<IWebBrowser2>()->get_Document(nullptr); slotDoc=last;
 doc.call=[&](int i,void**a)->HRESULT{ if(i==slotDesign) printf(" designMode %ls\n",(wchar_t*)a[0]); else printf(" doc slot %d\n",i); return S_OK;};
 browser.call=[&](int i,void**a)->HRESULT{ if(i==slotDoc){ *(void**)a[0]=0; if(nulldoc) return getdoc; if(getdoc==S_OK){*(void**)a[0]=&doc;doc.refs++;} return getdoc;} printf(" browser slot %d\n",i); return S_OK;};
 target.call=[&](int i,void**a)->HRESULT{ GUID g=a[0]?*(GUID*)a[0]:GUID{}; printf(" %s mshtml %d", i==3?"QueryStatus":"Exec", g==CGID_MSHTML); if(i==3){ OLECMD*c=(OLECMD*)a[2]; printf(" n %lu id %lu f %lu text %p\n",(ULONG)(ULONG_PTR)a[1],c->cmdID,c->cmdf,a[3]); c->cmdf=flags; return qs;} printf(" id %lu opt %lu in %p out %p\n",(ULONG)(ULONG_PTR)a[1],(ULONG)(ULONG_PTR)a[2],a[3],a[4]); return ex;};
 View v; std::vector<UINT> ids;
 for(UINT i=0;i<0x10010;++i){ BOOL h=77; UINT t=77; UINT r=v.CHtmlEditView::GetDHtmlCommandMapping(i,h,t); if(r!=~0u||h||t) ids.push_back(i),printf("map %u -> %u func %d type %u exec %d\n",i,r,h,t,v.CHtmlEditView::ExecHandler(i)); if(v.CHtmlEditView::ExecHandler(i)) printf("exec %u\n",i); }
 { BOOL h=77; UINT t=77; for(UINT i:{0xffffffffu,0x80000000u,0x1e122u}) printf("map %x -> %x %d %d\n",i,v.CHtmlEditView::GetDHtmlCommandMapping(i,h,t),h,t);} 
 printf("start %ls\n",v.GetStartDocument());
 auto get=[&](const char*n){ IHTMLDocument2*d=(IHTMLDocument2*)0x55; BOOL r=v.GetDHtmlDocument(&d); printf("%s get %d doc %d null %d refs %d %d\n",n,r,d==(void*)&doc,!d,doc.refs,browser.refs); if(d&&d!=(void*)0x55) doc.refs=1; };
 v.m_pBrowserApp=browser.As<IWebBrowser2>(); get("ok"); getdoc=E_FAIL; get("fail"); getdoc=S_FALSE; get("sfalse"); getdoc=S_OK; nulldoc=true; get("nulldoc"); nulldoc=false; docqi=E_NOINTERFACE; get("noqi"); docqi=S_FALSE; get("qi sfalse"); docqi=S_OK; 
 puts("navigate"); v.OnNavigateComplete2(L"x"); v.OnNavigateComplete2(nullptr); docqi=E_NOINTERFACE; v.OnNavigateComplete2(L"x"); docqi=S_OK; printf("refs %d %d\n",doc.refs,target.refs);
 CPrintInfo pi; printf("prepare %d %d\n",v.OnPreparePrinting(&pi),v.OnPreparePrinting(nullptr));
 auto cmd=[&](UINT id,int code){ UI ui; ui.m_nID=id; ui.m_bContinueRouting=5; ui.m_bEnableChanged=5; ui.m_nIndexMax=1; AFX_CMDHANDLERINFO inf{}; BOOL r=v.OnCmdMsg(id,code,code==CN_UPDATE_COMMAND_UI?&ui:nullptr,nullptr); printf("  cmd %x %d -> %d cont %d chg %d refs %d %d\n",id,code,r,ui.m_bContinueRouting,ui.m_bEnableChanged,doc.refs,target.refs); inf={}; r=v.OnCmdMsg(id,code,code==CN_UPDATE_COMMAND_UI?&ui:nullptr,&inf); printf("  info -> %d %p %d\n",r,inf.pTarget,inf.pmf!=nullptr); };
 UINT bold=101;
 for(UINT id:{100u,101u,102u,103u,105u,1234u}) for(int c:{(int)CN_COMMAND,(int)CN_UPDATE_COMMAND_UI,5}){ for(int f:{0,1,2,3,4,6,7,(int)0x10,0x13}){ if(c!=CN_UPDATE_COMMAND_UI&&f>3)break; flags=(OLECMDF)f; printf("flags %d\n",f); cmd(id,c);} }
 flags=(OLECMDF)7; qs=E_FAIL; ex=E_FAIL; puts("fails"); cmd(bold,0); cmd(bold,-1); qs=ex=S_FALSE; puts("sfalse"); cmd(bold,0); cmd(bold,-1); qs=ex=S_OK; notarget=true; puts("notarget"); cmd(bold,0); cmd(bold,-1); notarget=false; docqi=E_FAIL; puts("nodoc"); cmd(bold,0); cmd(bold,-1); docqi=S_OK;
 v.m_pBrowserApp.Release(); puts("nobrowser"); if(__argc>1) cmd(bold,0); cmd(bold,-1);
 TerminateProcess(GetCurrentProcess(),0); }
