// CMFCToolBarsMenuPropertyPage — Menu tab of the toolbar customization sheet.
#include "detail/MfccoreSupport.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>

extern "C" void  MS_ABI impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(void* pDX, int nIDC, void* pv);   // core/runtime/DdxExchange.cpp
extern "C" void  MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void* pDX, int nIDC, void* pv);       // core/runtime/DdxExchange.cpp
extern "C" void  MS_ABI impl__DDX_CBString__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void* pDX, int nIDC, void* pv);   // core/runtime/DdxExchange.cpp
extern "C" void  MS_ABI impl__DDX_CBIndex__YAXPEAVCDataExchange__HAEAH_Z(void* pDX, int nIDC, int* pv);         // core/runtime/DdxExchange.cpp
extern "C" void  MS_ABI impl__DDX_Check__YAXPEAVCDataExchange__HAEAH_Z(void* pDX, int nIDC, int* pv);           // core/runtime/DdxExchange.cpp

extern "C" int   MS_ABI impl__UpdateData_CWnd__QEAAHH_Z(CWnd* pThis, int bSaveAndValidate);                        // core/window/Thunks.cpp
extern "C" int   MS_ABI impl__EnableWindow_CWnd__QEAAHH_Z(CWnd* pThis, int bEnable);                                // core/window/CWnd.cpp
extern "C" void  MS_ABI impl__OnDestroy_CWnd__IEAAXXZ(CWnd* pThis);                                                 // core/window/Thunks.cpp
extern "C" CWinThread* MS_ABI impl__AfxGetThread__YAPEAVCWinThread__XZ();                                           // core/app/Globals.cpp
extern "C" CWnd* MS_ABI impl__GetMainWnd_CWinThread__UEAAPEAVCWnd__XZ(CWinThread* pThis);                          // core/app/CWinThread.cpp
extern "C" void  MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();                                                 // detail/MfcExceptionsSupport.cpp
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t* lpszResource, const wchar_t* lpszType);   // core/runtime/Globals.cpp
extern "C" void* MS_ABI impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(unsigned int nID);                // featurepack/CMFC_misc_stubs.cpp
extern "C" int   MS_ABI impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHPEAUHINSTANCE____I_Z(CString* pThis, HINSTANCE hInst, UINT nID);   // core/collections/CStringT.cpp
extern "C" int   MS_ABI impl__GetDocString_CDocTemplate__UEBAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__W4DocStringIndex_1__Z(const CDocTemplate* pThis, CString* rString, int nID);   // core/doc/CDocTemplate.cpp

extern "C" void  MS_ABI impl__OnChangeHot_CMFCMenuBar__UEAAXH_Z(CMFCMenuBar* pThis, int iHot);                      // featurepack/menu/CMFCMenuBar.cpp
extern "C" void  MS_ABI impl__CreateFromMenu_CMFCMenuBar__UEAAXPEAUHMENU____HH_Z(CMFCMenuBar* pThis, HMENU hMenu, int bDefaultMenu, int bForceUpdate);   // featurepack/menu/CMFCMenuBar.cpp
extern "C" int   MS_ABI impl__SaveMenuBar_CMenuHash__QEAAHPEAUHMENU____PEAVCMFCToolBar___Z(CMenuHash* pThis, HMENU hMenu, CMFCToolBar* pBar);   // core/window/CMenuHash.cpp
extern "C" int   MS_ABI impl__RemoveMenu_CMenuHash__QEAAHPEAUHMENU_____Z(CMenuHash* pThis, HMENU menu);                   // core/window/CMenuHash.cpp
extern "C" void  MS_ABI impl__AdjustLayout_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis);                                // featurepack/toolbar/CMFCToolBar.cpp
extern "C" void  MS_ABI impl__UpdateMDIChildrenMenus_CMFCMenuBar__KAXPEAVCMultiDocTemplate___Z(CMultiDocTemplate* pTemplate);   // featurepack/menu/CMFCMenuBar.cpp
extern "C" const CObList* MS_ABI impl__GetAllToolbars_CMFCToolBar__SAAEBVCObList__XZ();                             // featurepack/toolbar/CMFCToolBar.cpp
extern "C" void  MS_ABI impl__GetMenuNames_CContextMenuManager__QEBAXAEAVCStringList___Z(const CContextMenuManager* pThis, CStringList* list);   // featurepack/menu/CContextMenuManager.cpp

extern "C" int   MS_ABI impl__OnInitDialog_CDialog__UEAAHXZ(CDialog* pThis);                                        // detail/DlgcoreSupport.cpp
extern "C" CWnd* MS_ABI impl__GetDlgItem_CWnd__QEBAPEAV1_H_Z(const CWnd* pThis, int nID);                          // core/window/CWnd.cpp
extern "C" int   MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd* pThis, int nCmdShow);                                 // core/window/CWnd.cpp
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);                                   // core/window/CWnd.cpp
extern "C" CWnd* MS_ABI impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);                          // core/window/CWnd.cpp
extern "C" int   MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject* pThis, const CRuntimeClass* pClass);   // core/runtime/CObject.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCMenuBar__SAPEAUCRuntimeClass__XZ();                         // featurepack/menu/RuntimeClasses.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMultiDocTemplate__SAPEAUCRuntimeClass__XZ();                   // core/doc/CMultiDocTemplate.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarsCustomizeDialog__SAPEAUCRuntimeClass__XZ();        // featurepack/customize/RuntimeClasses.cpp
extern "C" CWinApp* MS_ABI impl__AfxGetApp__YAPEAVCWinApp__XZ();                                                    // detail/RegcoreSupport.cpp
extern "C" void* MS_ABI impl__GetFirstDocTemplatePosition_CWinApp__QEBAPEAU__POSITION__XZ(const CWinApp* pThis);   // core/app/CWinApp.cpp
extern "C" CDocTemplate* MS_ABI impl__GetNextDocTemplate_CWinApp__QEBAPEAVCDocTemplate__AEAPEAU__POSITION___Z(const CWinApp* pThis, void** pos);   // core/app/CWinApp.cpp
extern "C" void  MS_ABI impl__OnUpdateFrameMenu_CFrameWnd__UEAAXPEAUHMENU_____Z(CFrameWnd* pThis, HMENU__* p0);    // core/frame/Thunks.cpp
extern "C" int   MS_ABI impl__AfxMessageBox__YAHPEB_WII_Z(const wchar_t* lpszText, unsigned int nType, unsigned int nIDHelp);   // core/collections/Globals.cpp
extern "C" void  MS_ABI impl__Format___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAXPEB_WZZ(CString* pThis, const wchar_t* pszFormat, ...);   // core/collections/CStringT.cpp
extern "C" void  MS_ABI impl__AfxThrowOleException__YAXJ_Z(LONG sc);                                               // detail/MfcExceptionsSupport.cpp
extern "C" unsigned int impl__AFX_WM_RESETCONTEXTMENU__3IA;
extern "C" unsigned int impl__AFX_WM_RESETMENU__3IA;                                                               // core/runtime/Globals.cpp

