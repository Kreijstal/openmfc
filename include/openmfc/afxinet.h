// OpenMFC Internet (WinInet) Classes
// ABI-compatible declarations for mfc140u.dll internet/socket exports
#pragma once

#ifndef OPENMFC_AFXINET_H
#define OPENMFC_AFXINET_H

#include "afxwin.h"
#include <wininet.h>

// Avoid Win32 UNICODE alias macros colliding with member function names.
#ifdef GetObject
#undef GetObject
#endif
#ifdef SetCurrentDirectory
#undef SetCurrentDirectory
#endif
#ifdef CreateDirectory
#undef CreateDirectory
#endif
#ifdef RemoveDirectory
#undef RemoveDirectory
#endif
#ifdef GetCurrentDirectory
#undef GetCurrentDirectory
#endif

//=============================================================================
// Forward declarations
//=============================================================================
class CInternetSession;
void AFXAPI AfxThrowInternetException(DWORD_PTR context,DWORD error = 0);
class CInternetConnection;
class CInternetFile;
class CHttpConnection;
class CHttpFile;
class CFtpConnection;
class CFtpFileFind;
class CGopherConnection;
class CGopherFile;
class CGopherFileFind;
class CGopherLocator;
class CFileFind;

//=============================================================================
// CInternetSession - Manages WinInet sessions
//=============================================================================
class CInternetSession : public CObject {
    DECLARE_DYNAMIC(CInternetSession)
public:
    CInternetSession(const wchar_t* pstrAgent = nullptr,
                     DWORD_PTR dwContext = 1,
                     DWORD dwAccessType = INTERNET_OPEN_TYPE_PRECONFIG,
                     const wchar_t* pstrProxyName = nullptr,
                     const wchar_t* pstrProxyBypass = nullptr,
                     DWORD dwFlags = 0);
    virtual ~CInternetSession();

    // Operations
    CHttpConnection* GetHttpConnection(const wchar_t* pstrServer,
                                        INTERNET_PORT nPort = INTERNET_DEFAULT_HTTP_PORT,
                                        const wchar_t* pstrUserName = nullptr,
                                        const wchar_t* pstrPassword = nullptr);
    CHttpConnection* GetHttpConnection(const wchar_t* pstrServer,
                                        DWORD dwFlags,
                                        INTERNET_PORT nPort = INTERNET_DEFAULT_HTTP_PORT,
                                        const wchar_t* pstrUserName = nullptr,
                                        const wchar_t* pstrPassword = nullptr);
    CFtpConnection* GetFtpConnection(const wchar_t* pstrServer,
                                      const wchar_t* pstrUserName = nullptr,
                                      const wchar_t* pstrPassword = nullptr,
                                      INTERNET_PORT nPort = INTERNET_DEFAULT_FTP_PORT,
                                      int bPassive = FALSE);
    CGopherConnection* GetGopherConnection(const wchar_t* pstrServer,
                                            const wchar_t* pstrUserName = nullptr,
                                            const wchar_t* pstrPassword = nullptr,
                                            INTERNET_PORT nPort = INTERNET_DEFAULT_GOPHER_PORT);
    CStdioFile* OpenURL(const wchar_t* pstrURL,
                         DWORD_PTR dwContext = 1,
                         DWORD dwFlags = INTERNET_FLAG_TRANSFER_ASCII,
                         const wchar_t* pstrHeaders = nullptr,
                         DWORD dwHeadersLength = 0);
    virtual void Close();
    int EnableStatusCallback(int bEnable = TRUE);

    // Query
    HINTERNET GetHandle() const { return m_hSession; }
    int QueryOption(DWORD dwOption, void* lpBuffer, DWORD* pdwBufLen) const;
    int SetOption(DWORD dwOption, void* lpBuffer, DWORD dwBufLen);

