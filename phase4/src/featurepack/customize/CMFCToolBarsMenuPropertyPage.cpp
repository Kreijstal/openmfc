// CMFCToolBarsMenuPropertyPage — Menu tab of the toolbar customization sheet.
#include "detail/MfccoreSupport.h"
#include "detail/FrameImplSupport.h"

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <memory>
#include <new>
#include <vector>
#include "detail/MessageMapEntries.h"
#include "detail/VirtualCall.h"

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

extern UINT OpenMfcCustomizeFlags(CWnd* sheet);                                                                   // CMFCToolBarsCustomizeDialog.cpp
extern "C" CMenuHash impl__afxMenuHash__3VCMenuHash__A;
extern "C" std::uint32_t impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A;
extern "C" std::int32_t  impl__m_bMenuShadows_CMFCMenuBar__1HA;                         // featurepack/menu/StaticData.cpp
extern "C" POINT impl__m_ptMenuLastPos_CMFCToolBarsMenuPropertyPage__1VCPoint__A;       // defined at the end of this file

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

    void ShowSelectedMenu();
    void FillMenuList();
    void FillContextMenuList();
    void FillAnimationList();

    CStatic m_wndMenuAnimationsLabel, m_wndContextHint, m_wndContextMenuCaption, m_wndIcon;
    CButton m_wndMenuShadows, m_wndContextFrame, m_wndResetMenuButton;
    CComboBox m_wndMenuAnimations, m_wndContextMenus, m_wndMenuesList;
    CString m_strMenuDescr, m_strContextMenuName, m_strMenuName;
    int            m_iMenuAnimationType;
    int            m_bMenuShadows;
    CMFCMenuBar*   m_pMenuBar;
    CMFCPopupMenu* m_pContextMenu;
    CFrameWnd*     m_pParentFrame;
    HMENU          m_hmenuCurr;
    HMENU          m_hmenuSelected;
    UINT           m_uiContextMenuResId;
    int            m_bIsDefaultMDIMenu;
    int            m_bAutoSet;
};
namespace {
using S_MenuPage = CMFCToolBarsMenuPropertyPage;

// Identifiers of afxribbonres.h
enum : int {
    PageTemplate = 16134,          // IDD_AFXBARRES_PROPPAGE3
    MenuDescription = 16506,       // IDC_AFXBARRES_MENU_DESCRIPTION
    TemplateIcon = 16507,          // IDC_AFXBARRES_TEMPL_ICON
    ContextMenuCaption = 16508,    // IDC_AFXBARRES_CONTEXT_MENU_CAPTION
    ContextHint = 16519,           // IDC_AFXBARRES_CONTEXT_HINT
    ContextFrame = 16520,          // IDC_AFXBARRES_CONTEXT_FRAME
    MenuAnimationLabel = 16543,    // IDC_AFXBARRES_MENU_ANIMATION_LABEL
    MenuList = 16621,              // IDC_AFXBARRES_MENU_LIST
    ContextMenuList = 16622,       // IDC_AFXBARRES_CONTEXT_MENU_LIST
    ResetMenuButton = 16623,       // IDC_AFXBARRES_RESET_MENU
    ResetFrameMenuButton = 16624,  // IDC_AFXBARRES_RESET_FRAME_MENU
    MenuAnimation = 16625,         // IDC_AFXBARRES_MENU_ANIMATION
    MenuShadows = 16626,           // IDC_AFXBARRES_MENU_SHADOWS

    NoMenuBarText = 16007,         // IDS_AFXBARRES_NO_MENUBAR
    DefaultMenuText = 16106,       // IDS_AFXBARRES_DEFUALT_MENU
    DefaultMenuDescription = 16107,   // IDS_AFXBARRES_DEFAULT_MENU_DESCR
    NoContextMenuText = 16108,     // IDS_AFXBARRES_NO_CONTEXT
    ResetMenuQuestion = 16113,     // IDS_AFXBARRES_RESET_MENU_FMT
    FirstAnimationText = 17110,    // IDS_AFXBARRES_MENU_ANIMATION_NONE
    LastAnimationText = 17114,     // IDS_AFXBARRES_MENU_ANIMATION_DEFAULT

