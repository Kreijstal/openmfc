#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <initializer_list>
#include <cstdarg>
#include <clocale>
struct App:CWinAppEx{ BOOL InitInstance(){return 1;} } app;
inline void P(const char*f,...){ va_list a; va_start(a,f); vprintf(f,a); va_end(a); }
struct Combo:CMFCToolBarComboBoxButton{
 typedef CMFCToolBarComboBoxButton B;
 Combo(){} Combo(UINT i,int m,DWORD s,int w):B(i,m,s,w){}
 bool log=false; const char*nm="";
 using B::m_iWidth; using B::m_iSelIndex; using B::m_nDropDownHeight; using B::m_bHorz; using B::m_bIsHotEdit; using B::m_bIsRibbon; using B::m_uiMenuResID; using B::m_dwStyle; using B::m_rectCombo; using B::m_rectButton; using B::m_pWndEdit; using B::m_pWndCombo; using B::m_strEdit; using B::m_lstItems; using B::m_lstItemData; using B::m_rect; using B::m_sizeText; using B::m_pWndParent; using B::Initialize; using B::AdjustRect; using B::SetHotEdit; using B::m_bVisible; using B::m_bIsHidden; using B::m_bDisableFill; using B::m_bExtraSize;
#define L(...) do{ if(log){P("   %s<",nm); P(__VA_ARGS__); P(">\n");} }while(0)
 INT_PTR AddItem(LPCTSTR s,DWORD_PTR d=0)override{ L("AddItem %ls %d",s?s:L"NULL",(int)d); return B::AddItem(s,d);} 
 INT_PTR AddSortedItem(LPCTSTR s,DWORD_PTR d=0)override{ L("AddSortedItem %ls",s); return B::AddSortedItem(s,d);} 
 CComboBox* CreateCombo(CWnd*p,const CRect&r)override{ L("CreateCombo %d,%d,%d,%d style %x",r.left,r.top,r.right,r.bottom,m_dwStyle); CComboBox*c=B::CreateCombo(p,r); return c;}
 CMFCToolBarComboBoxEdit* CreateEdit(CWnd*p,const CRect&r,DWORD s)override{ L("CreateEdit %d,%d,%d,%d style %x",r.left,r.top,r.right,r.bottom,s); return B::CreateEdit(p,r,s);} 
 void CopyFrom(const CMFCToolBarButton&s)override{ L("CopyFrom"); B::CopyFrom(s);} 
 SIZE OnCalculateSize(CDC*d,const CSize&s,BOOL h)override{ SIZE z=B::OnCalculateSize(d,s,h); L("OnCalculateSize %d %d h%d -> %d %d",s.cx,s.cy,h,z.cx,z.cy); return z;}
 void OnChangeParentWnd(CWnd*p)override{ L("OnChangeParentWnd %d",p!=0); B::OnChangeParentWnd(p);} 
 void OnMove()override{ L("OnMove"); B::OnMove();} void OnSize(int s)override{ L("OnSize %d",s); B::OnSize(s);} 
 HWND GetHwnd()override{ L("GetHwnd"); return B::GetHwnd();}
 CEdit*GetEditCtrl()override{ L("GetEditCtrl"); return B::GetEditCtrl();}
 void EnableWindow(BOOL e)override{ L("EnableWindow %d",e); B::EnableWindow(e);} 
 BOOL IsWindowVisible()override{ L("IsWindowVisible"); return B::IsWindowVisible();}
 BOOL IsOwnerOf(HWND h)override{ L("IsOwnerOf"); return B::IsOwnerOf(h);} 
 BOOL NotifyCommand(int c)override{ L("NotifyCommand %d '%ls'",c,(LPCWSTR)m_strEdit); BOOL r=B::NotifyCommand(c); L("NotifyCommand %d = %d '%ls'",c,r,(LPCWSTR)m_strEdit); return r;} 
 BOOL CanBeStretched()const override{ L("CanBeStretched"); return 1;}
 void OnAddToCustomizePage()override{ L("OnAddToCustomizePage"); B::OnAddToCustomizePage();}
 HBRUSH OnCtlColor(CDC*d,UINT n)override{ L("OnCtlColor %u",n); return B::OnCtlColor(d,n);} 
 void DuplicateData()override{ L("DuplicateData");} void ClearData()override{ L("ClearData");}
 void OnShow(BOOL s)override{ L("OnShow %d",s); B::OnShow(s);} 
 void SetStyle(UINT s)override{ L("SetStyle %x",s); B::SetStyle(s);} 
 int Compare(LPCTSTR a,LPCTSTR b)override{ L("Compare %ls %ls",a,b); return B::Compare(a,b);} 
 CString GetPrompt()const override{ L("GetPrompt"); return B::GetPrompt();}
 BOOL HasFocus()const override{ L("HasFocus"); return B::HasFocus();}
 BOOL OnClick(CWnd*w,BOOL d)override{ L("OnClick %d",d); return B::OnClick(w,d);} 
 BOOL IsEditable()const override{ L("IsEditable"); return B::IsEditable();}
 BOOL HaveHotBorder()const override{ L("HaveHotBorder"); return B::HaveHotBorder();}
 void SetImage(int i)override{ L("SetImage %d",i); B::SetImage(i);} 
 const CRect GetInvalidateRect()const override{ L("GetInvalidateRect"); return B::GetInvalidateRect();}
 void ResetImageToDefault()override{ L("ResetImage"); B::ResetImageToDefault();}
 BOOL ExportToMenuButton(CMFCToolBarMenuButton&m)const override{ L("ExportToMenuButton"); return B::ExportToMenuButton(m);} 
 void Dump(const char*t){ P("%s: w%d sel%d dd%d h%d hot%d rib%d menu%u st%x combo(%d,%d,%d,%d) btn(%d,%d,%d,%d) e%d c%d '%ls' [",t,m_iWidth,m_iSelIndex,m_nDropDownHeight,m_bHorz,m_bIsHotEdit,m_bIsRibbon,m_uiMenuResID,m_dwStyle,m_rectCombo.left,m_rectCombo.top,m_rectCombo.right,m_rectCombo.bottom,m_rectButton.left,m_rectButton.top,m_rectButton.right,m_rectButton.bottom,m_pWndEdit!=0,m_pWndCombo!=0,(LPCWSTR)m_strEdit);
  POSITION q=m_lstItemData.GetHeadPosition(); for(POSITION p=m_lstItems.GetHeadPosition();p;){ CString s=m_lstItems.GetNext(p); P("%ls",(LPCWSTR)s); if(q)P("=%d",(int)m_lstItemData.GetNext(q)); else P("=?"); P(";"); } P("] rect(%d,%d,%d,%d) st%x img%d text%dx%d vis%d hid%d\n",m_rect.left,m_rect.top,m_rect.right,m_rect.bottom,m_nStyle,GetImage(),m_sizeText.cx,m_sizeText.cy,m_bVisible,m_bIsHidden); 
  if(m_pWndCombo&&m_pWndCombo->m_hWnd){ CRect r; m_pWndCombo->GetWindowRect(r); CWnd*pa=m_pWndCombo->GetParent(); if(pa)pa->ScreenToClient(r); CString s; m_pWndCombo->GetWindowText(s); P("  combo wnd st%x ex%x id%d (%d,%d,%d,%d) '%ls' cur%d n%d {",m_pWndCombo->GetStyle(),m_pWndCombo->GetExStyle(),m_pWndCombo->GetDlgCtrlID(),r.left,r.top,r.right,r.bottom,(LPCWSTR)s,m_pWndCombo->GetCurSel(),m_pWndCombo->GetCount()); for(int i=0;i<m_pWndCombo->GetCount();++i){ m_pWndCombo->GetLBText(i,s); P("%ls=%d;",(LPCWSTR)s,(int)m_pWndCombo->GetItemData(i)); } P("} en%d\n",m_pWndCombo->IsWindowEnabled()); }
  if(m_pWndEdit&&m_pWndEdit->m_hWnd){ CRect r; m_pWndEdit->GetWindowRect(r); CWnd*pa=m_pWndEdit->GetParent(); if(pa)pa->ScreenToClient(r); CString s; m_pWndEdit->GetWindowText(s); P("  edit wnd st%x ex%x id%d (%d,%d,%d,%d) '%ls' en%d %s\n",m_pWndEdit->GetStyle(),m_pWndEdit->GetExStyle(),m_pWndEdit->GetDlgCtrlID(),r.left,r.top,r.right,r.bottom,(LPCWSTR)s,m_pWndEdit->IsWindowEnabled(),m_pWndEdit->GetRuntimeClass()->m_lpszClassName); }
 }
};
struct Host:CWnd{ bool log=false; LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(log&&(m==WM_COMMAND||m==WM_NOTIFY))P("   {host %x %x lp%d}\n",m,(int)w,l!=0); return CWnd::WindowProc(m,w,l);} };
inline void Start(){ setvbuf(stdout,0,_IONBF,0); setlocale(LC_ALL,"C"); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); InitCommonControls(); }
#define Done() do{ puts("end"); TerminateProcess(GetCurrentProcess(),0);}while(0)
// message trace
struct Nm{HWND h;const char*n;}; inline Nm gNames[16];
inline HWND gCombo,gEdit,gHost; inline bool gTrace=false;
inline LRESULT CALLBACK Hook(int n,WPARAM w,LPARAM l){ if(n>=0&&gTrace){ CWPSTRUCT*c=(CWPSTRUCT*)l; const char*who=c->hwnd==gCombo?"combo":c->hwnd==gEdit?"edit":c->hwnd==gHost?"host":0; if(!who)for(auto&n:gNames)if(n.h&&n.h==c->hwnd)who=n.n; if(!who){ wchar_t k[32]={}; GetClassName(c->hwnd,k,32); wchar_t pk[32]={}; GetClassName(GetParent(c->hwnd),pk,32); if(!lstrcmpi(k,L"ComboBox"))who="COMBO"; else if(!lstrcmpi(k,L"Edit")&&lstrcmpi(pk,L"ComboBox"))who="EDIT"; else if(!lstrcmpi(k,L"ComboLBox"))who="LIST"; } const char*m=0; char b[32];
 #define T(x) case x: m=#x; break;
 if(who) switch(c->message){ T(WM_SETTEXT)T(WM_GETTEXT)T(WM_SETFOCUS)T(WM_KILLFOCUS)T(WM_COMMAND)T(WM_SHOWWINDOW)T(WM_SETFONT)T(WM_ENABLE)T(WM_DESTROY)T(CB_SETTOPINDEX)T(CB_GETTOPINDEX)T(EM_SETCUEBANNER)T(WM_KEYDOWN)T(WM_CHAR)T(WM_NCDESTROY)T(WM_PAINT)T(WM_ERASEBKGND)T(WM_CANCELMODE)
  case WM_CREATE:{ CREATESTRUCT*p=(CREATESTRUCT*)c->lParam; P("     .%s CREATE %d,%d %dx%d st%x ex%x id%d '%ls'\n",who,p->x,p->y,p->cx,p->cy,p->style,p->dwExStyle,(int)(INT_PTR)p->hMenu,p->lpszName?p->lpszName:L"NULL"); return CallNextHookEx(0,n,w,l);}T(WM_SETREDRAW)T(WM_STYLECHANGED)
  T(CB_ADDSTRING)T(CB_INSERTSTRING)T(CB_SETCURSEL)T(CB_GETCURSEL)T(CB_SELECTSTRING)T(CB_RESETCONTENT)T(CB_SETITEMDATA)T(CB_GETITEMDATA)T(CB_DELETESTRING)T(CB_GETCOUNT)T(CB_GETLBTEXT)T(CB_GETLBTEXTLEN)T(CB_SHOWDROPDOWN)T(CB_GETDROPPEDSTATE)T(CB_FINDSTRINGEXACT)T(CB_FINDSTRING)T(CB_SETEDITSEL)T(CB_SETITEMHEIGHT)T(CB_GETITEMHEIGHT)T(EM_SETSEL)T(EM_REPLACESEL)T(CB_SETDROPPEDWIDTH)T(CB_LIMITTEXT)T(CB_GETEDITSEL)T(CB_GETDROPPEDCONTROLRECT)T(CB_SETEXTENDEDUI)T(EM_GETSEL)
  case WM_WINDOWPOSCHANGING:{ WINDOWPOS*p=(WINDOWPOS*)c->lParam; P("     .%s pos %d,%d %dx%d fl%x\n",who,p->x,p->y,p->cx,p->cy,p->flags); return CallNextHookEx(0,n,w,l);} 
 }
 if(m){ bool txt=c->message==WM_SETTEXT||c->message==CB_ADDSTRING||c->message==CB_INSERTSTRING||c->message==CB_FINDSTRINGEXACT||c->message==CB_FINDSTRING||c->message==CB_SELECTSTRING; if(txt)P("     .%s %s %d '%ls'\n",who,m,(int)c->wParam,c->lParam?(LPCWSTR)c->lParam:L"NULL"); else P("     .%s %s %x %s\n",who,m,c->message==WM_SETFOCUS||c->message==WM_KILLFOCUS||c->message==WM_SETFONT?(c->wParam!=0):(int)c->wParam,c->message==CB_SETEDITSEL?(c->lParam==(LPARAM)0xffff?"-1,0":c->lParam==(LPARAM)0xffff0000?"0,-1":c->lParam==-1?"-1,-1":"?"):c->lParam?"lp":""); } }
 return CallNextHookEx(0,n,w,l); }
