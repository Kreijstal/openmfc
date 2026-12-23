// CMFCToolBarMenuButton — OpenMFC implementation.
// Sources: cbarcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MenuFrame.h"
#include "detail/MfccoreSupport.h"
#include "detail/CMFCCustomizeButtonSupport.h"
#include "detail/CMFCColorButtonSupport.h"
#include "detail/MenuTearOffSupport.h"

#include <cstddef>
#include <cstring>
#include <cwchar>
#include "detail/VirtualCall.h"

extern "C" int impl__m_bAlwaysCallOwnerDraw_CMFCToolBarMenuButton__2HA;

namespace {
// AFX_GLOBAL_DATA: the one-time init gate at +0 and m_sizeSmallIcon at +0x1a0/+0x1a4
// (pinned in core/runtime/AFX_GLOBAL_DATA.cpp).
constexpr std::size_t kGdInitGate        = 0x000;
constexpr std::size_t kGdSizeSmallIconCx = 0x1a0;
constexpr std::size_t kGdSizeSmallIconCy = 0x1a4;

static_assert(offsetof(CMFCToolBarButton, m_bText) == 0x0c, "CMFCToolBarButton::m_bText @0x0c");
static_assert(offsetof(CMFCToolBarButton, m_bImage) == 0x10, "CMFCToolBarButton::m_bImage @0x10");
static_assert(offsetof(CMFCToolBarButton, m_nID) == 0x24, "CMFCToolBarButton::m_nID @0x24");
static_assert(offsetof(CMFCToolBarButton, m_nStyle) == 0x28, "CMFCToolBarButton::m_nStyle @0x28");
static_assert(offsetof(CMFCToolBarButton, m_rect) == 0x68, "CMFCToolBarButton::m_rect @0x68");
static_assert(offsetof(CMFCToolBarButton, m_pWndParent) == 0x80, "CMFCToolBarButton::m_pWndParent @0x80");
static_assert(offsetof(CDC, m_hDC) == 0x08, "CDC::m_hDC @0x08");
static_assert(offsetof(CAccessibilityData, m_strAccHelp) == 0x20 &&
              offsetof(CAccessibilityData, m_strAccDefAction) == 0x28 &&
              offsetof(CAccessibilityData, m_nAccRole) == 0x30 &&
              offsetof(CAccessibilityData, m_bAccState) == 0x34, "retail CAccessibilityData offsets");

template <class T> inline T MbGet(const void* p, std::size_t off) {
    T v;
    std::memcpy(&v, static_cast<const unsigned char*>(p) + off, sizeof v);
    return v;
}
} // namespace

// ---------------------------------------------------------------------------
// Cross-file thunks (C++ methods exist only as these; see BRIEFING section 1).
// Parameter lists are the ones the mangled names describe.
// ---------------------------------------------------------------------------
//   core/runtime/CObject.cpp
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject* pThis, const CRuntimeClass* pClass);
//   core/runtime/CRuntimeClass.cpp
extern "C" int MS_ABI impl__IsDerivedFrom_CRuntimeClass__QEBAHPEBU1__Z(const CRuntimeClass* pThis, const CRuntimeClass* pBaseClass);
//   core/window/CWnd.cpp
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
//   RTTI getters (featurepack/menu/RuntimeClasses.cpp, featurepack/toolbar/RuntimeClasses.cpp,
//   featurepack/ribbon/RuntimeClasses.cpp, featurepack/visualmanager/*)
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCMenuBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCPopupMenuBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCPopupMenu__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarMenuButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonGalleryMenuButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerOfficeXP__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerOffice2003__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerOffice2007__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerVS2005__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerVS2008__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerWindows__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerWindows7__SAPEAUCRuntimeClass__XZ();
//   featurepack/toolbar/CMFCToolBarButton.cpp -- the base-class bodies retail calls
//   non-virtually.
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarButton__UEAAXAEBV1__Z(void*, const CMFCToolBarButton*);
extern "C" void MS_ABI impl__ResetImageToDefault_CMFCToolBarButton__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCToolBarButton__UEAAXPEAVCWnd___Z(CMFCToolBarButton* pThis, CWnd* pWndParent);
extern "C" int MS_ABI impl__OnDrawOnCustomizeList_CMFCToolBarButton__UEAAHPEAVCDC__AEBVCRect__H_Z(
    CMFCToolBarButton* pThis, CDC* pDC, const CRect* pRect, int bSelected);
extern "C" int MS_ABI impl__SetACCData_CMFCToolBarButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCToolBarButton* pThis, CWnd* pParent, CAccessibilityData* pData);
//   featurepack/toolbar/CMFCToolBar.cpp / featurepack/controls/CMFCReBar.cpp:
//   static CSize getters; the hidden CSize slot arrives in RCX and comes back in RAX.
extern "C" CSize* MS_ABI impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(CSize* pRet);
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize* pRet);
//   featurepack/menu/CMFCPopupMenu.cpp
extern "C" void MS_ABI impl__SaveState_CMFCPopupMenu__UEAAXXZ(void* pThis);
//   featurepack/visualmanager/Thunks.cpp (dispatches on the C++ manager object)
extern "C" void MS_ABI impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManager__UEAAXPEAVCDC__VCRect__H_Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, int bSelected);
//   core/runtime/AFX_GLOBAL_DATA.cpp
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
//   core/runtime/StaticData.cpp: ?m_pRTIDefault@CMFCVisualManager@@1PEAUCRuntimeClass@@EA
//   (?m_pVisManager@CMFCVisualManager@@1PEAV1@EA is declared by detail/MfccoreSupport.h)
extern "C" void* impl__m_pRTIDefault_CMFCVisualManager__1PEAUCRuntimeClass__EA;

// Exports of this file that other bodies here call directly.  Retail calls
// GetImageRect non-virtually from SetRadio (direct call to 0x175ea0, mfc140u), but
// dispatches the per-command ResetImageToDefault VIRTUALLY (vslot +0x130); the
// direct recursive call below is a documented deviation -- see ResetImageToDefault.
extern "C" void MS_ABI impl__GetImageRect_CMFCToolBarMenuButton__QEAAXAEAVCRect___Z(CMFCToolBarMenuButton* pThis, CRect* pRectImage);
extern "C" void MS_ABI impl__ResetImageToDefault_CMFCToolBarMenuButton__UEAAXXZ(CMFCToolBarMenuButton* pThis);

namespace {
// Retail's inlined AFX_GLOBAL_DATA gate: if (afxGlobalData.<+0> == 0) { Initialize(); <+0> = 1; }
inline void MbEnsureGlobalData() {
    unsigned char* gd = impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if (MbGet<int>(gd, kGdInitGate) == 0) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(gd);
        const int one = 1;
        std::memcpy(gd + kGdInitGate, &one, sizeof one);
    }
}

inline bool MbIsKindOf(const void* p, CRuntimeClass* pClass) {
    return p != nullptr && pClass != nullptr &&
           impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(static_cast<const CObject*>(p), pClass) != 0;
}

