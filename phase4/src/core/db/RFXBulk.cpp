// Exchange of the arrays that receive a whole rowset.
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"
#include "openmfc/afxdb.h"
#include <cstdlib>
#include <cstdint>
#ifdef __GNUC__
#define MS_ABI __attribute__((ms_abi))
#else
#define MS_ABI
#endif
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();
extern "C" void MS_ABI impl__AfxRFXBulkDefault__YAXPEAVCFieldExchange__PEB_WPEAXPEA_JH_K_Z(CFieldExchange*,const wchar_t*,void*,SQLLEN*,int,SQLULEN);
namespace {
void* Allocate(size_t rows, size_t rowBytes) {
    void* memory = rowBytes && rows > SIZE_MAX / rowBytes ? nullptr : std::calloc(rows, rowBytes);
    if (!memory) impl__AfxThrowMemoryException__YAXXZ();
    return memory;
}

// rowBytes is the size of a value in the array; bindBytes is what the driver is told.
template <class T>
void ExchangeRows(CFieldExchange* fx, const wchar_t* name, T** values, SQLLEN** lengths, int cType,
                  SQLULEN bindBytes, size_t rowBytes) {
    if (!values || !lengths) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    switch (fx->m_nOperation) {
    case CFieldExchange::AllocMultiRowBuffer: {
        const size_t rows = fx->m_prs->m_dwRowsetSize;
        *values = static_cast<T*>(Allocate(rows, rowBytes));
        *lengths = static_cast<SQLLEN*>(Allocate(rows, sizeof(SQLLEN)));
        return;
    }
    case CFieldExchange::DeleteMultiRowBuffer:
        std::free(*values);
        std::free(*lengths);
        *values = nullptr;
        *lengths = nullptr;
        return;
    default:
        impl__AfxRFXBulkDefault__YAXPEAVCFieldExchange__PEB_WPEAXPEA_JH_K_Z(fx, name, *values, *lengths, cType, bindBytes);
        return;
    }
}

bool IsExchanged(CFieldExchange* fx, const wchar_t* name) {
    if (!fx || !name) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return false;
    }
    UINT field;
    return fx->IsFieldType(&field) != FALSE;
}

template <class T>
void ExchangeValues(CFieldExchange* fx, const wchar_t* name, T** values, SQLLEN** lengths, int cType) {
    if (IsExchanged(fx, name)) ExchangeRows(fx, name, values, lengths, cType, sizeof(T), sizeof(T));
}

template <class Char>
void ExchangeTexts(CFieldExchange* fx, const wchar_t* name, Char** values, SQLLEN** lengths, int maximum) {
    if (!IsExchanged(fx, name)) {
        // Unlike the other types, text hands out no rows for something that is not a column.
        if (values) *values = nullptr;
        if (lengths) *lengths = nullptr;
        return;
    }
    // Programs step through the rows with the maximum they passed, so it is not converted to bytes.
    ExchangeRows(fx, name, values, lengths, sizeof(Char) == 2 ? SQL_C_WCHAR : SQL_C_CHAR, SQLULEN(SQLLEN(maximum)),
                 maximum < 0 ? SIZE_MAX : size_t(maximum) * sizeof(Char));
}

} // namespace

// Symbol: ?AfxRFXBulkDefault@@YAXPEAVCFieldExchange@@PEB_WPEAXPEA_JH_K@Z
extern "C" void MS_ABI impl__AfxRFXBulkDefault__YAXPEAVCFieldExchange__PEB_WPEAXPEA_JH_K_Z(
    CFieldExchange* pFX, const wchar_t* szName, void* pv, __int64* plLength, int nCFType, unsigned __int64 cbValue)
{
    if (!pFX) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    CRecordset* rs = pFX->m_prs;
    switch (pFX->m_nOperation) {
    case CFieldExchange::BindFieldToColumn: {
        const RETCODE code = ::SQLBindCol(rs->m_hstmt, SQLUSMALLINT(pFX->m_nFields), SQLSMALLINT(nCFType), pv, SQLLEN(cbValue), plLength);
        if (!rs->Check(code)) rs->ThrowDBException(code, nullptr);
        return;
    }
    case CFieldExchange::Name:
        if (!szName) {
            impl__AfxThrowInvalidArgException__YAXXZ();
            return;
        }
        *pFX->m_pstr += szName;
        *pFX->m_pstr += pFX->m_lpszSeparator;
        return;
    default:
        return;
    }
}

// Symbol: ?RFX_Binary_Bulk@@YAXPEAVCFieldExchange@@PEB_WPEAPEAEPEAPEA_JH@Z
extern "C" void MS_ABI impl__RFX_Binary_Bulk__YAXPEAVCFieldExchange__PEB_WPEAPEAEPEAPEA_JH_Z(CFieldExchange* pFX, const wchar_t* szName, unsigned char** prgByteVals, __int64** prgLengths, int nMaxLength)
{
    if (IsExchanged(pFX, szName))
        ExchangeRows(pFX, szName, prgByteVals, prgLengths, SQL_C_BINARY, SQLULEN(SQLLEN(nMaxLength)),
                     nMaxLength < 0 ? SIZE_MAX : size_t(nMaxLength));
}

