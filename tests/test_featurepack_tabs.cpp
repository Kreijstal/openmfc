// Use the SDK declarations, including the normally protected accessibility
// callbacks, to check both the exported methods and inline tab record access.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <oleacc.h>
#include <cstdio>
#include <cstdlib>
#include <cwchar>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

namespace {
class TabProbe : public CMFCTabCtrl {
public:
    using CMFCBaseTabCtrl::FindTabInfo;
    using CMFCBaseTabCtrl::m_arTabs;
    void checkName(long index, const wchar_t* expected);
    void checkAccessibility();
};

VARIANT child(long index) {
    VARIANT value{};
    value.vt = VT_I4;
    value.lVal = index;
    return value;
}

void TabProbe::checkName(long index, const wchar_t* expected) {
    auto& tabs = *this;
    BSTR text = nullptr;
    HRESULT result = tabs.CMFCBaseTabCtrl::get_accName(child(index), &text);
    if (expected) CHECK(result == S_OK && text && !std::wcscmp(text, expected));
    else CHECK(result == S_FALSE && !text);
    ::SysFreeString(text);
}

void TabProbe::checkAccessibility() {
    auto& tabs = *this;
    long count = 0;
    CHECK(tabs.CMFCBaseTabCtrl::get_accChildCount(&count) == S_OK && count == 3);
    checkName(CHILDID_SELF, L"Tabs");
    checkName(2, L"Two");
    checkName(4, nullptr);
    VARIANT result{};
    CHECK(tabs.CMFCBaseTabCtrl::get_accRole(child(0), &result) == S_OK && result.lVal == ROLE_SYSTEM_PAGETABLIST);
    CHECK(tabs.CMFCBaseTabCtrl::get_accRole(child(2), &result) == S_OK && result.lVal == ROLE_SYSTEM_PAGETAB);
    CHECK(tabs.CMFCBaseTabCtrl::get_accState(child(1), &result) == S_OK && result.lVal == STATE_SYSTEM_SELECTED);
    CHECK(tabs.CMFCBaseTabCtrl::accNavigate(NAVDIR_NEXT, child(1), &result) == S_OK && result.lVal == 2);
    CHECK(tabs.CMFCBaseTabCtrl::accNavigate(NAVDIR_LASTCHILD, child(0), &result) == S_OK && result.lVal == 3);
    long x = 0, y = 0, width = 0, height = 0;
    CHECK(tabs.CMFCBaseTabCtrl::accLocation(&x, &y, &width, &height, child(2)) == S_OK);
    CHECK(width > 0 && height > 0);
    CHECK(tabs.CMFCBaseTabCtrl::accHitTest(x + width / 2, y + height / 2, &result) == S_OK);
    CHECK(result.vt == VT_I4 && result.lVal == 2);
    BSTR text = nullptr;
    CHECK(tabs.CMFCBaseTabCtrl::get_accDefaultAction(child(1), &text) == S_OK && text && *text);
    ::SysFreeString(text);
    CHECK(tabs.CMFCBaseTabCtrl::accDoDefaultAction(child(1)) == S_OK);
    CHECK(tabs.CMFCBaseTabCtrl::GetActiveTab() == 1);
    CHECK(tabs.CMFCTabCtrl::SetActiveTab(2));
    CHECK(tabs.CMFCBaseTabCtrl::ShowTab(1, FALSE));
    CHECK(tabs.CMFCBaseTabCtrl::get_accChildCount(&count) == S_OK && count == 2);
    checkName(2, nullptr);
    checkName(3, L"Th&ree");
    text = nullptr;
    CHECK(tabs.CMFCBaseTabCtrl::get_accValue(child(0), &text) == S_OK && text && !std::wcscmp(text, L"Th&ree"));
    ::SysFreeString(text);
}
}

int main() {
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0));
    CWnd parent;
    CRect rect(0, 0, 380, 240);
    CHECK(parent.CreateEx(0, L"STATIC", L"", WS_POPUP | WS_VISIBLE, rect, nullptr, 0));
    TabProbe tabs;
    CHECK(tabs.IsAutoDestroyWindow() && tabs.IsTabSwapEnabled());
    CHECK(tabs.Create(CMFCTabCtrl::STYLE_3D, rect, &parent, 20, CMFCBaseTabCtrl::LOCATION_TOP));
    CHECK(::SetWindowTextW(tabs.GetSafeHwnd(), L"Tabs"));
    CStatic a, b, c;
    CHECK(a.Create(L"A", WS_CHILD, rect, &tabs, 51));
    CHECK(b.Create(L"B", WS_CHILD, rect, &tabs, 52));
    CHECK(c.Create(L"C", WS_CHILD, rect, &tabs, 53));
    tabs.CMFCBaseTabCtrl::AddTab(&a, L"One");
    tabs.CMFCBaseTabCtrl::AddTab(&b, L"Two");
    tabs.CMFCBaseTabCtrl::AddTab(&c, L"Th&ree");
    tabs.CMFCTabCtrl::RecalcLayout();
    CMFCTabInfo* info = nullptr;
    CHECK(tabs.FindTabInfo(52, &info) == 1 && info && tabs.m_arTabs.GetAt(1) == info);
    CHECK(tabs.CMFCBaseTabCtrl::IsTabVisible(1) && tabs.GetTabID(1) > 0);
    CHECK(tabs.CMFCBaseTabCtrl::GetTabWnd(1) == &b);
    CHECK(!info->GetRect().IsRectEmpty() && tabs.CMFCBaseTabCtrl::GetTabByID(tabs.GetTabID(1)) == 1);
    tabs.SetDrawNoPrefix(TRUE, FALSE);
    CHECK(tabs.IsDrawNoPrefix());
    const CSize size = tabs.CMFCBaseTabCtrl::GetMaxWindowSize();
    CHECK(size.cx > 0 && size.cy > 0);
    tabs.checkAccessibility();
    CHECK(tabs.m_arTabs.GetAt(1) == info && !tabs.CMFCBaseTabCtrl::IsTabVisible(1));
    tabs.AutoDestroyWindow(FALSE);
    tabs.CMFCBaseTabCtrl::RemoveAllTabs();
    CHECK(::IsWindow(a.GetSafeHwnd()) && tabs.CMFCBaseTabCtrl::GetActiveTab() == -1);
    tabs.AutoDestroyWindow();
    tabs.CMFCBaseTabCtrl::AddTab(&a, L"Again");
    tabs.CMFCBaseTabCtrl::RemoveAllTabs();
    CHECK(!::IsWindow(a.GetSafeHwnd()));
    std::puts("Feature pack tab tests passed");
}
