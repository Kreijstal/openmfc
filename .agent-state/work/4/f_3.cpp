#include "fo.h"
static int calls; struct FC:FB{ FC(UINT i,int im,int t=7,BYTE c=1,BYTE p=0):FB(i,im,t,c,CBS_DROPDOWN,0,p){} virtual BOOL AddFont(ENUMLOGFONT*e,int t,LPCTSTR s){calls++;return FB::AddFont(e,t,s);} };
static ENUMLOGFONTEX E(LPCWSTR n,BYTE cs,BYTE pf,LPCWSTR scr,LPCWSTR full=0){ ENUMLOGFONTEX e{}; lstrcpyW(e.elfLogFont.lfFaceName,n); lstrcpyW(e.elfFullName,full?full:n); lstrcpyW(e.elfStyle,L"Regular"); lstrcpyW(e.elfScript,scr); e.elfLogFont.lfCharSet=cs; e.elfLogFont.lfPitchAndFamily=pf; return e; }
int main(){ START AfxOleInit(); 
 { FC a(5,3); printf("first id ctor: "); List("st",FB::m_lstFonts); Items("a",a); FB d; printf("cnt%d\n",FB::m_nCount); }
 printf("cnt%d list%d\n",FB::m_nCount,(int)FB::m_lstFonts.GetCount());
 { FB d; FB::m_lstFonts.GetCount(); d.SetContext(); printf("default SetContext list%d\n",(int)FB::m_lstFonts.GetCount()); }
 { FB d; for(BYTE cs:{0,1,2,255,161,128,204})for(BYTE p:{0}){ FC c(5,3,7,cs,p); FB::ClearFonts(); calls=0; c.RebuildFonts(); printf("cs%d pf%x calls%d ",cs,p,calls); List("",FB::m_lstFonts,cs==161||cs==204?3:0);}
  for(BYTE p:{1,2,3,0x10,0x12,0x20,0x22,0x30,0x31,0x40}){ FC c(5,3,7,1,p); FB::ClearFonts(); calls=0; c.RebuildFonts(); printf("pf%x calls%d ",p,calls); List("",FB::m_lstFonts,0);}
  for(int t:{0,1,2,4}){ FC c(5,3,t); FB::ClearFonts(); calls=0; c.RebuildFonts(); printf("type%d calls%d ",t,calls); List("",FB::m_lstFonts,0);} }
 { FB d; FB::ClearFonts(); d.m_nFontType=7; 
   auto A=[&](LPCWSTR n,BYTE cs,BYTE pf,int t,LPCWSTR scr,LPCWSTR full=0){ ENUMLOGFONTEX e=E(n,cs,pf,scr,full); int r=d.DoAdd((ENUMLOGFONT*)&e,t,scr); printf("add %S cs%d t%d scr'%S' r%d n%d\n",n,cs,t,scr,r,(int)FB::m_lstFonts.GetCount()); };
   A(L"Mid",0,0x22,4,L"Western"); A(L"Mid",238,0x22,4,L"CE"); A(L"Mid",0,0x31,4,L"Western"); A(L"Mid",0,0x22,2,L"Western"); A(L"mid",0,0x22,4,L"Western"); A(L"Alpha",0,0x22,1,L""); A(L"alpha",0,0x22,1,L""); A(L"beta",0,0x22,4,L"X"); A(L"Beta",0,0x22,4,L"A"); A(L"Zed",0,0x22,4,L"X",L"Zed Full"); A(L"@vert",0,0x22,4,L"X"); A(L"\u00c4b",0,0x22,4,L"X"); A(L"Aa",0,0,0,L"X"); A(L"",0,0,4,L"");
   List("list",FB::m_lstFonts,50); { d.m_nCharSet=0; d.SetContext(); Items("ctx",d,30);} for(LPCTSTR n:{_T("Mid"),_T("mid"),_T("Beta"),_T("beta"),_T("Mid (CE)")})printf("cnt %S %d\n",n,FB::GetFontsCount(n)); 
   FB::ClearFonts(); for(BYTE cs:{0,1,2,238}){ d.m_nCharSet=cs; printf("-- own cs%d\n",cs); A(L"Dup",0,0x22,4,L"Western");A(L"Dup",238,0x22,4,L"CE");A(L"Dup",238,0x22,4,L"CE2");A(L"Dup",2,0x22,4,L"Sy"); FB::ClearFonts(); }
   d.m_nCharSet=1; for(BYTE p:{0,1,2,0x10,0x20,0x21,0x31}){ d.m_nPitchAndFamily=p; printf("-- own pf%x\n",p); A(L"P0",0,0,4,L"W");A(L"P1",0,1,4,L"W");A(L"P2",0,2,4,L"W");A(L"P22",0,0x22,4,L"W");A(L"P31",0,0x31,4,L"W");A(L"P11",0,0x11,4,L"W"); FB::ClearFonts(); } }
 DONE }
