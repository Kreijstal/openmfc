// A container with an active document: its view, commands, menus and printing,
// and what the pages of the properties dialog ask about an object.
#include <afxwin.h>
#include <afxole.h>
#include <afxodlgs.h>
#include <afxpriv.h>
#include <afxext.h>
#include <docobj.h>
#include <cstdio>
#include <cstring>
#include <string>

static int failures = 0;
#define CHECK(condition) do { if (!(condition)) { ++failures; std::printf("line %d: %s\n", __LINE__, #condition); } } while (0)

static std::string calls;           // of the object and its view, in order
static const CLSID CLSID_Object = {0x7a1b2c3d, 0x1111, 0x2222, {1, 2, 3, 4, 5, 6, 7, 8}};

static LPOLESTR TaskString(const wchar_t* text) {
    const size_t size = (wcslen(text) + 1) * sizeof(wchar_t);
    LPOLESTR copy = static_cast<LPOLESTR>(::CoTaskMemAlloc(size));
    std::memcpy(copy, text, size);
    return copy;
}

struct View : IOleDocumentView {
    STDMETHODIMP QueryInterface(REFIID iid, void** result) override {
        *result = iid == IID_IUnknown || iid == IID_IOleDocumentView ? this : nullptr;
        if (!*result) return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++references; }
    STDMETHODIMP_(ULONG) Release() override { return --references; }
    STDMETHODIMP SetInPlaceSite(IOleInPlaceSite*) override { calls += "site "; return S_OK; }
    STDMETHODIMP GetInPlaceSite(IOleInPlaceSite** site) override { *site = nullptr; return E_NOTIMPL; }
    STDMETHODIMP GetDocument(IUnknown** document) override { *document = nullptr; return E_NOTIMPL; }
    STDMETHODIMP SetRect(LPRECT rect) override { bounds = *rect; calls += "rect "; return S_OK; }
    STDMETHODIMP GetRect(LPRECT) override { return E_NOTIMPL; }
    STDMETHODIMP SetRectComplex(LPRECT, LPRECT, LPRECT, LPRECT) override { return E_NOTIMPL; }
    STDMETHODIMP Show(BOOL show) override { calls += show ? "show " : "hide "; return S_OK; }
    STDMETHODIMP UIActivate(BOOL active) override { calls += active ? "activate " : "deactivate "; return S_OK; }
    STDMETHODIMP Open() override { return E_NOTIMPL; }
    STDMETHODIMP CloseView(DWORD) override { return S_OK; }
    STDMETHODIMP SaveViewState(LPSTREAM) override { return E_NOTIMPL; }
    STDMETHODIMP ApplyViewState(LPSTREAM) override { return E_NOTIMPL; }
    STDMETHODIMP Clone(IOleInPlaceSite*, IOleDocumentView** view) override { *view = nullptr; return E_NOTIMPL; }
    LONG references = 0;
    CRect bounds;
};

struct Object : IOleObject, IOleDocument, IPrint, IOleCommandTarget {
    STDMETHODIMP QueryInterface(REFIID iid, void** result) override {
        *result = nullptr;
        if (iid == IID_IUnknown || iid == IID_IOleObject) *result = static_cast<IOleObject*>(this);
        else if (iid == IID_IOleDocument) *result = static_cast<IOleDocument*>(this);
        else if (iid == IID_IPrint && prints) *result = static_cast<IPrint*>(this);
        else if (iid == IID_IOleCommandTarget && commands) *result = static_cast<IOleCommandTarget*>(this);
        if (!*result) return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++references; }
    STDMETHODIMP_(ULONG) Release() override { return --references; }

