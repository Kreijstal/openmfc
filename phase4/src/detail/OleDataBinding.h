#pragma once

#include "openmfc/afxole.h"
#include "openmfc/afxdisp.h"
#include <oledb.h>

struct DataSource;

// The older cursor interfaces use DBCOLUMNID, distinct from OLE DB's DBID.
struct tagDBCOLUMNID {
    GUID guid;
    DWORD kind;
    union {
        LONG number;
        wchar_t* name;
    };
};

namespace openmfc::detail::binding {
struct CursorMove;
struct CursorUpdate;
struct Column;
struct CursorBinding;
struct Rowset;
}

class CDataBoundProperty {
public:
    CDataBoundProperty(CDataBoundProperty* next, DISPID id, WORD sourceID);
    IUnknown* GetCursor();
    CDataBoundProperty* GetNext();
    void Notify();
    void RemoveSource();
    void SetClientSite(COleControlSite* site);
    void SetDSCSite(COleControlSite* site);

    COleControlSite* m_pClientSite = nullptr;
    WORD m_ctlid;
    DISPID m_dispid;
    COleControlSite* m_pDSCSite = nullptr;
    BOOL m_bOwnXferOut = FALSE;
    BOOL m_bIsDirty = FALSE;
    CDataBoundProperty* m_pNext;
};
static_assert(sizeof(CDataBoundProperty) == 0x28);
static_assert(offsetof(CDataBoundProperty, m_pNext) == 0x20);

class CDataSourceControl {
public:
    explicit CDataSourceControl(COleControlSite* site);
    virtual ~CDataSourceControl();
    virtual IUnknown* GetCursor();
    virtual void BindProp(CDataBoundProperty* property, BOOL bind);
    virtual void BindProp(COleControlSite* site, BOOL bind);
    virtual void BindColumns();
    virtual HRESULT UpdateControls();
    virtual HRESULT UpdateCursor();

    BOOL CopyColumnID(tagDBCOLUMNID* target, const tagDBCOLUMNID* source);
    HRESULT GetBoundClientRow();
    HRESULT Initialize();
    HRESULT GetMetaData();
    COleVariant ToVariant(int index);

    HRESULT Refresh(HROW row = DB_NULL_HROW);
    HRESULT RefreshColumns();
    void Disconnect();

    COleControlSite* m_pClientSite;
    openmfc::detail::binding::CursorMove* m_pCursorMove = nullptr;
    openmfc::detail::binding::CursorUpdate* m_pCursorUpdate = nullptr;
    INT_PTR m_nColumns = 0;
    openmfc::detail::binding::Column* m_pMetaRowData = nullptr;
    CPtrList m_CursorBoundProps;
    void* m_pVarData = nullptr;
    INT_PTR m_nBindings = 0;
    openmfc::detail::binding::CursorBinding* m_pColumnBindings = nullptr;
    VARIANT* m_pValues = nullptr;
    BOOL m_bUpdateInProgress = FALSE;
    DataSource* m_pDataSource = nullptr;
    IRowPosition* m_pRowPosition = nullptr;
    openmfc::detail::binding::Rowset* m_pRowset = nullptr;
    HACCESSOR* m_pDynamicAccessor = nullptr;
    DWORD m_dwRowsetNotify = 0;

private:
    HRESULT ReadColumnInfo();
    HRESULT ReadCursorColumns();
    void ClearBindings();
    void ClearColumns();
    HRESULT WriteValue(INT_PTR binding, VARIANT& value);
};
static_assert(offsetof(CDataSourceControl, m_CursorBoundProps) == 0x30);
static_assert(offsetof(CDataSourceControl, m_bUpdateInProgress) == 0x88);
static_assert(offsetof(CDataSourceControl, m_pRowset) == 0xa0);
static_assert(sizeof(CDataSourceControl) == 0xb8);
