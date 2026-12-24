// CHtmlEditView without a real browser: small COM objects stand in for the
// browser, its page and the command target of the page.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxhtml.h>
#include <afxocc.h>
#include <afxpriv.h>
#include <cstdio>
#include <functional>
#include <string>
#include <utility>

namespace {
CWinApp app;
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

std::string history;
void Log(const std::string& text) { history += text + ";"; }
std::string TakeLog() { return std::exchange(history, std::string()); }
#define CHECK_LOG(expected) do { const std::string found = TakeLog(); \
    if (found != (expected)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, found.c_str()); } } while (0)

// An object for any interface. All methods end in one handler, which learns
// their position in the table of the interface.
struct Object {
    void** table;
    LONG refs = 1;
    IID iid;
    std::function<HRESULT(REFIID, void**)> other;
    std::function<HRESULT(int, void**)> call;

    template<int Index>
    static HRESULT STDMETHODCALLTYPE Method(Object* self, void* a, void* b, void* c, void* d, void* e) {
        void* arguments[] = {a, b, c, d, e};
        return self->call ? self->call(Index, arguments) : E_NOTIMPL;
    }
    static HRESULT STDMETHODCALLTYPE Query(Object* self, REFIID id, void** out) {
        *out = nullptr;
        if (id != IID_IUnknown && id != self->iid) return self->other ? self->other(id, out) : E_NOINTERFACE;
        *out = self;
        ++self->refs;
        return S_OK;
    }
    static ULONG STDMETHODCALLTYPE Add(Object* self) { return ++self->refs; }
    static ULONG STDMETHODCALLTYPE Drop(Object* self) { return --self->refs; }
    template<int... Index> static void** Table(std::integer_sequence<int, Index...>) {
        static void* entries[] = {reinterpret_cast<void*>(&Query), reinterpret_cast<void*>(&Add),
                                  reinterpret_cast<void*>(&Drop), reinterpret_cast<void*>(&Method<Index>)...};
        return entries;
    }
    explicit Object(REFIID id) : table(Table(std::make_integer_sequence<int, 140>())), iid(id) {}
    template<class Interface> Interface* As() { return reinterpret_cast<Interface*>(this); }
    HRESULT Give(void** out) {
        *out = this;
        ++refs;
        return S_OK;
    }
};

Object browser(IID_IWebBrowser2), page(IID_IHTMLDocument2), target(IID_IOleCommandTarget);
int documentMethod = 0, designMethod = 0;
HRESULT documentResult = S_OK, queryResult = S_OK;
bool isHtml = true, hasCommands = true;
DWORD status = 0;

void Connect() {
    int called = 0;
    const auto note = [&called](int index, void**) -> HRESULT {
        called = index;
        return S_OK;
    };
    browser.call = page.call = note;
    browser.As<IWebBrowser2>()->get_Document(nullptr);
    documentMethod = called;
    page.As<IHTMLDocument2>()->put_designMode(nullptr);
    designMethod = called;

    browser.call = [](int index, void** arguments) -> HRESULT {
        if (index != documentMethod) return E_NOTIMPL;
        auto** out = static_cast<void**>(arguments[0]);
        *out = nullptr;
        return documentResult == S_OK ? page.Give(out) : documentResult;
    };
    page.iid = IID_IDispatch;   // the page has to be asked for IHTMLDocument2
    page.other = [](REFIID id, void** out) -> HRESULT {
        if (id == IID_IHTMLDocument2 && isHtml) return page.Give(out);
        if (id == IID_IOleCommandTarget && hasCommands) return target.Give(out);
        return E_NOINTERFACE;
    };
    page.call = [](int index, void** arguments) -> HRESULT {
        if (index == designMethod && !wcscmp(static_cast<const wchar_t*>(arguments[0]), L"On")) Log("design");
        else Log("page");
        return S_OK;
    };
    target.call = [](int index, void** arguments) -> HRESULT {
        const bool page = arguments[0] && *static_cast<const GUID*>(arguments[0]) == CGID_MSHTML;
        if (index == 0) {   // QueryStatus, the first method after those of IUnknown
            auto* command = static_cast<OLECMD*>(arguments[2]);
            Log(std::string(page ? "query " : "other ") + std::to_string(command->cmdID));
            command->cmdf = status;
            return queryResult;
        }
        Log(std::string(page ? "exec " : "other ") + std::to_string(static_cast<DWORD>(reinterpret_cast<DWORD_PTR>(arguments[1]))));
        return S_OK;
    };
}

struct Item : CCmdUI {
    void Enable(BOOL on) override { Log(on ? "enable" : "disable"); }
    void SetCheck(int check) override { Log("check " + std::to_string(check)); }
    void SetRadio(BOOL on) override { Log(on ? "radio on" : "radio off"); }
};

