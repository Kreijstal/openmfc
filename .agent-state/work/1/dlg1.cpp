#include "occ.h"
CWinApp app;
struct Dlg:CDialog{ int ok=1; BOOL OnInitDialog()override{ L("OnInitDialog cont %d focus %d",GetControlContainer()!=nullptr,::GetFocus()?::GetDlgCtrlID(::GetFocus()):-1); Show("init"); return CDialog::OnInitDialog(); }
 void Show(const char*w){ printf("  [%s] z:",w); for(HWND h=::GetWindow(m_hWnd,GW_CHILD);h;h=::GetWindow(h,GW_HWNDNEXT)){ wchar_t c[20]; GetClassName(h,c,20); RECT r; ::GetWindowRect(h,&r); ::MapWindowPoints(0,m_hWnd,(POINT*)&r,2); printf(" %d(%ls %ld,%ld,%ld,%ld st%lx help%lu)",::GetDlgCtrlID(h),c,r.left,r.top,r.right,r.bottom,::GetWindowLong(h,GWL_STYLE)&0xffff0000,::GetWindowContextHelpId(h)); } puts(""); if(auto*c=GetControlContainer()){ printf("  [%s] list:",w); for(POSITION p=c->m_listSitesOrWnds.GetHeadPosition();p;){ auto*e=c->m_listSitesOrWnds.GetNext(p); if(e->m_pSite) printf(" S%d(%s%s%lx r%ld,%ld,%ld,%ld)",e->m_pSite->GetDlgCtrlID(),e->m_hWnd?"hwnd!":"",e->m_pSite->m_bIsWindowless?"wl ":"",e->m_pSite->m_dwStyle,e->m_pSite->m_rect.left,e->m_pSite->m_rect.top,e->m_pSite->m_rect.right,e->m_pSite->m_rect.bottom); else printf(" W%d%s",::GetDlgCtrlID(e->m_hWnd),e->m_bAutoRadioButton?"r":""); } printf(" map %lld wl %d act %d foc %d\n",c->m_siteMap.GetCount(),c->m_nWindowlessControls,c->m_pSiteUIActive?c->m_pSiteUIActive->m_nID:-1,c->m_pSiteFocus?c->m_pSiteFocus->m_nID:-1); } }
 using CWnd::GetControlContainer; };
static void Run(const char*name,Tmpl&t,Init&i,bool noinit=false){ printf("== %s\n",name); { Dlg d; BOOL r=d.CreateIndirect(t.p(),nullptr,noinit?nullptr:i.p()); printf("  created %d hwnd %d\n",r,d.m_hWnd!=0); if(d.m_hWnd){ d.Show("made"); L("destroy"); d.DestroyWindow(); } L("destroyed cont %d",d.GetControlContainer()!=0); } printf("  alive %d\n",g_alive); }
static Item W(const wchar_t*c,DWORD id,DWORD st,int x,int y){ return Item{c,L"t",WS_CHILD|WS_VISIBLE|st,x,y,20,10,id}; }
int main(){ setvbuf(stdout,nullptr,_IONBF,0); RegAll(); AfxEnableControlContainer();
 for(int ex=0;ex<2;ex++){ Tmpl t(ex); Init in; t.add(W(L"edit",1,WS_TABSTOP,0,0)); Item c=DLGCTL(0,100,WS_TABSTOP|WS_GROUP,30,0,40,20); c.help=55; t.add(c); t.add(W(L"button",2,WS_TABSTOP,0,20)); t.add(DLGCTL(3,101,WS_TABSTOP,30,30,40,20)); t.add(DLGCTL(1,102,WS_TABSTOP|WS_DISABLED,80,30,40,20)); t.add(W(L"static",3,0,0,40)); g_ambient=!ex;
  in.rec(100,WM_OCC_INITNEW,{}); in.rec(101,WM_OCC_INITNEW,{}); in.rec(102,WM_OCC_INITNEW,{}); Run(ex?"mixed ex":"mixed",t,in); }
 g_ambient=false;
 { Tmpl t(true); Init in; t.add(DLGCTL(0,100,0,30,0,40,20)); t.add(W(L"edit",1,WS_TABSTOP,0,0)); Run("no init",t,in,true); }
 { Tmpl t(true); Init in; t.add(DLGCTL(0,100,0,30,0,40,20)); t.add(W(L"edit",1,WS_TABSTOP,0,0)); Run("empty init",t,in); }
 { Tmpl t(true); Init in; t.add(DLGCTL(0,100,0,30,0,40,20)); t.add(DLGCTL(0,101,0,30,0,40,20)); in.rec(101,WM_OCC_INITNEW,{}); in.rec(100,WM_OCC_INITNEW,{}); Run("swapped ids",t,in); }
 { Tmpl t(true); Init in; t.add(DLGCTL(0,100,0,30,0,40,20)); in.rec(100,WM_OCC_INITNEW,{}); in.rec(100,WM_OCC_INITNEW,{}); Run("too many",t,in); }
 { Tmpl t(true); Init in; t.add(DLGCTL(0,100,0,30,0,40,20)); in.rec(100,WM_OCC_LOADFROMSTREAM,{0,0,0,0,1,2,3,4,5}); Run("stream",t,in); }
 { Tmpl t(true); Init in; t.add(DLGCTL(0,100,0,30,0,40,20)); t.add(DLGCTL(0,101,0,30,0,40,20)); in.rec(100,WM_OCC_LOADFROMSTREAM,{0,0,0,0,0xEE,2}); in.rec(101,WM_OCC_INITNEW,{}); Run("stream fails",t,in); }
 { Tmpl t(true); Init in; t.add(DLGCTL(4,100,0,30,0,40,20)); t.add(DLGCTL(0,101,0,30,0,40,20)); in.rec(100,WM_OCC_INITNEW,{}); in.rec(101,WM_OCC_INITNEW,{}); Run("create fails",t,in); }
 { Tmpl t(true); Init in; t.add(DLGCTL(5,100,0,30,0,40,20)); in.rec(100,WM_OCC_LOADFROMSTREAM,{3,0,0,0,'k',0,'e',0,'y',0,1,2,3,4,5}); Run("license",t,in); }
 { Tmpl t(true); Init in; t.add(DLGCTL(5,100,0,30,0,40,20)); in.rec(100,WM_OCC_INITNEW,{2,0,0,0,'k',0,'e',0}); Run("license initnew",t,in); }
 { Tmpl t(true); Init in; t.add(DLGCTL(5,100,0,30,0,40,20)); in.rec(100,WM_OCC_INITNEW,{}); Run("license none",t,in); }
 { Tmpl t(true); Init in; t.add(DLGCTL(6,100,0,30,0,40,20)); t.add(DLGCTL(8,101,0,30,0,40,20)); t.add(DLGCTL(9,102,0,0,0,5,5));  t.add(DLGCTL(12,103,0,0,0,5,5)); for(int i=100;i<104;i++) in.rec(i,WM_OCC_INITNEW,{}); Run("invisible both none first",t,in); }
 END; }