    STDMETHODIMP SetClientSite(IOleClientSite*) override { return S_OK; }
    STDMETHODIMP GetClientSite(IOleClientSite** site) override { *site = nullptr; return S_OK; }
    STDMETHODIMP SetHostNames(LPCOLESTR, LPCOLESTR) override { return S_OK; }
    STDMETHODIMP Close(DWORD) override { return S_OK; }
    STDMETHODIMP SetMoniker(DWORD, IMoniker*) override { return S_OK; }
    STDMETHODIMP GetMoniker(DWORD, DWORD, IMoniker**) override { return E_NOTIMPL; }
    STDMETHODIMP InitFromData(IDataObject*, BOOL, DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP GetClipboardData(DWORD, IDataObject**) override { return E_NOTIMPL; }
    STDMETHODIMP DoVerb(LONG, LPMSG, IOleClientSite*, LONG, HWND, LPCRECT) override { return S_OK; }
    STDMETHODIMP EnumVerbs(IEnumOLEVERB** verbs) override { *verbs = nullptr; return E_NOTIMPL; }
    STDMETHODIMP Update() override { return S_OK; }
    STDMETHODIMP IsUpToDate() override { return S_OK; }
    STDMETHODIMP GetUserClassID(CLSID* type) override { *type = CLSID_Object; return S_OK; }
    STDMETHODIMP GetUserType(DWORD form, LPOLESTR* type) override {
        *type = TaskString(form == USERCLASSTYPE_SHORT ? L"Drawing" : L"Technical drawing");
        return S_OK;
    }
    STDMETHODIMP SetExtent(DWORD, SIZEL*) override { return S_OK; }
    STDMETHODIMP GetExtent(DWORD, SIZEL* size) override { size->cx = size->cy = 1000; return S_OK; }
    STDMETHODIMP Advise(IAdviseSink*, DWORD* connection) override { *connection = 0; return E_NOTIMPL; }
    STDMETHODIMP Unadvise(DWORD) override { return S_OK; }
    STDMETHODIMP EnumAdvise(IEnumSTATDATA** data) override { *data = nullptr; return E_NOTIMPL; }
    STDMETHODIMP GetMiscStatus(DWORD, DWORD* status) override { *status = 0; return S_OK; }
    STDMETHODIMP SetColorScheme(LOGPALETTE*) override { return E_NOTIMPL; }

    STDMETHODIMP CreateView(IOleInPlaceSite* site, IStream*, DWORD, IOleDocumentView** result) override {
        calls += site ? "create " : "create-without-site ";
        *result = &view;
        view.AddRef();
        return S_OK;
    }
    STDMETHODIMP GetDocMiscStatus(DWORD* status) override { *status = 0; return S_OK; }
    STDMETHODIMP EnumViews(IEnumOleDocumentViews** all, IOleDocumentView** one) override {
        *all = nullptr;
        *one = nullptr;
        return E_NOTIMPL;
    }

    STDMETHODIMP SetInitialPageNum(LONG) override { return S_OK; }
    STDMETHODIMP GetPageInfo(LONG* first, LONG* count) override {
        if (first) *first = 1;
        if (count) *count = pages;
        return S_OK;
    }
    STDMETHODIMP Print(DWORD flags, DVTARGETDEVICE** device, PAGESET** set, STGMEDIUM*, IContinueCallback*, LONG first,
                       LONG* printed, LONG* last) override {
        ++prints;
        printedFirst = first;
        toFile = (flags & PRINTFLAG_PRINTTOFILE) != 0;
        range = CPoint((*set)->rgPages[0].nFromPage, (*set)->rgPages[0].nToPage);
        const BYTE* bytes = reinterpret_cast<const BYTE*>(*device);
        deviceName = reinterpret_cast<const wchar_t*>(bytes + (*device)->tdDeviceNameOffset);
        if (printed) *printed = pages;
        if (last) *last = first + pages - 1;
        return S_OK;
    }

    STDMETHODIMP QueryStatus(const GUID*, ULONG count, OLECMD* asked, OLECMDTEXT*) override {
        for (ULONG i = 0; i < count; ++i) asked[i].cmdf = status;
        return S_OK;
    }
    STDMETHODIMP Exec(const GUID*, DWORD id, DWORD options, VARIANT*, VARIANT*) override {
        executed = id;
        executeOptions = options;
        return S_OK;
    }

    LONG references = 1, pages = 5, printedFirst = 0;
    int prints = 0;         // 0: no IPrint; else one more than the number of calls
    bool commands = false, toFile = false;
    DWORD status = OLECMDF_SUPPORTED | OLECMDF_ENABLED, executed = 0, executeOptions = 0;
    CPoint range;
    CString deviceName;
    View view;
};

class Document : public COleDocument {
    DECLARE_DYNCREATE(Document)
public:
    void SetFile(LPCTSTR path) { m_strPathName = path; }
};
IMPLEMENT_DYNCREATE(Document, COleDocument)

class ContainerView : public CView {
    DECLARE_DYNCREATE(ContainerView)
public:
    void OnDraw(CDC*) override {}
};
IMPLEMENT_DYNCREATE(ContainerView, CView)

class Item : public COleDocObjectItem {
public:
    Item(COleDocument* document, Object& object) : COleDocObjectItem(document) {
        m_lpObject = &object;
        object.AddRef();
        m_nItemType = OT_EMBEDDED;
        m_nItemState = loadedState;
    }
    // The object is not a complete one, so the item does not close it.
    ~Item() override {
        if (IOleDocumentView* view = m_pActiveView) view->Release();
        if (m_pIPrint) m_pIPrint->Release();
        m_pActiveView = nullptr;
        m_pIPrint = nullptr;
        m_pView = nullptr;
        m_lpObject->Release();
        m_lpObject = nullptr;
        m_nItemState = emptyState;
    }
    void SetView(CView* view) { m_pView = view; }
    void SetLink() { m_nItemType = OT_LINK; }
    BOOL CanPrint() { return SupportsIPrint(); }
    void GetPosition(CRect& rect) { OnGetItemPosition(rect); }
    CMenu* FindHelp(UINT& position) { return GetHelpMenu(position); }
    HRESULT Activate(IOleDocumentView* view) {
        IOleDocumentSite* site = nullptr;
        if (FAILED(ExternalQueryInterface(&IID_IOleDocumentSite, reinterpret_cast<void**>(&site)))) return E_NOINTERFACE;
        const HRESULT result = site->ActivateMe(view);
        site->Release();
        return result;
    }
    void OnChange(OLE_NOTIFICATION code, DWORD) override { if (code == OLE_CHANGED_ASPECT) ++aspectChanges; }
    BOOL ConvertTo(REFCLSID type) override { return type == CLSID_Object; }
    void SetDrawAspect(DVASPECT aspect) override { m_nDrawAspect = aspect; }
    int aspectChanges = 0;
};

static void TestView(Document& document, ContainerView& view) {
    Object object;
    Item item(&document, object);
    item.SetView(&view);
    CRect client, position;
    view.GetClientRect(client);
    item.GetPosition(position);
    CHECK(position == client);
    CHECK(!item.GetActiveView());
    calls.clear();
    CHECK(item.Activate(nullptr) == S_OK && item.GetActiveView() == &object.view && object.view.references == 1);
    CHECK(calls == "create activate rect show " && object.view.bounds == client);
    calls.clear();
    CHECK(item.Activate(nullptr) == S_OK && calls == "activate rect show ");
    View other;
    calls.clear();
    CHECK(item.Activate(&other) == S_OK && item.GetActiveView() == &other);
    CHECK(calls == "site hide deactivate activate rect show ");
    CHECK(object.view.references == 0 && other.references == 1);
}

static void TestCommands(Document& document, ContainerView& view) {
    Object object;
    Item item(&document, object);
    DWORD status = 77;
    CHECK(item.ExecCommand(OLECMDID_COPY) == E_NOTIMPL && item.QueryCommand(OLECMDID_COPY, &status) == E_NOTIMPL && status == 77);
    CPrintInfo info;
    CHECK(COleDocObjectItem::DoDefaultPrinting(&view, &info) == E_NOINTERFACE);
    object.commands = true;
    CHECK(item.ExecCommand(OLECMDID_COPY) == S_OK && object.executed == OLECMDID_COPY);
    CHECK(object.executeOptions == OLECMDEXECOPT_DONTPROMPTUSER);
    CHECK(item.QueryCommand(OLECMDID_COPY, &status) == S_OK && status == object.status);
    CHECK(COleDocObjectItem::DoDefaultPrinting(&view, &info) == S_OK && object.executed == OLECMDID_PRINT);
    CHECK(object.executeOptions == OLECMDEXECOPT_PROMPTUSER);
    object.status = OLECMDF_SUPPORTED;
    object.executed = 0;
    CHECK(COleDocObjectItem::DoDefaultPrinting(&view, &info) == S_OK && object.executed == 0);
}

static void SetPrinter(PRINTDLG& dialog) {
    static const wchar_t names[] = L"driver\0device\0port";
    constexpr WORD first = sizeof(DEVNAMES) / sizeof(wchar_t);
    dialog.hDevNames = ::GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, sizeof(DEVNAMES) + sizeof(names));
    DEVNAMES* offsets = static_cast<DEVNAMES*>(::GlobalLock(dialog.hDevNames));
    offsets->wDriverOffset = first;
    offsets->wDeviceOffset = first + 7;
    offsets->wOutputOffset = first + 14;
    std::memcpy(offsets + 1, names, sizeof(names));
    ::GlobalUnlock(dialog.hDevNames);
    dialog.hDevMode = ::GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, sizeof(DEVMODE));
    DEVMODE* mode = static_cast<DEVMODE*>(::GlobalLock(dialog.hDevMode));
    mode->dmSize = sizeof(DEVMODE);
    ::GlobalUnlock(dialog.hDevMode);
}

