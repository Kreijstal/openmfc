#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxmfc.h"
#include "detail/RetailControlVftables.h"
#include <new>
#include <shlobj.h>

extern "C" void OpenMFC_CMFCHeaderCtrl_ConstructRetailMembers(void*);
extern "C" void OpenMFC_CMFCHeaderCtrl_DestructRetailMembers(void*);
extern "C" void* impl___0CMFCEditBrowseCtrl__QEAA_XZ(void*);
extern "C" void impl___1CMFCEditBrowseCtrl__UEAA_XZ(void*);
extern "C" void impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" CShellManager* impl__afxShellManager__3PEAVCShellManager__EA;

// afxwin2.inl: header-inline constructors; the DLL must also supply retail slots
// when it constructs one of these controls itself.
CCheckListBox::CCheckListBox() : m_cyText(0), m_nStyle(0) {
    InstallControlVft(this, g_retailVft_CCheckListBox);
    m_bEnableActiveAccessibility = true;
}
CDragListBox::CDragListBox() : m_nLast(-1) { InstallControlVft(this, g_retailVft_CDragListBox); }
CSplitButton::CSplitButton() : m_pMenu(nullptr), m_nMenuId(UINT(-1)), m_nSubMenuId(UINT(-1)) {
    InstallControlVft(this, g_retailVft_CSplitButton);
}

// Retail ctor/dtor RVAs 0x6e200 / 0x6e2e0.
CMFCHeaderCtrl::CMFCHeaderCtrl() {
    InstallControlVft(this, g_retailVft_CMFCHeaderCtrl);
    OpenMFC_CMFCHeaderCtrl_ConstructRetailMembers(this);
}
CMFCHeaderCtrl::~CMFCHeaderCtrl() {
    InstallControlVft(this, g_retailVft_CMFCHeaderCtrl);
    OpenMFC_CMFCHeaderCtrl_DestructRetailMembers(this);
}

// afxdesktopalertwnd.h inline CMFCDesktopAlertWndButton constructor.
CMFCDesktopAlertWndButton::CMFCDesktopAlertWndButton() : m_bIsCaptionButton(FALSE), m_bIsCloseButton(FALSE) {
    InstallControlVft(this, g_retailVft_CMFCDesktopAlertWndButton);
}
CMFCDesktopAlertWndButton::~CMFCDesktopAlertWndButton() {}
extern "C" void openmfcDestroy_CMFCDesktopAlertWndButton(void* p) {
    static_cast<CMFCDesktopAlertWndButton*>(p)->CMFCDesktopAlertWndButton::~CMFCDesktopAlertWndButton();
}

// Retail 0x3c900: the fade counters and pixel pointers are deliberately left
// untouched; StartAnimation initializes them before use.
CMFCDesktopAlertWnd::CMFCDesktopAlertWnd() {
    InstallControlVft(this, g_retailVft_CMFCDesktopAlertWnd);
    m_pWndOwner = nullptr;
    m_ptLastPos = m_ptStartMove = CPoint(-1, -1);
    m_bMoving = m_bIsActive = FALSE;
    m_bHasCloseButton = m_bSmallCaption = TRUE;
    m_uiDlgResID = 0;
    m_nAutoCloseTime = 3000;
    m_nBtnMarginVert = m_nBtnMarginHorz = 2;
    m_nTransparency = 255;
    m_hMenu = nullptr;
    m_pWndDlg = nullptr;
    m_AnimationType = 0;
    m_AnimationSpeed = 30;
    m_nAnimationAlpha = 0;
    m_bAnimationIsDone = m_bIsAnimRight = m_bIsAnimDown = m_bFadeOutAnimation = FALSE;
    m_AnimSize = m_FinalSize = CSize(0, 0);
}
// Retail 0x3caa0: bitmap members then button members, then CWnd.
CMFCDesktopAlertWnd::~CMFCDesktopAlertWnd() {
    InstallControlVft(this, g_retailVft_CMFCDesktopAlertWnd);
    // The automatic member destructors run in retail order: bitmaps, then buttons.
}

// Retail 0x12c9c0 / 0x12ca60.
CShellManager::CShellManager() {
    InstallControlVft(this, g_retailVft_CShellManager);
    if (impl__afxShellManager__3PEAVCShellManager__EA) impl__AfxThrowInvalidArgException__YAXXZ();
    impl__afxShellManager__3PEAVCShellManager__EA = this;
    m_lpszInitialPath = nullptr;
    if (FAILED(::SHGetMalloc(&m_pMalloc))) impl__AfxThrowInvalidArgException__YAXXZ();
}
CShellManager::~CShellManager() {
    InstallControlVft(this, g_retailVft_CShellManager);
    impl__afxShellManager__3PEAVCShellManager__EA = nullptr;
    if (m_pMalloc) { m_pMalloc->Release(); m_pMalloc = nullptr; }
}

