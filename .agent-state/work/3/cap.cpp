#include "o3.h"
#include <afxtaskspane.h>
struct Ap:CWinAppEx{ void K(){ SetRegistryKey(L"OpenMFC office2003 probes"); } } theApp;
struct D3:M3{ void OnDrawTasksGroupIcon(CDC*d,CMFCTasksPaneTaskGroup*g,int i,BOOL a,BOOL b,BOOL c)override{ printf("  >Icon off %d %d %d %d\n",i,a,b,c); M3::OnDrawTasksGroupIcon(d,g,i,a,b,c); } };
struct W2:CWnd{};
int main(){ Start(); theApp.K(); D3 m; AFX_GLOBAL_DATA&g=*GetGlobalData(); m.Mark(); Setup(m); struct Fr:CFrameWndEx{ void PostNcDestroy()override{} } w; w.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,600,400)); theApp.m_pMainWnd=&w; CRect r(10,10,140,32);
 CMFCTasksPane tp; tp.Create(L"tp",&w,CRect(0,0,150,190),TRUE,106,WS_CHILD|WS_VISIBLE|CBRS_LEFT); int gi=tp.AddGroup(L"Group"); tp.AddTask(gi,L"Task",1,77); CMFCTasksPaneTaskGroup&gr=*tp.GetTaskGroup(gi); CMFCTasksPaneTask&tk=*(CMFCTasksPaneTask*)gr.m_lstTasks.GetHead();
 auto G=[&](const wchar_t*n,int spec,int col,HICON i){ gr.m_strName=n; gr.m_bIsSpecial=spec; gr.m_bIsCollapsed=col; gr.m_hIcon=i; gr.m_clrText=gr.m_clrTextHot=(COLORREF)-1; };
 auto draw=[&](const char*t,auto f){ puts(t); Guard([&]{ Meta d; f(&d); d.Done(); }); };
 HICON ic=LoadIcon(0,IDI_APPLICATION); char t[120];

 struct Rec{ static int CALLBACK P(HDC,HANDLETABLE*,const ENHMETARECORD*r,int,LPARAM l){ const DWORD*p=r->dParm; if(r->iType==EMR_EXTTEXTOUTW){ auto*t=(const EMREXTTEXTOUTW*)r; auto&c=t->emrtext.rcl; if(t->emrtext.nChars) printf(" text(%ld,%ld,%ld,%ld)",c.left,c.top,c.right,c.bottom); else { static int n; if(!(++n&3))printf(" frame[%ld,%ld]",c.left,c.top); } } if(r->iType==EMR_TRANSPARENTBLT)printf(" img(%ld,%ld,%ld)",(long)p[4],(long)p[5],(long)p[6]); if(r->iType==EMR_EXTSELECTCLIPRGN&&p[0]){ auto*q=(const RECT*)((const RGNDATA*)(p+2))->Buffer; int n=((const RGNDATA*)(p+2))->rdh.nCount; printf(" rgn"); for(int i=0;i<n&&i<6;++i)printf("[%ld,%ld-%ld]",q[i].left,q[i].top,q[i].right); } return 1; } };
 srand(3); for(int k=0;k<60;++k){ G(L"G",0,0,0); int h=k<30?1:rand()%14; CRect q(CPoint(rand()%20,rand()%20),CSize(8+rand()%90,6+rand()%40)); if(k<12)q=CRect(0,0,100,8+3*k); if(k>=50)CMFCToolBar::SetLargeIcons(1); gr.m_rect=q; int ho=k%3?-1:rand()%12,vo=k%4?-1:rand()%7; tp.SetGroupCaptionHorzOffset(ho); tp.SetGroupCaptionVertOffset(vo); int can=k%5!=0; printf("(%d,%d,%d,%d) w%d h%d off %d %d can%d:",q.left,q.top,q.right,q.bottom,q.Width(),q.Height(),ho,vo,can); Meta d; m.OnDrawTasksGroupCaption(&d,&gr,1,0,can); HENHMETAFILE f=CloseEnhMetaFile(d.Detach()); EnumEnhMetaFile(0,f,(ENHMFENUMPROC)Rec::P,0,0); puts(""); }
 Quit(); }
