#include "ole_test_control.h"
#include <msdatsrc.h>
#include <cstring>
#include <cstring>
#include <cstdio>
#include <dbghelp.h>
namespace diag {
inline LONG CALLBACK Report(EXCEPTION_POINTERS* info) {
    if (info->ExceptionRecord->ExceptionCode != 0xc0000005) return 0;
    void* frames[40]; const int count = ::CaptureStackBackTrace(0, 40, frames, nullptr);
    std::printf("DIAG crash at %p kind %llx address %llx\n", info->ExceptionRecord->ExceptionAddress, (unsigned long long)info->ExceptionRecord->ExceptionInformation[0], (unsigned long long)info->ExceptionRecord->ExceptionInformation[1]);
    for (int i = 0; i < count; ++i) { HMODULE m = nullptr; char name[MAX_PATH] = ""; ::GetModuleHandleExA(6, (LPCSTR)frames[i], &m); ::GetModuleFileNameA(m, name, MAX_PATH); const char* s = std::strrchr(name, '\\'); std::printf("DIAG   %s+%llx\n", s ? s + 1 : name, (unsigned long long)((char*)frames[i] - (char*)m)); }
    std::fflush(stdout); return 0;
}
struct Install { Install() { ::AddVectoredExceptionHandler(1, Report); } }; inline Install install;
}


namespace {

struct SourceWindow : CWnd {
    void setSite(COleControlSite* site) { m_pCtrlSite = site; }
};

struct Site : COleControlSite {
    Site(COleControlContainer* parent, Control& object) : COleControlSite(parent) {
        m_pObject = &object;
        object.AddRef();
    }
    HRESULT changed(DISPID id) {
        IPropertyNotifySink* sink = &m_xPropertyNotifySink;
        return sink->OnChanged(id);
    }
    HRESULT cursor(DISPID id, ICursor** output, void** reserved) {
        IBoundObjectSite* sink = &m_xBoundObjectSite;
        return sink->GetCursor(id, output, reserved);
    }
    HRESULT notify(BOOL before) {
        INotifyDBEvents* sink = &m_xNotifyDBEvents;
        DBNOTIFYREASON reason{};
        reason.dwReason = 1;
        return before ? sink->OKToDo(1, 1, &reason) : sink->SyncAfter(1, 1, &reason);
    }
    IRowsetNotify* rowSink() { return &m_xRowsetNotify; }
};

constexpr GUID cursorId = {0x9f6aa700,0xd188,0x11cd,{0xad,0x48,0,0xaa,0,0x3c,0x9c,0xb6}};
constexpr GUID moveId = {0xacff0690,0xd188,0x11cd,{0xad,0x48,0,0xaa,0,0x3c,0x9c,0xb6}};
constexpr GUID editId = {0xd14216a0,0xd188,0x11cd,{0xad,0x48,0,0xaa,0,0x3c,0x9c,0xb6}};
struct __declspec(uuid("1AB42240-8C70-11CE-9421-00AA0062BE57")) DataControl : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Cancel() = 0;
    virtual HRESULT STDMETHODCALLTYPE Update() = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateCursor(ICursor**) = 0;
};

