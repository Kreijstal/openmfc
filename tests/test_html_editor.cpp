// Activate an HTML editor via the MFC control container. The factory supplies
// a windowless browser, so navigation never leaves this process.
#include "ole_test_control.h"
#include <afxhtml.h>
#include <cwchar>

namespace {
struct Browser final : IWebBrowser2 {
    ULONG refs = 1;
    int navigations = 0;
    LPCWSTR expected = nullptr;
    HRESULT navigationResult = S_OK;

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        *out = nullptr;
        if (id != IID_IUnknown && id != IID_IDispatch && id != IID_IWebBrowser2) return E_NOINTERFACE;
        *out = static_cast<IWebBrowser2*>(this);
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { CHECK(refs > 1); return --refs; }
    HRESULT STDMETHODCALLTYPE Navigate(BSTR url, VARIANT* flags, VARIANT* target,
                                       VARIANT* post, VARIANT* headers) override {
        ++navigations;
        CHECK(url && expected && !std::wcscmp(url, expected));
        CHECK(flags && target && post && headers);
        CHECK(flags->vt == VT_EMPTY && target->vt == VT_EMPTY && post->vt == VT_EMPTY && headers->vt == VT_EMPTY);
        return navigationResult;
    }

#define UNEXPECTED(name, args) HRESULT STDMETHODCALLTYPE name args override { CHECK(false && #name); return E_UNEXPECTED; }
    UNEXPECTED(GetTypeInfoCount, (UINT*))
    UNEXPECTED(GetTypeInfo, (UINT, LCID, ITypeInfo**))
    UNEXPECTED(GetIDsOfNames, (REFIID, LPOLESTR*, UINT, LCID, DISPID*))
    UNEXPECTED(Invoke, (DISPID, REFIID, LCID, WORD, DISPPARAMS*, VARIANT*, EXCEPINFO*, UINT*))
    UNEXPECTED(GoBack, ())
    UNEXPECTED(GoForward, ())
    UNEXPECTED(GoHome, ())
    UNEXPECTED(GoSearch, ())
    UNEXPECTED(Refresh, ())
    UNEXPECTED(Refresh2, (VARIANT*))
    UNEXPECTED(Stop, ())
    UNEXPECTED(get_Application, (IDispatch**))
    UNEXPECTED(get_Parent, (IDispatch**))
    UNEXPECTED(get_Container, (IDispatch**))
    UNEXPECTED(get_Document, (IDispatch**))
    UNEXPECTED(get_TopLevelContainer, (VARIANT_BOOL*))
    UNEXPECTED(get_Type, (BSTR*))
    UNEXPECTED(get_Left, (long*))
    UNEXPECTED(put_Left, (long))
    UNEXPECTED(get_Top, (long*))
    UNEXPECTED(put_Top, (long))
    UNEXPECTED(get_Width, (long*))
    UNEXPECTED(put_Width, (long))
    UNEXPECTED(get_Height, (long*))
    UNEXPECTED(put_Height, (long))
    UNEXPECTED(get_LocationName, (BSTR*))
    UNEXPECTED(get_LocationURL, (BSTR*))
    UNEXPECTED(get_Busy, (VARIANT_BOOL*))
    UNEXPECTED(Quit, ())
    UNEXPECTED(ClientToWindow, (int*, int*))
    UNEXPECTED(PutProperty, (BSTR, VARIANT))
    UNEXPECTED(GetProperty, (BSTR, VARIANT*))
    UNEXPECTED(get_Name, (BSTR*))
    UNEXPECTED(get_HWND, (SHANDLE_PTR*))
    UNEXPECTED(get_FullName, (BSTR*))
    UNEXPECTED(get_Path, (BSTR*))
    UNEXPECTED(get_Visible, (VARIANT_BOOL*))
    UNEXPECTED(put_Visible, (VARIANT_BOOL))
    UNEXPECTED(get_StatusBar, (VARIANT_BOOL*))
    UNEXPECTED(put_StatusBar, (VARIANT_BOOL))
    UNEXPECTED(get_StatusText, (BSTR*))
    UNEXPECTED(put_StatusText, (BSTR))
    UNEXPECTED(get_ToolBar, (int*))
    UNEXPECTED(put_ToolBar, (int))
    UNEXPECTED(get_MenuBar, (VARIANT_BOOL*))
    UNEXPECTED(put_MenuBar, (VARIANT_BOOL))
    UNEXPECTED(get_FullScreen, (VARIANT_BOOL*))
    UNEXPECTED(put_FullScreen, (VARIANT_BOOL))
    UNEXPECTED(Navigate2, (VARIANT*, VARIANT*, VARIANT*, VARIANT*, VARIANT*))
    UNEXPECTED(QueryStatusWB, (OLECMDID, OLECMDF*))
    UNEXPECTED(ExecWB, (OLECMDID, OLECMDEXECOPT, VARIANT*, VARIANT*))
    UNEXPECTED(ShowBrowserBar, (VARIANT*, VARIANT*, VARIANT*))
    UNEXPECTED(get_ReadyState, (READYSTATE*))
    UNEXPECTED(get_Offline, (VARIANT_BOOL*))
    UNEXPECTED(put_Offline, (VARIANT_BOOL))
    UNEXPECTED(get_Silent, (VARIANT_BOOL*))
    UNEXPECTED(put_Silent, (VARIANT_BOOL))
    UNEXPECTED(get_RegisterAsBrowser, (VARIANT_BOOL*))
    UNEXPECTED(put_RegisterAsBrowser, (VARIANT_BOOL))
    UNEXPECTED(get_RegisterAsDropTarget, (VARIANT_BOOL*))
    UNEXPECTED(put_RegisterAsDropTarget, (VARIANT_BOOL))
    UNEXPECTED(get_TheaterMode, (VARIANT_BOOL*))
    UNEXPECTED(put_TheaterMode, (VARIANT_BOOL))
    UNEXPECTED(get_AddressBar, (VARIANT_BOOL*))
    UNEXPECTED(put_AddressBar, (VARIANT_BOOL))
    UNEXPECTED(get_Resizable, (VARIANT_BOOL*))
    UNEXPECTED(put_Resizable, (VARIANT_BOOL))
#undef UNEXPECTED
};

struct Factory final : IControlSiteFactory {
    Browser browser;
    Control object;
    Factory() { object.provider = &browser; }
    COleControlSite* CreateSite(COleControlContainer* parent, const CControlCreationInfo&) override {
        auto* site = new COleControlSite(parent);
        site->m_pObject = &object;
        object.AddRef();
        return site;
    }
};

struct Editor final : CHtmlEditCtrl {
    LPCWSTR page = nullptr;
    LPCWSTR GetStartDocument() override { return page; }
};

void CheckActivation(Host& host, Factory& factory, LPCWSTR page, HRESULT result) {
    Editor editor;
    editor.page = page;
    auto& browser = factory.browser;
    browser.expected = page;
    browser.navigationResult = result;
    int previous = browser.navigations;
    RECT rect{8, 6, 70, 38};
    BOOL created = editor.Create(L"Document", 0, rect, &host, 312);
    CHECK(!!created == (result == S_OK));
    CHECK(browser.navigations == previous + (page ? 1 : 0));
    CHECK(browser.refs == 1);
    auto* container = host.GetControlContainer();
    CHECK(container);
    if (created) {
        CHECK(editor.GetControlUnknown() == static_cast<IOleObject*>(&factory.object));
        auto* site = container->FindItem(312);
        CHECK(site && site->m_pWndCtrl == &editor);
        CHECK(editor.DestroyWindow());
    }
    CHECK(!editor.GetControlUnknown() && !container->FindItem(312));
    CHECK(factory.object.refs == 1);
}
}

int main() {
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0) || !AfxOleInit()) return 2;
    AfxEnableControlContainer();
    {
        Host host;
        Factory factory;
        HWND hwnd = ::CreateWindowW(L"STATIC", L"Editor", WS_POPUP, 0, 0, 200, 150,
                                    nullptr, nullptr, nullptr, nullptr);
        CHECK(hwnd && host.Attach(hwnd));
        AfxRegisterSiteFactory(&factory);
        CheckActivation(host, factory, L"about:blank", S_OK);
        CheckActivation(host, factory, nullptr, S_OK);
        CheckActivation(host, factory, L"about:blank", E_FAIL);
        CHECK(AfxUnregisterSiteFactory(&factory));
        host.Detach();
        ::DestroyWindow(hwnd);
    }
    AfxOleTerm(FALSE);
    if (!failures) std::puts("HTML editor activation checks passed");
    return failures ? 1 : 0;
}
