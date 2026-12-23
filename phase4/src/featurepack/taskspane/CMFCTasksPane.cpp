// CMFCTasksPane: a dockable pane with pages of collapsible groups, each a
// column of commands, labels, separators and hosted windows.

#define OPENMFC_APPCORE_IMPL

#include "detail/CtrlcoreSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/CMemDCSupport.h"
#include "detail/CMFCCaptionMenuButtonSupport.h"
#include "detail/RecentFileList.h"
#include "detail/SettingsStore.h"
#include "detail/VirtualCall.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <memory>
#include <mutex>
#include <new>
#include <utility>
#include <vector>
#include <commctrl.h>
#include <oleacc.h>

extern "C" CWnd* MS_ABI impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" const MSG* MS_ABI impl__GetCurrentMessage_CWnd__KAPEBUtagMSG__XZ();
extern "C" int MS_ABI impl__SetScrollPos_CWnd__QEAAHHHH_Z(CWnd* pThis, int nBar, int nPos, int bRedraw);
extern "C" void MS_ABI impl__SetWindowTextW_CWnd__QEAAXPEB_W_Z(CWnd* pThis, const wchar_t* lpszString);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t*, const wchar_t*);
extern "C" HINSTANCE MS_ABI impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(UINT);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" CString* MS_ABI impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
    CString* pRet, const wchar_t* lpszPostFix, const wchar_t* lpszProfileName);
extern "C" void* MS_ABI impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(void* pThis, int bAdmin, int bReadOnly);
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize*);
extern "C" int MS_ABI impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(
    CToolTipCtrl*, CWnd*, const wchar_t*, const RECT*, UINT_PTR);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);

// Base classes
extern "C" void MS_ABI impl__OnSize_CBasePane__IEAAXIHH_Z(CBasePane* pThis, unsigned int nType, int cx, int cy);
extern "C" void* MS_ABI impl__GetParentTabbedPane_CBasePane__QEBAPEAVCBaseTabbedPane__XZ(const CBasePane* pThis);
extern "C" void* MS_ABI impl__CreateDefaultMiniframe_CPane__UEAAPEAVCPaneFrameWnd__VCRect___Z(CPane*, const RECT*);
extern "C" int MS_ABI impl__SaveState_CPane__UEAAHPEB_WHI_Z(CPane*, const wchar_t*, int, unsigned int);
extern "C" int MS_ABI impl__LoadState_CPane__UEAAHPEB_WHI_Z(CPane*, const wchar_t*, int, unsigned int);
extern "C" void MS_ABI impl__OnSettingChange_CDockablePane__IEAAXIPEB_W_Z(CDockablePane*, unsigned int, const wchar_t*);
extern "C" void MS_ABI impl__OnTrackCaptionButtons_CDockablePane__MEAAXVCPoint___Z(CDockablePane*, CPoint);
extern "C" void MS_ABI impl__StopCaptionButtonsTracking_CDockablePane__MEAAXXZ(CDockablePane*);
extern "C" void MS_ABI impl__SetCaptionButtons_CDockablePane__MEAAXXZ(CDockablePane*);
extern "C" void* MS_ABI impl__FindButtonByHit_CDockablePane__IEBAPEAVCMFCCaptionButton__I_Z(const CDockablePane*, unsigned int);
extern "C" void MS_ABI impl__OnUpdateCmdUI_CDockablePane__UEAAXPEAVCFrameWnd__H_Z(CDockablePane*, CFrameWnd*, int);
extern "C" int MS_ABI impl__PreTranslateMessage_CDockablePane__UEAAHPEAUtagMSG___Z(CDockablePane*, MSG*);
extern "C" void MS_ABI impl__DrawCaption_CDockablePane__MEAAXPEAVCDC__VCRect___Z(CDockablePane*, CDC*, const RECT*);
extern "C" int MS_ABI impl__OnNeedTipText_CDockablePane__IEAAHIPEAUtagNMHDR__PEA_J_Z(CDockablePane*, UINT, NMHDR*, LRESULT*);

// Caption menu, navigation toolbar and frame
extern "C" void* MS_ABI impl___0CMFCCaptionMenuButton__QEAA_IH_Z(void*, unsigned, int);
extern "C" void MS_ABI impl__ShowMenu_CMFCCaptionMenuButton__QEAAXPEAUHMENU____PEAVCWnd___Z(void*, void*, void*);
extern "C" std::int32_t impl__m_nLastCommandIndex_CMFCPopupMenuBar__1HA;
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCTasksPaneFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCTasksPaneToolBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CTasksPaneNavigateButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CTasksPaneMenuButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CTasksPaneHistoryButton__SAPEAUCRuntimeClass__XZ();
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCTasksPaneToolBar__KAPEBUAFX_MSGMAP__XZ();
extern "C" void MS_ABI impl__AdjustLayout_CMFCTasksPaneToolBar__MEAAXXZ(void*);
extern "C" void MS_ABI impl__AdjustLocations_CMFCTasksPaneToolBar__MEAAXXZ(void*);
extern "C" int MS_ABI impl__OnUserToolTip_CMFCTasksPaneToolBar__MEBAHPEAVCMFCToolBarButton__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const void*, void*, void*);
extern "C" void MS_ABI impl__UpdateButtons_CMFCTasksPaneToolBar__QEAAXXZ(void*);
extern "C" void MS_ABI impl__UpdateMenuButtonText_CMFCTasksPaneToolBar__QEAAXAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void*, const void*);
extern "C" void MS_ABI impl__SetLockedSizes_CMFCToolBar__QEAAXUtagSIZE__0H_Z(CMFCToolBar*, SIZE, SIZE, int);

// Accessibility of the items
extern "C" int MS_ABI impl__SetACCData_CMFCTasksPaneTask__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(void*, void*, void*);
extern "C" int MS_ABI impl__SetACCData_CMFCTasksPaneTaskGroup__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(void*, void*, void*);
extern "C" int MS_ABI impl__SetACCData_CMFCTasksPanePropertyPage__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(void*, void*, void*);

// Functions of this file that are used before their definition
extern "C" std::int32_t impl__m_nLastAnimTime_CMFCTasksPane__1JA;
extern "C" int MS_ABI impl__AddPage_CMFCTasksPane__QEAAHPEB_W_Z(CMFCTasksPane*, const wchar_t*);
extern "C" void MS_ABI impl__AdjustScroll_CMFCTasksPane__IEAAXXZ(CMFCTasksPane*);
extern "C" void MS_ABI impl__CreateFonts_CMFCTasksPane__IEAAXXZ(CMFCTasksPane*);
extern "C" HMENU MS_ABI impl__CreateMenu_CMFCTasksPane__QEBAPEAUHMENU____XZ(const CMFCTasksPane*);
extern "C" int MS_ABI impl__CreateNavigationToolbar_CMFCTasksPane__IEAAHXZ(CMFCTasksPane*);
extern "C" int MS_ABI impl__GetTaskLocation_CMFCTasksPane__QEBAHIAEAH0_Z(const CMFCTasksPane*, unsigned int, int*, int*);
extern "C" int MS_ABI impl__GetTaskLocation_CMFCTasksPane__QEBAHPEAUHWND____AEAH1_Z(const CMFCTasksPane*, HWND, int*, int*);
extern "C" int MS_ABI impl__GetTaskLocation_CMFCTasksPane__QEBAHPEAVCMFCTasksPaneTask__AEAH1_Z(
    const CMFCTasksPane*, void*, int*, int*);
extern "C" void MS_ABI impl__OnMouseMove_CMFCTasksPane__IEAAXIVCPoint___Z(CMFCTasksPane*, unsigned int, CPoint);
extern "C" void MS_ABI impl__OnVScroll_CMFCTasksPane__IEAAXIIPEAVCScrollBar___Z(CMFCTasksPane*, unsigned int, unsigned int, CScrollBar*);
extern "C" void MS_ABI impl__RebuildMenu_CMFCTasksPane__IEAAXXZ(CMFCTasksPane*);
extern "C" void MS_ABI impl__RecalcLayout_CMFCTasksPane__QEAAXH_Z(CMFCTasksPane*, int);
extern "C" void MS_ABI impl__SaveHistory_CMFCTasksPane__IEAAXH_Z(CMFCTasksPane*, int);
extern "C" void MS_ABI impl__SetActivePage_CMFCTasksPane__QEAAXH_Z(CMFCTasksPane*, int);
extern "C" void MS_ABI impl__SetIconsList_CMFCTasksPane__QEAAXPEAU_IMAGELIST___Z(CMFCTasksPane*, HIMAGELIST);
extern "C" void MS_ABI impl__SetScrollSizes_CMFCTasksPane__IEAAXXZ(CMFCTasksPane*);
extern "C" int MS_ABI impl__SetWindowHeight_CMFCTasksPane__QEAAHHPEAUHWND____H_Z(CMFCTasksPane*, int, HWND, int);
extern "C" int MS_ABI impl__ShowTask_CMFCTasksPane__QEAAHHHHH_Z(CMFCTasksPane*, int, int, int, int);
extern "C" void* MS_ABI impl__TaskHitTest_CMFCTasksPane__IEBAPEAVCMFCTasksPaneTask__VCPoint___Z(const CMFCTasksPane*, long long);
extern "C" void MS_ABI impl__UpdateCaption_CMFCTasksPane__IEAAXXZ(CMFCTasksPane*);

namespace {

// Commands and strings of afxribbonres.h, timers and messages of afxres.h and afxpriv.h.
enum : UINT {
    idTasksPane = 17019, idBack = 17020, idForward = 17021, idHome = 17022, idClose = 17023, idOther = 17024,
    timerAnimation = 0xec0b, timerScroll = 0xec0c,
    idRecentFileFirst = 0xe110, idRecentFileLast = 0xe11f, idIdleMessage = 0xe001,
    messageSetString = 0x0362,
};
enum : UINT { hitBack = HTHELP + 2, hitForward = HTHELP + 3, hitMenu = HTHELP + 4 };   // afxcaptionbutton.h
enum : UINT_PTR { tipBack = 4, tipForward = 5, tipOther = 6 };
enum { imageArrowDown = 0, imageArrowUp = 7 };   // CMenuImages::IMAGES_IDS
constexpr int animationPeriod = 30, scrollPeriod = 80;
constexpr int separatorHeight = 10, scrollButtonBorder = 1, toolbarBorders = 3;
constexpr LPCWSTR stateSection = L"MFCTasksPanes", stateKey = L"MFCTasksPane", stateValue = L"Settings";

// The classes of afxtaskspane.h that hold the contents of the pane. Programs
// read these members and derive from the classes.
struct Page : CObject {
    Page(LPCWSTR name, CMFCTasksPane* pane) : m_strName(name), m_pTaskPane(pane) {}
    virtual BOOL SetACCData(CWnd* parent, CAccessibilityData& data) {
        return impl__SetACCData_CMFCTasksPanePropertyPage__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(this, parent, &data);
    }

    CString m_strName;
    CMFCTasksPane* m_pTaskPane;
};
static_assert(sizeof(Page) == 0x18);

struct Group : CObject {
    Group(Page* page, LPCWSTR name, BOOL bottom, BOOL special, HICON icon);
    ~Group() override;
    virtual BOOL SetACCData(CWnd* parent, CAccessibilityData& data) {
        return impl__SetACCData_CMFCTasksPaneTaskGroup__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(this, parent, &data);
    }

    Page* m_pPage;
    CString m_strName;
    CObList m_lstTasks;
    BOOL m_bIsBottom;
    BOOL m_bIsSpecial;
    BOOL m_bIsCollapsed = FALSE;
    CRect m_rect{0, 0, 0, 0};        // caption
    CRect m_rectGroup{0, 0, 0, 0};   // tasks
    CSize m_sizeIcon{0, 0};
    HICON m_hIcon;
    COLORREF m_clrText = CLR_INVALID;
    COLORREF m_clrTextHot = CLR_INVALID;
};
static_assert(sizeof(Group) == 0x98 && offsetof(Group, m_lstTasks) == 0x18 && offsetof(Group, m_rect) == 0x5c);

struct Task : CObject {
    Task(Group* group, LPCWSTR name, int icon, UINT command, DWORD_PTR data)
        : m_pGroup(group), m_strName(name ? name : L""), m_nIcon(icon), m_uiCommandID(command), m_dwUserData(data),
          m_bIsSeparator(name == nullptr) {}
    ~Task() override;
    virtual BOOL SetACCData(CWnd* parent, CAccessibilityData& data) {
        return impl__SetACCData_CMFCTasksPaneTask__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(this, parent, &data);
    }

    Group* m_pGroup;
    CString m_strName;
    CRect m_rect{0, 0, 0, 0};
    int m_nIcon;
    int m_nWindowHeight = 0;
    UINT m_uiCommandID;
    DWORD_PTR m_dwUserData;
    HWND m_hwndTask = nullptr;
    BOOL m_bAutoDestroyWindow = FALSE;
    BOOL m_bVisible = TRUE;
    BOOL m_bEnabled = TRUE;
    BOOL m_bIsSeparator;
    BOOL m_bIsBold = FALSE;
    COLORREF m_clrText = CLR_INVALID;
    COLORREF m_clrTextHot = CLR_INVALID;
};
static_assert(sizeof(Task) == 0x68 && offsetof(Task, m_uiCommandID) == 0x30 && offsetof(Task, m_clrText) == 0x5c);

Group::Group(Page* page, LPCWSTR name, BOOL bottom, BOOL special, HICON icon)
    : m_pPage(page), m_strName(name ? name : L""), m_bIsBottom(bottom), m_bIsSpecial(special), m_hIcon(icon) {
    ICONINFO info{};
    if (!icon || !::GetIconInfo(icon, &info)) return;
    BITMAP bitmap{};
    if (info.hbmColor && ::GetObjectW(info.hbmColor, sizeof(bitmap), &bitmap))
        m_sizeIcon = CSize(bitmap.bmWidth, bitmap.bmHeight);
    if (info.hbmColor) ::DeleteObject(info.hbmColor);
    if (info.hbmMask) ::DeleteObject(info.hbmMask);
}

Group::~Group() {
    while (!m_lstTasks.IsEmpty()) delete m_lstTasks.RemoveHead();
}

Task::~Task() {
    if (!m_hwndTask || !m_bAutoDestroyWindow) return;
    if (auto* window = impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(m_hwndTask)) {
        window->DestroyWindow();
        delete window;
    } else {
        ::DestroyWindow(m_hwndTask);
    }
}

// Buttons of the navigation toolbar. The toolbar looks at the members.
class NavigateButton final : public CMFCToolBarButton {
public:
    using CMFCToolBarButton::CMFCToolBarButton;
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CTasksPaneNavigateButton__SAPEAUCRuntimeClass__XZ();
    }
};

class PageButton final : public CMFCToolBarMenuButton {
public:
    PageButton(CMFCTasksPane* owner, HMENU menu, LPCWSTR text) : CMFCToolBarMenuButton(UINT(-1), menu, -1, text), pane(owner) {}
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CTasksPaneMenuButton__SAPEAUCRuntimeClass__XZ();
    }
    CMFCTasksPane* pane;
};

class HistoryButton final : public CMFCToolBarMenuButton {
public:
    HistoryButton(CMFCTasksPane* owner, UINT command, int image, LPCWSTR text)
        : CMFCToolBarMenuButton(command, nullptr, image, text), pane(owner) {}
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CTasksPaneHistoryButton__SAPEAUCRuntimeClass__XZ();
    }
    CMFCTasksPane* pane;
    CStringList pages;
};
static_assert(sizeof(NavigateButton) == 0x88 && sizeof(PageButton) == 0x130 && sizeof(HistoryButton) == 0x168);

