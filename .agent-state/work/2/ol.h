#pragma once
#include "oi.h"
const CLSID kDoc = {0x7a6d1c31, 0x4d10, 0x4b0c, {0x9a, 0x11, 0x61, 0x22, 0x5b, 0x0c, 0x3d, 0x57}}, kDoc2 = {0x7a6d1c31, 0x4d10, 0x4b0c, {0x9a, 0x11, 0x61, 0x22, 0x5b, 0x0c, 0x3d, 0x58}};
struct LDoc : DocT<COleLinkingDoc> { DECLARE_DYNCREATE(LDoc)
  using COleLinkingDoc::m_bDeferErrors; using COleLinkingDoc::m_pLastException; using COleLinkingDoc::m_dwRegister; using COleLinkingDoc::m_lpMonikerROT; using COleLinkingDoc::m_strMoniker; using COleLinkingDoc::m_bVisibleLock; using COleLinkingDoc::LockExternal; using COleLinkingDoc::UpdateVisibleLock;
  COleClientItem* Find(LPCTSTR n) { return COleLinkingDoc::OnFindEmbeddedItem(n); } COleServerItem* Link(LPCTSTR n) { return COleLinkingDoc::OnGetLinkedItem(n); }
  void Views(BOOL b) { COleLinkingDoc::OnShowViews(b); }
  COleServerItem* linked = nullptr; COleClientItem* found = nullptr; int findBase = 1;
  BOOL RegisterIfServerAttached(LPCTSTR p, BOOL b) override { L("  RegisterIfServerAttached(%s,%d)\n", P(p).c_str(), b); return COleLinkingDoc::RegisterIfServerAttached(p, b); }
  COleServerItem* OnGetLinkedItem(LPCTSTR n) override { L("  OnGetLinkedItem(%s)\n", N(n).c_str()); return linked ? linked : COleLinkingDoc::OnGetLinkedItem(n); }
  COleClientItem* OnFindEmbeddedItem(LPCTSTR n) override { L("  OnFindEmbeddedItem(%s)\n", N(n).c_str()); return found ? found : COleLinkingDoc::OnFindEmbeddedItem(n); }
  LPOLEITEMCONTAINER GetContainer() override { L("  GetContainer\n"); return COleLinkingDoc::GetContainer(); }
  bool InRot(LPCWSTR p = nullptr) { CComPtr<IRunningObjectTable> t; GetRunningObjectTable(0, &t); CComPtr<IMoniker> m; if (p) CreateFileMoniker(p, &m); else m = m_lpMonikerROT; return m && t->IsRunning(m) == S_OK; }
  void LS(const char* w = "") { printf("  <%s> fac%d defer%d last%d reg%d mon%d str'%s' lock%d ref%d rot%d\n", w, !!m_pFactory, m_bDeferErrors, !!m_pLastException, !!m_dwRegister, !!m_lpMonikerROT, P(m_strMoniker).c_str(), m_bVisibleLock, m_dwRef, InRot()); }
};
IMPLEMENT_DYNCREATE(LDoc, COleLinkingDoc)
struct LT : CMultiDocTemplate { LT(COleObjectFactory* f = nullptr) : CMultiDocTemplate(0, RUNTIME_CLASS(LDoc), RUNTIME_CLASS(CFrameWnd), RUNTIME_CLASS(CView)) { m_pAttachedFactory = f; } void LoadTemplate() override {} using CMultiDocTemplate::m_pAttachedFactory; };
inline LDoc& Make(LT& t) { auto* d = (LDoc*)t.CreateNewDocument(); d->m_bAutoDelete = FALSE; return *d; }
