#pragma once

#include "openmfc/afxwin.h"

class CSettingsStore : public CObject {
public:
    CSettingsStore(BOOL admin = FALSE, BOOL readOnly = FALSE);
    ~CSettingsStore() override;
    CRuntimeClass* GetRuntimeClass() const override;

    virtual BOOL CreateKey(LPCWSTR path);
    virtual BOOL Open(LPCWSTR path);
    virtual void Close();
    virtual BOOL DeleteValue(LPCWSTR name);
    virtual BOOL DeleteKey(LPCWSTR path, BOOL admin = FALSE);

    virtual BOOL Write(LPCWSTR name, int value);
    virtual BOOL Write(LPCWSTR name, DWORD value);
    virtual BOOL Write(LPCWSTR name, LPCWSTR value);
    virtual BOOL Write(LPCWSTR name, const CRect& value);
    virtual BOOL Write(LPCWSTR name, BYTE* bytes, UINT count);
    virtual BOOL Write(LPCWSTR name, CObject& object);
    virtual BOOL Write(LPCWSTR name, CObject* object);
    virtual BOOL Read(LPCWSTR name, int& value);
    virtual BOOL Read(LPCWSTR name, DWORD& value);
    virtual BOOL Read(LPCWSTR name, CString& value);
    virtual BOOL Read(LPCWSTR name, CRect& value);
    virtual BOOL Read(LPCWSTR name, BYTE** bytes, UINT* count);
    virtual BOOL Read(LPCWSTR name, CObject& object);
    virtual BOOL Read(LPCWSTR name, CObject*& object);

    // Keep the embedded registry key compatible with ATL::CRegKey.
    HKEY m_hKey;
    REGSAM m_samWOW64 = 0;
    void* m_transaction = nullptr;
    CString m_strPath;
    BOOL m_bReadOnly;
    BOOL m_bAdmin;
    DWORD_PTR m_dwUserData = 0;

private:
    HKEY Root() const { return m_bAdmin ? HKEY_LOCAL_MACHINE : HKEY_CURRENT_USER; }
    BOOL Access(LPCWSTR path, bool create);
    BOOL Store(LPCWSTR name, DWORD kind, const void* bytes, DWORD count);
    BOOL Load(LPCWSTR name, DWORD kind, void* bytes, DWORD count);
    BOOL SaveObject(LPCWSTR name, CObject* object, bool withClass);
    BOOL LoadObject(LPCWSTR name, CObject*& object, bool withClass);
    CSettingsStore(const CSettingsStore&) = delete;
    CSettingsStore& operator=(const CSettingsStore&) = delete;
};

static_assert(sizeof(CSettingsStore) == 0x38 && offsetof(CSettingsStore, m_strPath) == 0x20);
static_assert(offsetof(CSettingsStore, m_bReadOnly) == 0x28 && offsetof(CSettingsStore, m_dwUserData) == 0x30);
