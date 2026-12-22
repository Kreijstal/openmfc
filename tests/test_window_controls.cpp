// Exercise SDK CWnd subclassing, DDX, gesture storage and descendant dispatch.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcmn.h>
#include <afxcoll.h>
#include <cstdio>
#include <cstdlib>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

namespace {
struct Control : CWnd {
    int subclassed = 0;
    int changes = 0;
    int colors = 0;
    int scrolled = 0;
    void PreSubclassWindow() override {
        CHECK(m_hWnd && CWnd::FromHandlePermanent(m_hWnd) == this);
        ++subclassed;
        CWnd::PreSubclassWindow();
    }
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == WM_DEVMODECHANGE) {
            CHECK(wp == 0 && lp && wcscmp(reinterpret_cast<const wchar_t*>(lp), L"Printer") == 0);
            ++changes;
        }
        if (message == WM_SYSCOLORCHANGE) ++colors;
        return CWnd::WindowProc(message, wp, lp);
    }
    BOOL OnChildNotify(UINT message, WPARAM wp, LPARAM lp, LRESULT* result) override {
        if (message == WM_HSCROLL || message == WM_VSCROLL) {
            ++scrolled;
            return TRUE;
        }
        return CWnd::OnChildNotify(message, wp, lp, result);
    }
};

struct Exchange : CWnd {
    Control child;
    void DoDataExchange(CDataExchange* data) override {
        DDX_Control(data, 532, child);
    }
};

void gestures(CWnd& window) {
    CGestureConfig config;
    CHECK(config.IsZoomEnabled() && !config.IsRotateEnabled());
    CHECK(config.IsPanVerticalEnabled() && !config.IsPanHorizontalEnabled());
    CHECK(config.IsPressAndTapEnabled() && config.IsTwoFingerTapEnabled());
    config.EnablePan(TRUE, GC_PAN_WITH_SINGLE_FINGER_HORIZONTALLY);
    CHECK(!config.IsPanVerticalEnabled() && config.IsPanHorizontalEnabled());
    config.EnableZoom(FALSE);
    CHECK(!config.IsZoomEnabled());
    // Gesture registration is optional on older systems and Wine.
    if (window.GetGestureConfig(&config)) {
        config.EnableRotate(TRUE);
        CHECK(window.SetGestureConfig(&config));
        CGestureConfig saved;
        CHECK(window.GetGestureConfig(&saved));
        CHECK(saved.IsRotateEnabled());
    }
}

void noSite(CWnd& wnd) {
    long value = 0x112233;
    wnd.GetProperty(7, VT_I4, &value);
    CHECK(value == 0x112233);
    wnd.SetProperty(7, VT_I4, 33L);
    wnd.InvokeHelper(7, DISPATCH_METHOD, VT_I4, &value, nullptr);
    CHECK(value == 0x112233);
}

struct StringMap : CMapStringToPtr {
    StringMap() : CMapStringToPtr(2) {}
    void check() {
        CHECK(!m_pHashTable && !m_pBlocks && IsEmpty() && m_nBlockSize == 2);
        InitHashTable(3, FALSE);
        CHECK(!m_pHashTable && GetHashTableSize() == 3);
        wchar_t key[] = L"durable key in a temporary buffer";
        SetAt(key, this);
        const wchar_t* retained = nullptr;
        CHECK(LookupKey(key, retained) && retained != key);
        key[0] = L'D';
        CHECK(*retained == L'd');
        CHECK(!LookupKey(key, retained));
        CHECK(LookupKey(L"durable key in a temporary buffer", retained));
        CHECK(m_pBlocks && m_pFreeList && m_pHashTable && GetCount() == 1);
        for (int i = 1; i <= 5; ++i) {
            wchar_t name[] = {static_cast<wchar_t>(L'a' + i), 0};
            (*this)[name] = reinterpret_cast<void*>(static_cast<UINT_PTR>(i));
        }
        UINT bucket, hash;
        auto* assoc = GetAssocAt(retained, bucket, hash);
        CHECK(assoc && assoc->value == this && assoc->key.GetString() == retained);
        CHECK(assoc->nHashValue == hash && hash % 3 == bucket && GetSize() == 6);
        for (auto pos = GetStartPosition(); pos;) {
            CString name;
            void* value = nullptr;
            GetNextAssoc(pos, name, value);
            CHECK(!name.IsEmpty() && value);
            CHECK(RemoveKey(name) && !RemoveKey(name));
        }
        CHECK(IsEmpty() && !GetStartPosition() && !m_pBlocks && !m_pHashTable);
    }
};

