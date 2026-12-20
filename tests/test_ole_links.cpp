#include "ole_test_control.h"
#include <afxodlgs.h>

namespace {
struct Link : IOleLink {
    ULONG refs = 1;
    DWORD options = OLEUPDATE_ONCALL;
    CLSID clsid = CLSID_NULL;
    HRESULT accept = S_OK;
    CComPtr<IMoniker> source;

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        *out = nullptr;
        if (iid != IID_IUnknown && iid != IID_IOleLink) return E_NOINTERFACE;
        *out = this;
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { return --refs; }
    HRESULT STDMETHODCALLTYPE SetUpdateOptions(DWORD value) override {
        if (FAILED(accept)) return accept;
        options = value;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetUpdateOptions(DWORD* out) override {
        if (FAILED(accept)) return accept;
        *out = options;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetSourceMoniker(IMoniker* value, REFCLSID id) override {
        if (FAILED(accept)) return accept;
        source = value;
        clsid = id;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSourceMoniker(IMoniker** out) override { return source.CopyTo(out); }
    HRESULT STDMETHODCALLTYPE SetSourceDisplayName(LPCOLESTR) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetSourceDisplayName(LPOLESTR* out) override {
        CComPtr<IBindCtx> context;
        HRESULT hr = CreateBindCtx(0, &context);
        if (FAILED(hr)) return hr;
        return source ? source->GetDisplayName(context, nullptr, out) : MK_E_UNAVAILABLE;
    }
    HRESULT STDMETHODCALLTYPE BindToSource(DWORD, IBindCtx*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE BindIfRunning() override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetBoundSource(IUnknown**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE UnbindSource() override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Update(IBindCtx*) override { return E_NOTIMPL; }
};
struct Document : COleDocument {
    Document() { m_bAutoDelete = FALSE; }
};
struct Item : COleClientItem {
    Item(Document& doc, Control& control, OLE_OBJTYPE kind) : COleClientItem(&doc) {
        m_lpObject = &control;
        m_nItemType = kind;
    }
    ~Item() override { m_lpObject = nullptr; }
    bool freeze = false, verb = false;
    mutable SCODE reported = S_OK;
    BOOL FreezeLink() override { freeze = true; return FALSE; }
    BOOL DoVerb(LONG value, CView*, MSG*) override { verb = value == OLEIVERB_SHOW; return TRUE; }
    BOOL ReportError(SCODE error) const override { reported = error; return TRUE; }

    void checkSource(COleUILinkInfo& info, Link& link) {
        WCHAR name[] = L"C:\\OpenMfcLinkExample.nohandler!sheet1!cell1";
        auto length = static_cast<ULONG>(wcschr(name, L'!') - name);
        ULONG eaten = 123;
        CHECK(info.SetLinkSource(2, name, MAX_PATH, &eaten, FALSE) == E_INVALIDARG);
        CHECK(eaten == 123);
        CHECK(info.SetLinkSource(2, name, length, &eaten, FALSE) == S_OK);
        CHECK(eaten == wcslen(name) && link.source);
        if (!link.source) return;
        LPWSTR path = nullptr;
        ULONG fileLength = 0;
        BOOL available = FALSE, selected = FALSE;
        CHECK(info.GetLinkSource(2, &path, &fileLength, nullptr, nullptr, &available, &selected) == S_OK);
        // The file moniker receives the full input, followed by item
        // monikers with backslash delimiters for each unvalidated part.
        CHECK(path && !wcscmp(path, L"C:\\OpenMfcLinkExample.nohandler!sheet1!cell1\\sheet1\\cell1"));
        CHECK(fileLength == wcslen(name) && available && selected);
        CoTaskMemFree(path);
        link.accept = E_ACCESSDENIED;
        CHECK(info.SetLinkSource(2, name, length, &eaten, FALSE) == E_ACCESSDENIED);
        link.accept = S_OK;
        name[length] = 0;
        auto hr = info.SetLinkSource(2, name, length, &eaten, TRUE);
        CHECK(FAILED(hr) && m_bLinkUnavail && eaten == length);
        path = nullptr;
        CHECK(info.GetLinkSource(2, &path, nullptr, nullptr, nullptr, &available, nullptr) == S_OK);
        CHECK(!available);
        CoTaskMemFree(path);
        CHECK(info.SetLinkSource(2, name, length, &eaten, FALSE) == S_OK);
        CHECK(m_bLinkUnavail && eaten == length);

        // A running object validates the same file without any registered
        // server on the machine. MFC asks it for its CLSID and updates it.
        Control target;
        target.classID = CLSID_StaticDib;
        CComPtr<IRunningObjectTable> table;
        CHECK(GetRunningObjectTable(0, &table) == S_OK);
        if (!table) return;
        DWORD cookie = 0;
        CHECK(table->Register(ROTFLAGS_REGISTRATIONKEEPSALIVE, static_cast<IOleObject*>(&target),
                              link.source, &cookie) == S_OK);
        if (!cookie) return;
        hr = info.SetLinkSource(2, name, length, &eaten, TRUE);
        CHECK(hr == S_OK && !m_bLinkUnavail);
        CHECK(link.clsid == target.classID && target.updates == 1);
        CHECK(table->Revoke(cookie) == S_OK);
    }
};
void run() {
    Document doc;
    Link source;
    Control server;
    server.provider = &source;
    Item embedded(doc, server, OT_EMBEDDED);
    Item item(doc, server, OT_LINK);
    COleUILinkInfo info(&doc);
    CHECK(!info.GetNextLink(0));
    info.m_bUpdateLinks = TRUE;
    info.m_pSelectedItem = &item;
    CHECK(info.GetNextLink(0) == 2 && !info.GetNextLink(2));
    info.m_bUpdateEmbeddings = TRUE;
    CHECK(info.GetNextLink(0) == 1 && info.GetNextLink(1) == 2);
    DWORD mode = 0;
    CHECK(info.GetLinkUpdateOptions(0, &mode) == E_UNEXPECTED);
    CHECK(info.GetLinkUpdateOptions(1, &mode) == S_OK && mode == OLEUPDATE_ALWAYS);
    CHECK(info.GetLinkUpdateOptions(2, &mode) == S_OK && mode == OLEUPDATE_ONCALL);
    CHECK(info.SetLinkUpdateOptions(2, OLEUPDATE_ALWAYS) == S_OK && source.options == OLEUPDATE_ALWAYS);
    source.accept = E_ACCESSDENIED;
    CHECK(info.SetLinkUpdateOptions(2, OLEUPDATE_ONCALL) == E_ACCESSDENIED);
    CHECK(info.GetLinkUpdateOptions(2, &mode) == E_ACCESSDENIED);
    source.accept = S_OK;
    CHECK(info.OpenLinkSource(2) == S_OK && item.verb);
    item.checkSource(info, source);
    CHECK(info.UpdateLink(0, FALSE, FALSE) == E_UNEXPECTED);
    CHECK(info.UpdateLink(2, FALSE, FALSE) == S_OK);
    CHECK(!server.updates && !item.m_bLinkUnavail);
    server.current = S_FALSE;
    server.updateResult = E_ACCESSDENIED;
    CHECK(info.UpdateLink(2, TRUE, FALSE) == E_ACCESSDENIED);
    CHECK(server.updates == 1 && item.m_bLinkUnavail && item.reported == E_ACCESSDENIED);
    CHECK(doc.IsModified());
    server.updateResult = S_OK;
    CHECK(info.UpdateLink(2, FALSE, FALSE) == S_OK);
    CHECK(server.updates == 2 && !item.m_bLinkUnavail);
    CHECK(info.CancelLink(2) == S_OK && item.freeze && item.reported == E_FAIL);
    COleUILinkInfo single(&item);
    CHECK(single.GetLinkUpdateOptions(0, &mode) == S_OK && mode == OLEUPDATE_ALWAYS);
    CHECK(source.refs == 1 && server.refs == 1);
}
}
int main() {
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0) || FAILED(OleInitialize(nullptr)))
        return 2;
    run();
    OleUninitialize();
    if (!failures) std::puts("OLE link source and update tests passed");
    return failures ? 1 : 0;
}
