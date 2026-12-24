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
 for(int spec=0;spec<2;++spec)for(int icon=0;icon<2;++icon)for(int col=0;col<2;++col)for(int f=0;f<8;++f)for(int c=0;c<2;++c){ if(icon&&f>3)continue; G(L"Group",spec,col,icon?ic:0); gr.m_rect=r; gr.m_sizeIcon=CSize(icon?16:0,16); if(c){ gr.m_clrText=RGB(1,2,3); gr.m_clrTextHot=RGB(4,5,6); } sprintf(t,"group spec%d icon%d collapsed%d hot%d sel%d can%d colour%d",spec,icon,col,f&1,(f>>1)&1,f>>2,c); draw(t,[&](CDC*d){ m.OnDrawTasksGroupCaption(d,&gr,f&1,(f>>1)&1,f>>2); }); gr.m_hIcon=0; }
 { G(L"",0,0,0); gr.m_rect=r; draw("group empty",[&](CDC*d){ m.OnDrawTasksGroupCaption(d,&gr,1,1,1); }); }
 { G(L"Group",0,0,0); gr.m_rect=CRect(5,5,20,30); draw("group small",[&](CDC*d){ m.OnDrawTasksGroupCaption(d,&gr,1,1,1); }); gr.m_rect=CRect(5,5,60,12); draw("group flat",[&](CDC*d){ m.OnDrawTasksGroupCaption(d,&gr,1,0,1); }); }
 for(int k=0;k<4;++k){ G(L"Group",0,0,0); gr.m_rect=r; if(k&1)tp.SetGroupCaptionHorzOffset(17); if(k&2)tp.SetGroupCaptionVertOffset(9); sprintf(t,"group offsets %d",k); draw(t,[&](CDC*d){ m.OnDrawTasksGroupCaption(d,&gr,0,0,1); }); }
 CImageList il; il.Create(16,16,ILC_COLOR32,2,2); il.Add(ic); il.Add(ic);
 for(int kind=0;kind<4;++kind)for(int en=0;en<2;++en)for(int bold=0;bold<2;++bold)for(int h=0;h<4;++h)for(int c=0;c<2;++c)for(int im=0;im<2;++im){ if(kind==3&&(bold||h||c||im))continue; G(L"G",0,0,0); tk.m_nIcon=kind==0?-1:1; tk.m_uiCommandID=kind==1?0:77; tk.m_clrText=tk.m_clrTextHot=(COLORREF)-1; tk.m_rect=r; tk.m_bEnabled=en; tk.m_bIsBold=bold; tk.m_bIsSeparator=kind==3; if(c){ tk.m_clrText=RGB(1,2,3); tk.m_clrTextHot=RGB(4,5,6); } sprintf(t,"task kind%d en%d bold%d hot%d sel%d colour%d image%d",kind,en,bold,h&1,h>>1,c,im); draw(t,[&](CDC*d){ m.OnDrawTask(d,&tk,im?&il:0,h&1,h>>1); }); }
 for(int k=0;k<4;++k){ G(L"G",0,0,0); tk.m_uiCommandID=k&1?77:0; tk.m_bIsSeparator=0; tk.m_nIcon=1; tk.m_strName=L"A long task text that wraps"; tp.EnableWrapTasks(k>>1); tp.EnableWrapLabels(k>>1); tp.SetTasksIconHorzOffset(k*3); sprintf(t,"task wrap %d",k); draw(t,[&](CDC*d){ m.OnDrawTask(d,&tk,&il,0,0); }); }
 { CWnd&p=w; w.ShowWindow(SW_SHOWNOACTIVATE); CEdit e; e.Create(WS_CHILD|WS_VISIBLE|WS_BORDER,CRect(10,10,60,40),&w,5); { CWindowDC a(&e); a.FillSolidRect(0,0,50,30,RGB(255,0,255)); } m.OnDrawControlBorder(&e); { CWindowDC a(&e); printf("control: %s %s %s %s %s %s\n",N(a.GetPixel(0,0)).c_str(),N(a.GetPixel(1,1)).c_str(),N(a.GetPixel(2,2)).c_str(),N(a.GetPixel(49,29)).c_str(),N(a.GetPixel(48,28)).c_str(),N(a.GetPixel(47,27)).c_str()); } e.DestroyWindow(); }
 puts("END"); Quit(); }
