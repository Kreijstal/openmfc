#include "mdi.h"
struct FF : Frame { using CMDIFrameWndEx::m_wndClientArea; };
START { FF f; f.Open(TRUE,1000,700); L("before same %d", (void*)CWnd::FromHandlePermanent(f.m_hWndMDIClient)==(void*)&f.m_wndClientArea); f.EnableMDITabbedGroups(TRUE,CMDITabInfo());
 L("after same %d hwnd %d", (void*)CWnd::FromHandlePermanent(f.m_hWndMDIClient)==(void*)&f.m_wndClientArea, f.m_wndClientArea.m_hWnd==f.m_hWndMDIClient);
 CDockablePane p; L("pane %d", p.Create(L"Pane",&f,CRect(0,0,200,200),TRUE,77,WS_CHILD|WS_VISIBLE|WS_CLIPSIBLINGS|WS_CLIPCHILDREN|CBRS_LEFT|CBRS_FLOAT_MULTI)); p.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&p); 
 for(const char* n:{"A","B","C"}) (new Child(n))->Open(f); Upd(f); AreaX* a=AreaOf(f); a->MDITabNewGroup(TRUE); Upd(f);
 auto st=[&](const char*w){ Upd(f); std::string s; for(int g=0;g<a->m_lstTabbedGroups.GetCount();++g){ s+=" ["; auto*t=G(f,g); for(int i=0;i<t->GetTabsNum();++i){CString l; t->GetTabLabel(i,l); if(i==t->GetActiveTab())s+='*'; s+=CStringA(l)+" ";} s+="]"; } CString t; if(auto*c=f.MDIGetActive())c->GetWindowText(t); L("%-10s active %ls%s pane mditabbed %d visible %d",w,(LPCWSTR)t,s.c_str(),p.IsMDITabbed(),p.IsWindowVisible()); };
 st("start"); auto* c=f.ControlBarToTabbedDocument(&p); L("doc %d",c!=0); st("to doc"); a->MDITabMoveToNextGroup(FALSE); st("moved"); a->MDITabNewGroup(TRUE); st("new"); if(c&&f.TabbedDocumentToControlBar(c)) L("back"); st("to bar"); c=f.ControlBarToTabbedDocument(&p); st("again"); if(c) c->SendMessage(WM_CLOSE); st("closed");
 while (CWnd* w = f.MDIGetActive()) w->DestroyWindow(); p.DestroyWindow(); f.DestroyWindow(); } FINISH