// Exported data objects, read and written the way retail does.
extern "C" CMenuHash impl__afxMenuHash__3VCMenuHash__A;
extern "C" std::uint32_t impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A;    // featurepack/menu/StaticData.cpp (data 0x3be290)
extern "C" std::int32_t  impl__m_bMenuShadows_CMFCMenuBar__1HA;                         // featurepack/menu/StaticData.cpp
extern "C" POINT impl__m_ptMenuLastPos_CMFCToolBarsMenuPropertyPage__1VCPoint__A;       // defined at the end of this file

// This file's own thunks that other bodies here call (retail calls them
// directly, not through the vtable).
extern "C" void MS_ABI impl__SaveMenu_CMFCToolBarsMenuPropertyPage__IEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnSelchangeMenuList_CMFCToolBarsMenuPropertyPage__IEAAXXZ(void* pThis);

extern "C" void MS_ABI impl__OnSelchangeContextMenuList_CMFCToolBarsMenuPropertyPage__IEAAXXZ(void*);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarsMenuPropertyPage__SAPEAUCRuntimeClass__XZ();

class CMFCToolBarsMenuPropertyPage : public CPropertyPage {
public:
    CMFCToolBarsMenuPropertyPage(CFrameWnd* frame, BOOL autoSet);
    ~CMFCToolBarsMenuPropertyPage() override;
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCToolBarsMenuPropertyPage__SAPEAUCRuntimeClass__XZ();
    }
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    void DoDataExchange(CDataExchange* dx) override;
    BOOL OnInitDialog() override;
    void OnDestroy();
    void OnResetFrameMenu();
    void OnResetMenu();
    void OnSelchangeContextMenuList();
    void OnSelchangeMenuList();

    CStatic m_wndMenuAnimationsLabel, m_wndContextHint, m_wndContextMenuCaption, m_wndIcon;
    CButton m_wndMenuShadows, m_wndContextFrame, m_wndResetMenuButton;
    CComboBox m_wndMenuAnimations, m_wndContextMenus, m_wndMenuesList;
    CString m_strMenuDescr, m_strContextMenuName, m_strMenuName;
    int            m_iMenuAnimationType;                       // +0xa80
    int            m_bMenuShadows;                             // +0xa84
    CMFCMenuBar*   m_pMenuBar;                                 // +0xa88
    CMFCPopupMenu* m_pContextMenu;                             // +0xa90
    CFrameWnd*     m_pParentFrame;                             // +0xa98
    HMENU          m_hmenuCurr;                                // +0xaa0
    HMENU          m_hmenuSelected;                            // +0xaa8
    UINT           m_uiContextMenuResId;                       // +0xab0
    int            m_bIsDefaultMDIMenu;                        // +0xab4
    int            m_bAutoSet;                                 // +0xab8
};
namespace {
using S_MenuPage = CMFCToolBarsMenuPropertyPage;
static_assert(offsetof(S_MenuPage, m_wndMenuAnimationsLabel) == 0x158, "ctor: lea 0x158(%r15),%rbx; CWnd ctor");
static_assert(offsetof(S_MenuPage, m_wndContextHint) == 0x240, "ctor: lea 0x240(%r15)");
static_assert(offsetof(S_MenuPage, m_wndContextMenuCaption) == 0x328, "ctor: lea 0x328(%r15)");
static_assert(offsetof(S_MenuPage, m_wndIcon) == 0x410, "ctor: lea 0x410(%r15)");
static_assert(offsetof(S_MenuPage, m_wndMenuShadows) == 0x4f8, "ctor: lea 0x4f8(%r15), then CButton vftable");
static_assert(offsetof(S_MenuPage, m_wndContextFrame) == 0x5e0, "ctor: lea 0x5e0(%r15)");
static_assert(offsetof(S_MenuPage, m_wndResetMenuButton) == 0x6c8, "ctor: lea 0x6c8(%r15)");
static_assert(offsetof(S_MenuPage, m_wndMenuAnimations) == 0x7b0, "ctor: lea 0x7b0(%r15), then CComboBox vftable");
static_assert(offsetof(S_MenuPage, m_wndContextMenus) == 0x898, "ctor: lea 0x898(%r15)");
static_assert(offsetof(S_MenuPage, m_wndMenuesList) == 0x980, "ctor: lea 0x980(%r15)");
static_assert(offsetof(S_MenuPage, m_strMenuDescr) == 0xa68, "ctor: lea 0xa68(%r15),%rsi (nil CString)");
static_assert(offsetof(S_MenuPage, m_strContextMenuName) == 0xa70, "ctor: lea 0xa70(%r15),%rdi");
static_assert(offsetof(S_MenuPage, m_strMenuName) == 0xa78, "ctor: lea 0xa78(%r15),%rbx");
static_assert(offsetof(S_MenuPage, m_iMenuAnimationType) == 0xa80, "ctor: mov %eax,0xa80(%r15)");
static_assert(offsetof(S_MenuPage, m_bMenuShadows) == 0xa84, "ctor: mov %eax,0xa84(%r15)");
static_assert(offsetof(S_MenuPage, m_pMenuBar) == 0xa88, "ctor: mov %rax,0xa88(%r15)");
static_assert(offsetof(S_MenuPage, m_pContextMenu) == 0xa90, "ctor: mov %rax,0xa90(%r15)");
static_assert(offsetof(S_MenuPage, m_pParentFrame) == 0xa98, "ctor: mov %rbp,0xa98(%r15)");
static_assert(offsetof(S_MenuPage, m_hmenuCurr) == 0xaa0, "ctor: mov %rax,0xaa0(%r15)");
static_assert(offsetof(S_MenuPage, m_hmenuSelected) == 0xaa8, "ctor: mov %rax,0xaa8(%r15)");
static_assert(offsetof(S_MenuPage, m_uiContextMenuResId) == 0xab0, "ctor: 8-byte store at 0xab0 (with m_bIsDefaultMDIMenu)");
static_assert(offsetof(S_MenuPage, m_bIsDefaultMDIMenu) == 0xab4, "afx header order: after m_uiContextMenuResId");
static_assert(offsetof(S_MenuPage, m_bAutoSet) == 0xab8, "ctor: mov %r14d,0xab8(%r15)");
static_assert(sizeof(S_MenuPage) == 0xac0, "CreateObject: mov $0xac0,%ecx");
static_assert(sizeof(CPropertyPage) == 0x158, "OpenMFC CPropertyPage fills exactly the retail base block");
static_assert(sizeof(CWnd) == 0xe8 && sizeof(CStatic) == 0xe8 && sizeof(CButton) == 0xe8 && sizeof(CComboBox) == 0xe8,
              "the plain controls are bare CWnds");
static_assert(sizeof(CString) == 8, "one CStringT data pointer");
static_assert(offsetof(CWnd, m_hWnd) == 0x40, "retail reads control / popup HWNDs at +0x40");
// Retail CMFCMenuBar members (featurepack/menu/CMFCMenuBar.cpp pins them).
constexpr int kOffMenuBarHMenu        = 0x1360;   // HMENU m_hMenu
constexpr int kOffMenuBarDefaultMenu  = 0x1368;   // HMENU m_hDefaultMenu
constexpr UINT kIddPropPage3 = 0x3f06;
constexpr int  kIdcMenuDescription           = 0x407a;   // IDC_AFXBARRES_MENU_DESCRIPTION
constexpr int  kIdcTemplIcon                 = 0x407b;   // IDC_AFXBARRES_TEMPL_ICON
constexpr int  kIdcContextMenuCaption        = 0x407c;   // IDC_AFXBARRES_CONTEXT_MENU_CAPTION
constexpr int  kIdcContextHint               = 0x4087;   // IDC_AFXBARRES_CONTEXT_HINT
constexpr int  kIdcContextFrame              = 0x4088;   // IDC_AFXBARRES_CONTEXT_FRAME
constexpr int  kIdcMenuAnimationLabel        = 0x409f;   // IDC_AFXBARRES_MENU_ANIMATION_LABEL
constexpr int  kIdcMenuList                  = 0x40ed;   // IDC_AFXBARRES_MENU_LIST
constexpr int  kIdcContextMenuList           = 0x40ee;   // IDC_AFXBARRES_CONTEXT_MENU_LIST
constexpr int  kIdcResetMenu                 = 0x40ef;   // IDC_AFXBARRES_RESET_MENU
constexpr int  kIdcMenuAnimation             = 0x40f1;   // IDC_AFXBARRES_MENU_ANIMATION
constexpr int  kIdcMenuShadows               = 0x40f2;   // IDC_AFXBARRES_MENU_SHADOWS
constexpr UINT kIdsDefaultMenuDescr          = 0x3eeb;   // IDS_AFXBARRES_DEFAULT_MENU_DESCR
constexpr std::uint32_t kSystemDefaultAnimation = 999;   // CMFCPopupMenu::SYSTEM_DEFAULT_ANIMATION (`mov $0x3e7,%ecx`)
constexpr UINT kStmSetIcon                   = 0x170;    // STM_SETICON
constexpr int  kIdcResetFrameMenu            = 0x40f0;   // IDC_AFXBARRES_RESET_FRAME_MENU (16624)
constexpr UINT kIdsNoMenuBar                 = 0x3e87;   // IDS_AFXBARRES_NO_MENUBAR (16007)
constexpr UINT kIdsDefaultMenu               = 0x3eea;   // IDS_AFXBARRES_DEFUALT_MENU (16106; the SDK's spelling)
constexpr UINT kIdsNoContext                 = 0x3eec;   // IDS_AFXBARRES_NO_CONTEXT (16108)
constexpr UINT kIdsResetMenuFmt              = 0x3ef1;   // IDS_AFXBARRES_RESET_MENU_FMT (16113)
constexpr UINT kIdsMenuAnimationFirst        = 0x42d6;   // IDS_AFXBARRES_MENU_ANIMATION_NONE (17110) ..
constexpr UINT kIdsMenuAnimationLast         = 0x42da;   // .. IDS_AFXBARRES_MENU_ANIMATION_DEFAULT (17114)
constexpr UINT kMbYesNoQuestion              = MB_YESNO | MB_ICONQUESTION;   // the 0x24 both AfxMessageBox calls pass
// Retail CMFCMenuBar::m_uiDefMenuResId (featurepack/menu/CMFCMenuBar.cpp pins it).
constexpr int  kOffMenuBarDefMenuResId       = 0x1380;
// CMFCToolBarsCustomizeDialog::m_uiFlags: retail tests +0x284 (`testb
// $0x1,0x284(%rbx)`); featurepack/customize/CMFCToolBarsCustomizeDialog.cpp's
// S_CustDlg pins the same offset.
constexpr int  kOffCustDlgFlags              = 0x284;
constexpr UINT kCustomizeMenuShadows         = 0x0001;   // AFX_CUSTOMIZE_MENU_SHADOWS
constexpr UINT kCustomizeMenuAnimations      = 0x0004;   // AFX_CUSTOMIZE_MENU_ANIMATIONS

inline S_MenuPage* D(void* p) { return static_cast<S_MenuPage*>(p); }
inline CWnd* Self(void* p) { return static_cast<CWnd*>(p); }
template <typename T>
inline T& At(void* p, int off) { return *reinterpret_cast<T*>(static_cast<unsigned char*>(p) + off); }

inline CMenuHash* MenuHash() { return &impl__afxMenuHash__3VCMenuHash__A; }
inline CMFCToolBar* AsToolBar(CMFCMenuBar* p) { return reinterpret_cast<CMFCToolBar*>(p); }

// ENSURE(x): retail throws through ?AfxThrowInvalidArgException@@.
inline void ThrowInvalidArg() { impl__AfxThrowInvalidArgException__YAXXZ(); }

// CStringT::LoadString(UINT) as retail inlines it (AfxFindStringResourceHandle,
// then the exported LoadString(HINSTANCE, UINT)), under ENSURE: a missing
// resource or a failed load throws.
bool EnsureLoadString(CString* str, UINT nID) {
    HINSTANCE hInst = static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(nID));
    if (hInst == nullptr ||
        !impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHPEAUHINSTANCE____I_Z(str, hInst, nID)) {
        ThrowInvalidArg();
        return false;
    }
    return true;
}