// CMFCVisualManager::GetMenuImageMargin() is visual-manager vtable slot 185
// (+0x5c8), an inline virtual that is not exported, so it cannot be called here.
// Its retail bodies are `{ return 2; }` in CMFCVisualManager (afxvisualmanager.h:513)
// and `{ return 3; }` in CMFCVisualManagerOfficeXP (afxvisualmanagerofficexp.h:93),
// and every other stock manager (Office2003/2007, VS2005/2008, Windows, Windows7)
// derives from OfficeXP without overriding it.  OpenMFC's descriptors for those
// classes do not chain through OfficeXP, so each is tested explicitly.
// DEVIATIONS: (1) an override in a client-derived manager is not honoured;
// (2) retail's inlined GetInstance() CREATES the manager when
// ?m_pVisManager@ is NULL (from ?m_pRTIDefault@, or a plain CMFCVisualManager);
// this helper does not create it but answers for the class that would be created.
inline BOOL MbIsXPFamily(const CRuntimeClass* pClass, const void* pObject) {
    CRuntimeClass* const family[] = {
        impl__GetThisClass_CMFCVisualManagerOfficeXP__SAPEAUCRuntimeClass__XZ(),
        impl__GetThisClass_CMFCVisualManagerOffice2003__SAPEAUCRuntimeClass__XZ(),
        impl__GetThisClass_CMFCVisualManagerOffice2007__SAPEAUCRuntimeClass__XZ(),
        impl__GetThisClass_CMFCVisualManagerVS2005__SAPEAUCRuntimeClass__XZ(),
        impl__GetThisClass_CMFCVisualManagerVS2008__SAPEAUCRuntimeClass__XZ(),
        impl__GetThisClass_CMFCVisualManagerWindows__SAPEAUCRuntimeClass__XZ(),
        impl__GetThisClass_CMFCVisualManagerWindows7__SAPEAUCRuntimeClass__XZ(),
    };
    for (CRuntimeClass* c : family) {
        if (c == nullptr) continue;
        if (pObject != nullptr) {
            if (MbIsKindOf(pObject, c)) return TRUE;
        } else if (pClass != nullptr &&
                   impl__IsDerivedFrom_CRuntimeClass__QEBAHPEBU1__Z(pClass, c) != 0) {
            return TRUE;
        }
    }
    return FALSE;
}
inline int MbMenuImageMargin() {
    const void* pVM = impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA;
    if (pVM != nullptr) return MbIsXPFamily(nullptr, pVM) ? 3 : 2;
    const CRuntimeClass* pDefault =
        static_cast<const CRuntimeClass*>(impl__m_pRTIDefault_CMFCVisualManager__1PEAUCRuntimeClass__EA);
    return (pDefault != nullptr && MbIsXPFamily(pDefault, nullptr)) ? 3 : 2;
}
} // namespace


// Symbol: ?Initialize@CMFCToolBarMenuButton@@IEAAXIPEAUHMENU__@@HPEB_WH@Z
extern "C" void MS_ABI impl__Initialize_CMFCToolBarMenuButton__IEAAXIPEAUHMENU____HPEB_WH_Z(
    CMFCToolBarMenuButton* button, UINT id, HMENU menu, int image, const wchar_t* text, BOOL user) {
    if (button) button->Initialize(id, menu, image, text, user);
}
// Symbol: ??0CMFCToolBarMenuButton@@QEAA@AEBV0@@Z
extern "C" void* MS_ABI impl___0CMFCToolBarMenuButton__QEAA_AEBV0__Z(void* pThis, const CMFCToolBarMenuButton* pSrc) {
    return new (pThis) CMFCToolBarMenuButton(*pSrc);
}
// Symbol: ?Initialize@CMFCToolBarMenuButton@@IEAAXXZ
extern "C" void MS_ABI impl__Initialize_CMFCToolBarMenuButton__IEAAXXZ(CMFCToolBarMenuButton* pThis) {
    if (pThis) pThis->Initialize();
}
// Symbol: ?CreateFromMenu@CMFCToolBarMenuButton@@UEAAXPEAUHMENU__@@@Z
extern "C" void MS_ABI impl__CreateFromMenu_CMFCToolBarMenuButton__UEAAXPEAUHMENU_____Z(CMFCToolBarMenuButton* pThis, HMENU hMenu) {
    if (pThis) pThis->CMFCToolBarMenuButton::CreateFromMenu(hMenu);
}
// Symbol: ?CreateMenu@CMFCToolBarMenuButton@@UEBAPEAUHMENU__@@XZ
extern "C" HMENU MS_ABI impl__CreateMenu_CMFCToolBarMenuButton__UEBAPEAUHMENU____XZ(const CMFCToolBarMenuButton* pThis) {
    return pThis ? pThis->CMFCToolBarMenuButton::CreateMenu() : nullptr;
}
// Symbol: ?CopyFrom@CMFCToolBarMenuButton@@UEAAXAEBVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarMenuButton__UEAAXAEBVCMFCToolBarButton___Z(CMFCToolBarMenuButton* pThis, const CMFCToolBarButton* pSrc) {
    if (pThis && pSrc) pThis->CMFCToolBarMenuButton::CopyFrom(*pSrc);
}
// Symbol: ?CompareWith@CMFCToolBarMenuButton@@UEBAHAEBVCMFCToolBarButton@@@Z
extern "C" int MS_ABI impl__CompareWith_CMFCToolBarMenuButton__UEBAHAEBVCMFCToolBarButton___Z(const CMFCToolBarMenuButton* pThis, const CMFCToolBarButton* pOther) {
    return (pThis && pOther) ? pThis->CMFCToolBarMenuButton::CompareWith(*pOther) : 0;
}
IMPLEMENT_SERIAL(CMFCToolBarMenuButton, CMFCToolBarButton, VERSIONABLE_SCHEMA | 1)

namespace {
using MenuCommand = std::unique_ptr<CMFCToolBarButton>;

void ReleaseCommands(CMFCToolBarMenuButton& button) {
    while (!button.m_listCommands.IsEmpty()) delete button.m_listCommands.RemoveHead();
    auto state = g_menuButtonStates.find(&button);
    if (state != g_menuButtonStates.end()) state->second.ownedMenu.reset();
}

void ReplaceCommands(CMFCToolBarMenuButton& button, std::vector<MenuCommand>& commands) {
    ReleaseCommands(button);
    for (auto& command : commands) {
        button.m_listCommands.AddTail(command.get());
        command.release();
    }
}
} // namespace

CMFCToolBarMenuButton::CMFCToolBarMenuButton() {
    Initialize();
}

CMFCToolBarMenuButton::CMFCToolBarMenuButton(UINT id, HMENU menu, int image, const wchar_t* text, BOOL user)
    : CMFCToolBarMenuButton() {
    Initialize(id, menu, image, text, user);
}

CMFCToolBarMenuButton::CMFCToolBarMenuButton(const CMFCToolBarMenuButton& src)
    : CMFCToolBarMenuButton() {
    CopyFrom(src);
}

CMFCToolBarMenuButton::~CMFCToolBarMenuButton() {
    if (auto* popup = GetOpenPopup()) popup->CloseMenu();
    SetTearOff(0);
    ReleaseCommands(*this);
    g_menuButtonStates.erase(this);
}

void CMFCToolBarMenuButton::Initialize() {
    m_pPopupMenu = nullptr;
    m_bDrawDownArrow = m_bMenuMode = m_bDefault = m_bClickedOnMenu = FALSE;
    m_bHorz = TRUE;
    m_bToBeClosed = m_bMenuOnly = m_bIsRadio = m_bMenuPaletteMode = FALSE;
    m_bQuickCustomMode = m_bShowAtRightSide = FALSE;
    m_uiTearOffBarID = 0;
    m_nPaletteRows = 1;
    m_pWndMessage = nullptr;
    m_rectArrow.SetRectEmpty();
    m_rectButton.SetRectEmpty();
}

void CMFCToolBarMenuButton::Initialize(UINT id, HMENU menu, int image, const wchar_t* text, BOOL user) {
    if (auto* popup = GetOpenPopup()) popup->CloseMenu();
    SetTearOff(0);
    Initialize();
    m_nID = id;
    m_bUserButton = user;
    SetImage(image);
    m_strText = text ? text : L"";
    CreateFromMenu(menu);
}