    // Static helpers
    static int GetFtpConnection(const wchar_t*, const wchar_t*, const wchar_t*,
                                 INTERNET_PORT, int, CFtpConnection*&);
    static int GetHttpConnection(const wchar_t*, INTERNET_PORT,
                                  const wchar_t*, const wchar_t*, CHttpConnection*&);
    static int GetHttpConnection(const wchar_t*, DWORD, INTERNET_PORT,
                                  const wchar_t*, const wchar_t*, CHttpConnection*&);
    static DWORD GetCookieLength(const wchar_t* pstrUrl, const wchar_t* pstrCookieName);
    static int GetCookie(const wchar_t* pstrUrl, const wchar_t* pstrCookieName,
                         wchar_t* pstrCookieData, DWORD dwLen);
    static int GetCookie(const wchar_t* pstrUrl, const wchar_t* pstrCookieName,
                         CString& strCookieData);
    static int SetCookie(const wchar_t* pstrUrl, const wchar_t* pstrCookieName,
                         const wchar_t* pstrCookieData);
    virtual void OnStatusCallback(DWORD_PTR dwContext, DWORD dwInternetStatus,
                                  void* lpvStatusInformation, DWORD dwStatusInformationLength);

    // Service type
    DWORD GetServiceType() const;
    static int GetServiceTypeFromHandle(HINTERNET hConnect);

public:
    DWORD_PTR m_dwContext;
    HINTERNET m_hSession;
    INTERNET_STATUS_CALLBACK m_pOldCallback;
    BOOL m_bCallbackEnabled;
};

//=============================================================================
// CInternetConnection - Base for protocol connections
//=============================================================================
class CInternetConnection : public CObject {
    DECLARE_DYNAMIC(CInternetConnection)
public:
    CInternetConnection(CInternetSession* pSession,
                        const wchar_t* pstrServer,
                        INTERNET_PORT nPort = INTERNET_INVALID_PORT_NUMBER,
                        DWORD_PTR dwContext = 1);
    virtual ~CInternetConnection();

    HINTERNET GetHandle() const { return m_hConnection; }
    CInternetSession* GetSession() const { return m_pSession; }
    const CString& GetServerName() const { return m_strServerName; }
    virtual void Close();
    int QueryOption(DWORD dwOption, void* lpBuffer, DWORD* pdwBufLen) const;
    int QueryOption(DWORD dwOption, DWORD& dwValue) const;
    int SetOption(DWORD dwOption, void* lpBuffer, DWORD dwBufLen, DWORD dwReserved = 0);

public:
    HINTERNET m_hConnection;
    DWORD_PTR m_dwContext;
    CInternetSession* m_pSession;
    CString m_strServerName;
    INTERNET_PORT m_nPort;
};

//=============================================================================
// CHttpConnection - HTTP protocol connection
//=============================================================================
class CHttpConnection : public CInternetConnection {
    DECLARE_DYNAMIC(CHttpConnection)
public:
    CHttpConnection(CInternetSession* pSession, HINTERNET hConnected,
                    const wchar_t* pstrServer, DWORD_PTR dwContext);
    CHttpConnection(CInternetSession* pSession, const wchar_t* pstrServer,
                    INTERNET_PORT nPort = INTERNET_DEFAULT_HTTP_PORT,
                    DWORD_PTR dwContext = 1);
    CHttpConnection(CInternetSession* pSession, const wchar_t* pstrServer,
                    INTERNET_PORT nPort, const wchar_t* pstrUserName,
                    const wchar_t* pstrPassword, DWORD_PTR dwContext = 1);
    CHttpConnection(CInternetSession* pSession, const wchar_t* pstrServer,
                    DWORD dwFlags, INTERNET_PORT nPort = INTERNET_DEFAULT_HTTP_PORT,
                    DWORD_PTR dwContext = 1);
    CHttpConnection(CInternetSession* pSession, const wchar_t* pstrServer,
                    DWORD dwFlags, INTERNET_PORT nPort,
                    const wchar_t* pstrUserName, const wchar_t* pstrPassword,
                    DWORD_PTR dwContext = 1);
    virtual ~CHttpConnection();

