// Exchange of CTime and COleDateTime fields through timestamps that the recordset owns.
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"
#include "openmfc/afxdb.h"
#include "openmfc/afxole.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#ifdef __GNUC__
#define MS_ABI __attribute__((ms_abi))
#else
#define MS_ABI
#endif
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowOleException__YAXJ_Z(long);
extern "C" void MS_ABI impl__AfxLoadField__YAXAEAVCRecordset__IPEAXPEA_J_Z(CRecordset*,UINT,void*,SQLLEN*);
namespace {
// ATL::CTime is { __time64_t m_time }; this codebase declares no CTime, so the
// RFX_Date(CTime&) export sees the object through this view.
struct RetailCTime { __int64 m_time; };
static_assert(sizeof(RetailCTime) == 8, "ATL::CTime is a single __time64_t");

void CTimeToTimestamp(const RetailCTime& value,TIMESTAMP_STRUCT* ts)
{
    // A time outside of the range of the C library gives a timestamp that the driver rejects.
    tm local{};
    __time64_t time = value.m_time;
    *ts = TIMESTAMP_STRUCT{};
    if (::_localtime64_s(&local, &time) != 0) {
        ts->hour = ts->minute = ts->second = SQLUSMALLINT(-1);
        return;
    }
    ts->year = SQLSMALLINT(local.tm_year + 1900);
    ts->month = SQLUSMALLINT(local.tm_mon + 1);
    ts->day = SQLUSMALLINT(local.tm_mday);
    ts->hour = SQLUSMALLINT(local.tm_hour);
    ts->minute = SQLUSMALLINT(local.tm_min);
    ts->second = SQLUSMALLINT(local.tm_sec);
}
void TimestampToCTime(const TIMESTAMP_STRUCT& ts, RetailCTime& value)
{
    __time64_t time = -1;
    if (ts.year >= 1900 && ts.month >= 1 && ts.month <= 12 && ts.day >= 1 && ts.day <= 31 && ts.hour <= 23 &&
        ts.minute <= 59 && ts.second <= 59) {
        tm local{};
        local.tm_year = ts.year - 1900;
        local.tm_mon = ts.month - 1;
        local.tm_mday = ts.day;
        local.tm_hour = ts.hour;
        local.tm_min = ts.minute;
        local.tm_sec = ts.second;
        local.tm_isdst = -1;
        time = ::_mktime64(&local);
    }
    if (time == -1) impl__AfxThrowOleException__YAXJ_Z(E_INVALIDARG);
    value.m_time = time;
}

void OleDateTimeToTimestamp(const COleDateTime& value,TIMESTAMP_STRUCT* ts)
{
    UDATE date{};
    *ts = TIMESTAMP_STRUCT{};
    if (value.m_status == COleDateTime::DT_VALID && SUCCEEDED(::VarUdateFromDate(value.m_dt, 0, &date))) {
        ts->year = SQLSMALLINT(date.st.wYear);
        ts->month = date.st.wMonth;
        ts->day = date.st.wDay;
        ts->hour = date.st.wHour;
        ts->minute = date.st.wMinute;
        ts->second = date.st.wSecond;
    } else {
        // Nothing a driver accepts.
        ts->year = -1;
        ts->month = ts->day = ts->hour = ts->minute = ts->second = SQLUSMALLINT(-1);
    }
}
void TimestampToOleDateTime(const TIMESTAMP_STRUCT& ts, COleDateTime& value)
{
    // VarDateFromUdate would accept dates like February 30 and two-digit years.
    static const int days[] = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const bool leap = ts.year % 4 == 0 && (ts.year % 100 != 0 || ts.year % 400 == 0);
    UDATE date{};
    value.m_status = COleDateTime::DT_INVALID;
    value.m_dt = 0;
    if (ts.year < 100 || ts.year > 9999 || ts.month < 1 || ts.month > 12 || ts.day < 1 || ts.day > days[ts.month - 1] ||
        (ts.month == 2 && ts.day == 29 && !leap) || ts.hour > 23 || ts.minute > 59 || ts.second > 59)
        return;
    date.st.wYear = WORD(ts.year);
    date.st.wMonth = ts.month;
    date.st.wDay = ts.day;
    date.st.wHour = ts.hour;
    date.st.wMinute = ts.minute;
    date.st.wSecond = ts.second;
    if (SUCCEEDED(::VarDateFromUdate(&date, 0, &value.m_dt))) value.m_status = COleDateTime::DT_VALID;
}

struct CTimeTraits {
    typedef RetailCTime value_type;
    static constexpr int cacheType=8,bytes=8,initializedBytes=8;
    static constexpr bool ole=false;
    static bool IsPseudoNull(const RetailCTime& v) { return v.m_time == 0; }
    static void SetPseudoNull(RetailCTime& v) { v.m_time = 0; }
    static void ToTimestamp(const RetailCTime& v, TIMESTAMP_STRUCT* ts) { CTimeToTimestamp(v, ts); }
    static void FromTimestamp(const TIMESTAMP_STRUCT& ts, RetailCTime& v) { TimestampToCTime(ts, v); }
};
struct OleDateTimeTraits {
    typedef COleDateTime value_type;
    static constexpr int cacheType=16,bytes=16,initializedBytes=12;
    static constexpr bool ole=true;
    static bool IsPseudoNull(const COleDateTime& v) { return v.m_status == COleDateTime::DT_NULL; }
    static void SetPseudoNull(COleDateTime& v) { v.m_status = COleDateTime::DT_NULL; }
    static void ToTimestamp(const COleDateTime& v, TIMESTAMP_STRUCT* ts) { OleDateTimeToTimestamp(v, ts); }
    static void FromTimestamp(const TIMESTAMP_STRUCT& ts, COleDateTime& v) { TimestampToOleDateTime(ts, v); }
};


void* Allocate(size_t bytes) {
    void* data=std::malloc(bytes);
    if(!data)impl__AfxThrowMemoryException__YAXXZ();return data;
}
TIMESTAMP_STRUCT* CreateProxy(CRecordset* rs,DWORD index,bool parameter) {
    auto*& proxies=parameter?rs->m_pvParamProxy:rs->m_pvFieldProxy;
    auto& count=parameter?rs->m_nProxyParams:rs->m_nProxyFields;
    UINT fields=parameter?rs->m_nParams:rs->m_nFields;
    if(!proxies) {
        proxies=static_cast<void**>(Allocate(size_t(fields)*sizeof(void*)));
        std::memset(proxies,0,size_t(fields)*sizeof(void*));count=fields;
    }
    if(!proxies[index])proxies[index]=Allocate(sizeof(TIMESTAMP_STRUCT));
    return static_cast<TIMESTAMP_STRUCT*>(proxies[index]);
}
TIMESTAMP_STRUCT* Proxy(CRecordset* rs,DWORD index,bool parameter=false) {
    return static_cast<TIMESTAMP_STRUCT*>((parameter?rs->m_pvParamProxy:rs->m_pvFieldProxy)[index]);
}
template<class Traits>
void RfxDateProxied(CFieldExchange* fx,const wchar_t* name,typename Traits::value_type* value) {
    if(!fx || !name) {impl__AfxThrowInvalidArgException__YAXXZ();return;}
    UINT field;if(!fx->IsFieldType(&field))return;
    CRecordset* rs=fx->m_prs;
    if(!rs) {impl__AfxThrowInvalidArgException__YAXXZ();return;}
    DWORD index=field-1;SQLLEN* length=rs->GetFieldLengthBuffer(index,fx->m_nFieldType);
    if(!length) {impl__AfxThrowInvalidArgException__YAXXZ();return;}
    switch(fx->m_nOperation) {
    case CFieldExchange::BindParam: {
        rs->m_bRebindParams=TRUE;
        bool null=rs->IsParamStatusNull(index)!=0;
        TIMESTAMP_STRUCT* proxy=Traits::ole && null ? nullptr:CreateProxy(rs,index,true);
        if(null)*length=SQL_NULL_DATA;
        else {Traits::ToTimestamp(*value,proxy);*length=sizeof(TIMESTAMP_STRUCT);}
        auto code=::SQLBindParameter(fx->m_hstmt,SQLUSMALLINT(field),SQLSMALLINT(fx->m_nFieldType),SQL_C_TIMESTAMP,SQL_TIMESTAMP,23,0,proxy,0,length);
        if(code!=SQL_SUCCESS)rs->ThrowDBException(code,fx->m_hstmt);
        rs->m_mapParamIndex.SetAt(value,reinterpret_cast<void*>(UINT_PTR(field)));return;
    }
    case CFieldExchange::RebindParam:
        if(rs->IsParamStatusNull(index))*length=SQL_NULL_DATA;
        else *length=sizeof(TIMESTAMP_STRUCT);
        if constexpr(Traits::ole) {
            if(rs->m_nProxyParams)Traits::ToTimestamp(*value,Proxy(rs,index,true));
        } else if(!rs->IsParamStatusNull(index))Traits::ToTimestamp(*value,Proxy(rs,index,true));
        return;
    case CFieldExchange::BindFieldToColumn: {
        auto* proxy=CreateProxy(rs,index,false);
        auto code=::SQLBindCol(rs->m_hstmt,SQLUSMALLINT(field),SQL_C_TIMESTAMP,proxy,sizeof(TIMESTAMP_STRUCT),length);
        if(!rs->Check(code))rs->ThrowDBException(code,nullptr);
        rs->m_mapFieldIndex.SetAt(value,reinterpret_cast<void*>(UINT_PTR(field)));return;
    }
    case CFieldExchange::BindFieldForUpdate:
        if(rs->m_nProxyFields) {
            auto* proxy=Proxy(rs,index);Traits::ToTimestamp(*value,proxy);
            fx->Default(name,proxy,length,SQL_C_TIMESTAMP,sizeof(TIMESTAMP_STRUCT),23);
        }
        return;
    case CFieldExchange::Fixup: {
        const bool parameter=fx->m_nFieldType!=CFieldExchange::outputColumn;
        if(*length==SQL_NULL_DATA) {rs->SetNullFieldStatus(index);Traits::SetPseudoNull(*value);}
        else if constexpr(Traits::ole)Traits::FromTimestamp(*Proxy(rs,index,parameter),*value);
        else {
            try {Traits::FromTimestamp(*Proxy(rs,index,parameter),*value);}
            catch(CException* error) {error->Delete();rs->SetNullFieldStatus(index);Traits::SetPseudoNull(*value);}
        }
        return;
    }
    case CFieldExchange::MarkForAddNew:
        if(!Traits::IsPseudoNull(*value)) {rs->SetDirtyFieldStatus(index);rs->ClearNullFieldStatus(index);}return;
    case CFieldExchange::MarkForUpdate:
        if(!Traits::IsPseudoNull(*value))rs->ClearNullFieldStatus(index);
        break;
    case CFieldExchange::SetFieldNull:
        if((!fx->m_pvField && fx->m_nFieldType==0) || fx->m_pvField==value) {
            if(fx->m_bField) {rs->SetNullFieldStatus(index);Traits::SetPseudoNull(*value);*length=SQL_NULL_DATA;}
            else {rs->ClearNullFieldStatus(index);*length=sizeof(TIMESTAMP_STRUCT);}
        }
        return;
    case CFieldExchange::AllocCache: {
        void* cache=Allocate(Traits::bytes);std::memset(cache,0,Traits::initializedBytes);
        rs->m_rgFieldInfos[index].m_pvDataCache=cache;rs->m_rgFieldInfos[index].m_nDataType=Traits::cacheType;return;
    }
    case CFieldExchange::LoadField:
        impl__AfxLoadField__YAXAEAVCRecordset__IPEAXPEA_J_Z(rs,field,value,length);
        if(!rs->IsFieldStatusNull(index))Traits::ToTimestamp(*value,Proxy(rs,index));
        return;
    case CFieldExchange::NameValue:
        if(rs->IsFieldStatusDirty(index)) {*fx->m_pstr+=name;*fx->m_pstr+=L"=";}
        [[fallthrough]];
    case CFieldExchange::Value: {
        if(!rs->IsFieldStatusDirty(index))return;
        auto* proxy=Proxy(rs,index);
        if(rs->IsFieldStatusNull(index))*length=SQL_NULL_DATA;
        else {Traits::ToTimestamp(*value,proxy);*length=sizeof(TIMESTAMP_STRUCT);}
        if(rs->m_dwOptions&CRecordset::optimizeBulkAdd)return;
        *fx->m_pstr+=L"?";*fx->m_pstr+=fx->m_lpszSeparator;++fx->m_nParamFields;
        // The return code is not checked, unlike in CFieldExchange::Default.
        ::SQLBindParameter(fx->m_hstmt,SQLUSMALLINT(fx->m_nParamFields),SQL_PARAM_INPUT,SQL_C_TIMESTAMP,
            rs->m_rgODBCFieldInfos[index].m_nSQLType,23,0,proxy,0,length);return;
    }
    default:break;
    }
    fx->Default(name,value,length,SQL_C_TIMESTAMP,Traits::bytes,23);
}
static_assert(sizeof(COleDateTime)==16,"COleDateTime size");
}
// Symbol: ?RFX_Date@@YAXPEAVCFieldExchange@@PEB_WAEAVCOleDateTime@ATL@@@Z
extern "C" void MS_ABI impl__RFX_Date__YAXPEAVCFieldExchange__PEB_WAEAVCOleDateTime_ATL___Z(CFieldExchange* pFX, const wchar_t* szName, COleDateTime* value)
{
    RfxDateProxied<OleDateTimeTraits>(pFX, szName, value);
}

// Symbol: ?RFX_Date@@YAXPEAVCFieldExchange@@PEB_WAEAVCTime@ATL@@@Z
extern "C" void MS_ABI impl__RFX_Date__YAXPEAVCFieldExchange__PEB_WAEAVCTime_ATL___Z(CFieldExchange* pFX, const wchar_t* szName, RetailCTime* value)
{
    RfxDateProxied<CTimeTraits>(pFX, szName, value);
}

