// Exchange of CStringA and CStringW fields.
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"
#include "openmfc/afxdb.h"
#include "openmfc/afxstra.h"
#include "detail/RFXTextFixup.h"
#include <climits>
#include <cstdlib>
#include <new>
#ifdef __GNUC__
#define MS_ABI __attribute__((ms_abi))
#else
#define MS_ABI
#endif
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();
extern "C" void MS_ABI impl__AfxStoreField__YAXAEAVCRecordset__IPEAX_Z(CRecordset*,UINT,void*);
extern "C" void MS_ABI impl__AfxLoadField__YAXAEAVCRecordset__IPEAXPEA_J_Z(CRecordset*,UINT,void*,SQLLEN*);
namespace {
// Characters that a column needs as text.
SQLULEN DisplayLength(short type, SQLULEN precision) {
    switch (type) {
    case SQL_CHAR: case SQL_VARCHAR: case SQL_LONGVARCHAR:
    case SQL_WCHAR: case SQL_WVARCHAR: case SQL_WLONGVARCHAR:
        return precision;
    case SQL_NUMERIC: case SQL_DECIMAL:
        return precision + 2;
    case SQL_INTEGER: case SQL_SMALLINT: case SQL_TINYINT: case SQL_BIGINT:
        return precision + 1;
    default:
        return precision + 10;
    }
}
// Short or unknown columns get the maximum that the program allows.
SQLULEN BufferLength(const CODBCFieldInfo& info, SQLULEN maximum) {
    const SQLULEN length = DisplayLength(info.m_nSQLType, info.m_nPrecision);
    return length < 256 || length > maximum ? maximum : length;
}


template <class String> struct TextTraits;
template <> struct TextTraits<CString> { enum { cType = SQL_C_WCHAR, cacheType = 20 }; };
template <> struct TextTraits<CStringA> { enum { cType = SQL_C_CHAR, cacheType = 21 }; };

template <class String>
void ExchangeText(CFieldExchange* fx, const wchar_t* name, String& value, int maximum, int columnType, short scale)
{
    if (!fx || !name) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    UINT field;
    if (!fx->IsFieldType(&field)) return;
    constexpr SQLLEN width = sizeof(*value.GetString());
    constexpr int cType = TextTraits<String>::cType;
    CRecordset* rs = fx->m_prs;
    const DWORD index = field - 1;
    SQLLEN* length = rs->GetFieldLengthBuffer(index, fx->m_nFieldType);
    auto bytes = [&] { return SQLLEN(value.GetLength()) * width; };

    switch (fx->m_nOperation) {
    case CFieldExchange::BindParam: {
        // The driver keeps the address of the characters, the lock keeps them in place.
        value.GetBufferSetLength(maximum);
        value.ReleaseBuffer();
        value.LockBuffer();
        *length = rs->IsParamStatusNull(index) ? SQL_NULL_DATA : SQL_NTS;
        const RETCODE code = ::SQLBindParameter(fx->m_hstmt, SQLUSMALLINT(field), SQLSMALLINT(fx->m_nFieldType), cType,
            SQLSMALLINT(columnType), SQLULEN(maximum), scale, value.GetBuffer(), maximum * width, length);
        if (code != SQL_SUCCESS) rs->ThrowDBException(code, fx->m_hstmt);
        rs->m_mapParamIndex.SetAt(&value, reinterpret_cast<void*>(UINT_PTR(field)));
        return;
    }
    case CFieldExchange::RebindParam:
        *length = rs->IsParamStatusNull(index) ? SQL_NULL_DATA : bytes();
        return;
    case CFieldExchange::BindFieldToColumn: {
        const SQLULEN characters = BufferLength(rs->m_rgODBCFieldInfos[index], SQLULEN(SQLLEN(maximum))) + 1;
        if (characters > INT_MAX) impl__AfxThrowMemoryException__YAXXZ();
        value.GetBufferSetLength(int(characters));
        value.ReleaseBuffer();
        value.LockBuffer();
        const RETCODE code = ::SQLBindCol(rs->m_hstmt, SQLUSMALLINT(field), cType, value.GetBuffer(),
            SQLLEN(characters) * width, length);
        if (!rs->Check(code)) rs->ThrowDBException(code, nullptr);
        rs->m_mapFieldIndex.SetAt(&value, reinterpret_cast<void*>(UINT_PTR(field)));
        return;
    }
    case CFieldExchange::Fixup:
        if (*length == SQL_NULL_DATA) {
            rs->SetNullFieldStatus(index);
            value.GetBufferSetLength(0);
            return;
        }
        // The driver wrote behind the back of the string.
        value.GetBuffer();
        value.ReleaseBuffer();
        if (rs->m_pDatabase && rs->m_pDatabase->m_bStripTrailingSpaces) {
            openmfc::detail::StripTrailingTextSpaces(value.GetBuffer());
            value.ReleaseBuffer();
        }
        *length = bytes();
        return;
    case CFieldExchange::MarkForAddNew:
        if (!value.IsEmpty()) {
            rs->SetDirtyFieldStatus(index);
            rs->ClearNullFieldStatus(index);
        }
        return;
    case CFieldExchange::MarkForUpdate:
        // An empty string means NULL here.
        if (value.IsEmpty()) rs->SetNullFieldStatus(index);
        else rs->ClearNullFieldStatus(index);
        fx->Default(name, &value, length, cType, SQLULEN(bytes()), SQLULEN(maximum));
        return;
    case CFieldExchange::SetFieldNull:
        if ((!fx->m_pvField && fx->m_nFieldType == CFieldExchange::outputColumn) || fx->m_pvField == &value) {
            if (fx->m_bField) {
                rs->SetNullFieldStatus(index);
                value.GetBufferSetLength(0);
                *length = SQL_NULL_DATA;
            } else {
                rs->ClearNullFieldStatus(index);
                *length = SQL_NTS;
            }
        }
        return;
    case CFieldExchange::StoreField:
        impl__AfxStoreField__YAXAEAVCRecordset__IPEAX_Z(rs, field, &value);
        return;
    case CFieldExchange::LoadField:
        impl__AfxLoadField__YAXAEAVCRecordset__IPEAXPEA_J_Z(rs, field, &value, length);
        return;
    case CFieldExchange::AllocCache: {
        void* cache = std::malloc(sizeof(String));  // FreeDataCache uses free
        if (!cache) impl__AfxThrowMemoryException__YAXXZ();
        rs->m_rgFieldInfos[index].m_pvDataCache = new (cache) String;
        rs->m_rgFieldInfos[index].m_nDataType = TextTraits<String>::cacheType;
        return;
    }
    default:
        fx->Default(name, const_cast<void*>(static_cast<const void*>(value.GetString())), length, cType,
            SQLULEN(bytes()), SQLULEN(maximum));
        return;
    }
}

}
// Symbol: ?RFX_Text@@YAXPEAVCFieldExchange@@PEB_WAEAV?$CStringT@DV?$StrTraitMFC_DLL@DV?$ChTraitsCRT@D@ATL@@@@@ATL@@HHF@Z
extern "C" void MS_ABI impl__RFX_Text__YAXPEAVCFieldExchange__PEB_WAEAV__CStringT_DV__StrTraitMFC_DLL_DV__ChTraitsCRT_D_ATL_____ATL__HHF_Z(CFieldExchange* pFX, const wchar_t* szName, void* value, int nMaxLength, int nColumnType, short nScale)
{
    ExchangeText(pFX, szName, *static_cast<CStringA*>(value), nMaxLength, nColumnType, nScale);
}

// Symbol: ?RFX_Text@@YAXPEAVCFieldExchange@@PEB_WAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HHF@Z
extern "C" void MS_ABI impl__RFX_Text__YAXPEAVCFieldExchange__PEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HHF_Z(CFieldExchange* pFX, const wchar_t* szName, void* value, int nMaxLength, int nColumnType, short nScale)
{
    ExchangeText(pFX, szName, *static_cast<CString*>(value), nMaxLength, nColumnType, nScale);
}