static void TestPrinting(Document& document, ContainerView& view) {
    Object first, second;
    first.prints = second.prints = 1;
    second.pages = 9;
    Item one(&document, first), two(&document, second);
    LONG start = 0, count = 0;
    CHECK(two.CanPrint() && two.GetPageCount(&start, &count) && start == 1 && count == 9);
    CPrintInfo info;
    SetPrinter(info.m_pPD->m_pd);
    info.SetMaxPage(3);
    // Nothing is active, so only the call for all objects changes something.
    CHECK(COleDocObjectItem::OnPreparePrinting(&view, &info, FALSE) && !info.m_bDocObject && info.GetMaxPage() == 3);
    CHECK(COleDocObjectItem::OnPreparePrinting(&view, &info) && info.m_bDocObject && info.GetMaxPage() == 3 + 5 + 9);
    CHECK((info.m_pPD->m_pd.Flags & PD_NOPAGENUMS) != 0);
    info.m_nCurPage = 4;
    info.m_pPD->m_pd.nFromPage = 2;
    info.m_pPD->m_pd.nToPage = 6;
    info.m_pPD->m_pd.Flags |= PD_PRINTTOFILE;
    COleDocObjectItem::OnPrint(&view, &info);
    CHECK(first.prints == 2 && second.prints == 2 && first.printedFirst == 4 && first.toFile);
    CHECK(first.range == CPoint(2, 6) && first.deviceName == L"device");

    two.SetView(&view);
    info.m_bDocObject = FALSE;
    info.SetMaxPage(0xffff);
    CHECK(COleDocObjectItem::OnPreparePrinting(&view, &info, FALSE) && info.m_bDocObject && info.GetMaxPage() == 9);
    COleDocObjectItem::OnPrint(&view, &info, FALSE);
    CHECK(first.prints == 2 && second.prints == 3);
}

