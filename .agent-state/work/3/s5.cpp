#include "combo.h"
#include <afxaccessibility.h>
struct Bar:CMFCToolBar{ using CMFCToolBar::m_bCustomizeMode; };
int main(){ Start(); Host h; h.CreateEx(0,AfxRegisterWndClass(0),L"h",WS_POPUP|WS_VISIBLE,0,0,700,300,0,0); CClientDC dc(&h); dc.SelectObject(&afxGlobalData.fontRegular);
 for(int sel:{-1,1,7}) for(int win:{0,1}) for(int st:{3,2}) for(int items:{0,3}){ Combo a(9,4,2,120); for(int i=0;i<items;++i)a.AddItem(CString((wchar_t)(L'k'+i)),0x100000005ull*i); a.m_iSelIndex=sel; a.m_strEdit=L"txt"; a.m_bIsHotEdit=1; a.m_bHorz=0; a.m_bIsRibbon=1; a.m_strText=L"T"; CMemFile f; { CArchive ar(&f,CArchive::store); a.Serialize(ar);} f.SeekToBegin();
  Combo b(3,1,st,50); b.m_rect.SetRect(1,1,60,22); if(win)b.OnChangeParentWnd(&h); b.log=1; Trace(b,h); P("== sel%d win%d st%d items%d\n",sel,win,st,items); { CArchive ar(&f,CArchive::load); gTrace=1; try{ b.Serialize(ar); }catch(CException*e){ P("throw %s\n",e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } gTrace=0; } b.Dump("load"); }
 for(LPCWSTR t:{L"a",L"A long text that needs more than one line",L"&File\tx",L"x\ny",L"Wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww"}) for(int w:{0,5,40,120}) { Combo a(9,4,2,120); a.m_iWidth=w; a.m_strText=t; a.m_bTextBelow=1; SIZE z=a.OnCalculateSize(&dc,CSize(23,22),1); P("%d %d,%d text %d,%d\n",w,z.cx,z.cy,a.m_sizeText.cx,a.m_sizeText.cy); }
 { Combo a(9,4,2,120); a.OnChangeParentWnd(&h); a.log=1; Bar::m_bCustomizeMode=1; a.SetStyle(0); Bar::m_bCustomizeMode=0; puts("other window"); a.log=0; CListBox z; }
 { // a combo that already has items, and one that cannot be created
  struct Pre:Combo{ int mode; Pre(int m):Combo(9,4,m&2?2:3,120),mode(m){} CComboBox*CreateCombo(CWnd*p,const CRect&r)override{ if(mode&1)return 0; CComboBox*c=new CComboBox; c->Create(WS_CHILD|WS_VISIBLE|CBS_DROPDOWN,r,p,77); c->AddString(L"pre1"); c->SetItemData(c->AddString(L"pre2"),5); return c; } CMFCToolBarComboBoxEdit*CreateEdit(CWnd*p,const CRect&r,DWORD s)override{ return mode&4?0:Combo::CreateEdit(p,r,s);} };
  for(int m=0;m<8;++m) for(int s:{-1,0,5}){ Pre a(m); a.AddItem(L"own",3); a.m_iSelIndex=s; a.m_rect.SetRect(1,1,99,33); a.log=1; Trace(a,h); gTrace=1; P("== mode%d sel%d\n",m,s); try{ a.OnChangeParentWnd(&h); }catch(CException*e){ P("throw %s\n",e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } gTrace=0; a.Dump("pre"); } }
 { Combo a(9,4,3,100); a.log=1; puts("same height"); a.SetDropDownHeight(150); puts("1"); a.SetDropDownHeight(0); a.SetDropDownHeight(-4); a.Dump("neg"); }
 Done(); }