    CHttpFile* OpenRequest(const wchar_t* pstrVerb,
                            const wchar_t* pstrObjectName,
                            const wchar_t* pstrReferer = nullptr,
                            DWORD_PTR dwContext = 1,
                            const wchar_t** pstrAcceptTypes = nullptr,
                            const wchar_t* pstrVersion = nullptr,
                            DWORD dwFlags = INTERNET_FLAG_EXISTING_CONNECT);
    CHttpFile* OpenRequest(DWORD dwRequestFlags,
                            const wchar_t* pstrVerb,
                            const wchar_t* pstrObjectName,
                            const wchar_t* pstrReferer = nullptr,
                            DWORD_PTR dwContext = 1,
                            const wchar_t** pstrAcceptTypes = nullptr,
                            const wchar_t* pstrVersion = nullptr,
                            DWORD dwFlags = INTERNET_FLAG_EXISTING_CONNECT);

public:
    CString m_strServerName;
};

//=============================================================================
// CInternetFile - Base for internet-based files
//=============================================================================
class CInternetFile : public CStdioFile {
    // Note: CStdioFile/CFile don't extend CObject in OpenMFC headers
    // RTTI symbols provided manually in inetcore.cpp
public:
    CInternetFile();
    CInternetFile(HINTERNET, HINTERNET, const wchar_t*, const wchar_t*, DWORD_PTR, BOOL);
    CInternetFile(HINTERNET hFile, const wchar_t* pstrFileName,
                  CInternetConnection* pConnection, int nErrorCode = 0);
    virtual ~CInternetFile();

    HINTERNET GetHandle() const { return m_hFile; }
    virtual ULONGLONG GetLength() const override;
    virtual ULONGLONG Seek(LONGLONG lOff, UINT nFrom) override;

    // Read/Write override
    virtual UINT Read(void* lpBuf, UINT nCount) override;
    virtual void Write(const void* lpBuf, UINT nCount) override;
    virtual void SetLength(ULONGLONG dwNewLen) override;
    virtual void Flush() override;
    virtual void Close() override;
    virtual CFile* Duplicate() const;
    virtual void LockRange(ULONGLONG dwPos, ULONGLONG dwCount);
    virtual void UnlockRange(ULONGLONG dwPos, ULONGLONG dwCount);
    virtual void Abort();
    int QueryOption(DWORD dwOption, void* lpBuffer, DWORD* pdwBufLen) const;
    int QueryOption(DWORD dwOption, DWORD& dwValue) const;
    int SetOption(DWORD dwOption, void* lpBuffer, DWORD dwBufLen, DWORD dwReserved = 0);
    virtual wchar_t* ReadString(wchar_t* pstr, UINT nMax);
    virtual int ReadString(CString& rString);
    virtual void WriteString(const wchar_t* pstr);

    // Internet-specific
    int SetReadBufferSize(UINT nReadSize);
    int SetWriteBufferSize(UINT nWriteSize);

public:
    HINTERNET m_hFile;
    BOOL m_bReadMode;
    DWORD_PTR m_dwContext;
    HINTERNET m_hConnection;
    CString m_strServerName;
    UINT m_nWriteBufferSize;
    UINT m_nWriteBufferPos;
    BYTE* m_pbWriteBuffer;
    UINT m_nReadBufferSize;
    UINT m_nReadBufferPos;
    BYTE* m_pbReadBuffer;
    UINT m_nReadBufferBytes;
};

//=============================================================================
// CHttpFile - HTTP file (response from HTTP request)
//=============================================================================
class CHttpFile : public CInternetFile {
    // RTTI handled via extern "C" exports
public:
    CHttpFile(HINTERNET, HINTERNET, const wchar_t*, const wchar_t*, const wchar_t*, DWORD_PTR);
    CHttpFile(HINTERNET hFile, const wchar_t* pstrVerb,
              const wchar_t* pstrObjectName, CHttpConnection* pConnection);
    CHttpFile(HINTERNET hFile, HINTERNET hConnect,
              const wchar_t* pstrVerb, const wchar_t* pstrObjectName,
              CHttpConnection* pConnection);
    virtual ~CHttpFile();