class NavigationToolbar final : public CMFCToolBar {
public:
    CRuntimeClass* GetRuntimeClass() const override { return impl__GetThisClass_CMFCTasksPaneToolBar__SAPEAUCRuntimeClass__XZ(); }
    const AFX_MSGMAP* GetMessageMap() const override {
        return impl__GetThisMessageMap_CMFCTasksPaneToolBar__KAPEBUAFX_MSGMAP__XZ();
    }
    void AdjustLayout() override {
        if (s_filled != this) impl__AdjustLayout_CMFCTasksPaneToolBar__MEAAXXZ(this);
    }
    void AdjustLocations() override { impl__AdjustLocations_CMFCTasksPaneToolBar__MEAAXXZ(this); }
    BOOL OnUserToolTip(CMFCToolBarButton* button, CString& text) const override {
        return impl__OnUserToolTip_CMFCTasksPaneToolBar__MEBAHPEAVCMFCToolBarButton__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(this, button, &text);
    }
    BOOL AllowShowOnList() const override { return FALSE; }
    BOOL AllowShowOnPaneMenu() const override { return FALSE; }
    BOOL IsButtonExtraSizeAvailable() const override { return FALSE; }

    void UpdateButtons() { impl__UpdateButtons_CMFCTasksPaneToolBar__QEAAXXZ(this); }
    void UpdateMenuButtonText(const CString& text) {
        impl__UpdateMenuButtonText_CMFCTasksPaneToolBar__QEAAXAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(this, &text);
    }

    // The toolbar that gets its buttons. This does not lay out the pane.
    static thread_local const NavigationToolbar* s_filled;

    CMFCToolBarMenuButton* m_pBtnBack = nullptr;
    CMFCToolBarMenuButton* m_pBtnForward = nullptr;
};
static_assert(sizeof(NavigationToolbar) == 0x1360);
thread_local const NavigationToolbar* NavigationToolbar::s_filled = nullptr;

int ScrollButtonHeight() {
    CSize arrow;
    impl__Size_CMenuImages__SA_AVCSize__XZ(&arrow);
    return arrow.cy + 2 * scrollButtonBorder;
}

// The members that CMFCTasksPane adds to CDockablePane, in the order of the
// public header. They are the last part of the object.
struct Members {
    BOOL m_bCanCollapse = TRUE;
    BOOL m_bUseNavigationToolbar = FALSE;
    BOOL m_bHistoryMenuButtons = FALSE;
    BOOL m_bUseScrollButtons = TRUE;
    BOOL m_bAnimationEnabled = TRUE;
    BOOL m_bOffsetCustomControls = TRUE;
    BOOL m_bMenuBtnPressed = FALSE;
    BOOL m_bWrapTasks = FALSE;
    BOOL m_bWrapLabels = FALSE;

    int m_iActivePage = 0;   // position in the history
    int m_iScrollMode = 0;   // -1 up, 1 down
    int m_iScrollBtnHeight = ScrollButtonHeight();
    int m_nVertScrollOffset = 0;
    int m_nVertScrollTotal = 0;
    int m_nVertScrollPage = 0;
    int m_nRowHeight = 0;
    int m_nAnimGroupExtraHeight = 0;
    int m_nVertMargin = -1;
    int m_nHorzMargin = -1;
    int m_nGroupVertOffset = -1;
    int m_nGroupCaptionHeight = -1;
    int m_nGroupCaptionHorzOffset = -1;
    int m_nGroupCaptionVertOffset = -1;
    int m_nTasksHorzOffset = -1;
    int m_nTasksIconHorzOffset = -1;
    int m_nTasksIconVertOffset = -1;

    const int m_nMaxHistory = 10;
    UINT m_uiToolbarBmpRes = 0;

    HFONT m_hFont = nullptr;
    CFont m_fontBold;
    CFont m_fontBoldUnderline;
    CFont m_fontUnderline;
    CSize m_sizeIcon{0, 0};
    CSize m_sizeToolbarImage{0, 0};
    CSize m_sizeToolbarButton{0, 0};
    CSize m_sizeAnim{0, 0};
    CRect m_rectToolbar{0, 0, 0, 0};
    CRect m_rectScrollUp{0, 0, 0, 0};
    CRect m_rectScrollDn{0, 0, 0, 0};
    CRect m_rectTasks{0, 0, 0, 0};
    CMenu m_menuOther;
    Task* m_pHotTask = nullptr;
    Task* m_pClickedTask = nullptr;

    CObList m_lstTasksPanes;   // pages
    CObList m_lstTaskGroups;
    CString m_strCaption;

    CScrollBar m_wndScrollVert;
    CImageList m_lstIcons;

    CArray<int, int> m_arrHistoryStack;

    Group* m_pHotGroupCaption = nullptr;
    Group* m_pClickedGroupCaption = nullptr;
    Group* m_pAnimatedGroup = nullptr;

    NavigationToolbar m_wndToolBar;
};
static_assert(offsetof(Members, m_hFont) == 0x550 - 0x4e0 && offsetof(Members, m_lstTasksPanes) == 0x608 - 0x4e0);
static_assert(offsetof(Members, m_wndToolBar) == 0x7b8 - 0x4e0 && sizeof(CMFCTasksPane) == 0x4e0 + sizeof(Members));

Members& Of(CMFCTasksPane* pane) {
    return *std::launder(reinterpret_cast<Members*>(reinterpret_cast<char*>(pane + 1) - sizeof(Members)));
}
const Members& Of(const CMFCTasksPane* pane) { return Of(const_cast<CMFCTasksPane*>(pane)); }

template<class T> std::vector<T*> Items(const CObList& list) {
    std::vector<T*> items;
    items.reserve(static_cast<std::size_t>(list.GetCount()));
    for (auto position = list.GetHeadPosition(); position != CObList::POSITION(nullptr);)
        items.push_back(static_cast<T*>(list.GetNext(position)));
    return items;
}
std::vector<Page*> Pages(const Members& self) { return Items<Page>(self.m_lstTasksPanes); }
std::vector<Group*> Groups(const Members& self) { return Items<Group>(self.m_lstTaskGroups); }
std::vector<Task*> Tasks(const Group& group) { return Items<Task>(group.m_lstTasks); }

template<class T> T* ItemAt(const CObList& list, int index) {
    if (index < 0 || index >= list.GetCount()) return nullptr;
    return static_cast<T*>(list.GetAt(list.FindIndex(index)));
}
Page* PageAt(const Members& self, int index) { return ItemAt<Page>(self.m_lstTasksPanes, index); }
Group* GroupAt(const Members& self, int index) { return ItemAt<Group>(self.m_lstTaskGroups, index); }
Task* TaskAt(const Members& self, int group, int task) {
    auto* owner = GroupAt(self, group);
    return owner ? ItemAt<Task>(owner->m_lstTasks, task) : nullptr;
}

int ActivePageIndex(const Members& self) { return self.m_arrHistoryStack.ElementAt(self.m_iActivePage); }
Page* ActivePage(const Members& self) { return PageAt(self, ActivePageIndex(self)); }

template<class T> T& Required(T* value) {
    if (!value) impl__AfxThrowInvalidArgException__YAXXZ();
    return *value;
}

CString ResourceText(UINT id) {
    CString text;
    if (auto module = impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(id)) {
        wchar_t buffer[256];
        text = CString(buffer, ::LoadStringW(module, id, buffer, _countof(buffer)));
    }
    return text;
}

// The fonts and margins in use.

// AFX_GLOBAL_DATA of afxglobals.h: the text fonts follow one another.
struct GlobalFonts {
    CFont fontRegular, fontTooltip, fontBold, fontDefaultGUIBold, fontUnderline, fontDefaultGUIUnderline;
};
constexpr std::size_t globalFontsPosition = 0x1a8;

const GlobalFonts& SharedFonts() {
    auto* data = impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    auto& initialized = *reinterpret_cast<BOOL*>(data);
    if (!initialized) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);
        initialized = TRUE;
    }
    return *reinterpret_cast<const GlobalFonts*>(data + globalFontsPosition);
}
HFONT Handle(const CFont& font) { return static_cast<HFONT>(font.GetSafeHandle()); }
HFONT PaneFont(const Members& self) {
    return self.m_hFont ? self.m_hFont : static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
}

struct Margins {
    int vertical, horizontal, groupGap;
    int captionHeight, captionX, captionY;
    int taskX, iconX, taskY;
};

struct ManagerMargins : CMFCVisualManager {
    static Margins Get() {
        const auto& manager = static_cast<const ManagerMargins&>(*CMFCVisualManager::GetInstance());
        const Margins margins{manager.m_nVertMargin, manager.m_nHorzMargin, manager.m_nGroupVertOffset,
                              manager.m_nGroupCaptionHeight, manager.m_nGroupCaptionHorzOffset, manager.m_nGroupCaptionVertOffset,
                              manager.m_nTasksHorzOffset, manager.m_nTasksIconHorzOffset, manager.m_nTasksIconVertOffset};
        // A manager without any margins has not set them.
        return margins.captionHeight || margins.vertical || margins.taskY ? margins : Margins{12, 12, 15, 25, 13, 7, 12, 5, 4};
    }
};

Margins MarginsOf(const Members& self) {
    const auto standard = ManagerMargins::Get();
    const auto choose = [](int own, int inherited) { return own == -1 ? inherited : own; };
    return {choose(self.m_nVertMargin, standard.vertical), choose(self.m_nHorzMargin, standard.horizontal),
            choose(self.m_nGroupVertOffset, standard.groupGap), choose(self.m_nGroupCaptionHeight, standard.captionHeight),
            choose(self.m_nGroupCaptionHorzOffset, standard.captionX), choose(self.m_nGroupCaptionVertOffset, standard.captionY),
            choose(self.m_nTasksHorzOffset, standard.taskX), choose(self.m_nTasksIconHorzOffset, standard.iconX),
            choose(self.m_nTasksIconVertOffset, standard.taskY)};
}

// A window DC for measuring that gives back its state.
class MeasureDC {
public:
    explicit MeasureDC(HWND window) : m_window(window), m_dc(::GetDC(window)), m_saved(::SaveDC(m_dc)) {}
    ~MeasureDC() {
        ::RestoreDC(m_dc, m_saved);
        ::ReleaseDC(m_window, m_dc);
    }
    MeasureDC(const MeasureDC&) = delete;
    MeasureDC& operator=(const MeasureDC&) = delete;

    void Select(HFONT font) { ::SelectObject(m_dc, font); }
    int LineHeight() const {
        TEXTMETRICW metrics{};
        ::GetTextMetricsW(m_dc, &metrics);
        return metrics.tmHeight;
    }
    int TextHeight(const CString& text) const {
        SIZE size{};
        ::GetTextExtentPoint32W(m_dc, text, text.GetLength(), &size);
        return size.cy;
    }
    int WrappedHeight(const CString& text, int left, int right) const {
        RECT bounds{left, 0, right, 0};
        ::DrawTextW(m_dc, text, text.GetLength(), &bounds, DT_CALCRECT | DT_WORDBREAK);
        return bounds.bottom;
    }

private:
    HWND m_window;
    HDC m_dc;
    int m_saved;
};

// Places the groups of the active page below each other, starting at the
// scroll position, or only measures them.
class PageLayout {
public:
    PageLayout(CMFCTasksPane& pane, bool measureOnly)
        : m_pane(pane), m_self(Of(&pane)), m_margins(MarginsOf(m_self)), m_dc(pane.m_hWnd), m_measureOnly(measureOnly) {}

    int Run();   // the bottom of the page when it is not scrolled

private:
    int PlaceGroup(Group& group, int top);                              // returns its bottom
    void PlaceTasks(Group& group, const CRect& caption, bool animated); // sets m_rectGroup
    int TaskHeight(const Task& task, const CRect& bounds) const;
    void AlignToBottom(Group& group) const;
    void PlaceWindows(const Group& group, bool shown) const;

    CMFCTasksPane& m_pane;
    Members& m_self;
    const Margins m_margins;
    MeasureDC m_dc;
    const bool m_measureOnly;
    int m_captionTextHeight = 0;
};

int PageLayout::Run() {
    m_dc.Select(PaneFont(m_self));
    m_self.m_nRowHeight = (std::max)(m_dc.LineHeight(), m_self.m_sizeIcon.cy);
    if (!m_measureOnly) m_self.m_nAnimGroupExtraHeight = 0;
    m_dc.Select(Handle(SharedFonts().fontBold));
    m_captionTextHeight = m_dc.LineHeight();
    m_dc.Select(Handle(SharedFonts().fontRegular));

    const auto* page = ActivePage(m_self);
    const int scrolled = m_self.m_nVertScrollOffset * m_self.m_nRowHeight;
    int y = m_self.m_rectTasks.top + m_margins.vertical - scrolled;
    for (auto* group : Groups(m_self)) {
        if (group->m_pPage == page) y = PlaceGroup(*group, y) + m_margins.groupGap;
        else if (!m_measureOnly) PlaceWindows(*group, false);
    }
    return y - m_margins.groupGap + m_margins.vertical + scrolled;
}

int PageLayout::PlaceGroup(Group& group, int top) {
    CRect caption(m_self.m_rectTasks);
    caption.DeflateRect(m_margins.horizontal, 0);
    const int height = group.m_strName.IsEmpty() ? 0 :
        (std::max)(m_margins.captionHeight, m_captionTextHeight + m_margins.captionY);
    // A tall icon stands on the bottom line of the caption.
    if (group.m_hIcon && group.m_sizeIcon.cx < caption.right - caption.left)
        top += (std::max)(0, group.m_sizeIcon.cy - height);
    caption.top = top;
    caption.bottom = top + height;

    const bool animated = !m_measureOnly && &group == m_self.m_pAnimatedGroup;
    const bool expanded = !group.m_bIsCollapsed || animated;
    const CRect before = group.m_rectGroup;
    if (expanded) {
        PlaceTasks(group, caption, animated);
    } else {
        group.m_rectGroup.SetRect(caption.left, caption.bottom - 1, caption.right, caption.bottom - 1);
        if (!m_measureOnly)
            for (auto* task : Tasks(group))
                if (!task->m_hwndTask) task->m_rect.SetRectEmpty();
    }
    const int bottom = expanded ? group.m_rectGroup.bottom : caption.bottom;
    if (m_measureOnly) {
        group.m_rectGroup = before;
        return bottom;
    }
    group.m_rect = caption;
    if (group.m_bIsBottom && !group.m_lstTasks.IsEmpty()) AlignToBottom(group);
    PlaceWindows(group, expanded);
    return bottom;
}

void PageLayout::PlaceTasks(Group& group, const CRect& caption, bool animated) {
    const CSize borders = m_pane.GetTasksGroupBorders();
    const int limit = caption.bottom + m_self.m_sizeAnim.cy;   // during an animation
    int y = caption.bottom, fullBottom = caption.bottom;
    bool space = true;   // above the first task and below a window
    for (auto* task : Tasks(group)) {
        const bool flush = task->m_hwndTask && !m_self.m_bOffsetCustomControls;   // a window up to the border
        const int indent = flush ? borders.cx : m_margins.taskX, gap = flush ? borders.cy : m_margins.taskY;
        CRect bounds(caption.left + indent, y, caption.right - indent, y);
        if (!task->m_bVisible) {
            if (m_measureOnly) continue;
            if (task->m_hwndTask) task->m_rect = bounds;
            else task->m_rect.SetRectEmpty();
            continue;
        }
        const int height = task->m_hwndTask ? task->m_nWindowHeight : TaskHeight(*task, bounds);
        const BOOL wrapped = task->m_uiCommandID ? m_self.m_bWrapTasks : m_self.m_bWrapLabels;
        if (!task->m_hwndTask && !wrapped) bounds.right = (std::max)(bounds.left, bounds.right);
        if (space) {
            y += gap;
            fullBottom += gap;
        }
        space = task->m_hwndTask != nullptr;
        bounds.top = y;
        bounds.bottom = y + height;
        y = bounds.bottom + gap;
        fullBottom += height + gap;
        if (animated) {
            bounds.bottom = (std::max)(bounds.top, (std::min)(bounds.bottom, limit - 1));
            y = (std::min)(y, limit);
        }
        if (!m_measureOnly) task->m_rect = bounds;
    }
    if (animated) m_self.m_nAnimGroupExtraHeight = fullBottom - limit;
    group.m_rectGroup.SetRect(caption.left, caption.bottom, caption.right, animated ? limit : y);
}