void CMFCToolBarMenuButton::CreateFromMenu(HMENU menu) {
    std::vector<MenuCommand> commands;
    const int count = menu ? ::GetMenuItemCount(menu) : 0;
    for (int i = 0; i < count; ++i) {
        MenuCommand command(CreateMenuButtonFromMenu(menu, i, GetRuntimeClass()));
        if (command) commands.push_back(std::move(command));
    }
    ReplaceCommands(*this, commands);
}

HMENU CMFCToolBarMenuButton::CreateMenu() const {
    if (!HasMenu() && m_nID != 0) return nullptr;
    openmfc::detail::TearOffMenuHandle menu(::CreatePopupMenu());
    if (!menu) return nullptr;
    auto pos = m_listCommands.GetHeadPosition();
    while (pos != nullptr) {
        auto* command = static_cast<CMFCToolBarButton*>(m_listCommands.GetNext(pos));
        if (!command || !AppendPopupMenuButton(menu.get(), *command)) return nullptr;
    }
    return menu.release();
}

HMENU CMFCToolBarMenuButton::RefreshMenuHandle() {
    openmfc::detail::TearOffMenuHandle generated(CreateMenu());
    auto& menu = g_menuButtonStates[this].ownedMenu;
    menu = std::move(generated);
    return menu.get();
}

void CMFCToolBarMenuButton::CopyFrom(const CMFCToolBarButton& src) {
    if (&src == this) return;
    if (auto* popup = GetOpenPopup()) popup->CloseMenu();
    CMFCToolBarButton::CopyFrom(src);
    if (!src.IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton))) {
        ReleaseCommands(*this);
        return;
    }
    const auto& menu = static_cast<const CMFCToolBarMenuButton&>(src);
    std::vector<MenuCommand> commands;
    auto pos = menu.m_listCommands.GetHeadPosition();
    while (pos != nullptr) {
        auto* command = static_cast<CMFCToolBarButton*>(menu.m_listCommands.GetNext(pos));
        MenuCommand copy(CloneToolBarButton(*command));
        if (!copy) AfxThrowMemoryException();
        commands.push_back(std::move(copy));
    }
    ReplaceCommands(*this, commands);
    CopyMenuButtonState(this, &menu);
    m_bDefault = menu.m_bDefault;
    m_bMenuOnly = menu.m_bMenuOnly;
    m_bIsRadio = menu.m_bIsRadio;
    m_pWndMessage = menu.m_pWndMessage;
    m_bMenuPaletteMode = menu.m_bMenuPaletteMode;
    m_nPaletteRows = menu.m_nPaletteRows;
    m_bQuickCustomMode = menu.m_bQuickCustomMode;
    m_bShowAtRightSide = menu.m_bShowAtRightSide;
    SetTearOff(menu.GetTearOff());
}

BOOL CMFCToolBarMenuButton::CompareWith(const CMFCToolBarButton& other) const {
    if (m_nID != other.m_nID || !other.IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton))) return FALSE;
    const auto& commands = static_cast<const CMFCToolBarMenuButton&>(other).m_listCommands;
    if (m_listCommands.GetCount() != commands.GetCount()) return FALSE;
    auto left = m_listCommands.GetHeadPosition();
    auto right = commands.GetHeadPosition();
    while (left != nullptr) {
        auto* a = static_cast<CMFCToolBarButton*>(m_listCommands.GetNext(left));
        auto* b = static_cast<CMFCToolBarButton*>(commands.GetNext(right));
        if (!a->CompareWith(*b)) return FALSE;
    }
    return TRUE;
}

// Retail RVA 0x1761c0 (mfc140u), fully transcribed:
//     if (!afxGlobalData.<+0>) { afxGlobalData.Initialize(); <+0> = 1; }
//     int cx = afxGlobalData.m_sizeSmallIcon.cx /*+0x1a0*/, cy = afxGlobalData.m_sizeSmallIcon.cy /*+0x1a4*/;
//     if (cx > rectImage.Width() || cy > rectImage.Height()) { cx = rectImage.Width(); cy = rectImage.Height(); }
//     int dx = max(0, (rectImage.Width() - cx) / 2), dy = max(0, (rectImage.Height() - cy) / 2);   // cmovns
//     ::DrawIconEx(pDC->GetSafeHdc(), rectImage.left + dx, rectImage.top + dy, hIcon, cx, cy, 0, NULL, DI_NORMAL);
// (The import slot resolves to USER32!DrawIconEx.)  `this` is not read.
// Symbol: ?DrawDocumentIcon@CMFCToolBarMenuButton@@IEAAXPEAVCDC@@AEBVCRect@@PEAUHICON__@@@Z
extern "C" void MS_ABI impl__DrawDocumentIcon_CMFCToolBarMenuButton__IEAAXPEAVCDC__AEBVCRect__PEAUHICON_____Z(
    CMFCToolBarMenuButton* pThis, CDC* pDC, const CRect* pRectImage, HICON hIcon)
{
    (void)pThis;
    if (pRectImage == nullptr) return;
    MbEnsureGlobalData();
    const unsigned char* gd = impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    const int width = pRectImage->right - pRectImage->left;
    const int height = pRectImage->bottom - pRectImage->top;
    int cx = MbGet<int>(gd, kGdSizeSmallIconCx);
    int cy = MbGet<int>(gd, kGdSizeSmallIconCy);
    if (cx > width || cy > height) {
        cx = width;
        cy = height;
    }
    int dx = (width - cx) / 2;
    if (dx < 0) dx = 0;
    int dy = (height - cy) / 2;
    if (dy < 0) dy = 0;
    ::DrawIconEx(pDC != nullptr ? pDC->m_hDC : nullptr, pRectImage->left + dx, pRectImage->top + dy,
                 hIcon, cx, cy, 0, nullptr, DI_NORMAL);
}