// Retail 0x1c4b90 / 0x1c4c20: the browse-edit base constructs first.
CVSListBoxEditCtrl::CVSListBoxEditCtrl() {
    InstallControlVft(this, g_retailVft_CVSListBoxEditCtrl);
    m_bLocked = FALSE;
    m_pParentList = nullptr;
}
CVSListBoxEditCtrl::~CVSListBoxEditCtrl() {
    InstallControlVft(this, g_retailVft_CVSListBoxEditCtrl);

}

// Retail 0x1c6490 / 0x1c6540.
CVSListBox::CVSListBox() : m_pWndList(nullptr), m_ptClick(-1, -1) {
    InstallControlVft(this, g_retailVft_CVSListBox);
}
CVSListBox::~CVSListBox() {
    InstallControlVft(this, g_retailVft_CVSListBox);
    if (m_pWndList) {
        using Delete = void* (*)(void*, unsigned);
        reinterpret_cast<Delete>((*reinterpret_cast<void***>(m_pWndList))[1])(m_pWndList, 1);
    }
}

extern "C" void openmfcDestroy_CCheckListBox(void* p) { static_cast<CCheckListBox*>(p)->CCheckListBox::~CCheckListBox(); }

IMPLEMENT_DYNAMIC(CMFCEditBrowseCtrl, CEdit)
// Retail browse-edit ctor 0x5f270; m_ulBrowseFolderFlags is initialized by EnableFolderBrowseButton.
CMFCEditBrowseCtrl::CMFCEditBrowseCtrl() {
    InstallControlVft(this, g_retailVft_CMFCEditBrowseCtrl);
    m_nBrowseButtonWidth = 20;
    m_bIsButtonPressed = m_bIsButtonHighlighted = m_bIsButtonCaptured = FALSE;
    m_bDefaultImage = TRUE;
    m_rectBtn.SetRectEmpty();
    m_sizeImage = CSize(0, 0);
    m_dwFileDialogFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT;
    m_Mode = 0;
}
CMFCEditBrowseCtrl::~CMFCEditBrowseCtrl() { InstallControlVft(this, g_retailVft_CMFCEditBrowseCtrl); }
// Retail 0xcc500 / 0xcc5d0.
CMFCPropertyGridToolTipCtrl::CMFCPropertyGridToolTipCtrl()
    : m_rectLast(0, 0, 0, 0), m_nTextMargin(10), m_hFont(nullptr), m_pWndParent(nullptr) {
    InstallControlVft(this, g_retailVft_CMFCPropertyGridToolTipCtrl);
}
CMFCPropertyGridToolTipCtrl::~CMFCPropertyGridToolTipCtrl() { InstallControlVft(this, g_retailVft_CMFCPropertyGridToolTipCtrl); }
// Retail inline constructor instantiated at 0x1441f9.
CMFCTasksPaneToolBar::CMFCTasksPaneToolBar() : m_pBtnBack(nullptr), m_pBtnForward(nullptr) {
    InstallControlVft(this, g_retailVft_CMFCTasksPaneToolBar);
}
CMFCTasksPaneToolBar::~CMFCTasksPaneToolBar() { InstallControlVft(this, g_retailVft_CMFCTasksPaneToolBar); }
extern "C" void openmfcDestroy_CMFCTasksPaneToolBar(void* p) { static_cast<CMFCTasksPaneToolBar*>(p)->CMFCTasksPaneToolBar::~CMFCTasksPaneToolBar(); }
extern "C" void* OpenMFCControlVisualManager() { return CMFCVisualManager::GetInstance(); }

// afxwin1.inl: CFont adds no state to the null-handle CGdiObject base.
CFont::CFont() {}
static_assert(sizeof(CFont) == 0x10 && offsetof(CFont, m_hObject) == 8);
extern "C" BOOL OpenMFCControlButtonIsEditable(const void* button) {
    return static_cast<const CMFCToolBarButton*>(button)->CMFCToolBarButton::IsEditable();
}
extern "C" void openmfcDestroyTasksHistoryList(void* button) {
    reinterpret_cast<CStringList*>(static_cast<BYTE*>(button) + 0x130)->CStringList::~CStringList();
}
