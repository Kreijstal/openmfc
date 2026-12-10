// GopherFileFind — OpenMFC implementation.
// Sources: inetcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/InetcoreSupport.h"

GopherFileFind::GopherFileFind(CFtpConnection* pFtp, DWORD_PTR dwContext)
    : CFtpFileFind(pFtp, dwContext) {}
GopherFileFind::~GopherFileFind() {}
CString GopherFileFind::GetFileName() const { return CFileFind::GetFileName(); }
CString GopherFileFind::GetScreenName() const { return CFileFind::GetFileName(); }
CGopherLocator GopherFileFind::GetLocator() const {
    CString locator = m_strRoot;
    if (locator.IsEmpty()) locator = CFileFind::GetFileName();
    CGopherLocator loc;
    FillLocator_Inetcore(&loc, locator);
    return loc;
}
int GopherFileFind::GetFileLength(DWORD_PTR& dwLength) const {
    dwLength = m_pFoundInfo ? (static_cast<DWORD_PTR>(FoundData().nFileSizeHigh) << 32) | FoundData().nFileSizeLow : 0;
    return 1;
}