namespace {
constexpr UINT kMenuChecked = UINT(TBSTATE_CHECKED) << 16;
constexpr UINT kMenuDisabled = UINT(TBSTATE_ENABLED) << 16;
constexpr UINT kMenuPressed = UINT(TBSTATE_PRESSED) << 16;

bool IsInMenuBar(const CMFCToolBarMenuButton& button) {
    return button.m_pWndParent && button.m_pWndParent->IsKindOf(RUNTIME_CLASS(CMFCMenuBar));
}

bool MbHasSubmenu(const CMFCToolBarMenuButton& button) {
    if (IsInMenuBar(button)) return false;
    return button.m_bDrawDownArrow || button.HasMenu();
}

int MenuArrowWidth() {
    return (std::max)(10, ::GetSystemMetrics(SM_CXMENUCHECK));
}

bool MenuLayoutMirrored(const CMFCToolBarMenuButton& button, HDC dc) {
    const DWORD layout = dc ? ::GetLayout(dc) : 0;
    return (layout == GDI_ERROR || !(layout & LAYOUT_RTL)) &&
        button.m_pWndParent && button.m_pWndParent->GetSafeHwnd() &&
        (::GetWindowLongPtrW(button.m_pWndParent->GetSafeHwnd(), GWL_EXSTYLE) & WS_EX_LAYOUTRTL);
}

enum class MenuArrow { Down, Left, Right };

void PaintMenuArrow(HDC dc, const CRect& bounds, MenuArrow direction, COLORREF color) {
    if (!dc || bounds.IsRectEmpty()) return;
    const CPoint center = bounds.CenterPoint();
    const int x = center.x;
    const int y = center.y;
    const LONG extent = (std::min)(4, (std::min)(bounds.Width(), bounds.Height()) / 2);
    if (extent <= 0) return;
    POINT points[3]{};
    if (direction == MenuArrow::Down) {
        points[0] = {x - extent, y - extent / 2};
        points[1] = {x + extent, y - extent / 2};
        points[2] = {x, y + extent / 2 + 1};
    } else {
        const LONG sign = direction == MenuArrow::Left ? -1 : 1;
        points[0] = {x - sign * extent / 2, y - extent};
        points[1] = {x - sign * extent / 2, y + extent};
        points[2] = {x + sign * (extent / 2 + 1), y};
    }
    const HBRUSH brush = ::CreateSolidBrush(color);
    if (!brush) return;
    const auto beforeBrush = ::SelectObject(dc, brush);
    const auto beforePen = ::SelectObject(dc, ::GetStockObject(NULL_PEN));
    ::Polygon(dc, points, 3);
    if (beforePen) ::SelectObject(dc, beforePen);
    if (beforeBrush) ::SelectObject(dc, beforeBrush);
    ::DeleteObject(brush);
}

void PaintMenuCheck(HDC dc, CRect bounds, bool radio, COLORREF color) {
    const CPoint center = bounds.CenterPoint();
    if (radio) {
        const HBRUSH brush = ::CreateSolidBrush(color);
        if (!brush) return;
        const auto beforeBrush = ::SelectObject(dc, brush);
        const auto beforePen = ::SelectObject(dc, ::GetStockObject(NULL_PEN));
        ::Ellipse(dc, center.x - 3, center.y - 3, center.x + 4, center.y + 4);
        if (beforePen) ::SelectObject(dc, beforePen);
        if (beforeBrush) ::SelectObject(dc, beforeBrush);
        ::DeleteObject(brush);
    } else {
        const HPEN pen = ::CreatePen(PS_SOLID, 2, color);
        if (!pen) return;
        const auto before = ::SelectObject(dc, pen);
        const POINT check[] = {{center.x - 4, center.y}, {center.x - 1, center.y + 3},
                               {center.x + 5, center.y - 4}};
        ::Polyline(dc, check, 3);
        if (before) ::SelectObject(dc, before);
        ::DeleteObject(pen);
    }
}

CSize MenuCellSize(CMFCToolBarImages* images = nullptr) {
    CSize size;
    if (images) size = images->GetImageSize();
    else impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(&size);
    return CSize(size.cx > 0 ? size.cx : 16, size.cy > 0 ? size.cy : 15);
}
} // namespace

void CMFCToolBarMenuButton::DrawMenuItem(CDC* dc, const CRect& bounds, CMFCToolBarImages* images,
                                        BOOL customize, BOOL hot, BOOL grayDisabled, BOOL contentOnly) {
    auto& arrow = m_rectArrow;
    auto& button = m_rectButton;
    arrow.SetRectEmpty();
    button.SetRectEmpty();
    const HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || !m_bVisible || m_bIsHidden || bounds.IsRectEmpty()) return;
    const int saved = ::SaveDC(hdc);
    if (!saved) return;
    ::IntersectClipRect(hdc, bounds.left, bounds.top, bounds.right, bounds.bottom);
    if (m_nStyle & TBSTYLE_SEP) {
        if (!contentOnly) {
            const int y = bounds.CenterPoint().y;
            const CRect line(bounds.left + MenuArrowWidth(), y, bounds.right - 3, y + 1);
            if (!line.IsRectEmpty()) ::FillRect(hdc, line, ::GetSysColorBrush(COLOR_BTNSHADOW));
        }
        ::RestoreDC(hdc, saved);
        return;
    }

    const bool disabled = !customize && (m_nStyle & kMenuDisabled);
    const COLORREF ink = ::GetSysColor(disabled ? COLOR_GRAYTEXT : hot ? COLOR_HIGHLIGHTTEXT : COLOR_MENUTEXT);
    if (!contentOnly && hot) ::FillRect(hdc, bounds, ::GetSysColorBrush(COLOR_HIGHLIGHT));
    ::SetBkMode(hdc, TRANSPARENT);
    ::SetTextColor(hdc, ink);
    const bool rtl = MenuLayoutMirrored(*this, hdc);
    button = bounds;
    if (MbHasSubmenu(*this) || HasButton()) {
        arrow = bounds;
        if (rtl) {
            arrow.right = (std::min)(bounds.right, bounds.left + MenuArrowWidth());
            button.left = arrow.right;
        } else {
            arrow.left = (std::max)(bounds.left, bounds.right - MenuArrowWidth());
            button.right = arrow.left;
        }
        PaintMenuArrow(hdc, arrow, rtl ? MenuArrow::Left : MenuArrow::Right, ink);
    }

    CRect text = button;
    text.DeflateRect(4, 0);
    const CSize cell = MenuCellSize(images);
    CRect glyph = text;
    if (rtl) {
        glyph.left = (std::max)(glyph.left, glyph.right - cell.cx);
        text.right = glyph.left - 9;
    } else {
        glyph.right = (std::min)(glyph.right, glyph.left + cell.cx);
        text.left = glyph.right + 9;
    }

    const int index = GetImage();
    if (!glyph.IsRectEmpty()) {
        const bool indexed = images && index >= 0 && index < images->GetCount();
        if (m_pWndParent && (!indexed || impl__m_bAlwaysCallOwnerDraw_CMFCToolBarMenuButton__2HA) &&
            openmfc::detail::menu::Frame(*m_pWndParent).DrawImage(dc, *this, glyph)) {
            // The frame drew it.
        } else if (!customize && (m_nStyle & kMenuChecked)) {
            PaintMenuCheck(hdc, glyph, m_bIsRadio != 0, ink);
        } else if (indexed) {
            if (disabled && grayDisabled)
                images->Draw(dc, glyph.left, glyph.top + (std::max)(0, (glyph.Height() - cell.cy) / 2),
                             index, FALSE, TRUE);
            else
                images->DrawEx(dc, glyph, index, 1, 1);
        }
    }

    HFONT bold = nullptr;
    if (m_bDefault) {
        LOGFONTW style{};
        if (::GetObjectW(::GetCurrentObject(hdc, OBJ_FONT), sizeof(style), &style)) {
            style.lfWeight = FW_BOLD;
            bold = ::CreateFontIndirectW(&style);
            if (bold) ::SelectObject(hdc, bold);
        }
    }
    const auto* caption = static_cast<const wchar_t*>(m_strText);
    const auto* accelerator = caption ? std::wcschr(caption, L'\t') : nullptr;
    if (!m_strText.IsEmpty() && !text.IsRectEmpty()) {
        if (accelerator && accelerator[1]) {
            SIZE extent{};
            const int length = static_cast<int>(std::wcslen(accelerator + 1));
            ::GetTextExtentPoint32W(hdc, accelerator + 1, length, &extent);
            CRect shortcut = text;
            // The keys end before the column for the arrows of submenus.
            if (arrow.IsRectEmpty()) (rtl ? shortcut.left : shortcut.right) += rtl ? 8 : -8;
            if (rtl) {
                shortcut.right = (std::min)(shortcut.right, shortcut.left + static_cast<int>(extent.cx));
                text.left = shortcut.right + 9;
            } else {
                shortcut.left = (std::max)(shortcut.left, shortcut.right - static_cast<int>(extent.cx));
                text.right = shortcut.left - 9;
            }
            const UINT edge = rtl ? DT_LEFT | DT_RTLREADING : DT_RIGHT;
            ::DrawTextW(hdc, accelerator + 1, length, shortcut, edge | DT_NOPREFIX | DT_SINGLELINE | DT_VCENTER);
        }
        if (!text.IsRectEmpty()) {
            const int length = accelerator ? static_cast<int>(accelerator - caption) : m_strText.GetLength();
            const UINT edge = rtl ? DT_RIGHT | DT_RTLREADING : DT_LEFT;
            const UINT prefix = m_nStyle & TBSTYLE_NOPREFIX ? DT_NOPREFIX : 0;
            ::DrawTextW(hdc, caption, length, text, edge | prefix | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        }
    }
    ::RestoreDC(hdc, saved);
    if (bold) ::DeleteObject(bold);
}

