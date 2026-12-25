#pragma once
// CMouseManager of afxmousemanager.h: the views of the program and the command
// of a double click in each of them.
#include "openmfc/afxwin.h"
#include "detail/NativeMap.h"

class CMouseManager : public CObject {
public:
    CMouseManager();
    ~CMouseManager() override;
    CRuntimeClass* GetRuntimeClass() const override;
    void Serialize(CArchive& ar) override;

    BOOL AddView(int iViewId, UINT uiViewNameResId, UINT uiIconId = 0);
    BOOL AddView(int iId, LPCWSTR lpszViewName, UINT uiIconId = 0);
    UINT GetViewDblClickCommand(int iId) const;
    BOOL LoadState(LPCWSTR lpszProfileName = nullptr);
    BOOL SaveState(LPCWSTR lpszProfileName = nullptr);
    void GetViewNames(CStringList& listOfNames) const;
    int GetViewIdByName(LPCWSTR lpszName) const;
    UINT GetViewIconId(int iViewId) const;
    void SetCommandForDblClk(int iViewId, UINT uiCmd);

private:
    openmfc::detail::NativeMap<CString, LPCWSTR, int> m_ViewsNames;
    openmfc::detail::NativeMap<int, int, UINT> m_ViewsToCommands;
    openmfc::detail::NativeMap<int, int, UINT> m_ViewsToIcons;
};

// The only manager of the program, or null.
CMouseManager* AfxMouseManager();
