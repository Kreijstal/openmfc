// Writing of the current record: with SQLSetPos or with a positioned SQL statement.
#define OPENMFC_APPCORE_IMPL
#include <climits>
#include <vector>
#include "detail/CRecordsetSupport.h"
#include "openmfc/afxdao.h"
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowDBException__YAXFPEAVCDatabase__PEAX_Z(RETCODE,CDatabase*,HSTMT);
extern "C" void MS_ABI impl__ReplaceBrackets_CDatabase__QEAAXPEA_W_Z(CDatabase*,wchar_t*);
extern "C" UINT MS_ABI impl__AppendNames_CRecordset__QEAAIPEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(CRecordset*,CString*,const wchar_t*);
extern "C" UINT MS_ABI impl__AppendValues_CRecordset__QEAAIPEAXPEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(CRecordset*,void*,CString*,const wchar_t*);
extern "C" UINT MS_ABI impl__AppendNamesValues_CRecordset__QEAAIPEAXPEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(CRecordset*,void*,CString*,const wchar_t*);

void CRecordset::BuildUpdateSQL()
{
    if (m_nEditMode != edit && m_nEditMode != noMode) {
        m_strUpdateSQL = L"INSERT INTO ";
        m_strUpdateSQL += m_strTableName;
        m_strUpdateSQL += L" (";
        // Every list ends with a separator (or the opening parenthesis), which becomes the closing one.
        impl__AppendNames_CRecordset__QEAAIPEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(this, &m_strUpdateSQL, L",");
        m_strUpdateSQL.SetAt(m_strUpdateSQL.GetLength() - 1, L')');
        m_strUpdateSQL += L" VALUES (";
        impl__AppendValues_CRecordset__QEAAIPEAXPEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(this, m_hstmtUpdate, &m_strUpdateSQL, L",");
        m_strUpdateSQL.SetAt(m_strUpdateSQL.GetLength() - 1, L')');
    } else {
        if (m_nEditMode == edit) {
            m_strUpdateSQL = L"UPDATE ";
            m_strUpdateSQL += m_strTableName;
            m_strUpdateSQL += L" SET ";
            impl__AppendNamesValues_CRecordset__QEAAIPEAXPEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(this, m_hstmtUpdate, &m_strUpdateSQL, L",");
            m_strUpdateSQL.SetAt(m_strUpdateSQL.GetLength() - 1, L' ');
        } else {
            m_strUpdateSQL = L"DELETE FROM ";
            m_strUpdateSQL += m_strTableName;
        }
        m_strUpdateSQL += L" WHERE CURRENT OF ";
        if (m_strCursorName.IsEmpty()) {
            SQLSMALLINT size = 41, length = 0;
            for (;;) {
                std::vector<wchar_t> name(size);
                const RETCODE code = ::SQLGetCursorNameW(m_hstmt, reinterpret_cast<SQLWCHAR*>(name.data()), size, &length);
                if (!Check(code)) ThrowDBException(code, nullptr);
                m_strCursorName = name.data();
                if (length < size || length == SHRT_MAX) break;
                size = static_cast<SQLSMALLINT>(length + 1);   // the name did not fit
            }
        }
        m_strUpdateSQL += m_strCursorName;
    }
    if (!m_pDatabase) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    impl__ReplaceBrackets_CDatabase__QEAAXPEA_W_Z(m_pDatabase, m_strUpdateSQL.GetBuffer());
    m_strUpdateSQL.ReleaseBuffer();
}
// Symbol: ?BuildUpdateSQL@CRecordset@@IEAAXXZ
extern "C" void MS_ABI impl__BuildUpdateSQL_CRecordset__IEAAXXZ(CRecordset* rs) {rs->BuildUpdateSQL();}