int PageLayout::TaskHeight(const Task& task, const CRect& bounds) const {
    int height;
    if (task.m_uiCommandID ? m_self.m_bWrapTasks : m_self.m_bWrapLabels) {
        height = m_dc.WrappedHeight(task.m_strName, bounds.left + m_self.m_sizeIcon.cx + m_margins.iconX, bounds.right);
    } else {
        height = task.m_bIsSeparator ? separatorHeight : m_dc.TextHeight(task.m_strName);
    }
    return (std::max)(height, m_self.m_sizeIcon.cy);
}

void PageLayout::AlignToBottom(Group& group) const {
    const int free = m_self.m_rectTasks.bottom - m_margins.vertical - group.m_rectGroup.bottom;
    if (free <= 0) return;
    group.m_rect.OffsetRect(0, free);
    group.m_rectGroup.OffsetRect(0, free);
    for (auto* task : Tasks(group)) task->m_rect.OffsetRect(0, free);
}

void PageLayout::PlaceWindows(const Group& group, bool shown) const {
    for (auto* task : Tasks(group)) {
        if (!task->m_hwndTask) continue;
        auto& bounds = task->m_rect;
        const bool visible = shown && task->m_bVisible;
        if (visible) bounds.bottom = (std::min)(bounds.bottom, m_self.m_rectTasks.bottom);
        if (visible && !bounds.IsRectEmpty())
            ::SetWindowPos(task->m_hwndTask, nullptr, bounds.left, bounds.top, bounds.right - bounds.left,
                           bounds.bottom - bounds.top, SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        else
            ::ShowWindow(task->m_hwndTask, SW_HIDE);
    }
}

void Redraw(CMFCTasksPane* pane, const RECT* bounds = nullptr) {
    if (pane->m_hWnd) ::RedrawWindow(pane->m_hWnd, bounds, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
}

// Call after a change of the contents.
void Relayout(CMFCTasksPane* pane, bool redraw) {
    impl__AdjustScroll_CMFCTasksPane__IEAAXXZ(pane);
    pane->ReposTasks(FALSE);
    if (redraw) Redraw(pane);
}

// Pointers to an item that is about to go

void Forget(Members& self, const Task* task) {
    if (self.m_pHotTask == task) self.m_pHotTask = nullptr;
    if (self.m_pClickedTask == task) self.m_pClickedTask = nullptr;
}
void DeleteTask(Members& self, Task* task) {
    Forget(self, task);
    delete task;
}
void DeleteGroup(CMFCTasksPane* pane, Group* group) {
    auto& self = Of(pane);
    if (self.m_pHotGroupCaption == group) self.m_pHotGroupCaption = nullptr;
    if (self.m_pClickedGroupCaption == group) self.m_pClickedGroupCaption = nullptr;
    if (self.m_pAnimatedGroup == group) {
        self.m_pAnimatedGroup = nullptr;
        self.m_sizeAnim = CSize(0, 0);
        if (pane->m_hWnd) ::KillTimer(pane->m_hWnd, timerAnimation);
    }
    for (auto* task : Tasks(*group)) Forget(self, task);
    self.m_lstTaskGroups.RemoveAt(self.m_lstTaskGroups.Find(group));
    delete group;
}
void DeleteGroups(CMFCTasksPane* pane, const Page* page) {
    for (auto* group : Groups(Of(pane)))
        if (group->m_pPage == page) DeleteGroup(pane, group);
}

BOOL Collapse(CMFCTasksPane* pane, Group* group, BOOL collapse) {
    if (!group) return FALSE;
    if (group->m_bIsCollapsed != collapse) {
        group->m_bIsCollapsed = collapse;
        Relayout(pane, true);
    }
    return TRUE;
}

// Finds the first task that fits.
template<class Condition>
BOOL LocateTask(const CMFCTasksPane* pane, Condition fits, int* groupIndex, int* taskIndex) {
    int g = 0;
    for (auto* group : Groups(Of(pane))) {
        int t = 0;
        for (auto* task : Tasks(*group)) {
            if (fits(*task)) {
                *groupIndex = g;
                *taskIndex = t;
                return TRUE;
            }
            ++t;
        }
        ++g;
    }
    *groupIndex = *taskIndex = -1;
    return FALSE;
}

// Shows the page at the active position of the history.
void ShowActivePage(CMFCTasksPane* pane) {
    auto& self = Of(pane);
    self.m_nVertScrollOffset = 0;
    if (pane->m_hWnd) impl__UpdateCaption_CMFCTasksPane__IEAAXXZ(pane);
    impl__RebuildMenu_CMFCTasksPane__IEAAXXZ(pane);
    pane->OnActivateTasksPanePage();
    impl__RecalcLayout_CMFCTasksPane__QEAAXH_Z(pane, TRUE);
}

bool ShowsNavigationToolbar(const CMFCTasksPane* pane) {
    const auto& self = Of(pane);
    if (self.m_lstTasksPanes.GetCount() <= 1) return false;
    // Only its own floating frame shows the navigation buttons in the caption.
    if (self.m_bUseNavigationToolbar || impl__GetParentTabbedPane_CBasePane__QEBAPEAVCBaseTabbedPane__XZ(pane)) return true;
    auto* frame = pane->GetParentMiniFrame(TRUE);
    return frame && !frame->IsKindOf(impl__GetThisClass_CMFCTasksPaneFrameWnd__SAPEAUCRuntimeClass__XZ());
}

void SetNavigationImages(Members& self) {
    auto& toolbar = self.m_wndToolBar;
    const bool own = self.m_uiToolbarBmpRes != 0;
    CSize image(16, 16), button(20, 20);
    if (own) {
        const auto given = [](const CSize& size) { return size.cx || size.cy; };
        image = given(self.m_sizeToolbarImage) ? self.m_sizeToolbarImage : toolbar.m_sizeImageLocked;
        button = given(self.m_sizeToolbarButton) ? self.m_sizeToolbarButton : toolbar.m_sizeButtonLocked;
    }
    toolbar.m_bLocked = TRUE;
    toolbar.m_bLargeIconsAreEnbaled = FALSE;
    impl__SetLockedSizes_CMFCToolBar__QEAAXUtagSIZE__0H_Z(&toolbar, button, image, FALSE);
    const UINT resource = own ? self.m_uiToolbarBmpRes : idTasksPane;
    auto module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(MAKEINTRESOURCEW(resource), RT_BITMAP);
    toolbar.m_ImagesLocked.Clear();
    // The bar is a common control that draws the images itself.
    ::SendMessageW(toolbar.m_hWnd, TB_SETBITMAPSIZE, 0, MAKELPARAM(image.cx, image.cy));
    ::SendMessageW(toolbar.m_hWnd, TB_SETBUTTONSIZE, 0, MAKELPARAM(button.cx, button.cy));
    if (!module || !::FindResourceW(module, MAKEINTRESOURCEW(resource), RT_BITMAP)) return;
    toolbar.m_ImagesLocked.Load(resource, module, FALSE);
    TBADDBITMAP strip{module, resource};
    ::SendMessageW(toolbar.m_hWnd, TB_ADDBITMAP, 4, reinterpret_cast<LPARAM>(&strip));
}

CToolTipCtrl* TooltipOf(CMFCTasksPane* pane) {
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    const auto state = g_paneCoreState_Mfccore.find(pane);
    return state == g_paneCoreState_Mfccore.end() ? nullptr : state->second.toolTip;
}

// The part of the pane below the mouse
Group* GroupBelow(const CMFCTasksPane* pane, CPoint point) {
    return reinterpret_cast<Group*>(pane->GroupCaptionHitTest(point));
}
Task* TaskBelow(const CMFCTasksPane* pane, CPoint point) {
    static_assert(sizeof(point) == sizeof(long long));
    long long packed;
    std::memcpy(&packed, &point, sizeof(packed));
    return static_cast<Task*>(impl__TaskHitTest_CMFCTasksPane__IEBAPEAVCMFCTasksPaneTask__VCPoint___Z(pane, packed));
}
struct Hit {
    Hit(const CMFCTasksPane* pane, CPoint point) : group(GroupBelow(pane, point)), task(TaskBelow(pane, point)) {}
    Group* group;
    Task* task;
};
CPoint UnpackPoint(long long packed) {
    CPoint point;
    std::memcpy(&point, &packed, sizeof(point));
    return point;
}

CPoint CursorIn(HWND window) {
    POINT point{};
    ::GetCursorPos(&point);
    ::ScreenToClient(window, &point);
    return point;
}

void ReleaseMouse(HWND window) {
    if (::GetCapture() == window) ::ReleaseCapture();
}

// Forgets the item below the mouse and shows it in the normal state.
void ClearHot(CMFCTasksPane* pane) {
    auto& self = Of(pane);
    auto* group = std::exchange(self.m_pHotGroupCaption, nullptr);
    auto* task = std::exchange(self.m_pHotTask, nullptr);
    if (group || task) Redraw(pane, group ? group->m_rect : task->m_rect);
}

// The rest of an animated group and what is below it
CRect AnimatedArea(CMFCTasksPane* pane, const Group& group) {
    CRect area;
    ::GetClientRect(pane->m_hWnd, area);
    area.top = group.m_rect.top - 1;
    return area;
}

void AnimateGroup(CMFCTasksPane* pane) {
    auto& self = Of(pane);
    auto* group = self.m_pAnimatedGroup;
    if (!group) {
        ::KillTimer(pane->m_hWnd, timerAnimation);
        return;
    }
    const auto area = AnimatedArea(pane, *group);
    Redraw(pane, area);
    const auto now = static_cast<std::int32_t>(std::clock());
    const int rows = (now - impl__m_nLastAnimTime_CMFCTasksPane__1JA + animationPeriod / 2) / animationPeriod;
    impl__m_nLastAnimTime_CMFCTasksPane__1JA = now;
    const int full = self.m_sizeAnim.cy + self.m_nAnimGroupExtraHeight;
    self.m_sizeAnim.cy += (group->m_bIsCollapsed ? -rows : rows) * self.m_nRowHeight;
    if (rows > 0 && (group->m_bIsCollapsed ? self.m_sizeAnim.cy <= 0 : self.m_sizeAnim.cy >= full)) {
        self.m_pAnimatedGroup = nullptr;
        self.m_sizeAnim = CSize(0, 0);
        ::KillTimer(pane->m_hWnd, timerAnimation);
    }
    pane->ReposTasks(FALSE);
    ::InvalidateRect(pane->m_hWnd, area, TRUE);
}

void ScrollByButton(CMFCTasksPane* pane) {
    auto& self = Of(pane);
    const auto& button = self.m_iScrollMode < 0 ? self.m_rectScrollUp : self.m_rectScrollDn;
    if (!self.m_iScrollMode || !::PtInRect(button, CursorIn(pane->m_hWnd))) {
        self.m_iScrollMode = 0;
        ::KillTimer(pane->m_hWnd, timerScroll);
        Redraw(pane);
        return;
    }
    self.m_nVertScrollOffset += self.m_iScrollMode;
    impl__AdjustScroll_CMFCTasksPane__IEAAXXZ(pane);
    pane->ReposTasks(FALSE);
    ::InvalidateRect(pane->m_hWnd, nullptr, TRUE);
}

// Command state of the tasks with one command in one group
class TaskCmdUI final : public CCmdUI {
public:
    void Enable(BOOL enable) override {
        m_bEnableChanged = TRUE;
        for (auto* task : Matching()) {
            if (!task->m_bEnabled == !enable) continue;
            task->m_bEnabled = enable;
            ::InvalidateRect(m_pOther->m_hWnd, task->m_rect, TRUE);
        }
    }
    void SetCheck(int) override {}
    void SetRadio(BOOL) override {}
    void SetText(const wchar_t* text) override {
        CString name(&Required(text));
        const int accelerator = name.Find(L'\t');
        if (accelerator >= 0) name = name.Left(accelerator);
        for (auto* task : Matching()) {
            if (task->m_strName == name) continue;
            task->m_strName = name;
            ::InvalidateRect(m_pOther->m_hWnd, task->m_rect, TRUE);
        }
    }

private:
    std::vector<Task*> Matching() const {
        std::vector<Task*> tasks;
        if (auto* group = GroupAt(Of(static_cast<const CMFCTasksPane*>(m_pOther)), static_cast<int>(m_nIndex)))
            for (auto* task : Tasks(*group))
                if (task->m_uiCommandID == m_nID) tasks.push_back(task);
        return tasks;
    }
};

// The registry key of a pane
class PaneStore {
public:
    PaneStore(CMFCTasksPane* pane, LPCWSTR profile, int index, UINT id, bool readOnly) {
        alignas(CString) char raw[sizeof(CString)];
        auto& section = *impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
            reinterpret_cast<CString*>(raw), stateSection, profile);
        if (index == -1) index = ::GetDlgCtrlID(pane->m_hWnd);
        if (id == UINT(-1)) m_path.Format(L"%s%s-%d", section.GetString(), stateKey, index);
        else m_path.Format(L"%s%s-%d%x", section.GetString(), stateKey, index, id);
        section.~CString();
        m_store = static_cast<CSettingsStore*>(impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(m_holder, FALSE, readOnly));
    }
    ~PaneStore() { delete static_cast<CObject*>(m_holder[0]); }
    PaneStore(const PaneStore&) = delete;
    PaneStore& operator=(const PaneStore&) = delete;

    CSettingsStore* operator->() const { return m_store; }
    LPCWSTR Path() const { return m_path; }

private:
    void* m_holder[2]{};   // CSettingsStoreSP
    CSettingsStore* m_store;
    CString m_path;
};

} // namespace

CMFCTasksPane::CMFCTasksPane() {
    new (&Of(this)) Members;
    Of(this).m_arrHistoryStack.Add(0);
}

CMFCTasksPane::~CMFCTasksPane() {
    if (::IsWindow(m_hWnd)) DestroyWindow();
    auto& self = Of(this);
    for (auto* group : Groups(self)) DeleteGroup(this, group);
    while (!self.m_lstTasksPanes.IsEmpty()) delete self.m_lstTasksPanes.RemoveHead();
    self.~Members();
}

// Pages

// Symbol: ?AddPage@CMFCTasksPane@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__AddPage_CMFCTasksPane__QEAAHPEB_W_Z(CMFCTasksPane* pThis, const wchar_t* lpszPageLabel)
{
    auto& pages = Of(pThis).m_lstTasksPanes;
    pages.AddTail(new Page(&Required(lpszPageLabel), pThis));
    impl__RebuildMenu_CMFCTasksPane__IEAAXXZ(pThis);
    return static_cast<int>(pages.GetCount()) - 1;
}

