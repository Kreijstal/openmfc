#include "fo.h"
static int calls; struct FC:FB{ FC(UINT i,int im,int t=7,BYTE c=1,BYTE p=0):FB(i,im,t,c,CBS_DROPDOWN,0,p){} virtual BOOL AddFont(ENUMLOGFONT*e,int t,LPCTSTR s){calls++;return FB::AddFont(e,t,s);} };
static ENUMLOGFONTEX E(LPCWSTR n,BYTE cs,BYTE pf,LPCWSTR scr,LPCWSTR full=0){ ENUMLOGFONTEX e{}; lstrcpyW(e.elfLogFont.lfFaceName,n); lstrcpyW(e.elfFullName,full?full:n); lstrcpyW(e.elfStyle,L"Regular"); lstrcpyW(e.elfScript,scr); e.elfLogFont.lfCharSet=cs; e.elfLogFont.lfPitchAndFamily=pf; return e; }
struct Bn:CMFCToolBarComboBoxButton{ typedef CMFCToolBarComboBoxButton Q; using Q::Serialize; Bn(){} Bn(UINT i,int im,DWORD s,int w):Q(i,im,s,w){} };
struct Sz:CMFCToolBarFontSizeComboBox{ typedef CMFCToolBarFontSizeComboBox Q; Sz():Q(5,3){} using Q::Serialize; };
struct FBase:FB{ virtual void Serialize(CArchive&ar){ CMFCToolBarComboBoxButton*b=this; b->CMFCToolBarComboBoxButton::Serialize(ar);} };
template<class T> static void Dump(const char*n,T&b){ CMemFile f; { CArchive ar(&f,CArchive::store); b.Serialize(ar);} int k=(int)f.GetLength(); BYTE*p=f.Detach(); printf("%s %d:",n,k); for(int i=0;i<k;i++)printf("%s%02x",i>20&&!(i&3)?" ":"",p[i]); puts(""); }
int main(){ START AfxOleInit(); FB d; Dump("font default",d); FBase x; Dump("font base only",x); Bn a(0,0,0,0); Dump("plain",a); Bn b(5,3,CBS_DROPDOWN,0); Dump("plain5",b); b.AddItem(_T("Alpha"),0); Dump("item0",b); Bn c(5,3,CBS_DROPDOWN,0); c.AddItem(_T("Alpha"),7); c.AddItem(_T("B"),0); Dump("data7",c); Sz s; Dump("size",s); s.AddItem(_T("8"),1); Dump("size1",s); x.AddItem(_T("Z"),0); Dump("fontbase item",x);
 DONE }
