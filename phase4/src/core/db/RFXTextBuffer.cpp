// Exchange of text fields in character arrays. An array holds nMaxLength characters and a terminator.
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"
#include "openmfc/afxdb.h"
#include "detail/RFXTextFixup.h"
#include <vector>
#include <climits>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#ifdef __GNUC__
#define MS_ABI __attribute__((ms_abi))
#else
#define MS_ABI
#endif
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();
namespace {
constexpr BYTE kDirtyField = 1, kNullField = 2;   // bits of the field status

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

inline size_t TextLength(const wchar_t* text) { return std::wcslen(text); }
inline size_t TextLength(const char* text) { return std::strlen(text); }

template <class Char>
void ExchangeText(CFieldExchange* fx, const wchar_t* name, Char* value, int maximum, int columnType, short scale)
{
    if (!fx || !name || !value) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    UINT field;
    if (!fx->IsFieldType(&field)) return;
    constexpr SQLLEN width = sizeof(Char);
    constexpr int cType = width == 2 ? SQL_C_WCHAR : SQL_C_CHAR;
    constexpr int cacheType = width == 2 ? 18 : 19;
    CRecordset* rs = fx->m_prs;
    const DWORD index = field - 1;
    SQLLEN* length = rs->GetFieldLengthBuffer(index, fx->m_nFieldType);
    auto bytes = [&] { return SQLLEN(TextLength(value)) * width; };

    switch (fx->m_nOperation) {
    case CFieldExchange::BindParam: {
        *length = rs->IsParamStatusNull(index) ? SQL_NULL_DATA : SQL_NTS;
        const RETCODE code = ::SQLBindParameter(fx->m_hstmt, SQLUSMALLINT(field), SQLSMALLINT(fx->m_nFieldType), cType,
            SQLSMALLINT(columnType), SQLULEN(SQLLEN(maximum)), scale, value, maximum * width, length);
        if (code != SQL_SUCCESS) rs->ThrowDBException(code, fx->m_hstmt);
        rs->m_mapParamIndex.SetAt(value, reinterpret_cast<void*>(UINT_PTR(field)));
        return;
    }
    case CFieldExchange::RebindParam:
        *length = rs->IsParamStatusNull(index) ? SQL_NULL_DATA : bytes();
        return;
    case CFieldExchange::BindFieldToColumn: {
        const SQLULEN characters = BufferLength(rs->m_rgODBCFieldInfos[index], SQLULEN(SQLLEN(maximum)));
        if (characters >= INT_MAX) {  // a negative maximum
            impl__AfxThrowInvalidArgException__YAXXZ();
            return;
        }
        value[characters] = 0;
        const RETCODE code = ::SQLBindCol(rs->m_hstmt, SQLUSMALLINT(field), cType, value,
            SQLLEN(characters + 1) * width, length);
        if (!rs->Check(code)) rs->ThrowDBException(code, nullptr);
        rs->m_mapFieldIndex.SetAt(value, reinterpret_cast<void*>(UINT_PTR(field)));
        return;
    }
    case CFieldExchange::Fixup:
        if (*length == SQL_NULL_DATA) {
            rs->SetNullFieldStatus(index);
            *value = 0;
            return;
        }
        if (rs->m_pDatabase && rs->m_pDatabase->m_bStripTrailingSpaces) openmfc::detail::StripTrailingTextSpaces(value);
        *length = bytes();
        return;
    case CFieldExchange::MarkForAddNew:
        if (*value) {
            rs->SetDirtyFieldStatus(index);
            rs->ClearNullFieldStatus(index);
        }
        return;
    case CFieldExchange::MarkForUpdate:
        // An empty string means NULL here.
        if (*value) rs->ClearNullFieldStatus(index);
        else rs->SetNullFieldStatus(index);
        break;
    case CFieldExchange::SetFieldNull:
        if ((!fx->m_pvField && fx->m_nFieldType == CFieldExchange::outputColumn) || fx->m_pvField == value) {
            // The characters stay, unlike those of a CString.
            if (fx->m_bField) {
                rs->SetNullFieldStatus(index);
                *length = SQL_NULL_DATA;
            } else {
                rs->ClearNullFieldStatus(index);
                *length = SQL_NTS;
            }
        }
        return;
    case CFieldExchange::AllocCache: {
        auto* cache = static_cast<Char*>(std::calloc(maximum > 0 ? size_t(maximum) + 1 : 1, sizeof(Char)));
        if (!cache) impl__AfxThrowMemoryException__YAXXZ();
        rs->m_rgFieldInfos[index].m_pvDataCache = cache;
        rs->m_rgFieldInfos[index].m_nDataType = cacheType;
        return;
    }
    case CFieldExchange::LoadField: {
        const auto& saved = rs->m_rgFieldInfos[index];
        if (!saved.m_pvDataCache && !(saved.m_bStatus & kNullField)) {
            if (saved.m_bStatus & kDirtyField) rs->SetDirtyFieldStatus(index);
            *length = 0;
            return;
        }
        // The length and the status come back, but an array keeps its text.
        std::vector<Char> text(maximum > 0 ? size_t(maximum) + 1 : 1);
        fx->Default(name, text.data(), length, cType, 0, SQLULEN(maximum));
        return;
    }
    default:
        break;
    }
    fx->Default(name, value, length, cType, SQLULEN(bytes()), SQLULEN(maximum));
}

}
// Symbol: ?RFX_Text@@YAXPEAVCFieldExchange@@PEB_WPEADHHF@Z
extern "C" void MS_ABI impl__RFX_Text__YAXPEAVCFieldExchange__PEB_WPEADHHF_Z(CFieldExchange* pFX, const wchar_t* szName, char* value, int nMaxLength, int nColumnType, short nScale)
{
    ExchangeText(pFX, szName, value, nMaxLength, nColumnType, nScale);
}

// Symbol: ?RFX_Text@@YAXPEAVCFieldExchange@@PEB_WPEA_WHHF@Z
extern "C" void MS_ABI impl__RFX_Text__YAXPEAVCFieldExchange__PEB_WPEA_WHHF_Z(CFieldExchange* pFX, const wchar_t* szName, wchar_t* value, int nMaxLength, int nColumnType, short nScale)
{
    ExchangeText(pFX, szName, value, nMaxLength, nColumnType, nScale);
}