// The first page always stays.
// Symbol: ?RemovePage@CMFCTasksPane@@QEAAXH@Z
extern "C" void MS_ABI impl__RemovePage_CMFCTasksPane__QEAAXH_Z(CMFCTasksPane* pThis, int nPage)
{
    if (nPage <= 0) return;
    auto& self = Of(pThis);
    auto* page = &Required(PageAt(self, nPage));
    DeleteGroups(pThis, page);

    // Drop the page from the history. Visits of one page that meet become one.
    auto& history = self.m_arrHistoryStack;
    if (history.GetSize() > 1) {
        const int shown = ActivePageIndex(self);
        std::vector<int> kept;
        int active = 0;
        for (int i = 0; i < history.GetSize(); ++i) {
            const int visited = history.ElementAt(i);
            const bool keep = visited != nPage && (kept.empty() || kept.back() != visited);
            if (i == self.m_iActivePage) active = static_cast<int>(kept.size()) - (keep || visited == nPage ? 0 : 1);
            if (keep) kept.push_back(visited);
        }
        if (kept.empty()) kept.push_back(0);
        history.RemoveAll();
        for (int visited : kept) history.Add(visited);
        self.m_iActivePage = (std::min)(active, static_cast<int>(kept.size()) - 1);
        if (ActivePageIndex(self) != shown) ShowActivePage(pThis);
        else impl__RecalcLayout_CMFCTasksPane__QEAAXH_Z(pThis, TRUE);
    }

    self.m_lstTasksPanes.RemoveAt(self.m_lstTasksPanes.Find(page));
    delete page;
    for (int i = 0; i < history.GetSize(); ++i)
        if (history.ElementAt(i) > nPage) --history.ElementAt(i);
    impl__RebuildMenu_CMFCTasksPane__IEAAXXZ(pThis);
}

// Symbol: ?RemoveAllPages@CMFCTasksPane@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAllPages_CMFCTasksPane__QEAAXXZ(CMFCTasksPane* pThis)
{
    auto& self = Of(pThis);
    const bool changed = ActivePageIndex(self) != 0;
    const auto pages = Pages(self);
    for (std::size_t i = 1; i < pages.size(); ++i) {
        DeleteGroups(pThis, pages[i]);
        self.m_lstTasksPanes.RemoveTail();
    }
    self.m_arrHistoryStack.RemoveAll();
    self.m_arrHistoryStack.Add(0);
    self.m_iActivePage = 0;
    if (changed) ShowActivePage(pThis);
    else impl__RebuildMenu_CMFCTasksPane__IEAAXXZ(pThis);
    for (std::size_t i = 1; i < pages.size(); ++i) delete pages[i];
}

// Symbol: ?SetActivePage@CMFCTasksPane@@QEAAXH@Z
extern "C" void MS_ABI impl__SetActivePage_CMFCTasksPane__QEAAXH_Z(CMFCTasksPane* pThis, int nPage)
{
    auto& self = Of(pThis);
    if (ActivePageIndex(self) == nPage) return;
    impl__SaveHistory_CMFCTasksPane__IEAAXH_Z(pThis, nPage);
    self.m_iActivePage = static_cast<int>(self.m_arrHistoryStack.GetSize()) - 1;
    Required(ActivePage(self));
    ShowActivePage(pThis);
}

// Symbol: ?ChangeActivePage@CMFCTasksPane@@IEAAXHH@Z
extern "C" void MS_ABI impl__ChangeActivePage_CMFCTasksPane__IEAAXHH_Z(CMFCTasksPane* pThis, int nNewPageHistIdx, int nOldPageHistIdx)
{
    const auto& self = Of(pThis);
    if (nNewPageHistIdx == nOldPageHistIdx) return;
    for (int index : {nNewPageHistIdx, nOldPageHistIdx}) Required(PageAt(self, self.m_arrHistoryStack.ElementAt(index)));
    ShowActivePage(pThis);
}

// A new page replaces what could be reached with the forward button.
// Symbol: ?SaveHistory@CMFCTasksPane@@IEAAXH@Z
extern "C" void MS_ABI impl__SaveHistory_CMFCTasksPane__IEAAXH_Z(CMFCTasksPane* pThis, int nPage)
{
    auto& self = Of(pThis);
    auto& history = self.m_arrHistoryStack;
    const auto forward = history.GetSize() - self.m_iActivePage - 1;
    if (forward > 0) history.RemoveAt(self.m_iActivePage + 1, forward);
    history.Add(nPage);
    if (history.GetSize() > self.m_nMaxHistory) history.RemoveAt(0, history.GetSize() - self.m_nMaxHistory);
}

// Symbol: ?GetPreviousPages@CMFCTasksPane@@QEBAXAEAVCStringList@@@Z
extern "C" void MS_ABI impl__GetPreviousPages_CMFCTasksPane__QEBAXAEAVCStringList___Z(const CMFCTasksPane* pThis, CStringList* pList)
{
    const auto& self = Of(pThis);
    pList->RemoveAll();
    for (int i = self.m_iActivePage - 1; i >= 0; --i)
        pList->AddTail(Required(PageAt(self, self.m_arrHistoryStack.ElementAt(i))).m_strName);
}

// Symbol: ?GetNextPages@CMFCTasksPane@@QEBAXAEAVCStringList@@@Z
extern "C" void MS_ABI impl__GetNextPages_CMFCTasksPane__QEBAXAEAVCStringList___Z(const CMFCTasksPane* pThis, CStringList* pList)
{
    const auto& self = Of(pThis);
    pList->RemoveAll();
    for (int i = self.m_iActivePage + 1; i < self.m_arrHistoryStack.GetSize(); ++i)
        pList->AddTail(Required(PageAt(self, self.m_arrHistoryStack.ElementAt(i))).m_strName);
}

// Symbol: ?GetPageByGroup@CMFCTasksPane@@QEBAHHAEAH@Z
extern "C" int MS_ABI impl__GetPageByGroup_CMFCTasksPane__QEBAHHAEAH_Z(
    const CMFCTasksPane* pThis, int nGroup, int* pnPage)
{
    const auto& self = Of(pThis);
    const auto* group = GroupAt(self, nGroup);
    if (!group) return FALSE;
    const auto pages = Pages(self);
    const auto page = std::find(pages.begin(), pages.end(), group->m_pPage);
    if (page == pages.end()) return FALSE;
    *pnPage = static_cast<int>(page - pages.begin());
    return TRUE;
}

// Symbol: ?SetCaption@CMFCTasksPane@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetCaption_CMFCTasksPane__QEAAXPEB_W_Z(CMFCTasksPane* pThis, const wchar_t* lpszCaption) {
    pThis->SetCaption(lpszCaption);
}
void CMFCTasksPane::SetCaption(const wchar_t* caption) {
    Of(this).m_strCaption = &Required(caption);
    impl__UpdateCaption_CMFCTasksPane__IEAAXXZ(this);
}

// Symbol: ?SetPageCaption@CMFCTasksPane@@QEAAXHPEB_W@Z
extern "C" void MS_ABI impl__SetPageCaption_CMFCTasksPane__QEAAXHPEB_W_Z(
    CMFCTasksPane* pThis, int nPageIdx, const wchar_t* lpszName)
{
    Required(PageAt(Of(pThis), nPageIdx)).m_strName = &Required(lpszName);
    impl__RebuildMenu_CMFCTasksPane__IEAAXXZ(pThis);
    impl__UpdateCaption_CMFCTasksPane__IEAAXXZ(pThis);
}

// The caption of a pane with a single page is the name of that page.
// Symbol: ?UpdateCaption@CMFCTasksPane@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateCaption_CMFCTasksPane__IEAAXXZ(CMFCTasksPane* pThis)
{
    if (!pThis->m_hWnd) impl__AfxThrowInvalidArgException__YAXXZ();
    auto& self = Of(pThis);
    const CString name = Required(ActivePage(self)).m_strName;
    const bool single = self.m_lstTasksPanes.GetCount() == 1 && !self.m_bUseNavigationToolbar;
    const CString caption = single ? name : self.m_strCaption;
    impl__SetWindowTextW_CWnd__QEAAXPEB_W_Z(pThis, caption);
    if (self.m_wndToolBar.m_hWnd) {
        self.m_wndToolBar.UpdateMenuButtonText(name);
        self.m_wndToolBar.UpdateButtons();
    }
    ::SendMessageW(pThis->m_hWnd, WM_NCPAINT, 0, 0);
}

// Symbol: ?CreateMenu@CMFCTasksPane@@QEBAPEAUHMENU__@@XZ
extern "C" HMENU MS_ABI impl__CreateMenu_CMFCTasksPane__QEBAPEAUHMENU____XZ(const CMFCTasksPane* pThis)
{
    const auto& self = Of(pThis);
    const auto* active = ActivePage(self);
    const HMENU menu = ::CreatePopupMenu();
    for (const auto* page : Pages(self))
        ::AppendMenuW(menu, MF_STRING | (page == active ? MF_CHECKED : 0), idOther, page->m_strName);
    return menu;
}

// Symbol: ?RebuildMenu@CMFCTasksPane@@IEAAXXZ
extern "C" void MS_ABI impl__RebuildMenu_CMFCTasksPane__IEAAXXZ(CMFCTasksPane* pThis)
{
    auto& menu = Of(pThis).m_menuOther;
    menu.DestroyMenu();
    menu.Attach(impl__CreateMenu_CMFCTasksPane__QEBAPEAUHMENU____XZ(pThis));
}

// Navigation

// Symbol: ?OnPressBackButton@CMFCTasksPane@@UEAAXXZ
extern "C" void MS_ABI impl__OnPressBackButton_CMFCTasksPane__UEAAXXZ(
    CMFCTasksPane* pThis)
{
    auto& self = Of(pThis);
    if (self.m_iActivePage <= 0) return;
    --self.m_iActivePage;
    ShowActivePage(pThis);
}
// Symbol: ?OnPressForwardButton@CMFCTasksPane@@UEAAXXZ
extern "C" void MS_ABI impl__OnPressForwardButton_CMFCTasksPane__UEAAXXZ(
    CMFCTasksPane* pThis)
{
    auto& self = Of(pThis);
    if (self.m_iActivePage + 1 >= self.m_arrHistoryStack.GetSize()) return;
    ++self.m_iActivePage;
    ShowActivePage(pThis);
}
// Symbol: ?OnPressHomeButton@CMFCTasksPane@@UEAAXXZ
extern "C" void MS_ABI impl__OnPressHomeButton_CMFCTasksPane__UEAAXXZ(
    CMFCTasksPane* pThis)
{
    impl__SetActivePage_CMFCTasksPane__QEAAXH_Z(pThis, 0);
}
// Symbol: ?OnPressOtherButton@CMFCTasksPane@@UEAAXPEAVCMFCCaptionMenuButton@@PEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnPressOtherButton_CMFCTasksPane__UEAAXPEAVCMFCCaptionMenuButton__PEAVCWnd___Z(
    CMFCTasksPane* pThis, void* pbtn, CWnd* pWndOwner)
{
    if (!pbtn || !pWndOwner) return;
    impl__ShowMenu_CMFCCaptionMenuButton__QEAAXPEAUHMENU____PEAVCWnd___Z(pbtn, Of(pThis).m_menuOther.m_hMenu, pWndOwner);
    const int page = impl__m_nLastCommandIndex_CMFCPopupMenuBar__1HA;
    if (static_cast<S_Cmfccaptionmenubutton*>(pbtn)->m_nMenuResult && page >= 0)
        impl__SetActivePage_CMFCTasksPane__QEAAXH_Z(pThis, page);
}
// Symbol: ?OnBack@CMFCTasksPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnBack_CMFCTasksPane__IEAAXXZ(CMFCTasksPane* pThis)
{
    pThis->OnPressBackButton();
}
// Symbol: ?OnForward@CMFCTasksPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnForward_CMFCTasksPane__IEAAXXZ(
    CMFCTasksPane* pThis)
{
    pThis->OnPressForwardButton();
}
// Symbol: ?OnHome@CMFCTasksPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnHome_CMFCTasksPane__IEAAXXZ(
    CMFCTasksPane* pThis)
{
    pThis->OnPressHomeButton();
}
// All pages in the menu have the same command.
// Symbol: ?OnOther@CMFCTasksPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnOther_CMFCTasksPane__IEAAXXZ(
    CMFCTasksPane* pThis)
{
    const int page = impl__m_nLastCommandIndex_CMFCPopupMenuBar__1HA;
    if (page >= 0) impl__SetActivePage_CMFCTasksPane__QEAAXH_Z(pThis, page);
}
// Symbol: ?OnClose@CMFCTasksPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnClose_CMFCTasksPane__IEAAXXZ(
    CMFCTasksPane* pThis)
{
    pThis->ShowPane(FALSE, FALSE, FALSE);
}

void CMFCTasksPane::OnUpdateBack(CCmdUI* ui) { ui->Enable(Of(this).m_iActivePage > 0); }
void CMFCTasksPane::OnUpdateForward(CCmdUI* ui) {
    ui->Enable(Of(this).m_iActivePage + 1 < Of(this).m_arrHistoryStack.GetSize());
}
void CMFCTasksPane::OnUpdateClose(CCmdUI* ui) { ui->Enable(CanBeClosed()); }
// Symbol: ?OnUpdateBack@CMFCTasksPane@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateBack_CMFCTasksPane__IEAAXPEAVCCmdUI___Z(CMFCTasksPane* pThis, CCmdUI* ui) {
    pThis->OnUpdateBack(ui);
}
// Symbol: ?OnUpdateClose@CMFCTasksPane@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateClose_CMFCTasksPane__IEAAXPEAVCCmdUI___Z(CMFCTasksPane* pThis, CCmdUI* ui) {
    pThis->OnUpdateClose(ui);
}
// Symbol: ?OnUpdateForward@CMFCTasksPane@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateForward_CMFCTasksPane__IEAAXPEAVCCmdUI___Z(CMFCTasksPane* pThis, CCmdUI* ui) {
    pThis->OnUpdateForward(ui);
}

// Symbol: ?CreateNavigationToolbar@CMFCTasksPane@@IEAAHXZ
extern "C" int MS_ABI impl__CreateNavigationToolbar_CMFCTasksPane__IEAAHXZ(CMFCTasksPane* pThis)
{
    auto& self = Of(pThis);
    auto& toolbar = self.m_wndToolBar;
    if (!pThis->m_hWnd || toolbar.m_hWnd) return FALSE;
    constexpr DWORD style = WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_HIDE_INPLACE | CBRS_SIZE_DYNAMIC;
    NavigationToolbar::s_filled = &toolbar;
    if (!toolbar.Create(pThis, style, 1)) {
        NavigationToolbar::s_filled = nullptr;
        return FALSE;
    }
    toolbar.SetPaneStyle(toolbar.GetPaneStyle() & ~CBRS_GRIPPER);
    toolbar.m_hWndOwner = pThis->m_hWnd;
    toolbar.m_bRouteCommandsViaFrame = FALSE;
    toolbar.m_bPermament = TRUE;
    SetNavigationImages(self);

    // The name of the page stands next to the images.
    ::SetWindowLongPtrW(toolbar.m_hWnd, GWL_STYLE, ::GetWindowLongPtrW(toolbar.m_hWnd, GWL_STYLE) | TBSTYLE_LIST);
    toolbar.RemoveAllButtons();
    toolbar.m_pBtnBack = toolbar.m_pBtnForward = nullptr;
    if (self.m_bHistoryMenuButtons) {
        toolbar.m_pBtnBack = new HistoryButton(pThis, idBack, 0, ResourceText(idBack));
        toolbar.m_pBtnForward = new HistoryButton(pThis, idForward, 1, ResourceText(idForward));
        toolbar.InsertButton(toolbar.m_pBtnBack, -1);
        toolbar.InsertButton(toolbar.m_pBtnForward, -1);
    } else {
        toolbar.InsertButton(new NavigateButton(idBack, 0, ResourceText(idBack)), -1);
        toolbar.InsertButton(new NavigateButton(idForward, 1, ResourceText(idForward)), -1);
    }
    toolbar.InsertButton(new NavigateButton(idHome, 2, ResourceText(idHome)), -1);
    toolbar.InsertSeparator(-1);
    auto* pages = new PageButton(pThis, self.m_menuOther.m_hMenu, ResourceText(idTasksPane));
    pages->m_bText = TRUE;
    pages->m_bImage = FALSE;
    toolbar.InsertButton(pages, -1);
    toolbar.InsertButton(new NavigateButton(idClose, 3, ResourceText(idClose)), -1);
    toolbar.UpdateButtons();
    NavigationToolbar::s_filled = nullptr;
    if (!ShowsNavigationToolbar(pThis)) toolbar.ShowWindow(SW_HIDE);
    return TRUE;
}

