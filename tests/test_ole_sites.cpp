#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxole.h>
#include <afxocc.h>
#include <atlcom.h>
#include <cstdio>

namespace {
CWinApp app;
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

struct Host : CWnd {
    using CWnd::InitControlContainer;
    using CWnd::GetWindowLessChildCount;
    using CWnd::GetControlContainer;
    using CWnd::FindSiteOrWnd;
    using CWnd::FindSiteOrWndWithFocus;
    BOOL OnAmbientProperty(COleControlSite* site, DISPID id, VARIANT* value) override {
        if (id == 419) {
            value->vt = VT_I4;
            value->lVal = 933;
            return TRUE;
        }
        return CWnd::OnAmbientProperty(site, id, value);
    }
};

struct Site : COleControlSite {
    explicit Site(COleControlContainer* container) : COleControlSite(container) {}
    int focusCalls = 0;
    CWnd* SetFocus() override { ++focusCalls; return nullptr; }
    CWnd* SetFocus(LPMSG) override { ++focusCalls; return nullptr; }
    DWORD GetStyle() const override { return WS_CHILD | WS_VISIBLE | WS_TABSTOP; }
    void verifyInterfaces(HWND host) {
        CComPtr<IOleClientSite> client;
        CHECK(ExternalQueryInterface(&IID_IOleClientSite, reinterpret_cast<void**>(&client)) == S_OK);
        if (!client) return;
        CComPtr<IOleInPlaceSiteWindowless> inplace;
        CComPtr<IOleControlSite> control;
        CComPtr<IDispatch> ambient;
        CComPtr<IPropertyNotifySink> notify;
        CHECK(client->QueryInterface(IID_PPV_ARGS(&inplace)) == S_OK);
        CHECK(client->QueryInterface(IID_PPV_ARGS(&control)) == S_OK);
        CHECK(client->QueryInterface(IID_PPV_ARGS(&ambient)) == S_OK);
        // The control receives the property sink directly during connection.
        CHECK(client->QueryInterface(IID_PPV_ARGS(&notify)) == E_NOINTERFACE && !notify);
        if (!inplace || !control || !ambient) return;
        CComPtr<IUnknown> first, second;
        CHECK(inplace->QueryInterface(IID_PPV_ARGS(&first)) == S_OK);
        CHECK(control->QueryInterface(IID_PPV_ARGS(&second)) == S_OK);
        CHECK(first == second);
        CComPtr<IOleContainer> container;
        CHECK(client->GetContainer(&container) == S_OK);
        if (container) {
            CComPtr<IEnumUnknown> objects;
            CHECK(container->EnumObjects(OLECONTF_EMBEDDINGS, &objects) == S_OK);
            if (objects) {
                ULONG fetched = 9;
                CComPtr<IUnknown> object;
                CHECK(objects->Next(1, &object, &fetched) == S_FALSE && !fetched);
            }
        }
        HWND window = nullptr;
        CHECK(inplace->GetWindow(&window) == S_OK && window == host);
        RECT pos{}, clip{};
        OLEINPLACEFRAMEINFO info{sizeof(info)};
        CComPtr<IOleInPlaceFrame> frame;
        CComPtr<IOleInPlaceUIWindow> doc;
        CHECK(inplace->GetWindowContext(&frame, &doc, &pos, &clip, &info) == S_OK);
        if (frame) {
            window = nullptr;
            CHECK(frame->GetWindow(&window) == S_OK && window == host);
            CHECK(::EqualRect(&pos, &m_rect));
            CHECK(!doc);
        }
        CHECK(inplace->OnUIActivate() == S_OK);
        CHECK(m_pCtrlCont->m_pSiteUIActive == this);
        CHECK(inplace->OnUIDeactivate(FALSE) == S_OK);
        CHECK(!m_pCtrlCont->m_pSiteUIActive);
        VARIANT value{};
        DISPPARAMS args{};
        CHECK(ambient->Invoke(419, IID_NULL, 0, DISPATCH_PROPERTYGET, &args, &value,
                              nullptr, nullptr) == S_OK);
        CHECK(value.vt == VT_I4 && value.lVal == 933);
        VariantClear(&value);
    }
};

void testHost(Host& host) {
    CHECK(host.InitControlContainer());
    auto& container = *host.GetControlContainer();
    CHECK(container.m_pWnd == &host);
    CHECK(container.m_listSitesOrWnds.IsEmpty() && container.m_siteMap.IsEmpty());
    CHECK(!container.m_pSiteFocus && !container.m_pSiteCapture && !container.m_pSiteUIActive);
    CHECK(container.m_nWindowlessControls == 0);
    auto* site = new Site(&container);
    CHECK(site->m_pCtrlCont == &container);
    CHECK(!site->m_pObject && !site->m_pWindowlessObject);
    site->m_nID = 200;
    site->m_rect.SetRect(3, 5, 40, 50);
    site->verifyInterfaces(host.m_hWnd);
    auto* record = new COleControlSiteOrWnd(site);
    CHECK(record->m_pSite == site);
    container.m_listSitesOrWnds.AddTail(record);
    CHECK(container.FindItem(200) == site);
    CHECK(container.FindItem(42) == nullptr);
    HWND radio = ::CreateWindowW(L"BUTTON", L"One", WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_GROUP | BS_AUTORADIOBUTTON, 0, 0, 10, 10,
                                  host.m_hWnd, reinterpret_cast<HMENU>(101), nullptr, nullptr);
    HWND edit = ::CreateWindowW(L"EDIT", L"Two", WS_CHILD | WS_VISIBLE | WS_TABSTOP, 0, 12, 10, 10,
                                 host.m_hWnd, reinterpret_cast<HMENU>(301), nullptr, nullptr);
    CHECK(radio && edit);
    COleControlSiteOrWnd windowRecord(radio, TRUE);
    CHECK(windowRecord.m_hWnd == radio && !windowRecord.m_pSite && windowRecord.m_bAutoRadioButton);
    CHECK(windowRecord.GetStyle() == static_cast<DWORD>(::GetWindowLongW(radio, GWL_STYLE)));
    _AFX_OCC_DIALOG_INFO::ItemInfo items[]{{101, TRUE}, {200, FALSE}, {301, FALSE}};
    _AFX_OCC_DIALOG_INFO info{};
    info.m_cItems = _countof(items);
    info.m_pItemInfo = items;
    CHECK(container.FillListSitesOrWnds(&info));
    CHECK(container.m_listSitesOrWnds.GetCount() == 3);
    if (container.m_listSitesOrWnds.GetCount() == 3) {
        auto pos = container.m_listSitesOrWnds.GetHeadPosition();
        auto* start = container.m_listSitesOrWnds.GetNext(pos);
        CHECK(start->m_hWnd == radio && start->m_bAutoRadioButton);
        CHECK(container.m_listSitesOrWnds.GetNext(pos) == record);
        auto* last = container.m_listSitesOrWnds.GetNext(pos);
        CHECK(last->m_hWnd == edit);
        CHECK(host.FindSiteOrWnd(start) == container.m_listSitesOrWnds.GetHeadPosition());
        CHECK(host.FindSiteOrWnd(record) != nullptr);
        CHECK(!host.FindSiteOrWnd(&windowRecord));
        container.m_pSiteFocus = site;
        CHECK(host.FindSiteOrWndWithFocus() == host.FindSiteOrWnd(record));
        CHECK(host.GetNextDlgTabItem(start, FALSE) == record);
        CHECK(host.GetNextDlgTabItem(last, TRUE) == record);
        CHECK(host.GetNextDlgTabItem(record, FALSE) == last);
        CHECK(host.GetNextDlgTabItem(last, FALSE) == start);
        CHECK(host.GetNextDlgGroupItem(start) == record);
        CHECK(host.GetPrevDlgGroupItem(start) == last);
        CHECK(host.GetNextDlgGroupItem(last) == start);
        container.m_pSiteFocus = nullptr;
        ::ShowWindow(host.m_hWnd, SW_SHOW);
        ::SetActiveWindow(host.m_hWnd);
        ::SetFocus(radio);
        CHECK(::GetFocus() == radio);
        CHECK(host.GetWindowLessChildCount() == 0);
        site->m_bIsWindowless = TRUE;
        CHECK(host.GetWindowLessChildCount() == 1);
        container.m_nWindowlessControls = 1;
        CHECK(host.FindSiteOrWndWithFocus() == host.FindSiteOrWnd(start));
        host.m_nFlags |= WF_OLECTLCONTAINER;
        MSG tab{};
        tab.message = WM_KEYDOWN;
        tab.wParam = VK_TAB;
        tab.hwnd = radio;
        CHECK(host.IsDialogMessage(&tab));
        CHECK(site->focusCalls == 1);
        site->m_bIsWindowless = FALSE;
        container.m_nWindowlessControls = 0;
    }
    container.SetDlgItemInt(301, 257, FALSE);
    BOOL translated = FALSE;
    CHECK(container.GetDlgItemInt(301, &translated, FALSE) == 257 && translated);
    ::DestroyWindow(radio);
    ::DestroyWindow(edit);
}
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0) || FAILED(OleInitialize(nullptr)))
        return 2;
    {
        AfxEnableControlContainer();
        Host host;
        HWND hwnd = ::CreateWindowW(L"STATIC", L"ActiveX Host", WS_POPUP, 0, 0, 200, 150,
                                     nullptr, nullptr, nullptr, nullptr);
        CHECK(hwnd && host.Attach(hwnd));
        if (host.GetSafeHwnd()) testHost(host);
        host.Detach();
        ::DestroyWindow(hwnd);
    }
    OleUninitialize();
    if (!failures) std::puts("OLE control site tests passed");
    return failures ? 1 : 0;
}
