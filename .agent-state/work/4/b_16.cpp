#include "btn.h"
int main(){ START AfxOleInit(); Fr*f=new Fr; theApp.m_pMainWnd=f; B b(500,-1); S s(14,9); b.OnDrawOnCustomizeList(&s.dc,CRect(1,1,13,8),1); s.Show(); { S q(14,9,0); q.dc.DrawFocusRect(CRect(2,2,12,7)); q.Show(); } b.m_iImage=0; S u(34,9); b.OnDrawOnCustomizeList(&u.dc,CRect(1,1,33,8),1); u.Show(); DONE }
