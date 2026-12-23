#include "vmrec.h"
#include <afxvisualmanageroffice2007.h>
#include <afxvisualmanagervs2005.h>
#include <afxvisualmanagerwindows.h>
TheApp app; std::string gl;
struct V:CMFCVisualManager{ DECLARE_DYNCREATE(V) V(BOOL t=FALSE):CMFCVisualManager(t){ gl+=" ctor"; } ~V(){ gl+=" dtor"; } void OnUpdateSystemColors(){ gl+=" update"; CMFCVisualManager::OnUpdateSystemColors(); }
 using CMFCVisualManager::m_pVisManager; using CMFCVisualManager::m_pRTIDefault; using CMFCVisualManager::CreateVisualManager; };
IMPLEMENT_DYNCREATE(V,CMFCVisualManager)
void St(const char*w){ printf("%s:%s inst %s rti %s auto %d\n",w,gl.c_str(),V::m_pVisManager?V::m_pVisManager->GetRuntimeClass()->m_lpszClassName:"none",V::m_pRTIDefault?V::m_pRTIDefault->m_lpszClassName:"none",V::m_pVisManager?V::m_pVisManager->IsAutoDestroy():-1); gl.clear(); }
struct W:CMFCToolBar{ const char*n; int chg=0; void OnChangeVisualManager(){ gl+=std::string(" ")+n+".change"; CMFCToolBar::OnChangeVisualManager(); } void AdjustLayout(){ gl+=std::string(" ")+n+".layout"; CMFCToolBar::AdjustLayout(); } LRESULT WindowProc(UINT m,WPARAM w,LPARAM l){ if(m==AFX_WM_CHANGEVISUALMANAGER)gl+=std::string(" ")+n+".msg"; return CMFCToolBar::WindowProc(m,w,l);} };
struct F2:CFrameWndEx{ const char*n; LRESULT WindowProc(UINT m,WPARAM w,LPARAM l){ if(m==AFX_WM_CHANGEVISUALMANAGER)gl+=std::string(" ")+n+".msg"+std::to_string((int)w)+","+std::to_string((int)l); if(m==WM_NCCALCSIZE)gl+=std::string(" ")+n+".nccalc"; if(m==WM_WINDOWPOSCHANGING)gl+=std::string(" ")+n+".pos"+std::to_string(((WINDOWPOS*)l)->flags); return CFrameWndEx::WindowProc(m,w,l);} void RecalcLayout(BOOL b){ gl+=std::string(" ")+n+".recalc"; CFrameWndEx::RecalcLayout(b);} };
struct E:CWnd{ const char*n; LRESULT WindowProc(UINT m,WPARAM w,LPARAM l){ if(m==AFX_WM_CHANGEVISUALMANAGER)gl+=std::string(" ")+n+".msg"; if(m==WM_PAINT)gl+=std::string(" ")+n+".paint"; return CWnd::WindowProc(m,w,l);} };
struct MF:CPaneFrameWnd{ LRESULT WindowProc(UINT m,WPARAM w,LPARAM l){ if(m==AFX_WM_CHANGEVISUALMANAGER)gl+=" mini.msg"; if(m==WM_PAINT)gl+=" mini.paint"; return CPaneFrameWnd::WindowProc(m,w,l);} };
int main(){ START; AFX_GLOBAL_DATA&g=*GetGlobalData(); V::m_pVisManager=0; V::m_pRTIDefault=0;
 St("start"); V::GetInstance(); St("get"); V::SetDefaultManager(RUNTIME_CLASS(V)); St("set V"); V::GetInstance(); St("get"); V::SetDefaultManager(RUNTIME_CLASS(V)); St("set V again"); V::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManager)); St("set base"); V::SetDefaultManager(0); St("set null"); V::GetInstance(); St("get");
 V::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerOffice2007)); St("set 2007"); V::SetDefaultManager(RUNTIME_CLASS(V)); St("V"); V::GetInstance(); V::DestroyInstance(TRUE); St("destroy auto"); V::GetInstance(); V::DestroyInstance(FALSE); St("destroy any");
 V::SetDefaultManager(0); { g.clrBarFace=1; V a(TRUE); printf("temp colour %x\n",g.clrBarFace==1); St("temp"); } St("temp gone"); { g.clrBarFace=1; V a(FALSE); printf("perm colour %x\n",g.clrBarFace==1); St("perm"); a.OnUpdateSystemColors(); printf("upd %x\n",g.clrBarFace==1); g.clrBarFace=1; a.CMFCVisualManager::OnUpdateSystemColors(); printf("upd %x\n",g.clrBarFace==1); V::m_pVisManager=&a; V::DestroyInstance(TRUE); St("destroy auto, own"); V::m_pVisManager=0; } St("perm gone");
 { V*p=new V; V::m_pVisManager=p; St("placed"); V::SetDefaultManager(0); St("set null"); }
 { V*p=new V; V::m_pVisManager=p; V::GetInstance(); St("placed get"); V::DestroyInstance(); St("destroy"); }
 { V*p=new V; V::m_pVisManager=p; delete p; St("deleted"); V::m_pVisManager=0; }
 for(CRuntimeClass*c:{RUNTIME_CLASS(V),RUNTIME_CLASS(CMFCVisualManagerVS2005),RUNTIME_CLASS(CWnd),RUNTIME_CLASS(CView),(CRuntimeClass*)0}){ CMFCVisualManager*p=0; bool ok=true; if(c){ if(c==RUNTIME_CLASS(CWnd))continue; p=V::CreateVisualManager(c); printf("create %s: %s auto %d\n",c->m_lpszClassName,p?p->GetRuntimeClass()->m_lpszClassName:"null",p?p->IsAutoDestroy():-1); St("create"); if(p)delete p; } }
 V::SetDefaultManager(0); gl.clear();
 auto&f1=*new F2; f1.n="f1"; f1.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(0,0,300,200)); app.m_pMainWnd=&f1; auto&f2=*new F2; f2.n="f2"; f2.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,300,200)); auto&f3=*new F2; f3.n="f3nohwnd";
 auto&t1=*new W; t1.n="t1"; t1.Create(&f1); auto&t2=*new W; t2.n="t2"; t2.Create(&f1); auto&t3=*new W; t3.n="t3nohwnd"; auto&e=*new E; e.n="e"; e.Create(0,L"",WS_CHILD|WS_VISIBLE,CRect(0,0,9,9),&f1,5); auto&mf=*new MF; mf.Create(L"m",WS_POPUP|WS_CAPTION|WS_VISIBLE,CRect(0,0,99,99),&f1);
 MSG q; auto pump=[&]{ while(PeekMessage(&q,0,0,0,PM_REMOVE))DispatchMessage(&q); }; pump(); gl.clear();
 V::RedrawAll(); St("RedrawAll"); pump(); St(" paint"); V::AdjustToolbars(); St("AdjustToolbars"); pump(); gl.clear(); V::AdjustFrames(); St("AdjustFrames"); pump(); gl.clear(); V::SetDefaultManager(RUNTIME_CLASS(V)); St("SetDefaultManager"); pump(); St(" paint"); V::SetDefaultManager(RUNTIME_CLASS(V)); St("same"); V::GetInstance()->SetMenuFlatLook(); St("flat"); V::SetDefaultManager(0); St("null");
 CMFCToolBar::SetCustomizeMode(TRUE); gl.clear(); V::SetDefaultManager(RUNTIME_CLASS(V)); St("customize"); V::RedrawAll(); St("customize redraw"); CMFCToolBar::SetCustomizeMode(FALSE);
 DONE }
