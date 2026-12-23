#include "h.h"
struct P : Log<CPane> { P(const char*s="p"):Log(s){} using CPane::m_pMiniFrameRTC; using CPane::m_ptClientHotSpot;using CPane::m_sizeMin;using CPane::m_bExclusiveRow;using CPane::m_bPinState;using CPane::m_bCaptured; using CPane::m_dwEnabledAlignment; using CPane::m_pData; using CPane::m_nID;
 void Fields(){ printf("rtc %s nCount %d data %d borders %d %d %d %d gap %d mru %d min %ld %ld excl %d pin %d dm %d ena %lx cbs %lx nid %u\n",m_pMiniFrameRTC?m_pMiniFrameRTC->m_lpszClassName:"0",m_nCount,m_pData!=0,m_cxLeftBorder,m_cxRightBorder,m_cyTopBorder,m_cyBottomBorder,m_cxDefaultGap,m_nMRUWidth,m_sizeMin.cx,m_sizeMin.cy,m_bExclusiveRow,m_bPinState,m_bDisableMove,m_dwEnabledAlignment,m_dwControlBarStyle,m_nID);
 auto&d=m_dragFrameImpl; printf("drag %ld,%ld %s %s %d %d\n",d.m_ptHot.x,d.m_ptHot.y,R(d.m_rectDrag).c_str(),R(d.m_rectExpectedDocked).c_str(),d.m_bDragStarted,d.m_nInsertedTabID);} };
BEGIN
  P p; p.Fields(); p.Dump("new");
  CRect r(0,0,100,50);
  p.SetBorders(1,2,3,4); p.Fields(); CRect b=p.GetBorders(); printf("%s\n",R(b).c_str());
  p.SetBorders(CRect(9,8,7,-6)); b=p.GetBorders(); printf("%ld %ld %ld %ld\n",b.left,b.top,b.right,b.bottom);
  T(p.SetBorders((LPCRECT)NULL)) p.Fields(); p.SetBorders(1,2,3,4);
  DWORD st[]={0,CBRS_ALIGN_TOP,CBRS_ALIGN_LEFT,CBRS_BORDER_LEFT,CBRS_BORDER_TOP,CBRS_BORDER_RIGHT,CBRS_BORDER_BOTTOM,CBRS_GRIPPER,CBRS_GRIPPER|CBRS_FLOATING,CBRS_GRIPPER|CBRS_ALIGN_TOP,CBRS_GRIPPER|CBRS_ALIGN_LEFT,CBRS_BORDER_3D,CBRS_BORDER_ANY|CBRS_GRIPPER,CBRS_FLOATING|CBRS_BORDER_ANY,CBRS_SIZE_DYNAMIC};
  g_log=0;
  for(DWORD s:st) for(int h=0;h<2;++h){ p.SetPaneStyle(s); CRect c(0,0,100,50); p.CalcInsideRect(c,h); printf("inside %lx h%d %ld %ld %ld %ld\n",s,h,c.left,c.top,c.right,c.bottom);} 
  g_log=1; p.SetPaneStyle(0);
  for(auto x:{std::pair<int,int>{3,8},{3,8},{0,8},{5,0},{0,0},{2,16},{-1,8},{1,-1},{-1,-4},{0,-1},{0x7fffffff,0x7fffffff},{1000,1}}){ BOOL q=-9; void*o=p.m_pData; try{q=p.AllocElements(x.first,x.second);}catch(CException*e){ printf("throws %s\n",e->GetRuntimeClass()->m_lpszClassName); e->Delete();} if(o==p.m_pData)printf("samebuf "); printf("alloc %d %d -> %d n %d data %d",x.first,x.second,q,p.m_nCount,p.m_pData!=0); if(o!=p.m_pData&&p.m_pData&&p.m_nCount&&x.second){ int z=1; for(int k=0;k<x.first*x.second;++k) if(((char*)p.m_pData)[k]) z=0; printf(" zero %d",z); memset(p.m_pData,7,x.first*x.second);} puts(""); }
  CString s; p.GetPaneName(s); printf("name '%ls'\n",s.GetString());
  p.SetVirtualRect(CRect(1,2,3,4),FALSE); p.Dump("v0"); p.SetVirtualRect(CRect(5,6,17,28),TRUE); p.Dump("v1");
  p.SetActiveInGroup(TRUE); printf("act %d\n",p.m_bActiveInGroup); p.SetActiveInGroup(FALSE); printf("act %d\n",p.m_bActiveInGroup);p.SetActiveInGroup(7); printf("act %d\n",p.m_bActiveInGroup);
  T(printf("tabbed %d\n",p.IsTabbed())) T(printf("tabdoc %d\n",p.CanBeTabbedDocument()))
  T(p.CalcRecentDockedRect()) p.Dump("crd"); T(p.StoreRecentDockSiteInfo()) p.Dump("store");
  T(p.SetDragMode(TRUE)) printf("dm %d\n",p.IsDragMode()); T(p.SetDragMode(FALSE)) printf("dm %d\n",p.IsDragMode());
  T(p.ConvertToTabbedDocument(TRUE))
  T(printf("exp %d\n",p.GetAvailableExpandSize())) T(printf("str %d\n",p.GetAvailableStretchSize()))
  P q("q"); q.SetBorders(9,9,9,9); q.m_dwStyle=0x1234; q.m_nMRUWidth=77; q.m_cxDefaultGap=5; q.AllocElements(2,8); q.SetMinSize(CSize(3,4)); q.SetClientHotSpot(CPoint(8,9)); q.SetExclusiveRowMode(TRUE); q.m_nID=42; q.m_rectSavedDockedRect=CRect(1,1,2,2); q.m_bRecentFloatingState=TRUE;q.m_bWasFloatingBeforeMove=1;q.m_bWasFloatingBeforeTabbed=1; q.m_recentDockInfo.m_rectRecentFloatingRect=CRect(4,5,6,7);q.m_recentDockInfo.m_dwRecentAlignmentToFrame=0x2000;q.m_recentDockInfo.m_nRecentRowIndex=3;q.m_recentDockInfo.m_nRecentTabNumber=4; q.m_bFirstInGroup=q.m_bLastInGroup=q.m_bActiveInGroup=1; q.m_bDisableMove=true; q.m_bPinState=1; q.m_dwEnabledAlignment=0xf000; q.SetVirtualRect(CRect(5,5,9,9),FALSE); q.m_pMiniFrameRTC=RUNTIME_CLASS(CMultiPaneFrameWnd);
  P w("w"); T(w.CopyState(&q)) w.Fields(); w.Dump("copied"); printf("hot %ld\n",w.m_ptClientHotSpot.x);
  END; }