bool FormatFromResource(CString* str, UINT nFormatID, const wchar_t* pszArg) {
    CString strFormat;
    HINSTANCE hInst = static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(nFormatID));
    if (hInst == nullptr ||
        !impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHPEAUHINSTANCE____I_Z(&strFormat, hInst, nFormatID)) {
        impl__AfxThrowOleException__YAXJ_Z(static_cast<LONG>(0x80004005));
        return false;
    }
    impl__Format___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAXPEB_WZZ(str, strFormat.GetString(), pszArg);
    return true;
}

HMENU TemplateMenuShared(const CDocTemplate* doc) {
    HMENU h = static_cast<const CMultiDocTemplate*>(doc)->m_hMenuShared;
    return h && ::IsMenu(h) ? h : nullptr;
}

inline bool IsKindOfRT(const void* p, CRuntimeClass* pClass) {
    return p != nullptr && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(static_cast<const CObject*>(p), pClass) != 0;
}

} // namespace

CMFCToolBarsMenuPropertyPage::CMFCToolBarsMenuPropertyPage(CFrameWnd* frame, BOOL autoSet)
    : CPropertyPage(kIddPropPage3, 0, 0x68),
      m_iMenuAnimationType(static_cast<int>(impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A)),
      m_bMenuShadows(impl__m_bMenuShadows_CMFCMenuBar__1HA), m_pMenuBar(nullptr),
      m_pContextMenu(nullptr), m_pParentFrame(frame), m_hmenuCurr(nullptr), m_hmenuSelected(nullptr),
      m_uiContextMenuResId(0), m_bIsDefaultMDIMenu(FALSE), m_bAutoSet(autoSet) {}

