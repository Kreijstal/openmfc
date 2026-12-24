#include "fo.h"
struct FV:FB{ int on=0; FV(){} FV(UINT i,int im):FB(i,im){} virtual void ClearData(){ if(on)printf(" ClearData"); } virtual INT_PTR AddItem(LPCTSTR s,DWORD_PTR d){ if(on)printf(" Add(%S;sel%d)",s,GetCurSel()); return FB::AddItem(s,d);} virtual BOOL NotifyCommand(int c){printf(" Notify%d",c);return FB::NotifyCommand(c);} virtual void OnSize(int w){printf(" OnSize%d",w);FB::OnSize(w);} virtual void SetStyle(UINT s){printf(" Style%x",s);FB::SetStyle(s);} using Q::m_uiMenuResID; using Q::m_bHorz; };
int main(){ START AfxOleInit(); FB keep; for(LPCWSTR n:{L"Alpha",L"Beta",L"Gamma"})FB::m_lstFonts.AddTail(new CMFCFontInfo(n,L"W",0,0x22,4));
 FV c(5,3); c.SetDropDownHeight(77); c.m_uiMenuResID=0x1234; c.SetRect(CRect(5,6,205,31)); c.m_iWidth=99; c.m_bHorz=0; c.m_strText=_T("txt"); c.m_nPitchAndFamily=0x22; c.SetStyle(TBBS_CHECKED); c.SelectItem(1); c.m_strEdit=_T("ed");
 CMemFile f; { CArchive ar(&f,CArchive::store); c.Serialize(ar);} int k=(int)f.GetLength(); BYTE*p=f.Detach(); printf("store %d:",k); for(int i=0;i<k;i++)printf(" %02x",p[i]); puts("");
 int off=-1; for(int i=0;i<k-4;i++)if(*(int*)(p+i)==1&&p[i+4]==0xff&&p[i+5]==0xfe)off=i; printf("sel at %d\n",off);
 for(int sel:{1,-1,2,3,500,-5}){ *(int*)(p+off)=sel; for(int pre=0;pre<2;pre++){ FV l(8,8); if(pre){l.AddItem(L"Zeta",0); l.SelectItem(0);} else l.RemoveAllItems(); l.on=1; l.m_nPitchAndFamily=0x12; l.SetRect(CRect(5,6,205,31)); printf("sel%d pre%d:",sel,pre); CMemFile g(p,k); CArchive ar(&g,CArchive::load); try{ l.Serialize(ar);}catch(CException*){printf("exc");} l.on=0; CRect r=l.Rect(); printf("\n  dd%d menu%x w%d rect %d,%d,%d,%d horz%d txt'%S' pf%x st%x hid%d",l.m_nDropDownHeight,l.m_uiMenuResID,l.m_iWidth,r.left,r.top,r.right,r.bottom,l.m_bHorz,(LPCWSTR)l.m_strText,l.m_nPitchAndFamily,l.m_nStyle,l.IsHidden()); Items("",l); } }
 // truncated archives
 for(int n:{0,10,k-6,k-1}){ FB l(8,8); CMemFile g(p,n); CArchive ar(&g,CArchive::load); try{ l.Serialize(ar); printf("trunc%d ok\n",n);}catch(CArchiveException*x){printf("trunc%d cause%d t%d\n",n,x->m_cause,l.m_nFontType);} }
 { FV e; e.Serialize(*new CArchive(new CMemFile,CArchive::store)); puts(""); }
 DONE }
