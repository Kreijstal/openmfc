#include "fo.h"
static int calls; struct FC:FB{ FC(UINT i,int im,int t=7,BYTE c=1,BYTE p=0):FB(i,im,t,c,CBS_DROPDOWN,0,p){} virtual BOOL AddFont(ENUMLOGFONT*e,int t,LPCTSTR s){calls++;return FB::AddFont(e,t,s);} };
static ENUMLOGFONTEX E(LPCWSTR n,BYTE cs,BYTE pf,LPCWSTR scr,LPCWSTR full=0){ ENUMLOGFONTEX e{}; lstrcpyW(e.elfLogFont.lfFaceName,n); lstrcpyW(e.elfFullName,full?full:n); lstrcpyW(e.elfStyle,L"Regular"); lstrcpyW(e.elfScript,scr); e.elfLogFont.lfCharSet=cs; e.elfLogFont.lfPitchAndFamily=pf; return e; }
struct Bn:CMFCToolBarComboBoxButton{ typedef CMFCToolBarComboBoxButton Q; using Q::m_nDropDownHeight; Bn(UINT i,int im,DWORD s,int w):Q(i,im,s,w){} };
struct FV:FB{ int on=0; FV(UINT i,int im):FB(i,im){} virtual void ClearData(){ if(on)printf(" ClearData"); } virtual INT_PTR AddItem(LPCTSTR s,DWORD_PTR d){ INT_PTR r=FB::AddItem(s,d); if(on)printf(" AddItem(%S)=%d",s,(int)r); return r;} virtual INT_PTR AddSortedItem(LPCTSTR s,DWORD_PTR d){ if(on)printf(" AddSorted(%S)",s); return FB::AddSortedItem(s,d);} virtual BOOL NotifyCommand(int c){printf(" Notify%d",c);return FB::NotifyCommand(c);} };
int main(){ START AfxOleInit(); FB keep; Bn b(5,3,CBS_DROPDOWN,0); printf("dd %d\n",b.m_nDropDownHeight);
 { FV c(5,3); c.log=0; auto A=[&](LPCWSTR n,BYTE cs,BYTE pf,int t,LPCWSTR scr){ ENUMLOGFONTEX e=E(n,cs,pf,scr); return c.DoAdd((ENUMLOGFONT*)&e,t,scr);}; A(L"Alpha",0,0x22,4,L"Western"); A(L"Alphabet",161,0x22,1,L"Greek"); A(L"Beta",238,0x31,2,L"CE"); A(L"Gamma",238,0x31,4,L"CE");
  c.on=1; for(int sel:{-1,0,1,2,3})for(int t:{4,7,1,0}){ c.on=0; c.m_nFontType=7; c.SetContext(); c.on=1; c.SelectItem(sel); c.m_nFontType=t; if(sel>=0)c.m_strEdit=_T("edit"); printf("sel%d t%d:",sel,t); c.SetContext(); Items("",c,0);} 
  c.on=0; c.m_nFontType=7; c.SetContext(); c.on=1; c.AddItem(_T("Extra"),0); c.SetContext(); Items("extra",c); c.SelectItem(3); FB::m_lstFonts.AddTail(new CMFCFontInfo(_T("Gamma"),_T("Zz"),0,0x22,4)); c.SetContext(); Items("dup",c,9); 
  c.SelectItem(1); printf("SF"); c.SetFont(_T("Beta")); printf(" same"); c.SetFont(_T("Beta")); puts(""); }
 DONE }
