#include "btn.h"
#include <afxvisualmanageroffice2003.h>
#include <afxvisualmanagerofficexp.h>
int main(int argc,char**){ START AfxOleInit(); Fr*f=new Fr; theApp.m_pMainWnd=f; TB*t=Bar(f); t->InsertButton(B(600,0)); f->RecalcLayout();
 I im; im.SetImageSize(CSize(8,7)); im.AddImage(Mk(24,7,24,0,5),TRUE); im.SetTransparentColor(0xc0c0c0);
 for(int vm=0;vm<4;vm++){ if(vm)CMFCVisualManager::SetDefaultManager(vm==1?RUNTIME_CLASS(CMFCVisualManagerOffice2003):vm==2?RUNTIME_CLASS(CMFCVisualManagerOfficeXP):RUNTIME_CLASS(CMFCVisualManagerWindows)); CMFCVisualManager::GetInstance();
 for(int m=0;m<16;m++)for(UINT st:{(UINT)0,(UINT)TBBS_CHECKED,(UINT)TBBS_PRESSED,(UINT)TBBS_DISABLED,(UINT)TBBS_INDETERMINATE,(UINT)(TBBS_DISABLED|TBBS_CHECKED)}){ if(vm&&(m&3)!=3&&(m&3)!=1)continue; printf("vm%d m%x st%x:",vm,m,st); for(int fl=0;fl<8;fl++){ S s(60,40,0xd0d8e0); s.dc.SelectObject(&afxGlobalData.fontRegular); B b(500,m&1?1:-1,m&2?_T("T&ex"):_T("")); b.m_bImage=m&1; b.m_bText=(m&2)!=0; b.m_bTextBelow=(m&4)!=0; b.m_bHorz=!(m&8); b.m_nStyle=st; b.m_pWndParent=t; b.OnCalculateSize(&s.dc,CSize(15,14),!(m&8)); CAfxDrawState ds; im.PrepareDrawImage(ds); b.OnDraw(&s.dc,CRect(3,2,57,37),&im,!(m&8),fl&4,fl&1,fl&2,TRUE); im.EndDrawImage(ds); printf(" %x",s.H()); } puts(""); } }
 DONE }
