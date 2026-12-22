#pragma once

#include "openmfc/afxwin.h"

// CRecentFileList does not inherit CObject. Its two Add overloads are
// adjacent in the MSVC virtual table, with the deleting destructor last.
class CRecentFileList {
public:
    CRecentFileList(UINT start, LPCWSTR section, LPCWSTR format, int size, int maxLength);
    virtual void Remove(int index);
    virtual void Add(LPCWSTR path);
    virtual void Add(LPCWSTR path, LPCWSTR appID);
    virtual BOOL GetDisplayName(CString& name, int index, LPCWSTR directory,
                                int directoryLength, BOOL atLeastName) const;
    virtual void UpdateMenu(CCmdUI* ui);
    virtual void ReadList();
    virtual void WriteList();
    virtual ~CRecentFileList();

    int m_nSize;
    CString* m_arrNames;
    CString m_strSectionName;
    CString m_strEntryFormat;
    UINT m_nStart;
    int m_nMaxDisplayLength;
    CString m_strOriginal;
};
static_assert(sizeof(CRecentFileList) == 0x38 && offsetof(CRecentFileList, m_arrNames) == 0x10);