    // HTTP-specific operations
    int AddRequestHeaders(const wchar_t* pstrHeaders, DWORD dwFlags = HTTP_ADDREQ_FLAG_ADD_IF_NEW);
    int AddRequestHeaders(CString& str, DWORD dwFlags = HTTP_ADDREQ_FLAG_ADD_IF_NEW);
    int SendRequest(const wchar_t* pstrHeaders = nullptr, DWORD dwHeadersLen = 0,
                    void* lpOptional = nullptr, DWORD dwOptionalLen = 0);
    int SendRequest(CString& strHeaders, DWORD dwHeadersLen = 0,
                    void* lpOptional = nullptr, DWORD dwOptionalLen = 0);
    int SendRequestEx(DWORD dwTotalLen,
                       DWORD dwFlags = HSR_INITIATE,
                       DWORD_PTR dwContext = 1);
    int SendRequestEx(LPINTERNET_BUFFERS lpBuffIn, LPINTERNET_BUFFERS lpBuffOut,
                       DWORD dwFlags = HSR_INITIATE, DWORD_PTR dwContext = 1);
    int EndRequest(DWORD dwFlags = 0,
                    LPINTERNET_BUFFERS lpBuffIn = nullptr,
                    DWORD_PTR dwContext = 1);
    int QueryInfo(DWORD dwInfoLevel, void* lpBuffer, DWORD* pdwBufferLength,
                   DWORD* pdwIndex = nullptr);
    int QueryInfo(DWORD dwInfoLevel, CString& str,
                   DWORD* pdwIndex = nullptr);
    int QueryInfo(DWORD dwInfoLevel, SYSTEMTIME* pSysTime,
                   DWORD* pdwIndex = nullptr);
    int QueryInfoStatusCode(DWORD& dwStatusCode) const;
    int QueryInfoStatusCode(DWORD_PTR& dwStatusCode) const;
    CString GetVerb() const;
    CString GetObject() const;
    CString GetObjectW() const;
    virtual CString GetFileURL() const;
    DWORD ErrorDlg(CWnd* pParentWnd, DWORD dwError, DWORD dwFlags, void** ppvData);
    void Close();

public:
    CString m_strObject;
    CString m_strVerb;
};

//=============================================================================
// CFtpConnection - FTP protocol connection
//=============================================================================
class CFtpConnection : public CInternetConnection {
    DECLARE_DYNAMIC(CFtpConnection)
public:
    // Internal command response type enum (for internal use)
    enum CmdResponseType {
        CmdRespNone = 0,
        CmdRespRead = 1,
        CmdRespWrite = 2
    };

    CFtpConnection(CInternetSession* pSession, HINTERNET hConnected,
                    const wchar_t* pstrServer, DWORD_PTR dwContext);
    CFtpConnection(CInternetSession* pSession, const wchar_t* pstrServer,
                    const wchar_t* pstrUserName = nullptr,
                    const wchar_t* pstrPassword = nullptr,
                    DWORD_PTR dwContext = 1,
                    INTERNET_PORT nPort = INTERNET_DEFAULT_FTP_PORT,
                    int bPassive = FALSE);
    virtual ~CFtpConnection();

    // Directory operations
    int GetCurrentDirectory(CString& strDirName) const;
    int GetCurrentDirectory(wchar_t* pstrDirName, DWORD* pdwLen) const;
    int SetCurrentDirectory(const wchar_t* pstrDirName);
    int SetCurrentDirectoryW(const wchar_t* pstrDirName);
    int CreateDirectory(const wchar_t* pstrDirName);
    int CreateDirectoryW(const wchar_t* pstrDirName);
    int RemoveDirectory(const wchar_t* pstrDirName);
    int RemoveDirectoryW(const wchar_t* pstrDirName);
    int GetCurrentDirectoryW(CString& strDirName) const;
    int GetCurrentDirectoryW(wchar_t* pstrDirName, DWORD* pdwLen) const;
    int GetCurrentDirectoryAsURL(CString& strDirName) const;
    int GetCurrentDirectoryAsURL(wchar_t* pstrDirName, DWORD* pdwLen) const;