// Symbol: ?DrawMenuItem@CMFCToolBarMenuButton@@IEAAXPEAVCDC@@AEBVCRect@@PEAVCMFCToolBarImages@@HHHH@Z
extern "C" void MS_ABI impl__DrawMenuItem_CMFCToolBarMenuButton__IEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHH_Z(
    CMFCToolBarMenuButton* button, CDC* dc, const CRect* bounds, CMFCToolBarImages* images,
    BOOL customize, BOOL hot, BOOL grayDisabled, BOOL contentOnly)
{
    if (button && bounds) button->DrawMenuItem(dc, *bounds, images, customize, hot, grayDisabled, contentOnly);
}

// Retail RVA 0x175ea0 (mfc140u), fully transcribed:
//     rectImage = m_rect;                                                     // +0x68
//     rectImage.left += CMFCVisualManager::GetInstance()->GetMenuImageMargin();   // vslot +0x5c8
//     rectImage.right = rectImage.left + CMFCVisualManager::GetInstance()->GetMenuImageMargin()
//                       + CMFCToolBar::GetMenuImageSize().cx;
// DEVIATION: GetMenuImageMargin() is resolved by MbMenuImageMargin() (see its
// comment above) rather than through the visual manager's vtable.
// Symbol: ?GetImageRect@CMFCToolBarMenuButton@@QEAAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__GetImageRect_CMFCToolBarMenuButton__QEAAXAEAVCRect___Z(CMFCToolBarMenuButton* pThis, CRect* pRectImage)
{
    if (pThis == nullptr || pRectImage == nullptr) return;
    *pRectImage = pThis->m_rect;
    pRectImage->left += MbMenuImageMargin();
    const int nMargin = MbMenuImageMargin();
    CSize sizeMenuImage(0, 0);
    impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(&sizeMenuImage);
    pRectImage->right = pRectImage->left + nMargin + sizeMenuImage.cx;
}

// Retail RVA 0x175dc0 (mfc140u), fully transcribed (static, __stdcall == x64 ABI):
//     xOffsetLeft  = CMFCToolBar::GetMenuImageSize().cx / 2 + AFX_TEXT_MARGIN;   // signed /2, +3
//     xOffsetRight = CMenuImages::Size().cx;
// Symbol: ?GetTextHorzOffsets@CMFCToolBarMenuButton@@KAXAEAH0@Z
extern "C" void MS_ABI impl__GetTextHorzOffsets_CMFCToolBarMenuButton__KAXAEAH0_Z(int* pxOffsetLeft, int* pxOffsetRight)
{
    CSize sizeMenuImage(0, 0);
    impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(&sizeMenuImage);
    if (pxOffsetLeft != nullptr) *pxOffsetLeft = sizeMenuImage.cx / 2 + 3;
    CSize sizeMenuImages(0, 0);
    impl__Size_CMenuImages__SA_AVCSize__XZ(&sizeMenuImages);
    if (pxOffsetRight != nullptr) *pxOffsetRight = sizeMenuImages.cx;
}

// Symbol: ?OnBeforeDrag@CMFCToolBarMenuButton@@UEBAHXZ
extern "C" int MS_ABI impl__OnBeforeDrag_CMFCToolBarMenuButton__UEBAHXZ(const CMFCToolBarMenuButton* button)
{
    if (button) {
        if (auto* popup = button->GetOpenPopup()) ::SendMessageW(popup->GetSafeHwnd(), WM_CLOSE, 0, 0);
    }
    return TRUE;
}

SIZE CMFCToolBarMenuButton::OnCalculateSize(CDC* dc, const CSize& defaultSize, BOOL horizontal) {
    m_bHorz = horizontal;
    SIZE size = CMFCToolBarButton::OnCalculateSize(dc, defaultSize, horizontal);
    if (!m_bVisible || m_bIsHidden || (m_nStyle & TBSTYLE_SEP)) return size;
    if (m_bMenuMode) {
        const CSize cell = MenuCellSize();
        const HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
        CRect label(0, 0, 0, 0);
        if (hdc && !m_strText.IsEmpty())
            ::DrawTextW(hdc, m_strText, m_strText.GetLength(), label, DT_CALCRECT | DT_SINGLELINE | DT_EXPANDTABS);
        size.cx = (std::max)(size.cx, static_cast<LONG>(label.Width() + cell.cx + 18));
        size.cy = (std::max)(size.cy, static_cast<LONG>((std::max)(label.Height(), cell.cy) + 4));
    }
    // The labels of a menu bar stand further apart.
    if (horizontal && IsInMenuBar(*this)) size.cx += 6;
    if (MbHasSubmenu(*this)) {
        if (horizontal) size.cx += MenuArrowWidth();
        else size.cy += MenuArrowWidth();
    }
    return size;
}

// Symbol: ?OnCalculateSize@CMFCToolBarMenuButton@@UEAA?AUtagSIZE@@PEAVCDC@@AEBVCSize@@H@Z
extern "C" SIZE* MS_ABI impl__OnCalculateSize_CMFCToolBarMenuButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
    CMFCToolBarMenuButton* button, SIZE* result, CDC* dc, const CSize* defaultSize, BOOL horizontal)
{
    if (result) *result = button && defaultSize ? button->CMFCToolBarMenuButton::OnCalculateSize(dc, *defaultSize, horizontal) : SIZE{};
    return result;
}

CMFCPopupMenu* CMFCToolBarMenuButton::GetOpenPopup() const {
    auto* popup = m_pPopupMenu;
    return popup && ::IsWindow(popup->GetSafeHwnd()) ? popup : nullptr;
}

void CMFCToolBarMenuButton::OnPopupClosed(const CMFCPopupMenu* popup, HWND parent) {
    if (m_pPopupMenu != popup) return;
    m_pPopupMenu = nullptr;
    m_bToBeClosed = FALSE;
    if (parent) ::InvalidateRect(parent, m_rect, FALSE);
}

// Symbol: ?OnCancelMode@CMFCToolBarMenuButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCToolBarMenuButton__UEAAXXZ(CMFCToolBarMenuButton* button)
{
    if (button) {
        if (auto* popup = button->GetOpenPopup()) popup->CloseMenu();
    }
}

