#include "ob.h"
#include "reg.h"
App app;
struct Btn : CMFCOutlookBarPaneButton { DECLARE_SERIAL(Btn) int n; Btn(int i = -7) : n(i) {} ~Btn() { if (n >= 0) P(" ~button %d\n", n); } void Serialize(CArchive& a) override { P(" button serialize %s\n", a.IsStoring() ? "store" : "load"); CMFCOutlookBarPaneButton::Serialize(a); } };
IMPLEMENT_SERIAL(Btn, CMFCOutlookBarPaneButton, 1)
struct MyAdapter : CMFCOutlookBarPaneAdapter { DECLARE_DYNCREATE(MyAdapter)
    BOOL LoadState(LPCTSTR p, int i, UINT u) override { P(" adapter load '%S' %d %x\n", p ? p : L"(null)", i, u); return CMFCOutlookBarPaneAdapter::LoadState(p, i, u); }
    BOOL SaveState(LPCTSTR p, int i, UINT u) override { P(" adapter save '%S' %d %x\n", p ? p : L"(null)", i, u); return CMFCOutlookBarPaneAdapter::SaveState(p, i, u); } };
IMPLEMENT_DYNCREATE(MyAdapter, CMFCOutlookBarPaneAdapter)
struct Pg : CMFCOutlookBarPane { using CMFCToolBar::InsertButton; };
static Frame* fr;
static Bar* Make(int m, UINT id = 900) { Bar* b = new Bar; b->SetMode2003(m); b->Create(L"S", fr, CRect(0, 0, 200, 400), id, WS_CHILD | WS_VISIBLE | CBRS_LEFT); b->m_pTabWnd->SetDockingBarWrapperRTC(RUNTIME_CLASS(MyAdapter)); return b; }
static void Pages(Bar* b) { P(" list"); for (POSITION p = b->m_lstCustomPages.GetHeadPosition(); p;) { auto* w = (CMFCOutlookBarPane*)b->m_lstCustomPages.GetNext(p); CString s; w->GetWindowText(s); P(" %x('%S' n=%d s=%lx cbs=%lx en=%lx txt=%d own=%d)", w->GetDlgCtrlID(), (LPCWSTR)s, w->GetCount(), w->GetStyle(), w->GetControlBarStyle(), w->GetEnabledAlignment(), w->AreTextLabels(), w->GetOwner() == b->GetOwner() ? 1 : w->GetOwner() == b ? 2 : 0); } P("\n"); }
static void Kill(Bar* b) { b->DestroyWindow(); delete b; }
static void Raw(const void* d, UINT n, UINT id = 900) { ClearReg(); CSettingsStoreSP s; CSettingsStore& r = s.Create(FALSE, FALSE); CString k; k.Format(L"%s\\p\\MFCOutlookBars\\MFCOutlookBar-%u", Root, id); r.CreateKey(k); r.Write(L"MFCOutlookCustomPages", (LPBYTE)d, n); }
static void Start() { Init(); ClearReg(); free((void*)app.m_pszProfileName); app.m_pszProfileName = _wcsdup(L"p"); static Frame f; fr = &f; f.Create(nullptr, L"f", WS_POPUP | WS_VISIBLE, CRect(0, 0, 600, 500)); f.EnableDocking(CBRS_ALIGN_ANY); }