CMFCToolBarsMenuPropertyPage::~CMFCToolBarsMenuPropertyPage() {
    // A page removed before its dialog is destroyed may still own a preview.
    if (m_pContextMenu) m_pContextMenu->CloseMenu();
    if (m_pMenuBar && m_pMenuBar->m_pMenuPage == this) m_pMenuBar->m_pMenuPage = nullptr;
}

BEGIN_MESSAGE_MAP(CMFCToolBarsMenuPropertyPage, CPropertyPage)
    ON_WM_DESTROY()
    ON_CONTROL(CBN_SELCHANGE, kIdcMenuList, &CMFCToolBarsMenuPropertyPage::OnSelchangeMenuList)
    ON_CONTROL(CBN_SELCHANGE, kIdcContextMenuList, &CMFCToolBarsMenuPropertyPage::OnSelchangeContextMenuList)
    ON_CONTROL(BN_CLICKED, kIdcResetMenu, &CMFCToolBarsMenuPropertyPage::OnResetMenu)
    ON_CONTROL(BN_CLICKED, kIdcResetFrameMenu, &CMFCToolBarsMenuPropertyPage::OnResetFrameMenu)
END_MESSAGE_MAP()

// Symbol: ?GetMessageMap@CMFCToolBarsMenuPropertyPage@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CMFCToolBarsMenuPropertyPage__MEBAPEBUAFX_MSGMAP__XZ(const void*) {
    return CMFCToolBarsMenuPropertyPage::GetThisMessageMap();
}
// Symbol: ?GetThisMessageMap@CMFCToolBarsMenuPropertyPage@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCToolBarsMenuPropertyPage__KAPEBUAFX_MSGMAP__XZ() {
    return CMFCToolBarsMenuPropertyPage::GetThisMessageMap();
}

// Symbol: ??0CMFCToolBarsMenuPropertyPage@@QEAA@PEAVCFrameWnd@@H@Z
extern "C" void* MS_ABI impl___0CMFCToolBarsMenuPropertyPage__QEAA_PEAVCFrameWnd__H_Z(void* pThis, CFrameWnd* pParentFrame, int bAutoSet) {
    return pThis ? ::new(pThis) CMFCToolBarsMenuPropertyPage(pParentFrame, bAutoSet) : nullptr;
}

// Symbol: ??1CMFCToolBarsMenuPropertyPage@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCToolBarsMenuPropertyPage__UEAA_XZ(void* pThis) {
    if (pThis) D(pThis)->CMFCToolBarsMenuPropertyPage::~CMFCToolBarsMenuPropertyPage();
}

// Symbol: ?CloseContextMenu@CMFCToolBarsMenuPropertyPage@@QEAAXPEAVCMFCPopupMenu@@@Z
// Retail (RVA 0x17e260, mfc140u), fully transcribed:
//     if (m_pContextMenu == NULL) return;
//     ENSURE(m_pContextMenu == pMenu);                    // else AfxThrowInvalidArgException
//     SaveMenu();
//     if (m_pContextMenu != NULL) {
//         m_pContextMenu = NULL;
//         ::SendMessage(m_wndContextMenus.m_hWnd, CB_SETCURSEL, 0, 0);
//         m_wndResetMenuButton.EnableWindow(FALSE);
//     }
//     m_uiContextMenuResId = 0;
extern "C" void MS_ABI impl__CloseContextMenu_CMFCToolBarsMenuPropertyPage__QEAAXPEAVCMFCPopupMenu___Z(void* pThis, void* pMenu) {
    if (pThis == nullptr) return;
    S_MenuPage* d = D(pThis);
    if (d->m_pContextMenu == nullptr) return;
    if (d->m_pContextMenu != pMenu) {
        ThrowInvalidArg();
        return;
    }
    impl__SaveMenu_CMFCToolBarsMenuPropertyPage__IEAAXXZ(pThis);
    if (d->m_pContextMenu != nullptr) {
        d->m_pContextMenu = nullptr;
        ::SendMessage(d->m_wndContextMenus.GetSafeHwnd(), CB_SETCURSEL, 0, 0);
        impl__EnableWindow_CWnd__QEAAHH_Z(&d->m_wndResetMenuButton, FALSE);
    }
    d->m_uiContextMenuResId = 0;
}

// Symbol: ?CreateObject@CMFCToolBarsMenuPropertyPage@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCToolBarsMenuPropertyPage__SAPEAVCObject__XZ() {
    return new CMFCToolBarsMenuPropertyPage(nullptr, FALSE);
}

// Symbol: ?DoDataExchange@CMFCToolBarsMenuPropertyPage@@MEAAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DoDataExchange_CMFCToolBarsMenuPropertyPage__MEAAXPEAVCDataExchange___Z(void* pThis, void* pDX) {
    if (pThis == nullptr) return;
    S_MenuPage* d = D(pThis);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcMenuAnimationLabel, &d->m_wndMenuAnimationsLabel);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcMenuAnimation, &d->m_wndMenuAnimations);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcMenuShadows, &d->m_wndMenuShadows);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcContextFrame, &d->m_wndContextFrame);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcContextHint, &d->m_wndContextHint);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcResetMenu, &d->m_wndResetMenuButton);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcContextMenuCaption, &d->m_wndContextMenuCaption);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcContextMenuList, &d->m_wndContextMenus);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcTemplIcon, &d->m_wndIcon);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcMenuList, &d->m_wndMenuesList);
    impl__DDX_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(pDX, kIdcMenuDescription, &d->m_strMenuDescr);
    impl__DDX_CBString__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(pDX, kIdcContextMenuList, &d->m_strContextMenuName);
    impl__DDX_CBString__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(pDX, kIdcMenuList, &d->m_strMenuName);
    impl__DDX_CBIndex__YAXPEAVCDataExchange__HAEAH_Z(pDX, kIdcMenuAnimation, &d->m_iMenuAnimationType);
    impl__DDX_Check__YAXPEAVCDataExchange__HAEAH_Z(pDX, kIdcMenuShadows, &d->m_bMenuShadows);
}