    // File operations
    int GetFile(const wchar_t* pstrRemoteFile, const wchar_t* pstrLocalFile,
                int bFailIfExists = TRUE,
                DWORD dwFlagsAndAttributes = FILE_ATTRIBUTE_NORMAL,
                DWORD dwFlags = FTP_TRANSFER_TYPE_BINARY,
                DWORD_PTR dwContext = 1);
    int PutFile(const wchar_t* pstrLocalFile, const wchar_t* pstrRemoteFile,
                DWORD dwFlags = FTP_TRANSFER_TYPE_BINARY,
                DWORD_PTR dwContext = 1);
    int Rename(const wchar_t* pstrExisting, const wchar_t* pstrNew);
    int Remove(const wchar_t* pstrFileName);
    CInternetFile* OpenFile(const wchar_t* pstrFileName,
                             DWORD dwAccess = GENERIC_READ,
                             DWORD dwFlags = FTP_TRANSFER_TYPE_BINARY,
                             DWORD_PTR dwContext = 1);

    // Command
    CInternetFile* Command(const wchar_t* pstrCommand,
                            CmdResponseType eResponse = CmdRespNone,
                            DWORD dwFlags = FTP_TRANSFER_TYPE_BINARY,
                            DWORD_PTR dwContext = 1);
    int Command(const wchar_t* pstrCommand,
                 DWORD dwCmdResponse = FTP_TRANSFER_TYPE_ASCII,
                 DWORD_PTR dwContext = 1);

    void Close();

public:
    CString m_strServerName;
};

typedef CFtpConnection::CmdResponseType CmdResponseType;

//=============================================================================
// CGopherConnection - Gopher protocol connection
//=============================================================================
class CGopherConnection : public CInternetConnection {
    DECLARE_DYNAMIC(CGopherConnection)
public:
    CGopherConnection(CInternetSession* pSession, HINTERNET hConnected,
                       const wchar_t* pstrServer, DWORD_PTR dwContext);
    CGopherConnection(CInternetSession* pSession, const wchar_t* pstrServer,
                       const wchar_t* pstrUserName = nullptr,
                       const wchar_t* pstrPassword = nullptr,
                       DWORD_PTR dwContext = 1,
                       INTERNET_PORT nPort = INTERNET_DEFAULT_GOPHER_PORT);
    virtual ~CGopherConnection();

    CGopherFile* OpenFile(GOPHER_FIND_DATAW* pFindData,
                           const wchar_t* pstrLocator = nullptr,
                           DWORD_PTR dwContext = 1);
    // MSVC-compatible CreateLocator overloads
    CGopherLocator CreateLocator(const wchar_t* pstrDisplayString,
                                  CGopherLocator* pLocator,
                                  unsigned long dwContext);
    static CGopherLocator CreateLocator(const wchar_t* pstrLocator);
    static CGopherLocator CreateLocator(const wchar_t* pstrDisplayString,
                                         CGopherLocator* pLocator1,
                                         CGopherLocator* pLocator2,
                                         unsigned long dwContext,
                                         unsigned short nGopherType);
    // Convenience overload
    CGopherLocator CreateLocator(const wchar_t* pstrDisplayString,
                                  const wchar_t* pstrSelectorString,
                                  DWORD dwGopherType);
    static CString GetLocatorType(const CGopherLocator& refLocator);
    CGopherFileFind* CreateFileFind(CGopherLocator* pLocator = nullptr);

public:

};

//=============================================================================
// CGopherLocator - minimal definition (needed for retval thunks)
//=============================================================================
class CGopherLocator : public CObject {
public:
    CGopherLocator();
    CGopherLocator(const wchar_t*, DWORD);
    CGopherLocator(const CGopherLocator&);
    ~CGopherLocator() override;
    operator const wchar_t*() const { return m_Locator; }
    CString m_Locator;
    DWORD m_dwBufferLength;
};

//=============================================================================
// CFileFind - Base file finder
//=============================================================================
class CFileFind : public CObject {
    DECLARE_DYNAMIC(CFileFind)
public:
    CFileFind();
    virtual ~CFileFind();