// One metadata record and one editable row. Using the SDK's cursor types
// catches mismatched field widths, offsets and vtable slots on x64.
struct LegacyRows final : DataControl, ICursorMove, ICursorUpdateARow {
    LONG refs = 1;
    LONG number = 123;
    int reads = 0, writes = 0, commits = 0;
    bool edit = false;
    DBCOLUMNBINDING columns[2]{};
    ULONG_PTR rowLength = 0;

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        *out = nullptr;
        if (id == IID_IUnknown || id == __uuidof(DataControl)) *out = static_cast<DataControl*>(this);
        if (id == cursorId || id == moveId) *out = static_cast<ICursorMove*>(this);
        if (id == editId) *out = static_cast<ICursorUpdateARow*>(this);
        if (!*out) return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { CHECK(refs > 1); return --refs; }
    HRESULT STDMETHODCALLTYPE CreateCursor(ICursor** cursor) override {
        *cursor = static_cast<ICursorMove*>(this);
        AddRef();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetColumnsCursor(REFIID id, IUnknown** output, ULONG_PTR* count) override {
        *count = 1;
        return QueryInterface(id, reinterpret_cast<void**>(output));
    }
    HRESULT STDMETHODCALLTYPE SetBindings(ULONG_PTR count, DBCOLUMNBINDING* bindings,
                                            ULONG_PTR size, DWORD) override {
        if (count > 2) return E_INVALIDARG;
        rowLength = size;
        for (ULONG_PTR i = 0; i != count; ++i) columns[i] = bindings[i];
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetBindings(ULONG_PTR*, DBCOLUMNBINDING**, ULONG_PTR*) override {
        return E_NOTIMPL;
    }
    HRESULT STDMETHODCALLTYPE GetNextRows(LARGE_INTEGER, DBFETCHROWS* fetch) override {
        CHECK(fetch->cRowsRequested == 1 && fetch->dwFlags == DBROWFETCH_CALLEEALLOCATES);
        CHECK(columns[0].columnID.lNumber == 7 && columns[1].columnID.lNumber == 16);
        auto* data = static_cast<BYTE*>(::CoTaskMemAlloc(rowLength));
        std::memset(data, 0, rowLength);
        auto* id = reinterpret_cast<DBCOLUMNID*>(data + columns[0].obData);
        id->dwKind = DBCOLKIND_GUID_NUMBER;
        id->lNumber = 12;
        auto* name = static_cast<char*>(::CoTaskMemAlloc(7));
        std::memcpy(name, "Amount", 7);
        *reinterpret_cast<char**>(data + columns[1].obData) = name;
        fetch->pData = data;
        fetch->pVarData = name;
        fetch->cbVarData = 7;
        fetch->cRowsReturned = 1;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Requery() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE Move(ULONG length, void* bookmark, LARGE_INTEGER skip, DBFETCHROWS* fetch) override {
        CHECK(length == 1 && *static_cast<BYTE*>(bookmark) == 1 && !skip.QuadPart);
        if (!fetch || !fetch->pData || !rowLength) return S_FALSE;
        CHECK(columns[0].columnID.lNumber == 12 && columns[0].dwBinding == DBBINDING_VARIANT);
        auto* value = reinterpret_cast<VARIANT*>(static_cast<BYTE*>(fetch->pData) + columns[0].obData);
        value->vt = VT_I4;
        value->lVal = number;
        ++reads;
        fetch->cRowsReturned = 1;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetBookmark(DBCOLUMNID*, ULONG, ULONG*, void*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Clone(DWORD, REFIID, IUnknown**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE BeginUpdate(DWORD) override { edit = true; return S_OK; }
    HRESULT STDMETHODCALLTYPE SetColumn(DBCOLUMNID* id, DBBINDPARAMS* params) override {
        CHECK(id->lNumber == 12);
        auto* value = static_cast<VARIANT*>(params->pData);
        CHECK(value && value->vt == VT_I4);
        number = value->lVal;
        ++writes;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetColumn(DBCOLUMNID*, DBBINDPARAMS*, DWORD*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetEditMode(DWORD* mode) override {
        *mode = edit ? DBEDITMODE_UPDATE : DBEDITMODE_NONE;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Update(DBCOLUMNID*, ULONG*, void**) override {
        edit = false;
        ++commits;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Update() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE Cancel() override { edit = false; return S_OK; }
    HRESULT STDMETHODCALLTYPE Delete() override { return E_NOTIMPL; }
};

struct Rows final : DataSource, IRowPosition, IRowset, IColumnsInfo, IAccessor, IRowsetChange {
    LONG refs = 1;
    LONG number = 131;
    int reads = 0, writes = 0, accessors = 0, positionRefs = 0;
    HROW row = 19;
    DBBINDING binding{};

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        *out = nullptr;
        if (id == IID_IUnknown || id == __uuidof(DataSource)) *out = static_cast<DataSource*>(this);
        if (id == __uuidof(IRowPosition)) *out = static_cast<IRowPosition*>(this);
        if (id == __uuidof(IRowset)) *out = static_cast<IRowset*>(this);
        if (id == __uuidof(IColumnsInfo)) *out = static_cast<IColumnsInfo*>(this);
        if (id == __uuidof(IAccessor)) *out = static_cast<IAccessor*>(this);
        if (id == __uuidof(IRowsetChange)) *out = static_cast<IRowsetChange*>(this);
        if (!*out) return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { CHECK(refs > 1); return --refs; }
    HRESULT STDMETHODCALLTYPE getDataMember(DataMember, REFIID id, IUnknown** output) override {
        return QueryInterface(id, reinterpret_cast<void**>(output));
    }
    HRESULT STDMETHODCALLTYPE getDataMemberName(long, DataMember*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE getDataMemberCount(long* count) override { *count = 1; return S_OK; }
    HRESULT STDMETHODCALLTYPE addDataSourceListener(DataSourceListener*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE removeDataSourceListener(DataSourceListener*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetRowPosition(HCHAPTER* chapter, HROW* output, DBPOSITIONFLAGS* flags) override {
        if (chapter) *chapter = DB_NULL_HCHAPTER;
        if (flags) *flags = DBPOSITION_OK;
        *output = row;
        ++positionRefs;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetRowset(REFIID id, IUnknown** output) override {
        return QueryInterface(id, reinterpret_cast<void**>(output));
    }
    HRESULT STDMETHODCALLTYPE ClearRowPosition() override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Initialize(IUnknown*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetRowPosition(HCHAPTER, HROW, DBPOSITIONFLAGS) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetColumnInfo(DBORDINAL* count, DBCOLUMNINFO** info, OLECHAR** names) override {
        *count = 1;
        *info = static_cast<DBCOLUMNINFO*>(::CoTaskMemAlloc(sizeof(DBCOLUMNINFO)));
        *names = static_cast<WCHAR*>(::CoTaskMemAlloc(sizeof(L"Amount")));
        std::memcpy(*names, L"Amount", sizeof(L"Amount"));
        **info = {};
        auto& col = **info;
        col.pwszName = *names;
        col.iOrdinal = 1;
        col.dwFlags = DBCOLUMNFLAGS_WRITE | DBCOLUMNFLAGS_ISFIXEDLENGTH;
        col.ulColumnSize = sizeof(LONG);
        col.wType = DBTYPE_I4;
        col.columnid.eKind = DBKIND_NAME;
        col.columnid.uName.pwszName = *names;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE MapColumnIDs(DBORDINAL, const DBID*, DBORDINAL*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateAccessor(DBACCESSORFLAGS, DBCOUNTITEM count, const DBBINDING* columns,
                                              DBLENGTH, HACCESSOR* output, DBBINDSTATUS* status) override {
        // The SDK also asks for a value-only update accessor. The only
        // writable field in this provider is the I4 at offset zero.
        if (count == 1 && columns && columns->dwPart == DBPART_VALUE) {
            if (status) *status = DBBINDSTATUS_OK;
            *output = 24;
            return S_OK;
        }
        if (count != 1 || !columns || columns->iOrdinal != 1) {
            if (status && count) *status = DBBINDSTATUS_BADORDINAL;
            *output = DB_NULL_HACCESSOR;
            return E_INVALIDARG;
        }
        if (columns->wType != DBTYPE_I4 && columns->wType != DBTYPE_VARIANT)
            return E_INVALIDARG;
        if (status) *status = DBBINDSTATUS_OK;
        binding = columns[0];
        *output = 23;
        ++accessors;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE AddRefAccessor(HACCESSOR handle, DBREFCOUNT* refs) override {
        if (handle != 23) return E_INVALIDARG;
        ++accessors;
        if (refs) *refs = accessors;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetBindings(HACCESSOR handle, DBACCESSORFLAGS* flags, DBCOUNTITEM* count,
                                          DBBINDING** columns) override {
        if (handle != 23) return E_INVALIDARG;
        *flags = DBACCESSOR_ROWDATA;
        *count = 1;
        *columns = static_cast<DBBINDING*>(::CoTaskMemAlloc(sizeof(binding)));
        **columns = binding;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE ReleaseAccessor(HACCESSOR handle, DBREFCOUNT*) override {
        if (handle == 23) --accessors;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE AddRefRows(DBCOUNTITEM count, const HROW*, DBREFCOUNT*, DBROWSTATUS*) override {
        positionRefs += static_cast<int>(count);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetData(HROW handle, HACCESSOR accessor, void* buffer) override {
        CHECK(handle == row && accessor == 23);
        auto* data = static_cast<BYTE*>(buffer);
        if (binding.dwPart & DBPART_STATUS)
            *reinterpret_cast<DBSTATUS*>(data + binding.obStatus) = DBSTATUS_S_OK;
        if (binding.dwPart & DBPART_LENGTH)
            *reinterpret_cast<DBLENGTH*>(data + binding.obLength) = sizeof(LONG);
        if (binding.wType == DBTYPE_VARIANT) {
            auto* value = reinterpret_cast<VARIANT*>(data + binding.obValue);
            value->vt = VT_I4;
            value->lVal = number;
        } else *reinterpret_cast<LONG*>(data + binding.obValue) = number;
        ++reads;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetNextRows(HCHAPTER, DBROWOFFSET, DBROWCOUNT, DBCOUNTITEM*, HROW**) override {
        return E_NOTIMPL;
    }
    HRESULT STDMETHODCALLTYPE ReleaseRows(DBCOUNTITEM count, const HROW*, DBROWOPTIONS*,
                                          DBREFCOUNT*, DBROWSTATUS*) override {
        positionRefs -= static_cast<int>(count);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE RestartPosition(HCHAPTER) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE DeleteRows(HCHAPTER, DBCOUNTITEM, const HROW*, DBROWSTATUS*) override {
        return E_NOTIMPL;
    }
    HRESULT STDMETHODCALLTYPE SetData(HROW handle, HACCESSOR accessor, void* buffer) override {
        CHECK(handle == row && (accessor == 23 || accessor == 24));
        auto* data = static_cast<BYTE*>(buffer);
        if (accessor == 23) data += binding.obValue;
        number = accessor == 23 && binding.wType == DBTYPE_VARIANT
            ? reinterpret_cast<VARIANT*>(data)->lVal : *reinterpret_cast<LONG*>(data);
        ++writes;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE InsertRow(HCHAPTER, HACCESSOR, void*, HROW*) override { return E_NOTIMPL; }
};

void testRowset(Host& host, SourceWindow& wrapper) {
    Rows provider;
    Control object, display;
    object.provider = static_cast<DataSource*>(&provider);
    {
        Site source(host.GetControlContainer(), object);
        Site client(host.GetControlContainer(), display);
        source.m_pWndCtrl = &wrapper;
        wrapper.setSite(&source);
        client.BindDefaultProperty(444, VT_I4, L"Amount", &wrapper);
        CHECK(source.m_pDataSourceControl && client.m_pDSCSite == &source);
        auto* sink = source.rowSink();
        IRowset* rows = &provider;
        // A consumer may already own the current row through IRowPosition.
        // Otherwise the activation callback supplies its first reference.
        if (!provider.positionRefs) ++provider.positionRefs;
        CHECK(SUCCEEDED(sink->OnRowChange(rows, 1, &provider.row, DBREASON_ROW_ACTIVATE,
                                          DBEVENTPHASE_DIDEVENT, FALSE)));
        CHECK(provider.reads && display.number == provider.number);
        provider.number = 529;
        DBORDINAL column = 1;
        CHECK(SUCCEEDED(sink->OnFieldChange(rows, provider.row, 1, &column, DBREASON_COLUMN_SET,
                                            DBEVENTPHASE_DIDEVENT, FALSE)));
        CHECK(display.number == 529);
        display.number = 871;
        CHECK(SUCCEEDED(client.changed(444)));
        CHECK(client.m_bIsDirty);
        CHECK(SUCCEEDED(sink->OnRowChange(rows, 1, &provider.row, DBREASON_ROW_UPDATE,
                                          DBEVENTPHASE_ABOUTTODO, FALSE)));
        CHECK(provider.writes && provider.number == 871 && !client.m_bIsDirty);
        client.BindDefaultProperty(444, VT_I4, nullptr, nullptr);
        source.m_pWndCtrl = nullptr;
        wrapper.setSite(nullptr);
    }
    CHECK(object.refs == 1 && display.refs == 1);
    CHECK(provider.refs == 1 && !provider.accessors);
    CHECK(!provider.positionRefs);
}

struct Manager : COccManager {
    using COccManager::CreateDlgControl;
    using COccManager::BindControls;
};

struct Consumer final : IBoundObject {
    int notifications = 0;
    ULONG refs = 1;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        constexpr GUID consumerId = {0x9bfbbc00,0xeff1,0x101a,{0x84,0xed,0,0xaa,0,0x34,0x1d,7}};
        *out = nullptr;
        if (id != IID_IUnknown && id != consumerId) return E_NOINTERFACE;
        *out = static_cast<IBoundObject*>(this);
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { return --refs; }
    HRESULT STDMETHODCALLTYPE OnSourceChanged(DISPID id, BOOL bound, BOOL* transfers) override {
        CHECK(id == 445);
        if (bound) ++notifications;
        *transfers = FALSE;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE IsDirty(DISPID) override { return S_FALSE; }
};

struct BindingFactory : IControlSiteFactory {
    Control object;
    COleControlSite* CreateSite(COleControlContainer* parent, const CControlCreationInfo&) override {
        return new Site(parent, object);
    }
};

void testResource(Host& host, SourceWindow& wrapper) {
#pragma pack(push, 1)
    struct {
        DLGITEMTEMPLATE item;
        WCHAR name[39];
        WORD title;
        WORD bytes;
    } control{{WS_CHILD | WS_VISIBLE, 0, 0, 0, 32, 12, 405},
              L"{00000000-0000-0000-0000-000000000000}"};
    struct {
        DWORD license;
        DWORD bytes;
        DWORD reserved[2];
        DWORD property;
        WORD propertySource;
        DWORD tag;
        WORD id;
        DISPID dispatch;
        DWORD type;
        DWORD padding[2];
        char field[7];
        LONG marker;
    } init{0, 47, {}, 445, 301, 0x80010001, 301, 444, VT_I4, {}, "Amount", 0x1432};
#pragma pack(pop)
    Manager manager;
    Consumer consumer;
    BindingFactory factory;
    factory.object.provider = &consumer;
    LegacyRows provider;
    Control object;
    object.provider = static_cast<DataControl*>(&provider);
    auto* container = host.GetControlContainer();
    Site source(container, object);
    source.m_nID = 301;
    source.m_pWndCtrl = &wrapper;
    wrapper.setSite(&source);
    COleControlSiteOrWnd record(&source);
    auto position = container->m_listSitesOrWnds.AddTail(&record);
    AfxRegisterSiteFactory(&factory);
    HWND window = nullptr;
    CHECK(manager.CreateDlgControl(&host, nullptr, FALSE, &control.item, 0x37a,
          reinterpret_cast<BYTE*>(&init), sizeof(init), &window));
    auto* client = container->FindItem(405);
    CHECK(client && factory.object.loads == 1 && factory.object.number == init.marker);
    if (client) {
        CHECK(client->m_ctlidRowSource == 301 && client->m_defdispid == 444);
        CHECK(client->m_dwType == VT_I4 && client->m_strDataField == L"Amount");
        manager.BindControls(&host);
        CHECK(client->m_pDSCSite == &source);
        CHECK(client->m_pBindings && consumer.notifications == 1);
        CHECK(factory.object.number == provider.number && provider.reads > 0);
        CHECK(client->DestroyControl());
    }
    CHECK(consumer.refs == 1);
    CHECK(AfxUnregisterSiteFactory(&factory));
    container->m_listSitesOrWnds.RemoveAt(position);
    record.m_pSite = nullptr;
    source.m_pWndCtrl = nullptr;
    wrapper.setSite(nullptr);
}

void testLegacy(Host& host, SourceWindow& wrapper) {
    LegacyRows provider;
    Control object, display;
    object.provider = static_cast<DataControl*>(&provider);
    {
        Site source(host.GetControlContainer(), object);
        Site client(host.GetControlContainer(), display);
        source.m_pWndCtrl = &wrapper;
        wrapper.setSite(&source);
        client.BindDefaultProperty(444, VT_I4, L"Amount", &wrapper);
        CHECK(source.m_pDataSourceControl && client.m_pDSCSite == &source);
        CHECK(display.number == provider.number && provider.reads > 0);
        provider.number = 581;
        CHECK(SUCCEEDED(source.notify(FALSE)));
        CHECK(display.number == 581);
        display.number = 927;
        CHECK(SUCCEEDED(client.changed(444)));
        CHECK(client.m_bIsDirty);
        CHECK(SUCCEEDED(source.notify(TRUE)));
        CHECK(provider.number == 927 && provider.writes && !client.m_bIsDirty);
        client.BindProperty(445, &wrapper);
        CHECK(client.m_pBindings);
        ICursor* cursor = nullptr;
        void* reserved = &client;
        CHECK(client.cursor(445, &cursor, &reserved) == S_OK);
        CHECK(!reserved && cursor == static_cast<ICursorMove*>(&provider));
        if (cursor) cursor->Release();
        client.BindProperty(445, nullptr);
        CHECK(!client.m_pBindings);
        client.BindDefaultProperty(444, VT_I4, nullptr, nullptr);
        CHECK(!client.m_pDSCSite);
        source.m_pWndCtrl = nullptr;
        wrapper.setSite(nullptr);
    }
    CHECK(object.refs == 1 && display.refs == 1 && provider.refs == 1);
}
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0) || !AfxOleInit())
        return 2;
    AfxEnableControlContainer();
    {
        Host host;
        SourceWindow wrapper;
        HWND hwnd = ::CreateWindowW(L"STATIC", L"Binding", WS_POPUP | WS_VISIBLE, 0, 0, 200, 150,
                                     nullptr, nullptr, nullptr, nullptr);
        HWND child = ::CreateWindowW(L"STATIC", L"Source", WS_CHILD, 0, 0, 50, 20, hwnd,
                                      reinterpret_cast<HMENU>(301), nullptr, nullptr);
        CHECK(hwnd && child);
        if (!hwnd || !child) return 2;
        CHECK(host.Attach(hwnd));
        CHECK(wrapper.Attach(child));
        CHECK(host.InitControlContainer());
        testLegacy(host, wrapper);
        testRowset(host, wrapper);
        testResource(host, wrapper);
        wrapper.Detach();
        host.Detach();
        ::DestroyWindow(hwnd);
    }
    AfxOleTerm(FALSE);
    if (!failures) std::puts("OLE binding tests passed");
    return failures ? 1 : 0;
}
