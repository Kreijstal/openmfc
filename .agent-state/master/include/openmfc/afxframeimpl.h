// CFullScreenImpl and CFrameImpl: what the extended frame windows have in
// common. The data members are those of the public headers, because their
// inline functions work on them.
#pragma once

#include "openmfc/afxwin.h"

class CDockingManager;
class CFrameImpl;
class CMFCMenuBar;
class CMFCRibbonBar;
class CMFCToolBar;

class CFullScreenImpl {
public:
    explicit CFullScreenImpl(CFrameImpl* owner);
    virtual ~CFullScreenImpl();
    CFullScreenImpl(const CFullScreenImpl&) = delete;
    CFullScreenImpl& operator=(const CFullScreenImpl&) = delete;

    CRect m_rectFullScreenWindow;
    CMFCToolBar* m_pwndFullScreenBar;
    BOOL m_bFullScreen;
    BOOL m_bShowMenu;
    CRect m_rectFramePrev;
    CFrameImpl* m_pImpl;
    UINT m_uiFullScreenID;
    BOOL m_bTabsArea;
    CString m_strRegSection;
};

class CFrameImpl {
public:
    explicit CFrameImpl(CFrameWnd* frame);
    virtual ~CFrameImpl();
    CFrameImpl(const CFrameImpl&) = delete;
    CFrameImpl& operator=(const CFrameImpl&) = delete;

    UINT m_uiUserToolbarFirst;
    UINT m_uiUserToolbarLast;
    UINT m_nIDDefaultResource;
    UINT m_nHotSysButton;
    UINT m_nHitSysButton;
    UINT m_uiControlbarsMenuEntryID;
    BOOL m_bCaptured;
    BOOL m_bIsWindowRgn;
    BOOL m_bHasBorder;
    BOOL m_bIsMDIChildFrame;
    BOOL m_bIsOleInPlaceActive;
    BOOL m_bHadCaption;
    BOOL m_bLoadDockState;
    BOOL m_bViewMenuShowsToolbarsOnly;
    BOOL m_bWindowPosChanging;
    HMENU m_hDefaultMenu;
    CRect m_rectRedraw;
    CObList m_listUserDefinedToolbars;
    CObList m_listTearOffToolbars;
    CObList m_lstCaptionSysButtons;
    CString m_strControlBarRegEntry;
    CMFCMenuBar* m_pMenuBar;
    CFrameWnd* m_pFrame;
    CDockingManager* m_pDockManager;
    CFullScreenImpl m_FullScreenMgr;
    CRuntimeClass* m_pCustomUserToolBarRTC;
    CMFCRibbonBar* m_pRibbonBar;
    CWnd* m_pRibbonStatusBar;
};
