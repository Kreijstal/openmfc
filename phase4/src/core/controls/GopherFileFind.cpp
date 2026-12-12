// CGopherFileFind — native GOPHER_FIND_DATAW buffers, retail 0x231490..0x231845.
#define OPENMFC_APPCORE_IMPL
#include "detail/InetcoreSupport.h"
#include "detail/InetFilefindRttiSupport.h"
#include "detail/CFileFindSupport.h"
extern "C" void MS_ABI impl__AfxThrowNotSupportedException__YAXXZ();

CGopherFileFind::CGopherFileFind(CGopherConnection* connection,DWORD_PTR context)
    : CFileFind(),m_pConnection(connection),m_dwContext(context==1 ? connection->m_dwContext : context) {
    OpenMFC_InstallRetailVft_CGopherFileFind(this);
}
CGopherFileFind::~CGopherFileFind() {
    OpenMFC_InstallRetailVft_CGopherFileFind(this);
    CFileFind::Close();
}
int CGopherFileFind::FindFile(CGopherLocator& locator,const wchar_t* search,DWORD flags) {
    return openmfc::detail::inetfilefindrtti::FindGopher(this,locator.m_Locator.GetString(),search,flags,true);
}
int CGopherFileFind::FindFile(const wchar_t* search,DWORD flags) {
    return openmfc::detail::inetfilefindrtti::FindGopher(this,nullptr,search,flags);
}
int CGopherFileFind::FindNextFile() {
    // Retail 0x231690 advances by swapping current and lookahead, even at EOF.
    if (!m_hContext) return FALSE;
    if (!m_pFoundInfo) m_pFoundInfo=impl___2_YAPEAX_K_Z(sizeof(GOPHER_FIND_DATAW));
    void* current=m_pFoundInfo;m_pFoundInfo=m_pNextInfo;m_pNextInfo=current;
    return ::InternetFindNextFileW(m_hContext,m_pNextInfo);
}
void CGopherFileFind::CloseContext() {
    if (m_hContext && m_hContext!=INVALID_HANDLE_VALUE) {
        ::InternetCloseHandle(m_hContext);m_hContext=nullptr;
    }
}
int CGopherFileFind::IsDots() const { return FALSE; } // retail 0x71e0
int CGopherFileFind::GetLastWriteTime(FILETIME* time) const {
    if (!m_pFoundInfo || !time) return FALSE;
    *time=static_cast<const GOPHER_FIND_DATAW*>(m_pFoundInfo)->LastModificationTime;return TRUE;
}
int CGopherFileFind::GetLastAccessTime(FILETIME* time) const { return GetLastWriteTime(time); }
int CGopherFileFind::GetCreationTime(FILETIME* time) const { return GetLastWriteTime(time); }
int CGopherFileFind::GetLastWriteTime(long long& time) const {
    if (!m_pFoundInfo) return FALSE;
    time=openmfc::detail::cfilefind::FileTimeToCTime(static_cast<const GOPHER_FIND_DATAW*>(m_pFoundInfo)->LastModificationTime);
    return TRUE;
}
int CGopherFileFind::GetLastAccessTime(long long& time) const { return GetLastWriteTime(time); }
int CGopherFileFind::GetCreationTime(long long& time) const { return GetLastWriteTime(time); }
CGopherLocator CGopherFileFind::GetLocator() const {
    const wchar_t* text=static_cast<const GOPHER_FIND_DATAW*>(m_pFoundInfo)->Locator;
    return CGopherLocator(text,static_cast<DWORD>(wcslen(text)));
}
CString CGopherFileFind::GetScreenName() const { return openmfc::detail::inetfilefindrtti::FinderName(this); }
ULONGLONG CGopherFileFind::GetLength() const { return openmfc::detail::inetfilefindrtti::FinderLength(this); }
int CGopherFileFind::GetFileLength(DWORD_PTR& length) const { length=CGopherFileFind::GetLength();return TRUE; }
// Retail 0x22b370 rejects the filesystem-only getters.
CString CGopherFileFind::GetFileName() const { impl__AfxThrowNotSupportedException__YAXXZ();return CString(); }
CString CGopherFileFind::GetFilePath() const { impl__AfxThrowNotSupportedException__YAXXZ();return CString(); }
CString CGopherFileFind::GetFileTitle() const { impl__AfxThrowNotSupportedException__YAXXZ();return CString(); }
CString CGopherFileFind::GetFileURL() const { impl__AfxThrowNotSupportedException__YAXXZ();return CString(); }
CString CGopherFileFind::GetRoot() const { impl__AfxThrowNotSupportedException__YAXXZ();return CString(); }
