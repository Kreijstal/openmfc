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
public:
    CInternetFile();
    CInternetFile(HINTERNET hFile, const wchar_t* pstrFileName,
                  CInternetConnection* pConnection, BOOL bReadMode = TRUE);
    CInternetFile(HINTERNET hFile, HINTERNET hSession, const wchar_t* fileName,
                  const wchar_t* server, DWORD_PTR context, BOOL readMode);
    ~CInternetFile() override;
    CRuntimeClass* GetRuntimeClass() const override;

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
    wchar_t* ReadString(wchar_t* pstr, UINT nMax) override;
    int ReadString(CString& rString) override;
    void WriteString(const wchar_t* pstr) override;

    // Internet-specific
    int SetReadBufferSize(UINT nReadSize);
    int SetWriteBufferSize(UINT nWriteSize);

public:
    HINTERNET m_hFile;
    BOOL m_bReadMode;
    DWORD_PTR m_dwContext;
    HINTERNET m_hConnection;
    CString m_strServerName;
    UINT m_nWriteBufferSize = 0;
    UINT m_nWriteBufferPos = 0;
    BYTE* m_pbWriteBuffer = nullptr;
    UINT m_nReadBufferSize = 0;
    UINT m_nReadBufferPos = 0;
    BYTE* m_pbReadBuffer = nullptr;
    UINT m_nReadBufferBytes = 0;

private:
    void WriteAll(const BYTE* data, UINT count);
};

//=============================================================================
// CHttpFile - HTTP file (response from HTTP request)
//=============================================================================
class CHttpFile : public CInternetFile {
    // RTTI handled via extern "C" exports
public:
    CHttpFile(HINTERNET hFile, const wchar_t* pstrVerb,
              const wchar_t* pstrObjectName, CHttpConnection* pConnection);
    CHttpFile(HINTERNET hFile, HINTERNET hConnect,
              const wchar_t* pstrVerb, const wchar_t* pstrObjectName,
              CHttpConnection* pConnection);
    CHttpFile(HINTERNET hFile, HINTERNET hSession, const wchar_t* object,
              const wchar_t* server, const wchar_t* verb, DWORD_PTR context);
    ~CHttpFile() override;
    CRuntimeClass* GetRuntimeClass() const override;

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
                            CmdResponseType eResponse2 = CmdRespNone,
                            unsigned long dwContext = 0,
                            unsigned __int64 dwFlags = 0);
    int Command(const wchar_t* pstrCommand,
                 DWORD dwCmdResponse = FTP_TRANSFER_TYPE_ASCII,
                 DWORD_PTR dwContext = 1);

    void Close();

protected:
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
    CGopherLocator CreateLocator(const wchar_t* display, const wchar_t* selector, DWORD type);
    static CGopherLocator CreateLocator(const wchar_t* locator);
    static CGopherLocator CreateLocator(const wchar_t* host, const wchar_t* display,
                                        const wchar_t* selector, DWORD type,
                                        INTERNET_PORT port = INTERNET_INVALID_PORT_NUMBER);
    static CString GetLocatorType(const CGopherLocator& refLocator);
    CGopherFileFind* CreateFileFind(CGopherLocator* pLocator = nullptr);

};

// Locators can contain embedded NULs. The locator API supplies a byte count.
class CGopherLocator : public CObject {
public:
    CGopherLocator() = default;
    CGopherLocator(const wchar_t* locator, DWORD length);
    CGopherLocator(const CGopherLocator& other)
        : m_Locator(other.m_Locator), m_dwBufferLength(other.m_dwBufferLength) {}
    operator const wchar_t*() const { return m_Locator.GetString(); }
    CString m_Locator;
    DWORD m_dwBufferLength = 0;
};

//=============================================================================
// CFileFind - Base file finder
//=============================================================================
namespace ATL { class CTime; }

class CFileFind : public CObject {
    DECLARE_DYNAMIC(CFileFind)
public:
    CFileFind();
    explicit CFileFind(ATL::CAtlTransactionManager* manager);
    ~CFileFind() override;