static void TestHelpMenu(Document& document, ContainerView& view, CFrameWnd& frame) {
    CMenu bar;
    bar.CreateMenu();
    HMENU file = ::CreatePopupMenu(), help = ::CreatePopupMenu();
    ::AppendMenuW(help, MF_STRING, 100, L"About");
    bar.AppendMenu(MF_POPUP, reinterpret_cast<UINT_PTR>(file), L"&File");
    bar.AppendMenu(MF_POPUP, reinterpret_cast<UINT_PTR>(help), L"&Help");
    Object object;
    {
        Item item(&document, object);
        item.SetView(&view);
        UINT position = 77;
        CHECK(!item.FindHelp(position) && position == 77);
        frame.m_hMenuDefault = bar.m_hMenu;
        CMenu* found = item.FindHelp(position);
        CHECK(found && found->m_hMenu == bar.m_hMenu && position == 1);
        // The document has no menu for objects, so there is nothing to merge.
        CMenu shared;
        shared.CreateMenu();
        OLEMENUGROUPWIDTHS widths = {{0, 0, 0, 0, 0, 0}};
        item.OnInsertMenus(&shared, &widths);
        CHECK(shared.GetMenuItemCount() == 0 && widths.width[0] == 1 && widths.width[5] == 0);
        item.OnRemoveMenus(&shared);
        CHECK(shared.GetMenuItemCount() == 0);
    }
    CHECK(::IsMenu(help) && ::GetMenuItemCount(help) == 1);
    frame.m_hMenuDefault = nullptr;
}

class Properties : public COlePropertiesDialog {
public:
    explicit Properties(COleClientItem* item) : COlePropertiesDialog(item, 20, 300) {}
    BOOL OnApplyScale(COleClientItem* item, int percent, BOOL relative) override {
        scaled = item;
        scale = percent;
        relativeToOriginal = relative;
        return TRUE;
    }
    COleClientItem* scaled = nullptr;
    int scale = 0;
    BOOL relativeToOriginal = FALSE;
};