// Symbol: ?EnableHistoryMenuButtons@CMFCTasksPane@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableHistoryMenuButtons_CMFCTasksPane__QEAAXH_Z(CMFCTasksPane* pThis, int bEnable)
{
    auto& self = Of(pThis);
    if (self.m_bHistoryMenuButtons == bEnable) return;
    self.m_bHistoryMenuButtons = bEnable;
    if (!self.m_wndToolBar.m_hWnd) return;
    self.m_wndToolBar.DestroyWindow();
    ::UpdateWindow(pThis->m_hWnd);
    impl__CreateNavigationToolbar_CMFCTasksPane__IEAAHXZ(pThis);
}

// Symbol: ?EnableNavigationToolbar@CMFCTasksPane@@QEAAXHIVCSize@@0@Z
extern "C" void MS_ABI impl__EnableNavigationToolbar_CMFCTasksPane__QEAAXHIVCSize__0_Z(
    CMFCTasksPane* pThis, int bEnable, unsigned int uiToolbarBmpRes, long long sizeToolbarImage, long long sizeToolbarButton) {
    auto& self = Of(pThis);
    self.m_bUseNavigationToolbar = bEnable;
    self.m_uiToolbarBmpRes = uiToolbarBmpRes;
    const CPoint image = UnpackPoint(sizeToolbarImage), button = UnpackPoint(sizeToolbarButton);
    self.m_sizeToolbarImage = CSize(image.x, image.y);
    self.m_sizeToolbarButton = CSize(button.x, button.y);
    if (self.m_wndToolBar.m_hWnd) SetNavigationImages(self);
    impl__UpdateCaption_CMFCTasksPane__IEAAXXZ(pThis);
}

// Groups

// Only the last group of a page can stand at the bottom.
int CMFCTasksPane::AddGroup(int pageIndex, const wchar_t* name, BOOL bottom, BOOL special, HICON icon) {
    auto& self = Of(this);
    auto* page = &Required(PageAt(self, pageIndex));
    for (auto* group : Groups(self))
        if (group->m_pPage == page) group->m_bIsBottom = FALSE;
    self.m_lstTaskGroups.AddTail(new Group(page, name, bottom, special, icon));
    Relayout(this, false);
    return static_cast<int>(self.m_lstTaskGroups.GetCount()) - 1;
}
// Symbol: ?AddGroup@CMFCTasksPane@@QEAAHHPEB_WHHPEAUHICON__@@@Z
extern "C" int MS_ABI impl__AddGroup_CMFCTasksPane__QEAAHHPEB_WHHPEAUHICON_____Z(
    CMFCTasksPane* pThis, int nGroup, const wchar_t* lpszName, int bBottomHasGripper, int bSpecial, void* hIcon) {
    return pThis->AddGroup(nGroup, lpszName, bBottomHasGripper, bSpecial, static_cast<HICON>(hIcon));
}

// Symbol: ?RemoveGroup@CMFCTasksPane@@QEAAXH@Z
extern "C" void MS_ABI impl__RemoveGroup_CMFCTasksPane__QEAAXH_Z(CMFCTasksPane* pThis, int nGroup)
{
    auto* group = GroupAt(Of(pThis), nGroup);
    if (!group) return;
    DeleteGroup(pThis, group);
    Relayout(pThis, true);
}

// Symbol: ?RemoveAllGroups@CMFCTasksPane@@QEAAXH@Z
extern "C" void MS_ABI impl__RemoveAllGroups_CMFCTasksPane__QEAAXH_Z(CMFCTasksPane* pThis, int nPage)
{
    const auto* page = PageAt(Of(pThis), nPage);
    if (!page) return;
    DeleteGroups(pThis, page);
    Relayout(pThis, true);
}

// Symbol: ?GetTaskGroup@CMFCTasksPane@@QEBAPEAVCMFCTasksPaneTaskGroup@@H@Z
extern "C" void* MS_ABI impl__GetTaskGroup_CMFCTasksPane__QEBAPEAVCMFCTasksPaneTaskGroup__H_Z(
    const CMFCTasksPane* pThis, int nGroup)
{
    return GroupAt(Of(pThis), nGroup);
}

// Symbol: ?GetGroupLocation@CMFCTasksPane@@QEBAHPEAVCMFCTasksPaneTaskGroup@@AEAH@Z
extern "C" int MS_ABI impl__GetGroupLocation_CMFCTasksPane__QEBAHPEAVCMFCTasksPaneTaskGroup__AEAH_Z(
    const CMFCTasksPane* pThis, void* pGroup, int* pnGroup)
{
    const auto groups = Groups(Of(pThis));
    const auto group = std::find(groups.begin(), groups.end(), pGroup);
    if (group == groups.end()) return FALSE;
    *pnGroup = static_cast<int>(group - groups.begin());
    return TRUE;
}

BOOL CMFCTasksPane::SetGroupName(int nGroup, const wchar_t* name) {
    auto* group = GroupAt(Of(this), nGroup);
    if (!group) return FALSE;
    const bool hadCaption = !group->m_strName.IsEmpty();
    group->m_strName = name ? name : L"";
    if (hadCaption != !group->m_strName.IsEmpty()) Relayout(this, true);
    else Redraw(this, group->m_rect);
    return TRUE;
}

// Symbol: ?SetGroupTextColor@CMFCTasksPane@@QEAAHHKK@Z
extern "C" int MS_ABI impl__SetGroupTextColor_CMFCTasksPane__QEAAHHKK_Z(
    CMFCTasksPane* pThis, int nGroup, unsigned long color, unsigned long colorHot)
{
    auto* group = GroupAt(Of(pThis), nGroup);
    if (!group) return FALSE;
    group->m_clrText = color;
    group->m_clrTextHot = colorHot;
    Redraw(pThis, group->m_rect);
    return TRUE;
}

// Symbol: ?CollapseGroup@CMFCTasksPane@@QEAAHPEAVCMFCTasksPaneTaskGroup@@H@Z
extern "C" int MS_ABI impl__CollapseGroup_CMFCTasksPane__QEAAHPEAVCMFCTasksPaneTaskGroup__H_Z(
    CMFCTasksPane* pThis, void* pGroup, int bCollapse)
{
    return Collapse(pThis, static_cast<Group*>(pGroup), bCollapse);
}

// Symbol: ?CollapseAllGroups@CMFCTasksPane@@QEAAXH@Z
extern "C" void MS_ABI impl__CollapseAllGroups_CMFCTasksPane__QEAAXH_Z(CMFCTasksPane* pThis, int bCollapse)
{
    for (auto* group : Groups(Of(pThis))) group->m_bIsCollapsed = bCollapse;
    Relayout(pThis, true);
}

// Symbol: ?CollapseAllGroups@CMFCTasksPane@@QEAAXHH@Z
extern "C" void MS_ABI impl__CollapseAllGroups_CMFCTasksPane__QEAAXHH_Z(CMFCTasksPane* pThis, int nPage, int bCollapse)
{
    const auto& self = Of(pThis);
    const auto* page = PageAt(self, nPage);
    if (!page) return;
    for (auto* group : Groups(self))
        if (group->m_pPage == page) group->m_bIsCollapsed = bCollapse;
    Relayout(pThis, true);
}

// Symbol: ?GetTasksGroupBorders@CMFCTasksPane@@MEBA?AVCSize@@XZ
extern "C" SIZE* MS_ABI impl__GetTasksGroupBorders_CMFCTasksPane__MEBA_AVCSize__XZ(const CMFCTasksPane* pThis, SIZE* pRet)
{
    *pRet = SIZE{1, 1};
    return pRet;
}

// Tasks

int CMFCTasksPane::AddTask(int nGroup, const wchar_t* label, int icon, UINT command, unsigned __int64 data) {
    auto* group = GroupAt(Of(this), nGroup);
    if (!group) return -1;
    group->m_lstTasks.AddTail(new Task(group, label, icon, command, data));
    Relayout(this, false);
    return static_cast<int>(group->m_lstTasks.GetCount()) - 1;
}

// Symbol: ?AddWindow@CMFCTasksPane@@QEAAHHPEAUHWND__@@HH_K@Z
extern "C" int MS_ABI impl__AddWindow_CMFCTasksPane__QEAAHHPEAUHWND____HH_K_Z(
    CMFCTasksPane* pThis, int nGroup, HWND hwndTask, int nWindowHeight, int bAutoDestroyWindow,
    unsigned __int64 dwUserData)
{
    auto* group = GroupAt(Of(pThis), nGroup);
    if (!group) return -1;
    auto task = std::make_unique<Task>(group, L"", -1, 0, dwUserData);
    task->m_hwndTask = hwndTask;
    task->m_nWindowHeight = nWindowHeight;
    task->m_bAutoDestroyWindow = bAutoDestroyWindow;
    group->m_lstTasks.AddTail(task.release());
    Relayout(pThis, false);
    return static_cast<int>(group->m_lstTasks.GetCount()) - 1;
}

// A second call refreshes the list where it is.
// Symbol: ?AddMRUFilesList@CMFCTasksPane@@QEAAHHH@Z
extern "C" int MS_ABI impl__AddMRUFilesList_CMFCTasksPane__QEAAHHH_Z(CMFCTasksPane* pThis, int nGroup, int nMaxFiles) {
    auto& self = Of(pThis);
    auto* group = GroupAt(self, nGroup);
    if (!group) return -1;
    auto& tasks = group->m_lstTasks;
    const auto all = Tasks(*group);
    int place = static_cast<int>(all.size());
    for (int i = place - 1; i >= 0; --i) {
        if (all[i]->m_uiCommandID < idRecentFileFirst || all[i]->m_uiCommandID > idRecentFileLast) continue;
        tasks.RemoveAt(tasks.FindIndex(i));
        DeleteTask(self, all[i]);
        place = i;
    }
    auto* app = AfxGetApp();
    if (auto* files = app ? app->m_pRecentFileList : nullptr) {
        for (int i = 0; i < nMaxFiles && i < files->m_nSize; ++i) {
            CString name;
            if (!pThis->GetMRUFileName(files, i, name)) continue;
            auto* task = new Task(group, name, -1, idRecentFileFirst + i, 0);
            if (place < tasks.GetCount()) tasks.InsertBefore(tasks.FindIndex(place), task);
            else tasks.AddTail(task);
            ++place;
        }
        Relayout(pThis, false);
    }
    return static_cast<int>(tasks.GetCount()) - 1;
}

// Symbol: ?GetMRUFileName@CMFCTasksPane@@MEAAHPEAVCRecentFileList@@HAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__GetMRUFileName_CMFCTasksPane__MEAAHPEAVCRecentFileList__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CMFCTasksPane* pThis, CRecentFileList* pRecentFileList, int nIndex, CString& strName)
{
    const auto& files = Required(pRecentFileList);
    if (nIndex < 0 || nIndex >= files.m_nSize) impl__AfxThrowInvalidArgException__YAXXZ();
    const CString& path = files.m_arrNames[nIndex];
    wchar_t title[MAX_PATH]{};
    if (path.IsEmpty() || ::GetFileTitleW(path, title, _countof(title))) return FALSE;
    strName = title;
    return TRUE;
}

// Symbol: ?RemoveTask@CMFCTasksPane@@QEAAHHHH@Z
extern "C" int MS_ABI impl__RemoveTask_CMFCTasksPane__QEAAHHHH_Z(CMFCTasksPane* pThis, int nGroup, int nTask, int bRedraw)
{
    auto& self = Of(pThis);
    auto* task = TaskAt(self, nGroup, nTask);
    if (!task) return FALSE;
    auto& tasks = GroupAt(self, nGroup)->m_lstTasks;
    tasks.RemoveAt(tasks.FindIndex(nTask));
    DeleteTask(self, task);
    Relayout(pThis, bRedraw != FALSE);
    return TRUE;
}

void CMFCTasksPane::RemoveAllTasks(int nGroup) {
    auto& self = Of(this);
    auto* group = GroupAt(self, nGroup);
    if (!group) return;
    while (!group->m_lstTasks.IsEmpty()) DeleteTask(self, static_cast<Task*>(group->m_lstTasks.RemoveHead()));
    Relayout(this, true);
}
// Symbol: ?RemoveAllTasks@CMFCTasksPane@@QEAAXH@Z
extern "C" void MS_ABI impl__RemoveAllTasks_CMFCTasksPane__QEAAXH_Z(CMFCTasksPane* pThis, int nGroup) {
    pThis->RemoveAllTasks(nGroup);
}

// Symbol: ?GetTask@CMFCTasksPane@@QEBAPEAVCMFCTasksPaneTask@@HH@Z
extern "C" void* MS_ABI impl__GetTask_CMFCTasksPane__QEBAPEAVCMFCTasksPaneTask__HH_Z(
    const CMFCTasksPane* pThis, int nGroup, int nTask)
{
    return TaskAt(Of(pThis), nGroup, nTask);
}

// Symbol: ?GetTaskLocation@CMFCTasksPane@@QEBAHIAEAH0@Z
extern "C" int MS_ABI impl__GetTaskLocation_CMFCTasksPane__QEBAHIAEAH0_Z(
    const CMFCTasksPane* pThis, unsigned int uiCommandID, int* pnGroup, int* pnTask)
{
    return LocateTask(pThis, [&](const Task& task) { return task.m_uiCommandID == uiCommandID; }, pnGroup, pnTask);
}

// Symbol: ?GetTaskLocation@CMFCTasksPane@@QEBAHPEAUHWND__@@AEAH1@Z
extern "C" int MS_ABI impl__GetTaskLocation_CMFCTasksPane__QEBAHPEAUHWND____AEAH1_Z(
    const CMFCTasksPane* pThis, HWND hwndTask, int* pnGroup, int* pnTask)
{
    return LocateTask(pThis, [&](const Task& task) { return task.m_hwndTask == hwndTask; }, pnGroup, pnTask);
}

// Symbol: ?GetTaskLocation@CMFCTasksPane@@QEBAHPEAVCMFCTasksPaneTask@@AEAH1@Z
extern "C" int MS_ABI impl__GetTaskLocation_CMFCTasksPane__QEBAHPEAVCMFCTasksPaneTask__AEAH1_Z(
    const CMFCTasksPane* pThis, void* pTask, int* pnGroup, int* pnTask)
{
    return LocateTask(pThis, [&](const Task& task) { return &task == pTask; }, pnGroup, pnTask);
}

// The text changes at once, the height of a wrapped task with the next layout.
// Symbol: ?SetTaskName@CMFCTasksPane@@QEAAHHHPEB_W@Z
extern "C" int MS_ABI impl__SetTaskName_CMFCTasksPane__QEAAHHHPEB_W_Z(
    CMFCTasksPane* pThis, int nGroup, int nTask, const wchar_t* lpszTaskName)
{
    auto* task = TaskAt(Of(pThis), nGroup, nTask);
    if (!task) return FALSE;
    task->m_strName = lpszTaskName ? lpszTaskName : L"";
    if (pThis->m_hWnd) ::InvalidateRect(pThis->m_hWnd, task->m_rect, TRUE);
    return TRUE;
}

