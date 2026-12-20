// SDK-level view tests with in-memory GDI surfaces and a private owner window.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxcview.h>
#include <afxdlgs.h>
#include <afxole.h>
#include <afxtabview.h>
#include <cstdio>

namespace {
CWinApp app;
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

struct Document final : CDocument {
    Document() { m_bAutoDelete = FALSE; }
};

struct Frame final : CFrameWnd {
    void PostNcDestroy() override {}
};

struct View final : CView {
    int draws = 0, updates = 0, activations = 0;
    LRESULT activateResult = MA_ACTIVATE;
    using CView::PreCreateWindow;
    void PostNcDestroy() override {}
    void OnDraw(CDC* dc) override { CHECK(dc && dc->GetSafeHdc()); ++draws; }
    void OnInitialUpdate() override { ++updates; }
    void OnActivateView(BOOL active, CView* next, CView*) override {
        if (active && next == this) ++activations;
    }
    LRESULT DefWindowProc(UINT msg, WPARAM w, LPARAM l) override {
        if (msg == WM_MOUSEACTIVATE) return activateResult;
        return CView::DefWindowProc(msg, w, l);
    }
};

struct ScrollView final : CScrollView {
    void PostNcDestroy() override {}
    void OnDraw(CDC*) override {}
    bool HasAnchor() const { return m_pAnchorWindow != nullptr; }
};

struct TabView final : CTabView {
    CView* active = nullptr;
    int changes = 0;
    void PostNcDestroy() override {}
    void OnActivateView(CView* view) override {
        active = view;
        ++changes;
    }
};

void CheckTabs() {
    CRuntimeClass* type = RUNTIME_CLASS(CTabView);
    CObject* object = type->CreateObject();
    CHECK(object && object->IsKindOf(type) && object->IsKindOf(RUNTIME_CLASS(CView)));
    delete object;

    Frame frame;
    HWND hwnd = ::CreateWindowW(L"STATIC", L"", WS_POPUP, 0, 0, 240, 160, nullptr, nullptr, nullptr, nullptr);
    CHECK(hwnd && frame.Attach(hwnd));
    Document doc;
    CCreateContext context{};
    context.m_pCurrentDoc = &doc;
    {
        TabView tabs;
        CHECK(tabs.Create(nullptr, nullptr, WS_CHILD | WS_VISIBLE, CRect(0, 0, 220, 140), &frame, 17, &context));
        HWND control = tabs.GetTabControl().GetSafeHwnd();
        CHECK(control && ::GetParent(control) == tabs.GetSafeHwnd());
        CHECK(tabs.AddView(RUNTIME_CLASS(CEditView), L"Edit", -1, &context) == 0);
        CHECK(tabs.AddView(RUNTIME_CLASS(CListView), L"List") == 1);
        CView* first = tabs.GetActiveView();
        CHECK(first && first->IsKindOf(RUNTIME_CLASS(CEditView)));
        CHECK(first && first->GetDocument() == &doc && tabs.FindTab(first->GetSafeHwnd()) == 0);
        CHECK(tabs.changes == 0);
        tabs.OnInitialUpdate();
        CHECK(tabs.changes == 1 && tabs.active == first && frame.GetActiveView() == first);
        CHECK(tabs.SetActiveView(1));
        CView* second = tabs.GetActiveView();
        CHECK(second && second->IsKindOf(RUNTIME_CLASS(CListView)));
        CHECK(second && second->GetDocument() == &doc && tabs.FindTab(second->GetSafeHwnd()) == 1);
        CHECK(tabs.changes == 2 && tabs.active == second && frame.GetActiveView() == second);
        CHECK(tabs.FindTab(control) == -1);
        HWND removed = first ? first->GetSafeHwnd() : nullptr;
        CHECK(tabs.RemoveView(0));
        CHECK(::IsWindow(removed));
        if (::IsWindow(removed)) ::DestroyWindow(removed);
        CHECK(second && tabs.FindTab(second->GetSafeHwnd()) == 0);
        CHECK(tabs.DestroyWindow());
    }
    CHECK(!doc.GetFirstViewPosition());
    frame.Detach();
    ::DestroyWindow(hwnd);
}

void CheckView() {
    Frame frame;
    HWND hwnd = ::CreateWindowW(L"STATIC", L"", WS_POPUP, 0, 0, 240, 160, nullptr, nullptr, nullptr, nullptr);
    CHECK(hwnd && frame.Attach(hwnd));
    Document doc;
    {
        View view;
        CREATESTRUCT cs{};
        cs.style = WS_CHILD | WS_BORDER;
        CHECK(view.PreCreateWindow(cs));
        CHECK(cs.lpszClass && !lstrcmpW(cs.lpszClass, L"AfxFrameOrView140u"));
        CHECK(cs.style == WS_CHILD && (cs.dwExStyle & WS_EX_CLIENTEDGE));
        CCreateContext context{};
        context.m_pCurrentDoc = &doc;
        CRect bounds(0, 0, 140, 110);
        CHECK(view.Create(nullptr, nullptr, WS_CHILD | WS_BORDER, bounds, &frame, 217, &context));
        CHECK(view.GetDocument() == &doc);
        CHECK(!view.IsSelected(&doc));
        CHECK(view.OnDragScroll(0, CPoint(0, 0)) == DROPEFFECT_SCROLL);
        CHECK(view.OnDropEx(nullptr, 0, 0, CPoint()) == DWORD(-1));
        view.SendMessage(0x364); // WM_INITIALUPDATE
        CHECK(view.updates == 1);
        CClientDC dc(&view);
        view.SendMessage(WM_PRINTCLIENT, WPARAM(dc.GetSafeHdc()), PRF_CLIENT);
        CHECK(view.draws == 1);
        auto activate = [&]() {
            return view.SendMessage(WM_MOUSEACTIVATE, WPARAM(hwnd), MAKELPARAM(HTCLIENT, WM_LBUTTONDOWN));
        };
        view.activateResult = MA_NOACTIVATEANDEAT;
        CHECK(activate() == MA_NOACTIVATEANDEAT);
        CHECK(frame.GetActiveView() == nullptr && !view.activations);
        view.activateResult = MA_ACTIVATE;
        CHECK(activate() == MA_ACTIVATE);
        CHECK(frame.GetActiveView() == &view && view.activations == 1);
        CHECK(activate() == MA_ACTIVATE && view.activations == 2);
        CHECK(view.DestroyWindow());
        CHECK(frame.GetActiveView() == nullptr && view.GetDocument() == &doc);
    }
    CHECK(doc.GetFirstViewPosition() == nullptr);
    {
        ScrollView scroll;
        CHECK(scroll.Create(nullptr, nullptr, WS_CHILD, CRect(0, 0, 140, 110), &frame, 218));
        scroll.SetScrollSizes(MM_TEXT, CSize(500, 300));
        scroll.SendMessage(WM_VSCROLL, MAKEWPARAM(SB_LINEDOWN, 0));
        CHECK(scroll.GetScrollPosition().y > 0);
        CHECK(scroll.SendMessage(WM_MBUTTONDOWN, MK_CONTROL, MAKELPARAM(40, 40)) == 0);
        CHECK(!scroll.HasAnchor());
        if (GetSystemMetrics(SM_MOUSEWHEELPRESENT)) {
            CHECK(scroll.SendMessage(WM_MBUTTONDOWN, 0, MAKELPARAM(40, 40)) == 1);
            CHECK(scroll.HasAnchor() && ::GetCapture());
            CHECK(scroll.SendMessage(WM_MBUTTONDOWN, 0, MAKELPARAM(40, 40)) == 1);
            CHECK(!scroll.HasAnchor() && !::GetCapture());
        }
        CHECK(scroll.DestroyWindow());
    }
    frame.Detach();
    ::DestroyWindow(hwnd);
}

struct EditView final : CEditView {
    using CEditView::OnBeginPrinting;
    using CEditView::OnEndPrinting;
    using CEditView::OnPreparePrinting;
    using CEditView::OnPrint;
    using CEditView::OnReplaceSel;
    using CEditView::OnReplaceAll;
    using CEditView::m_nTabStops;
    using CEditView::m_aPageStart;
    int missing = 0;
    void OnTextNotFound(LPCWSTR) override { ++missing; }
    void PostNcDestroy() override {}
};

struct ListView final : CListView {
    int draws = 0;
    using CListView::OnChildNotify;
    void DrawItem(DRAWITEMSTRUCT* item) override { CHECK(item->itemID == 7); ++draws; }
    void PostNcDestroy() override {}
};

struct TreeView final : CTreeView {
    void PostNcDestroy() override {}
};

void CheckControls(CWnd& owner) {
    CRect rect(0, 0, 120, 80);
    ListView list;
    TreeView tree;
    CHECK(list.IsKindOf(RUNTIME_CLASS(CCtrlView)) && tree.IsKindOf(RUNTIME_CLASS(CCtrlView)));
    CHECK(list.Create(nullptr, nullptr, WS_CHILD, rect, &owner, 64));
    CHECK(tree.Create(nullptr, nullptr, WS_CHILD, rect, &owner, 65));
    CHECK(&list.GetListCtrl() == reinterpret_cast<CListCtrl*>(&list));
    CHECK(&tree.GetTreeCtrl() == reinterpret_cast<CTreeCtrl*>(&tree));
    DRAWITEMSTRUCT item{};
    item.itemID = 7;
    LRESULT result{};
    CHECK(list.OnChildNotify(WM_DRAWITEM, 0, LPARAM(&item), &result));
    CHECK(list.draws == 1);
    CHECK(list.DestroyWindow() && tree.DestroyWindow());

    Document doc;
    EditView edit;
    CHECK(edit.IsKindOf(RUNTIME_CLASS(CCtrlView)));
    CHECK(edit.m_nTabStops == 32 && !edit.m_aPageStart.GetSize());
    CCreateContext context{};
    context.m_pCurrentDoc = &doc;
    CHECK(edit.Create(nullptr, nullptr, WS_CHILD | WS_VISIBLE | WS_BORDER, rect, &owner, 66, &context));
    HWND hwnd = edit.GetSafeHwnd();
    CHECK(edit.GetDocument() == &doc);
    CHECK((edit.GetStyle() & ES_MULTILINE) && edit.GetExStyle() & WS_EX_CLIENTEDGE);
    CHECK(edit.SendMessage(EM_GETLIMITTEXT) == 0xfffff);
    CHECK(edit.SendMessage(WM_GETFONT));
    edit.SetTabStops(16);
    CHECK(edit.m_nTabStops == 16);
    ::SetWindowTextW(hwnd, L"alpha beta Alpha");
    CHECK(edit.GetBufferLength() == 16);
    auto text = edit.LockBuffer();
    CHECK(text && !lstrcmpW(text, L"alpha beta Alpha"));
    edit.UnlockBuffer();
    CHECK(edit.FindText(L"alpha", TRUE, TRUE));
    CHECK(!edit.FindText(L"alpha", TRUE, TRUE));
    CHECK(edit.FindText(L"alpha", TRUE, FALSE));
    CString selected;
    edit.GetSelectedText(selected);
    CHECK(!lstrcmpW(selected, L"Alpha"));
    CHECK(edit.FindText(L"alpha", FALSE, TRUE));
    edit.OnReplaceSel(L"alpha", TRUE, TRUE, L"red");
    CHECK(edit.GetBufferLength() == 14);
    edit.OnReplaceAll(L"a", L"z", FALSE);
    text = edit.LockBuffer();
    CHECK(text && !lstrcmpW(text, L"red betz zlphz"));
    edit.UnlockBuffer();
    edit.SendMessage(WM_COMMAND, 0xe12a); // ID_EDIT_SELECT_ALL
    edit.GetSelectedText(selected);
    CHECK(selected.GetLength() == 14);

    CMemFile file;
    {
        CArchive archive(&file, CArchive::store);
        edit.Serialize(archive);
        archive.Close();
    }
    CHECK(file.GetLength() == 4 + 2 * 14);
    edit.DeleteContents();
    CHECK(edit.GetBufferLength() == 0);
    file.SeekToBegin();
    {
        CArchive archive(&file, CArchive::load);
        edit.Serialize(archive);
        archive.Close();
    }
    CHECK(edit.GetBufferLength() == 14);

    ::SetWindowTextW(hwnd, L"one\r\ntwo\r\nthree");
    CPrintInfo info;
    info.m_bPreview = TRUE;
    info.m_pPD->m_pd.hDC = ::CreateCompatibleDC(nullptr);
    info.SetMinPage(4);
    info.SetMaxPage(2);
    CHECK(edit.OnPreparePrinting(&info));
    CHECK(info.GetFromPage() == 4 && info.GetToPage() == 4);
    CDC dc;
    CHECK(dc.CreateCompatibleDC(nullptr));
    CBitmap bitmap;
    CHECK(bitmap.CreateBitmap(256, 96, 1, 32, nullptr));
    auto previous = dc.SelectObject(&bitmap);
    CFont font;
    CHECK(font.CreateStockObject(SYSTEM_FONT));
    edit.SetPrinterFont(&font);
    CHECK(edit.GetPrinterFont() && edit.GetPrinterFont()->GetSafeHandle() == font.GetSafeHandle());
    edit.OnBeginPrinting(&dc, &info);
    CHECK(edit.m_aPageStart.GetSize() == 1 && edit.m_aPageStart[0] == 0);
    TEXTMETRICW tm{};
    ::GetTextMetricsW(dc.GetSafeHdc(), &tm);
    info.m_nCurPage = 1;
    info.m_rectDraw = CRect(0, 0, 200, tm.tmHeight + tm.tmExternalLeading);
    edit.OnPrint(&dc, &info);
    CHECK(edit.m_aPageStart.GetSize() == 2 && edit.m_aPageStart[1] == 5);
    edit.OnEndPrinting(&dc, &info);
    CHECK(!edit.m_aPageStart.GetSize());
    edit.SetPrinterFont(nullptr);
    dc.SelectObject(previous);
    CHECK(edit.DestroyWindow());
}

struct Tracker : CRectTracker {
    Tracker(const RECT& bounds, UINT style) : CRectTracker(&bounds, style) {}
    using CRectTracker::GetHandleRect;
    using CRectTracker::GetHandleSize;
    using CRectTracker::GetModifyPointers;
    using CRectTracker::HitTestHandles;
    using CRectTracker::m_bAllowInvert;
    using CRectTracker::m_bErase;
    using CRectTracker::m_bFinalErase;
    using CRectTracker::m_rectLast;
    using CRectTracker::m_sizeLast;

