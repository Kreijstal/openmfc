#include "fo.h"
int main(){ START AfxOleInit(); 
 { FB a(5,3); a.log=3; printf("Rebuild:"); a.RebuildFonts(); puts(""); List("st",FB::m_lstFonts,40); Items("a",a); a.SetContext(); Items("ctx",a,70);
   for(int t:{0,1,2,3,4,5,6,8})  { FB c(5,3,t); printf("type%d",t); Items("",c,1);} for(BYTE cs:{(BYTE)ANSI_CHARSET,(BYTE)SYMBOL_CHARSET,(BYTE)OEM_CHARSET,(BYTE)GREEK_CHARSET,(BYTE)SHIFTJIS_CHARSET,(BYTE)RUSSIAN_CHARSET}){ FB c(5,3,7,cs); printf("cs%d",cs); Items("",c,2);} for(BYTE p:{0,1,2,3,0x10,0x12,0x20,0x22,0x30,0x31,0x32,0x40,0x50}){ FB c(5,3,7,1,CBS_DROPDOWN,0,p); printf("pf%x",p); Items("",c,1);}
   List("st",FB::m_lstFonts); 
   for(LPCTSTR n:{_T("Arial"),_T("arial"),_T("Aria"),_T(""),_T("Tahoma"),_T("Arial (Greek)"),_T("Marlett"),_T("Symbol"),_T("Courier New")})printf("cnt '%S' %d\n",n,FB::GetFontsCount(n));
   a.log=1; a.RebuildFonts(); List("again",FB::m_lstFonts); a.log=1; a.SetContext(); a.log=0; Items("again",a); FB::ClearFonts(); List("clear",FB::m_lstFonts); a.RemoveAllItems(); a.log=2; a.SetContext(); Items("ctx after clear",a); 
 } printf("cnt%d list%d\n",FB::m_nCount,(int)FB::m_lstFonts.GetCount());
 DONE }