BOOL CRecordset::UpdateInsertDelete()
{
    if (m_nEditMode == addnew) {
        if (!m_bAppendable) ThrowDBException(0x3f1, nullptr);
    } else {
        if (!m_bUpdatable) ThrowDBException(0x3f1, nullptr);
        if (m_bEOF || m_bBOF || m_bDeleted) ThrowDBException(0x3ef, nullptr);
    }
    // Finding the changed fields is part of this query.
    if (m_nEditMode != noMode && !IsFieldDirty(nullptr)) return FALSE;

    if (!m_bUseUpdateSQL) {
        ExecuteSetPosUpdate();
    } else {
        // The first record of a bulk addition prepares the statement. While that is not done the
        // recordset has firstBulkAdd instead of optimizeBulkAdd, so that the fields bind themselves;
        // it stays so after an error and the next record tries again.
        if ((m_dwOptions & optimizeBulkAdd) && !m_hstmtUpdate)
            m_dwOptions = (m_dwOptions & ~DWORD(optimizeBulkAdd)) | firstBulkAdd;
        PrepareUpdateHstmt();
        if (m_dwOptions & optimizeBulkAdd) {
            // Only refreshes the lengths and proxies of the bound fields.
            CString unused;
            impl__AppendValues_CRecordset__QEAAIPEAXPEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(this, m_hstmtUpdate, &unused, L",");
        } else {
            BuildUpdateSQL();
            if (m_dwOptions & firstBulkAdd) {
                RETCODE code;
                do {
                    code = ::SQLPrepareW(m_hstmtUpdate, reinterpret_cast<SQLWCHAR*>(const_cast<wchar_t*>(m_strUpdateSQL.GetString())), SQL_NTS);
                } while (code == SQL_STILL_EXECUTING);
                if (!Check(code)) ThrowDBException(code, m_hstmtUpdate);
                m_dwOptions = (m_dwOptions & ~DWORD(firstBulkAdd)) | optimizeBulkAdd;
            }
        }
        ExecuteUpdateSQL();
    }

    // The record is written, so a failure from here on is not one of the update.
    try {
        switch (m_nEditMode) {
        case noMode:
            m_bDeleted = TRUE;
            if (m_lCurrentRecord >= 0) {
                if (m_lRecordCount > 0) --m_lRecordCount;
                --m_lCurrentRecord;
            }
            SetFieldNull(nullptr);
            break;
        case addnew:
            if (!m_pDatabase) {
            impl__AfxThrowInvalidArgException__YAXXZ();
            return FALSE;
        }
            if (m_pDatabase->m_bIncRecordCountOnAdd && m_lCurrentRecord >= 0) {
                if (m_lRecordCount >= 0) ++m_lRecordCount;
                ++m_lCurrentRecord;
            }
            if (m_bCheckCacheForDirtyFields && m_nFields) LoadFields();
            break;
        }
        // Without the check the marks belong to the program.
        if (m_bCheckCacheForDirtyFields) SetFieldDirty(nullptr, FALSE);
        m_nEditMode = noMode;
    } catch (CException* error) {
        error->Delete();
    }
    return TRUE;
}
// Symbol: ?UpdateInsertDelete@CRecordset@@IEAAHXZ
extern "C" BOOL MS_ABI impl__UpdateInsertDelete_CRecordset__IEAAHXZ(CRecordset* rs) {return rs->UpdateInsertDelete();}
BOOL CRecordset::Update() {
    if (m_dwOptions&useMultiRowFetch) return FALSE;
    if (m_nEditMode!=edit && m_nEditMode!=addnew) ThrowDBException(0x3ed,nullptr);
    return UpdateInsertDelete();
}
void CRecordset::Delete() {
    if (m_dwOptions&useMultiRowFetch) return;
    if (m_nEditMode) ThrowDBException(0x3ed,nullptr);
    UpdateInsertDelete();
}
// Symbol: ?Update@CRecordset@@UEAAHXZ
extern "C" BOOL MS_ABI impl__Update_CRecordset__UEAAHXZ(CRecordset* rs) {return rs->CRecordset::Update();}
// Symbol: ?Delete@CRecordset@@UEAAXXZ
extern "C" void MS_ABI impl__Delete_CRecordset__UEAAXXZ(CRecordset* rs) {rs->CRecordset::Delete();}

void CRecordset::Cancel()
{
    ::SQLCancel(m_hstmt);
    if (m_hstmtUpdate) ::SQLCancel(m_hstmtUpdate);
}
// Symbol: ?Cancel@CRecordset@@QEAAXXZ
extern "C" void MS_ABI impl__Cancel_CRecordset__QEAAXXZ(CRecordset* rs) {rs->Cancel();}

void CRecordset::SendLongBinaryData(HSTMT statement)
{
    auto next = [statement](void** token) {
        RETCODE code;
        do {
            code = ::SQLParamData(statement, token);
        } while (code == SQL_STILL_EXECUTING);
        return code;
    };
    auto fail = [this, statement](RETCODE code) {
        try {
            impl__AfxThrowDBException__YAXFPEAVCDatabase__PEAX_Z(code, m_pDatabase, statement);
        } catch (CException*) {
            Cancel();  // the statement still waits for data
            throw;
        }
    };
    void* token = nullptr;
    RETCODE code = next(&token);
    if (!Check(code)) fail(code);
    while (code == SQL_NEED_DATA) {
        // RFX_LongBinary passes the address of the object as the token of its parameter.
        auto* binary = static_cast<CLongBinary*>(token);
        void* data = ::GlobalLock(binary->m_hData);
        do {
            code = ::SQLPutData(statement, data, SQLLEN(binary->m_dwDataLength));
        } while (code == SQL_STILL_EXECUTING);
        ::GlobalUnlock(binary->m_hData);
        if (!Check(code)) fail(code);
        code = next(&token);
        if (!Check(code)) ThrowDBException(code, statement);
    }
}
// Symbol: ?SendLongBinaryData@CRecordset@@IEAAXPEAX@Z
extern "C" void MS_ABI impl__SendLongBinaryData_CRecordset__IEAAXPEAX_Z(CRecordset* rs,HSTMT statement) {rs->SendLongBinaryData(statement);}

