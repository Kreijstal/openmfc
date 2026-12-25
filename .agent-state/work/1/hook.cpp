#include "mdi.h"
#include <utility>
BOOL answer = FALSE;
template<int N> __int64 Fn(void*, void* a, void* b) { L("hook %d", N); return N == 0 || N == 1 ? 0 : answer; }
template<size_t... I> void** Table(std::index_sequence<I...>) { static void* t[] = {(void*)Fn<I>...}; return t; }
struct Hook { void** v; char data[512]; };
struct Item : COleClientItem { Item(COleDocument* d) : COleClientItem(d) {} using COleClientItem::m_nItemState; using COleClientItem::m_hWndServer; using COleClientItem::m_pInPlaceFrame; };
struct Doc : COleDocument { COleClientItem* item = nullptr; COleClientItem* GetInPlaceActiveItem(CWnd* w) override { return item; } };
struct View : CView { void OnDraw(CDC*) override {} void PostNcDestroy() override {} using CView::m_pDocument; };
struct F : Frame { using CFrameWnd::m_pNotifyHook; };
int main() { Start(); F f; app.m_pMainWnd = &f; f.logMessages = false; g_log = false; f.LoadFrame(IDR); f.ShowWindow(SW_SHOW); Child c; c.Open(f, L"c"); View v; Doc d; d.m_bAutoDelete = FALSE; Item it(&d); CRect q(0, 0, 9, 9); v.Create(nullptr, L"v", WS_CHILD, q, &c, 55); v.m_pDocument = &d; c.SetActiveView(&v, FALSE); Pump(); g_log = true;
 Hook h{Table(std::make_index_sequence<40>())}; memset(h.data, 0, sizeof h.data);
 for (int mode = 0; mode < 6; ++mode) for (int a = 0; a < 2; ++a) { answer = a; L("== mode %d answer %d", mode, a); if (mode == 1) f.m_pNotifyHook = (COleFrameHook*)&h; if (mode == 2) { d.item = &it; it.m_pInPlaceFrame = (COleFrameHook*)&h; } if (mode >= 4) { d.item = &it; it.m_pInPlaceFrame = (COleFrameHook*)&h; f.m_pNotifyHook = (COleFrameHook*)&h; } if (mode == 3 || mode == 5) { it.m_nItemState = COleClientItem::activeUIState; it.m_hWndServer = v.m_hWnd; }
  L("recalc"); f.RecalcLayout(); L("recalc 0"); f.RecalcLayout(FALSE); L("active"); f.ActiveItemRecalcLayout(); L("adjust"); f.AdjustDockingLayout(nullptr); f.m_pNotifyHook = nullptr; it.m_pInPlaceFrame = nullptr; it.m_nItemState = COleClientItem::emptyState; it.m_hWndServer = 0; d.item = nullptr; }
 g_log = false; Done(); }