    FileNewName = 2, RegFileTypeName = 6,   // CDocTemplate::DocStringIndex
};
constexpr std::uint32_t kSystemDefaultAnimation = 999;   // CMFCPopupMenu::SYSTEM_DEFAULT_ANIMATION
constexpr UINT kMbYesNoQuestion = MB_YESNO | MB_ICONQUESTION;
constexpr UINT kCustomizeMenuShadows = 0x0001;           // AFX_CUSTOMIZE_MENU_SHADOWS
constexpr UINT kCustomizeMenuAnimations = 0x0004;        // AFX_CUSTOMIZE_MENU_ANIMATIONS

inline S_MenuPage* D(void* p) { return static_cast<S_MenuPage*>(p); }
inline CWnd* Self(void* p) { return static_cast<CWnd*>(p); }

inline CMenuHash* MenuHash() { return &impl__afxMenuHash__3VCMenuHash__A; }
inline CMFCToolBar* AsToolBar(CMFCMenuBar* p) { return reinterpret_cast<CMFCToolBar*>(p); }

[[noreturn]] void ThrowInvalidArg() {
    impl__AfxThrowInvalidArgException__YAXXZ();
    __assume(0);
}

CString ResourceText(UINT id) {
    CString text;
    const auto module = static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(id));
    if (!module || !impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHPEAUHINSTANCE____I_Z(&text, module, id))
        ThrowInvalidArg();
    return text;
}

int Append(CComboBox& list, const wchar_t* text, const void* data = nullptr) {
    const HWND window = list.GetSafeHwnd();
    const int index = static_cast<int>(::SendMessageW(window, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(text)));
    if (index >= 0) ::SendMessageW(window, CB_SETITEMDATA, index, reinterpret_cast<LPARAM>(data));
    return index;
}

// The menu bar of the program; a program has only one.
CMFCMenuBar* FindMenuBar() {
    const auto* bars = impl__GetAllToolbars_CMFCToolBar__SAAEBVCObList__XZ();
    for (auto position = bars->GetHeadPosition(); position.pNode;) {
        CObject* bar = bars->GetNext(position);
        if (!bar || !bar->IsKindOf(impl__GetThisClass_CMFCMenuBar__SAPEAUCRuntimeClass__XZ())) continue;
        auto* menuBar = static_cast<CMFCMenuBar*>(bar);
        if (::IsWindow(menuBar->GetSafeHwnd())) return menuBar;
    }
    return nullptr;
}

// The icon belongs to the resources and is not destroyed.
HICON DocumentIcon(const CDocTemplate* type) {
    HICON icon = nullptr;
    if (type) {
        const wchar_t* name = MAKEINTRESOURCEW(LOWORD(type->m_nIDResource));
        icon = ::LoadIconW(impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_GROUP_ICON), name);
    }
    return icon ? icon : ::LoadIconW(nullptr, IDI_APPLICATION);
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
    : CPropertyPage(static_cast<UINT>(PageTemplate)),
      m_iMenuAnimationType(static_cast<int>(impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A)),
      m_bMenuShadows(impl__m_bMenuShadows_CMFCMenuBar__1HA), m_pMenuBar(nullptr),
      m_pContextMenu(nullptr), m_pParentFrame(frame), m_hmenuCurr(nullptr), m_hmenuSelected(nullptr),
      m_uiContextMenuResId(0), m_bIsDefaultMDIMenu(FALSE), m_bAutoSet(autoSet) {}

CMFCToolBarsMenuPropertyPage::~CMFCToolBarsMenuPropertyPage() {
    // A page removed before its dialog is destroyed may still own a preview.
    if (m_pContextMenu) m_pContextMenu->CloseMenu();
    if (m_pMenuBar && m_pMenuBar->m_pMenuPage == this) m_pMenuBar->m_pMenuPage = nullptr;
}

OPENMFC_BEGIN_MESSAGE_MAP(CMFCToolBarsMenuPropertyPage, CPropertyPage)
    ON_WM_DESTROY()
    ON_CONTROL(CBN_SELCHANGE, MenuList, &CMFCToolBarsMenuPropertyPage::OnSelchangeMenuList)
    ON_CONTROL(CBN_SELCHANGE, ContextMenuList, &CMFCToolBarsMenuPropertyPage::OnSelchangeContextMenuList)
    ON_CONTROL(BN_CLICKED, ResetMenuButton, &CMFCToolBarsMenuPropertyPage::OnResetMenu)
    ON_CONTROL(BN_CLICKED, ResetFrameMenuButton, &CMFCToolBarsMenuPropertyPage::OnResetFrameMenu)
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
extern "C" void MS_ABI impl__CloseContextMenu_CMFCToolBarsMenuPropertyPage__QEAAXPEAVCMFCPopupMenu___Z(void* pThis, void* pMenu) {
    auto* page = D(pThis);
    if (!page || !page->m_pContextMenu) return;
    if (pMenu != page->m_pContextMenu) ThrowInvalidArg();
    impl__SaveMenu_CMFCToolBarsMenuPropertyPage__IEAAXXZ(page);
    page->m_pContextMenu = nullptr;
    page->m_uiContextMenuResId = 0;
    page->m_wndContextMenus.SetCurSel(0);
    page->m_wndResetMenuButton.EnableWindow(FALSE);
}