// Symbol: ?OnDestroy@CMFCToolBarsMenuPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCToolBarsMenuPropertyPage__IEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    S_MenuPage* d = D(pThis);
    impl__UpdateData_CWnd__QEAAHH_Z(Self(pThis), TRUE);

    const int nCount = static_cast<int>(::SendMessage(d->m_wndMenuAnimations.GetSafeHwnd(), CB_GETCOUNT, 0, 0));
    impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A =
        (d->m_iMenuAnimationType == nCount - 1) ? kSystemDefaultAnimation
                                                : static_cast<std::uint32_t>(d->m_iMenuAnimationType);

    if (d->m_pMenuBar != nullptr) {
        d->m_pMenuBar->m_pMenuPage = nullptr;
        if (d->m_hmenuSelected != nullptr) {
            impl__OnChangeHot_CMFCMenuBar__UEAAXH_Z(d->m_pMenuBar, -1);
            impl__SaveMenuBar_CMenuHash__QEAAHPEAUHMENU____PEAVCMFCToolBar___Z(MenuHash(), d->m_hmenuSelected, AsToolBar(d->m_pMenuBar));
        }
        if (d->m_hmenuCurr != nullptr) {
            impl__CreateFromMenu_CMFCMenuBar__UEAAXPEAUHMENU____HH_Z(d->m_pMenuBar, d->m_hmenuCurr, FALSE, FALSE);
        }
        d->m_pMenuBar = nullptr;
    }

    if (d->m_pContextMenu != nullptr) {
        ::SendMessageW(d->m_pContextMenu->m_wndMenuBar.GetSafeHwnd(), WM_CANCELMODE, 0, 0);
        if (d->m_pContextMenu) d->m_pContextMenu->CloseMenu();
    }

    impl__m_bMenuShadows_CMFCMenuBar__1HA = d->m_bMenuShadows;
    impl__OnDestroy_CWnd__IEAAXXZ(Self(pThis));
}

// Symbol: ?OnInitDialog@CMFCToolBarsMenuPropertyPage@@MEAAHXZ
extern "C" int MS_ABI impl__OnInitDialog_CMFCToolBarsMenuPropertyPage__MEAAHXZ(void* pThis) {
    if (pThis == nullptr) return FALSE;
    S_MenuPage* d = D(pThis);
    impl__OnInitDialog_CDialog__UEAAHXZ(static_cast<CDialog*>(Self(pThis)));

    if (d->m_pMenuBar == nullptr) {
        const CObList* pList = impl__GetAllToolbars_CMFCToolBar__SAAEBVCObList__XZ();
        auto pos = pList ? pList->GetHeadPosition() : nullptr;
        while (!d->m_pMenuBar && pos != nullptr) {
            CObject* pBar = pList->GetNext(pos);
            if (pBar == nullptr) {
                ThrowInvalidArg();
                return FALSE;
            }
            if (impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(static_cast<CWnd*>(pBar)->m_hWnd) != nullptr) {
                d->m_pMenuBar = IsKindOfRT(pBar, impl__GetThisClass_CMFCMenuBar__SAPEAUCRuntimeClass__XZ())
                                    ? reinterpret_cast<CMFCMenuBar*>(pBar) : nullptr;
            }
        }
    }

    const HWND hList = d->m_wndMenuesList.GetSafeHwnd();
    if (d->m_pMenuBar == nullptr) {
        impl__EnableWindow_CWnd__QEAAHH_Z(&d->m_wndMenuesList, FALSE);
        impl__EnableWindow_CWnd__QEAAHH_Z(impl__GetDlgItem_CWnd__QEBAPEAV1_H_Z(Self(pThis), kIdcResetFrameMenu), FALSE);
        if (!EnsureLoadString(&d->m_strMenuDescr, kIdsNoMenuBar)) return FALSE;
        impl__UpdateData_CWnd__QEAAHH_Z(Self(pThis), FALSE);
    } else {
        d->m_pMenuBar->m_pMenuPage = d;
        d->m_hmenuCurr = At<HMENU>(d->m_pMenuBar, kOffMenuBarHMenu);
        impl__OnChangeHot_CMFCMenuBar__UEAAXH_Z(d->m_pMenuBar, -1);
        impl__SaveMenuBar_CMenuHash__QEAAHPEAUHMENU____PEAVCMFCToolBar___Z(MenuHash(), d->m_hmenuCurr, AsToolBar(d->m_pMenuBar));

        int iCurrMenu = -1;
        CWinApp* pApp = impl__AfxGetApp__YAPEAVCWinApp__XZ();
        if (d->m_bAutoSet && pApp != nullptr) {
            void* p = impl__GetFirstDocTemplatePosition_CWinApp__QEBAPEAU__POSITION__XZ(pApp);
            while (p != nullptr) {
                CDocTemplate* pTemplate = impl__GetNextDocTemplate_CWinApp__QEBAPEAVCDocTemplate__AEAPEAU__POSITION___Z(pApp, &p);
                if (!IsKindOfRT(pTemplate, impl__GetThisClass_CMultiDocTemplate__SAPEAUCRuntimeClass__XZ())) continue;
                const HMENU hMenuShared = TemplateMenuShared(pTemplate);
                if (hMenuShared == nullptr) continue;
                bool bExist = false;
                for (int i = 0; !bExist && i < static_cast<int>(::SendMessage(hList, CB_GETCOUNT, 0, 0)); ++i) {
                    const CDocTemplate* pListTemplate =
                        reinterpret_cast<const CDocTemplate*>(::SendMessage(hList, CB_GETITEMDATA, static_cast<WPARAM>(i), 0));
                    bExist = pListTemplate != nullptr && pListTemplate->m_nIDResource == pTemplate->m_nIDResource;
                }
                if (bExist) continue;
                CString strName;
                impl__GetDocString_CDocTemplate__UEBAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__W4DocStringIndex_1__Z(
                    pTemplate, &strName, 2 /* CDocTemplate::fileNewName: `mov $0x2,%r8d` */);
                const int iIndex = static_cast<int>(::SendMessage(hList, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(strName.GetString())));
                ::SendMessage(hList, CB_SETITEMDATA, static_cast<WPARAM>(iIndex), reinterpret_cast<LPARAM>(pTemplate));
                if (hMenuShared == d->m_hmenuCurr) iCurrMenu = iIndex;
            }
        }

        CString strDefaultMenu;
        if (!EnsureLoadString(&strDefaultMenu, kIdsDefaultMenu)) return FALSE;
        const int iIndex = static_cast<int>(::SendMessage(hList, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(strDefaultMenu.GetString())));
        ::SendMessage(hList, CB_SETITEMDATA, static_cast<WPARAM>(iIndex), 0);
        if (iCurrMenu == -1) {
            d->m_bIsDefaultMDIMenu = TRUE;
            iCurrMenu = iIndex;
        }
        d->m_hmenuSelected = d->m_hmenuCurr;
        ::SendMessage(hList, CB_SETCURSEL, static_cast<WPARAM>(iCurrMenu), 0);

        const HWND hAnim = d->m_wndMenuAnimations.GetSafeHwnd();
        CString str;
        for (UINT nID = kIdsMenuAnimationFirst; nID <= kIdsMenuAnimationLast; ++nID) {
            if (!EnsureLoadString(&str, nID)) return FALSE;
            ::SendMessage(hAnim, CB_INSERTSTRING, static_cast<WPARAM>(-1), reinterpret_cast<LPARAM>(str.GetString()));
        }
        if (d->m_iMenuAnimationType == static_cast<int>(kSystemDefaultAnimation)) {
            d->m_iMenuAnimationType = static_cast<int>(::SendMessage(hAnim, CB_GETCOUNT, 0, 0)) - 1;
        }
        impl__UpdateData_CWnd__QEAAHH_Z(Self(pThis), FALSE);
        impl__OnSelchangeMenuList_CMFCToolBarsMenuPropertyPage__IEAAXXZ(pThis);
    }

    const HWND hContext = d->m_wndContextMenus.GetSafeHwnd();
    {
        CString strNoContext;
        if (!EnsureLoadString(&strNoContext, kIdsNoContext)) return FALSE;
        ::SendMessage(hContext, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(strNoContext.GetString()));
    }
    ::SendMessage(hContext, CB_SETCURSEL, 0, 0);

    if (CContextMenuManager* pManager = CWinAppEx::m_pContextMenuManager) {
        CStringList names;
        impl__GetMenuNames_CContextMenuManager__QEBAXAEAVCStringList___Z(pManager, &names);
        for (auto pos = names.GetHeadPosition(); pos != nullptr;) {
            const auto& name = names.GetNext(pos);
            ::SendMessageW(hContext, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(name.GetString()));
        }
        impl__EnableWindow_CWnd__QEAAHH_Z(&d->m_wndContextMenuCaption, ::SendMessage(hContext, CB_GETCOUNT, 0, 0) > 1);
        impl__EnableWindow_CWnd__QEAAHH_Z(&d->m_wndContextMenus, ::SendMessage(hContext, CB_GETCOUNT, 0, 0) > 1);
    } else {
        impl__ShowWindow_CWnd__QEAAHH_Z(&d->m_wndContextMenuCaption, SW_HIDE);
        impl__ShowWindow_CWnd__QEAAHH_Z(&d->m_wndContextMenus, SW_HIDE);
        impl__ShowWindow_CWnd__QEAAHH_Z(&d->m_wndContextHint, SW_HIDE);
        impl__ShowWindow_CWnd__QEAAHH_Z(&d->m_wndContextFrame, SW_HIDE);
        impl__ShowWindow_CWnd__QEAAHH_Z(&d->m_wndResetMenuButton, SW_HIDE);
    }

    CWnd* pParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(Self(pThis)->m_hWnd));
    if (!IsKindOfRT(pParent, impl__GetThisClass_CMFCToolBarsCustomizeDialog__SAPEAUCRuntimeClass__XZ())) {
        ThrowInvalidArg();
        return FALSE;   // not reached: the throw does not return
    }
    const UINT uiFlags = At<UINT>(pParent, kOffCustDlgFlags);
    if (!(uiFlags & kCustomizeMenuShadows)) {
        impl__ShowWindow_CWnd__QEAAHH_Z(&d->m_wndMenuShadows, SW_HIDE);
    }
    if (!(uiFlags & kCustomizeMenuAnimations)) {
        impl__ShowWindow_CWnd__QEAAHH_Z(&d->m_wndMenuAnimationsLabel, SW_HIDE);
        impl__ShowWindow_CWnd__QEAAHH_Z(&d->m_wndMenuAnimations, SW_HIDE);
    }
    return TRUE;
}