// Symbol: ?RFX_Bool_Bulk@@YAXPEAVCFieldExchange@@PEB_WPEAPEAHPEAPEA_J@Z
extern "C" void MS_ABI impl__RFX_Bool_Bulk__YAXPEAVCFieldExchange__PEB_WPEAPEAHPEAPEA_J_Z(CFieldExchange* pFX, const wchar_t* szName, int** prgBoolVals, __int64** prgLengths)
{
    ExchangeValues(pFX, szName, prgBoolVals, prgLengths, SQL_C_LONG);
}

// Symbol: ?RFX_Byte_Bulk@@YAXPEAVCFieldExchange@@PEB_WPEAPEAEPEAPEA_J@Z
extern "C" void MS_ABI impl__RFX_Byte_Bulk__YAXPEAVCFieldExchange__PEB_WPEAPEAEPEAPEA_J_Z(CFieldExchange* pFX, const wchar_t* szName, unsigned char** prgByteVals, __int64** prgLengths)
{
    ExchangeValues(pFX, szName, prgByteVals, prgLengths, SQL_C_TINYINT);
}

// Symbol: ?RFX_Date_Bulk@@YAXPEAVCFieldExchange@@PEB_WPEAPEAUtagTIMESTAMP_STRUCT@@PEAPEA_J@Z
extern "C" void MS_ABI impl__RFX_Date_Bulk__YAXPEAVCFieldExchange__PEB_WPEAPEAUtagTIMESTAMP_STRUCT__PEAPEA_J_Z(CFieldExchange* pFX, const wchar_t* szName, TIMESTAMP_STRUCT** prgTSVals, __int64** prgLengths)
{
    ExchangeValues(pFX, szName, prgTSVals, prgLengths, SQL_C_TIMESTAMP);
}

// Symbol: ?RFX_Double_Bulk@@YAXPEAVCFieldExchange@@PEB_WPEAPEANPEAPEA_J@Z
extern "C" void MS_ABI impl__RFX_Double_Bulk__YAXPEAVCFieldExchange__PEB_WPEAPEANPEAPEA_J_Z(CFieldExchange* pFX, const wchar_t* szName, double** prgDblVals, __int64** prgLengths)
{
    // Checked for every kind of field here, unlike the other types.
    if (!prgDblVals || !prgLengths) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    ExchangeValues(pFX, szName, prgDblVals, prgLengths, SQL_C_DOUBLE);
}

// Symbol: ?RFX_Int_Bulk@@YAXPEAVCFieldExchange@@PEB_WPEAPEAHPEAPEA_J@Z
extern "C" void MS_ABI impl__RFX_Int_Bulk__YAXPEAVCFieldExchange__PEB_WPEAPEAHPEAPEA_J_Z(CFieldExchange* pFX, const wchar_t* szName, int** prgIntVals, __int64** prgLengths)
{
    ExchangeValues(pFX, szName, prgIntVals, prgLengths, SQL_C_LONG);
}

// Symbol: ?RFX_Long_Bulk@@YAXPEAVCFieldExchange@@PEB_WPEAPEAJPEAPEA_J@Z
extern "C" void MS_ABI impl__RFX_Long_Bulk__YAXPEAVCFieldExchange__PEB_WPEAPEAJPEAPEA_J_Z(CFieldExchange* pFX, const wchar_t* szName, long** prgLongVals, __int64** prgLengths)
{
    ExchangeValues(pFX, szName, prgLongVals, prgLengths, SQL_C_LONG);
}

// Symbol: ?RFX_Single_Bulk@@YAXPEAVCFieldExchange@@PEB_WPEAPEAMPEAPEA_J@Z
extern "C" void MS_ABI impl__RFX_Single_Bulk__YAXPEAVCFieldExchange__PEB_WPEAPEAMPEAPEA_J_Z(CFieldExchange* pFX, const wchar_t* szName, float** prgFltVals, __int64** prgLengths)
{
    // Checked for every kind of field here, unlike the other types.
    if (!prgFltVals || !prgLengths) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    ExchangeValues(pFX, szName, prgFltVals, prgLengths, SQL_C_FLOAT);
}

// Symbol: ?RFX_Text_Bulk@@YAXPEAVCFieldExchange@@PEB_WPEAPEADPEAPEA_JH@Z
extern "C" void MS_ABI impl__RFX_Text_Bulk__YAXPEAVCFieldExchange__PEB_WPEAPEADPEAPEA_JH_Z(CFieldExchange* pFX, const wchar_t* szName, char** prgStrVals, __int64** prgLengths, int nMaxLength)
{
    ExchangeTexts(pFX, szName, prgStrVals, prgLengths, nMaxLength);
}

// Symbol: ?RFX_Text_Bulk@@YAXPEAVCFieldExchange@@PEB_WPEAPEA_WPEAPEA_JH@Z
extern "C" void MS_ABI impl__RFX_Text_Bulk__YAXPEAVCFieldExchange__PEB_WPEAPEA_WPEAPEA_JH_Z(CFieldExchange* pFX, const wchar_t* szName, wchar_t** prgStrVals, __int64** prgLengths, int nMaxLength)
{
    ExchangeTexts(pFX, szName, prgStrVals, prgLengths, nMaxLength);
}