void CRecordset::ExecuteSetPosUpdate()
{
    SQLUSMALLINT operation = SQL_DELETE;
    UWORD expected = SQL_ROW_DELETED;
    if (m_nEditMode == edit) {
        operation = SQL_UPDATE;
        expected = SQL_ROW_UPDATED;
    } else if (m_nEditMode == addnew) {
        operation = SQL_ADD;
        expected = SQL_ROW_ADDED;
    }
    BindFieldsForUpdate();
    RETCODE code;
    do {
        code = ::SQLSetPos(m_hstmt, 1, operation, SQL_LOCK_NO_CHANGE);
    } while (code == SQL_STILL_EXECUTING);
    if (!Check(code)) impl__AfxThrowDBException__YAXFPEAVCDatabase__PEAX_Z(code, m_pDatabase, m_hstmt);
    if (code == SQL_NEED_DATA) SendLongBinaryData(m_hstmt);
    if (code == SQL_SUCCESS_WITH_INFO && m_rgRowStatus[0] != expected) ThrowDBException(0x400, nullptr);
    UnbindFieldsForUpdate();
}
// Symbol: ?ExecuteSetPosUpdate@CRecordset@@IEAAXXZ
extern "C" void MS_ABI impl__ExecuteSetPosUpdate_CRecordset__IEAAXXZ(CRecordset* rs) {rs->ExecuteSetPosUpdate();}

void CRecordset::ExecuteUpdateSQL()
{
    RETCODE code;
    do {
        if (m_dwOptions & optimizeBulkAdd) code = ::SQLExecute(m_hstmtUpdate);
        else code = ::SQLExecDirectW(m_hstmtUpdate, reinterpret_cast<SQLWCHAR*>(const_cast<wchar_t*>(m_strUpdateSQL.GetString())), SQL_NTS);
    } while (code == SQL_STILL_EXECUTING);
    if (!Check(code)) ThrowDBException(code, m_hstmtUpdate);
    if (code == SQL_NEED_DATA) SendLongBinaryData(m_hstmtUpdate);

    SQLLEN rows = -1;
    code = ::SQLRowCount(m_hstmtUpdate, &rows);
    if (Check(code) && rows != -1) {  // -1: the driver does not know
        if (rows == 0) ThrowDBException(0x3f0, nullptr);
        if (rows != 1) ThrowDBException(0x3ee, nullptr);
    }
    m_strUpdateSQL.Empty();
}
// Symbol: ?ExecuteUpdateSQL@CRecordset@@IEAAXXZ
extern "C" void MS_ABI impl__ExecuteUpdateSQL_CRecordset__IEAAXXZ(CRecordset* rs) {rs->ExecuteUpdateSQL();}

void CRecordset::OnSetUpdateOptions(HSTMT)
{
}
// Symbol: ?OnSetUpdateOptions@CRecordset@@UEAAXPEAX@Z
extern "C" void MS_ABI impl__OnSetUpdateOptions_CRecordset__UEAAXPEAX_Z(CRecordset* rs,HSTMT statement) {rs->CRecordset::OnSetUpdateOptions(statement);}

void CRecordset::PrepareUpdateHstmt()
{
    if (m_hstmtUpdate) {
        // The parameters of a prepared bulk addition stay bound.
        if (Check(::SQLFreeStmt(m_hstmtUpdate, SQL_CLOSE)) &&
            ((m_dwOptions & optimizeBulkAdd) || Check(::SQLFreeStmt(m_hstmtUpdate, SQL_RESET_PARAMS))))
            return;
        ::SQLFreeStmt(m_hstmtUpdate, SQL_DROP);
        m_hstmtUpdate = nullptr;
    }
    if (!m_pDatabase) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    const RETCODE code = ::SQLAllocStmt(m_pDatabase->m_hdbc, &m_hstmtUpdate);
    if (!Check(code)) impl__AfxThrowDBException__YAXFPEAVCDatabase__PEAX_Z(code, m_pDatabase, m_hstmtUpdate);
    OnSetUpdateOptions(m_hstmtUpdate);
}
// Symbol: ?PrepareUpdateHstmt@CRecordset@@IEAAXXZ
extern "C" void MS_ABI impl__PrepareUpdateHstmt_CRecordset__IEAAXXZ(CRecordset* rs) {rs->PrepareUpdateHstmt();}

void CRecordset::BindFieldsForUpdate()
{
    if (m_nEditMode != edit && m_nEditMode != addnew) return;
    CFieldExchange exchange(CFieldExchange::BindFieldForUpdate, this);
    exchange.m_hstmt = m_hstmt;
    DoFieldExchange(&exchange);
}
void CRecordset::UnbindFieldsForUpdate() {
    if (m_nEditMode!=edit && m_nEditMode!=addnew) return;
    CFieldExchange exchange(CFieldExchange::UnbindFieldForUpdate,this);
    exchange.m_hstmt=m_hstmt;
    DoFieldExchange(&exchange);
}
// Symbol: ?BindFieldsForUpdate@CRecordset@@QEAAXXZ
extern "C" void MS_ABI impl__BindFieldsForUpdate_CRecordset__QEAAXXZ(CRecordset* rs) {rs->BindFieldsForUpdate();}
// Symbol: ?UnbindFieldsForUpdate@CRecordset@@QEAAXXZ
extern "C" void MS_ABI impl__UnbindFieldsForUpdate_CRecordset__QEAAXXZ(CRecordset* rs) {rs->UnbindFieldsForUpdate();}
