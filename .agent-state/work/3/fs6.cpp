#include "fs.h"
struct C2: Fs { using B::CreateCombo; };
int main(){ Start(); Frame& f=*new Frame; f.Create(0,L"x",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,50,650,450)); 
 for(DWORD s: {(DWORD)CBS_DROPDOWN,(DWORD)CBS_DROPDOWNLIST,(DWORD)CBS_SIMPLE,(DWORD)(WS_CHILD|CBS_DROPDOWN|WS_VISIBLE)}) for(CWnd*w: {(CWnd*)&f,(CWnd*)0}) { C2 a; a.m_dwStyle=s; a.m_nID=77; CComboBox*c=a.CreateCombo(w,CRect(10,20,110,220)); P("style %x parent %d -> %d",s,w!=0,c!=0); if(c&&c->m_hWnd){ CRect r; c->GetWindowRect(r); f.ScreenToClient(r); char n[50]; GetClassNameA(c->m_hWnd,n,50); P(" %s %s style %x ex %x id %d font %d members %d",n,Rc(r),c->GetStyle(),c->GetExStyle(),c->GetDlgCtrlID(),c->GetFont()!=0,a.m_pWndCombo!=0); LOGFONT l={}; if(c->GetFont()) c->GetFont()->GetLogFont(&l); P(" font %ls",l.lfFaceName);} }
 Stop(); }
