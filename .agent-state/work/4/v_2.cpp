#include "btn.h"
struct LB:B{ typedef B Q; DECLARE_DYNCREATE(LB) LB(){} LB(int i,int im,LPCTSTR t):B(i,im,t){} virtual SIZE OnCalculateSize(CDC*d,const CSize&z,BOOL h){ SIZE s=B::OnCalculateSize(d,z,h); TEXTMETRIC tm; d->GetTextMetrics(&tm); LOGFONT lf; d->GetCurrentFont()->GetLogFont(&lf); printf("   calc %d def%ld,%ld h%d -> %ld,%ld ex%d font %S esc%ld ext%ld\n",m_nID,z.cx,z.cy,h,s.cx,s.cy,m_bExtraSize,lf.lfFaceName,lf.lfEscapement,d->GetTextExtent(_T("Text")).cx); return s;} };
IMPLEMENT_DYNCREATE(LB,CMFCToolBarButton)
int main(){ START AfxOleInit(); Fr*f=new Fr; theApp.m_pMainWnd=f; TB*t=Bar(f); for(LPCTSTR x:{_T("Text"),_T("A long &one"),_T("x")}){ t->RemoveAllButtons(); LB*b=new LB(500,-1,x); b->m_bText=1; t->InsertButton(b); for(int h:{1,0}){ CSize s=t->CalcFixedLayout(FALSE,h); printf("'%S' h%d %ld,%ld\n",x,h,s.cx,s.cy);} }
 t->RemoveAllButtons(); t->InsertButton(new LB(1,0,_T(""))); t->InsertButton(new LB(2,0,_T(""))); for(int h:{1,0}){ CSize s=t->CalcFixedLayout(FALSE,h); printf("img h%d %ld,%ld\n",h,s.cx,s.cy);}
 DONE }