struct OwnerList : CListBox {
    int draws = 0;
    int removed = 0;
    void DrawItem(DRAWITEMSTRUCT* item) override { ++draws; }
    void MeasureItem(MEASUREITEMSTRUCT* item) override { item->itemHeight = 37; }
    int CompareItem(COMPAREITEMSTRUCT* item) override { return item->itemData1 == 8 ? -1 : 1; }
    void DeleteItem(DELETEITEMSTRUCT* item) override { ++removed; }
    int CharToItem(UINT letter, UINT index) override { return int(letter + index); }
    int VKeyToItem(UINT code, UINT index) override { return int(code * 2 + index); }
};

void checkOwnerDraw(CWnd& parent, CWnd& panel) {
    OwnerList box;
    CHECK(box.Create(WS_CHILD | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS, CRect(0, 0, 80, 35), &panel, 455));
    CHECK(parent.GetDescendantWindow(455, TRUE) == &box);
    MEASUREITEMSTRUCT measure{ODT_LISTBOX, 455};
    parent.SendMessage(WM_MEASUREITEM, 455, reinterpret_cast<LPARAM>(&measure));
    CHECK(measure.itemHeight == 37);
    DRAWITEMSTRUCT draw{};
    draw.CtlType = ODT_LISTBOX;
    draw.CtlID = 455;
    draw.hwndItem = box.m_hWnd;
    draw.itemData = 7;
    panel.SendMessage(WM_DRAWITEM, 455, reinterpret_cast<LPARAM>(&draw));
    CHECK(box.draws == 1);
    COMPAREITEMSTRUCT compare{};
    compare.CtlType = ODT_LISTBOX;
    compare.CtlID = 455;
    compare.hwndItem = box.m_hWnd;
    compare.itemData1 = 8;
    CHECK(int(panel.SendMessage(WM_COMPAREITEM, 455, reinterpret_cast<LPARAM>(&compare))) == -1);
    DELETEITEMSTRUCT remove{ODT_LISTBOX, 455, 0, box.m_hWnd};
    panel.SendMessage(WM_DELETEITEM, 455, reinterpret_cast<LPARAM>(&remove));
    CHECK(box.removed == 1);
    auto handle = reinterpret_cast<LPARAM>(box.m_hWnd);
    CHECK(panel.SendMessage(WM_CHARTOITEM, MAKEWPARAM(12, 4), handle) == 16);
    CHECK(panel.SendMessage(WM_VKEYTOITEM, MAKEWPARAM(12, 4), handle) == 28);
    CHECK(box.DestroyWindow());
    CHECK(!parent.GetDescendantWindow(455, TRUE));
}

struct Tip : CToolTipCtrl {
    INT_PTR strings() const { return m_mapString.GetCount(); }
};

void checkHitTest(CWnd& parent) {
    HWND button = ::CreateWindowW(L"BUTTON", L"Press", WS_CHILD | WS_VISIBLE, 220, 0, 80, 40,
                                  parent.m_hWnd, reinterpret_cast<HMENU>(153), nullptr, nullptr);
    HWND label = ::CreateWindowW(L"STATIC", L"Text", WS_CHILD | WS_VISIBLE, 220, 50, 80, 40,
                                 parent.m_hWnd, reinterpret_cast<HMENU>(154), nullptr, nullptr);
    CHECK(button && label);
    CPoint point(240, 15);
    TOOLINFOW info{};
    CHECK(parent.OnToolHitTest(point, nullptr) == 153);
    CHECK(parent.OnToolHitTest(point, &info) == 153 && !info.uId);
    info.cbSize = offsetof(TOOLINFOW, lpReserved);
    info.uFlags = TTF_TRANSPARENT;
    info.rect.left = 84;
    CHECK(parent.OnToolHitTest(point, &info) == 153);
    CHECK(info.hwnd == parent.m_hWnd && info.uId == reinterpret_cast<UINT_PTR>(button));
    CHECK(info.uFlags == (TTF_TRANSPARENT | TTF_IDISHWND) && info.rect.left == 84);
    CHECK(info.lpszText == LPSTR_TEXTCALLBACKW);
    CHECK(parent.OnToolHitTest(CPoint(240, 60), &info) == 154);
    CHECK(info.uFlags & TTF_CENTERTIP);
    CHECK(parent.OnToolHitTest(CPoint(150, 100), &info) == -1);
    CHECK(::DestroyWindow(button) && ::DestroyWindow(label));
}

