#pragma once
#include "draw.h"
#undef ACC
#define ACC(n) using CMFCToolBarDateTimeCtrl::n;
struct T : CMFCToolBarDateTimeCtrl {
  T(){} T(UINT id,int im,DWORD st=0,int w=0):CMFCToolBarDateTimeCtrl(id,im,st,w){}
  ACC(m_iWidth)ACC(m_dwStyle)ACC(m_pWndDateTime)ACC(m_dwTimeStatus)ACC(m_time)ACC(m_bHorz)ACC(m_rect)ACC(m_sizeText)ACC(m_pWndParent)ACC(m_bIsHidden)ACC(m_iImage)ACC(m_bVisible)ACC(m_iUserImage)ACC(Initialize)ACC(AdjustRect)
  bool log=false; BOOL ed=TRUE;
  CMFCToolBarDateTimeCtrlImpl* CreateDateTimeCtrl(CWnd* p,const CRect& r) override { if(log)P("  v Create %s",R(r)); return CMFCToolBarDateTimeCtrl::CreateDateTimeCtrl(p,r);}
  void OnMove() override { if(log)P("  v OnMove"); CMFCToolBarDateTimeCtrl::OnMove();}
  void OnSize(int s) override { if(log)P("  v OnSize %d",s); CMFCToolBarDateTimeCtrl::OnSize(s);}
  void OnShow(BOOL s) override { if(log)P("  v OnShow %d",s); CMFCToolBarDateTimeCtrl::OnShow(s);}
  void SetStyle(UINT s) override { if(log)P("  v SetStyle %x",s); CMFCToolBarDateTimeCtrl::SetStyle(s);}
  void CopyFrom(const CMFCToolBarButton& s) override { if(log)P("  v CopyFrom"); CMFCToolBarDateTimeCtrl::CopyFrom(s);}
  BOOL IsEditable() const override { if(log)P("  v IsEditable"); return ed;}
  BOOL NotifyCommand(int c) override { BOOL r= CMFCToolBarDateTimeCtrl::NotifyCommand(c); if(log)P("  v NotifyCommand %d -> %d",c,r); return r;}
  const CRect GetInvalidateRect() const override { if(log)P("  v GetInvalidateRect"); return CMFCToolBarDateTimeCtrl::GetInvalidateRect();}
  SIZE OnCalculateSize(CDC* d,const CSize& s,BOOL h) override { SIZE r= CMFCToolBarDateTimeCtrl::OnCalculateSize(d,s,h); if(log)P("  v OnCalculateSize %d %d %d -> %d %d",s.cx,s.cy,h,r.cx,r.cy); return r;}
  void OnChangeParentWnd(CWnd* p) override { if(log)P("  v OnChangeParentWnd"); CMFCToolBarDateTimeCtrl::OnChangeParentWnd(p); }
  void D(const char* t){ bool l=log; log=false; HWND w=m_pWndDateTime?m_pWndDateTime->GetSafeHwnd():0; SYSTEMTIME s{}; DWORD st=9; if(w) st=DateTime_GetSystemtime(w,&s);
    P("%s: w%d st%x ts%x time %lld hz%d wnd%d rc %s tsz %d,%d hid%d vis%d id%u img%d ui%d nst%x txt%d im%d below%d '%ls' par%d | win %s ws%x ex%x en%d font%d id%d st%d %d-%d-%d %d:%d:%d.%d",t,m_iWidth,m_dwStyle,m_dwTimeStatus,llabs((long long)m_time.GetTime()-_time64(0))<9?-1:(long long)m_time.GetTime(),m_bHorz,m_pWndDateTime!=0,R(m_rect),m_sizeText.cx,m_sizeText.cy,m_bIsHidden,m_bVisible,m_nID,m_iImage,m_iUserImage,m_nStyle,m_bText,m_bImage,m_bTextBelow,(LPCWSTR)m_strText,m_pWndParent!=0,
      w?R(In(m_pWndDateTime->GetParent(),w)):"-", w?m_pWndDateTime->GetStyle():0, w?m_pWndDateTime->GetExStyle():0,w?m_pWndDateTime->IsWindowEnabled():0,w?m_pWndDateTime->GetFont()==&afxGlobalData.fontRegular:0, w?m_pWndDateTime->GetDlgCtrlID():0,st,s.wYear,s.wMonth,s.wDay,s.wHour,s.wMinute,s.wSecond,s.wMilliseconds); log=l; }
};
inline SYSTEMTIME ST(int y,int m,int d,int h=0,int mi=0,int s=0,int ms=0){ SYSTEMTIME t{}; t.wYear=y;t.wMonth=m;t.wDay=d;t.wHour=h;t.wMinute=mi;t.wSecond=s;t.wMilliseconds=ms; SYSTEMTIME u=t; FILETIME f; if(SystemTimeToFileTime(&t,&f)) FileTimeToSystemTime(&f,&u); return u; }
