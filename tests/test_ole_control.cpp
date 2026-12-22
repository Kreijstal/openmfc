#include "ole_test_control.h"

namespace {
struct Factory final : IControlSiteFactory {
    Control object;
    int calls = 0;
    COleControlSite* CreateSite(COleControlContainer* parent, const CControlCreationInfo&) override {
        ++calls;
        auto* site = new COleControlSite(parent);
        site->m_pObject = &object;
        object.AddRef();
        return site;
    }
};

void testControl(Host& host, Factory& factory, bool stream) {
    CWnd wrapper;
    CMemFile file;
    LONG marker = 0x13456;
    file.Write(&marker, sizeof(marker));
    file.SeekToBegin();
    auto& object = factory.object;
    object.allowQuick = !stream;
    int previous = factory.calls;
    RECT rect{7, 11, 67, 45};
    BOOL created = wrapper.CreateControl(CLSID_NULL, L"Sample", WS_VISIBLE | WS_CHILD | WS_TABSTOP,
                                         rect, &host, 312, stream ? &file : nullptr);
    CHECK(created && factory.calls == previous + 1);
    if (!created) return;
    auto* container = host.GetControlContainer();
    auto* site = container ? container->FindItem(312) : nullptr;
    CHECK(site && site->m_pWndCtrl == &wrapper && site->m_bIsWindowless);
    CHECK(container && container->m_nWindowlessControls == 1);
    CHECK(wrapper.GetControlUnknown() == static_cast<IOleObject*>(&object));
    CHECK(object.caption == L"Sample");
    CHECK(object.quick == 1);
    if (stream) CHECK(object.loads == 1 && object.number == marker);
    else CHECK(object.initializations == 1);
    if (!site) return;
    site->SetProperty(444, VT_I4, 321L);
    LONG number = 0;
    site->GetProperty(444, VT_I4, &number);
    CHECK(number == 321);
    CString text;
    site->GetWindowText(text);
    CHECK(text == L"Sample");
    LRESULT result = -1;
    CHECK(!container->HandleWindowlessMessage(WM_MOUSEMOVE, 0, MAKELPARAM(1, 1), &result));
    CHECK(container->HandleWindowlessMessage(WM_MOUSEMOVE, 0, MAKELPARAM(12, 14), &result));
    CHECK(result == 462);
    CHECK(container->HandleWindowlessMessage(WM_KEYDOWN, VK_SPACE, 0, &result));
    CHECK(result == 462);
    {
        CComPtr<IOleContainer> parent;
        CHECK(object.client && object.client->GetContainer(&parent) == S_OK);
        CComPtr<IEnumUnknown> objects;
        if (parent) CHECK(parent->EnumObjects(OLECONTF_EMBEDDINGS, &objects) == S_OK);
        if (objects) {
            CComPtr<IUnknown> first;
            ULONG fetched = 0;
            CHECK(objects->Next(1, &first, &fetched) == S_OK && fetched == 1);
            CHECK(first == static_cast<IOleObject*>(&object));
            CHECK(objects->Reset() == S_OK);
            CComPtr<IEnumUnknown> clone;
            CHECK(objects->Clone(&clone) == S_OK);
            if (clone) {
                CHECK(clone->Skip(1) == S_FALSE);
                CComPtr<IUnknown> after;
                CHECK(clone->Next(1, &after, &fetched) == S_FALSE && !fetched);
                CHECK(objects->Next(1, &after, &fetched) == S_OK && fetched == 1);
            }
        }
    }
    CHECK(wrapper.DestroyWindow());
    CHECK(!wrapper.GetControlUnknown());
    CHECK(!container->FindItem(312));
    CHECK(!container->m_nWindowlessControls);
    CHECK(object.refs == 1);
}
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0) || !AfxOleInit())
        return 2;
    AfxEnableControlContainer();
    {
        Host host;
        Factory factory;
        HWND hwnd = ::CreateWindowW(L"STATIC", L"Control", WS_POPUP, 0, 0, 200, 150,
                                     nullptr, nullptr, nullptr, nullptr);
        CHECK(hwnd && host.Attach(hwnd));
        AfxRegisterSiteFactory(&factory);
        AfxRegisterSiteFactory(&factory);
        testControl(host, factory, false);
        testControl(host, factory, true);
        {
            CWnd rejected;
            factory.object.reject = TRUE;
            RECT rect{1, 2, 31, 32};
            CHECK(!rejected.CreateControl(CLSID_NULL, L"Rejected", WS_CHILD | WS_VISIBLE,
                                          rect, &host, 313));
            CHECK(!host.GetControlContainer()->FindItem(313));
            CHECK(!rejected.GetControlUnknown());
            factory.object.client.Detach();   // its site is gone
            CHECK(factory.object.refs == 1);
        }
        CHECK(AfxUnregisterSiteFactory(&factory));
        CHECK(!AfxUnregisterSiteFactory(&factory));
        host.Detach();
        ::DestroyWindow(hwnd);
    }
    AfxOleTerm(FALSE);
    if (!failures) std::puts("OLE activation, stream and windowless message tests passed");
    return failures ? 1 : 0;
}