    void Close();
    int IsDirectory() const;
    int IsArchived() const;
    int IsCompressed() const;
    int IsHidden() const;
    int IsNormal() const;
    int IsReadOnly() const;
    int IsSystem() const;
    int IsTemporary() const;
    ULONGLONG GetLength() const;
    virtual CString GetFileName() const;
    virtual CString GetFilePath() const;
    virtual CString GetFileTitle() const;
    virtual CString GetFileURL() const;
    virtual CString GetRoot() const;
    virtual int GetLastWriteTime(FILETIME*) const;
    virtual int GetLastWriteTime(long long&) const;
    virtual int GetLastAccessTime(FILETIME*) const;
    virtual int GetLastAccessTime(long long&) const;
    virtual int GetCreationTime(FILETIME*) const;
    virtual int GetCreationTime(long long&) const;
    virtual int MatchesMask(DWORD) const;
    virtual int IsDots() const;
    virtual int FindFile(const wchar_t*, DWORD = 0);
    virtual int FindNextFile();

    static int GetFileName(CString& strFileName);

public:
    void* m_pFoundInfo;
    void* m_pNextInfo;
    HANDLE m_hContext;
    CString m_strRoot;
    wchar_t m_chDirSeparator;
    ATL::CAtlTransactionManager* m_pTM;
    WIN32_FIND_DATAW& FoundData() const { return *static_cast<WIN32_FIND_DATAW*>(m_pFoundInfo); }
    virtual void CloseContext();
};

//=============================================================================
// CFtpFileFind - FTP file finder
//=============================================================================
class CFtpFileFind : public CFileFind {
    DECLARE_DYNAMIC(CFtpFileFind)
public:
    CFtpFileFind(CFtpConnection* pFtpConnection, DWORD_PTR dwContext = 1);
    virtual ~CFtpFileFind();

    virtual int FindFile(const wchar_t* pstrName, DWORD dwFlags = INTERNET_FLAG_RELOAD) override;
    virtual int FindNextFile() override;
    void Close();
    virtual CString GetFileURL() const override;

public:
    CFtpConnection* m_pConnection;
    DWORD_PTR m_dwContext;
    void CloseContext() override;
};

//=============================================================================
// CGopherFileFind - Gopher file finder
//=============================================================================
class CGopherFileFind : public CFileFind {
    DECLARE_DYNAMIC(CGopherFileFind)
public:
    CGopherFileFind(CGopherConnection* connection, DWORD_PTR context = 1);
    virtual ~CGopherFileFind();
    virtual int FindFile(CGopherLocator& locator, const wchar_t* search, DWORD flags = INTERNET_FLAG_RELOAD);
    int FindFile(const wchar_t* search, DWORD flags = INTERNET_FLAG_RELOAD) override;
    int FindNextFile() override;
    int IsDots() const override;
    int GetLastWriteTime(FILETIME*) const override;
    int GetLastAccessTime(FILETIME*) const override;
    int GetCreationTime(FILETIME*) const override;
    int GetLastWriteTime(long long&) const override;
    int GetLastAccessTime(long long&) const override;
    int GetCreationTime(long long&) const override;
    CGopherLocator GetLocator() const;
    CString GetScreenName() const;
    virtual ULONGLONG GetLength() const;
    void CloseContext() override;
    CGopherConnection* m_pConnection;
    DWORD_PTR m_dwContext;
    CString GetFileName() const override;
    CString GetFilePath() const override;
    CString GetFileTitle() const override;
    CString GetFileURL() const override;
    CString GetRoot() const override;
    int GetFileLength(DWORD_PTR& length) const;
};
using GopherFileFind=CGopherFileFind;
static_assert(sizeof(CGopherFileFind)==0x48 && offsetof(CGopherFileFind,m_pConnection)==0x38 && offsetof(CGopherFileFind,m_dwContext)==0x40,"retail gopher finder");

//=============================================================================
// CGopherFile - Gopher file
//=============================================================================
class CGopherFile : public CInternetFile {
    // RTTI handled via extern "C" exports
public:
    CGopherFile(HINTERNET hFile, CGopherLocator& refLocator,
                CGopherConnection* pConnection);
    virtual ~CGopherFile();
public:
    CGopherLocator m_Locator;
    CGopherFile(HINTERNET, HINTERNET, const wchar_t*, DWORD, DWORD_PTR);
};

//=============================================================================
// CInternetException - Internet exception
//=============================================================================
class CInternetException : public CException {
    DECLARE_DYNAMIC(CInternetException)
public:
    CInternetException(DWORD dwError);
    virtual ~CInternetException();

