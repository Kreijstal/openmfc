#include "detail/OleDataBinding.h"
#include "detail/OleSiteParts.h"
#include "detail/OleStorage.h"
#include <msdatsrc.h>
#include <oledberr.h>
#include <cwchar>
#include <cstring>
#include <vector>

namespace openmfc::detail::binding {

// ActiveX data controls can provide either an OLE DB row position or the
// earlier VB data-control cursor. These interfaces predate the system OLE DB
// headers and have different binding and bookmark formats.
struct CursorBinding {
    tagDBCOLUMNID id;
    ULONG offset;
    ULONG size;
    ULONG lengthOffset;
    ULONG infoOffset;
    DWORD binding;
    DWORD type;
};
struct Fetch {
    ULONG_PTR requested;
    DWORD flags;
    void* data;
    void* variable;
    ULONG_PTR bytes;
    ULONG_PTR returned;
};
struct BindParams {
    ULONG size;
    DWORD binding;
    DWORD type;
    ULONG bytes;
    DWORD info;
    void* data;
};
static_assert(sizeof(CursorBinding) == 56 && sizeof(Fetch) == 48 && sizeof(BindParams) == 32);

struct __declspec(uuid("9F6AA700-D188-11CD-AD48-00AA003C9CB6")) Cursor : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetColumnsCursor(REFIID, IUnknown**, ULONG_PTR*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetBindings(ULONG_PTR, CursorBinding*, ULONG_PTR, DWORD) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetBindings(ULONG_PTR*, CursorBinding**, ULONG_PTR*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetNextRows(LARGE_INTEGER, Fetch*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Requery() = 0;
};
struct __declspec(uuid("ACFF0690-D188-11CD-AD48-00AA003C9CB6")) CursorMove : Cursor {
    virtual HRESULT STDMETHODCALLTYPE Move(ULONG, void*, LARGE_INTEGER, Fetch*) = 0;
};
struct __declspec(uuid("D14216A0-D188-11CD-AD48-00AA003C9CB6")) CursorUpdate : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE BeginUpdate(DWORD) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetColumn(tagDBCOLUMNID*, BindParams*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetColumn(tagDBCOLUMNID*, BindParams*, DWORD*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetEditMode(DWORD*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Update(tagDBCOLUMNID*, ULONG*, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Cancel() = 0;
};
struct __declspec(uuid("1AB42240-8C70-11CE-9421-00AA0062BE57")) VBDataSource : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Cancel() = 0;
    virtual HRESULT STDMETHODCALLTYPE Update() = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateCursor(Cursor**) = 0;
};

constexpr DWORD ByName = 2, GuidNumber = 1, GuidName = 0;
constexpr DWORD CursorColumnID = 507, CursorAnyVariant = 511, BindVariant = 1;
constexpr GUID ColumnGuid = {0xfe284700,0xd188,0x11cd,{0xad,0x48,0,0xaa,0,0x3c,0x9c,0xb6}};
constexpr DWORD NoOffset = MAXDWORD;

struct Column {
    tagDBCOLUMNID id{};
    CString name;
    DBORDINAL ordinal = 0;
    INT_PTR binding = -1;
    CPtrList* clients = nullptr;
    ~Column() {
        delete clients;
        if (id.kind == ByName || id.kind == GuidName) ::CoTaskMemFree(id.name);
    }
};
static_assert(offsetof(Column, clients) == 0x38);

struct Rowset {
    storage::Owner<IRowset> rows;
    storage::Owner<IAccessor> accessors;
    storage::Owner<IRowsetChange> change;
    HROW row = DB_NULL_HROW;
    bool ownsRow = false;

    void ReleaseRow() {
        if (ownsRow && row != DB_NULL_HROW) rows->ReleaseRows(1, &row, nullptr, nullptr, nullptr);
        ownsRow = false;
        row = DB_NULL_HROW;
    }
    ~Rowset() { ReleaseRow(); }
};
struct BoundValue {
    DBSTATUS status = DBSTATUS_S_OK;
    COleVariant value;
};

struct UpdateGuard {
    BOOL& flag;
    BOOL saved;
    explicit UpdateGuard(BOOL& busy) : flag(busy), saved(busy) { flag = TRUE; }
    ~UpdateGuard() { flag = saved; }
};

template<class T> void Release(T*& ptr) {
    auto* value = ptr;
    ptr = nullptr;
    if (value) value->Release();
}

void Subscribe(IUnknown* object, REFIID iid, IUnknown* sink, DWORD& cookie) {
    auto container = storage::Query<IConnectionPointContainer>(object);
    if (!container) return;
    IConnectionPoint* point = nullptr;
    if (FAILED(container->FindConnectionPoint(iid, &point)) || !point) return;
    if (sink && !cookie) point->Advise(sink, &cookie);
    else if (!sink && cookie) {
        const auto old = cookie;
        cookie = 0;
        point->Unadvise(old);
    }
    point->Release();
}

} // namespace openmfc::detail::binding

using namespace openmfc::detail::binding;
using namespace openmfc::detail::storage;
using namespace openmfc::detail::olecore;

CDataSourceControl::CDataSourceControl(COleControlSite* site) : m_pClientSite(site) {}

CDataSourceControl::~CDataSourceControl() {
    Disconnect();
}

void CDataSourceControl::ClearBindings() {
    if (m_pDynamicAccessor) {
        for (INT_PTR i = 0; i < m_nBindings; ++i)
            if (m_pDynamicAccessor[i])
                m_pRowset->accessors->ReleaseAccessor(m_pDynamicAccessor[i], nullptr);
    }
    if (m_pValues) {
        for (INT_PTR i = 0; i < m_nBindings; ++i) ::VariantClear(&m_pValues[i]);
    }
    delete[] m_pValues;
    delete[] m_pColumnBindings;
    delete[] m_pDynamicAccessor;
    m_pValues = nullptr;
    m_pColumnBindings = nullptr;
    m_pDynamicAccessor = nullptr;
    m_nBindings = 0;
}

void CDataSourceControl::ClearColumns() {
    ClearBindings();
    for (INT_PTR i = 0; i < m_nColumns; ++i) {
        auto* clients = m_pMetaRowData[i].clients;
        if (!clients) continue;
        while (!clients->IsEmpty()) {
            auto* client = static_cast<COleControlSite*>(clients->RemoveHead());
            if (client->m_pDSCSite == m_pClientSite)
                client->m_pDSCSite = nullptr;
        }
    }
    delete[] m_pMetaRowData;
    m_pMetaRowData = nullptr;
    m_nColumns = 0;
    ::CoTaskMemFree(m_pVarData);
    m_pVarData = nullptr;
}

void CDataSourceControl::Disconnect() {
    UpdateGuard busy(m_bUpdateInProgress);
    if (m_pRowset && m_dwRowsetNotify)
        Subscribe(m_pRowset->rows.get(), RowsetNotifyId, nullptr, m_dwRowsetNotify);
    if (m_pClientSite && m_pClientSite->m_dwNotifyDBEvents)
        Subscribe(m_pClientSite->m_pObject, NotifyDBEventsId, nullptr, m_pClientSite->m_dwNotifyDBEvents);
    ClearColumns();
    while (!m_CursorBoundProps.IsEmpty()) {
        auto* property = static_cast<CDataBoundProperty*>(m_CursorBoundProps.RemoveHead());
        if (property->m_pDSCSite == m_pClientSite) {
            property->m_pDSCSite = nullptr;
            if (property->m_pClientSite && property->m_pClientSite->m_pObject) property->Notify();
        }
    }
    delete m_pRowset;
    m_pRowset = nullptr;
    Release(m_pRowPosition);
    Release(m_pDataSource);
    Release(m_pCursorUpdate);
    Release(m_pCursorMove);
}

BOOL CDataSourceControl::CopyColumnID(tagDBCOLUMNID* target, const tagDBCOLUMNID* source) {
    if (!source || !target) return FALSE;
    if (target == source) return TRUE;
    auto copy = *source;
    if ((copy.kind == GuidName || copy.kind == ByName) && copy.name) {
        size_t bytes = (std::wcslen(copy.name) + 1) * sizeof(wchar_t);
        copy.name = static_cast<wchar_t*>(::CoTaskMemAlloc(bytes));
        if (!copy.name) return FALSE;
        std::memcpy(copy.name, source->name, bytes);
    }
    *target = copy;
    return TRUE;
}

IUnknown* CDataSourceControl::GetCursor() {
    if (m_pDataSource) {
        if (!m_pRowset) return nullptr;
        m_pDataSource->AddRef();
        return m_pDataSource;
    }
    if (m_pCursorMove) return Query<Cursor>(m_pCursorMove).release();
    if (!m_pClientSite) return nullptr;
    auto source = Query<VBDataSource>(m_pClientSite->m_pObject);
    Cursor* cursor = nullptr;
    if (source && SUCCEEDED(source->CreateCursor(&cursor))) return cursor;
    return nullptr;
}

HRESULT CDataSourceControl::Initialize() {
    if (!m_pClientSite || !m_pClientSite->m_pObject) return E_POINTER;
    if (m_pDataSource || m_pCursorMove) return S_OK;
    auto* object = m_pClientSite->m_pObject;
    m_pDataSource = Query<DataSource>(object).release();
    HRESULT hr = E_NOINTERFACE;
    if (m_pDataSource) {
        hr = m_pDataSource->getDataMember(nullptr, __uuidof(IRowPosition),
            reinterpret_cast<IUnknown**>(&m_pRowPosition));
        if (SUCCEEDED(hr) && !m_pRowPosition) hr = E_POINTER;
    } else {
        Owner<IUnknown> cursor(GetCursor());
        if (cursor) {
            m_pCursorMove = Query<CursorMove>(cursor.get()).release();
            m_pCursorUpdate = Query<CursorUpdate>(cursor.get()).release();
            if (m_pCursorMove) hr = S_OK;
        }
    }
    if (SUCCEEDED(hr)) hr = GetMetaData();
    if (FAILED(hr)) {
        Disconnect();
        return hr;
    }
    if (m_pCursorMove)
        Subscribe(object, NotifyDBEventsId,
            reinterpret_cast<IUnknown*>(&m_pClientSite->m_xNotifyDBEventsVftable),
            m_pClientSite->m_dwNotifyDBEvents);
    return S_OK;
}

HRESULT CDataSourceControl::ReadColumnInfo() {
    IRowset* rows = nullptr;
    HRESULT hr = m_pRowPosition->GetRowset(__uuidof(IRowset), reinterpret_cast<IUnknown**>(&rows));
    if (FAILED(hr) || !rows) return FAILED(hr) ? hr : E_NOINTERFACE;
    auto rowset = std::make_unique<Rowset>();
    rowset->rows.reset(rows);
    rowset->accessors = Query<IAccessor>(rows);
    rowset->change = Query<IRowsetChange>(rows);
    auto info = Query<IColumnsInfo>(rows);
    if (!info || !rowset->accessors) return E_NOINTERFACE;
    DBORDINAL count = 0;
    DBCOLUMNINFO* columns = nullptr;
    OLECHAR* names = nullptr;
    hr = info->GetColumnInfo(&count, &columns, &names);
    std::unique_ptr<DBCOLUMNINFO, decltype(&::CoTaskMemFree)> freeInfo(columns, ::CoTaskMemFree);
    std::unique_ptr<WCHAR, decltype(&::CoTaskMemFree)> freeNames(names, ::CoTaskMemFree);
    if (FAILED(hr)) return hr;
    if (count > LONG_MAX || (count && !columns)) return E_UNEXPECTED;
    auto fields = std::make_unique<Column[]>(count);
    INT_PTR used = 0;
    for (DBORDINAL index = 0; index != count; ++index) {
        const auto& column = columns[index];
        if (!column.iOrdinal || !column.pwszName) continue;  // skip bookmarks
        auto& field = fields[used++];
        field.ordinal = column.iOrdinal;
        field.name = column.pwszName;
        field.id.kind = GuidNumber;
        field.id.number = static_cast<LONG>(column.iOrdinal);
    }
    if (m_pRowset && m_dwRowsetNotify)
        Subscribe(m_pRowset->rows.get(), RowsetNotifyId, nullptr, m_dwRowsetNotify);
    ClearColumns();
    delete m_pRowset;
    m_pRowset = rowset.release();
    m_pMetaRowData = fields.release();
    m_nColumns = used;
    Subscribe(rows, RowsetNotifyId, reinterpret_cast<IUnknown*>(&m_pClientSite->m_xRowsetNotifyVftable),
              m_dwRowsetNotify);
    return S_OK;
}

HRESULT CDataSourceControl::ReadCursorColumns() {
    // The metadata cursor exposes COLUMN_COLUMNID and COLUMN_NAME. The
    // provider allocates the fixed and variable buffers together for one fetch.
    struct Metadata {
        tagDBCOLUMNID id;
        DWORD idInfo;
        char* name;
        DWORD nameInfo;
        void* reserved;
    };
    static_assert(sizeof(Metadata) == 64);
    Cursor* columns = nullptr;
    ULONG_PTR count = 0;
    HRESULT hr = m_pCursorMove->GetColumnsCursor(__uuidof(Cursor),
        reinterpret_cast<IUnknown**>(&columns), &count);
    if (FAILED(hr) || !columns) return FAILED(hr) ? hr : E_NOINTERFACE;
    Owner<Cursor> cursor(columns);
    if (count > LONG_MAX) return E_UNEXPECTED;
    CursorBinding bindings[] = {
        {{ColumnGuid, GuidNumber, {7}}, offsetof(Metadata, id), 0,
            NoOffset, offsetof(Metadata, idInfo), 0, CursorColumnID},
        {{ColumnGuid, GuidNumber, {16}}, offsetof(Metadata, name), 0,
            NoOffset, offsetof(Metadata, nameInfo), 0, VT_LPSTR}
    };
    hr = columns->SetBindings(_countof(bindings), bindings, sizeof(Metadata), 0);
    if (FAILED(hr)) return hr;
    Fetch fetch{count, 1};
    hr = columns->GetNextRows({}, &fetch);
    std::unique_ptr<void, decltype(&::CoTaskMemFree)> freeFixed(fetch.data, ::CoTaskMemFree);
    std::unique_ptr<void, decltype(&::CoTaskMemFree)> freeVariable(fetch.variable, ::CoTaskMemFree);
    if (FAILED(hr)) return hr;
    if (fetch.returned > count || (fetch.returned && !fetch.data)) return E_UNEXPECTED;
    const auto* rows = static_cast<Metadata*>(fetch.data);
    auto fields = std::make_unique<Column[]>(fetch.returned);
    for (ULONG_PTR i = 0; i != fetch.returned; ++i) {
        auto& field = fields[i];
        if (!CopyColumnID(&field.id, &rows[i].id)) return E_OUTOFMEMORY;
        field.ordinal = i + 1;
        if (const char* name = rows[i].name) {
            int length = ::MultiByteToWideChar(CP_ACP, 0, name, -1, nullptr, 0);
            if (!length) return HRESULT_FROM_WIN32(::GetLastError());
            std::vector<WCHAR> text(length);
            ::MultiByteToWideChar(CP_ACP, 0, name, -1, text.data(), length);
            field.name = text.data();
        } else if (field.id.kind == GuidName || field.id.kind == ByName) {
            field.name = field.id.name;
        }
    }
    ClearColumns();
    m_pMetaRowData = fields.release();
    m_nColumns = static_cast<INT_PTR>(fetch.returned);
    return S_OK;
}

HRESULT CDataSourceControl::GetMetaData() {
    UpdateGuard busy(m_bUpdateInProgress);
    if (m_pRowPosition) return ReadColumnInfo();
    if (m_pCursorMove) return ReadCursorColumns();
    return E_NOINTERFACE;
}

HRESULT CDataSourceControl::RefreshColumns() {
    if (m_bUpdateInProgress) return S_OK;
    std::vector<COleControlSite*> clients;
    for (INT_PTR i = 0; i < m_nColumns; ++i) {
        auto* list = m_pMetaRowData[i].clients;
        if (list) for (auto pos = list->GetHeadPosition(); pos != nullptr;)
            clients.push_back(static_cast<COleControlSite*>(list->GetNext(pos)));
    }
    HRESULT hr = GetMetaData();
    if (FAILED(hr)) return hr;
    for (auto* site : clients) BindProp(site, TRUE);
    BindColumns();
    return S_OK;
}

void CDataSourceControl::BindProp(CDataBoundProperty* property, BOOL bind) {
    if (!property) return;
    if (!bind) UpdateCursor();
    auto pos = m_CursorBoundProps.Find(property);
    if (pos != nullptr) m_CursorBoundProps.RemoveAt(pos);
    if (bind) m_CursorBoundProps.AddTail(property);
}

void CDataSourceControl::BindProp(COleControlSite* site, BOOL bind) {
    if (!site) return;
    UpdateCursor();
    Column* match = nullptr;
    for (INT_PTR i = 0; i < m_nColumns; ++i) {
        auto& field = m_pMetaRowData[i];
        if (field.clients) {
            auto pos = field.clients->Find(site);
            if (pos != nullptr) field.clients->RemoveAt(pos);
        }
        if (bind && !match && !::_wcsicmp(field.name.GetString(), site->m_strDataField.GetString()))
            match = &field;
    }
    if (site->m_pDSCSite == m_pClientSite)
        site->m_pDSCSite = nullptr;
    if (!match) return;
    if (!match->clients) match->clients = new CPtrList();
    match->clients->AddTail(site);
    site->m_pDSCSite = m_pClientSite;
}

void CDataSourceControl::BindColumns() {
    ClearBindings();
    for (INT_PTR i = 0; i < m_nColumns; ++i) {
        auto& field = m_pMetaRowData[i];
        field.binding = field.clients && !field.clients->IsEmpty() ? m_nBindings++ : -1;
    }
    if (!m_nBindings) {
        if (m_pCursorMove) m_pCursorMove->SetBindings(0, nullptr, 0, 0);
        return;
    }
    if (m_nBindings > MAXDWORD / sizeof(VARIANT)) {
        ClearBindings();
        return;
    }
    m_pValues = new VARIANT[m_nBindings]{};
    if (m_pRowset) m_pDynamicAccessor = new HACCESSOR[m_nBindings]{};
    else m_pColumnBindings = new CursorBinding[m_nBindings]{};
    for (INT_PTR i = 0; i < m_nColumns; ++i) {
        auto& field = m_pMetaRowData[i];
        if (field.binding < 0) continue;
        if (m_pRowset) {
            DBBINDING binding{};
            binding.iOrdinal = field.ordinal;
            binding.obValue = offsetof(BoundValue, value);
            binding.obStatus = offsetof(BoundValue, status);
            binding.dwPart = DBPART_VALUE | DBPART_STATUS;
            binding.dwMemOwner = DBMEMOWNER_CLIENTOWNED;
            binding.eParamIO = DBPARAMIO_NOTPARAM;
            binding.cbMaxLen = sizeof(VARIANT);
            binding.wType = DBTYPE_VARIANT;
            DBBINDSTATUS status{};
            HRESULT hr = m_pRowset->accessors->CreateAccessor(DBACCESSOR_ROWDATA, 1,
                &binding, sizeof(BoundValue), &m_pDynamicAccessor[field.binding], &status);
            if (FAILED(hr) || status != DBBINDSTATUS_OK) {
                ClearBindings();
                return;
            }
        } else {
            auto* client = static_cast<COleControlSite*>(field.clients->GetHead());
            const DWORD type = client->m_dwType == VT_VARIANT ? CursorAnyVariant : client->m_dwType;
            m_pColumnBindings[field.binding] = {field.id,
                static_cast<ULONG>(field.binding * sizeof(VARIANT)), 0, NoOffset, NoOffset,
                BindVariant, type};
        }
    }
    if (m_pCursorMove && FAILED(m_pCursorMove->SetBindings(m_nBindings, m_pColumnBindings,
                                                       m_nBindings * sizeof(VARIANT), 0))) {
        ClearBindings();
        return;
    }
    Refresh();
}

HRESULT CDataSourceControl::GetBoundClientRow() {
    if (!m_nBindings) return S_OK;
    for (INT_PTR i = 0; i < m_nBindings; ++i) ::VariantClear(&m_pValues[i]);
    if (m_pRowset) {
        if (!m_pRowset->row) return S_FALSE;
        for (INT_PTR i = 0; i < m_nBindings; ++i) {
            BoundValue data;
            HRESULT hr = m_pRowset->rows->GetData(m_pRowset->row, m_pDynamicAccessor[i], &data);
            if (FAILED(hr)) return hr;
            if (data.status == DBSTATUS_S_ISNULL) m_pValues[i].vt = VT_NULL;
            else if (data.status == DBSTATUS_S_OK) {
                hr = ::VariantCopyInd(&m_pValues[i], &data.value);
                if (FAILED(hr)) return hr;
            } else return DB_E_ERRORSOCCURRED;
        }
        return S_OK;
    }
    if (!m_pCursorMove) return E_NOINTERFACE;
    BYTE current = 1;
    Fetch fetch{1, 0, m_pValues};
    return m_pCursorMove->Move(1, &current, {}, &fetch);
}

HRESULT CDataSourceControl::Refresh(HROW row) {
    if (m_bUpdateInProgress) return S_OK;
    UpdateGuard busy(m_bUpdateInProgress);
    if (m_pRowset) {
        if (row && row != m_pRowset->row) {
            m_pRowset->ReleaseRow();
            m_pRowset->row = row;
            m_pRowset->ownsRow = SUCCEEDED(m_pRowset->rows->AddRefRows(1, &row, nullptr, nullptr));
        } else if (!row) {
            m_pRowset->ReleaseRow();
            DBPOSITIONFLAGS flags = DBPOSITION_NOROW;
            HRESULT hr = m_pRowPosition->GetRowPosition(nullptr, &m_pRowset->row, &flags);
            if (FAILED(hr)) return hr;
            m_pRowset->ownsRow = m_pRowset->row != DB_NULL_HROW;
        }
    }
    HRESULT hr = GetBoundClientRow();
    return FAILED(hr) ? hr : UpdateControls();
}

COleVariant CDataSourceControl::ToVariant(int index) {
    if (index < 0 || index >= m_nBindings) return COleVariant();
    return COleVariant(m_pValues[index]);
}

HRESULT CDataSourceControl::UpdateControls() {
    UpdateGuard busy(m_bUpdateInProgress);
    HRESULT result = S_OK;
    for (INT_PTR i = 0; i < m_nColumns; ++i) {
        auto& field = m_pMetaRowData[i];
        if (field.binding < 0 || field.binding >= m_nBindings) continue;
        auto& value = m_pValues[field.binding];
        for (auto pos = field.clients->GetHeadPosition(); pos != nullptr;) {
            auto* client = static_cast<COleControlSite*>(field.clients->GetNext(pos));
            auto dispatch = Query<IDispatch>(client->m_pObject);
            if (!dispatch) continue;
            UpdateGuard ignore(client->m_bIgnoreNotify);
            COleVariant argument;
            auto type = static_cast<VARTYPE>(client->m_dwType);
            HRESULT hr = type == VT_EMPTY || type == VT_VARIANT || value.vt == VT_NULL
                ? ::VariantCopyInd(&argument, &value)
                : ::VariantChangeType(&argument, &value, 0, type);
            if (SUCCEEDED(hr)) {
                DISPID put = DISPID_PROPERTYPUT;
                DISPPARAMS params{&argument, &put, 1, 1};
                hr = dispatch->Invoke(client->m_defdispid, IID_NULL, 0, DISPATCH_PROPERTYPUT,
                                      &params, nullptr, nullptr, nullptr);
            }
            if (FAILED(hr)) result = hr;
            else {
                client->m_bIsDirty = FALSE;
                ::VariantClear(&client->m_varResult);
            }
        }
    }
    return result;
}

HRESULT CDataSourceControl::WriteValue(INT_PTR binding, VARIANT& value) {
    if (m_pRowset) {
        if (!m_pRowset->change) return E_NOINTERFACE;
        if (!m_pRowset->row) return DB_E_BADROWHANDLE;
        BoundValue data;
        if (value.vt == VT_NULL || value.vt == VT_EMPTY) data.status = DBSTATUS_S_ISNULL;
        else {
            HRESULT hr = ::VariantCopyInd(&data.value, &value);
            if (FAILED(hr)) return hr;
        }
        return m_pRowset->change->SetData(m_pRowset->row, m_pDynamicAccessor[binding], &data);
    }
    if (!m_pCursorUpdate) return E_NOINTERFACE;
    auto& column = m_pColumnBindings[binding];
    BindParams params{0, BindVariant, column.type, 0, 0, &value};
    return m_pCursorUpdate->SetColumn(&column.id, &params);
}

HRESULT CDataSourceControl::UpdateCursor() {
    if (m_bUpdateInProgress || !m_nBindings) return S_OK;
    UpdateGuard busy(m_bUpdateInProgress);
    std::vector<COleControlSite*> saved;
    bool started = false;
    HRESULT hr = S_OK;
    for (INT_PTR i = 0; i < m_nColumns && SUCCEEDED(hr); ++i) {
        auto& field = m_pMetaRowData[i];
        if (field.binding < 0 || field.binding >= m_nBindings) continue;
        for (auto pos = field.clients->GetHeadPosition(); pos != nullptr && SUCCEEDED(hr);) {
            auto* client = static_cast<COleControlSite*>(field.clients->GetNext(pos));
            if (!client->m_bIsDirty) continue;
            if (m_pCursorUpdate && !started && saved.empty()) {
                DWORD mode = 0;
                hr = m_pCursorUpdate->GetEditMode(&mode);
                if (FAILED(hr)) break;
                if (mode == 1) { // DBEDITMODE_NONE
                    hr = m_pCursorUpdate->BeginUpdate(1);
                    if (FAILED(hr)) break;
                    started = true;
                }
            }
            hr = WriteValue(field.binding, client->m_varResult);
            if (SUCCEEDED(hr)) saved.push_back(client);
        }
    }
    if (started) {
        if (SUCCEEDED(hr)) hr = m_pCursorUpdate->Update(nullptr, nullptr, nullptr);
        if (FAILED(hr)) m_pCursorUpdate->Cancel();
    }
    if (FAILED(hr)) return hr;
    for (auto* client : saved) {
        client->m_bIsDirty = FALSE;
        ::VariantClear(&client->m_varResult);
    }
    return S_OK;
}
