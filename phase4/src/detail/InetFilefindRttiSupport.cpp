#include "InetFilefindRttiSupport.h"
#include "detail/CFileFindSupport.h"
extern "C" void MS_ABI impl__AfxThrowNotSupportedException__YAXXZ();

namespace openmfc { namespace detail { namespace inetfilefindrtti {
bool HasFileTime(const FILETIME& ft) {
    return ft.dwLowDateTime != 0 || ft.dwHighDateTime != 0;
}
long long FileTimeToCTimeValue(const FILETIME& ft) {
    return openmfc::detail::cfilefind::FileTimeToCTime(ft);
}
const wchar_t* LocatorString(const CGopherLocator* locator) { return locator ? locator->m_Locator.GetString() : L""; }
// Retail 0x2317a0 / 0x231770 / 0x231820 read the real GOPHER_FIND_DATA record.
CString FinderName(const CGopherFileFind* finder) {
    return finder && finder->m_pFoundInfo ? CString(static_cast<const GOPHER_FIND_DATAW*>(finder->m_pFoundInfo)->DisplayString) : CString();
}
CString FinderLocator(const CGopherFileFind* finder) {
    return CString(static_cast<const GOPHER_FIND_DATAW*>(finder->m_pFoundInfo)->Locator);
}
FILETIME FinderWriteTime(const CGopherFileFind* finder) {
    return finder && finder->m_pFoundInfo ? static_cast<const GOPHER_FIND_DATAW*>(finder->m_pFoundInfo)->LastModificationTime : FILETIME{};
}
ULONGLONG FinderLength(const CGopherFileFind* finder) {
    if (!finder || !finder->m_pFoundInfo) return 0;
    const auto* data=static_cast<const GOPHER_FIND_DATAW*>(finder->m_pFoundInfo);
    return (ULONGLONG(data->SizeHigh)<<32)|data->SizeLow;
}
CString FinderUrl(const CGopherFileFind*) { impl__AfxThrowNotSupportedException__YAXXZ(); return CString(); }
CString FormatGopherAttribute(const GOPHER_ATTRIBUTE_TYPE& attr) {
    CString value;
    switch (attr.AttributeId) {
    case GOPHER_ATTRIBUTE_ID_ADMIN:
        if (attr.AttributeType.Admin.Comment) {
            value = attr.AttributeType.Admin.Comment;
        }
        if (attr.AttributeType.Admin.EmailAddress) {
            if (!value.IsEmpty()) value += L" ";
            value += attr.AttributeType.Admin.EmailAddress;
        }
        break;
    case GOPHER_ATTRIBUTE_ID_MOD_DATE: {
        const FILETIME& ft = attr.AttributeType.ModDate.DateAndTime;
        value.Format(L"%08lx:%08lx",
                     static_cast<unsigned long>(ft.dwHighDateTime),
                     static_cast<unsigned long>(ft.dwLowDateTime));
        break;
    }
    case GOPHER_ATTRIBUTE_ID_TTL:
        value.Format(L"%lu", static_cast<unsigned long>(attr.AttributeType.Ttl.Ttl));
        break;
    case GOPHER_ATTRIBUTE_ID_SCORE:
        value.Format(L"%d", attr.AttributeType.Score.Score);
        break;
    case GOPHER_ATTRIBUTE_ID_RANGE:
        value.Format(L"%d-%d",
                     attr.AttributeType.ScoreRange.LowerBound,
                     attr.AttributeType.ScoreRange.UpperBound);
        break;
    case GOPHER_ATTRIBUTE_ID_SITE:
        if (attr.AttributeType.Site.Site) value = attr.AttributeType.Site.Site;
        break;
    case GOPHER_ATTRIBUTE_ID_ORG:
        if (attr.AttributeType.Organization.Organization) {
            value = attr.AttributeType.Organization.Organization;
        }
        break;
    case GOPHER_ATTRIBUTE_ID_LOCATION:
        if (attr.AttributeType.Location.Location) value = attr.AttributeType.Location.Location;
        break;
    case GOPHER_ATTRIBUTE_ID_GEOG:
        value.Format(L"%d %d %d, %d %d %d",
                     attr.AttributeType.GeographicalLocation.DegreesNorth,
                     attr.AttributeType.GeographicalLocation.MinutesNorth,
                     attr.AttributeType.GeographicalLocation.SecondsNorth,
                     attr.AttributeType.GeographicalLocation.DegreesEast,
                     attr.AttributeType.GeographicalLocation.MinutesEast,
                     attr.AttributeType.GeographicalLocation.SecondsEast);
        break;
    case GOPHER_ATTRIBUTE_ID_TIMEZONE:
        value.Format(L"%d", attr.AttributeType.TimeZone.Zone);
        break;
    case GOPHER_ATTRIBUTE_ID_PROVIDER:
        if (attr.AttributeType.Provider.Provider) value = attr.AttributeType.Provider.Provider;
        break;
    case GOPHER_ATTRIBUTE_ID_VERSION:
        if (attr.AttributeType.Version.Version) value = attr.AttributeType.Version.Version;
        break;
    case GOPHER_ATTRIBUTE_ID_ABSTRACT:
        if (attr.AttributeType.Abstract.ShortAbstract) {
            value = attr.AttributeType.Abstract.ShortAbstract;
        }
        if (attr.AttributeType.Abstract.AbstractFile) {
            if (!value.IsEmpty()) value += L" ";
            value += attr.AttributeType.Abstract.AbstractFile;
        }
        break;
    case GOPHER_ATTRIBUTE_ID_VIEW:
        if (attr.AttributeType.View.ContentType) value = attr.AttributeType.View.ContentType;
        if (attr.AttributeType.View.Language) {
            if (!value.IsEmpty()) value += L"; ";
            value += attr.AttributeType.View.Language;
        }
        if (attr.AttributeType.View.Size) {
            value.AppendFormat(L" (%lu)", static_cast<unsigned long>(attr.AttributeType.View.Size));
        }
        break;
    case GOPHER_ATTRIBUTE_ID_TREEWALK:
        value = attr.AttributeType.Veronica.TreeWalk ? L"TRUE" : L"FALSE";
        break;
    case GOPHER_ATTRIBUTE_ID_UNKNOWN:
    default:
        if (attr.AttributeType.Unknown.Text) value = attr.AttributeType.Unknown.Text;
        break;
    }
    return value;
}
void FillLocator_InetFilefindRtti(CGopherLocator* out,const CString& locator) { new(out) CGopherLocator(locator.GetString(),static_cast<DWORD>(locator.GetLength())); }
void CloseGopherFinder(CGopherFileFind* finder) { if (finder) finder->CFileFind::Close(); }
int FindGopher(CGopherFileFind* finder,const wchar_t* locator,const wchar_t* search,DWORD flags,bool allocateCurrent) {
    // Retail 0x231560 / 0x2315e0 keep the first result in the lookahead buffer.
    finder->CFileFind::Close();
    finder->m_pNextInfo=impl___2_YAPEAX_K_Z(sizeof(GOPHER_FIND_DATAW));
    if (allocateCurrent) finder->m_pFoundInfo=impl___2_YAPEAX_K_Z(sizeof(GOPHER_FIND_DATAW));
    finder->m_hContext=::GopherFindFirstFileW(finder->m_pConnection->m_hConnection,locator,search,
        static_cast<GOPHER_FIND_DATAW*>(finder->m_pNextInfo),flags,finder->m_dwContext);
    if (!finder->m_hContext) finder->CFileFind::Close();
    return finder->m_hContext!=nullptr;
}
static_assert(sizeof(GOPHER_FIND_DATAW)==0x634 && offsetof(GOPHER_FIND_DATAW,SizeLow)==0x108 &&
    offsetof(GOPHER_FIND_DATAW,SizeHigh)==0x10c && offsetof(GOPHER_FIND_DATAW,LastModificationTime)==0x110 &&
    offsetof(GOPHER_FIND_DATAW,Locator)==0x118,"retail gopher record");
} } }  // namespace openmfc::detail::inetfilefindrtti
