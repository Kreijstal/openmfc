#include "common.h"
extern App app; inline bool on=false;
struct Sp : CMFCToolBarSpinEditBoxButton { typedef CMFCToolBarSpinEditBoxButton B; Sp(){} Sp(UINT i,int im,DWORD s=ES_AUTOHSCROLL,int w=0):B(i,im,s,w){}
 using B::m_nMin; using B::m_nMax; using B::m_wndSpin; using B::m_pWndEdit; using B::m_strContents; using B::m_dwStyle; using B::m_iWidth; using B::m_bHorz; using B::m_bChangingText; using B::m_bIsHotEdit; using B::m_uiMenuResID; using B::m_rect; using B::m_strText; using B::m_bTextBelow; using B::Init; using B::m_bIsHidden; using B::m_nStyle; using B::m_bVisible;
 CEdit* CreateEdit(CWnd*w,const CRect&r) override { if(on)P(" CreateEdit"); return B::CreateEdit(w,r);} void OnMove() override { if(on)P(" OnMove"); B::OnMove(); } void OnSize(int n) override { if(on)P(" OnSize"); B::OnSize(n);} 
 void GetEditBorder(CRect&r) override { if(on)P(" GetEditBorder"); B::GetEditBorder(r); if(on)P(" -> %s",Rc(r)); } void CopyFrom(const CMFCToolBarButton&b) override { if(on)P(" CopyFrom"); B::CopyFrom(b);} void Serialize(CArchive&a) override { B::Serialize(a);} 
 BOOL OnUpdateToolTip(CWnd*w,int i,CToolTipCtrl&t,CString&s) override { return B::OnUpdateToolTip(w,i,t,s);} void OnShowEditbox(BOOL b) override { if(on)P(" OnShowEditbox %d",b); B::OnShowEditbox(b);} 
 HWND GetHwnd() override { if(on)P(" GetHwnd"); return B::GetHwnd(); } void SetContents(const CString&s) override { if(on)P(" SetContents '%ls'",(LPCWSTR)s); B::SetContents(s);} BOOL NotifyCommand(int n) override { if(on)P(" Notify %x",n); return B::NotifyCommand(n);} 
 void OnShow(BOOL b) override { if(on)P(" OnShow %d",b); B::OnShow(b);} BOOL HaveHotBorder() const override { return B::HaveHotBorder(); } void OnChangeParentWnd(CWnd*w) override { if(on)P(" OnChangeParentWnd %d",w!=0); B::OnChangeParentWnd(w);} 
 SIZE OnCalculateSize(CDC*d,const CSize&s,BOOL h) override { if(on)P(" OnCalculateSize"); return B::OnCalculateSize(d,s,h);} };