inline void Trace(Combo&c,HWND h){ gHost=h; gCombo=c.m_pWndCombo->GetSafeHwnd(); gEdit=c.m_pWndEdit->GetSafeHwnd(); static HHOOK k=SetWindowsHookEx(WH_CALLWNDPROC,Hook,0,GetCurrentThreadId()); }
inline int CALLBACK Rec(HDC,HANDLETABLE*,const ENHMETARECORD*r,int,LPARAM){ if(r->iType==1||r->iType==14)return 1; if(r->iType==EMR_EXTTEXTOUTW){ EMREXTTEXTOUTW*t=(EMREXTTEXTOUTW*)r; P("    text (%d,%d) opt%x clip(%d,%d,%d,%d) '%.*ls'\n",t->emrtext.ptlReference.x,t->emrtext.ptlReference.y,t->emrtext.fOptions,t->emrtext.rcl.left,t->emrtext.rcl.top,t->emrtext.rcl.right,t->emrtext.rcl.bottom,(int)t->emrtext.nChars,(LPCWSTR)((char*)r+t->emrtext.offString)); return 1;}
 if(r->iType==EMR_SETTEXTCOLOR||r->iType==EMR_SETBKCOLOR){ P("    %s %06x\n",r->iType==EMR_SETTEXTCOLOR?"textcolor":"bkcolor",r->dParm[0]); return 1;}
 P("    #%lu:",r->iType); for(DWORD i=0;i<(r->nSize-8)/4&&i<16;++i)P(" %lx",(long)r->dParm[i]); P("\n"); return 1; }