// Retail RVA 0x173c30 (mfc140u), fully transcribed:
//     CMFCToolBarButton::OnChangeParentWnd(pWndParent);
//     if (pWndParent != NULL) {
//         if (pWndParent->IsKindOf(RUNTIME_CLASS(CMFCMenuBar))) {
//             m_bDrawDownArrow = (m_nID != 0 && !m_listCommands.IsEmpty())
//                                || ((CMFCMenuBar*)pWndParent)->m_bForceDownArrows;   // +0x139c
//             m_bText = TRUE;  m_bImage = FALSE;
//         } else {
//             m_bDrawDownArrow = (m_nID == 0 || !m_listCommands.IsEmpty());
//         }
//         if (pWndParent->IsKindOf(RUNTIME_CLASS(CMFCPopupMenuBar))) {
//             m_bMenuMode = TRUE;  m_bText = TRUE;  m_bImage = FALSE;
//             m_bDrawDownArrow = (m_nID == 0 || !m_listCommands.IsEmpty()) || HasButton();   // vslot +0x1f0
//         } else {
//             m_bMenuMode = FALSE;
//         }
//     }
// Symbol: ?OnChangeParentWnd@CMFCToolBarMenuButton@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCToolBarMenuButton__UEAAXPEAVCWnd___Z(CMFCToolBarMenuButton* pThis, CWnd* pWndParent)
{
    if (pThis == nullptr) return;
    impl__OnChangeParentWnd_CMFCToolBarButton__UEAAXPEAVCWnd___Z(pThis, pWndParent);
    if (pWndParent == nullptr) return;

    const bool bHasCommands = !pThis->m_listCommands.IsEmpty();
    if (MbIsKindOf(pWndParent, impl__GetThisClass_CMFCMenuBar__SAPEAUCRuntimeClass__XZ())) {
        pThis->m_bDrawDownArrow =
            ((pThis->m_nID != 0 && bHasCommands) || static_cast<CMFCMenuBar*>(pWndParent)->m_bForceDownArrows) ? TRUE : FALSE;
        pThis->m_bText = TRUE;
        pThis->m_bImage = FALSE;
    } else {
        pThis->m_bDrawDownArrow = (pThis->m_nID == 0 || bHasCommands) ? TRUE : FALSE;
    }

    if (MbIsKindOf(pWndParent, impl__GetThisClass_CMFCPopupMenuBar__SAPEAUCRuntimeClass__XZ())) {
        pThis->m_bMenuMode = TRUE;
        pThis->m_bText = TRUE;
        pThis->m_bImage = FALSE;
        pThis->m_bDrawDownArrow =
            (pThis->m_nID == 0 || bHasCommands || pThis->HasButton()) ? TRUE : FALSE;
    } else {
        pThis->m_bMenuMode = FALSE;
    }
}

BOOL CMFCToolBarMenuButton::ClickMenu(CWnd* parent, const POINT* clientPoint) {
    if (!parent || !m_bVisible || m_bIsHidden || (m_nStyle & (TBSTYLE_SEP | kMenuDisabled))) return FALSE;
    const CRect& command = m_rectButton;
    m_bClickedOnMenu = !clientPoint || m_bMenuOnly || !HasButton() || !command.PtInRect(*clientPoint);
    if (!m_bClickedOnMenu) return FALSE;
    if (auto* popup = GetOpenPopup()) {
        popup->CloseMenu(TRUE);
        return TRUE;
    }
    return OpenPopupMenu(parent);
}

// Symbol: ?OnClick@CMFCToolBarMenuButton@@UEAAHPEAVCWnd@@H@Z
extern "C" int MS_ABI impl__OnClick_CMFCToolBarMenuButton__UEAAHPEAVCWnd__H_Z(
    CMFCToolBarMenuButton* button, CWnd* parent, int delay)
{
    if (!button || !parent) return FALSE;
    POINT point{};
    const bool mouseClick = !delay && ::GetCursorPos(&point) && ::ScreenToClient(parent->GetSafeHwnd(), &point);
    return button->ClickMenu(parent, mouseClick ? &point : nullptr);
}

void CMFCToolBarMenuButton::OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages* images,
                                  BOOL horizontal, BOOL customize, BOOL hot, BOOL drawBorder, BOOL grayDisabled) {
    auto& arrow = m_rectArrow;
    auto& button = m_rectButton;
    arrow.SetRectEmpty();
    button.SetRectEmpty();
    if (!dc || !dc->GetSafeHdc() || !m_bVisible || m_bIsHidden || bounds.IsRectEmpty()) return;
    if (m_bMenuMode) {
        DrawMenuItem(dc, bounds, images, customize, hot, grayDisabled, FALSE);
        return;
    }

    hot = hot || GetOpenPopup();
    button = bounds;
    if (MbHasSubmenu(*this)) {
        arrow = bounds;
        if (!horizontal) {
            arrow.top = (std::max)(bounds.top, bounds.bottom - MenuArrowWidth());
            button.bottom = arrow.top;
        } else if (MenuLayoutMirrored(*this, dc->GetSafeHdc())) {
            arrow.right = (std::min)(bounds.right, bounds.left + MenuArrowWidth());
            button.left = arrow.right;
        } else {
            arrow.left = (std::max)(bounds.left, bounds.right - MenuArrowWidth());
            button.right = arrow.left;
        }
    }

    CMFCToolBarButton::OnDraw(dc, button, images, horizontal, customize, hot, drawBorder, grayDisabled);
    if (!arrow.IsRectEmpty()) {
        const bool disabled = !customize && (m_nStyle & kMenuDisabled);
        if (drawBorder && !disabled && (hot || (m_nStyle & (kMenuPressed | kMenuChecked)))) {
            RECT frame = *static_cast<const RECT*>(arrow);
            ::DrawEdge(dc->GetSafeHdc(), &frame, hot ? BDR_RAISEDINNER : BDR_SUNKENOUTER, BF_RECT);
        }
        PaintMenuArrow(dc->GetSafeHdc(), arrow, horizontal ? MenuArrow::Down : MenuArrow::Right,
                       ::GetSysColor(disabled ? COLOR_GRAYTEXT : COLOR_BTNTEXT));
    }
}

// Symbol: ?OnDraw@CMFCToolBarMenuButton@@UEAAXPEAVCDC@@AEBVCRect@@PEAVCMFCToolBarImages@@HHHHH@Z
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarMenuButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    CMFCToolBarMenuButton* button, CDC* dc, const CRect* bounds, CMFCToolBarImages* images,
    BOOL horizontal, BOOL customize, BOOL hot, BOOL drawBorder, BOOL grayDisabled)
{
    if (button && bounds) button->CMFCToolBarMenuButton::OnDraw(dc, *bounds, images, horizontal, customize, hot, drawBorder, grayDisabled);
}

// Symbol: ?OnDrawOnCustomizeList@CMFCToolBarMenuButton@@UEAAHPEAVCDC@@AEBVCRect@@H@Z
extern "C" int MS_ABI impl__OnDrawOnCustomizeList_CMFCToolBarMenuButton__UEAAHPEAVCDC__AEBVCRect__H_Z(
    CMFCToolBarMenuButton* button, CDC* dc, const CRect* bounds, BOOL selected)
{
    const HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!button || !hdc || !bounds || bounds->IsRectEmpty()) return 0;
    const bool hasArrow = !button->m_nID || MbHasSubmenu(*button) || button->HasButton();
    CRect content = *bounds;
    if (hasArrow) content.right = (std::max)(content.left, content.right - MenuArrowWidth());
    button->CMFCToolBarButton::OnDrawOnCustomizeList(dc, content, selected);
    if (hasArrow) {
        CRect arrow(content.right, bounds->top, bounds->right, bounds->bottom);
        ::FillRect(hdc, arrow, ::GetSysColorBrush(selected ? COLOR_HIGHLIGHT : COLOR_WINDOW));
        PaintMenuArrow(hdc, arrow, MenuArrow::Right, ::GetSysColor(selected ? COLOR_HIGHLIGHTTEXT : COLOR_WINDOWTEXT));
    }
    return bounds->Width();
}

