#include "fs.h"
#include "detour.h"
Detour *dEx,*dFam,*dCaps,*dEnum; HDC screen;
int WINAPI Ex(HDC h,LOGFONTW*l,FONTENUMPROCW p,LPARAM a,DWORD f){ P(" EnumFontFamiliesEx '%ls' cs %d pitch %d tech %d",l->lfFaceName,l->lfCharSet,l->lfPitchAndFamily,GetDeviceCaps(h,TECHNOLOGY)); return ORIG(dEx,EnumFontFamiliesExW(h,l,p,a,f)); }
int WINAPI Fam(HDC h,LPCWSTR n,FONTENUMPROCW p,LPARAM a){ P(" EnumFontFamilies '%ls' this %d objtype %d wnd %d",n?n:L"NULL",a!=0,GetObjectType(h),(int)(WindowFromDC(h)==GetDesktopWindow())+2*(WindowFromDC(h)==0)); LOGFONTW l={}; if(n)lstrcpynW(l.lfFaceName,n,32); l.lfCharSet=DEFAULT_CHARSET; return EnumFontFamiliesExW(h,&l,p,a,0); }
int WINAPI Enu(HDC h,LPCWSTR n,FONTENUMPROCW p,LPARAM a){ P(" EnumFonts '%ls'",n?n:L"NULL"); LOGFONTW l={}; if(n)lstrcpynW(l.lfFaceName,n,32); l.lfCharSet=DEFAULT_CHARSET; return EnumFontFamiliesExW(h,&l,p,a,0); }
int WINAPI Caps(HDC h,int i){ int r=ORIG(dCaps,GetDeviceCaps(h,i)); if(on&&i!=2)P(" GetDeviceCaps %d wnd %d",i,WindowFromDC(h)!=0); return r; }
const char* N(HWND w){ static char b[2][80]; static int k; k^=1; GetClassNameA(w,b[k],80); if(strncmp(b[k],"Afx",3)==0) strcpy(b[k],"Afx"); return b[k]; }
LRESULT CALLBACK Hook(int c,WPARAM w,LPARAM l){ CWPSTRUCT*s=(CWPSTRUCT*)l; if(on&&s->message!=WM_GETICON&&(strcmp(N(s->hwnd),"ComboBox")==0||s->message==WM_COMMAND)) P(" %s msg %x %llx '%ls'",N(s->hwnd),s->message,(unsigned long long)s->wParam&0xffffffff,s->message==0xc||s->message==0x143||s->message==0x158?(LPCWSTR)s->lParam:L""); return CallNextHookEx(0,c,w,l); }
struct Bar : CMFCToolBar { using CMFCToolBar::InsertButton; };
int main(){ Start(); SetWindowsHookEx(WH_CALLWNDPROC,Hook,0,GetCurrentThreadId());
 dEx=new Detour(L"gdi32","EnumFontFamiliesExW",Ex); dFam=new Detour(L"gdi32","EnumFontFamiliesW",Fam); dEnum=new Detour(L"gdi32","EnumFontsW",Enu); dCaps=new Detour(L"gdi32","GetDeviceCaps",Caps);
 { Fs a(5,3); on=true; P("empty name"); a.RebuildFontSizes(L""); P(" log %d",a.m_nLogVert); a.RebuildFontSizes(L"Tahoma"); P(" log %d",a.m_nLogVert); on=false; 
   for(int t: {200,210,240,1440,-1}){ a.RemoveAllItems(); a.InsertSize(200); a.InsertSize(210); a.SetTwipSize(t); a.Dump(); on=true; a.RebuildFontSizes(L"Tahoma"); on=false; a.Dump(); on=true; a.RebuildFontSizes(L"System"); on=false; a.Dump(); }
   a.SetText(L"12.0"); a.RebuildFontSizes(L"Tahoma"); a.Dump(); a.SetText(L"foo"); a.RebuildFontSizes(L"Tahoma"); a.Dump(); a.m_strEdit=L"zz"; a.RebuildFontSizes(L"Tahoma"); a.Dump(); }
 Frame& f=*new Frame; f.Create(0,L"x",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,50,650,450)); app.m_pMainWnd=&f; SetCursorPos(700,700);
 for(DWORD style: {(DWORD)CBS_DROPDOWN,(DWORD)CBS_DROPDOWNLIST,(DWORD)CBS_DROPDOWN|CBS_SORT|WS_VSCROLL}) {
 P("== window, style %x",style); Bar bar; bar.Create(&f,AFX_DEFAULT_TOOLBAR_STYLE,501); Fs* p=new Fs(5,3,style,80); bar.InsertButton(p); bar.AdjustLayout(); Pump(); Fs& a=*p;
 CComboBox* c=a.m_pWndCombo; P("combo %d class %s style %x item h %d",c!=0,c->GetRuntimeClass()->m_lpszClassName,c->GetStyle(),c->GetItemHeight(0)); 
 auto D=[&]{ bool o=on; on=false; CString s; c->GetWindowText(s); P(" win: count %d cur %d text '%ls'",c->GetCount(),c->GetCurSel(),(LPCWSTR)s); a.Dump(); on=o; };
 D(); on=true; a.RebuildFontSizes(L"Tahoma"); D(); for(int t: {200,210,240,-1}) { P("set %d",t); a.SetTwipSize(t); D(); P("rebuild"); a.RebuildFontSizes(L"Tahoma"); D(); } P("System"); a.SetTwipSize(200); a.RebuildFontSizes(L"System"); D(); a.RebuildFontSizes(L""); a.SetTwipSize(300); D(); on=false;
 a.RebuildFontSizes(L"Tahoma");
 for(int i: {2,5}) { c->SetCurSel(i); D(); ::SendMessage(bar.m_hWnd,WM_COMMAND,MAKEWPARAM(c->GetDlgCtrlID(),CBN_SELENDOK),(LPARAM)c->m_hWnd); D(); }
 if(style!=CBS_DROPDOWNLIST) for(auto t: {L"15",L"12",L"q",L"12.0",L""}) { c->SetWindowText(t); D(); ::SendMessage(bar.m_hWnd,WM_COMMAND,MAKEWPARAM(c->GetDlgCtrlID(),CBN_EDITUPDATE),(LPARAM)c->m_hWnd); D(); a.m_strEdit=L"44"; D(); }
 bar.DestroyWindow(); }
 Stop(); }