// Symbol: ?SetTaskTextColor@CMFCTasksPane@@QEAAHHHKK@Z
extern "C" int MS_ABI impl__SetTaskTextColor_CMFCTasksPane__QEAAHHHKK_Z(
    CMFCTasksPane* pThis, int nGroup, int nTask, unsigned long color, unsigned long colorHot)
{
    auto* task = TaskAt(Of(pThis), nGroup, nTask);
    if (!task) return FALSE;
    task->m_clrText = color;
    task->m_clrTextHot = colorHot;
    if (pThis->m_hWnd) ::InvalidateRect(pThis->m_hWnd, task->m_rect, TRUE);
    return TRUE;
}

// Symbol: ?SetWindowHeight@CMFCTasksPane@@QEAAHHPEAUHWND__@@H@Z
extern "C" int MS_ABI impl__SetWindowHeight_CMFCTasksPane__QEAAHHPEAUHWND____H_Z(
    CMFCTasksPane* pThis, int nGroup, HWND hwndTask, int nWndHeight)
{
    auto* group = GroupAt(Of(pThis), nGroup);
    if (!group) return -1;
    for (auto* task : Tasks(*group)) {
        if (task->m_hwndTask != hwndTask) continue;
        task->m_nWindowHeight = nWndHeight;
        Relayout(pThis, true);
        return TRUE;
    }
    return FALSE;
}

// Symbol: ?SetWindowHeight@CMFCTasksPane@@QEAAHPEAUHWND__@@H@Z
extern "C" int MS_ABI impl__SetWindowHeight_CMFCTasksPane__QEAAHPEAUHWND____H_Z(
    CMFCTasksPane* pThis, HWND hwndTask, int nWndHeight)
{
    Required(hwndTask);
    int group, task;
    return impl__GetTaskLocation_CMFCTasksPane__QEBAHPEAUHWND____AEAH1_Z(pThis, hwndTask, &group, &task) &&
           impl__SetWindowHeight_CMFCTasksPane__QEAAHHPEAUHWND____H_Z(pThis, group, hwndTask, nWndHeight);
}

// Symbol: ?ShowTask@CMFCTasksPane@@QEAAHHHHH@Z
extern "C" int MS_ABI impl__ShowTask_CMFCTasksPane__QEAAHHHHH_Z(
    CMFCTasksPane* pThis, int nGroup, int nTask, int bShow, int bRedraw)
{
    auto* task = TaskAt(Of(pThis), nGroup, nTask);
    if (!task) return FALSE;
    if (task->m_bVisible != bShow) {
        task->m_bVisible = bShow;
        Relayout(pThis, bRedraw != FALSE);
    }
    return TRUE;
}

// Symbol: ?ShowTaskByCmdId@CMFCTasksPane@@QEAAHIHH@Z
extern "C" int MS_ABI impl__ShowTaskByCmdId_CMFCTasksPane__QEAAHIHH_Z(
    CMFCTasksPane* pThis, unsigned int uiCommandID, int bShow, int bRedraw)
{
    int group, task;
    return impl__GetTaskLocation_CMFCTasksPane__QEBAHIAEAH0_Z(pThis, uiCommandID, &group, &task) &&
           impl__ShowTask_CMFCTasksPane__QEAAHHHHH_Z(pThis, group, task, bShow, bRedraw);
}

// Symbol: ?SetIconsList@CMFCTasksPane@@QEAAHIHK@Z
extern "C" int MS_ABI impl__SetIconsList_CMFCTasksPane__QEAAHIHK_Z(
    CMFCTasksPane* pThis, unsigned int uiImageListResID, int cx, unsigned long clrTransparent)
{
    const auto name = MAKEINTRESOURCEW(uiImageListResID);
    auto module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_BITMAP);
    auto strip = static_cast<HBITMAP>(::LoadImageW(module, name, IMAGE_BITMAP, 0, 0, LR_DEFAULTSIZE));
    BITMAP bitmap{};
    if (!strip || !::GetObjectW(strip, sizeof(bitmap), &bitmap)) return FALSE;
    UINT depth = ILC_COLOR32;
    if (bitmap.bmBitsPixel <= 4) depth = ILC_COLOR4;
    else if (bitmap.bmBitsPixel <= 8) depth = ILC_COLOR8;
    else if (bitmap.bmBitsPixel <= 16) depth = ILC_COLOR16;
    else if (bitmap.bmBitsPixel <= 24) depth = ILC_COLOR24;
    CImageList images;
    images.Create(cx, bitmap.bmHeight, depth | ILC_MASK, 0, 0);
    if (images.m_hImageList) ::ImageList_AddMasked(images.m_hImageList, strip, clrTransparent);
    ::DeleteObject(strip);
    impl__SetIconsList_CMFCTasksPane__QEAAXPEAU_IMAGELIST___Z(pThis, images.m_hImageList);
    return TRUE;
}

// The pane keeps a copy.
// Symbol: ?SetIconsList@CMFCTasksPane@@QEAAXPEAU_IMAGELIST@@@Z
extern "C" void MS_ABI impl__SetIconsList_CMFCTasksPane__QEAAXPEAU_IMAGELIST___Z(
    CMFCTasksPane* pThis, HIMAGELIST hIcons)
{
    auto& self = Of(pThis);
    self.m_lstIcons.DeleteImageList();
    self.m_sizeIcon = CSize(0, 0);
    if (hIcons) {
        if (auto copy = ::ImageList_Duplicate(hIcons)) self.m_lstIcons.Attach(copy);
        int width = 0, height = 0;
        if (::ImageList_GetIconSize(hIcons, &width, &height)) self.m_sizeIcon = CSize(width, height);
    }
    Relayout(pThis, true);
}

// Layout

// Symbol: ?RecalcLayout@CMFCTasksPane@@QEAAXH@Z
extern "C" void MS_ABI impl__RecalcLayout_CMFCTasksPane__QEAAXH_Z(CMFCTasksPane* pThis, int bRedraw)
{
    if (pThis->m_hWnd) Relayout(pThis, bRedraw != FALSE);
}

// Symbol: ?Update@CMFCTasksPane@@UEAAXXZ
extern "C" void MS_ABI impl__Update_CMFCTasksPane__UEAAXXZ(CMFCTasksPane* pThis)
{
    impl__UpdateCaption_CMFCTasksPane__IEAAXXZ(pThis);
    impl__RecalcLayout_CMFCTasksPane__QEAAXH_Z(pThis, TRUE);
}

// Symbol: ?ReposTasks@CMFCTasksPane@@MEAAHH@Z
extern "C" int MS_ABI impl__ReposTasks_CMFCTasksPane__MEAAHH_Z(CMFCTasksPane* pThis, int bCalcHeightOnly)
{
    const auto& self = Of(pThis);
    if (!pThis->m_hWnd || self.m_lstTaskGroups.IsEmpty() || self.m_rectTasks.IsRectEmpty()) return 0;
    return PageLayout(*pThis, bCalcHeightOnly != FALSE).Run();
}

// The scroll position counts rows. Total and page are the last ones of the
// contents and of the view.
// Symbol: ?SetScrollSizes@CMFCTasksPane@@IEAAXXZ
extern "C" void MS_ABI impl__SetScrollSizes_CMFCTasksPane__IEAAXXZ(CMFCTasksPane* pThis)
{
    auto& self = Of(pThis);
    if (!pThis->m_hWnd) return;
    CRect client;
    ::GetClientRect(pThis->m_hWnd, client);
    int total = 0, page = 0;
    if (const int row = self.m_nRowHeight; row > 0) {
        const int height = pThis->ReposTasks(TRUE);
        if (height > client.bottom) {
            const int button = self.m_bUseScrollButtons ? self.m_iScrollBtnHeight + 1 : 0;
            page = (client.bottom - button) / row - 1;
            total = height / self.m_nRowHeight - 1;
        }
    }
    self.m_nVertScrollTotal = total;
    self.m_nVertScrollPage = page;
    self.m_nVertScrollOffset = total ? (std::min)((std::max)(self.m_nVertScrollOffset, 0), total - page + 1) : 0;

    if (self.m_bUseScrollButtons || !self.m_wndScrollVert.m_hWnd) return;
    SCROLLINFO info{sizeof(info), SIF_ALL};
    info.nMax = total;
    info.nPage = static_cast<UINT>((std::max)(page, 0));
    info.nPos = self.m_nVertScrollOffset;
    if (total) ::EnableWindow(self.m_wndScrollVert.m_hWnd, TRUE);
    ::SetScrollInfo(self.m_wndScrollVert.m_hWnd, SB_CTL, &info, TRUE);
}

// Divides the client area between the toolbar, the scroll controls and the tasks.
// Symbol: ?AdjustScroll@CMFCTasksPane@@IEAAXXZ
extern "C" void MS_ABI impl__AdjustScroll_CMFCTasksPane__IEAAXXZ(CMFCTasksPane* pThis)
{
    const HWND window = pThis->m_hWnd;
    if (!window) return;
    auto& self = Of(pThis);
    const CRect controls[]{self.m_rectToolbar, self.m_rectScrollUp, self.m_rectScrollDn};
    CRect client;
    ::GetClientRect(window, client);

    auto& toolbar = self.m_wndToolBar;
    self.m_rectToolbar.SetRectEmpty();
    if (toolbar.m_hWnd && ShowsNavigationToolbar(pThis)) {
        const int height = (std::max)(toolbar.CalcFixedLayout(FALSE, TRUE).cy, toolbar.GetButtonSize().cy + toolbarBorders);
        self.m_rectToolbar.SetRect(client.left, client.top, client.right, client.top + height);
        toolbar.SetWindowPos(nullptr, client.left, client.top, client.right - client.left, height,
                             SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW, nullptr);
        toolbar.AdjustLocations();
        client.top = self.m_rectToolbar.bottom;
    } else if (toolbar.m_hWnd) {
        toolbar.ShowWindow(SW_HIDE);
    }

    self.m_rectTasks = client;
    impl__SetScrollSizes_CMFCTasksPane__IEAAXXZ(pThis);
    self.m_rectScrollUp.SetRectEmpty();
    self.m_rectScrollDn.SetRectEmpty();
    const HWND bar = self.m_wndScrollVert.m_hWnd;
    const auto hideBar = [&] { ::SetWindowPos(bar, nullptr, 0, 0, 0, 0, SWP_NOZORDER | SWP_NOACTIVATE | SWP_HIDEWINDOW); };
    if (self.m_bUseScrollButtons) {
        if (self.m_nVertScrollOffset > 0) {
            self.m_rectScrollUp.SetRect(client.left, client.top + 1, client.right, client.top + 1 + self.m_iScrollBtnHeight);
            self.m_rectTasks.top = self.m_rectScrollUp.bottom;
        }
        if (self.m_nVertScrollTotal > 0 && self.m_nVertScrollOffset <= self.m_nVertScrollTotal - self.m_nVertScrollPage) {
            self.m_rectScrollDn.SetRect(client.left, client.bottom - self.m_iScrollBtnHeight, client.right, client.bottom);
            self.m_rectTasks.bottom = self.m_rectScrollDn.top - 1;
        }
        if (bar) {
            hideBar();
            ::EnableWindow(bar, FALSE);
        }
    } else if (bar && self.m_nVertScrollTotal > 0) {
        const int width = ::GetSystemMetrics(SM_CXVSCROLL);
        self.m_rectTasks.right -= width;
        ::SetWindowPos(bar, nullptr, client.right - width, client.top, width, client.bottom - client.top,
                       SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    } else if (bar) {
        hideBar();
    }

    const CRect* const now[]{&self.m_rectToolbar, &self.m_rectScrollUp, &self.m_rectScrollDn};
    for (int i = 0; i < 3; ++i) {
        if (::EqualRect(controls[i], *now[i])) continue;
        Redraw(pThis);
        break;
    }
}

// Symbol: ?CreateFonts@CMFCTasksPane@@IEAAXXZ
extern "C" void MS_ABI impl__CreateFonts_CMFCTasksPane__IEAAXXZ(CMFCTasksPane* pThis)
{
    auto& self = Of(pThis);
    LOGFONTW base{};
    ::GetObjectW(PaneFont(self), sizeof(base), &base);
    const auto create = [&](CFont& font, LONG weight, BYTE underline) {
        LOGFONTW description = base;
        description.lfWeight = weight;
        description.lfUnderline = underline;
        font.DeleteObject();
        font.Attach(::CreateFontIndirectW(&description));
    };
    create(self.m_fontBold, FW_BOLD, FALSE);
    create(self.m_fontBoldUnderline, FW_BOLD, TRUE);
    create(self.m_fontUnderline, FW_NORMAL, TRUE);
}

// Symbol: ?SetFont@CMFCTasksPane@@IEAAPEAUHFONT__@@PEAVCDC@@@Z
extern "C" void* MS_ABI impl__SetFont_CMFCTasksPane__IEAAPEAUHFONT____PEAVCDC___Z(
    CMFCTasksPane* pThis, CDC* pDC)
{
    return ::SelectObject(Required(pDC).m_hDC, PaneFont(Of(pThis)));
}

// Drawing

// Symbol: ?DoPaint@CMFCTasksPane@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DoPaint_CMFCTasksPane__MEAAXPEAVCDC___Z(CMFCTasksPane* pThis, CDC* pDC) {
    CRect client;
    ::GetClientRect(pThis->m_hWnd, client);
    openmfc::detail::cmemdc::S_Cmemdc buffer{};
    impl___0CMemDC__QEAA_AEAVCDC__PEAVCWnd___Z(&buffer, pDC, pThis);
    if (buffer.m_bMemDC) {
        CDC memory;
        memory.Attach(buffer.m_dcMem.m_hDC);
        pThis->OnDrawTasks(&memory, client);
        memory.Detach();
    } else {
        pThis->OnDrawTasks(pDC, client);
    }
    impl___1CMemDC__UEAA_XZ(&buffer);
}

// Symbol: ?OnFillBackground@CMFCTasksPane@@MEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillBackground_CMFCTasksPane__MEAAXPEAVCDC__VCRect___Z(
    CMFCTasksPane* pThis, CDC* pDC, CRect rect)
{
    CMFCVisualManager::GetInstance()->OnFillTasksPaneBackground(pDC, rect);
}

// Symbol: ?OnDrawTasks@CMFCTasksPane@@MEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawTasks_CMFCTasksPane__MEAAXPEAVCDC__VCRect___Z(
    CMFCTasksPane* pThis, CDC* pDC, CRect rect)
{
    auto& self = Of(pThis);
    const HDC dc = Required(pDC).m_hDC;
    auto* manager = CMFCVisualManager::GetInstance();

    // The background scrolls with the tasks.
    CRect background(self.m_rectTasks);
    background.top -= self.m_nVertScrollOffset * self.m_nRowHeight;
    pThis->OnFillBackground(pDC, background);

    const auto& fonts = SharedFonts();
    const int saved = ::SaveDC(dc);
    const auto* page = ActivePage(self);
    for (auto* group : Groups(self)) {
        if (group->m_pPage != page) continue;
        const bool hasBody = !group->m_rectGroup.IsRectEmpty(), hasCaption = !group->m_strName.IsEmpty();
        auto* const drawnGroup = reinterpret_cast<CMFCTasksPaneTaskGroup*>(group);
        if (hasBody) manager->OnFillTasksGroupInterior(pDC, group->m_rectGroup, FALSE);
        ::SelectObject(dc, Handle(fonts.fontBold));
        if (hasCaption) manager->OnDrawTasksGroupCaption(pDC, drawnGroup, self.m_pHotGroupCaption == group, FALSE, self.m_bCanCollapse);
        if (!hasBody) continue;
        const CSize borders = pThis->GetTasksGroupBorders();
        if (borders.cx > 0 || borders.cy > 0)
            manager->OnDrawTasksGroupAreaBorder(pDC, group->m_rectGroup, group->m_bIsSpecial, !hasCaption);
        for (auto* task : Tasks(*group)) {
            if (!task->m_bVisible || task->m_hwndTask) continue;
            const bool hot = self.m_pHotTask == task;
            const int clip = ::SaveDC(dc);
            ::IntersectClipRect(dc, task->m_rect.left, task->m_rect.top, task->m_rect.right, task->m_rect.bottom);
            ::SelectObject(dc, Handle(task->m_bIsBold ? fonts.fontBold : hot ? fonts.fontUnderline : fonts.fontRegular));
            manager->OnDrawTask(pDC, reinterpret_cast<CMFCTasksPaneTask*>(task), &self.m_lstIcons, hot, FALSE);
            ::RestoreDC(dc, clip);
        }
    }
    ::RestoreDC(dc, saved);
    if (!self.m_rectScrollUp.IsRectEmpty())
        manager->OnDrawScrollButtons(pDC, self.m_rectScrollUp, scrollButtonBorder, imageArrowUp, self.m_iScrollMode < 0);
    if (!self.m_rectScrollDn.IsRectEmpty())
        manager->OnDrawScrollButtons(pDC, self.m_rectScrollDn, scrollButtonBorder, imageArrowDown, self.m_iScrollMode > 0);
}