    virtual int GetErrorMessage(wchar_t* lpszError, UINT nMaxError,
                                UINT* pnHelpContext = nullptr) const override;
    int GetErrorMessage(char* lpszError, UINT nMaxError,
                        UINT* pnHelpContext = nullptr) const;

public:
    DWORD m_dwError;
    DWORD_PTR m_dwContext;
};


// Retail x64 layouts from afxinet.h / afx.h.
static_assert(sizeof(CFileFind) == 56, "retail CFileFind size");
static_assert(offsetof(CFileFind, m_pFoundInfo) == 8 && offsetof(CFileFind, m_pNextInfo) == 16 && offsetof(CFileFind, m_hContext) == 24 && offsetof(CFileFind, m_strRoot) == 32 && offsetof(CFileFind, m_chDirSeparator) == 40 && offsetof(CFileFind, m_pTM) == 48, "retail CFileFind offsets");
static_assert(sizeof(CFtpFileFind) == 72, "retail CFtpFileFind size");
static_assert(offsetof(CFtpFileFind, m_pConnection) == 56 && offsetof(CFtpFileFind, m_dwContext) == 64, "retail CFtpFileFind offsets");
static_assert(sizeof(CInternetSession) == 40, "retail CInternetSession size");
static_assert(offsetof(CInternetSession, m_dwContext) == 8 && offsetof(CInternetSession, m_hSession) == 16 && offsetof(CInternetSession, m_pOldCallback) == 24 && offsetof(CInternetSession, m_bCallbackEnabled) == 32, "retail CInternetSession offsets");
static_assert(sizeof(CInternetConnection) == 48, "retail CInternetConnection size");
static_assert(offsetof(CInternetConnection, m_hConnection) == 8 && offsetof(CInternetConnection, m_dwContext) == 16 && offsetof(CInternetConnection, m_pSession) == 24 && offsetof(CInternetConnection, m_strServerName) == 32 && offsetof(CInternetConnection, m_nPort) == 40, "retail CInternetConnection offsets");
static_assert(sizeof(CFtpConnection) == 56, "retail CFtpConnection size");
static_assert(offsetof(CFtpConnection, m_strServerName) == 48, "retail CFtpConnection offsets");
static_assert(sizeof(CHttpConnection) == 56, "retail CHttpConnection size");
static_assert(offsetof(CHttpConnection, m_strServerName) == 48, "retail CHttpConnection offsets");
static_assert(sizeof(CGopherConnection) == 48, "retail CGopherConnection size");
static_assert(sizeof(CGopherLocator) == 24, "retail CGopherLocator size");
static_assert(offsetof(CGopherLocator, m_Locator) == 8 && offsetof(CGopherLocator, m_dwBufferLength) == 16, "retail CGopherLocator offsets");
static_assert(sizeof(CInternetFile) == 128, "retail CInternetFile size");
static_assert(offsetof(CInternetFile, m_hFile) == 48 && offsetof(CInternetFile, m_bReadMode) == 56 && offsetof(CInternetFile, m_dwContext) == 64 && offsetof(CInternetFile, m_hConnection) == 72 && offsetof(CInternetFile, m_strServerName) == 80 && offsetof(CInternetFile, m_nWriteBufferSize) == 88 && offsetof(CInternetFile, m_nWriteBufferPos) == 92 && offsetof(CInternetFile, m_pbWriteBuffer) == 96 && offsetof(CInternetFile, m_nReadBufferSize) == 104 && offsetof(CInternetFile, m_nReadBufferPos) == 108 && offsetof(CInternetFile, m_pbReadBuffer) == 112 && offsetof(CInternetFile, m_nReadBufferBytes) == 120, "retail CInternetFile offsets");
static_assert(sizeof(CHttpFile) == 144, "retail CHttpFile size");
static_assert(offsetof(CHttpFile, m_strObject) == 128 && offsetof(CHttpFile, m_strVerb) == 136, "retail CHttpFile offsets");
static_assert(sizeof(CGopherFile) == 152, "retail CGopherFile size");
static_assert(offsetof(CGopherFile, m_Locator) == 128, "retail CGopherFile offsets");

#endif // OPENMFC_AFXINET_H