// Symbol: ?OnResetFrameMenu@CMFCToolBarsMenuPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnResetFrameMenu_CMFCToolBarsMenuPropertyPage__IEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    S_MenuPage* d = D(pThis);
    impl__UpdateData_CWnd__QEAAHH_Z(Self(pThis), TRUE);
    if (d->m_pMenuBar == nullptr) return;

    const HWND hList = d->m_wndMenuesList.GetSafeHwnd();
    const int iSel = static_cast<int>(::SendMessage(hList, CB_GETCURSEL, 0, 0));
    if (iSel == CB_ERR) return;
    {
        CString strPrompt;
        if (!FormatFromResource(&strPrompt, kIdsResetMenuFmt, d->m_strMenuName.GetString())) return;
        if (impl__AfxMessageBox__YAHPEB_WII_Z(strPrompt.GetString(), kMbYesNoQuestion, 0) != IDYES) return;
    }

    CMFCToolBar* pBar = AsToolBar(d->m_pMenuBar);
    HMENU hOldMenu = nullptr;
    CDocTemplate* pTemplate = reinterpret_cast<CDocTemplate*>(::SendMessage(hList, CB_GETITEMDATA, static_cast<WPARAM>(iSel), 0));
    if (pTemplate != nullptr) {
        const UINT uiMenuResId = pTemplate->m_nIDResource;
        HINSTANCE hInst = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(MAKEINTRESOURCEW(LOWORD(uiMenuResId)), RT_MENU);
        const HMENU hMenuCurr = d->m_hmenuCurr;
        hOldMenu = TemplateMenuShared(pTemplate);
        const HMENU hNewMenu = ::LoadMenu(hInst, MAKEINTRESOURCE(LOWORD(uiMenuResId)));
        if (!hNewMenu) return;
        static_cast<CMultiDocTemplate*>(pTemplate)->m_hMenuShared = hNewMenu;
        impl__CreateFromMenu_CMFCMenuBar__UEAAXPEAUHMENU____HH_Z(d->m_pMenuBar, hNewMenu, FALSE, FALSE);
        impl__UpdateMDIChildrenMenus_CMFCMenuBar__KAXPEAVCMultiDocTemplate___Z(reinterpret_cast<CMultiDocTemplate*>(pTemplate));
        if (d->m_pParentFrame != nullptr &&
            ::SendMessage(d->m_pParentFrame->m_hWnd, impl__AFX_WM_RESETMENU__3IA, static_cast<WPARAM>(uiMenuResId), 0) != 0) {
            impl__AdjustLayout_CMFCToolBar__UEAAXXZ(pBar);
        }
        impl__SaveMenuBar_CMenuHash__QEAAHPEAUHMENU____PEAVCMFCToolBar___Z(MenuHash(), hNewMenu, pBar);
        if (hOldMenu == hMenuCurr) d->m_hmenuCurr = hNewMenu;
    } else {
        const UINT uiResId = At<UINT>(d->m_pMenuBar, kOffMenuBarDefMenuResId);
        if (uiResId != 0) {
            HINSTANCE hInst = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(MAKEINTRESOURCEW(LOWORD(uiResId)), RT_MENU);
            hOldMenu = At<HMENU>(d->m_pMenuBar, kOffMenuBarDefaultMenu);
            const HMENU hMenu = ::LoadMenu(hInst, MAKEINTRESOURCE(LOWORD(uiResId)));
            if (!hMenu) return;
            impl__CreateFromMenu_CMFCMenuBar__UEAAXPEAUHMENU____HH_Z(d->m_pMenuBar, hMenu, TRUE, FALSE);
            if (d->m_pParentFrame != nullptr &&
                ::SendMessage(d->m_pParentFrame->m_hWnd, impl__AFX_WM_RESETMENU__3IA, static_cast<WPARAM>(uiResId), 0) != 0) {
                impl__AdjustLayout_CMFCToolBar__UEAAXXZ(pBar);
            }
            if (d->m_pParentFrame) d->m_pParentFrame->m_retailPrefix.m_hMenuDefault = hMenu;
            impl__SaveMenuBar_CMenuHash__QEAAHPEAUHMENU____PEAVCMFCToolBar___Z(MenuHash(), hMenu, pBar);
            if (d->m_bIsDefaultMDIMenu) d->m_hmenuCurr = hMenu;
        }
    }

    if (d->m_pParentFrame != nullptr) {
        impl__OnUpdateFrameMenu_CFrameWnd__UEAAXPEAUHMENU_____Z(d->m_pParentFrame, d->m_hmenuCurr);
    }
    if (hOldMenu != nullptr) {
        if (!::IsMenu(hOldMenu)) {
            ThrowInvalidArg();
            return;
        }
        impl__RemoveMenu_CMenuHash__QEAAHPEAUHMENU_____Z(MenuHash(), hOldMenu);
        ::DestroyMenu(hOldMenu);
    }
    const HWND hBar = d->m_pMenuBar->GetSafeHwnd();
    if (hBar) ::InvalidateRect(hBar, nullptr, TRUE);
    ::UpdateWindow(hBar);
}