void checkTips(CWnd& parent, CWnd& child) {
    HWND window;
    {
        Tip tip;
        CHECK(tip.Create(&parent));
        window = tip.m_hWnd;
        CHECK(window && CWnd::FromHandlePermanent(window) == &tip);
        CHECK((tip.GetStyle() & (TTS_ALWAYSTIP | TTS_NOPREFIX)) == 0);
        wchar_t label[] = L"original";
        CHECK(tip.AddTool(&child, label));
        label[0] = L'A';
        CHECK(tip.strings() == 1);
        CToolInfo info{};
        CHECK(tip.GetToolInfo(info, &child));
        CHECK(info.hwnd == parent.m_hWnd && info.uId == reinterpret_cast<UINT_PTR>(child.m_hWnd));
        CHECK((info.uFlags & (TTF_SUBCLASS | TTF_IDISHWND)) == TTF_IDISHWND);
        CHECK(info.lpszText == info.szText && wcscmp(info.szText, L"original") == 0);
        CRect rectangle(10, 10, 80, 40);
        CHECK(tip.AddTool(&parent, L"original", rectangle, 9));
        CHECK(tip.GetToolCount() == 2 && tip.strings() == 1);
        CHECK(tip.GetToolInfo(info, &parent, 9));
        CHECK(info.hwnd == parent.m_hWnd && info.uId == 9 && !(info.uFlags & TTF_IDISHWND));
        CHECK(::EqualRect(&info.rect, rectangle));
        rectangle.OffsetRect(3, 5);
        tip.SetToolRect(&parent, 9, rectangle);
        CHECK(tip.GetToolInfo(info, &parent, 9) && ::EqualRect(&info.rect, rectangle));
        tip.UpdateTipText(L"updated", &child);
        CString text;
        tip.GetText(text, &child);
        CHECK(text == L"updated");
        tip.GetText(text, &parent, 9);
        CHECK(text == L"original");
        tip.DelTool(&child);
        CHECK(tip.GetToolCount() == 1 && !tip.GetToolInfo(info, &child));
        tip.DelTool(&parent, 9);
        CHECK(!tip.GetToolCount());
    }
    CHECK(!::IsWindow(window) && !CWnd::FromHandlePermanent(window));
}

void checkListText(CWnd& parent) {
    CListCtrl list;
    CHECK(list.Create(WS_CHILD | LVS_REPORT, CRect(0, 0, 90, 60), &parent, 700));
    list.InsertColumn(0, L"Name");
    CString text(L'x', 200);   // longer than the first buffer
    CHECK(list.InsertItem(0, text) == 0);
    CHECK(list.GetItemText(0, 0) == text && list.GetItemText(3, 0).IsEmpty());
}
} // namespace

int main() {
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0));
    Exchange frame;
    CHECK(frame.CreateEx(0, L"STATIC", L"Parent", WS_POPUP, CRect(0, 0, 320, 140), nullptr, 0));
    HWND child = ::CreateWindowW(L"STATIC", L"", WS_CHILD, 0, 0, 100, 40,
                                 frame.m_hWnd, reinterpret_cast<HMENU>(532), nullptr, nullptr);
    CHECK(child && frame.UpdateData(FALSE));
    CHECK(frame.child.m_hWnd == child && frame.child.subclassed == 1);
    CHECK(frame.UpdateData(TRUE) && frame.UpdateData(FALSE) && frame.child.subclassed == 1);
    HWND nested = ::CreateWindowW(L"STATIC", L"", WS_CHILD, 0, 0, 10, 10,
                                  child, nullptr, nullptr, nullptr);
    Control zero;
    CHECK(nested && zero.SubclassDlgItem(0, &frame.child));
    CHECK(zero.m_hWnd == nested && zero.subclassed == 1);
    frame.SendMessage(WM_DEVMODECHANGE, 0, reinterpret_cast<LPARAM>(L"Printer"));
    CHECK(frame.child.changes == 1 && zero.changes == 1);
    frame.SendMessage(WM_SYSCOLORCHANGE);
    CHECK(frame.child.colors == 1 && zero.colors == 1);
    frame.SendMessage(WM_HSCROLL, 0, reinterpret_cast<LPARAM>(child));
    frame.SendMessage(WM_VSCROLL, 0, reinterpret_cast<LPARAM>(child));
    CHECK(frame.child.scrolled == 2);
    StringMap().check();
    checkTips(frame, frame.child);
    checkHitTest(frame);
    checkOwnerDraw(frame, frame.child);
    gestures(frame);
    noSite(frame);
    checkListText(frame);
    CHECK(zero.UnsubclassWindow() == nested && !zero.GetSafeHwnd());
    CHECK(!CWnd::FromHandlePermanent(nested));
    CHECK(frame.DestroyWindow());
    std::puts("Window control tests passed");
}
