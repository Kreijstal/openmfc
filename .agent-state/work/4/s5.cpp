#include "sb.h"
struct Fr:CFrameWnd{ BOOL OnCmdMsg(UINT id,int code,void*x,AFX_CMDHANDLERINFO*h) override { if(code==CN_UPDATE_COMMAND_UI)printf(" frame %u\n",id); return CFrameWnd::OnCmdMsg(id,code,x,h);} };
#define BODY(B) afx_msg void R(CCmdUI*u){ printf(#B " reflect id %u idx %u\n",u->m_nID,u->m_nIndex); if(u->m_nID==101)u->ContinueRouting(); else u->Enable(FALSE);} afx_msg void D(CCmdUI*u){ printf(#B " direct id %u\n",u->m_nID); if(u->m_nID==103)u->ContinueRouting();} DECLARE_MESSAGE_MAP() public:
struct T3:TB{ BODY(T3) }; struct S3:SB{ BODY(S3) }; struct T4:TB{ BODY(T4) }; struct S4:SB{ BODY(S4) };
BEGIN_MESSAGE_MAP(T3,CToolBar) ON_UPDATE_COMMAND_UI_REFLECT(&T3::R) ON_UPDATE_COMMAND_UI_RANGE(101,103,&T3::D) END_MESSAGE_MAP()
BEGIN_MESSAGE_MAP(S3,CStatusBar) ON_UPDATE_COMMAND_UI_REFLECT(&S3::R) ON_UPDATE_COMMAND_UI_RANGE(101,103,&S3::D) END_MESSAGE_MAP()
BEGIN_MESSAGE_MAP(T4,CToolBar) ON_UPDATE_COMMAND_UI_RANGE(101,103,&T4::D) END_MESSAGE_MAP()
BEGIN_MESSAGE_MAP(S4,CStatusBar) ON_UPDATE_COMMAND_UI_RANGE(101,103,&S4::D) END_MESSAGE_MAP()
int main(){ Init(); Fr*f=new Fr; f->Create(0,L"f"); UINT ids[]={100,101,0,102,103,104};
 { T3 t; t.CreateEx(f); t.SetButtons(ids,6); t.SetButtonInfo(5,104,TBBS_SEPARATOR,30); t.OnUpdateCmdUI(f,TRUE); for(int i=0;i<6;++i)printf("%x ",t.GetButtonStyle(i)); puts(""); }
 { T4 t; t.CreateEx(f); t.SetButtons(ids,6); t.OnUpdateCmdUI(f,TRUE); for(int i=0;i<6;++i)printf("%x ",t.GetButtonStyle(i)); puts(""); }
 { S3 t; t.Create(f); t.SetIndicators(0,6); for(int i=0;i<6;++i)t.SetPaneInfo(i,ids[i],0,20); t.OnUpdateCmdUI(f,TRUE); for(int i=0;i<6;++i)printf("%x ",t.GetPaneStyle(i)); puts(""); }
 { S4 t; t.Create(f); t.SetIndicators(0,6); for(int i=0;i<6;++i)t.SetPaneInfo(i,ids[i],0,20); t.OnUpdateCmdUI(f,TRUE); for(int i=0;i<6;++i)printf("%x ",t.GetPaneStyle(i)); puts(""); }
 END; }
