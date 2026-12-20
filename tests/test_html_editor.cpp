// Activate an HTML editor via the MFC control container. The factory supplies
// a windowless browser, so navigation never leaves this process.
#include "ole_test_control.h"
#include <afxhtml.h>
#include <afxdhtml.h>
#include <cwchar>

namespace {
template<class Target, class... Args>
void Fire(Target& target, DISPID id, Args... args) {
    for (auto* entry = target.GetEventSinkMap()->lpEntries; entry->dispEntry.pfn; ++entry) {
        if (entry->dispEntry.lDispID == id) {
            using Handler = void (CCmdTarget::*)(Args...);
            (target.*reinterpret_cast<Handler>(entry->dispEntry.pfn))(args...);
            return;
        }
    }
    CHECK(false);
}

struct BrowserView final : CHtmlView {
    using CHtmlView::GetEventSinkMap;
    int count = 0;
    void OnStatusTextChange(LPCWSTR text) override {
        CHECK(std::wcscmp(text, L"Loading") == 0);
        ++count;
    }
    void OnProgressChange(long progress, long maximum) override {
        CHECK(progress == 2 && maximum == 4);
        ++count;
    }
    void OnNavigateComplete2(LPCWSTR url) override {
        CHECK(std::wcscmp(url, L"about:blank") == 0);
        ++count;
    }
    void OnDocumentComplete(LPCWSTR url) override {
        CHECK(std::wcscmp(url, L"about:blank") == 0);
        ++count;
    }
    void OnNavigateError(LPCWSTR url, LPCWSTR frame, DWORD code, BOOL* cancel) override {
        CHECK(std::wcscmp(url, L"about:blank") == 0 && std::wcscmp(frame, L"frame") == 0);
        CHECK(code == 404 && !*cancel);
        *cancel = TRUE;
        ++count;
    }
};

struct BrowserDialog final : CDHtmlDialog {
    using CDHtmlDialog::GetEventSinkMap;
    int count = 0;
    void OnNavigateComplete(IDispatch* source, LPCWSTR url) override {
        CHECK(!source && std::wcscmp(url, L"about:blank") == 0);
        ++count;
    }
    void OnDocumentComplete(IDispatch* source, LPCWSTR url) override {
        CHECK(!source && std::wcscmp(url, L"about:blank") == 0);
        ++count;
    }
};

void CheckEvents() {
    BrowserView view;
    BrowserDialog dialog;
    IDispatch* source = nullptr;
    VARIANT url{}, frame{}, error{};
    url.vt = frame.vt = VT_BSTR;
    url.bstrVal = SysAllocString(L"about:blank");
    frame.bstrVal = SysAllocString(L"frame");
    error.vt = VT_I4;
    error.lVal = 404;
    VARIANT_BOOL cancel = VARIANT_FALSE;
    Fire(view, 102, L"Loading");
    Fire(view, 108, 2L, 4L);
    Fire(view, 252, source, &url);
    Fire(view, 259, source, &url);
    Fire(view, 271, source, &url, &frame, &error, &cancel);
    CHECK(view.count == 5 && cancel == VARIANT_TRUE);
    Fire(dialog, 252, source, &url);
    Fire(dialog, 259, source, &url);
    CHECK(dialog.count == 2);
    VariantClear(&url);
    VariantClear(&frame);
}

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
    CheckEvents();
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