    UINT allowed = 0xff;
    int changes = 0, draws = 0, erases = 0;
    UINT GetHandleMask() const override {
        return allowed & CRectTracker::GetHandleMask();
    }
    void OnChangedRect(const CRect&) override { ++changes; }
    void DrawTrackerRect(LPCRECT bounds, CWnd* clip, CDC* dc, CWnd* owner) override {
        if (m_bErase) ++erases;
        else ++draws;
        CRectTracker::DrawTrackerRect(bounds, clip, dc, owner);
    }
};

void CheckGeometry() {
    Tracker t(CRect(10, 10, 40, 30), Tracker::resizeOutside | Tracker::solidLine);
    CHECK(t.m_nHandleSize == int(GetProfileIntW(L"windows", L"oleinplaceborderwidth", 4)));
    CHECK(t.m_sizeMin.cx == 2 * t.m_nHandleSize && t.m_sizeMin.cy == t.m_sizeMin.cx);
    t.m_nHandleSize = 4;
    t.m_sizeMin = CSize(8, 8);
    CRect r;
    t.GetTrueRect(r);
    CHECK(r == CRect(6, 6, 44, 34));
    CHECK(t.GetHandleMask() == 0xff);
    t.GetHandleRect(Tracker::hitTop, &r);
    CHECK(r == CRect(23, 6, 27, 10));
    t.GetHandleRect(Tracker::hitBottomRight, &r);
    CHECK(r == CRect(40, 30, 44, 34));
    CHECK(t.HitTest(CPoint(41, 32)) == Tracker::hitBottomRight);
    CHECK(t.HitTest(CPoint(14, 7)) == Tracker::hitNothing);
    t.allowed = 0;
    CHECK(t.HitTest(CPoint(41, 32)) == Tracker::hitNothing);
    t.m_nStyle |= Tracker::hatchedBorder;
    CHECK(t.HitTest(CPoint(41, 32)) == Tracker::hitMiddle);
    t.allowed = 0xff;
    t.m_rect = CRect(40, 30, 10, 10);
    t.GetHandleRect(Tracker::hitBottomRight, &r);
    CHECK(r == CRect(6, 6, 10, 10));
    CHECK(t.HitTest(CPoint(7, 7)) == Tracker::hitBottomRight);
    CHECK(t.NormalizeHit(Tracker::hitLeft) == Tracker::hitRight);
    int* x = nullptr;
    int* y = nullptr;
    int ax = 0, ay = 0;
    t.GetModifyPointers(Tracker::hitTop, &x, &y, &ax, &ay);
    CHECK(!x && y && *y == 30 && ax == 55 && ay == 30);
    t.GetModifyPointers(Tracker::hitMiddle, &x, &y, &ax, &ay);
    CHECK(x && y && *x == 40 && *y == 30);
    t.m_nStyle = Tracker::resizeInside;
    t.m_rect = CRect(10, 10, 7, 9);
    CHECK(t.GetHandleMask() == 0x0f && t.GetHandleSize() == 0);
    t.m_bAllowInvert = TRUE;
    t.AdjustRect(Tracker::hitBottomRight, &t.m_rect);
    CHECK(t.m_rect == CRect(10, 10, 2, 2));
    t.m_bAllowInvert = FALSE;
    t.AdjustRect(Tracker::hitBottomRight, &t.m_rect);
    CHECK(t.m_rect == CRect(10, 10, 18, 18));
}

void CheckPixels() {
    CDC dc;
    CHECK(dc.CreateCompatibleDC(nullptr));
    CBitmap bitmap;
    CHECK(bitmap.CreateBitmap(64, 64, 1, 32, nullptr));
    auto previous = dc.SelectObject(&bitmap);
    dc.FillSolidRect(0, 0, 64, 64, RGB(255, 255, 255));
    const COLORREF white = RGB(255, 255, 255), black = RGB(0, 0, 0);
    CRect a(4, 4, 31, 31), b(9, 4, 40, 31);
    CBrush brush(white);
    dc.DrawDragRect(&a, SIZE{2, 2}, nullptr, SIZE{}, &brush);
    CHECK(dc.GetPixel(4, 4) == black && dc.GetPixel(6, 6) == white);
    dc.DrawDragRect(&b, SIZE{2, 2}, &a, SIZE{2, 2}, &brush);
    CHECK(dc.GetPixel(4, 4) == white && dc.GetPixel(15, 4) == black && dc.GetPixel(39, 4) == black);
    dc.DrawDragRect(&b, SIZE{}, &b, SIZE{2, 2}, &brush);
    CHECK(dc.GetPixel(15, 4) == white && dc.GetPixel(39, 4) == white);
    Tracker t(a, Tracker::solidLine);
    t.Draw(&dc);
    CHECK(dc.GetPixel(3, 5) == black && dc.GetPixel(4, 4) == white);
    t.m_nStyle = Tracker::resizeInside;
    t.Draw(&dc);
    CHECK(dc.GetPixel(4, 4) == black);
    t.m_nStyle = Tracker::hatchedBorder;
    t.m_nHandleSize = 4;
    t.m_bErase = t.m_bFinalErase = FALSE;
    t.DrawTrackerRect(&b, nullptr, &dc, nullptr);
    CHECK(t.m_sizeLast == CSize(3, 3) && t.m_rectLast == CRect(6, 1, 43, 34));
    CHECK(dc.GetPixel(38, 1) != dc.GetPixel(39, 1));
    t.m_bErase = t.m_bFinalErase = TRUE;
    t.DrawTrackerRect(&b, nullptr, &dc, nullptr);
    CHECK(t.m_sizeLast == CSize(0, 0) && dc.GetPixel(38, 1) == white && dc.GetPixel(39, 1) == white);
    dc.SelectObject(previous);
}

void CheckTracking(CWnd& owner) {
    Tracker t(CRect(10, 10, 40, 30), Tracker::resizeInside);
    HWND hwnd = owner.GetSafeHwnd();
    ::PostMessageW(hwnd, WM_MOUSEMOVE, MK_LBUTTON, MAKELPARAM(25, 16));
    ::PostMessageW(hwnd, WM_LBUTTONUP, 0, MAKELPARAM(28, 17));
    CHECK(t.Track(&owner, CPoint(20, 15)));
    CHECK(t.m_rect == CRect(18, 12, 48, 32));
    CHECK(t.changes == 2 && t.draws == 1 && t.erases == 1);
    CHECK(!::GetCapture());
    ::PostMessageW(hwnd, WM_MOUSEMOVE, MK_LBUTTON, MAKELPARAM(50, 50));
    ::PostMessageW(hwnd, WM_KEYDOWN, VK_ESCAPE, 0);
    CHECK(!t.Track(&owner, CPoint(19, 13), TRUE, &owner));
    CHECK(t.m_rect == CRect(18, 12, 48, 32) && !::GetCapture());
    ::PostMessageW(hwnd, WM_MOUSEMOVE, MK_LBUTTON, MAKELPARAM(12, 14));
    ::PostMessageW(hwnd, WM_LBUTTONUP, 0, MAKELPARAM(12, 14));
    CHECK(t.TrackRubberBand(&owner, CPoint(30, 30), TRUE));
    CHECK(t.m_rect == CRect(30, 30, 12, 14) && !::GetCapture());
    ::SetCapture(hwnd);
    CHECK(!t.Track(&owner, CPoint(19, 23)));
    CHECK(::GetCapture() == hwnd);
    ::ReleaseCapture();
}
}

int main() {
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0)) return 2;
    CheckView();
    CheckTabs();
    CheckGeometry();
    CheckPixels();
    CWnd owner;
    HWND hwnd = ::CreateWindowW(L"STATIC", L"", WS_POPUP, 0, 0, 100, 100, nullptr, nullptr, nullptr, nullptr);
    CHECK(hwnd && owner.Attach(hwnd));
    CheckTracking(owner);
    CheckControls(owner);
    owner.Detach();
    ::DestroyWindow(hwnd);
    if (!failures) std::puts("View and tracker checks passed");
    return failures ? 1 : 0;
}