// Symbol: ?OnPaint@CMFCTasksPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCTasksPane__IEAAXXZ(
    CMFCTasksPane* pThis)
{
    CPaintDC dc(pThis);
    pThis->DoPaint(&dc);
}
// Symbol: ?OnEraseBkgnd@CMFCTasksPane@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCTasksPane__IEAAHPEAVCDC___Z(
    CMFCTasksPane* pThis, CDC* /*pDC*/)
{
    return TRUE;
}

// Caption

// Symbol: ?SetCaptionButtons@CMFCTasksPane@@MEAAXXZ
extern "C" void MS_ABI impl__SetCaptionButtons_CMFCTasksPane__MEAAXXZ(CMFCTasksPane* pThis) {
    impl__SetCaptionButtons_CDockablePane__MEAAXXZ(pThis);
    auto* menu = static_cast<S_Cmfccaptionmenubutton*>(impl___0CMFCCaptionMenuButton__QEAA_IH_Z(
        ::operator new(sizeof(S_Cmfccaptionmenubutton)), hitMenu, FALSE));
    menu->m_bOSMenu = FALSE;
    std::shared_ptr<CMFCCaptionButton> menuButton(reinterpret_cast<CMFCCaptionButton*>(menu));
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    auto& buttons = g_paneCoreState_Mfccore[pThis].captionButtons;
    buttons.push_back(std::make_shared<CMFCCaptionButton>(hitBack, TRUE));
    buttons.push_back(std::make_shared<CMFCCaptionButton>(hitForward, TRUE));
    buttons.push_back(std::move(menuButton));
}

// The caption has the navigation buttons when no toolbar shows them.
// Symbol: ?DrawCaption@CMFCTasksPane@@MEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__DrawCaption_CMFCTasksPane__MEAAXPEAVCDC__VCRect___Z(CMFCTasksPane* pThis, CDC* pDC, const RECT* pRectCaption)
{
    const auto& self = Of(pThis);
    const BOOL hidden = self.m_bUseNavigationToolbar || self.m_lstTasksPanes.GetCount() <= 1;
    const auto update = [&](UINT hit, bool enabled) {
        auto* button = static_cast<CMFCCaptionButton*>(impl__FindButtonByHit_CDockablePane__IEBAPEAVCMFCCaptionButton__I_Z(pThis, hit));
        if (!button) return;
        button->m_bHidden = hidden;
        button->m_bEnabled = enabled;
    };
    update(hitBack, self.m_iActivePage > 0);
    update(hitForward, self.m_iActivePage + 1 < self.m_arrHistoryStack.GetSize());
    update(hitMenu, true);
    impl__DrawCaption_CDockablePane__MEAAXPEAVCDC__VCRect___Z(pThis, pDC, pRectCaption);
}

// Symbol: ?OnPressButtons@CMFCTasksPane@@MEAAXI@Z
extern "C" void MS_ABI impl__OnPressButtons_CMFCTasksPane__MEAAXI_Z(
    CMFCTasksPane* pThis, unsigned int nHit)
{
    auto& pressed = Of(pThis).m_bMenuBtnPressed;
    switch (nHit) {
    case hitBack:
        pThis->OnPressBackButton();
        break;
    case hitForward:
        pThis->OnPressForwardButton();
        break;
    case hitMenu:
        pressed = TRUE;
        pThis->OnPressOtherButton(static_cast<CMFCCaptionMenuButton*>(
            impl__FindButtonByHit_CDockablePane__IEBAPEAVCMFCCaptionButton__I_Z(pThis, hitMenu)), pThis);
        pressed = FALSE;
        break;
    }
}

// The menu button stays pressed while its menu is open.
// Symbol: ?OnTrackCaptionButtons@CMFCTasksPane@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnTrackCaptionButtons_CMFCTasksPane__MEAAXVCPoint___Z(
    CMFCTasksPane* pThis, CPoint point)
{
    if (!Of(pThis).m_bMenuBtnPressed) impl__OnTrackCaptionButtons_CDockablePane__MEAAXVCPoint___Z(pThis, point);
}
// Symbol: ?StopCaptionButtonsTracking@CMFCTasksPane@@MEAAXXZ
extern "C" void MS_ABI impl__StopCaptionButtonsTracking_CMFCTasksPane__MEAAXXZ(CMFCTasksPane* pThis)
{
    if (!Of(pThis).m_bMenuBtnPressed) impl__StopCaptionButtonsTracking_CDockablePane__MEAAXXZ(pThis);
}

// Symbol: ?OnNeedTipText@CMFCTasksPane@@IEAAHIPEAUtagNMHDR@@PEA_J@Z
extern "C" int MS_ABI impl__OnNeedTipText_CMFCTasksPane__IEAAHIPEAUtagNMHDR__PEA_J_Z(
    CMFCTasksPane* pThis, unsigned int id, NMHDR* pNMHDR,
    __int64* pResult)
{
    const auto& header = Required(pNMHDR);
    const auto* tooltip = TooltipOf(pThis);
    if (!tooltip || !tooltip->m_hWnd || tooltip->m_hWnd != header.hwndFrom) return FALSE;
    if (header.idFrom < tipBack || header.idFrom > tipOther)
        return impl__OnNeedTipText_CDockablePane__IEAAHIPEAUtagNMHDR__PEA_J_Z(pThis, id, pNMHDR, pResult);
    const CString text = ResourceText(header.idFrom == tipBack ? idBack : header.idFrom == tipForward ? idForward : idOther);
    auto* info = reinterpret_cast<NMTTDISPINFOW*>(pNMHDR);
    ::lstrcpynW(info->szText, text, _countof(info->szText));
    info->lpszText = info->szText;
    if (pResult) *pResult = 0;
    return TRUE;
}

// Symbol: ?CreateDefaultMiniframe@CMFCTasksPane@@UEAAPEAVCPaneFrameWnd@@VCRect@@@Z
extern "C" void* MS_ABI impl__CreateDefaultMiniframe_CMFCTasksPane__UEAAPEAVCPaneFrameWnd__VCRect___Z(
    CMFCTasksPane* pThis, const RECT* pRectInitial)
{
    if (!pThis->m_hWnd) impl__AfxThrowInvalidArgException__YAXXZ();
    auto* const type = pThis->m_pMiniFrameRTC;
    if (type == RUNTIME_CLASS(CPaneFrameWnd) && !(pThis->GetPaneStyle() & CBRS_FLOAT_MULTI))
        pThis->m_pMiniFrameRTC = impl__GetThisClass_CMFCTasksPaneFrameWnd__SAPEAUCRuntimeClass__XZ();
    auto* frame = impl__CreateDefaultMiniframe_CPane__UEAAPEAVCPaneFrameWnd__VCRect___Z(pThis, pRectInitial);
    pThis->m_pMiniFrameRTC = type;
    return frame;
}

// Mouse

// Symbol: ?GroupCaptionHitTest@CMFCTasksPane@@MEBAPEAVCMFCTasksPaneTaskGroup@@VCPoint@@@Z
extern "C" void* MS_ABI impl__GroupCaptionHitTest_CMFCTasksPane__MEBAPEAVCMFCTasksPaneTaskGroup__VCPoint___Z(
    const CMFCTasksPane* pThis, long long packedPoint)
{
    const auto& self = Of(pThis);
    const CPoint point = UnpackPoint(packedPoint);
    if (!self.m_bCanCollapse || !::PtInRect(self.m_rectTasks, point)) return nullptr;
    const auto* page = ActivePage(self);
    for (auto* group : Groups(self))
        if (group->m_pPage == page && ::PtInRect(group->m_rect, point)) return group;
    return nullptr;
}

// Labels, separators and windows are not hit.
// Symbol: ?TaskHitTest@CMFCTasksPane@@IEBAPEAVCMFCTasksPaneTask@@VCPoint@@@Z
extern "C" void* MS_ABI impl__TaskHitTest_CMFCTasksPane__IEBAPEAVCMFCTasksPaneTask__VCPoint___Z(
    const CMFCTasksPane* pThis, long long packedPoint)
{
    const auto& self = Of(pThis);
    const CPoint point = UnpackPoint(packedPoint);
    if (!::PtInRect(self.m_rectTasks, point)) return nullptr;
    const auto* page = ActivePage(self);
    for (auto* group : Groups(self)) {
        if (group->m_pPage != page) continue;
        for (auto* task : Tasks(*group))
            if (task->m_uiCommandID && !task->m_bIsSeparator && !task->m_hwndTask && ::PtInRect(task->m_rect, point)) return task;
    }
    return nullptr;
}

// Symbol: ?OnMouseMove@CMFCTasksPane@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCTasksPane__IEAAXIVCPoint___Z(
    CMFCTasksPane* pThis, unsigned int nFlags, CPoint point)
{
    auto& self = Of(pThis);
    const HWND window = pThis->m_hWnd;
    self.m_iScrollMode = ::PtInRect(self.m_rectScrollUp, point) ? -1 : ::PtInRect(self.m_rectScrollDn, point) ? 1 : 0;
    if (self.m_iScrollMode) {
        ::SetTimer(window, timerScroll, scrollPeriod, nullptr);
        return;
    }

    const Hit hit(pThis, point);
    auto* const hotGroup = self.m_pHotGroupCaption;
    auto* const hotTask = self.m_pHotTask;
    Group* group = hotGroup;
    Task* task = hotTask;
    if (hotGroup) {
        if (hit.group) group = hit.group;
        else if (!hit.task) group = nullptr;
    } else if (hotTask) {
        if (hit.task && hit.task->m_bEnabled) task = hit.task;
        else if (!hit.task && !hit.group) task = nullptr;
    } else if (self.m_pClickedTask || self.m_pClickedGroupCaption) {
        return;   // only the pressed item could light up, and it was left
    } else if (hit.group) {
        group = hit.group;
    } else if (hit.task && hit.task->m_bEnabled) {
        task = hit.task;
    } else {
        pThis->CDockablePane::OnMouseMove(nFlags, point);
        return;
    }
    if (group == hotGroup && task == hotTask) return;

    self.m_pHotGroupCaption = group;
    self.m_pHotTask = task;
    if (group || task) {
        if (::GetCapture() != window) ::SetCapture(window);
    } else if (!self.m_pClickedTask && !self.m_pClickedGroupCaption) {
        ReleaseMouse(window);
    }
    if (task) pThis->ShowCommandMessageString(task->m_uiCommandID);
    for (const auto* changed : {hotGroup, group})
        if (changed) ::InvalidateRect(window, changed->m_rect, TRUE);
    for (const auto* changed : {hotTask, task})
        if (changed) ::InvalidateRect(window, changed->m_rect, TRUE);
    ::UpdateWindow(window);
}

// Symbol: ?OnLButtonDown@CMFCTasksPane@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCTasksPane__IEAAXIVCPoint___Z(
    CMFCTasksPane* pThis, unsigned int nFlags, CPoint point)
{
    auto& self = Of(pThis);
    const Hit hit(pThis, point);
    self.m_pClickedGroupCaption = hit.group;
    self.m_pClickedTask = hit.task;
    if (hit.task) {
        POINT corner{hit.task->m_rect.left, hit.task->m_rect.top};
        ::ClientToScreen(pThis->m_hWnd, &corner);
        ::NotifyWinEvent(EVENT_OBJECT_FOCUS, pThis->m_hWnd, OBJID_CLIENT, MAKELONG(corner.x, corner.y));
    }
    // The caption sends its clicks with a point outside of the client area.
    CRect client;
    ::GetClientRect(pThis->m_hWnd, client);
    if (!::PtInRect(client, point)) pThis->CDockablePane::OnLButtonDown(nFlags, point);
}

// A click needs the item to be pressed, released and still shown as hot.
// Symbol: ?OnLButtonUp@CMFCTasksPane@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCTasksPane__IEAAXIVCPoint___Z(
    CMFCTasksPane* pThis, unsigned int nFlags, CPoint point)
{
    pThis->CDockablePane::OnLButtonUp(nFlags, point);
    auto& self = Of(pThis);
    auto* const group = std::exchange(self.m_pClickedGroupCaption, nullptr);
    auto* const task = std::exchange(self.m_pClickedTask, nullptr);
    ReleaseMouse(pThis->m_hWnd);

    if (group && group == self.m_pHotGroupCaption) {
        if (GroupBelow(pThis, point) != group) {
            Redraw(pThis, group->m_rect);
            return;
        }
        self.m_pHotGroupCaption = nullptr;
        group->m_bIsCollapsed = !group->m_bIsCollapsed;
        if (self.m_bAnimationEnabled) {
            const auto& body = group->m_rectGroup;
            self.m_pAnimatedGroup = group;
            self.m_sizeAnim = CSize(body.right - body.left, body.bottom - body.top);
            impl__m_nLastAnimTime_CMFCTasksPane__1JA = static_cast<std::int32_t>(std::clock());
            ::SetTimer(pThis->m_hWnd, timerAnimation, animationPeriod, nullptr);
        }
        Relayout(pThis, true);
        impl__OnMouseMove_CMFCTasksPane__IEAAXIVCPoint___Z(pThis, nFlags, point);
        return;
    }

    const bool clicked = task && task == self.m_pHotTask && TaskBelow(pThis, point) == task;
    ClearHot(pThis);
    int groupIndex, taskIndex;
    if (clicked && impl__GetTaskLocation_CMFCTasksPane__QEBAHPEAVCMFCTasksPaneTask__AEAH1_Z(pThis, task, &groupIndex, &taskIndex))
        pThis->OnClickTask(groupIndex, taskIndex, task->m_uiCommandID, task->m_dwUserData);
}

// Symbol: ?OnCancelMode@CMFCTasksPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCTasksPane__IEAAXXZ(CMFCTasksPane* pThis)
{
    pThis->CDockablePane::OnCancelMode();
    auto& self = Of(pThis);
    self.m_pClickedTask = nullptr;
    self.m_pClickedGroupCaption = nullptr;
    ReleaseMouse(pThis->m_hWnd);
    ClearHot(pThis);
}