// Symbol: ?OnResetMenu@CMFCToolBarsMenuPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnResetMenu_CMFCToolBarsMenuPropertyPage__IEAAXXZ(void* pThis) {
    auto* page = D(pThis);
    auto* manager = CWinAppEx::m_pContextMenuManager;
    if (!page || !manager) return;
    if (!page->m_pContextMenu) return ThrowInvalidArg();
    CString prompt;
    if (!FormatFromResource(&prompt, kIdsResetMenuFmt, page->m_strContextMenuName.GetString())) return;
    if (impl__AfxMessageBox__YAHPEB_WII_Z(prompt.GetString(), kMbYesNoQuestion, 0) != IDYES) return;
    // The modal question may have closed the preview.
    if (!page->m_pContextMenu) return;
    HMENU root = manager->GetMenuByName(page->m_strContextMenuName.GetString(), &page->m_uiContextMenuResId);
    if (!root) {
        ::MessageBeep(static_cast<UINT>(-1));
        return;
    }
    // A reset must bypass the cached toolbar snapshot for this HMENU.
    if (!ReloadPopupItems(*page->m_pContextMenu, ::GetSubMenu(root, 0), false)) return;
    if (page->m_pParentFrame)
        ::SendMessageW(page->m_pParentFrame->GetSafeHwnd(), impl__AFX_WM_RESETCONTEXTMENU__3IA,
                       page->m_uiContextMenuResId, reinterpret_cast<LPARAM>(page->m_pContextMenu));
    page->OnSelchangeContextMenuList();
    if (page->m_pContextMenu)
        ::RedrawWindow(page->m_pContextMenu->GetSafeHwnd(), nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
}

// Symbol: ?OnSelchangeContextMenuList@CMFCToolBarsMenuPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchangeContextMenuList_CMFCToolBarsMenuPropertyPage__IEAAXXZ(void* pThis) {
    auto* page = D(pThis);
    if (!page) return;
    const HWND reset = page->m_wndResetMenuButton.GetSafeHwnd();
    ::EnableWindow(reset, FALSE);
    auto* manager = CWinAppEx::m_pContextMenuManager;
    if (!manager) return;

    page->m_uiContextMenuResId = 0;
    if (auto* previous = page->m_pContextMenu) {
        impl__SaveMenu_CMFCToolBarsMenuPropertyPage__IEAAXXZ(page);
        // Keep the new selection when the old popup calls CloseContextMenu.
        page->m_pContextMenu = nullptr;
        ::SendMessageW(previous->GetSafeHwnd(), WM_CLOSE, 0, 0);
    }
    if (::SendMessageW(page->m_wndContextMenus.GetSafeHwnd(), CB_GETCURSEL, 0, 0) <= 0) return;
    impl__UpdateData_CWnd__QEAAHH_Z(page, TRUE);
    const wchar_t* name = page->m_strContextMenuName.GetString();
    HMENU root = manager->GetMenuByName(name, &page->m_uiContextMenuResId);
    if (!root) {
        ::MessageBeep(static_cast<UINT>(-1));
        return;
    }
    HMENU menu = ::GetSubMenu(root, 0);
    if (!menu) return;
    auto preview = std::make_unique<CMFCPopupMenu>(page, name);
    preview->m_bAutoDestroy = FALSE;
    g_popupMenuStates[preview.get()].contextMenu = true;
    CFrameWnd* frame = page->GetTopLevelFrame();
    const POINT point = impl__m_ptMenuLastPos_CMFCToolBarsMenuPropertyPage__1VCPoint__A;
    if (!preview->Create(frame ? frame : page->m_pParentFrame, point.x, point.y, menu, FALSE, FALSE)) {
        impl__AfxMessageBox__YAHPEB_WII_Z(L"Can't create context menu!", 0, 0);
        return;
    }
    g_popupMenuStates[preview.get()].deleteOnClose = true;
    page->m_pContextMenu = preview.release();
    ::EnableWindow(reset, TRUE);
}

