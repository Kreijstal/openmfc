#include "tbmake.h"
int main(){ CFrameWnd*f=Init(); srand(5); unsigned long long sum=0;
 for(int it=0;it<700;++it){ TB t; static const DWORD al[]={CBRS_ALIGN_TOP,CBRS_ALIGN_BOTTOM,CBRS_ALIGN_LEFT,CBRS_ALIGN_RIGHT,CBRS_TOP,CBRS_LEFT,0,CBRS_BOTTOM}; DWORD st=al[rand()%8]|(rand()%16<<8)|(rand()%3?CBRS_SIZE_DYNAMIC:0)|(rand()%4?0:CBRS_SIZE_FIXED)|(rand()%2?CBRS_FLOATING:0)|(rand()%2?CBRS_GRIPPER:0)|(rand()%2?CBRS_BORDER_3D:0);
  t.CreateEx(f,rand()%2?TBSTYLE_FLAT:0,WS_CHILD|WS_VISIBLE|st,CRect(rand()%6,rand()%6,rand()%6,rand()%6)); if(rand()%2)t.SetSizes(CSize(20+rand()%20,20+rand()%20),CSize(12,12)); if(rand()%5==0)t.SetHeight(rand()%60);
  UINT ids[16]; int n=rand()%14; for(int i=0;i<n;++i)ids[i]=rand()%4?100+i:0; t.SetButtons(ids,n); std::vector<HWND> w; std::vector<int> ix;
  for(int i=0;i<n;++i) { if(rand()%6==0){ t.SetButtonInfo(i,500+i,TBBS_SEPARATOR,20+rand()%90); CRect r; t.GetItemRect(i,&r); if(rand()%4){ HWND h=CreateWindowW(L"STATIC",L"",WS_CHILD|WS_VISIBLE,r.left+rand()%3,r.top+rand()%3,r.Width(),r.Height(),t,(HMENU)(UINT_PTR)(500+i),0,0); w.push_back(h);} } else if(rand()%7==0)t.SetButtonStyle(i,(t.GetButtonStyle(i)^(rand()%2?TBBS_HIDDEN:TBBS_WRAPPED))); }
  printf("%d: style %x n %d borders %d %d %d %d btn %d %d delayed %d mru %d\n",it,t.m_dwStyle,n,t.m_cxLeftBorder,t.m_cyTopBorder,t.m_cxRightBorder,t.m_cyBottomBorder,t.m_sizeButton.cx,t.m_sizeButton.cy,t.m_bDelayedButtonLayout,t.m_nMRUWidth);
  for(int k=0;k<5;++k){ int op=rand()%6; DWORD mode=rand()%128; int len=rand()%8==0?-1:rand()%300; CSize z(0,0); if(rand()%5==0)t.m_nMRUWidth=rand()%200; if(op==0)z=t.CalcFixedLayout(rand()%2,rand()%2); else if(op<4)z=t.CalcDynamicLayout(len,mode); else if(op==4)z=t.CalcLayout(mode,len); else t.Layout();
   printf(" op %d mode %x len %d: %d %d mru %d del %d |",op,mode,len,z.cx,z.cy,t.m_nMRUWidth,t.m_bDelayedButtonLayout); for(int i=0;i<n;++i){ CRect r; t.GetItemRect(i,&r); printf("%x:%d,%d,%d,%d ",HIWORD(t.GetButtonStyle(i)),r.left,r.top,r.right,r.bottom);} for(HWND h:w){CRect r; GetWindowRect(h,&r); t.ScreenToClient(&r); printf("c%d,%d,%d,%d ",r.left,r.top,r.right,r.bottom);} puts(""); }
  if(t.m_hWnd)t.DestroyWindow(); }
 END; }