    ULONGLONG GetLength() const;
    virtual CString GetFileName() const;
    virtual CString GetFilePath() const;
    virtual CString GetFileTitle() const;
    virtual CString GetFileURL() const;
    virtual CString GetRoot() const;
    virtual BOOL GetLastWriteTime(FILETIME*) const;
    virtual BOOL GetLastAccessTime(FILETIME*) const;
    virtual BOOL GetCreationTime(FILETIME*) const;
    virtual BOOL GetLastWriteTime(ATL::CTime&) const;
    virtual BOOL GetLastAccessTime(ATL::CTime&) const;
    virtual BOOL GetCreationTime(ATL::CTime&) const;
    virtual BOOL MatchesMask(DWORD mask) const;
    virtual BOOL IsDots() const;
    BOOL IsDirectory() const { return MatchesMask(FILE_ATTRIBUTE_DIRECTORY); }
    BOOL IsArchived() const { return MatchesMask(FILE_ATTRIBUTE_ARCHIVE); }
    BOOL IsCompressed() const { return MatchesMask(FILE_ATTRIBUTE_COMPRESSED); }
    BOOL IsHidden() const { return MatchesMask(FILE_ATTRIBUTE_HIDDEN); }
    BOOL IsNormal() const { return MatchesMask(FILE_ATTRIBUTE_NORMAL); }
    BOOL IsReadOnly() const { return MatchesMask(FILE_ATTRIBUTE_READONLY); }
    BOOL IsSystem() const { return MatchesMask(FILE_ATTRIBUTE_SYSTEM); }
    BOOL IsTemporary() const { return MatchesMask(FILE_ATTRIBUTE_TEMPORARY); }

    void Close();
    virtual BOOL FindFile(const wchar_t* name = nullptr, DWORD unused = 0);
    virtual BOOL FindNextFile();
protected:
    virtual void CloseContext();
    void* m_pFoundInfo = nullptr;
    void* m_pNextInfo = nullptr;
    HANDLE m_hContext = nullptr;
    CString m_strRoot;
    wchar_t m_chDirSeparator = L'\\';
    ATL::CAtlTransactionManager* m_pTM = nullptr;
    void AllocateRecords(size_t bytes);
    const WIN32_FIND_DATAW* Current() const {
        return static_cast<const WIN32_FIND_DATAW*>(m_pFoundInfo);
    }
};

class CFtpFileFind : public CFileFind {
    DECLARE_DYNAMIC(CFtpFileFind)
public:
    explicit CFtpFileFind(CFtpConnection* connection, DWORD_PTR context = 1);
    ~CFtpFileFind() override;
    BOOL FindFile(const wchar_t* name = nullptr, DWORD flags = INTERNET_FLAG_RELOAD) override;
    BOOL FindNextFile() override;
    CString GetFileURL() const override;
protected:
    void CloseContext() override;
    CFtpConnection* m_pConnection;
    DWORD_PTR m_dwContext;
};

class CGopherFileFind : public CFileFind {
public:
    explicit CGopherFileFind(CGopherConnection* connection, DWORD_PTR context = 1);
    ~CGopherFileFind() override;
    CRuntimeClass* GetRuntimeClass() const override;
    virtual BOOL FindFile(CGopherLocator& locator, const wchar_t* query,
                          DWORD flags = INTERNET_FLAG_RELOAD);
    BOOL FindFile(const wchar_t* query, DWORD flags = INTERNET_FLAG_RELOAD) override;
    BOOL FindNextFile() override;
    BOOL IsDots() const override;
    BOOL GetLastWriteTime(FILETIME*) const override;
    BOOL GetLastAccessTime(FILETIME*) const override;
    BOOL GetCreationTime(FILETIME*) const override;
    BOOL GetLastWriteTime(ATL::CTime&) const override;
    BOOL GetLastAccessTime(ATL::CTime&) const override;
    BOOL GetCreationTime(ATL::CTime&) const override;
    CGopherLocator GetLocator() const;
    CString GetScreenName() const;
    virtual ULONGLONG GetLength() const;
    CString GetFileName() const override;
    CString GetFilePath() const override;
    CString GetFileTitle() const override;
    CString GetFileURL() const override;
    CString GetRoot() const override;
protected:
    void CloseContext() override;
    CGopherConnection* m_pConnection;
    DWORD_PTR m_dwContext;
    BOOL Find(const wchar_t* locator, const wchar_t* query, DWORD flags);
    const GOPHER_FIND_DATAW* CurrentGopher() const {
        return static_cast<const GOPHER_FIND_DATAW*>(m_pFoundInfo);
    }
};

//=============================================================================
// CGopherFile - Gopher file
//=============================================================================
class CGopherFile : public CInternetFile {
    // RTTI handled via extern "C" exports
public:
    CGopherFile(HINTERNET hFile, CGopherLocator& refLocator,
                CGopherConnection* pConnection);
    CGopherFile(HINTERNET file, HINTERNET session, const wchar_t* locator,
                DWORD length, DWORD_PTR context);
    ~CGopherFile() override;
    CRuntimeClass* GetRuntimeClass() const override;
    void Write(const void*, UINT) override;
    void WriteString(const wchar_t*) override;

    CGopherLocator m_Locator;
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

#endif // OPENMFC_AFXINET_H