// Symbol: ?OnSelchangeMenuList@CMFCToolBarsMenuPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchangeMenuList_CMFCToolBarsMenuPropertyPage__IEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    S_MenuPage* d = D(pThis);
    impl__UpdateData_CWnd__QEAAHH_Z(Self(pThis), TRUE);
    if (d->m_pMenuBar == nullptr) return;

    if (d->m_hmenuSelected != nullptr) {
        impl__OnChangeHot_CMFCMenuBar__UEAAXH_Z(d->m_pMenuBar, -1);
        impl__SaveMenuBar_CMenuHash__QEAAHPEAUHMENU____PEAVCMFCToolBar___Z(MenuHash(), d->m_hmenuSelected, AsToolBar(d->m_pMenuBar));
    }

    const HWND hList = d->m_wndMenuesList.GetSafeHwnd();
    const int iSel = static_cast<int>(::SendMessage(hList, CB_GETCURSEL, 0, 0));
    if (iSel == CB_ERR) {
        *&d->m_strMenuDescr = L"";
        ::SendMessage(d->m_wndIcon.GetSafeHwnd(), kStmSetIcon, 0, 0);
        impl__UpdateData_CWnd__QEAAHH_Z(Self(pThis), FALSE);
        d->m_hmenuSelected = nullptr;
        return;
    }

    CDocTemplate* pTemplate = reinterpret_cast<CDocTemplate*>(::SendMessage(hList, CB_GETITEMDATA, static_cast<WPARAM>(iSel), 0));
    HMENU hMenu = nullptr;
    HICON hIcon = nullptr;
    if (pTemplate != nullptr) {
        impl__GetDocString_CDocTemplate__UEBAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__W4DocStringIndex_1__Z(
            pTemplate, &d->m_strMenuDescr, 6 /* CDocTemplate::regFileTypeName: `mov $0x6,%r8d` */);
        const WORD nID = LOWORD(pTemplate->m_nIDResource);
        HINSTANCE hInst = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(MAKEINTRESOURCEW(nID), RT_GROUP_ICON);
        hIcon = ::LoadIcon(hInst, MAKEINTRESOURCE(nID));
        if (hIcon == nullptr) hIcon = ::LoadIcon(nullptr, IDI_APPLICATION);
        hMenu = static_cast<CMultiDocTemplate*>(pTemplate)->m_hMenuShared;
        if (hMenu != nullptr && !::IsMenu(hMenu)) hMenu = nullptr;
    } else {
        if (!EnsureLoadString(&d->m_strMenuDescr, kIdsDefaultMenuDescr)) return;
        CWinThread* pThread = impl__AfxGetThread__YAPEAVCWinThread__XZ();
        CWnd* pMain = pThread != nullptr ? impl__GetMainWnd_CWinThread__UEAAPEAVCWnd__XZ(pThread) : nullptr;
        if (pMain != nullptr) hIcon = reinterpret_cast<HICON>(::GetClassLongPtr(pMain->m_hWnd, GCLP_HICON));
        hMenu = At<HMENU>(d->m_pMenuBar, kOffMenuBarDefaultMenu);
    }
    if (hMenu == nullptr) {
        ThrowInvalidArg();
        return;
    }
    impl__CreateFromMenu_CMFCMenuBar__UEAAXPEAUHMENU____HH_Z(d->m_pMenuBar, hMenu, FALSE, FALSE);
    ::SendMessage(d->m_wndIcon.GetSafeHwnd(), kStmSetIcon, reinterpret_cast<WPARAM>(hIcon), 0);
    d->m_hmenuSelected = hMenu;
    impl__UpdateData_CWnd__QEAAHH_Z(Self(pThis), FALSE);
}

// Symbol: ?SaveMenu@CMFCToolBarsMenuPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__SaveMenu_CMFCToolBarsMenuPropertyPage__IEAAXXZ(void* pThis) {
    auto* page = D(pThis);
    if (!page || !page->m_pContextMenu) return;
    auto& popup = *page->m_pContextMenu;
    RECT rect{};
    if (::GetWindowRect(popup.GetSafeHwnd(), &rect))
        impl__m_ptMenuLastPos_CMFCToolBarsMenuPropertyPage__1VCPoint__A = {rect.left, rect.top};
    MenuHash()->SaveMenuBar(popup.m_hMenu, &popup.m_wndMenuBar);
}

// Symbol: ?SelectMenu@CMFCToolBarsMenuPropertyPage@@QEAAHPEAVCDocTemplate@@H@Z
extern "C" int MS_ABI impl__SelectMenu_CMFCToolBarsMenuPropertyPage__QEAAHPEAVCDocTemplate__H_Z(void* pThis, CDocTemplate* pTemplate, int bSaveCurr) {
    if (pThis == nullptr) return FALSE;
    S_MenuPage* d = D(pThis);
    for (int i = 0; i < static_cast<int>(::SendMessage(d->m_wndMenuesList.GetSafeHwnd(), CB_GETCOUNT, 0, 0)); ++i) {
        if (reinterpret_cast<CDocTemplate*>(::SendMessage(d->m_wndMenuesList.GetSafeHwnd(), CB_GETITEMDATA, static_cast<WPARAM>(i), 0)) != pTemplate)
            continue;
        if (!bSaveCurr) d->m_hmenuSelected = nullptr;
        if (d->m_pMenuBar != nullptr) d->m_hmenuCurr = At<HMENU>(d->m_pMenuBar, kOffMenuBarHMenu);
        ::SendMessage(d->m_wndMenuesList.GetSafeHwnd(), CB_SETCURSEL, static_cast<WPARAM>(i), 0);
        impl__OnSelchangeMenuList_CMFCToolBarsMenuPropertyPage__IEAAXXZ(pThis);
        return TRUE;
    }
    return FALSE;
}

// Symbol: ?m_ptMenuLastPos@CMFCToolBarsMenuPropertyPage@@1VCPoint@@A
extern "C" POINT impl__m_ptMenuLastPos_CMFCToolBarsMenuPropertyPage__1VCPoint__A = {100, 100};

void CMFCToolBarsMenuPropertyPage::DoDataExchange(CDataExchange* dx) {
    impl__DoDataExchange_CMFCToolBarsMenuPropertyPage__MEAAXPEAVCDataExchange___Z(this, dx);
}
BOOL CMFCToolBarsMenuPropertyPage::OnInitDialog() {
    return impl__OnInitDialog_CMFCToolBarsMenuPropertyPage__MEAAHXZ(this);
}
void CMFCToolBarsMenuPropertyPage::OnDestroy() {
    impl__OnDestroy_CMFCToolBarsMenuPropertyPage__IEAAXXZ(this);
}
void CMFCToolBarsMenuPropertyPage::OnSelchangeMenuList() {
    impl__OnSelchangeMenuList_CMFCToolBarsMenuPropertyPage__IEAAXXZ(this);
}
void CMFCToolBarsMenuPropertyPage::OnSelchangeContextMenuList() {
    impl__OnSelchangeContextMenuList_CMFCToolBarsMenuPropertyPage__IEAAXXZ(this);
}
void CMFCToolBarsMenuPropertyPage::OnResetMenu() {
    impl__OnResetMenu_CMFCToolBarsMenuPropertyPage__IEAAXXZ(this);
}
void CMFCToolBarsMenuPropertyPage::OnResetFrameMenu() {
    impl__OnResetFrameMenu_CMFCToolBarsMenuPropertyPage__IEAAXXZ(this);
}