BOOL CMFCToolBarMenuButton::OpenPopupMenu(CWnd* parent) {
    const HWND window = parent ? parent->GetSafeHwnd() : nullptr;
    if (!::IsWindow(window)) return FALSE;
    auto* customize = openmfc::detail::cmfccustomizebutton::AsCustomizeButton(this);
    auto* color = IsKindOf(&classCMFCColorMenuButton) ? static_cast<CMFCColorMenuButton*>(this) : nullptr;
    if (!customize && !color && !HasButton() && m_listCommands.IsEmpty() && !IsEmptyMenuAllowed()) return FALSE;
    if (GetOpenPopup()) return TRUE;
    CRect anchor = m_rect;
    if (anchor.IsRectEmpty()) ::GetClientRect(window, anchor);
    ::MapWindowPoints(window, nullptr, reinterpret_cast<POINT*>(&anchor), 2);

    if (color) {
        auto popup = std::unique_ptr<CMFCColorPopupMenu>(static_cast<CMFCColorPopupMenu*>(color->CreatePopupMenu()));
        if (!popup || !popup->Open(*parent, CPoint(anchor.left, anchor.bottom))) return FALSE;
        auto* bar = &popup->m_wndColorBar;
        m_pPopupMenu = popup.release();
        ::InvalidateRect(window, m_rect, FALSE);
        ::SetFocus(bar->GetSafeHwnd());
        return TRUE;
    }
    std::unique_ptr<CMFCPopupMenu> popup(CreatePopupMenu());
    if (!popup) return FALSE;
    const bool horizontal = !(::GetWindowLongPtrW(window, GWL_STYLE) & CCS_VERT);
    const HMENU menu = customize ? nullptr : RefreshMenuHandle();
    if (!popup->CreateForButton(parent, anchor, menu, this, horizontal)) return FALSE;
    m_pPopupMenu = popup.release();
    OnAfterCreatePopupMenu();
    ::InvalidateRect(window, m_rect, FALSE);
    return TRUE;
}

// Symbol: ?OpenPopupMenu@CMFCToolBarMenuButton@@UEAAHPEAVCWnd@@@Z
extern "C" int MS_ABI impl__OpenPopupMenu_CMFCToolBarMenuButton__UEAAHPEAVCWnd___Z(
    CMFCToolBarMenuButton* button, CWnd* parent)
{
    return button ? button->CMFCToolBarMenuButton::OpenPopupMenu(parent) : FALSE;
}

// Retail RVA 0x176000 (mfc140u; slot 38 of the retail vftable), fully transcribed:
//     CMFCToolBarButton::ResetImageToDefault();
//     for (POSITION pos = m_listCommands.GetHeadPosition(); pos != NULL;)       // head @0x90
//         ((CMFCToolBarButton*)m_listCommands.GetNext(pos))->ResetImageToDefault();   // vslot +0x130
// Symbol: ?ResetImageToDefault@CMFCToolBarMenuButton@@UEAAXXZ
extern "C" void MS_ABI impl__ResetImageToDefault_CMFCToolBarMenuButton__UEAAXXZ(CMFCToolBarMenuButton* pThis)
{
    if (pThis == nullptr) return;
    impl__ResetImageToDefault_CMFCToolBarButton__UEAAXXZ(pThis);
    auto pos = pThis->m_listCommands.GetHeadPosition();
    while (pos != nullptr)
        static_cast<CMFCToolBarButton*>(pThis->m_listCommands.GetNext(pos))->ResetImageToDefault();
}

// Retail RVA 0x175e00 (mfc140u; not in mfc140u_rva_symbols.json, but the mfc140u
// export table resolves ?SaveBarState@CMFCToolBarMenuButton@@UEAAXXZ to this RVA;
// body identical to the ANSI 0x174460), fully transcribed:
//     if (m_pWndParent == NULL) return;                                                // +0x80
//     CWnd* p = CWnd::FromHandle(::GetParent(m_pWndParent->m_hWnd));
//     if (p == NULL || !p->IsKindOf(RUNTIME_CLASS(CMFCPopupMenu))) return;
//     for (;;) {                                           // climb to the top-level popup
//         CWnd* q = CWnd::FromHandle(::GetParent(p->m_hWnd));
//         if (q == NULL || !q->IsKindOf(RUNTIME_CLASS(CMFCPopupMenu))) break;
//         p = q;
//     }
//     ((CMFCPopupMenu*)p)->SaveState();                                                // popup vslot +0x3d0
// (Import slot resolves to USER32!GetParent; slot +0x3d0 of the retail CMFCPopupMenu
// vftable is ?SaveState@CMFCPopupMenu@@UEAAXXZ.)
// DEVIATION: SaveState() is called through its exported thunk rather than the
// vtable, so an override in a client-derived popup menu is not honoured.
// Symbol: ?SaveBarState@CMFCToolBarMenuButton@@UEAAXXZ
extern "C" void MS_ABI impl__SaveBarState_CMFCToolBarMenuButton__UEAAXXZ(CMFCToolBarMenuButton* pThis)
{
    if (pThis == nullptr || pThis->m_pWndParent == nullptr) return;
    if (pThis->m_pWndParent->IsKindOf(RUNTIME_CLASS(CMFCPopupMenu))) {
        static_cast<CMFCPopupMenu*>(pThis->m_pWndParent)->SaveState();
        return;
    }
    CRuntimeClass* pPopupClass = impl__GetThisClass_CMFCPopupMenu__SAPEAUCRuntimeClass__XZ();
    CWnd* pMenu = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_pWndParent->m_hWnd));
    if (!MbIsKindOf(pMenu, pPopupClass)) return;
    for (;;) {
        CWnd* pUp = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pMenu->m_hWnd));
        if (!MbIsKindOf(pUp, pPopupClass)) break;
        pMenu = pUp;
    }
    openmfc::detail::Virtual<122>(impl__SaveState_CMFCPopupMenu__UEAAXXZ)(pMenu);
}

// Command objects follow the three scalar menu attributes in the archive.
void CMFCToolBarMenuButton::Serialize(CArchive& archive) {
    if (archive.IsStoring()) {
        CMFCToolBarButton::Serialize(archive);
        archive << GetTearOff() << m_bMenuPaletteMode << m_nPaletteRows;
        archive.WriteCount(m_listCommands.GetCount());
        auto pos = m_listCommands.GetHeadPosition();
        while (pos != nullptr) archive.WriteObjectValue(*m_listCommands.GetNext(pos));
        return;
    }

    CMFCToolBarButton base;
    base.CopyFrom(*this);
    base.Serialize(archive);
    UINT tearOff = 0;
    BOOL palette = FALSE;
    int paletteRows = 0;
    archive >> tearOff >> palette >> paletteRows;
    const auto count = archive.ReadCount();
    if (count > 65535) AfxThrowArchiveException(CArchiveException::badIndex, nullptr);
    std::vector<MenuCommand> commands;
    commands.reserve(static_cast<size_t>(count));
    for (ULONGLONG i = 0; i < count; ++i) {
        MenuCommand command(static_cast<CMFCToolBarButton*>(archive.ReadObjectValue(RUNTIME_CLASS(CMFCToolBarButton))));
        if (!command) AfxThrowArchiveException(CArchiveException::badIndex, nullptr);
        commands.push_back(std::move(command));
    }
    ReplaceCommands(*this, commands);
    CMFCToolBarButton::CopyFrom(base);
    SetTearOff(tearOff);
    m_bMenuPaletteMode = palette;
    m_nPaletteRows = paletteRows;
}

// Symbol: ?Serialize@CMFCToolBarMenuButton@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMFCToolBarMenuButton__UEAAXAEAVCArchive___Z(
    CMFCToolBarMenuButton* button, CArchive* archive)
{
    if (button && archive) button->CMFCToolBarMenuButton::Serialize(*archive);
}

