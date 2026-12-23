// CFieldExchange: construction and counting of the fields and parameters.
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"
#include "openmfc/afxdb.h"
#include <cstddef>
#include <type_traits>
#ifndef MS_ABI
#ifdef __GNUC__
#define MS_ABI __attribute__((ms_abi))
#else
#define MS_ABI
#endif
#endif
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
static_assert(sizeof(CFieldExchange)==96 && !std::is_polymorphic<CFieldExchange>::value,"field exchange has no virtual functions");
static_assert(offsetof(CFieldExchange,m_nOperation)==0 && offsetof(CFieldExchange,m_prs)==8 &&
    offsetof(CFieldExchange,m_nFieldType)==16 && offsetof(CFieldExchange,m_pstr)==24 &&
    offsetof(CFieldExchange,m_pvField)==40 && offsetof(CFieldExchange,m_nFields)==56 &&
    offsetof(CFieldExchange,m_nParams)==60 && offsetof(CFieldExchange,m_hstmt)==72 &&
    offsetof(CFieldExchange,m_lDefaultLBFetchSize)==80 && offsetof(CFieldExchange,m_lDefaultLBReallocSize)==88,"field exchange offsets");
static_assert(offsetof(CRecordset,m_hstmt)==8 && offsetof(CRecordset,m_pDatabase)==16 &&
    offsetof(CRecordset,m_strFilter)==24 && offsetof(CRecordset,m_strSort)==32,"recordset offsets");
CFieldExchange::CFieldExchange(UINT operation,CRecordset* recordset,void* field)
    : m_nFieldFound(0), m_lpszSeparator(nullptr) {
    if (!recordset || !recordset->m_hstmt) impl__AfxThrowInvalidArgException__YAXXZ();
    m_nOperation = operation;
    m_prs = recordset;
    m_nFieldType = UINT(noFieldType);
    m_pstr = nullptr;
    m_bField = FALSE;
    m_pvField = field;
    m_nFields = m_nParams = m_nParamFields = 0;
    m_hstmt = nullptr;
    m_lDefaultLBFetchSize = m_lDefaultLBReallocSize = 0x10000;
}
BOOL CFieldExchange::IsFieldType(UINT* field)
{
    if (!field) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return FALSE;
    }
    if (m_nFieldType == outputColumn) {
        *field = ++m_nFields;
        return m_nOperation != BindParam && m_nOperation != RebindParam;
    }
    *field = ++m_nParams;
    switch (m_nOperation) {
    case BindParam:
    case RebindParam:
        return TRUE;
    case Fixup:  // only parameters that the statement can write
        return m_nFieldType == outputParam || m_nFieldType == inoutParam;
    default:
        return FALSE;
    }
}
// Symbol: ??0CFieldExchange@@QEAA@IPEAVCRecordset@@PEAX@Z
extern "C" void* MS_ABI impl___0CFieldExchange__QEAA_IPEAVCRecordset__PEAX_Z(void* self,UINT operation,CRecordset* recordset,void* field) {
    return new(self) CFieldExchange(operation,recordset,field);
}
// Symbol: ?IsFieldType@CFieldExchange@@QEAAHPEAI@Z
extern "C" BOOL MS_ABI impl__IsFieldType_CFieldExchange__QEAAHPEAI_Z(CFieldExchange* self,UINT* field) {
    return self->IsFieldType(field);
}