// Symbol: ?OnSetCursor@CMFCTasksPane@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_CMFCTasksPane__IEAAHPEAVCWnd__II_Z(
    CMFCTasksPane* pThis, CWnd* /*pWnd*/, unsigned int /*nHitTest*/,
    unsigned int /*message*/)
{
    const CPoint point = CursorIn(pThis->m_hWnd);
    const auto* task = TaskBelow(pThis, point);
    const bool hand = (task && task->m_bEnabled) || (Of(pThis).m_bCanCollapse && GroupBelow(pThis, point));
    if (!hand) return static_cast<int>(pThis->Default());
    ::SetCursor(::LoadCursorW(nullptr, IDC_HAND));
    return TRUE;
}

// Symbol: ?OnMouseWheel@CMFCTasksPane@@IEAAHIFVCPoint@@@Z
extern "C" int MS_ABI impl__OnMouseWheel_CMFCTasksPane__IEAAHIFVCPoint___Z(
    CMFCTasksPane* pThis, unsigned int /*nFlags*/, short zDelta, CPoint /*point*/)
{
    if (impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA) return TRUE;
    auto& self = Of(pThis);
    if (self.m_nVertScrollTotal > 0)
        for (int delta = std::abs(static_cast<int>(zDelta)); delta > 0; delta -= WHEEL_DELTA)
            impl__OnVScroll_CMFCTasksPane__IEAAXIIPEAVCScrollBar___Z(
                pThis, zDelta > 0 ? SB_LINEUP : SB_LINEDOWN, 0, &self.m_wndScrollVert);
    return static_cast<int>(pThis->Default());
}

// Symbol: ?OnVScroll@CMFCTasksPane@@IEAAXIIPEAVCScrollBar@@@Z
extern "C" void MS_ABI impl__OnVScroll_CMFCTasksPane__IEAAXIIPEAVCScrollBar___Z(
    CMFCTasksPane* pThis, unsigned int nSBCode, unsigned int nPos, CScrollBar* /*pScrollBar*/)
{
    auto& self = Of(pThis);
    int offset = self.m_nVertScrollOffset;
    switch (nSBCode) {
    case SB_LINEUP:     --offset; break;
    case SB_LINEDOWN:   ++offset; break;
    case SB_PAGEUP:     offset -= self.m_nVertScrollPage; break;
    case SB_PAGEDOWN:   offset += self.m_nVertScrollPage; break;
    case SB_TOP:        offset = 0; break;
    case SB_BOTTOM:     offset = self.m_nVertScrollTotal; break;
    case SB_THUMBPOSITION:
    case SB_THUMBTRACK: offset = static_cast<int>(nPos); break;
    default: return;
    }
    offset = (std::max)(0, (std::min)(offset, self.m_nVertScrollTotal - self.m_nVertScrollPage + 1));
    if (offset == self.m_nVertScrollOffset) return;
    self.m_nVertScrollOffset = offset;
    impl__SetScrollPos_CWnd__QEAAHHHH_Z(pThis, SB_VERT, offset, TRUE);
    Relayout(pThis, true);
}

// Symbol: ?OnTimer@CMFCTasksPane@@IEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CMFCTasksPane__IEAAX_K_Z(
    CMFCTasksPane* pThis, unsigned __int64 nIDEvent)
{
    if (nIDEvent == timerAnimation) AnimateGroup(pThis);
    else if (nIDEvent == timerScroll) ScrollByButton(pThis);
    else pThis->CDockablePane::OnTimer(nIDEvent);
}

// Commands

// Symbol: ?OnClickTask@CMFCTasksPane@@UEAAXHHI_K@Z
extern "C" void MS_ABI impl__OnClickTask_CMFCTasksPane__UEAAXHHI_K_Z(
    CMFCTasksPane* pThis, int /*nGroupNumber*/, int /*nTaskNumber*/, unsigned int uiCommandID,
    unsigned __int64 /*dwUserData*/)
{
    if (!uiCommandID) return;
    const HWND owner = pThis->m_hWndOwner ? pThis->m_hWndOwner : ::GetParent(pThis->m_hWnd);
    if (owner) ::PostMessageW(owner, WM_COMMAND, uiCommandID, 0);
}

// Symbol: ?ShowCommandMessageString@CMFCTasksPane@@UEAAXI@Z
extern "C" void MS_ABI impl__ShowCommandMessageString_CMFCTasksPane__UEAAXI_Z(
    CMFCTasksPane* pThis, unsigned int uiCmdId)
{
    const HWND owner = pThis->m_hWndOwner ? pThis->m_hWndOwner : ::GetParent(pThis->m_hWnd);
    if (owner) ::SendMessageW(owner, messageSetString, uiCmdId == UINT(-1) ? idIdleMessage : uiCmdId, 0);
}

// Symbol: ?OnUpdateCmdUI@CMFCTasksPane@@UEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCTasksPane__UEAAXPEAVCFrameWnd__H_Z(CMFCTasksPane* pThis, CFrameWnd* pTarget, int bDisableIfNoHndler)
{
    Required(pTarget);
    const auto groups = Groups(Of(pThis));
    TaskCmdUI state;
    state.m_pOther = pThis;
    state.m_nIndexMax = static_cast<UINT>(groups.size());
    for (state.m_nIndex = 0; state.m_nIndex < state.m_nIndexMax; ++state.m_nIndex) {
        for (const auto* task : Tasks(*groups[state.m_nIndex])) {
            if (!task->m_uiCommandID) continue;
            state.m_nID = task->m_uiCommandID;
            state.DoUpdate(pTarget, bDisableIfNoHndler);
        }
    }
    impl__OnUpdateCmdUI_CDockablePane__UEAAXPEAVCFrameWnd__H_Z(pThis, pTarget, bDisableIfNoHndler);
}

// After the accelerators of the frame the pane handles input like a dialog.
// Symbol: ?PreTranslateMessage@CMFCTasksPane@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCTasksPane__UEAAHPEAUtagMSG___Z(CMFCTasksPane* pThis, MSG* pMsg)
{
    if (impl__PreTranslateMessage_CDockablePane__UEAAHPEAUtagMSG___Z(pThis, pMsg)) return TRUE;
    const UINT message = pMsg->message;
    const bool input = (message >= WM_KEYFIRST && message <= WM_KEYLAST) || (message >= WM_MOUSEFIRST && message <= WM_MOUSELAST);
    return input && ::IsDialogMessageW(pThis->m_hWnd, pMsg);
}

// Enter belongs to the hosted window with the focus.
// Symbol: ?OnOK@CMFCTasksPane@@UEAAXXZ
extern "C" void MS_ABI impl__OnOK_CMFCTasksPane__UEAAXXZ(
    CMFCTasksPane* pThis)
{
    const HWND window = pThis->m_hWnd;
    HWND child = ::GetFocus();
    while (child && child != window && ::GetParent(child) != window) child = ::GetParent(child);
    if (!child || child == window) return;
    const MSG* message = impl__GetCurrentMessage_CWnd__KAPEBUtagMSG__XZ();
    ::SendMessageW(child, WM_COMMAND, message->wParam, message->lParam);
}
// Symbol: ?OnCancel@CMFCTasksPane@@UEAAXXZ
extern "C" void MS_ABI impl__OnCancel_CMFCTasksPane__UEAAXXZ(CMFCTasksPane* pThis)
{
}

// Symbol: ?OnSetAccData@CMFCTasksPane@@UEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CMFCTasksPane__UEAAHJ_Z(
    CMFCTasksPane* pThis, int nAccData)
{
    const auto& self = Of(pThis);
    auto& data = pThis->m_AccData;
    data = CAccessibilityData();
    POINT point{static_cast<short>(LOWORD(nAccData)), static_cast<short>(HIWORD(nAccData))};
    ::ScreenToClient(pThis->m_hWnd, &point);
    const Hit hit(pThis, point);
    if (hit.group) {
        hit.group->SetACCData(pThis, data);
        if (self.m_pClickedGroupCaption == hit.group) data.m_bAccState |= STATE_SYSTEM_SELECTABLE | STATE_SYSTEM_FOCUSED;
    } else if (hit.task) {
        hit.task->SetACCData(pThis, data);
        if (self.m_pClickedTask == hit.task) data.m_bAccState |= STATE_SYSTEM_FOCUSED;
    }
    return TRUE;
}

// Window

// Symbol: ?OnCreate@CMFCTasksPane@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCTasksPane__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMFCTasksPane* pThis, void* lpCreateStruct)
{
    if (pThis->CDockablePane::OnCreate(static_cast<CREATESTRUCTW*>(lpCreateStruct)) == -1) return -1;
    auto& self = Of(pThis);
    if (auto* tooltip = TooltipOf(pThis)) {
        const RECT empty{};
        for (auto tip : {tipBack, tipForward, tipOther})
            impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(tooltip, pThis, LPSTR_TEXTCALLBACKW, &empty, tip);
    }
    CString caption;
    const int length = ::GetWindowTextLengthW(pThis->m_hWnd);
    ::GetWindowTextW(pThis->m_hWnd, caption.GetBuffer(length), length + 1);
    caption.ReleaseBuffer();
    self.m_strCaption = caption;
    // CDockablePane::Create gives the window its title later. Such a title is
    // not the name of the first page.
    const bool docking = pThis->GetPaneStyle() != 0;
    impl__AddPage_CMFCTasksPane__QEAAHPEB_W_Z(pThis, docking || caption.IsEmpty() ? ResourceText(idTasksPane) : caption);
    impl__CreateFonts_CMFCTasksPane__IEAAXXZ(pThis);
    if (!impl__CreateNavigationToolbar_CMFCTasksPane__IEAAHXZ(pThis)) return -1;
    const RECT empty{};
    return self.m_wndScrollVert.Create(WS_CHILD | WS_DISABLED | SBS_VERT, empty, pThis, 1) ? 0 : -1;
}

// The pages survive the window.
// Symbol: ?OnDestroy@CMFCTasksPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCTasksPane__IEAAXXZ(
    CMFCTasksPane* pThis)
{
    for (auto* group : Groups(Of(pThis))) DeleteGroup(pThis, group);
    pThis->CDockablePane::OnDestroy();
}

// Symbol: ?OnSize@CMFCTasksPane@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCTasksPane__IEAAXIHH_Z(
    CMFCTasksPane* pThis, unsigned int nType, int cx, int cy)
{
    impl__OnSize_CBasePane__IEAAXIHH_Z(pThis, nType, cx, cy);
    impl__RecalcLayout_CMFCTasksPane__QEAAXH_Z(pThis, TRUE);
}

// Symbol: ?OnSettingChange@CMFCTasksPane@@IEAAXIPEB_W@Z
extern "C" void MS_ABI impl__OnSettingChange_CMFCTasksPane__IEAAXIPEB_W_Z(
    CMFCTasksPane* pThis, unsigned int uFlags, const wchar_t* lpszSection)
{
    impl__OnSettingChange_CDockablePane__IEAAXIPEB_W_Z(pThis, uFlags, lpszSection);
    impl__CreateFonts_CMFCTasksPane__IEAAXXZ(pThis);
    Relayout(pThis, false);
}

// Symbol: ?OnSetText@CMFCTasksPane@@IEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSetText_CMFCTasksPane__IEAAHPEB_W_Z(
    CMFCTasksPane* pThis, const wchar_t* lpszText)
{
    const auto result = static_cast<int>(pThis->Default());
    Of(pThis).m_strCaption = lpszText ? lpszText : L"";
    return result;
}

// Symbol: ?OnSetFont@CMFCTasksPane@@IEAAXPEAVCFont@@H@Z
extern "C" void MS_ABI impl__OnSetFont_CMFCTasksPane__IEAAXPEAVCFont__H_Z(
    CMFCTasksPane* pThis, CFont* pFont, int /*bRedraw*/)
{
    Of(pThis).m_hFont = pFont ? Handle(*pFont) : nullptr;
    impl__CreateFonts_CMFCTasksPane__IEAAXXZ(pThis);
    Relayout(pThis, false);
}

// Symbol: ?OnGetFont@CMFCTasksPane@@IEAAPEAUHFONT__@@XZ
extern "C" HFONT MS_ABI impl__OnGetFont_CMFCTasksPane__IEAAPEAUHFONT____XZ(
    CMFCTasksPane* pThis)
{
    return PaneFont(Of(pThis));
}

// Symbol: ?GetScrollBarCtrl@CMFCTasksPane@@UEBAPEAVCScrollBar@@H@Z
extern "C" void* MS_ABI impl__GetScrollBarCtrl_CMFCTasksPane__UEBAPEAVCScrollBar__H_Z(const CMFCTasksPane* pThis, int nBar)
{
    auto& bar = const_cast<CScrollBar&>(Of(pThis).m_wndScrollVert);
    return nBar == SB_HORZ || !bar.m_hWnd ? nullptr : &bar;
}

// State

// Symbol: ?Serialize@CMFCTasksPane@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMFCTasksPane__UEAAXAEAVCArchive___Z(
    CMFCTasksPane* pThis, CArchive* pAr)
{
    auto& self = Of(pThis);
    auto& archive = *pAr;
    if (!pThis->m_hWnd) impl__AfxThrowInvalidArgException__YAXXZ();
    pThis->CDockablePane::Serialize(archive);
    CStringList names;
    if (archive.IsStoring()) {
        for (const auto* page : Pages(self)) names.AddTail(page->m_strName);
        archive << ActivePageIndex(self);
        names.Serialize(archive);
        archive << self.m_strCaption;
        return;
    }
    int active = 0;
    CString caption;
    archive >> active;
    names.Serialize(archive);
    archive >> caption;
    // The names belong to a pane with the same pages.
    if (names.GetCount() == self.m_lstTasksPanes.GetCount())
        for (auto* page : Pages(self)) page->m_strName = names.RemoveHead();
    self.m_strCaption = caption;
    if (PageAt(self, active)) impl__SetActivePage_CMFCTasksPane__QEAAXH_Z(pThis, active);
    impl__RebuildMenu_CMFCTasksPane__IEAAXXZ(pThis);
    impl__AdjustScroll_CMFCTasksPane__IEAAXXZ(pThis);
    impl__UpdateCaption_CMFCTasksPane__IEAAXXZ(pThis);
}

// Symbol: ?LoadState@CMFCTasksPane@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__LoadState_CMFCTasksPane__UEAAHPEB_WHI_Z(CMFCTasksPane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID)
{
    PaneStore store(pThis, lpszProfileName, nIndex, uiID, true);
    BYTE* bytes = nullptr;
    UINT count = 0;
    if (!store->Open(store.Path()) || !store->Read(stateValue, &bytes, &count)) return FALSE;
    const std::unique_ptr<BYTE[]> owner(bytes);
    try {
        CMemFile file(bytes, count);
        CArchive archive(&file, CArchive::load);
        pThis->Serialize(archive);
    } catch (CException* error) {
        error->Delete();   // damaged data does not keep the base class from its state
    }
    return impl__LoadState_CPane__UEAAHPEB_WHI_Z(pThis, lpszProfileName, nIndex, uiID);
}

// Symbol: ?SaveState@CMFCTasksPane@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__SaveState_CMFCTasksPane__UEAAHPEB_WHI_Z(
    CMFCTasksPane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID)
{
    if (!pThis->m_hWnd) impl__AfxThrowInvalidArgException__YAXXZ();
    try {
        CMemFile file;
        {
            CArchive archive(&file, CArchive::store);
            pThis->Serialize(archive);
        }
        const auto count = static_cast<UINT>(file.GetLength());
        const std::unique_ptr<BYTE, decltype(&std::free)> bytes(file.Detach(), &std::free);
        PaneStore store(pThis, lpszProfileName, nIndex, uiID, false);
        if (!store->CreateKey(store.Path()) || !store->Write(stateValue, bytes.get(), count)) return FALSE;
    } catch (CException* error) {
        error->Delete();
        return FALSE;
    }
    return impl__SaveState_CPane__UEAAHPEB_WHI_Z(pThis, lpszProfileName, nIndex, uiID);
}