// Symbol: ?CreateObject@CMFCToolBarsMenuPropertyPage@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCToolBarsMenuPropertyPage__SAPEAVCObject__XZ() {
    return new CMFCToolBarsMenuPropertyPage(nullptr, FALSE);
}

// Symbol: ?DoDataExchange@CMFCToolBarsMenuPropertyPage@@MEAAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DoDataExchange_CMFCToolBarsMenuPropertyPage__MEAAXPEAVCDataExchange___Z(void* pThis, void* pDX) {
    if (pThis == nullptr) return;
    S_MenuPage* d = D(pThis);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, MenuAnimationLabel, &d->m_wndMenuAnimationsLabel);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, MenuAnimation, &d->m_wndMenuAnimations);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, MenuShadows, &d->m_wndMenuShadows);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, ContextFrame, &d->m_wndContextFrame);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, ContextHint, &d->m_wndContextHint);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, ResetMenuButton, &d->m_wndResetMenuButton);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, ContextMenuCaption, &d->m_wndContextMenuCaption);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, ContextMenuList, &d->m_wndContextMenus);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, TemplateIcon, &d->m_wndIcon);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, MenuList, &d->m_wndMenuesList);
    impl__DDX_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(pDX, MenuDescription, &d->m_strMenuDescr);
    impl__DDX_CBString__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(pDX, ContextMenuList, &d->m_strContextMenuName);
    impl__DDX_CBString__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(pDX, MenuList, &d->m_strMenuName);
    impl__DDX_CBIndex__YAXPEAVCDataExchange__HAEAH_Z(pDX, MenuAnimation, &d->m_iMenuAnimationType);
    impl__DDX_Check__YAXPEAVCDataExchange__HAEAH_Z(pDX, MenuShadows, &d->m_bMenuShadows);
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
            openmfc::detail::Virtual<238>(impl__OnChangeHot_CMFCMenuBar__UEAAXH_Z)(d->m_pMenuBar, -1);
            impl__SaveMenuBar_CMenuHash__QEAAHPEAUHMENU____PEAVCMFCToolBar___Z(MenuHash(), d->m_hmenuSelected, AsToolBar(d->m_pMenuBar));
        }
        if (d->m_hmenuCurr != nullptr) {
            openmfc::detail::frame::SetMenuBarContents(d->m_pMenuBar, d->m_hmenuCurr, FALSE, FALSE);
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
    return pThis ? D(pThis)->CMFCToolBarsMenuPropertyPage::OnInitDialog() : FALSE;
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
        if (!FormatFromResource(&strPrompt, ResetMenuQuestion, d->m_strMenuName.GetString())) return;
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
        openmfc::detail::frame::SetMenuBarContents(d->m_pMenuBar, hNewMenu, FALSE, FALSE);
        impl__UpdateMDIChildrenMenus_CMFCMenuBar__KAXPEAVCMultiDocTemplate___Z(reinterpret_cast<CMultiDocTemplate*>(pTemplate));
        if (d->m_pParentFrame != nullptr &&
            ::SendMessage(d->m_pParentFrame->m_hWnd, impl__AFX_WM_RESETMENU__3IA, static_cast<WPARAM>(uiMenuResId), 0) != 0) {
            openmfc::detail::Virtual<133>(impl__AdjustLayout_CMFCToolBar__UEAAXXZ)(pBar);
        }
        impl__SaveMenuBar_CMenuHash__QEAAHPEAUHMENU____PEAVCMFCToolBar___Z(MenuHash(), hNewMenu, pBar);
        if (hOldMenu == hMenuCurr) d->m_hmenuCurr = hNewMenu;
    } else {
        const UINT uiResId = d->m_pMenuBar->m_uiDefMenuResId;
        if (uiResId != 0) {
            HINSTANCE hInst = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(MAKEINTRESOURCEW(LOWORD(uiResId)), RT_MENU);
            hOldMenu = d->m_pMenuBar->m_hDefaultMenu;
            const HMENU hMenu = ::LoadMenu(hInst, MAKEINTRESOURCE(LOWORD(uiResId)));
            if (!hMenu) return;
            openmfc::detail::frame::SetMenuBarContents(d->m_pMenuBar, hMenu, TRUE, FALSE);
            if (d->m_pParentFrame != nullptr &&
                ::SendMessage(d->m_pParentFrame->m_hWnd, impl__AFX_WM_RESETMENU__3IA, static_cast<WPARAM>(uiResId), 0) != 0) {
                openmfc::detail::Virtual<133>(impl__AdjustLayout_CMFCToolBar__UEAAXXZ)(pBar);
            }
            openmfc::detail::frame::ReplaceDefaultMenu(d->m_pMenuBar, hMenu);
            if (d->m_pParentFrame) d->m_pParentFrame->m_retailPrefix.m_hMenuDefault = hMenu;
            impl__SaveMenuBar_CMenuHash__QEAAHPEAUHMENU____PEAVCMFCToolBar___Z(MenuHash(), hMenu, pBar);
            if (d->m_bIsDefaultMDIMenu) d->m_hmenuCurr = hMenu;
        }
    }

    if (d->m_pParentFrame != nullptr) {
        openmfc::detail::Virtual<108>(impl__OnUpdateFrameMenu_CFrameWnd__UEAAXPEAUHMENU_____Z)(d->m_pParentFrame, d->m_hmenuCurr);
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
    if (!FormatFromResource(&prompt, ResetMenuQuestion, page->m_strContextMenuName.GetString())) return;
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
    if (pThis) D(pThis)->OnSelchangeMenuList();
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
        if (d->m_pMenuBar != nullptr) d->m_hmenuCurr = d->m_pMenuBar->m_hMenu;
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
// Without the option, the list has only the menu that is shown without a document.
void CMFCToolBarsMenuPropertyPage::FillMenuList() {
    CWinApp* app = impl__AfxGetApp__YAPEAVCWinApp__XZ();
    if (m_bAutoSet && app) {
        std::vector<UINT> known;
        for (void* position = impl__GetFirstDocTemplatePosition_CWinApp__QEBAPEAU__POSITION__XZ(app); position;) {
            auto* type = impl__GetNextDocTemplate_CWinApp__QEBAPEAVCDocTemplate__AEAPEAU__POSITION___Z(app, &position);
            if (!type || !type->IsKindOf(impl__GetThisClass_CMultiDocTemplate__SAPEAUCRuntimeClass__XZ()) || !TemplateMenuShared(type)) continue;
            // Types with the same resources share a menu.
            if (std::find(known.begin(), known.end(), type->m_nIDResource) != known.end()) continue;
            known.push_back(type->m_nIDResource);
            CString name;
            type->GetDocString(name, FileNewName);
            const int index = Append(m_wndMenuesList, name.GetString(), type);
            if (TemplateMenuShared(type) == m_hmenuCurr) {
                m_wndMenuesList.SetCurSel(index);
                m_bIsDefaultMDIMenu = FALSE;
            }
        }
    }
    if (m_pMenuBar->m_hDefaultMenu) {
        const int index = Append(m_wndMenuesList, ResourceText(DefaultMenuText).GetString());
        if (m_bIsDefaultMDIMenu) m_wndMenuesList.SetCurSel(index);
    }
}

void CMFCToolBarsMenuPropertyPage::FillContextMenuList() {
    auto* manager = CWinAppEx::m_pContextMenuManager;
    if (!manager) {
        m_wndContextMenus.EnableWindow(FALSE);
        m_wndContextMenuCaption.EnableWindow(FALSE);
        return;
    }
    CStringList names;
    impl__GetMenuNames_CContextMenuManager__QEBAXAEAVCStringList___Z(manager, &names);
    while (!names.IsEmpty()) Append(m_wndContextMenus, names.RemoveHead().GetString());
    // "No menu" stays the first entry of the sorted list.
    m_wndContextMenus.InsertString(0, ResourceText(NoContextMenuText).GetString());
    m_wndContextMenus.SetCurSel(0);
    m_wndContextMenus.EnableWindow(TRUE);
    m_wndContextMenuCaption.EnableWindow(TRUE);
}

void CMFCToolBarsMenuPropertyPage::FillAnimationList() {
    for (UINT id = FirstAnimationText; id <= LastAnimationText; ++id)
        Append(m_wndMenuAnimations, ResourceText(id).GetString());
    const int last = m_wndMenuAnimations.GetCount() - 1;
    if (m_iMenuAnimationType == static_cast<int>(kSystemDefaultAnimation)) m_iMenuAnimationType = last;
}

BOOL CMFCToolBarsMenuPropertyPage::OnInitDialog() {
    CPropertyPage::OnInitDialog();

    m_pMenuBar = FindMenuBar();
    m_wndMenuesList.EnableWindow(m_pMenuBar != nullptr);
    GetDlgItem(ResetFrameMenuButton)->EnableWindow(m_pMenuBar != nullptr);
    if (m_pMenuBar) {
        openmfc::detail::Virtual<238>(impl__OnChangeHot_CMFCMenuBar__UEAAXH_Z)(m_pMenuBar, -1);
        m_pMenuBar->m_pMenuPage = this;
        m_hmenuCurr = m_hmenuSelected = m_pMenuBar->m_hMenu;
        m_bIsDefaultMDIMenu = TRUE;
        FillMenuList();
    } else {
        m_strMenuDescr = ResourceText(NoMenuBarText);
    }
    FillContextMenuList();
    if (!m_pMenuBar) {
        SetDlgItemText(MenuDescription, m_strMenuDescr.GetString());
        m_wndMenuShadows.SetCheck(m_bMenuShadows ? BST_CHECKED : BST_UNCHECKED);
        return TRUE;
    }
    FillAnimationList();

    const UINT flags = OpenMfcCustomizeFlags(GetParent());
    if (!(flags & kCustomizeMenuAnimations)) {
        m_wndMenuAnimations.ShowWindow(SW_HIDE);
        m_wndMenuAnimationsLabel.ShowWindow(SW_HIDE);
    }
    if (!(flags & kCustomizeMenuShadows)) m_wndMenuShadows.ShowWindow(SW_HIDE);

    ::SendMessageW(m_wndMenuAnimations.GetSafeHwnd(), CB_SETCURSEL, m_iMenuAnimationType, 0);
    m_wndMenuShadows.SetCheck(m_bMenuShadows ? BST_CHECKED : BST_UNCHECKED);
    ShowSelectedMenu();
    return TRUE;
}
void CMFCToolBarsMenuPropertyPage::OnDestroy() {
    impl__OnDestroy_CMFCToolBarsMenuPropertyPage__IEAAXXZ(this);
}
void CMFCToolBarsMenuPropertyPage::OnSelchangeMenuList() {
    UpdateData(TRUE);
    if (m_pMenuBar) ShowSelectedMenu();
}

void CMFCToolBarsMenuPropertyPage::ShowSelectedMenu() {
    // The changes of the user are kept with the menu that the bar shows.
    if (m_hmenuSelected) {
        openmfc::detail::Virtual<238>(impl__OnChangeHot_CMFCMenuBar__UEAAXH_Z)(m_pMenuBar, -1);
        MenuHash()->SaveMenuBar(m_hmenuSelected, AsToolBar(m_pMenuBar));
    }

    const int index = m_wndMenuesList.GetCurSel();
    if (index < 0) {
        m_strMenuDescr.Empty();
        m_hmenuSelected = nullptr;
        m_wndIcon.SetIcon(nullptr);
    } else {
        const auto* type = reinterpret_cast<const CDocTemplate*>(m_wndMenuesList.GetItemData(index));
        if (type) type->GetDocString(m_strMenuDescr, RegFileTypeName);
        else m_strMenuDescr = ResourceText(DefaultMenuDescription);
        m_hmenuSelected = type ? TemplateMenuShared(type) : m_pMenuBar->m_hDefaultMenu;
        m_wndIcon.SetIcon(DocumentIcon(type));
        openmfc::detail::frame::SetMenuBarContents(m_pMenuBar, m_hmenuSelected, FALSE, FALSE);
        m_wndMenuesList.GetLBText(index, m_strMenuName);
    }
    SetDlgItemText(MenuDescription, m_strMenuDescr.GetString());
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