constexpr UINT plain = 100, checkBox = 101, radio = 102, handled = 103, unknown = 104;

struct View : CHtmlEditView {
    using CHtmlView::m_pBrowserApp;
    BOOL handlerResult = TRUE;
    void PostNcDestroy() override {}
    UINT GetDHtmlCommandMapping(UINT id, BOOL& hasHandler, UINT& element) override {
        const UINT found = CHtmlEditView::GetDHtmlCommandMapping(id, hasHandler, element);
        CHECK(found == AFX_INVALID_DHTML_CMD_ID && !hasHandler && !element);
        if (id < plain || id >= unknown) return found;
        hasHandler = id == handled;
        element = id == checkBox ? AFX_UI_ELEMTYPE_CHECBOX : id == radio ? AFX_UI_ELEMTYPE_RADIO : AFX_UI_ELEMTYPE_NORMAL;
        return id + 1000;
    }
    BOOL ExecHandler(UINT id) override {
        CHECK(!CHtmlEditView::ExecHandler(id));
        Log("handler " + std::to_string(id));
        return handlerResult;
    }
    void OnMessageMap() { Log("message map"); }
    DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(View, CHtmlEditView)
    ON_COMMAND(plain, &View::OnMessageMap)
    ON_COMMAND(unknown, &View::OnMessageMap)
END_MESSAGE_MAP()

void TestPage() {
    View view;
    view.m_pBrowserApp = browser.As<IWebBrowser2>();
    IHTMLDocument2* found = nullptr;
    CHECK(view.GetDHtmlDocument(&found) && found == page.As<IHTMLDocument2>() && page.refs == 2);
    if (found) found->Release();
    for (int kind = 0; kind < 3; ++kind) {
        documentResult = kind == 0 ? E_FAIL : kind == 1 ? S_FALSE : S_OK;
        isHtml = kind != 2;
        found = page.As<IHTMLDocument2>();
        CHECK(!view.GetDHtmlDocument(&found) && !found);
        view.OnNavigateComplete2(L"about:blank");   // nothing to edit
        CHECK_LOG("");
    }
    documentResult = S_OK;
    isHtml = true;
    CHECK(page.refs == 1);

    view.OnNavigateComplete2(L"about:blank");
    CHECK_LOG("design;");
    CHECK(!wcscmp(view.GetStartDocument(), L"about:blank"));
    CPrintInfo info;
    CHECK(view.OnPreparePrinting(&info));
}

void Send(View& view, UINT id, int code) {
    Item item;
    item.m_nID = id;
    CHECK(view.OnCmdMsg(id, code, code == CN_UPDATE_COMMAND_UI ? &item : nullptr, nullptr));
}

void TestCommands() {
    View view;
    view.m_pBrowserApp = browser.As<IWebBrowser2>();
    status = OLECMDF_SUPPORTED;
    Send(view, plain, CN_COMMAND);
    CHECK_LOG("query 1100;");
    status = OLECMDF_SUPPORTED | OLECMDF_ENABLED;
    Send(view, plain, CN_COMMAND);   // the page comes before the message map
    CHECK_LOG("query 1100;exec 1100;");
    Send(view, handled, CN_COMMAND);
    CHECK_LOG("query 1103;handler 103;");
    view.handlerResult = FALSE;
    CHECK(!view.OnCmdMsg(handled, CN_COMMAND, nullptr, nullptr));
    CHECK_LOG("query 1103;handler 103;");
    Send(view, unknown, CN_COMMAND);
    CHECK_LOG("message map;");

    Send(view, plain, CN_UPDATE_COMMAND_UI);
    CHECK_LOG("query 1100;enable;");
    Send(view, checkBox, CN_UPDATE_COMMAND_UI);
    CHECK_LOG("query 1101;enable;check 0;");
    status = OLECMDF_LATCHED;
    Send(view, checkBox, CN_UPDATE_COMMAND_UI);
    CHECK_LOG("query 1101;enable;check 1;");
    Send(view, radio, CN_UPDATE_COMMAND_UI);
    CHECK_LOG("query 1102;enable;radio on;");
    queryResult = E_FAIL;
    Send(view, radio, CN_UPDATE_COMMAND_UI);
    CHECK_LOG("query 1102;disable;radio off;");
    queryResult = S_OK;
    status = OLECMDF_SUPPORTED | OLECMDF_ENABLED;
    hasCommands = false;
    Send(view, plain, CN_COMMAND);
    Send(view, plain, CN_UPDATE_COMMAND_UI);
    CHECK_LOG("disable;");
    hasCommands = true;
    CHECK(page.refs == 1 && target.refs == 1);
    view.m_pBrowserApp.Release();
    CHECK(browser.refs == 1);
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) || !AfxOleInit()) return 2;
    Connect();
    TestPage();
    TestCommands();
    if (!failures) std::puts("HTML edit view checks passed");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
