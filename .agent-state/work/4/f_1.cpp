#include "fo.h"
int main(){ START AfxOleInit(); printf("size %d count %d list %d\n",(int)sizeof(CMFCToolBarFontComboBox),FB::m_nCount,(int)FB::m_lstFonts.GetCount());
 { FB a; printf("def: t%d cs%d pf%x ext%d cnt%d id%d st%x\n",a.m_nFontType,a.m_nCharSet,a.m_nPitchAndFamily,a.m_pLstFontsExternal!=0,FB::m_nCount,a.m_nID,a.m_dwStyle); List("st",FB::m_lstFonts); Items("def",a);
  { FB b(5,3); printf("id: t%d cs%d pf%x cnt%d w%d st%x img%d dd%d\n",b.m_nFontType,b.m_nCharSet,b.m_nPitchAndFamily,FB::m_nCount,b.m_iWidth,b.m_dwStyle,b.GetImage(),b.m_nDropDownHeight); List("st",FB::m_lstFonts,12); Items("id",b,6);
   for(int t:{0,1,2,3,4,5,6,8})  { FB c(5,3,t); printf("type%d",t); Items("",c,1);} for(BYTE cs:{(BYTE)ANSI_CHARSET,(BYTE)SYMBOL_CHARSET,(BYTE)OEM_CHARSET,(BYTE)GREEK_CHARSET,(BYTE)SHIFTJIS_CHARSET,(BYTE)RUSSIAN_CHARSET}){ FB c(5,3,7,cs); printf("cs%d",cs); Items("",c,2);} for(BYTE p:{0,1,2,3,0x10,0x12,0x20,0x22,0x30,0x31,0x32,0x40,0x50}){ FB c(5,3,7,1,CBS_DROPDOWN,0,p); printf("pf%x",p); Items("",c,1);}
   List("st",FB::m_lstFonts); 
   for(LPCTSTR n:{_T("Arial"),_T("arial"),_T("Aria"),_T(""),_T("Tahoma"),_T("Arial (Greek)"),_T("Marlett"),_T("Symbol"),_T("Courier New")})printf("cnt '%S' %d\n",n,FB::GetFontsCount(n));
  } printf("after b cnt%d list%d\n",FB::m_nCount,(int)FB::m_lstFonts.GetCount()); a.SetContext(); Items("a ctx",a); }
 printf("after all cnt%d list%d\n",FB::m_nCount,(int)FB::m_lstFonts.GetCount()); 
 { CObList ext; FB x(&ext,7,1,0); printf("ext cnt%d st%d ptr%d id%d st%x\n",FB::m_nCount,(int)FB::m_lstFonts.GetCount(),x.m_pLstFontsExternal==&ext,x.m_nID,x.m_dwStyle); List("ext",ext,3); Items("ext",x); FB y(&ext,4,161,0); List("ext2",ext); x.SetContext(); Items("ext ctx",x); }
 printf("after ext cnt%d list%d\n",FB::m_nCount,(int)FB::m_lstFonts.GetCount());
 { FB x((CObList*)0,7,1,0); printf("null ext cnt%d st%d\n",FB::m_nCount,(int)FB::m_lstFonts.GetCount()); Items("nx",x); }
 printf("after nullext cnt%d list%d\n",FB::m_nCount,(int)FB::m_lstFonts.GetCount());
 DONE }