static void TestProperties(Document& document) {
    Object object, another;
    Item first(&document, another), item(&document, object);
    Properties dialog(&item);
    CHECK(dialog.m_op.cbStruct == sizeof(dialog.m_op) && dialog.m_op.dwObject == 2 && dialog.m_pDoc == &document);
    CHECK(dialog.m_op.lpPS == &dialog.m_psh && dialog.m_op.lpGP == &dialog.m_gp && dialog.m_op.lpVP == &dialog.m_vp);
    CHECK(!dialog.m_op.lpLP && !(dialog.m_op.dwFlags & OPF_OBJECTISLINK));
    CHECK(dialog.m_vp.nScaleMin == 20 && dialog.m_vp.nScaleMax == 300);
    CHECK(static_cast<int>(dialog.GetLastError()) == -1);

    IOleUIObjInfo* info = dialog.m_op.lpObjInfo;
    LPTSTR type = nullptr, shortType = nullptr;
    CHECK(info->GetObjectInfo(dialog.m_op.dwObject, nullptr, nullptr, &type, &shortType, nullptr) == S_OK);
    CHECK(type && CString(type) == L"Technical drawing" && shortType && CString(shortType) == L"Drawing");
    ::CoTaskMemFree(type);
    ::CoTaskMemFree(shortType);
    LPTSTR location = nullptr;
    CHECK(info->GetObjectInfo(2, nullptr, nullptr, nullptr, nullptr, &location) == S_OK);
    CHECK(location && CString(location) == document.GetPathName());
    ::CoTaskMemFree(location);

    CHECK(info->ConvertObject(2, CLSID_Object) == S_OK);
    DWORD aspect = 0;
    int scale = 0;
    CHECK(info->GetViewInfo(2, nullptr, &aspect, &scale) == S_OK && aspect == DVASPECT_CONTENT && scale == 100);
    CHECK(info->SetViewInfo(2, nullptr, DVASPECT_ICON, 50, FALSE) == S_OK);
    CHECK(item.GetDrawAspect() == DVASPECT_ICON && item.aspectChanges == 1);
    CHECK(dialog.scaled == &item && dialog.scale == 100 && dialog.relativeToOriginal);
    CHECK(info->SetViewInfo(2, nullptr, static_cast<DWORD>(-1), 50, FALSE) == S_OK);
    CHECK(dialog.scale == 50 && !dialog.relativeToOriginal && item.aspectChanges == 1);
    dialog.scaled = nullptr;
    CHECK(info->SetViewInfo(2, nullptr, static_cast<DWORD>(-1), -1, FALSE) == S_OK && !dialog.scaled);

    item.SetLink();
    Properties link(&item);
    CHECK((link.m_op.dwFlags & OPF_OBJECTISLINK) != 0 && link.m_op.lpLP == &link.m_lp && link.m_op.lpLinkInfo);
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0) || !AfxOleInit()) {
        std::printf("no start\n");
        return 1;
    }
    CWinApp application;
    CFrameWnd* frame = new CFrameWnd;
    CHECK(frame->Create(nullptr, L"Container", WS_OVERLAPPEDWINDOW, CRect(0, 0, 300, 200)));
    ContainerView* view = new ContainerView;
    CHECK(view->Create(nullptr, nullptr, WS_CHILD | WS_VISIBLE, CRect(5, 6, 105, 86), frame, 3));
    Document* document = new Document;
    document->m_bAutoDelete = FALSE;
    document->SetFile(L"c:\\folder\\container.doc");
    document->AddView(view);
    CMultiDocTemplate* type = new CMultiDocTemplate(129, RUNTIME_CLASS(Document), RUNTIME_CLASS(CFrameWnd),
                                                    RUNTIME_CLASS(ContainerView));
    type->AddDocument(document);

    TestView(*document, *view);
    TestCommands(*document, *view);
    TestPrinting(*document, *view);
    TestHelpMenu(*document, *view, *frame);
    TestProperties(*document);

    frame->DestroyWindow();         // the view goes with it
    delete document;
    delete type;
    std::printf(failures ? "%d failures\n" : "ole document objects: passed\n", failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