template<class F> void Record(F f){ CDC d; HDC ref=GetDC(0); d.Attach(CreateEnhMetaFile(0,0,0,0)); ReleaseDC(0,ref); f(d); HENHMETAFILE m=CloseEnhMetaFile(d.Detach()); EnumEnhMetaFile(0,m,(ENHMFENUMPROC)Rec,0,0); DeleteEnhMetaFile(m); }
struct VM:CMFCVisualManager{ DECLARE_DYNCREATE(VM)
 COLORREF GetToolbarDisabledTextColor()override{ P("    [GetToolbarDisabledTextColor]\n"); return 0x111122; }
 COLORREF GetToolbarButtonTextColor(CMFCToolBarButton*b,AFX_BUTTON_STATE s)override{ P("    [GetToolbarButtonTextColor %d]\n",s); return 0x111133; }
 COLORREF GetToolbarDisabledColor()const override{ P("    [GetToolbarDisabledColor]\n"); return 0x111144; }
 COLORREF GetToolbarHighlightColor()override{ P("    [GetToolbarHighlightColor]\n"); return 0x111155; }
 void OnDrawComboDropButton(CDC*dc,CRect r,BOOL a,BOOL b,BOOL c,CMFCToolBarComboBoxButton*p)override{ dc->MoveTo(7,7); P("    [DropButton (%d,%d,%d,%d) dis%d drop%d hot%d btn%d]\n",r.left,r.top,r.right,r.bottom,a,b,c,p!=0); }
 void OnDrawComboBorder(CDC*dc,CRect r,BOOL a,BOOL b,BOOL c,CMFCToolBarComboBoxButton*p)override{ dc->MoveTo(8,8); P("    [Border (%d,%d,%d,%d) dis%d drop%d hot%d btn%d]\n",r.left,r.top,r.right,r.bottom,a,b,c,p!=0); }
 void OnFillButtonInterior(CDC*,CMFCToolBarButton*,CRect r,AFX_BUTTON_STATE s)override{ P("    [FillInterior (%d,%d,%d,%d) %d]\n",r.left,r.top,r.right,r.bottom,s); }
 void OnDrawButtonBorder(CDC*,CMFCToolBarButton*,CRect r,AFX_BUTTON_STATE s)override{ P("    [ButtonBorder (%d,%d,%d,%d) %d]\n",r.left,r.top,r.right,r.bottom,s); }
};
IMPLEMENT_DYNCREATE(VM,CMFCVisualManager)
inline void Colors(){ afxGlobalData.UpdateSysColors(); auto&g=afxGlobalData; COLORREF*c[]={&g.clrBtnFace,&g.clrBtnShadow,&g.clrBtnHilite,&g.clrBtnText,&g.clrWindowFrame,&g.clrBtnDkShadow,&g.clrBtnLight,&g.clrGrayedText,&g.clrHilite,&g.clrTextHilite,&g.clrBarWindow,&g.clrBarFace,&g.clrBarShadow,&g.clrBarHilite,&g.clrBarDkShadow,&g.clrBarLight,&g.clrBarText,&g.clrWindow,&g.clrWindowText,&g.clrMenuText}; int i=1; for(auto p:c)*p=0x200000+i++; }
// 1 BtnFace 2 BtnShadow 3 BtnHilite 4 BtnText 5 WindowFrame 6 DkShadow 7 Light 8 Grayed 9 Hilite a TextHilite b BarWindow c BarFace d BarShadow e BarHilite f BarDk 10 BarLight 11 BarText 12 Window 13 WindowText 14 MenuText
