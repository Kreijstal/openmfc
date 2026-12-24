#include "ost.h"
AppT app; using Doc = DocT<COleDocument>;
COleClientItem* g_sel = nullptr;
struct V : CView { DECLARE_DYNCREATE(V) void OnDraw(CDC*) override {} BOOL IsSelected(const CObject* o) const override { return g_sel && o == g_sel; } void OnUpdate(CView*, LPARAM l, CObject*) override { L("  view.OnUpdate(%d)\n", (int)l); } void PostNcDestroy() override { L("  ~view\n"); CView::PostNcDestroy(); } };
IMPLEMENT_DYNCREATE(V, CView)
struct F : CFrameWnd { void ActivateFrame(int n) override { L("  frame.Activate(%d)\n", n); CFrameWnd::ActivateFrame(n); } };
struct It : Dirty { using Dirty::Dirty; BOOL DoVerb(LONG v, CView* w, LPMSG m) override { L("  item%d.DoVerb(%d,%d)\n", extra, v, !!w); return TRUE; } void OnDeactivateUI(BOOL b) override { L("  item%d.DeactivateUI(%d)\n", extra, b); } using COleClientItem::m_pView; using COleClientItem::m_nItemState; using COleClientItem::m_nItemType; };
F* Frame(Doc& d, V*& v, bool vis) { auto* f = new F; f->Create(nullptr, L"frame", WS_OVERLAPPEDWINDOW, CRect(0, 0, 300, 200)); CCreateContext c; c.m_pCurrentDoc = &d; c.m_pNewViewClass = RUNTIME_CLASS(V); v = (V*)f->CreateView(&c); f->SetActiveView(v); if (vis) f->ShowWindow(SW_SHOWNA); return f; }
struct Ui : CCmdUI { int en = -1, chk = -1; CString t; void Enable(BOOL b) override { en = b; } void SetCheck(int n) override { chk = n; } void SetText(LPCTSTR s) override { t = s; } };
int main() { Start(app); Reg reg;
  Doc d; V *v = nullptr, *v2 = nullptr; It *x = new It(&d), *y = new It(&d); x->extra = 1; y->extra = 2; Stub s, t; x->m_lpObject = &s; y->m_lpObject = &t;
  s.dirty = t.dirty = S_OK; Step("two dirty", [&] { d.UpdateModifiedFlag(); }); x->m_nItemType = OT_LINK; y->m_nItemType = OT_LINK; Step("path links", [&] { d.SetPathName(L"C:\\q.z", FALSE); });
  Step("no frame", [&] { printf(" %d\n", !!d.GetFirstFrame()); d.OnIdle(); d.OnShowViews(TRUE); });  d.State();
  F* f = Frame(d, v, false); Step("hidden", [&] { printf(" %d\n", d.GetFirstFrame() == f); d.OnIdle(); }); d.State(); f->ShowWindow(SW_SHOWNA); Step("shown", [&] { d.OnIdle(); }); d.State(); Step("shown again", [&] { d.OnIdle(); }); f->ShowWindow(SW_HIDE); Step("hidden", [&] { d.OnIdle(); }); d.State(); 
  Step("showviews", [&] { d.COleDocument::OnShowViews(TRUE); printf(" vis%d\n", f->IsWindowVisible()); f->ShowWindow(SW_SHOWNA); d.COleDocument::OnShowViews(FALSE); printf(" vis%d\n", f->IsWindowVisible()); });
  F* f2 = Frame(d, v2, true); CWnd kid; kid.CreateEx(0, L"STATIC", L"", WS_CHILD, 0, 0, 5, 5, v->m_hWnd, 0); CWnd none; CWnd pop; pop.CreateEx(0, L"STATIC", L"", WS_POPUP, 0, 0, 5, 5, v->m_hWnd, 0);
  CWnd* w[] = {v, f, &kid, v2, f2, &pop, CWnd::GetDesktopWindow()}; const char* wn[] = {"v", "f", "kid", "v2", "f2", "pop", "desk"};
  for (int st = 0; st < 5; ++st) for (int vw = 0; vw < 2; ++vw) { x->m_nItemState = (COleClientItem::ItemState)st; x->m_pView = vw ? v2 : v; y->m_nItemState = COleClientItem::loadedState; printf("state%d view%d:", st, vw); for (int i = 0; i < 7; ++i) Try([&] { auto* r = d.GetInPlaceActiveItem(w[i]); printf(" %s=%d", wn[i], r ? ((Item*)r)->extra : 0); }); printf("\n"); }
  x->m_nItemState = y->m_nItemState = COleClientItem::activeUIState; x->m_pView = y->m_pView = v; printf("both %d\n", ((Item*)d.GetInPlaceActiveItem(v))->extra); x->m_pView = nullptr; Try([&] { auto* r = d.GetInPlaceActiveItem(v); printf("null view %d\n", r ? ((Item*)r)->extra : 0); }); 
  y->m_nItemState = COleClientItem::activeState; x->m_nItemState = COleClientItem::loadedState; Step("preclose active", [&] { d.PreCloseFrame(f); }); y->m_nItemState = COleClientItem::activeUIState; Step("preclose f2", [&] { d.PreCloseFrame(f2); }); Step("preclose f", [&] { d.PreCloseFrame(f); });
  x->m_nItemState = y->m_nItemState = COleClientItem::loadedState; x->m_pView = y->m_pView = nullptr;
  for (int sel = 0; sel < 3; ++sel) { g_sel = sel == 1 ? x : sel == 2 ? y : nullptr; printf("---- sel %d prim v%d null", sel, !!d.GetPrimarySelectedItem(v)); 
    for (UINT id : {ID_EDIT_PASTE, ID_EDIT_PASTE_LINK, ID_EDIT_PASTE_SPECIAL, ID_OLE_EDIT_LINKS, ID_OLE_EDIT_CONVERT, ID_OLE_EDIT_CHANGE_ICON, ID_OLE_VERB_FIRST, ID_OLE_VERB_FIRST + 3, ID_OLE_VERB_LAST, ID_OLE_VERB_POPUP, ID_FILE_SEND_MAIL}) { printf("\n %x", id); AFX_CMDHANDLERINFO h{}; Try([&] { printf(" has%d", d.OnCmdMsg(id, CN_COMMAND, nullptr, &h)); printf(" pf%d", h.pTarget == &d); Ui u; u.m_nID = id; printf(" via doc %d en%d '%s'", d.OnCmdMsg(id, CN_UPDATE_COMMAND_UI, &u, nullptr), u.en, N(u.t).c_str()); Ui u2; u2.m_nID = id; printf(" via view %d en%d '%s'", v->OnCmdMsg(id, CN_UPDATE_COMMAND_UI, &u2, nullptr), u2.en, N(u2.t).c_str()); }); }
    printf("\n"); f->SetActiveView(v); Step("verb via view", [&] { printf(" =%d\n", v->OnCmdMsg(ID_OLE_VERB_FIRST + 2, CN_COMMAND, nullptr, nullptr)); printf(" =%d\n", d.OnCmdMsg(ID_OLE_VERB_FIRST + 2, CN_COMMAND, nullptr, nullptr)); }); }
  g_sel = nullptr; x->m_lpObject = y->m_lpObject = nullptr; printf("refs %d %d\n", s.r, t.r);
  Step("change icon none", [&] { d.OnEditChangeIcon(); d.OnEditConvert(); });
  reg.~Reg(); Stop(); }