// Retail RVA 0x176100 (mfc140u; slot 48 of the retail CMFCToolBarMenuButton
// vftable), fully transcribed:
//     if (!CMFCToolBarButton::SetACCData(pParent, data)) return FALSE;
//     data.m_nAccRole  = ROLE_SYSTEM_MENUITEM;                               // 0x0c
//     data.m_bAccState = STATE_SYSTEM_FOCUSED | STATE_SYSTEM_FOCUSABLE;      // 0x100004
//     if (m_nStyle & TBBS_CHECKED)  data.m_bAccState |= STATE_SYSTEM_CHECKED;      // 0x10000 -> 0x10
//     if (m_nStyle & TBBS_DISABLED) data.m_bAccState |= STATE_SYSTEM_UNAVAILABLE;  // 0x40000 -> 0x1
//     data.m_strAccHelp      = L"CMFCToolBarMenuButton";                     // SetString(s, wcslen(s))
//     data.m_strAccDefAction = m_bMenuMode ? L"Execute" : L"Open";           // +0xcc
//     return TRUE;
// (Strings read from mfc140u .rdata at 0x342dd8 / 0x33d4d8 / 0x340ce0.)
// The base CMFCToolBarButton::SetACCData (toolbar/CMFCToolBarButton.cpp) always returns TRUE, as retail's does.
// Symbol: ?SetACCData@CMFCToolBarMenuButton@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCToolBarMenuButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCToolBarMenuButton* pThis, CWnd* pParent, CAccessibilityData* pData)
{
    if (pThis == nullptr || pData == nullptr) return FALSE;
    if (!impl__SetACCData_CMFCToolBarButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(pThis, pParent, pData)) return FALSE;
    pData->m_nAccRole = 0x0c;              // ROLE_SYSTEM_MENUITEM
    long state = 0x100004;                 // STATE_SYSTEM_FOCUSABLE | STATE_SYSTEM_FOCUSED
    if (pThis->m_nStyle & 0x10000) state = 0x100014;   // | STATE_SYSTEM_CHECKED
    if (pThis->m_nStyle & 0x40000) state |= 0x1;       // | STATE_SYSTEM_UNAVAILABLE
    pData->m_bAccState = state;
    pData->m_strAccHelp = L"CMFCToolBarMenuButton";
    pData->m_strAccDefAction = pThis->m_bMenuMode != 0 ? L"Execute" : L"Open";
    return TRUE;
}

// Retail RVA 0x175f70 (mfc140u; resolved through the mfc140u export table -- it is
// not in mfc140u_rva_symbols.json; body identical to the ANSI 0x1745d0), fully transcribed:  m_bMenuPaletteMode = bMenuPaletteMode;  m_nPaletteRows = nPaletteRows;
// Symbol: ?SetMenuPaletteMode@CMFCToolBarMenuButton@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetMenuPaletteMode_CMFCToolBarMenuButton__QEAAXHH_Z(CMFCToolBarMenuButton* pThis, int bMenuPaletteMode, int nPaletteRows)
{
    if (pThis == nullptr) return;
    pThis->m_bMenuPaletteMode = bMenuPaletteMode;
    pThis->m_nPaletteRows = nPaletteRows;
}

// Retail RVA 0x175f80 (mfc140u; resolved through the mfc140u export table -- it is
// not in mfc140u_rva_symbols.json; body identical to the ANSI 0x1745e0, and its
// GetImageRect call targets 0x175ea0), fully transcribed:
//     m_bIsRadio = TRUE;                                        // +0xe4, unconditional
//     if (m_pWndParent != NULL) {
//         CRect rectImage;                                      // zeroed
//         GetImageRect(rectImage);                              // direct call
//         ::InvalidateRect(m_pWndParent->m_hWnd, rectImage, TRUE);
//         ::UpdateWindow(m_pWndParent->m_hWnd);
//     }
// Symbol: ?SetRadio@CMFCToolBarMenuButton@@UEAAXXZ
extern "C" void MS_ABI impl__SetRadio_CMFCToolBarMenuButton__UEAAXXZ(CMFCToolBarMenuButton* pThis)
{
    if (pThis == nullptr) return;
    pThis->m_bIsRadio = TRUE;
    if (pThis->m_pWndParent != nullptr) {
        CRect rectImage(0, 0, 0, 0);
        impl__GetImageRect_CMFCToolBarMenuButton__QEAAXAEAVCRect___Z(pThis, &rectImage);
        ::InvalidateRect(pThis->m_pWndParent->m_hWnd, rectImage, TRUE);
        ::UpdateWindow(pThis->m_pWndParent->m_hWnd);
    }
}

// Retail RVA 0x175f10 (mfc140u; slot 64 of the retail CMFCToolBarMenuButton
// vftable), transcribed:
bool CMFCToolBarMenuButton::IsMenuPaletteMode() const {
    return m_bMenuPaletteMode != FALSE;
}
UINT CMFCToolBarMenuButton::GetTearOff() const {
    return m_uiTearOffBarID;
}
void CMFCToolBarMenuButton::SetTearOff(UINT id) {
    const UINT oldID = GetTearOff();
    if (oldID == id) return;
    openmfc::detail::RetainTearOffID(oldID, false);
    m_uiTearOffBarID = id;
    openmfc::detail::RetainTearOffID(id, true);
}
// Symbol: ?SetTearOff@CMFCToolBarMenuButton@@UEAAXI@Z
extern "C" void MS_ABI impl__SetTearOff_CMFCToolBarMenuButton__UEAAXI_Z(CMFCToolBarMenuButton* button, UINT id) {
    if (button) button->CMFCToolBarMenuButton::SetTearOff(id);
}

BOOL CMFCToolBarMenuButton::OnClick(CWnd* parent, BOOL delay) {
    return impl__OnClick_CMFCToolBarMenuButton__UEAAHPEAVCWnd__H_Z(this, parent, delay);
}
void CMFCToolBarMenuButton::OnChangeParentWnd(CWnd* parent) {
    impl__OnChangeParentWnd_CMFCToolBarMenuButton__UEAAXPEAVCWnd___Z(this, parent);
}
void CMFCToolBarMenuButton::OnCancelMode() {
    impl__OnCancelMode_CMFCToolBarMenuButton__UEAAXXZ(this);
}
int CMFCToolBarMenuButton::OnDrawOnCustomizeList(CDC* dc, const CRect& bounds, BOOL selected) {
    return impl__OnDrawOnCustomizeList_CMFCToolBarMenuButton__UEAAHPEAVCDC__AEBVCRect__H_Z(this, dc, &bounds, selected);
}
CMFCPopupMenu* CMFCToolBarMenuButton::CreatePopupMenu() {
    return new CMFCPopupMenu;
}
BOOL CMFCToolBarMenuButton::OnBeforeDrag() const {
    return impl__OnBeforeDrag_CMFCToolBarMenuButton__UEBAHXZ(this);
}
void CMFCToolBarMenuButton::SaveBarState() {
    impl__SaveBarState_CMFCToolBarMenuButton__UEAAXXZ(this);
}
void CMFCToolBarMenuButton::SetRadio() {
    impl__SetRadio_CMFCToolBarMenuButton__UEAAXXZ(this);
}
void CMFCToolBarMenuButton::ResetImageToDefault() {
    impl__ResetImageToDefault_CMFCToolBarMenuButton__UEAAXXZ(this);
}
BOOL CMFCToolBarMenuButton::SetACCData(CWnd* parent, CAccessibilityData& data) {
    return impl__SetACCData_CMFCToolBarMenuButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(this, parent, &data);
}
