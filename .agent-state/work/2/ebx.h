#pragma once
#include "common.h"
#define ACC(n) using CMFCToolBarEditBoxButton::n;
struct B : CMFCToolBarEditBoxButton {
  B(){} B(UINT id,int im,DWORD st=ES_AUTOHSCROLL,int w=0):CMFCToolBarEditBoxButton(id,im,st,w){}
  ACC(m_iWidth)ACC(m_dwStyle)ACC(m_pWndEdit)ACC(m_strContents)ACC(m_bChangingText)ACC(m_bHorz)ACC(m_bIsHotEdit)ACC(m_uiMenuResID)
  ACC(m_rect)ACC(m_sizeText)ACC(m_pWndParent)ACC(m_bIsHidden)ACC(m_iImage)ACC(m_bVisible)ACC(m_iUserImage) ACC(SetHotEdit) ACC(Initialize)
  ACC(m_bLocked)ACC(m_bDisableFill)ACC(m_bExtraSize)
  bool log=false;
  void OnShowEditbox(BOOL b) override { if(log)P("  v OnShowEditbox %d",b); CMFCToolBarEditBoxButton::OnShowEditbox(b);}
  CEdit* CreateEdit(CWnd* p,const CRect& r) override { if(log)P("  v CreateEdit %s",R(r)); return CMFCToolBarEditBoxButton::CreateEdit(p,r);}
  void OnMove() override { if(log)P("  v OnMove"); CMFCToolBarEditBoxButton::OnMove();}
  void OnSize(int s) override { if(log)P("  v OnSize %d",s); CMFCToolBarEditBoxButton::OnSize(s);}
  void OnShow(BOOL s) override { if(log)P("  v OnShow %d",s); CMFCToolBarEditBoxButton::OnShow(s);}
  void SetContents(const CString& s) override { if(log)P("  v SetContents %ls",(LPCWSTR)s); CMFCToolBarEditBoxButton::SetContents(s);}
  void GetEditBorder(CRect& r) override { if(log)P("  v GetEditBorder"); CMFCToolBarEditBoxButton::GetEditBorder(r);}
  void SetStyle(UINT s) override { if(log)P("  v SetStyle %x",s); CMFCToolBarEditBoxButton::SetStyle(s);}
  BOOL IsEditable() const override { if(log)P("  v IsEditable"); return CMFCToolBarEditBoxButton::IsEditable();}
  BOOL HasFocus() const override { if(log)P("  v HasFocus"); return CMFCToolBarEditBoxButton::HasFocus();}
  HWND GetHwnd() override { if(log)P("  v GetHwnd"); return CMFCToolBarEditBoxButton::GetHwnd();}
  BOOL NotifyCommand(int c) override { BOOL r= CMFCToolBarEditBoxButton::NotifyCommand(c); if(log)P("  v NotifyCommand %x -> %d ('%ls' ch%d)",c,r,(LPCWSTR)m_strContents,m_bChangingText); return r;}
  const CRect GetInvalidateRect() const override { if(log)P("  v GetInvalidateRect"); return CMFCToolBarEditBoxButton::GetInvalidateRect();}
  SIZE OnCalculateSize(CDC* d,const CSize& s,BOOL h) override { SIZE r= CMFCToolBarEditBoxButton::OnCalculateSize(d,s,h); if(log)P("  v OnCalculateSize %d %d %d -> %d %d",s.cx,s.cy,h,r.cx,r.cy); return r;}
  BOOL IsWindowVisible() override { if(log)P("  v IsWindowVisible"); return CMFCToolBarEditBoxButton::IsWindowVisible();}
  void OnChangeParentWnd(CWnd* p) override { if(log)P("  v OnChangeParentWnd"); CMFCToolBarEditBoxButton::OnChangeParentWnd(p); }
  void D(const char* t){ bool l=log; log=false; HWND w=m_pWndEdit?m_pWndEdit->GetSafeHwnd():0; CString s; if(w) m_pWndEdit->GetWindowText(s);
    P("%s: w%d st%x wnd%d '%ls' ch%d hz%d hot%d menu%u rc %s tsz %d,%d hid%d vis%d id%u img%d ui%d nst%x txt%d im%d ub%d below%d '%ls' par%d | win %s ws%x ex%x '%ls' en%d font%d id%d",t,m_iWidth,m_dwStyle,m_pWndEdit!=0,(LPCWSTR)m_strContents,m_bChangingText,m_bHorz,m_bIsHotEdit,m_uiMenuResID,R(m_rect),m_sizeText.cx,m_sizeText.cy,m_bIsHidden,m_bVisible,m_nID,m_iImage,m_iUserImage,m_nStyle,m_bText,m_bImage,m_bUserButton,m_bTextBelow,(LPCWSTR)m_strText,m_pWndParent!=0,
      w&&m_pWndParent?R(In(m_pWndEdit->GetParent(),w)):"-", w?m_pWndEdit->GetStyle():0, w?m_pWndEdit->GetExStyle():0,(LPCWSTR)s,w?m_pWndEdit->IsWindowEnabled():0,w?m_pWndEdit->GetFont()==&afxGlobalData.fontRegular:0, w?m_pWndEdit->GetDlgCtrlID():0); log=l; }
};
