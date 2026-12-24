#pragma once
// CMFCOutlookBar, the dockable window that shows its pages with the tabs of
// CMFCOutlookBarTabCtrl.

#include "openmfc/afxmfc.h"

#include <cstring>

class CMFCOutlookBarPane;
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);

namespace openmfc::detail::outlook {

// A member of AFX_GLOBAL_DATA (afxglobals.h)
template<class T> T GlobalData(std::size_t position) {
    impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
    T value;
    std::memcpy(&value, impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + position, sizeof(value));
    return value;
}
// GetTextHeight(), the height of a line in the framework's font
inline int TextHeight() { return GlobalData<int>(680); }              // m_nTextHeightHorz
// GetRibbonImageScale()
inline double ImageScale() {
    const auto scale = GlobalData<double>(696);                       // m_dblRibbonImageScale
    return GlobalData<BOOL>(704) && scale > 0 ? scale : 1.0;          // m_bIsRibbonImageScale
}

class OutlookBar : public CBaseTabbedPane {
public:
    OutlookBar();
    ~OutlookBar() override;
    CRuntimeClass* GetRuntimeClass() const override;
    const AFX_MSGMAP* GetMessageMap() const override;

    BOOL IsMode2003() const { return m_bMode2003; }
    void SetMode2003(BOOL mode2003);
    void SetButtonsFont(CFont* font, BOOL redraw);
    BOOL CreateBar(LPCWSTR caption, CWnd* parent, const RECT& rect, UINT id, DWORD style, DWORD controlBarStyle,
                   CCreateContext* context);

    CMFCOutlookBarPane* CreateCustomPage(LPCWSTR name, BOOL activate, DWORD enabledDocking, BOOL textLabels);
    BOOL RemoveCustomPage(UINT index, CMFCBaseTabCtrl* target);
    static UINT FindAvailablePageID();

    BOOL CanAcceptPane(const CBasePane* pane) const override;
    BOOL FloatTab(CWnd* page, int index, AFX_DOCK_METHOD method, BOOL hide) override;
    void GetTabArea(CRect& top, CRect& bottom) const override;
    AFX_CS_STATUS GetDockingStatus(CPoint point, int sensitivity) override;
    BOOL LoadState(LPCWSTR profile, int index, UINT id) override;
    BOOL SaveState(LPCWSTR profile, int index, UINT id) override;

    int OnCreate(CREATESTRUCTW* create);
    void OnPaint();

private:
    CMFCBaseTabCtrl* UnderlyingTabs();
    CMFCOutlookBarPane* NewPage(CMFCBaseTabCtrl& tabs, UINT id, DWORD controlBarStyle);
    CString StateKey(LPCWSTR profile, int index, UINT id) const;

    CObList m_lstCustomPages;
    BOOL    m_bMode2003 = FALSE;
    CFont*  m_pFontButtons = nullptr;
    CString m_strBarName;
};
static_assert(sizeof(OutlookBar) == 1384);   // as in the runtime class

} // namespace openmfc::detail::outlook
