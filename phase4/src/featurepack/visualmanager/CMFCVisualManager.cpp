// CMFCVisualManager: the look that all other looks derive from, with the borders
// and colours of Windows 95. The colours, brushes and pens are those of AFX_GLOBAL_DATA.
// The drawing functions of detail/VisualManagerDrawing.h are at the end.

#define OPENMFC_APPCORE_IMPL

#include "detail/VisualManagerDrawing.h"
#include "detail/VisualManagerResources.h"
#include <uxtheme.h>
#include <vssym32.h>
#include "detail/RibbonElementSideState.h"
#include "detail/MfccoreSupport.h"
#include "detail/VirtualCall.h"
#include "detail/CMFCCaptionBarSupport.h"
#include "detail/CRibbonCategoryScrollSupport.h"
#include "detail/RibbonBarElements.h"
#include "detail/RibbonGallery.h"
#include "featurepack/propertygrid/CMFCPropertyGridMembers.h"
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#include <algorithm>
#include <cstddef>
#include <vector>

// Drawing
extern "C" void MS_ABI impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(CDC*, const RECT*, unsigned long, unsigned long);
extern "C" void MS_ABI impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
    CDC*, int, const CRect&, int, const CSize&);
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize*);
extern "C" void* MS_ABI impl___0CDrawingManager__QEAA_AEAVCDC___Z(void*, void*);
extern "C" void MS_ABI impl___1CDrawingManager__UEAA_XZ(void*);
extern "C" int MS_ABI impl__HighlightRect_CDrawingManager__QEAAHVCRect__HKHK_Z(void*, CRect*, int, unsigned long, int, unsigned long);
extern "C" COLORREF MS_ABI impl__PixelAlpha_CDrawingManager__SAKKH_Z(COLORREF, int);
extern "C" void MS_ABI impl__FillGradient_CDrawingManager__QEAAXVCRect__KKHHH_Z(void*, CRect*, unsigned long, unsigned long, int, int, int);
extern "C" void MS_ABI impl__FillGradient2_CDrawingManager__QEAAXVCRect__KKH_Z(void*, CRect*, unsigned long, unsigned long, int);
extern "C" void MS_ABI impl__DrawEllipse_CDrawingManager__QEAAXAEBVCRect__KK_Z(void*, const CRect*, unsigned long, unsigned long);
extern "C" int MS_ABI impl__DrawShadow_CDrawingManager__QEAAHVCRect__HHHPEAVCBitmap__1KH_Z(
    void*, CRect*, int, int, int, CBitmap*, CBitmap*, unsigned long, int);
extern "C" int MS_ABI impl__DrawTextOnGlass_AFX_GLOBAL_DATA__QEAAHPEAXPEAVCDC__HHV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z(
    void*, HTHEME, CDC*, int, int, CString, CRect, DWORD, int, COLORREF);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" int MS_ABI impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(void*);
extern "C" void MS_ABI impl__UpdateSysColors_AFX_GLOBAL_DATA__QEAAXXZ(void*);

// Windows that follow a change of the look
extern "C" unsigned int impl__AFX_WM_CHANGEVISUALMANAGER__3IA;
extern "C" const CObList* MS_ABI impl__GetAllToolbars_CMFCToolBar__SAAEBVCObList__XZ();
extern "C" void MS_ABI impl__RedrawAll_CPaneFrameWnd__SAXXZ();
extern "C" CWnd* MS_ABI impl__AfxGetMainWnd__YAPEAVCWnd__XZ();
// The frame windows of CFrameImpl: copies up to the given number, returns the total.
extern "C" size_t MS_ABI openmfc_CFrameImpl_CopyFrameList(CFrameWnd** frames, size_t capacity);

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarPaneButton__SAPEAUCRuntimeClass__XZ();

// Exports defined below
extern "C" void MS_ABI impl__AdjustFrames_CMFCVisualManager__SAXXZ();
extern "C" void MS_ABI impl__AdjustToolbars_CMFCVisualManager__SAXXZ();
extern "C" void MS_ABI impl__RedrawAll_CMFCVisualManager__SAXXZ();
extern "C" void MS_ABI impl__DoDrawHeaderSortArrow_CMFCVisualManager__QEAAXPEAVCDC__VCRect__HH_Z( CMFCVisualManager* pThis, CDC* pDC, CRect rect, int bIsUp, int bUseBtnPalette);
extern "C" void MS_ABI impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z( CMFCVisualManager* pThis, CDC* pDC, void* pToolTip, CRect rect, unsigned long& clrText, unsigned long& clrLine);

namespace {

// AFX_GLOBAL_DATA up to the colour depth, from the public afxglobals.h.
struct GlobalData {
    BOOL initialized, useSystemFont, keepFontHeight, inSettingChange;
    HBRUSH hbrBtnHilite, hbrBtnShadow, hbrWindow;
    COLORREF clrBtnFace, clrBtnShadow, clrBtnHilite, clrBtnText, clrWindowFrame, clrBtnDkShadow, clrBtnLight;
    COLORREF clrGrayedText, clrHilite, clrTextHilite;
    COLORREF clrHotLinkNormalText, clrHotLinkHoveredText, clrHotLinkVisitedText;
    COLORREF clrBarWindow, clrBarFace, clrBarShadow, clrBarHilite, clrBarDkShadow, clrBarLight, clrBarText;
    COLORREF clrWindow, clrWindowText, clrCaptionText, clrMenuText;
    COLORREF clrActiveCaption, clrInactiveCaption, clrInactiveCaptionText;
    COLORREF clrActiveCaptionGradient, clrInactiveCaptionGradient, clrActiveBorder, clrInactiveBorder;
    CBrush brBtnFace, brHilite, brLight, brBlack, brActiveCaption, brInactiveCaption, brWindow, brBarFace;
    CPen penHilite, penBarFace, penBarShadow;
    HCURSOR cursors[6];
    HICON icons[3];
    CSize sizeSmallIcon;
    CFont fontRegular, fontTooltip, fontBold, fontDefaultGUIBold, fontUnderline, fontDefaultGUIUnderline;
    CFont fontVert, fontVertCaption, fontSmall, fontMarlett;
    CRect rectVirtual;
    BOOL isWindows7, isRemoteSession, isBlackHighContrast, isWhiteHighContrast;
    BOOL useBuiltIn32BitIcons, menuAnimation, menuFadeEffect, isRTL, enableAccessibility;
    BOOL underlineKeyboardShortcuts, sysUnderlineKeyboardShortcuts, refreshAutohideBars;
    int bitsPerPixel;
};
static_assert(sizeof(GlobalData) <= sizeof(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A));

GlobalData& Global() {
    auto& data = *reinterpret_cast<GlobalData*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
    if (!data.initialized) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(&data);
        data.initialized = TRUE;
    }
    return data;
}

// The protected members of the manager for the exported functions.
struct Look : CMFCVisualManager {
    using CMFCVisualManager::m_bEnableToolbarButtonFill;
    using CMFCVisualManager::m_bAlwaysFillTab;
    using CMFCVisualManager::m_b3DTabWideBorder;
    using CMFCVisualManager::m_nGroupCaptionVertOffset;
};
const Look& Of(const CMFCVisualManager* manager) { return *static_cast<const Look*>(manager); }

// afxext.h
enum { SBPS_NOBORDERS = 0x0100, SBPS_POPOUT = 0x0200, SBPS_DISABLED = 0x04000000 };
enum : UINT { TBBS_CHECKED = 0x00010000, TBBS_PRESSED = 0x00020000, TBBS_DISABLED = 0x00040000, TBBS_INDETERMINATE = 0x00100000 };

// AFX_HTCLOSE, AFX_HTMAXBUTTON and AFX_HTMINBUTTON of afxbasepane.h
enum : UINT { HitClose = HTOBJECT, HitMaximize = HTHELP + 5, HitMinimize = HTHELP + 6 };

// Images of CMenuImages (afxmenuimages.h) and their colours.
enum Image {
    ArrowDown = 0, ArrowRight = 1, Check = 2, Minimize = 3, Restore = 4, Close = 5, Maximize = 6, ArrowUp = 7,
    ArrowShowAll = 8, ArrowLeft = 9, Radio = 12, ArrowRightLarge = 14, ArrowLeftLarge = 17, LaunchArrow = 35
};
enum ImageColor { Black = 0, Gray = 1, White = 3 };

void DrawImage(CDC* dc, int image, const CRect& rect, int color = Black) {
    if (dc) impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(dc, image, rect, color, CSize(0, 0));
}
CSize ImageSize() {
    CSize size(0, 0);
    impl__Size_CMenuImages__SA_AVCSize__XZ(&size);
    return size;
}

HDC Handle(CDC* dc) { return dc ? dc->GetSafeHdc() : nullptr; }
HGDIOBJ Handle(const CGdiObject& object) { return object.GetSafeHandle(); }

CRect Deflated(CRect rect, int x, int y) {
    rect.DeflateRect(x, y);
    return rect;
}
CRect Deflated(const CRect& rect, int amount = 1) { return Deflated(rect, amount, amount); }

void Fill(CDC* dc, const CRect& rect, const CBrush& brush) {
    ::FillRect(Handle(dc), rect, static_cast<HBRUSH>(Handle(brush)));
}
void Fill(CDC* dc, const CRect& rect, COLORREF color) {
    const HBRUSH brush = ::CreateSolidBrush(color);
    ::FillRect(Handle(dc), rect, brush);
    ::DeleteObject(brush);
}
// Draws like CDC::FillSolidRect with a position and a size, which may be negative.
void FillArea(CDC* dc, int x, int y, int width, int height, COLORREF color) {
    const RECT area{x, y, x + width, y + height};
    ::SetBkColor(Handle(dc), color);
    ::ExtTextOutW(Handle(dc), 0, 0, ETO_OPAQUE, &area, nullptr, 0, nullptr);
}
void FillArea(CDC* dc, const CRect& rect, COLORREF color) { FillArea(dc, rect.left, rect.top, rect.Width(), rect.Height(), color); }

void Frame(CDC* dc, const CRect& rect, COLORREF topLeft, COLORREF bottomRight) {
    if (Handle(dc)) impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(dc, rect, topLeft, bottomRight);
}
void Frame(CDC* dc, const CRect& rect, COLORREF color) { Frame(dc, rect, color, color); }

// A pen that is selected while the object lives.
class PenScope {
public:
    PenScope(CDC* dc, COLORREF color) : dc_(Handle(dc)), own_(::CreatePen(PS_SOLID, 1, color)), old_(::SelectObject(dc_, own_)) {}
    PenScope(CDC* dc, const CPen& pen) : dc_(Handle(dc)), old_(::SelectObject(dc_, Handle(pen))) {}
    ~PenScope() {
        ::SelectObject(dc_, old_);
        if (own_) ::DeleteObject(own_);
    }
    PenScope(const PenScope&) = delete;
    PenScope& operator=(const PenScope&) = delete;

    void Move(int x, int y) const { ::MoveToEx(dc_, x, y, nullptr); }
    void To(int x, int y) const { ::LineTo(dc_, x, y); }
    void Line(int x1, int y1, int x2, int y2) const {
        Move(x1, y1);
        To(x2, y2);
    }

private:
    HDC dc_;
    HPEN own_ = nullptr;
    HGDIOBJ old_;
};

// A font, colour and transparent background for text while the object lives.
class TextScope {
public:
    explicit TextScope(CDC* dc, COLORREF color = CLR_INVALID, HGDIOBJ font = nullptr) : dc_(Handle(dc)) {
        if (font) font_ = ::SelectObject(dc_, font);
        if (color != CLR_INVALID) color_ = ::SetTextColor(dc_, color);
        mode_ = ::SetBkMode(dc_, TRANSPARENT);
    }
    ~TextScope() {
        ::SetBkMode(dc_, mode_);
        if (color_ != CLR_INVALID) ::SetTextColor(dc_, color_);
        if (font_) ::SelectObject(dc_, font_);
    }
    TextScope(const TextScope&) = delete;
    TextScope& operator=(const TextScope&) = delete;

private:
    HDC dc_;
    HGDIOBJ font_ = nullptr;
    COLORREF color_ = CLR_INVALID;
    int mode_;
};

void Text(CDC* dc, const CString& text, CRect rect, UINT format) {
    if (dc) dc->DrawText(text.GetString(), text.GetLength(), rect, format);
}

class DrawingManager {
public:
    explicit DrawingManager(CDC& dc) { impl___0CDrawingManager__QEAA_AEAVCDC___Z(storage_, &dc); }
    ~DrawingManager() { impl___1CDrawingManager__UEAA_XZ(storage_); }
    DrawingManager(const DrawingManager&) = delete;
    DrawingManager& operator=(const DrawingManager&) = delete;

    void Highlight(CRect rect) { impl__HighlightRect_CDrawingManager__QEAAHVCRect__HKHK_Z(storage_, &rect, -1, CLR_INVALID, 0, CLR_INVALID); }
    void Gradient(CRect rect, COLORREF first, COLORREF last, BOOL down) {
        impl__FillGradient_CDrawingManager__QEAAXVCRect__KKHHH_Z(storage_, &rect, first, last, down, 0, 0);
    }
    void Diagonal(CRect rect, COLORREF first, COLORREF last) {
        impl__FillGradient2_CDrawingManager__QEAAXVCRect__KKH_Z(storage_, &rect, first, last, 45);
    }
    void Ellipse(const CRect& rect, COLORREF fill, COLORREF line) {
        impl__DrawEllipse_CDrawingManager__QEAAXAEBVCRect__KK_Z(storage_, &rect, fill, line);
    }
    void Shadow(CRect rect, int depth, int minimum, int maximum, CBitmap* bottom, CBitmap* side, COLORREF base, BOOL right) {
        impl__DrawShadow_CDrawingManager__QEAAHVCRect__HHHPEAVCBitmap__1KH_Z(storage_, &rect, depth, minimum, maximum, bottom, side, base, right);
    }

private:
    alignas(void*) unsigned char storage_[2 * sizeof(void*)];   // CObject and the reference to the CDC
};

// Displays with few colours have no lighter shade of what is already there.
void Highlight(CDC* dc, const CRect& rect) {
    if (!Handle(dc)) return;
    if (Global().bitsPerPixel <= 8) Fill(dc, rect, Global().brLight);
    else DrawingManager(*dc).Highlight(rect);
}
void Ellipse(CDC* dc, const CRect& rect, COLORREF fill, COLORREF line) {
    if (Handle(dc)) DrawingManager(*dc).Ellipse(rect, fill, line);
}

// Tasks panes: the members of the public classes of afxtaskspane.h that the look uses.
struct TaskPage : CObject {
    CString m_strName;
    CDockablePane* m_pTaskPane;
};
struct TaskGroup : CObject {
    TaskPage* m_pPage;
    CString m_strName;
    CObList m_lstTasks;
    BOOL m_bIsBottom, m_bIsSpecial, m_bIsCollapsed;
    CRect m_rect, m_rectGroup;
    CSize m_sizeIcon;
    HICON m_hIcon;
    COLORREF m_clrText, m_clrTextHot;
};
struct TaskItem : CObject {
    TaskGroup* m_pGroup;
    CString m_strName;
    CRect m_rect;
    int m_nIcon, m_nWindowHeight;
    UINT m_uiCommandID;
    DWORD_PTR m_dwUserData;
    HWND m_hwndTask;
    BOOL m_bAutoDestroyWindow, m_bVisible, m_bEnabled, m_bIsSeparator, m_bIsBold;
    COLORREF m_clrText, m_clrTextHot;
};
// The first members of CMFCTasksPane after those of CDockablePane.
struct TasksPane {
    BOOL m_bCanCollapse, m_bUseNavigationToolbar, m_bHistoryMenuButtons, m_bUseScrollButtons, m_bAnimationEnabled;
    BOOL m_bOffsetCustomControls, m_bMenuBtnPressed, m_bWrapTasks, m_bWrapLabels;
    int m_iActivePage, m_iScrollMode, m_iScrollBtnHeight, m_nVertScrollOffset, m_nVertScrollTotal, m_nVertScrollPage;
    int m_nRowHeight, m_nAnimGroupExtraHeight, m_nVertMargin, m_nHorzMargin, m_nGroupVertOffset;
    int m_nGroupCaptionHeight, m_nGroupCaptionHorzOffset, m_nGroupCaptionVertOffset;
    int m_nTasksHorzOffset, m_nTasksIconHorzOffset, m_nTasksIconVertOffset;
};

const TasksPane* PaneOf(const TaskGroup* group) {
    const CDockablePane* pane = group && group->m_pPage ? group->m_pPage->m_pTaskPane : nullptr;
    // sizeof(CDockablePane) of the public headers; the class of this library is smaller.
    constexpr std::size_t dockablePaneSize = 1248;
    return pane ? reinterpret_cast<const TasksPane*>(reinterpret_cast<const char*>(pane) + dockablePaneSize) : nullptr;
}
// A pane may have offsets of its own.
int Offset(int own, int inherited) { return own == -1 ? inherited : own; }

bool Is(const CObject* object, CRuntimeClass* type) { return object && object->IsKindOf(type); }
bool IsEdit(const CMFCRibbonButton* button) { return openmfc::ribbon_side::IsKindOf(button, "CMFCRibbonEdit"); }

struct ButtonMembers : CMFCButton {
    using CMFCButton::m_bPushed;
    using CMFCButton::m_bHighlighted;
    static bool IsPressed(const CMFCButton* button) {
        const auto* members = static_cast<const ButtonMembers*>(button);
        return members && members->m_bPushed && members->m_bHighlighted;
    }
};

// CMFCHeaderCtrl of afxheaderctrl.h
struct HeaderMembers : CWnd {
    void* m_mapColumnsStatus[7];   // a CMap
    BOOL m_bIsMousePressed, m_bMultipleSort, m_bAscending, m_bTracked, m_bIsDlgControl;
};
struct TabMembers : CMFCBaseTabCtrl {
    using CMFCBaseTabCtrl::m_bIsDlgControl;
};
bool TabsOnDialog(const CMFCBaseTabCtrl* tabs) { return static_cast<const TabMembers*>(tabs)->m_bIsDlgControl != FALSE; }
bool HeaderOnDialog(const CMFCHeaderCtrl* header) { return reinterpret_cast<const HeaderMembers*>(header)->m_bIsDlgControl != FALSE; }
bool GridOnBar(const CMFCPropertyGridCtrl* grid) { return grid && openmfc::detail::propertygrid::Of(grid).m_bControlBarColors; }

// The first members of CMFCStatusBarPaneInfo of afxstatusbar.h
struct PaneInfo {
    RECT rect;
    UINT nID, nStyle;
    int cxText, cxIcon, cyIcon;
    COLORREF clrText;
};

} // namespace

namespace openmfc::detail::visual {
namespace {
bool HasRibbonCaption(CWnd* window);

const CMFCTabCtrl* StyledTabs(const CMFCBaseTabCtrl* tabs) {
    return tabs && tabs->IsKindOf(RUNTIME_CLASS(CMFCTabCtrl)) ? static_cast<const CMFCTabCtrl*>(tabs) : nullptr;
}
}
}

//=============================================================================
// The manager in use
//=============================================================================

namespace {
// CMFCVisualManager::m_pVisManager and m_pRTIDefault, which programs can reach.
CMFCVisualManager* Current() { return static_cast<CMFCVisualManager*>(impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA); }
// detail/MfccoreSupport.cpp has copies that a change of the Office 2007 style writes back.
void SetCurrent(CMFCVisualManager* manager) { impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA = g_pVisualManager = manager; }
CRuntimeClass* DefaultClass() { return static_cast<CRuntimeClass*>(impl__m_pRTIDefault_CMFCVisualManager__1PEAUCRuntimeClass__EA); }

void DeleteCurrent() {
    delete Current();
    SetCurrent(nullptr);
}
}

CMFCVisualManager::CMFCVisualManager() : CMFCVisualManager(FALSE) {}

CMFCVisualManager::CMFCVisualManager(int temporary) : m_bIsTemporary(temporary) {
    if (temporary) return;
    SetCurrent(this);
    impl__UpdateSysColors_AFX_GLOBAL_DATA__QEAAXXZ(&Global());
}

CMFCVisualManager::~CMFCVisualManager() {
    if (!m_bIsTemporary) SetCurrent(nullptr);
}

// Symbol: ?CreateObject@CMFCVisualManager@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCVisualManager__SAPEAVCObject__XZ() { return new CMFCVisualManager(); }
// Symbol: ?GetThisClass@CMFCVisualManager@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManager__SAPEAUCRuntimeClass__XZ() { return CMFCVisualManager::GetThisClass(); }
// Symbol: ?GetRuntimeClass@CMFCVisualManager@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCVisualManager__UEBAPEAUCRuntimeClass__XZ(CMFCVisualManager* pThis) { return CMFCVisualManager::GetThisClass(); }
// Symbol: ?CreateVisualManager@CMFCVisualManager@@KAPEAV1@PEAUCRuntimeClass@@@Z
extern "C" CMFCVisualManager* MS_ABI impl__CreateVisualManager_CMFCVisualManager__KAPEAV1_PEAUCRuntimeClass___Z(CRuntimeClass* pRTI) {
    CObject* object = pRTI ? pRTI->CreateObject() : nullptr;
    if (!Is(object, RUNTIME_CLASS(CMFCVisualManager))) {
        delete object;
        return nullptr;
    }
    auto* manager = static_cast<CMFCVisualManager*>(object);
    manager->SetAutoDestroy(TRUE);
    return manager;
}

CMFCVisualManager* CMFCVisualManager::GetInstance() {
    if (Current()) return Current();
    CRuntimeClass* type = DefaultClass();
    CMFCVisualManager* manager = type ? static_cast<CMFCVisualManager*>(type->CreateObject()) : new CMFCVisualManager;
    SetCurrent(manager);
    if (!manager) return nullptr;
    manager->m_bAutoDestroy = TRUE;
    manager->OnUpdateSystemColors();
    return manager;
}

void CMFCVisualManager::SetDefaultManager(CRuntimeClass* pRTI) {
    impl__m_pRTIDefault_CMFCVisualManager__1PEAUCRuntimeClass__EA = g_pDefaultVisualManagerClass = pRTI;
    DeleteCurrent();
    impl__UpdateSysColors_AFX_GLOBAL_DATA__QEAAXXZ(&Global());
    impl__AdjustFrames_CMFCVisualManager__SAXXZ();
    impl__AdjustToolbars_CMFCVisualManager__SAXXZ();
    impl__RedrawAll_CMFCVisualManager__SAXXZ();
}

// Symbol: ?DestroyInstance@CMFCVisualManager@@SAXH@Z
extern "C" void MS_ABI impl__DestroyInstance_CMFCVisualManager__SAXH_Z(int automatic) {
    if (Current() && (!automatic || Current()->IsAutoDestroy())) DeleteCurrent();
}

namespace {
std::vector<CFrameWnd*> Frames() {
    std::vector<CFrameWnd*> frames(openmfc_CFrameImpl_CopyFrameList(nullptr, 0));
    if (!frames.empty()) frames.resize(std::min(frames.size(), openmfc_CFrameImpl_CopyFrameList(frames.data(), frames.size())));
    frames.erase(std::remove_if(frames.begin(), frames.end(), [](CFrameWnd* frame) {
        return !frame || !::IsWindow(frame->m_hWnd) || !impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(frame->m_hWnd);
    }), frames.end());
    return frames;
}
void Redraw(CWnd* window) {
    ::RedrawWindow(window->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_UPDATENOW | RDW_ALLCHILDREN);
}
}

// Symbol: ?AdjustFrames@CMFCVisualManager@@SAXXZ
extern "C" void MS_ABI impl__AdjustFrames_CMFCVisualManager__SAXXZ() {
    for (CFrameWnd* frame : Frames()) ::SendMessageW(frame->m_hWnd, impl__AFX_WM_CHANGEVISUALMANAGER__3IA, 0, 0);
}

// Symbol: ?AdjustToolbars@CMFCVisualManager@@SAXXZ
extern "C" void MS_ABI impl__AdjustToolbars_CMFCVisualManager__SAXXZ() {
    const CObList& toolbars = *impl__GetAllToolbars_CMFCToolBar__SAAEBVCObList__XZ();
    for (auto position = toolbars.GetHeadPosition(); position != nullptr;) {
        auto* toolbar = static_cast<CMFCToolBar*>(toolbars.GetNext(position));
        if (toolbar->m_hWnd && impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(toolbar->m_hWnd)) toolbar->OnChangeVisualManager();
    }
}

// Symbol: ?RedrawAll@CMFCVisualManager@@SAXXZ
extern "C" void MS_ABI impl__RedrawAll_CMFCVisualManager__SAXXZ() {
    CWnd* main = impl__AfxGetMainWnd__YAPEAVCWnd__XZ();
    if (main && ::IsWindow(main->m_hWnd)) Redraw(main);
    for (CFrameWnd* frame : Frames()) Redraw(frame);
    impl__RedrawAll_CPaneFrameWnd__SAXXZ();
}

// The colours of this look are all in AFX_GLOBAL_DATA.
// Symbol: ?OnUpdateSystemColors@CMFCVisualManager@@UEAAXXZ
extern "C" void MS_ABI impl__OnUpdateSystemColors_CMFCVisualManager__UEAAXXZ(
    CMFCVisualManager* pThis) {}

//=============================================================================
// Bars
//=============================================================================

void CMFCVisualManager::OnFillBarBackground(CDC* pDC, CBasePane*, CRect rectClient, CRect rectClip, BOOL) {
    Fill(pDC, rectClip.IsRectEmpty() ? rectClient : rectClip, Global().brBarFace);
}

// The lines start at the corner of the bar's window, whatever the rectangle says.
void CMFCVisualManager::OnDrawPaneBorder(CDC* pDC, CBasePane* pBar, CRect& rect) {
    const DWORD style = pBar ? pBar->GetPaneStyle() : 0;
    if (!(style & CBRS_BORDER_ANY)) return;
    const auto& global = Global();
    const CRect full = rect;
    if (style & CBRS_BORDER_LEFT) {
        FillArea(pDC, 0, 0, 1, full.Height() - 1, global.clrBarHilite);
        ++rect.left;
    }
    if (style & CBRS_BORDER_TOP) {
        FillArea(pDC, 0, 0, full.Width() - 1, 1, global.clrBarHilite);
        ++rect.top;
    }
    if (style & CBRS_BORDER_RIGHT) {
        FillArea(pDC, full.right, 0, -1, full.Height(), global.clrBarShadow);
        --rect.right;
    }
    if (style & CBRS_BORDER_BOTTOM) {
        FillArea(pDC, 0, full.bottom, full.Width() - 1, -1, global.clrBarShadow);
        --rect.bottom;
    }
    FillArea(pDC, 0, 0, full.Width(), 1, global.clrBarShadow);
    FillArea(pDC, 0, 1, full.Width(), 1, global.clrBarHilite);
}

void CMFCVisualManager::OnDrawBarGripper(CDC* pDC, CRect rectGripper, BOOL bHorz, CBasePane*) {
    CRect grip = rectGripper;
    const CPoint center = rectGripper.CenterPoint();
    if (bHorz) {
        grip.DeflateRect(0, 3);
        grip.left = center.x - 1;
        grip.right = center.x + 2;
    } else {
        grip.DeflateRect(3, 0);
        grip.top = center.y - 1;
        grip.bottom = center.y + 2;
    }
    Frame(pDC, grip, Global().clrBarHilite, Global().clrBarShadow);
}

void CMFCVisualManager::OnDrawSeparator(CDC* pDC, CBasePane*, CRect rect, BOOL bHorz) {
    const CPoint center = rect.CenterPoint();
    if (bHorz) {
        rect.left = center.x - 1;
        rect.right = center.x + 1;
    } else {
        rect.top = center.y - 1;
        rect.bottom = center.y + 1;
    }
    Frame(pDC, rect, Global().clrBarShadow, Global().clrBarHilite);
}

void CMFCVisualManager::OnDrawPaneDivider(CDC* pDC, CPaneDivider* pSlider, CRect rect, BOOL) {
    if (pSlider) OnFillBarBackground(pDC, pSlider, rect, rect);
}

unsigned long CMFCVisualManager::OnDrawPaneCaption(CDC* pDC, CDockablePane*, BOOL active, CRect rect, CRect) {
    const auto& global = Global();
    Fill(pDC, rect, active ? global.clrActiveCaption : global.clrInactiveCaption);
    return active ? global.clrCaptionText : global.clrInactiveCaptionText;
}

//=============================================================================
// Menus
//=============================================================================

void CMFCVisualManager::OnDrawMenuBorder(CDC* pDC, CMFCPopupMenu*, CRect rect) {
    Frame(pDC, rect, Global().clrBarLight, Global().clrBarDkShadow);
    Frame(pDC, Deflated(rect), Global().clrBarHilite, Global().clrBarShadow);
}

// Symbol: ?OnDrawMenuShadow@CMFCVisualManager@@UEAAXPEAVCDC@@AEBVCRect@@1HHHPEAVCBitmap@@2H@Z
extern "C" void MS_ABI impl__OnDrawMenuShadow_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z(
    CMFCVisualManager* pThis, CDC* pDC, const CRect& rectClient, const CRect& rectExclude, int nDepth, int iMinBrightness, int iMaxBrightness,
    CBitmap* pBmp, CBitmap* pBmp2, COLORREF color) { pThis->CMFCVisualManager::OnDrawMenuShadow(pDC, rectClient, rectExclude, nDepth, iMinBrightness, iMaxBrightness, pBmp, pBmp2, color); }
void CMFCVisualManager::OnDrawMenuShadow(CDC* pDC, const CRect& rectClient, const CRect&, int nDepth, int iMinBrightness,
                                         int iMaxBrightness, CBitmap* bottom, CBitmap* side, COLORREF rightToLeft) {
    if (Handle(pDC)) DrawingManager(*pDC).Shadow(rectClient, nDepth, iMinBrightness, iMaxBrightness, bottom, side, CLR_INVALID, !rightToLeft);
}

// Symbol: ?OnDrawMenuLabel@CMFCVisualManager@@UEAAKPEAVCDC@@VCRect@@@Z
extern "C" unsigned long MS_ABI impl__OnDrawMenuLabel_CMFCVisualManager__UEAAKPEAVCDC__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect) {
    const auto& global = Global();
    Fill(pDC, rect, global.brBtnFace);
    rect.top = rect.bottom - 2;
    Frame(pDC, rect, global.clrBtnShadow, global.clrBtnHilite);
    return global.clrBtnText;
}

void CMFCVisualManager::OnDrawMenuSystemButton(CDC* pDC, CRect rect, UINT uiSystemCommand, UINT nStyle, BOOL) {
    UINT state = 0;
    switch (uiSystemCommand) {
    case SC_CLOSE: state = DFCS_CAPTIONCLOSE; break;
    case SC_MINIMIZE: state = DFCS_CAPTIONMIN; break;
    case SC_RESTORE: state = DFCS_CAPTIONRESTORE; break;
    default: return;
    }
    if (nStyle & TBBS_PRESSED) state |= DFCS_PUSHED;
    if (nStyle & TBBS_DISABLED) state |= DFCS_INACTIVE;
    ::DrawFrameControl(Handle(pDC), rect, DFC_CAPTION, state);
}

void CMFCVisualManager::OnDrawTearOffCaption(CDC* pDC, CRect rect, BOOL bIsActive) {
    Fill(pDC, rect, Global().brBarFace);
    FillArea(pDC, Deflated(rect, 2, 1), bIsActive ? Global().clrActiveCaption : Global().clrInactiveCaption);
}

void CMFCVisualManager::OnDrawMenuResizeBar(CDC* pDC, CRect rect, int) { FillArea(pDC, rect, Global().clrInactiveCaption); }

void CMFCVisualManager::OnDrawMenuScrollButton(CDC* pDC, CRect rect, BOOL bIsScrollDown, BOOL bIsHighlited, BOOL, BOOL) {
    Fill(pDC, CRect(rect.left, rect.top - 2, rect.right, rect.bottom), Global().brBarFace);
    DrawImage(pDC, bIsScrollDown ? ArrowDown : ArrowUp, rect);
    if (bIsHighlited) Frame(pDC, rect, Global().clrBarHilite, Global().clrBarShadow);
}

// Symbol: ?OnHighlightMenuItem@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCToolBarMenuButton@@VCRect@@AEAK@Z
extern "C" void MS_ABI impl__OnHighlightMenuItem_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCToolBarMenuButton* pButton, CRect rect,
    unsigned long& clrText) { Fill(pDC, rect, Global().brHilite); }

// Symbol: ?GetHighlightedMenuItemTextColor@CMFCVisualManager@@UEAAKPEAVCMFCToolBarMenuButton@@@Z
extern "C" unsigned long MS_ABI impl__GetHighlightedMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton___Z(
    CMFCVisualManager* pThis, CMFCToolBarMenuButton* pButton) {
    return pButton && (pButton->m_nStyle & TBBS_DISABLED) ? Global().clrGrayedText : Global().clrTextHilite;
}

// Symbol: ?GetMenuItemTextColor@CMFCVisualManager@@UEAAKPEAVCMFCToolBarMenuButton@@HH@Z
extern "C" unsigned long MS_ABI impl__GetMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton__HH_Z(
    CMFCVisualManager* pThis, CMFCToolBarMenuButton* pButton, int bHighlighted, int bDisabled) {
    const auto& global = Global();
    if (bHighlighted) return bDisabled ? global.clrBtnFace : global.clrTextHilite;
    return bDisabled ? global.clrGrayedText : global.clrWindowText;
}

// Symbol: ?OnHighlightRarelyUsedMenuItems@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect) {
    Highlight(pDC, rect);
    Frame(pDC, rect, Global().clrBarShadow, Global().clrBarHilite);
}

void CMFCVisualManager::OnDrawMenuCheck(CDC* pDC, CMFCToolBarMenuButton* pButton, CRect rect, BOOL, BOOL bIsRadio) {
    DrawImage(pDC, bIsRadio ? Radio : Check, rect, pButton && (pButton->m_nStyle & TBBS_DISABLED) ? Gray : Black);
}

// A line before the arrow of a menu item that also has a command.
void CMFCVisualManager::OnDrawMenuItemButton(CDC* pDC, CMFCToolBarMenuButton*, CRect rectButton, BOOL bHighlight, BOOL) {
    const int margin = bHighlight ? 1 : 4;
    Frame(pDC, CRect(rectButton.left - 1, rectButton.top + margin, rectButton.left + 1, rectButton.bottom - margin),
          Global().clrBarShadow, Global().clrBarHilite);
}

int CMFCVisualManager::GetShowAllMenuItemsHeight(CDC*, const CSize&) { return ImageSize().cy + 2 * 3; }
// Symbol: ?GetShowAllMenuItemsHeight@CMFCVisualManager@@UEAAHPEAVCDC@@AEBVCSize@@@Z
extern "C" int MS_ABI impl__GetShowAllMenuItemsHeight_CMFCVisualManager__UEAAHPEAVCDC__AEBVCSize___Z(
    CMFCVisualManager* pThis, CDC* pDC, const CSize* pSize) { return pThis->CMFCVisualManager::GetShowAllMenuItemsHeight(pDC, *pSize); }

void CMFCVisualManager::OnDrawShowAllMenuItems(CDC* pDC, CRect rect, CMFCVisualManager::AFX_BUTTON_STATE) { DrawImage(pDC, ArrowShowAll, rect); }
// Symbol: ?OnDrawShowAllMenuItems@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@W4AFX_BUTTON_STATE@1@@Z
extern "C" void MS_ABI impl__OnDrawShowAllMenuItems_CMFCVisualManager__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_1__Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, CMFCVisualManager::AFX_BUTTON_STATE state) { pThis->CMFCVisualManager::OnDrawShowAllMenuItems(pDC, rect, state); }

// Symbol: ?OnFillCommandsListBackground@CMFCVisualManager@@UEAAKPEAVCDC@@VCRect@@H@Z
extern "C" unsigned long MS_ABI impl__OnFillCommandsListBackground_CMFCVisualManager__UEAAKPEAVCDC__VCRect__H_Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, int bIsSelected) {
    const auto& global = Global();
    if (!bIsSelected) {
        Fill(pDC, rect, global.brBarFace);
        return global.clrBarText;
    }
    Fill(pDC, rect, global.brHilite);
    // Inverts the outline of the item
    const CRect line = Deflated(rect);
    const HDC target = Handle(pDC);
    const HGDIOBJ old = ::SelectObject(target, ::GetStockObject(WHITE_BRUSH));
    ::PatBlt(target, line.left, line.top + 1, 1, line.Height() - 1, PATINVERT);
    ::PatBlt(target, line.left, line.top, line.Width() - 1, 1, PATINVERT);
    ::PatBlt(target, line.right - 1, line.top, 1, line.Height() - 1, PATINVERT);
    ::PatBlt(target, line.left + 1, line.bottom - 1, line.Width() - 1, 1, PATINVERT);
    ::SelectObject(target, old);
    return global.clrTextHilite;
}

void CMFCVisualManager::OnDrawMenuArrowOnCustomizeList(CDC* pDC, CRect rect, BOOL bSelected) {
    CRect arrow = rect;
    arrow.left = arrow.right - ImageSize().cx;
    DrawImage(pDC, ArrowRightLarge, arrow, bSelected ? White : Black);
    Frame(pDC, CRect(arrow.left - 3, rect.top + 2, arrow.left - 1, rect.bottom - 2), Global().clrBtnShadow, Global().clrBtnHilite);
}

//=============================================================================
// Toolbar buttons
//=============================================================================

// Symbol: ?OnFillButtonInterior@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCToolBarButton@@VCRect@@W4AFX_BUTTON_STATE@1@@Z
extern "C" void MS_ABI impl__OnFillButtonInterior_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1__Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCToolBarButton* pButton, CRect rect, int state) {
    if (!pButton || !Of(pThis).m_bEnableToolbarButtonFill || state == CMFCVisualManager::ButtonsIsHighlighted) return;
    if (pButton->m_nStyle & (TBBS_CHECKED | TBBS_INDETERMINATE)) Fill(pDC, Deflated(rect, 2), Global().brLight);
}

void CMFCVisualManager::OnDrawButtonBorder(CDC* pDC, CMFCToolBarButton* pButton, CRect rect, CMFCVisualManager::AFX_BUTTON_STATE state) {
    const auto& global = Global();
    const COLORREF shadow = Is(pButton, impl__GetThisClass_CMFCOutlookBarPaneButton__SAPEAUCRuntimeClass__XZ()) ? global.clrBarDkShadow : global.clrBarShadow;
    if (state == ButtonsIsPressed) Frame(pDC, rect, shadow, global.clrBarHilite);
    else if (state == ButtonsIsHighlighted) Frame(pDC, rect, global.clrBarHilite, shadow);
}
// Symbol: ?OnDrawButtonBorder@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCToolBarButton@@VCRect@@W4AFX_BUTTON_STATE@1@@Z
extern "C" void MS_ABI impl__OnDrawButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1__Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCToolBarButton* pButton, CRect rect, CMFCVisualManager::AFX_BUTTON_STATE state) { pThis->CMFCVisualManager::OnDrawButtonBorder(pDC, pButton, rect, state); }

// Symbol: ?OnDrawButtonSeparator@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCToolBarButton@@VCRect@@W4AFX_BUTTON_STATE@1@H@Z
extern "C" void MS_ABI impl__OnDrawButtonSeparator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1_H_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCToolBarButton* pButton, CRect rect, CMFCVisualManager::AFX_BUTTON_STATE state, int bHorz) { pThis->OnDrawButtonBorder(pDC, pButton, rect, state); }

// Symbol: ?GetToolbarButtonTextColor@CMFCVisualManager@@UEAAKPEAVCMFCToolBarButton@@W4AFX_BUTTON_STATE@1@@Z
extern "C" unsigned long MS_ABI impl__GetToolbarButtonTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_1__Z(
    CMFCVisualManager* pThis, CMFCToolBarButton* pButton, int state) {
    const auto& global = Global();
    if (Is(pButton, impl__GetThisClass_CMFCOutlookBarPaneButton__SAPEAUCRuntimeClass__XZ())) return global.clrWindow;
    if (pButton && (pButton->m_nStyle & TBBS_DISABLED)) return global.clrGrayedText;
    return state == CMFCVisualManager::ButtonsIsHighlighted ? global.clrBtnText : global.clrBarText;
}

COLORREF CMFCVisualManager::GetToolbarDisabledTextColor() { return Global().clrGrayedText; }
COLORREF CMFCVisualManager::GetToolbarHighlightColor() { return Global().clrBarFace; }
// Symbol: ?GetToolbarDisabledTextColor@CMFCVisualManager@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__GetToolbarDisabledTextColor_CMFCVisualManager__UEAAKXZ(CMFCVisualManager* pThis) { return pThis->CMFCVisualManager::GetToolbarDisabledTextColor(); }
// Symbol: ?GetToolbarHighlightColor@CMFCVisualManager@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__GetToolbarHighlightColor_CMFCVisualManager__UEAAKXZ(CMFCVisualManager* pThis) { return pThis->CMFCVisualManager::GetToolbarHighlightColor(); }

void CMFCVisualManager::OnDrawComboDropButton(CDC* pDC, CRect rect, BOOL bDisabled, BOOL bIsDropped, BOOL bIsHighlighted, CMFCToolBarComboBoxButton*) {
    const auto& global = Global();
    Fill(pDC, rect, global.brBarFace);
    Frame(pDC, rect, global.clrBarHilite);
    if (bIsDropped) {
        rect.OffsetRect(1, 1);
        Frame(pDC, rect, global.clrBarShadow, global.clrBarHilite);
    } else if (bIsHighlighted) {
        Frame(pDC, rect, global.clrBarHilite, global.clrBarShadow);
    }
    DrawImage(pDC, ArrowDown, rect, bDisabled ? Gray : Black);
}

void CMFCVisualManager::OnDrawComboBorder(CDC* pDC, CRect rect, BOOL, BOOL bIsDropped, BOOL bIsHighlighted, CMFCToolBarComboBoxButton*) {
    if (bIsDropped || bIsHighlighted) Frame(pDC, rect, Global().clrBarShadow, Global().clrBarHilite);
}

void CMFCVisualManager::OnDrawEditBorder(CDC* pDC, CRect rect, BOOL, BOOL bIsHighlighted, CMFCToolBarEditBoxButton*) {
    if (bIsHighlighted) ::DrawEdge(Handle(pDC), rect, EDGE_SUNKEN, BF_RECT);
}

//=============================================================================
// Captions and frames of panes
//=============================================================================

void CMFCVisualManager::OnDrawCaptionButton(CDC* dc, CMFCCaptionButton* button, BOOL active, BOOL horizontal, BOOL maximized, BOOL disabled, int image) {
    openmfc::detail::visual::DrawCaptionButton(dc, button, active, horizontal, maximized, disabled, image);
}
// Symbol: ?OnDrawCaptionButton@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCCaptionButton@@HHHHH@Z
extern "C" void MS_ABI impl__OnDrawCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCCaptionButton* pButton, int active, int horizontal, BOOL maximized, int disabled, int image) { pThis->CMFCVisualManager::OnDrawCaptionButton(pDC, pButton, active, horizontal, maximized, disabled, image); }

// Symbol: ?OnFillMiniFrameCaption@CMFCVisualManager@@UEAAKPEAVCDC@@VCRect@@PEAVCPaneFrameWnd@@H@Z
extern "C" unsigned long MS_ABI impl__OnFillMiniFrameCaption_CMFCVisualManager__UEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rectCaption, CPaneFrameWnd* pFrameWnd, int bActive) {
    const auto& global = Global();
    Fill(pDC, rectCaption, bActive ? global.clrActiveCaption : global.clrInactiveCaption);
    return bActive ? global.clrCaptionText : global.clrInactiveCaptionText;
}

void CMFCVisualManager::OnDrawMiniFrameBorder(CDC* pDC, CPaneFrameWnd*, CRect rectBorder, CRect rectBorderSize) {
    const auto& global = Global();
    Frame(pDC, rectBorder, global.clrBarFace, global.clrBarDkShadow);
    Frame(pDC, Deflated(rectBorder), global.clrBarHilite, global.clrBarShadow);
    rectBorder.DeflateRect(rectBorderSize.right - 1, rectBorderSize.top - 1);
    Frame(pDC, rectBorder, global.clrBarFace);
    rectBorder.InflateRect(1, 1);
    Frame(pDC, rectBorder, global.clrBarFace);
}

void CMFCVisualManager::OnDrawFloatingToolbarBorder(CDC* pDC, CMFCToolBar*, CRect rectBorder, CRect) {
    const auto& global = Global();
    Frame(pDC, rectBorder, global.clrBarFace, global.clrBarDkShadow);
    Frame(pDC, Deflated(rectBorder), global.clrBarHilite, global.clrBarShadow);
    Frame(pDC, Deflated(rectBorder, 2), global.clrBarFace);
}
// Symbol: ?OnDrawFloatingToolbarBorder@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCBaseToolBar@@VCRect@@2@Z
extern "C" void MS_ABI impl__OnDrawFloatingToolbarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCBaseToolBar* pBar, CRect rectBorder, CRect rect) { pThis->CMFCVisualManager::OnDrawFloatingToolbarBorder(pDC, nullptr, rectBorder, rect); }

// The sizes of the border are the right and bottom ends of the lines measured from the corner.
// Symbol: ?OnDrawAutoHideButtonBorder@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@1PEAVCMFCAutoHideButton@@@Z
extern "C" void MS_ABI impl__OnDrawAutoHideButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rectBounds, CRect rectBorderSize, void* pButton) {
    const COLORREF color = Global().clrBarShadow;
    const CRect& all = rectBounds;
    const CRect& size = rectBorderSize;
    if (size.left > 0) FillArea(pDC, all.left, all.top, all.left + size.left, all.bottom, color);
    if (size.top > 0) FillArea(pDC, all.left, all.top, all.right, all.top + size.top, color);
    if (size.right > 0) FillArea(pDC, all.right - size.right, all.top, all.right, all.bottom, color);
    if (size.bottom > 0) FillArea(pDC, all.left, all.bottom - size.bottom, all.right, all.bottom, color);
}
// Symbol: ?OnFillAutoHideButtonBackground@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@PEAVCMFCAutoHideButton@@@Z
extern "C" void MS_ABI impl__OnFillAutoHideButtonBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, void* pButton) { Fill(pDC, rect, Global().brBarFace); }
// Symbol: ?GetAutoHideButtonTextColor@CMFCVisualManager@@UEAAKPEAVCMFCAutoHideButton@@@Z
extern "C" unsigned long MS_ABI impl__GetAutoHideButtonTextColor_CMFCVisualManager__UEAAKPEAVCMFCAutoHideButton___Z(
    CMFCVisualManager* pThis, void* pButton) { return Global().clrBarText; }

// Symbol: ?GetSmartDockingBaseGuideColors@CMFCVisualManager@@UEAAXAEAK0@Z
extern "C" void MS_ABI impl__GetSmartDockingBaseGuideColors_CMFCVisualManager__UEAAXAEAK0_Z(
    CMFCVisualManager* pThis, unsigned long& clrBaseGroupBackground, unsigned long& clrBaseGroupBorder) {
    clrBaseGroupBackground = Global().clrBarFace;
    clrBaseGroupBorder = Global().clrBarShadow;
}
// Symbol: ?GetSmartDockingHighlightToneColor@CMFCVisualManager@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__GetSmartDockingHighlightToneColor_CMFCVisualManager__UEAAKXZ(
    CMFCVisualManager* pThis) { return Global().clrActiveCaption; }

// Symbol: ?OnSetWindowRegion@CMFCVisualManager@@UEAAHPEAVCWnd@@VCSize@@@Z
extern "C" int MS_ABI impl__OnSetWindowRegion_CMFCVisualManager__UEAAHPEAVCWnd__VCSize___Z(
    CMFCVisualManager* pThis, CWnd* pWnd, CSize sizeWindow) {
    return openmfc::detail::visual::HasRibbonCaption(pWnd) && openmfc::detail::visual::SetWindowRegion(pWnd, sizeWindow);
}
// Symbol: ?OnActivateApp@CMFCVisualManager@@UEAAXPEAVCWnd@@H@Z
extern "C" void MS_ABI impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z(
    CMFCVisualManager* pThis, CWnd* pWnd, int bActive) {}
// Symbol: ?OnNcActivate@CMFCVisualManager@@UEAAHPEAVCWnd@@H@Z
extern "C" int MS_ABI impl__OnNcActivate_CMFCVisualManager__UEAAHPEAVCWnd__H_Z(
    CMFCVisualManager* pThis, CWnd* pWnd, int bActive) { return FALSE; }
// Symbol: ?OnNcPaint@CMFCVisualManager@@UEAAHPEAVCWnd@@AEBVCObList@@VCRect@@@Z
extern "C" int MS_ABI impl__OnNcPaint_CMFCVisualManager__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z(
    CMFCVisualManager* pThis, CWnd* pWnd, const CObList& lstSysButtons, CRect rect) { return FALSE; }
// Symbol: ?OnEraseMDIClientArea@CMFCVisualManager@@UEAAHPEAVCDC@@VCRect@@@Z
extern "C" int MS_ABI impl__OnEraseMDIClientArea_CMFCVisualManager__UEAAHPEAVCDC__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect) { return FALSE; }
// Symbol: ?GetNcBtnSize@CMFCVisualManager@@UEBA?AVCSize@@H@Z
extern "C" CSize* MS_ABI impl__GetNcBtnSize_CMFCVisualManager__UEBA_AVCSize__H_Z(
    const CMFCVisualManager* pThis, CSize* pRet, int bHorz) { return ::new (pRet) CSize(0, 0); }

//=============================================================================
// Caption bars, status bars and the Outlook bar
//=============================================================================

// Symbol: ?GetCaptionBarTextColor@CMFCVisualManager@@UEAAKPEAVCMFCCaptionBar@@@Z
extern "C" unsigned long MS_ABI impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z(
    CMFCVisualManager* pThis, CMFCCaptionBar* pBar) { return Global().clrWindow; }

// Symbol: ?OnDrawCaptionBarInfoArea@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCCaptionBar@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawCaptionBarInfoArea_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCCaptionBar* pBar, CRect rect) {
    const auto& global = Global();
    ::FillRect(Handle(pDC), rect, ::GetSysColorBrush(COLOR_INFOBK));
    Frame(pDC, rect, global.clrBarShadow, global.clrBarHilite);
    Frame(pDC, Deflated(rect), global.clrBarHilite, global.clrBarShadow);
}

// Symbol: ?OnDrawCaptionBarBorder@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCCaptionBar@@VCRect@@KH@Z
extern "C" void MS_ABI impl__OnDrawCaptionBarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCCaptionBar* pBar, CRect rect,
    unsigned long clrBarBorder, int bFlatBorder) {
    const auto& global = Global();
    if (clrBarBorder == CLR_INVALID) Fill(pDC, rect, global.brBarFace);
    else Fill(pDC, rect, clrBarBorder);
    if (!bFlatBorder) Frame(pDC, rect, global.clrBarHilite, global.clrBarShadow);
}

// Symbol: ?OnFillCaptionBarButton@CMFCVisualManager@@UEAAKPEAVCDC@@PEAVCMFCCaptionBar@@VCRect@@HHHHH@Z
extern "C" unsigned long MS_ABI impl__OnFillCaptionBarButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCCaptionBar* pBar, CRect rect,
    int bIsPressed, int bIsHighlighted, int bIsDisabled,
    int bHasDropDownArrow, int bIsSysButton) { return CLR_INVALID; }

// Symbol: ?OnDrawCaptionBarButtonBorder@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCCaptionBar@@VCRect@@HHHHH@Z
extern "C" void MS_ABI impl__OnDrawCaptionBarButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCCaptionBar* pBar, CRect rect,
    int bIsPressed, int bIsHighlighted, int bIsDisabled, int bHasDropDownArrow, int bIsSysButton) {
    const auto& global = Global();
    if (bIsPressed) Frame(pDC, rect, global.clrBarDkShadow, global.clrBarHilite);
    else if (bIsHighlighted) Frame(pDC, rect, global.clrBarHilite, global.clrBarDkShadow);
}

void CMFCVisualManager::OnDrawStatusBarPaneBorder(CDC* pDC, CMFCStatusBar*, CRect rectPane, UINT, UINT nStyle) {
    if (nStyle & SBPS_NOBORDERS) return;
    const auto& global = Global();
    if (nStyle & SBPS_POPOUT) Frame(pDC, rectPane, global.clrBarHilite, global.clrBarShadow);
    else Frame(pDC, rectPane, global.clrBarShadow, global.clrBarHilite);
}

// Symbol: ?GetStatusBarPaneTextColor@CMFCVisualManager@@UEAAKPEAVCMFCStatusBar@@PEAVCMFCStatusBarPaneInfo@@@Z
extern "C" unsigned long MS_ABI impl__GetStatusBarPaneTextColor_CMFCVisualManager__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z(
    CMFCVisualManager* pThis, CMFCStatusBar* pStatusBar, CMFCStatusBarPaneInfo* pPane) {
    const auto& global = Global();
    const auto* info = reinterpret_cast<const PaneInfo*>(pPane);
    if (!info) return global.clrBtnText;
    if (info->nStyle & SBPS_DISABLED) return global.clrGrayedText;
    return info->clrText == CLR_INVALID ? global.clrBtnText : info->clrText;
}

void CMFCVisualManager::OnDrawStatusBarProgress(CDC* pDC, CMFCStatusBar*, CRect rectProgress, int nProgressTotal, int nProgressCurr,
                                                COLORREF clrBar, COLORREF clrProgressBarDest, COLORREF clrProgressText, BOOL bProgressText) {
    if (!Handle(pDC) || !nProgressTotal) return;
    CRect complete = rectProgress;
    complete.right = complete.left + nProgressCurr * complete.Width() / nProgressTotal;
    if (clrProgressBarDest == CLR_INVALID) Fill(pDC, complete, clrBar);
    else DrawingManager(*pDC).Gradient(complete, clrBar, clrProgressBarDest, FALSE);
    if (!bProgressText) return;

    // The text has another colour on the finished part.
    CString text;
    text.Format(L"%d%%", nProgressCurr * 100 / nProgressTotal);
    const UINT format = DT_CENTER | DT_VCENTER | DT_SINGLELINE;
    const HDC target = Handle(pDC);
    const COLORREF old = ::SetTextColor(target, Global().clrBarText);
    Text(pDC, text, rectProgress, format);
    const HRGN clip = ::CreateRectRgnIndirect(complete);
    ::SelectClipRgn(target, clip);
    ::DeleteObject(clip);
    ::SetTextColor(target, clrProgressText);
    Text(pDC, text, rectProgress, format);
    ::SelectClipRgn(target, nullptr);
    ::SetTextColor(target, old);
}

// Marlett has the pattern of the size box as a letter.
void CMFCVisualManager::OnDrawStatusBarSizeBox(CDC* pDC, CMFCStatusBar*, CRect rect) {
    const HDC target = Handle(pDC);
    const HGDIOBJ font = ::SelectObject(target, Handle(Global().fontMarlett));
    const UINT align = ::SetTextAlign(target, TA_RIGHT | TA_BOTTOM);
    const COLORREF color = ::SetTextColor(target, Global().clrBarShadow);
    ::ExtTextOutW(target, rect.right, rect.bottom, ETO_CLIPPED, rect, L"o", 1, nullptr);
    ::SelectObject(target, font);
    ::SetTextColor(target, color);
    ::SetTextAlign(target, align);
}

// Symbol: ?OnFillOutlookPageButton@CMFCVisualManager@@UEAAXPEAVCDC@@AEBVCRect@@HHAEAK@Z
extern "C" void MS_ABI impl__OnFillOutlookPageButton_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z(
    CMFCVisualManager* pThis, CDC* pDC, const CRect& rect, int bIsHighlighted,
    int bIsPressed, unsigned long& clrText) {
    Fill(pDC, rect, Global().brBarFace);
    clrText = Global().clrBarText;
}
void CMFCVisualManager::OnDrawOutlookPageButtonBorder(CDC* pDC, CRect& rect, BOOL bIsHighlighted, BOOL bIsPressed) {
    const auto& global = Global();
    if (bIsHighlighted && bIsPressed) {
        Frame(pDC, rect, global.clrBarDkShadow, global.clrBarFace);
        rect.DeflateRect(1, 1);
        Frame(pDC, rect, global.clrBarShadow, global.clrBarHilite);
    } else {
        if (bIsHighlighted || bIsPressed) {
            Frame(pDC, rect, global.clrBarFace, global.clrBarDkShadow);
            rect.DeflateRect(1, 1);
        }
        Frame(pDC, rect, global.clrBarHilite, global.clrBarShadow);
    }
    rect.DeflateRect(1, 1);
}
void CMFCVisualManager::OnDrawOutlookBarSplitter(CDC* pDC, CRect rect) {
    Fill(pDC, rect, Global().brBarFace);
    Frame(pDC, rect, Global().clrBarHilite, Global().clrBarShadow);
}
// Symbol: ?OnFillOutlookBarCaption@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@AEAK@Z
extern "C" void MS_ABI impl__OnFillOutlookBarCaption_CMFCVisualManager__UEAAXPEAVCDC__VCRect__AEAK_Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rectCaption, unsigned long& clrText) {
    FillArea(pDC, rectCaption, Global().clrBarShadow);
    clrText = Global().clrBarHilite;
}

//=============================================================================
// Tabs
//=============================================================================

// Symbol: ?OnEraseTabsArea@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@PEBVCMFCBaseTabCtrl@@@Z
extern "C" void MS_ABI impl__OnEraseTabsArea_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, const CMFCBaseTabCtrl* pTabWnd) { openmfc::detail::visual::EraseTabs(openmfc::detail::visual::TabStyle::Classic, pDC, rect, pTabWnd); }
// Symbol: ?OnEraseTabsButton@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@PEAVCMFCButton@@PEAVCMFCBaseTabCtrl@@@Z
extern "C" void MS_ABI impl__OnEraseTabsButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, CMFCButton* pButton,
    CMFCBaseTabCtrl* pTabWnd) { openmfc::detail::visual::EraseTabs(openmfc::detail::visual::TabStyle::Classic, pDC, rect, pTabWnd, pButton); }
// Symbol: ?OnEraseTabsFrame@CMFCVisualManager@@UEAAHPEAVCDC@@VCRect@@PEBVCMFCBaseTabCtrl@@@Z
extern "C" int MS_ABI impl__OnEraseTabsFrame_CMFCVisualManager__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, const CMFCBaseTabCtrl* pTabWnd) {
    // The page continues the colour of the active tab.
    const COLORREF own = pTabWnd ? pTabWnd->GetTabBkColor(pTabWnd->GetActiveTab()) : CLR_INVALID;
    if (own == CLR_INVALID) return FALSE;
    if (Handle(pDC)) FillArea(pDC, rect, own);
    return TRUE;
}

void CMFCVisualManager::OnDrawTab(CDC* dc, CRect bounds, int index, BOOL active, const CMFCBaseTabCtrl* tabs) {
    openmfc::detail::visual::DrawTab(openmfc::detail::visual::TabStyle::Classic, dc, bounds, index, active, tabs);
}
// Symbol: ?OnFillTab@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@PEAVCBrush@@HHPEBVCMFCBaseTabCtrl@@@Z
extern "C" void MS_ABI impl__OnFillTab_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rectFill, CBrush* pbrFill,
    int iTab, int bIsActive, const CMFCBaseTabCtrl* pTabWnd) {
    const auto* styled = openmfc::detail::visual::StyledTabs(pTabWnd);
    const bool page = bIsActive && styled && (styled->IsOneNoteStyle() || styled->IsVS2005Style() || styled->IsLeftRightRounded()) &&
                      pTabWnd->GetTabBkColor(iTab) == CLR_INVALID;
    if (page) Fill(pDC, rectFill, Global().brWindow);
    else if (pbrFill) Fill(pDC, rectFill, *pbrFill);
}
void CMFCVisualManager::OnDrawTabContent(CDC* dc, CRect bounds, int index, BOOL active, const CMFCBaseTabCtrl* tabs, COLORREF text) {
    openmfc::detail::visual::DrawTabContent(dc, bounds, index, active, tabs, text);
}

void CMFCVisualManager::OnDrawTabCloseButton(CDC* pDC, CRect rect, const CMFCBaseTabCtrl*, BOOL bIsHilited, BOOL bIsPressed, BOOL) {
    const auto& global = Global();
    if (bIsHilited) Fill(pDC, rect, global.brBarFace);
    DrawImage(pDC, Close, rect);
    if (!bIsHilited) return;
    if (bIsPressed) Frame(pDC, rect, global.clrBarDkShadow, global.clrBarHilite);
    else Frame(pDC, rect, global.clrBarHilite, global.clrBarDkShadow);
}

void CMFCVisualManager::OnDrawTabsButtonBorder(CDC* pDC, CRect& rect, CMFCButton* pButton, UINT uiState, CMFCBaseTabCtrl*) {
    const auto& global = Global();
    if ((uiState & ODS_SELECTED) || ButtonMembers::IsPressed(pButton)) {
        Frame(pDC, rect, global.clrBarDkShadow, global.clrBarHilite);
        rect.left += 2;
        rect.top += 2;
    } else {
        Frame(pDC, rect, global.clrBarHilite, global.clrBarDkShadow);
    }
    rect.DeflateRect(2, 2);
}

// Tabs on a dialog have the colours of buttons.
// Symbol: ?GetTabFrameColors@CMFCVisualManager@@UEAAXPEBVCMFCBaseTabCtrl@@AEAK11111AEAPEAVCBrush@@2@Z
extern "C" void MS_ABI impl__GetTabFrameColors_CMFCVisualManager__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z(
    CMFCVisualManager* pThis, const CMFCBaseTabCtrl* pTabWnd, unsigned long& clrDark,
    unsigned long& clrBlack, unsigned long& clrHighlight, unsigned long& clrFace,
    unsigned long& clrDarkShadow, unsigned long& clrLight, CBrush*& pbrFace, CBrush*& pbrBlack) {
    auto& global = Global();
    if (pTabWnd && TabsOnDialog(pTabWnd)) {
        clrDark = global.clrBtnShadow;
        clrBlack = global.clrBtnText;
        clrHighlight = pTabWnd->IsVS2005Style() ? global.clrBtnShadow : global.clrBtnHilite;
        clrFace = global.clrBtnFace;
        clrDarkShadow = global.clrBtnDkShadow;
        clrLight = global.clrBtnLight;
        pbrFace = &global.brBtnFace;
    } else {
        clrDark = global.clrBarShadow;
        clrBlack = global.clrBarText;
        clrHighlight = pTabWnd && pTabWnd->IsVS2005Style() ? global.clrBarShadow : global.clrBarHilite;
        clrFace = global.clrBarFace;
        clrDarkShadow = global.clrBarDkShadow;
        clrLight = global.clrBarLight;
        pbrFace = &global.brBarFace;
    }
    pbrBlack = &global.brBlack;
}

// Symbol: ?OnDrawTabResizeBar@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCBaseTabCtrl@@HVCRect@@PEAVCBrush@@PEAVCPen@@@Z
extern "C" void MS_ABI impl__OnDrawTabResizeBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCBaseTabCtrl* pTabWnd, int bIsHorz,
    CRect rect, CBrush* pbrFace, CPen* pPen) { openmfc::detail::visual::DrawResizeBar(pDC, rect, pTabWnd, bIsHorz, pbrFace, pPen); }

//=============================================================================
// Headers, property sheets, property grids and tasks panes
//=============================================================================

// Symbol: ?OnFillHeaderCtrlBackground@CMFCVisualManager@@UEAAXPEAVCMFCHeaderCtrl@@PEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillHeaderCtrlBackground_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z(
    CMFCVisualManager* pThis, CMFCHeaderCtrl* pCtrl, CDC* pDC, CRect rect) {
    if (pCtrl) Fill(pDC, rect, HeaderOnDialog(pCtrl) ? Global().brBtnFace : Global().brBarFace);
}
void CMFCVisualManager::OnDrawHeaderCtrlBorder(CMFCHeaderCtrl* pCtrl, CDC* pDC, CRect& rect, BOOL bIsPressed, BOOL) {
    if (!pCtrl) return;
    const auto& global = Global();
    const bool dialog = HeaderOnDialog(pCtrl);
    const COLORREF shadow = dialog ? global.clrBtnShadow : global.clrBarShadow;
    if (bIsPressed) {
        Frame(pDC, rect, shadow);
        ++rect.left;
        ++rect.top;
    } else {
        Frame(pDC, rect, dialog ? global.clrBtnHilite : global.clrBarHilite, shadow);
    }
}
void CMFCVisualManager::OnDrawHeaderCtrlSortArrow(CMFCHeaderCtrl* pCtrl, CDC* pDC, CRect& rect, BOOL bIsUp) {
    if (pCtrl) impl__DoDrawHeaderSortArrow_CMFCVisualManager__QEAAXPEAVCDC__VCRect__HH_Z(this, pDC, rect, bIsUp, HeaderOnDialog(pCtrl));
}

// Symbol: ?DoDrawHeaderSortArrow@CMFCVisualManager@@QEAAXPEAVCDC@@VCRect@@HH@Z
extern "C" void MS_ABI impl__DoDrawHeaderSortArrow_CMFCVisualManager__QEAAXPEAVCDC__VCRect__HH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, int bIsUp, int bUseBtnPalette) {
    const auto& global = Global();
    const int middle = rect.CenterPoint().x;
    const PenScope light(pDC, bUseBtnPalette ? global.clrBtnHilite : global.clrBarHilite);
    if (bIsUp) {
        light.Move(rect.left, rect.bottom);
        light.To(rect.right, rect.bottom);
        light.To(middle, rect.top);
    } else {
        light.Move(rect.right, rect.top);
        light.To(middle, rect.bottom);
    }
    const PenScope dark(pDC, bUseBtnPalette ? global.clrBtnDkShadow : global.clrBarDkShadow);
    if (bIsUp) {
        dark.To(rect.left, rect.bottom);
    } else {
        dark.To(rect.left, rect.top);
        dark.To(rect.right, rect.top);
    }
}

// Symbol: ?OnDrawPropertySheetListItem@CMFCVisualManager@@UEAAKPEAVCDC@@PEAVCMFCPropertySheet@@VCRect@@HH@Z
extern "C" unsigned long MS_ABI impl__OnDrawPropertySheetListItem_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z(
    CMFCVisualManager* pThis, CDC* pDC, void* pParent, CRect rect, int bIsHighlighted, int bIsSelected) {
    COLORREF text = CLR_INVALID;
    if (bIsSelected) {
        Fill(pDC, rect, Global().brHilite);
        text = Global().clrTextHilite;
    }
    if (bIsHighlighted) ::DrawFocusRect(Handle(pDC), rect);
    return text;
}

// Symbol: ?GetPropertyGridGroupColor@CMFCVisualManager@@UEAAKPEAVCMFCPropertyGridCtrl@@@Z
extern "C" unsigned long MS_ABI impl__GetPropertyGridGroupColor_CMFCVisualManager__UEAAKPEAVCMFCPropertyGridCtrl___Z(
    CMFCVisualManager* pThis, CMFCPropertyGridCtrl* pGrid) {
    return GridOnBar(pGrid) ? Global().clrBarFace : Global().clrBtnFace;
}
// Symbol: ?GetPropertyGridGroupTextColor@CMFCVisualManager@@UEAAKPEAVCMFCPropertyGridCtrl@@@Z
extern "C" unsigned long MS_ABI impl__GetPropertyGridGroupTextColor_CMFCVisualManager__UEAAKPEAVCMFCPropertyGridCtrl___Z(
    CMFCVisualManager* pThis, CMFCPropertyGridCtrl* pGrid) {
    return GridOnBar(pGrid) ? Global().clrBarDkShadow : Global().clrBtnDkShadow;
}

// Symbol: ?OnFillTasksPaneBackground@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillTasksPaneBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect) { Fill(pDC, rect, Global().brWindow); }

void CMFCVisualManager::OnDrawTasksGroupCaption(CDC* dc, CMFCTasksPaneTaskGroup* item, BOOL hot, BOOL selected, BOOL collapse) {
    const auto* group = reinterpret_cast<const TaskGroup*>(item);
    const auto* pane = PaneOf(group);
    if (!dc || !pane) return;
    const auto& global = Global();
    const CRect rect = group->m_rect;
    FillArea(dc, rect, group->m_bIsSpecial ? global.clrHilite : global.clrBarFace);

    CRect text = rect;
    const int horizontal = Offset(pane->m_nGroupCaptionHorzOffset, m_nGroupCaptionHorzOffset);
    if (group->m_hIcon) {
        constexpr int iconOffset = 5;
        OnDrawTasksGroupIcon(dc, item, iconOffset, hot, selected, collapse);
        text.left += group->m_sizeIcon.cx + iconOffset;
    } else {
        text.left += horizontal;
    }
    text.top += Offset(pane->m_nGroupCaptionVertOffset, m_nGroupCaptionVertOffset);
    text.right -= collapse ? rect.Height() : horizontal;

    COLORREF color = group->m_clrText;
    if (collapse && hot && group->m_clrTextHot != CLR_INVALID) color = group->m_clrTextHot;
    if (color == CLR_INVALID) color = group->m_bIsSpecial ? global.clrWindow : global.clrWindowText;
    {
        const TextScope scope(dc, color, Handle(global.fontBold));
        Text(dc, group->m_strName, text, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    }
    if (!collapse) return;

    const CSize size = ImageSize();
    const CRect button(CPoint(rect.right - (rect.Height() + size.cx) / 2 - 1, rect.top + (rect.Height() - size.cy - 1) / 2), size);
    if (hot) Frame(dc, button, global.clrWindow, global.clrBarShadow);
    DrawImage(dc, group->m_bIsCollapsed ? ArrowDown : ArrowUp, button);
}

// Symbol: ?OnDrawTasksGroupIcon@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCTasksPaneTaskGroup@@HHHH@Z
extern "C" void MS_ABI impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCTasksPaneTaskGroup* pGroup,
    int nIconHOffset, int bIsHighlighted, int bIsSelected, int bCanCollapse) {
    const auto* group = reinterpret_cast<const TaskGroup*>(pGroup);
    if (!group || !group->m_hIcon) return;
    // In the middle of the space for the text, or at the bottom if that is too low.
    const CRect& rect = group->m_rect;
    const auto* pane = PaneOf(group);
    const int text = Offset(pane ? pane->m_nGroupCaptionVertOffset : -1, Of(pThis).m_nGroupCaptionVertOffset);
    const int below = std::max<int>(0, (rect.Height() - text - group->m_sizeIcon.cy) / 2);
    ::DrawIconEx(Handle(pDC), rect.left + std::max(0, nIconHOffset / 2), rect.bottom - group->m_sizeIcon.cy - below, group->m_hIcon, 0, 0, 0, nullptr, DI_NORMAL);
}

// Symbol: ?OnFillTasksGroupInterior@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@H@Z
extern "C" void MS_ABI impl__OnFillTasksGroupInterior_CMFCVisualManager__UEAAXPEAVCDC__VCRect__H_Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, int bIsSpecial) {}

void CMFCVisualManager::OnDrawTasksGroupAreaBorder(CDC* pDC, CRect rect, BOOL special, BOOL noTitle) {
    const PenScope pen(pDC, special ? Global().penHilite : Global().penBarFace);
    pen.Move(rect.left, rect.top);
    pen.To(rect.left, rect.bottom - 1);
    pen.To(rect.right - 1, rect.bottom - 1);
    pen.To(rect.right - 1, rect.top);
    if (noTitle) pen.To(rect.left, rect.top);
    else pen.To(rect.right - 1, rect.top - 1);
}

void CMFCVisualManager::OnDrawTask(CDC* dc, CMFCTasksPaneTask* item, CImageList* images, BOOL hot, BOOL) {
    const auto* task = reinterpret_cast<const TaskItem*>(item);
    if (!dc || !task || !images) return;
    const auto& global = Global();
    CRect rect = task->m_rect;
    if (task->m_bIsSeparator) {
        const PenScope pen(dc, global.penBarFace);
        pen.Line(rect.left, rect.CenterPoint().y, rect.right, rect.CenterPoint().y);
        return;
    }

    int width = 0, height = 0;
    ::ImageList_GetIconSize(images->GetSafeHandle(), &width, &height);
    if (task->m_nIcon >= 0 && width > 0) ::ImageList_Draw(images->GetSafeHandle(), task->m_nIcon, Handle(dc), rect.left, rect.top, ILD_TRANSPARENT);
    const auto* pane = PaneOf(task->m_pGroup);
    rect.left += width + Offset(pane ? pane->m_nTasksIconHorzOffset : -1, m_nTasksIconHorzOffset);

    // A task without a command is a label.
    const bool label = !task->m_uiCommandID;
    const CFont* font = label ? (task->m_bIsBold ? &global.fontBold : nullptr) : (task->m_bEnabled && hot ? &global.fontUnderline : nullptr);
    COLORREF color = global.clrWindowText;
    if (!label && !task->m_bEnabled) color = global.clrGrayedText;
    else if (!label && hot && task->m_clrTextHot != CLR_INVALID) color = task->m_clrTextHot;
    else if (task->m_clrText != CLR_INVALID) color = task->m_clrText;
    const bool wrap = pane && (label ? pane->m_bWrapLabels : pane->m_bWrapTasks);
    const TextScope scope(dc, color, font ? Handle(*font) : nullptr);
    Text(dc, task->m_strName, rect, wrap ? DT_WORDBREAK : DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
}

//=============================================================================
// Controls
//=============================================================================

void CMFCVisualManager::OnDrawScrollButtons(CDC* pDC, const CRect& rect, const int nBorderSize, int iImage, BOOL bHilited) {
    const auto& global = Global();
    Fill(pDC, CRect(rect.left, rect.top - nBorderSize, rect.right, rect.bottom), global.brBarFace);
    if (bHilited) {
        Highlight(pDC, rect);
        Frame(pDC, rect, global.clrBarHilite, global.clrBarDkShadow);
    }
    DrawImage(pDC, iImage, rect);
}

void CMFCVisualManager::OnDrawToolBoxFrame(CDC* pDC, const CRect& rect) { Frame(pDC, rect, Global().clrBarFace); }

void CMFCVisualManager::OnDrawExpandingBox(CDC* pDC, CRect rect, BOOL bIsOpened, COLORREF colorBox) {
    Frame(pDC, rect, colorBox);
    const CPoint center = rect.CenterPoint();
    const PenScope pen(pDC, Global().clrBarText);
    pen.Line(rect.left + 2, center.y, rect.right - 2, center.y);
    if (!bIsOpened) pen.Line(center.x, rect.top + 2, center.x, rect.bottom - 2);
}

// Symbol: ?OnDrawSplitterBorder@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCSplitterWndEx@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawSplitterBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, void* pSplitterWnd, CRect rect) {
    Frame(pDC, rect, Global().clrBarShadow, Global().clrBarHilite);
    Frame(pDC, Deflated(rect), Global().clrBarFace);
}
// Symbol: ?OnDrawSplitterBox@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCSplitterWndEx@@AEAVCRect@@@Z
extern "C" void MS_ABI impl__OnDrawSplitterBox_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, void* pSplitterWnd, CRect& rect) { Frame(pDC, rect, Global().clrBarFace, Global().clrBarShadow); }
// Symbol: ?OnFillSplitterBackground@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCSplitterWndEx@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, void* pSplitterWnd, CRect rect) { FillArea(pDC, rect, Global().clrBarFace); }

// Symbol: ?OnDrawCheckBox@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@HHH@Z
extern "C" void MS_ABI impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, int bHighlighted, int bChecked, int bEnabled) { pThis->OnDrawCheckBoxEx(pDC, rect, bChecked ? 1 : 0, bHighlighted, FALSE, bEnabled); }

void CMFCVisualManager::OnDrawCheckBoxEx(CDC* pDC, CRect rect, int nState, BOOL bHighlighted, BOOL, BOOL bEnabled) {
    const auto& global = Global();
    if (bHighlighted) ::DrawFocusRect(Handle(pDC), rect);
    rect.DeflateRect(1, 1);
    FillArea(pDC, rect, bEnabled ? global.clrWindow : global.clrBarFace);
    Frame(pDC, rect, global.clrBarDkShadow, global.clrBarHilite);
    rect.DeflateRect(1, 1);
    Frame(pDC, rect, global.clrBarShadow, global.clrBarLight);
    if (nState == 1) DrawImage(pDC, Check, rect);
    if (nState == 2) {
        const HBRUSH hatch = ::CreateHatchBrush(HS_DIAGCROSS, global.clrBtnText);
        ::FillRect(Handle(pDC), Deflated(rect), hatch);
        ::DeleteObject(hatch);
    }
}

void CMFCVisualManager::OnDrawControlBorder(CWnd* pWndCtrl) {
    if (!pWndCtrl || !pWndCtrl->m_hWnd) return;
    CWindowDC dc(pWndCtrl);
    RECT window{};
    ::GetWindowRect(pWndCtrl->m_hWnd, &window);
    const CRect rect(0, 0, window.right - window.left, window.bottom - window.top);
    Frame(&dc, rect, Global().clrBarDkShadow, Global().clrBarHilite);
    Frame(&dc, Deflated(rect), Global().clrWindow);
}

// Symbol: ?OnDrawBrowseButton@CMFCVisualManager@@UEAAHPEAVCDC@@VCRect@@PEAVCMFCEditBrowseCtrl@@W4AFX_BUTTON_STATE@1@AEAK@Z
extern "C" int MS_ABI impl__OnDrawBrowseButton_CMFCVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_1_AEAK_Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, void* pEdit, int state, COLORREF& clrText) {
    const auto& global = Global();
    Fill(pDC, rect, global.brBtnFace);
    const CRect frame(rect.left, rect.top - 1, rect.right + 1, rect.bottom + 1);
    Frame(pDC, frame, global.clrBtnDkShadow);
    ++rect.left;
    ::DrawEdge(Handle(pDC), rect, state == CMFCVisualManager::ButtonsIsPressed ? BDR_SUNKENINNER : BDR_RAISEDINNER, BF_RECT);
    return TRUE;
}

// bits of nState, from afxvisualmanager.h
void CMFCVisualManager::OnDrawSpinButtons(CDC* dc, CRect bounds, int state, BOOL horizontal, CMFCSpinButtonCtrl*) {
    enum { PressedUp = 0x01, PressedDown = 0x02, Disabled = 0x10 };
    const auto& global = Global();
    bounds.DeflateRect(1, 1);
    Fill(dc, bounds, global.brBarFace);
    Frame(dc, bounds, global.clrBarHilite);

    // The first button increases the value.
    CRect up = bounds, down = bounds;
    if (horizontal) {
        up.left = down.right = bounds.right - bounds.Width() / 2;
    } else {
        up.bottom = bounds.bottom - bounds.Height() / 2;
        down.top = up.bottom + 1;
    }
    const int color = state & Disabled ? Gray : Black, pressed = state & (PressedUp | PressedDown);
    const auto draw = [&](const CRect& rect, int image, bool isPressed) {
        if (isPressed) Frame(dc, rect, global.clrBarShadow, global.clrBarHilite);
        else Frame(dc, rect, global.clrBarHilite, global.clrBarShadow);
        DrawImage(dc, image, rect, color);
    };
    draw(up, horizontal ? ArrowRight : ArrowUp, pressed == PressedUp);
    draw(down, horizontal ? ArrowLeft : ArrowDown, pressed == PressedDown);
}
// Symbol: ?OnDrawSpinButtons@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@HHPEAVCMFCSpinButtonCtrl@@@Z
extern "C" void MS_ABI impl__OnDrawSpinButtons_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, int nState, BOOL horizontal, CMFCSpinButtonCtrl* pSpinBtn) { pThis->CMFCVisualManager::OnDrawSpinButtons(pDC, rect, nState, horizontal, pSpinBtn); }

//=============================================================================
// Alert windows and tooltips
//=============================================================================

// Symbol: ?OnFillPopupWindowBackground@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillPopupWindowBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect) { Fill(pDC, rect, Global().brBarFace); }
void CMFCVisualManager::OnDrawPopupWindowBorder(CDC* pDC, CRect rect) {
    Frame(pDC, rect, Global().clrBarLight, Global().clrBarDkShadow);
    Frame(pDC, Deflated(rect), Global().clrBarHilite, Global().clrBarShadow);
}
COLORREF CMFCVisualManager::OnDrawPopupWindowCaption(CDC* pDC, CRect rectCaption, CMFCDesktopAlertWnd*) {
    Fill(pDC, rectCaption, Global().clrActiveCaption);
    return Global().clrCaptionText;
}
// Symbol: ?OnErasePopupWindowButton@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@PEAVCMFCDesktopAlertWndButton@@@Z
extern "C" void MS_ABI impl__OnErasePopupWindowButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rectClient, CMFCDesktopAlertWndButton* pButton) {}
void CMFCVisualManager::OnDrawPopupWindowButtonBorder(CDC* pDC, CRect rectClient, CMFCDesktopAlertWndButton* pButton) {
    const auto& global = Global();
    if (ButtonMembers::IsPressed(pButton)) {
        Frame(pDC, rectClient, global.clrBarDkShadow, global.clrBarLight);
        Frame(pDC, Deflated(rectClient), global.clrBarShadow, global.clrBarHilite);
    } else {
        Frame(pDC, rectClient, global.clrBarLight, global.clrBarDkShadow);
        Frame(pDC, Deflated(rectClient), global.clrBarHilite, global.clrBarShadow);
    }
}

// Symbol: ?GetToolTipInfo@CMFCVisualManager@@UEAAHAEAVCMFCToolTipInfo@@I@Z
extern "C" int MS_ABI impl__GetToolTipInfo_CMFCVisualManager__UEAAHAEAVCMFCToolTipInfo__I_Z(
    CMFCVisualManager* pThis, CMFCToolTipInfo& params, unsigned int nType) {
    params = CMFCToolTipInfo();
    return TRUE;
}

// Symbol: ?OnFillToolTip@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCToolTipCtrl@@VCRect@@AEAK3@Z
extern "C" void MS_ABI impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z(
    CMFCVisualManager* pThis, CDC* pDC, void* pToolTip, CRect rect,
    unsigned long& clrText, unsigned long& clrLine) {
    const HTHEME theme = pThis->Theme(CMFCBaseVisualManager::Tooltip);
    if (!theme) {
        ::FillRect(Handle(pDC), rect, ::GetSysColorBrush(COLOR_INFOBK));
        return;
    }
    ::DrawThemeBackground(theme, Handle(pDC), TTP_STANDARD, 0, rect, nullptr);
    ::GetThemeColor(theme, TTP_STANDARD, 0, TMT_TEXTCOLOR, &clrText);
    ::GetThemeColor(theme, TTP_STANDARD, 0, TMT_EDGEDKSHADOWCOLOR, &clrLine);
}

// Symbol: ?DrawTextOnGlass@CMFCVisualManager@@UEAAHPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@VCRect@@KHK@Z
extern "C" int MS_ABI impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z(
    CMFCVisualManager* pThis, CDC* pDC, const CString& strText, CRect rect,
    unsigned long dwFlags, int nGlowSize, unsigned long clrText) {
    return impl__DrawTextOnGlass_AFX_GLOBAL_DATA__QEAAHPEAXPEAVCDC__HHV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z(
        &Global(), pThis->Theme(CMFCBaseVisualManager::Window), pDC, 0, 0, strText, rect, dwFlags, nGlowSize, clrText);
}

//=============================================================================
// Ribbon
//=============================================================================

namespace {
using openmfc::ribbon_side::State;

constexpr DWORD hideElements = 0x0001;   // AFX_RIBBONBAR_HIDE_ELEMENTS of afxribbonbar.h

// Sunken while an element is pressed, dropped down or checked, raised while it is hot.
void ElementBorder(CDC* dc, const CMFCRibbonElementState& state, const CRect& rect) {
    const auto& global = Global();
    if (state.bIsPressed || state.bIsDroppedDown || state.bIsChecked) Frame(dc, rect, global.clrBarShadow, global.clrBarHilite);
    else Frame(dc, rect, global.clrBarHilite, global.clrBarShadow);
}
bool IsHot(const CMFCRibbonElementState& state) { return state.bIsHighlighted || state.bIsFocused; }
}

namespace {
CString WindowText(HWND window) {
    std::vector<wchar_t> buffer(::GetWindowTextLengthW(window) + 1);
    return CString(buffer.data(), ::GetWindowTextW(window, buffer.data(), static_cast<int>(buffer.size())));
}

HICON SmallIcon(HWND window) {
    for (const WPARAM size : {ICON_SMALL, ICON_BIG})
        if (const auto icon = ::SendMessageW(window, WM_GETICON, size, 0)) return reinterpret_cast<HICON>(icon);
    if (const auto icon = ::GetClassLongPtrW(window, GCLP_HICONSM)) return reinterpret_cast<HICON>(icon);
    return ::LoadIconW(nullptr, IDI_APPLICATION);
}
}

COLORREF CMFCVisualManager::OnDrawRibbonTabsFrame(CDC* pDC, CMFCRibbonBar*, CRect rectTab) {
    const PenScope pen(pDC, Global().clrBarShadow);
    pen.Line(rectTab.left, rectTab.top, rectTab.right, rectTab.top);
    return CLR_INVALID;
}

void CMFCVisualManager::OnDrawRibbonCategory(CDC* pDC, CMFCRibbonCategory* pCategory, CRect rect) {
    const CRect whole = rect;
    rect.right -= 2;
    rect.bottom -= 2;
    Fill(pDC, rect, Global().brBarFace);
    if (!pCategory) return;
    const CRect tab = openmfc::ribbon_side::Rect(openmfc::ribbon_bar::Tab(pCategory));
    {
        const PenScope pen(pDC, Global().clrBarShadow);
        // The line is open below the tab of the category.
        pen.Line(rect.left, rect.top, tab.left + 1, rect.top);
        pen.Move(tab.right - 2, rect.top);
        pen.To(rect.right, rect.top);
        pen.To(rect.right, rect.bottom);
        pen.To(rect.left, rect.bottom);
        pen.To(rect.left, rect.top);
    }
    Highlight(pDC, whole);
}

COLORREF CMFCVisualManager::OnDrawRibbonCategoryTab(CDC* pDC, CMFCRibbonTab* tab, BOOL active) {
    const auto& global = Global();
    if (!tab) return CLR_INVALID;
    const auto& state = State(tab);
    const auto* bar = state.pRibbonBar;
    const auto* category = tab->GetParentCategory();
    if (bar && (bar->m_dwHideFlags & hideElements)) active = FALSE;
    const bool hot = state.bIsHighlighted != FALSE;
    CRect rect = state.rect;
    rect.top += 3;
    const int right = rect.right - 2;

    // Truncated tabs get a line between them that is darker the less they show.
    if (const int ratio = bar ? bar->m_nTabTruncateRatio : 0; ratio > 0) {
        const PenScope pen(pDC, impl__PixelAlpha_CDrawingManager__SAKKH_Z(global.clrBarFace, 100 - ratio / 2));
        pen.Line(right + 1, rect.top, right + 1, rect.bottom);
    }
    if (!active && !hot) return global.clrBarText;

    const POINT outline[] = {{rect.left, rect.bottom}, {rect.left + 1, rect.bottom - 1}, {rect.left + 1, rect.top + 2}, {rect.left + 3, rect.top},
                             {right - 3, rect.top}, {right - 1, rect.top + 2}, {right - 1, rect.bottom - 1}, {right, rect.bottom}};
    const HDC dc = Handle(pDC);
    const PenScope pen(pDC, global.clrBarShadow);
    if (active) {
        const HRGN region = ::CreatePolygonRgn(outline, _countof(outline), ALTERNATE);
        ::SelectClipRgn(dc, region);
        ::DeleteObject(region);
        const CRect face(rect.left, rect.top, right, rect.bottom);
        const COLORREF color = state.bIsFocused ? CLR_INVALID : RibbonCategoryColorToRGB(static_cast<AFX_RibbonCategoryColor>(category ? OpenMfcCategoryContext(category).color : tab->m_Color));
        if (state.bIsFocused) Fill(pDC, face, global.clrBarHilite);
        else if (color != CLR_INVALID) Fill(pDC, face, color);
        else Fill(pDC, face, hot ? global.brWindow : global.brBarFace);
        ::SelectClipRgn(dc, nullptr);
    }
    ::Polyline(dc, outline, _countof(outline));
    return global.clrBarText;
}

void CMFCVisualManager::OnDrawRibbonCategoryScroll(CDC* pDC, CMFCRibbonCategoryScroll* pScroll) {
    const auto* element = openmfc::ribbon_side::Element(pScroll);
    if (!element) return;
    CRect rect = State(element).rect;
    --rect.bottom;
    Fill(pDC, rect, Global().brBarFace);
    if (State(element).bIsHighlighted) Highlight(pDC, rect);
    DrawImage(pDC, pScroll->left ? ArrowLeftLarge : ArrowRightLarge, rect);
    Frame(pDC, rect, Global().clrBarShadow);
}
// Symbol: ?OnDrawRibbonCategoryScroll@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCRibbonCategoryScroll@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonCategoryScroll_CMFCVisualManager__UEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonCategoryScroll* pScroll) { pThis->CMFCVisualManager::OnDrawRibbonCategoryScroll(pDC, pScroll); }

unsigned long CMFCVisualManager::OnDrawRibbonCategoryCaption(CDC* pDC, CMFCRibbonContextCaption* caption) {
    if (caption) {
        const COLORREF color = RibbonCategoryColorToRGB(static_cast<AFX_RibbonCategoryColor>(caption->color));
        if (color != CLR_INVALID) Fill(pDC, State(caption).rect, color);
    }
    return Global().clrBarText;
}

// Symbol: ?RibbonCategoryColorToRGB@CMFCVisualManager@@UEAAKW4AFX_RibbonCategoryColor@@@Z
extern "C" unsigned long MS_ABI impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z(
    CMFCVisualManager* pThis, int nColor) {
    switch (static_cast<int>(nColor)) {
    case 1: return RGB(255, 160, 160);   // AFX_CategoryColor_Red, and so on
    case 2: return RGB(239, 189, 55);
    case 3: return RGB(253, 229, 27);
    case 4: return RGB(113, 190, 89);
    case 5: return RGB(128, 181, 196);
    case 6: return RGB(114, 163, 224);
    case 7: return RGB(214, 178, 209);
    }
    return CLR_INVALID;
}

COLORREF CMFCVisualManager::OnDrawRibbonPanel(CDC* pDC, CMFCRibbonPanel* pPanel, CRect rectPanel, CRect) {
    const auto& global = Global();
    if (pPanel && OpenMfcPanelHighlighted(pPanel)) Highlight(pDC, rectPanel);
    Frame(pDC, rectPanel, global.clrBarHilite);
    rectPanel.OffsetRect(-1, -1);
    Frame(pDC, rectPanel, global.clrBarShadow);
    return global.clrBarText;
}

void CMFCVisualManager::OnDrawRibbonPanelCaption(CDC* pDC, CMFCRibbonPanel* pPanel, CRect rectCaption) {
    if (!pPanel) return;
    const auto& global = Global();
    const bool active = OpenMfcPanelHighlighted(pPanel);
    rectCaption.DeflateRect(1, 1);
    rectCaption.right -= 2;
    Fill(pDC, rectCaption, active ? global.clrActiveCaption : global.clrInactiveCaption);
    const COLORREF old = ::SetTextColor(Handle(pDC), active ? global.clrCaptionText : global.clrInactiveCaptionText);
    Text(pDC, pPanel->GetName(), rectCaption, DT_SINGLELINE | DT_CENTER | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
    ::SetTextColor(Handle(pDC), old);
}

namespace {
void ButtonWithImage(CMFCVisualManager* manager, CDC* dc, CMFCRibbonButton* button, int image) {
    manager->OnFillRibbonButton(dc, button);
    if (image < 0) return;
    DrawImage(dc, image, State(button).rect, State(button).bIsDisabled ? Gray : Black);
    manager->OnDrawRibbonButtonBorder(dc, button);
}
}

// Symbol: ?OnDrawRibbonLaunchButton@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonLaunchButton@@PEAVCMFCRibbonPanel@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonLaunchButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonButton* pButton, CMFCRibbonPanel* pPanel) { if (pButton) ButtonWithImage(pThis, pDC, pButton, LaunchArrow); }

void CMFCVisualManager::OnDrawRibbonCaptionButton(CDC* pDC, CMFCRibbonCaptionButton* button) {
    if (!button) return;
    int image = -1;
    switch (button->GetID()) {
    case SC_CLOSE: image = Close; break;
    case SC_MINIMIZE: image = Minimize; break;
    case SC_MAXIMIZE: image = Maximize; break;
    case SC_RESTORE: image = Restore; break;
    }
    ButtonWithImage(this, pDC, button, image);
}

void CMFCVisualManager::OnDrawRibbonDefaultPaneButton(CDC* pDC, CMFCRibbonButton* button) { OnDrawRibbonDefaultPaneButtonContext(pDC, button); }
void CMFCVisualManager::OnDrawRibbonDefaultPaneButtonContext(CDC* pDC, CMFCRibbonButton* button) {
    if (!pDC || !button) return;
    const auto& state = State(button);
    const CRect rect = state.rect;
    const int center = (rect.left + rect.right) / 2;
    button->DrawImage(pDC, CMFCRibbonBaseElement::RibbonImageLarge, CRect(CPoint(center - 16, rect.top + 2), CSize(32, 32)));

    const CString text = button->GetText();
    if (text.IsEmpty()) return;
    CRect line = rect;
    line.top += 40;
    if (line.top >= line.bottom) return;
    Text(pDC, text, line, DT_CENTER | DT_SINGLELINE);
    SIZE extent{};
    ::GetTextExtentPoint32W(Handle(pDC), text.GetString(), text.GetLength(), &extent);
    const CSize size = ImageSize();
    CRect arrow(CPoint((rect.left + rect.right - size.cx) / 2, line.top + extent.cy + 2), size);
    if (arrow.bottom > rect.bottom) return;
    CRect light = arrow;
    light.OffsetRect(0, 1);
    DrawImage(pDC, ArrowDown, light, White);
    DrawImage(pDC, ArrowDown, arrow, state.bIsDisabled ? Gray : Black);
}
// Symbol: ?OnDrawRibbonDefaultPaneButtonIndicator@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonButton@@VCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonButton* pButton, CRect rect, int bIsSelected, int bHighlighted) {
    rect.left = rect.right - rect.Height();
    const CRect box = Deflated(rect);
    Fill(pDC, box, Global().brBarFace);
    Frame(pDC, box, Global().clrBarShadow);
    CRect light = box;
    light.OffsetRect(0, 1);
    DrawImage(pDC, ArrowDown, light, White);
    DrawImage(pDC, ArrowDown, box);
}

// Symbol: ?OnFillRibbonButton@CMFCVisualManager@@UEAAKPEAVCDC@@PEAVCMFCRibbonButton@@@Z
extern "C" unsigned long MS_ABI impl__OnFillRibbonButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonButton* pButton) {
    if (!pButton) return CLR_INVALID;
    const auto& state = State(pButton);
    if (IsEdit(pButton)) {
        CRect rect = state.rect;
        rect.left = pButton->m_rectCommand.left;
        if (state.bIsHighlighted) Fill(pDC, pButton->m_rectCommand, Global().brWindow);
        else Highlight(pDC, pButton->m_rectCommand);
        Frame(pDC, rect, Global().clrBarShadow);
    } else if (state.bIsChecked && !state.bIsHighlighted) {
        Fill(pDC, state.rect, Global().brLight);
    }
    return CLR_INVALID;
}
// Symbol: ?OnFillRibbonMainPanelButton@CMFCVisualManager@@UEAAKPEAVCDC@@PEAVCMFCRibbonButton@@@Z
extern "C" unsigned long MS_ABI impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonButton* pButton) { return pThis->OnFillRibbonButton(pDC, pButton); }

void CMFCVisualManager::OnDrawRibbonButtonBorder(CDC* pDC, CMFCRibbonButton* button) {
    if (!button || IsEdit(button)) return;
    const auto& state = State(button);
    if (!IsHot(state) && !state.bIsChecked && !state.bIsDroppedDown) return;
    const CRect rect = state.rect;
    ElementBorder(pDC, state, rect);
    const CRect& menu = button->m_rectMenu;
    if (menu.IsRectEmpty()) return;
    const PenScope pen(pDC, Global().penBarShadow);
    if (button->m_bMenuOnBottom) pen.Line(menu.left, menu.top, menu.right, menu.top);
    else pen.Line(menu.left, menu.top, menu.left, menu.bottom);
}
void CMFCVisualManager::OnDrawRibbonMainPanelButtonBorder(CDC* pDC, CMFCRibbonButton* button) { OnDrawRibbonButtonBorder(pDC, button); }

// Symbol: ?OnDrawRibbonGalleryButton@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonGalleryIcon@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonGalleryButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonGalleryIcon* pButton) {
    if (!pButton) return;
    pThis->OnFillRibbonButton(pDC, pButton);
    pThis->OnDrawRibbonButtonBorder(pDC, pButton);
}

// Symbol: ?OnDrawRibbonMenuCheckFrame@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonButton@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonButton* pButton, CRect rect) {
    Fill(pDC, rect, Global().brBtnFace);
    Frame(pDC, rect, Global().clrBtnShadow, Global().clrBtnHilite);
}

// Symbol: ?GetRibbonEditBackgroundColor@CMFCVisualManager@@UEAAKPEAVCMFCRibbonRichEditCtrl@@HHH@Z
extern "C" unsigned long MS_ABI impl__GetRibbonEditBackgroundColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z(
    CMFCVisualManager* pThis, void* pEdit, int bIsHighlighted, int bIsPaneHighlighted, int bIsDisabled) { return bIsHighlighted && !bIsDisabled ? Global().clrWindow : Global().clrBarFace; }
// Symbol: ?OnFillRibbonEdit@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonRichEditCtrl@@VCRect@@HHHAEAK33@Z
extern "C" void MS_ABI impl__OnFillRibbonEdit_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z(
    CMFCVisualManager* pThis, CDC* pDC, void* pEdit, CRect rect,
    int bIsHighlighted, int bIsPaneHighlighted, int bIsDisabled,
    unsigned long& clrText, unsigned long& clrSelBackground, unsigned long& clrSelText) {
    if (bIsHighlighted && !bIsDisabled) {
        Fill(pDC, rect, Global().brWindow);
    } else {
        Fill(pDC, rect, Global().brBarFace);
        Highlight(pDC, rect);
    }
}

void CMFCVisualManager::OnDrawRibbonCaption(CDC* pDC, CMFCRibbonBar* bar, CRect rectCaption, CRect rectText) {
    if (!Handle(pDC) || !bar || !bar->m_hWnd) return;
    const HWND frame = ::GetParent(bar->m_hWnd);

    // A frame without a border has no caption that the ribbon replaces, so no icon.
    if (::GetWindowLongW(frame, GWL_STYLE) & (WS_BORDER | WS_DLGFRAME | WS_THICKFRAME)) {
        const CSize size(::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON));
        const int space = std::max((rectCaption.Height() - static_cast<int>(size.cy)) / 2, 0), margin = std::min(space, 5);
        if (const HICON icon = SmallIcon(frame))
            ::DrawIconEx(Handle(pDC), rectCaption.left + margin, rectCaption.top + space, icon, size.cx, size.cy, 0, nullptr, DI_NORMAL);
        const int width = std::min<int>(rectCaption.Height(), size.cx + 2 * 5);
        rectText.left = std::max<int>(rectText.left, rectCaption.left + width);
    }

    const CString title = WindowText(frame);
    const TextScope scope(pDC, CLR_INVALID, Handle(Global().fontBold));
    if (title.IsEmpty() || rectText.IsRectEmpty()) return;
    SIZE extent{};
    ::GetTextExtentPoint32W(Handle(pDC), title.GetString(), title.GetLength(), &extent);
    if (extent.cx < rectText.Width()) {
        rectText.left += (rectText.Width() - extent.cx) / 2;
        rectText.right = rectText.left + extent.cx;
    }
    DrawTextOnGlass(pDC, title, rectText, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX, 0, CLR_INVALID);
}

unsigned long CMFCVisualManager::OnDrawRibbonButtonsGroup(CDC*, CMFCRibbonButtonsGroup*, CRect) { return CLR_INVALID; }

// Symbol: ?OnDrawDefaultRibbonImage@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@HHH@Z
extern "C" void MS_ABI impl__OnDrawDefaultRibbonImage_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rectImage, int bIsDisabled, int bIsPressed, int bIsHighlighted) {
    const CPoint center = rectImage.CenterPoint();
    const CRect rect(center.x - 5, center.y - 5, center.x + 6, center.y + 6);
    if (bIsDisabled) Ellipse(pDC, rect, Global().clrGrayedText, Global().clrBtnShadow);
    else Ellipse(pDC, rect, RGB(160, 208, 128), RGB(71, 117, 44));
}

void CMFCVisualManager::OnDrawRibbonApplicationButton(CDC* pDC, CMFCRibbonButton* button) {
    if (!button) return;
    const auto& state = State(button);
    const auto& global = Global();
    Ellipse(pDC, Deflated(CRect(state.rect), 2), state.bIsPressed || state.bIsDroppedDown ? global.clrBarLight : global.clrBarFace,
            IsHot(state) ? global.clrBarDkShadow : global.clrBarShadow);
}

void CMFCVisualManager::OnDrawRibbonMainPanelFrame(CDC* pDC, CMFCRibbonMainPanel*, CRect rect) {
    Frame(pDC, rect, Global().clrBarShadow);
    rect.InflateRect(1, 1);
    Frame(pDC, rect, Global().clrBarHilite);
}
// Symbol: ?OnFillRibbonMenuFrame@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonMainPanel@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillRibbonMenuFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonMainPanel* pPanel, CRect rect) { Fill(pDC, rect, Global().brWindow); }
// Symbol: ?OnDrawRibbonRecentFilesFrame@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonMainPanel@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonMainPanel* pPanel, CRect rect) {
    Fill(pDC, rect, Global().brBtnFace);
    rect.right = rect.left + 2;
    Frame(pDC, rect, Global().clrBtnShadow, Global().clrBtnHilite);
}
void CMFCVisualManager::OnDrawRibbonLabel(CDC*, CMFCRibbonLabel*, CRect) {}
void CMFCVisualManager::OnDrawRibbonGalleryBorder(CDC* pDC, CMFCRibbonGallery*, CRect rect) { Frame(pDC, rect, Global().clrBarShadow); }

// Symbol: ?OnDrawRibbonColorPaletteBox@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonColorButton@@PEAVCMFCRibbonGalleryIcon@@KVCRect@@HHHHH@Z
extern "C" void MS_ABI impl__OnDrawRibbonColorPaletteBox_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z(
    CMFCVisualManager* pThis, CDC* pDC, void* pColorButton, void* pIcon, unsigned long color,
    CRect rect, int bDrawTopEdge, int bDrawBottomEdge, int bIsHighlighted, int bIsChecked, int bIsDisabled) {
    const auto& global = Global();
    CRect box = rect;
    if (bIsHighlighted || bIsChecked) {
        Fill(pDC, rect, global.brLight);
        box.DeflateRect(2, 2);
    } else {
        box.DeflateRect(1, 0);
    }
    if (color != CLR_INVALID) Fill(pDC, box, color);

    // Neighbouring boxes share their upper and lower edges.
    if (bDrawTopEdge && bDrawBottomEdge) {
        Frame(pDC, rect, global.clrBtnShadow);
    } else {
        const PenScope pen(pDC, global.clrBtnShadow);
        pen.Line(rect.left, rect.top, rect.left, rect.bottom);
        pen.Line(rect.right - 1, rect.top, rect.right - 1, rect.bottom);
        if (bDrawTopEdge) pen.Line(rect.left, rect.top, rect.right, rect.top);
        if (bDrawBottomEdge) pen.Line(rect.left, rect.bottom - 1, rect.right, rect.bottom - 1);
    }
    if (bIsHighlighted) Frame(pDC, rect, global.clrBarHilite, global.clrBarShadow);
    else if (bIsChecked) Frame(pDC, rect, global.clrBarShadow, global.clrBarHilite);
}

COLORREF CMFCVisualManager::OnDrawRibbonStatusBarPane(CDC* pDC, CMFCRibbonStatusBar*, CMFCRibbonStatusBarPane* pane) {
    if (!pane || !State(pane).bIsHighlighted) return CLR_INVALID;
    const auto& global = Global();
    const CRect rect = Deflated(CRect(State(pane).rect));
    if (State(pane).bIsPressed) Frame(pDC, rect, global.clrBarShadow, global.clrBarHilite);
    else Frame(pDC, rect, global.clrBarHilite, global.clrBarShadow);
    return CLR_INVALID;
}
// Symbol: ?GetRibbonStatusBarTextColor@CMFCVisualManager@@UEAAKPEAVCMFCRibbonStatusBar@@@Z
extern "C" unsigned long MS_ABI impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z(
    CMFCVisualManager* pThis, CMFCRibbonStatusBar* pStatusBar) { return Global().clrBarText; }
// Symbol: ?GetRibbonHyperlinkTextColor@CMFCVisualManager@@UEAAKPEAVCMFCRibbonLinkCtrl@@@Z
extern "C" unsigned long MS_ABI impl__GetRibbonHyperlinkTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonLinkCtrl___Z(
    CMFCVisualManager* pThis, void* pLink) {
    const auto& global = Global();
    if (!pLink) return global.clrHotLinkNormalText;
    const auto& state = State(openmfc::ribbon_side::Element(pLink));
    if (state.bIsDisabled) return global.clrGrayedText;
    return state.bIsHighlighted ? global.clrHotLinkHoveredText : global.clrHotLinkNormalText;
}

// Symbol: ?GetRibbonSliderColors@CMFCVisualManager@@UEAAXPEAVCMFCRibbonSlider@@HHHAEAK1@Z
extern "C" void MS_ABI impl__GetRibbonSliderColors_CMFCVisualManager__UEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z(
    CMFCVisualManager* pThis, CMFCRibbonSlider* pSlider, int bIsHighlighted, int bIsPressed,
    int bIsDisabled, unsigned long& clrLine, unsigned long& clrFill) {
    const auto& global = Global();
    clrLine = bIsDisabled ? global.clrBarShadow : global.clrBarDkShadow;
    clrFill = !bIsHighlighted ? global.clrBarFace : bIsPressed ? global.clrBarShadow : global.clrBarHilite;
}

void CMFCVisualManager::OnDrawRibbonSliderZoomButton(CDC* pDC, CMFCRibbonSlider* pSlider, CRect rect, BOOL bIsZoomOut, BOOL bIsHighlighted, BOOL bIsPressed, BOOL bIsDisabled) {
    COLORREF line = 0, fill = 0;
    GetRibbonSliderColors(pSlider, bIsHighlighted, bIsPressed, bIsDisabled, line, fill);
    const CPoint center = rect.CenterPoint();
    Ellipse(pDC, CRect(center.x - 7, center.y - 7, center.x + 8, center.y + 8), fill, line);
    const PenScope pen(pDC, line);
    pen.Line(center.x - 3, center.y, center.x + 4, center.y);
    if (!bIsZoomOut) pen.Line(center.x, center.y - 3, center.x, center.y + 4);
}

void CMFCVisualManager::OnDrawRibbonSliderChannel(CDC* pDC, CMFCRibbonSlider*, CRect rect) {
    rect.InflateRect(0, 1);
    Frame(pDC, rect, Global().clrBarShadow, Global().clrBarHilite);
}

void CMFCVisualManager::OnDrawRibbonSliderThumb(CDC* pDC, CMFCRibbonSlider* pSlider, CRect rect, BOOL bIsHighlighted, BOOL bIsPressed, BOOL bIsDisabled) {
    COLORREF line = 0, fill = 0;
    GetRibbonSliderColors(pSlider, bIsHighlighted, bIsPressed, bIsDisabled, line, fill);
    const CPoint center = rect.CenterPoint();
    const int left = rect.left + 1, right = rect.right - 1, width = right - left;
    const POINT shape[] = {{left, center.y - width}, {left, center.y + width - width / 2}, {(left + right) / 2, center.y + width},
                           {right, center.y + width - width / 2}, {right, center.y - width}};
    const PenScope pen(pDC, line);
    const HBRUSH brush = ::CreateSolidBrush(fill);
    const HGDIOBJ old = ::SelectObject(Handle(pDC), brush);
    ::Polygon(Handle(pDC), shape, _countof(shape));
    ::SelectObject(Handle(pDC), old);
    ::DeleteObject(brush);
}

void CMFCVisualManager::OnDrawRibbonProgressBar(CDC* pDC, CMFCRibbonProgressBar*, CRect rectProgress, CRect rectChunk, BOOL) {
    if (!rectChunk.IsRectEmpty()) Fill(pDC, rectChunk, Global().brHilite);
    Frame(pDC, rectProgress, Global().clrBarShadow, Global().clrBarHilite);
}

// Symbol: ?OnFillRibbonQuickAccessToolBarPopup@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonPanelMenuBar@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, void* pMenuBar, CRect rect) { Fill(pDC, rect, Global().brBarFace); }
void CMFCVisualManager::OnDrawRibbonQuickAccessToolBarSeparator(CDC* pDC, CMFCRibbonSeparator*, CRect rect) {
    Frame(pDC, rect, Global().clrBarShadow, Global().clrBarHilite);
}

// Symbol: ?OnDrawRibbonKeyTip@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonBaseElement@@VCRect@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonBaseElement* pElement, CRect rect, CString str) {
    const HTHEME theme = pThis->Theme(CMFCBaseVisualManager::Tooltip);
    COLORREF text = ::GetSysColor(COLOR_INFOTEXT), line = text;
    if (theme) {
        CRect tip = rect;
        tip.InflateRect(2, 2);
        ::DrawThemeBackground(theme, Handle(pDC), TTP_STANDARD, 0, tip, nullptr);
        ::GetThemeColor(theme, TTP_STANDARD, 0, TMT_TEXTCOLOR, &text);
        ::GetThemeColor(theme, TTP_STANDARD, 0, TMT_EDGELIGHTCOLOR, &line);
    } else {
        ::FillRect(Handle(pDC), rect, ::GetSysColorBrush(COLOR_INFOBK));
    }
    if (pElement && State(pElement).bIsDisabled) text = Global().clrGrayedText;
    str.MakeUpper();
    const COLORREF old = ::SetTextColor(Handle(pDC), text);
    Text(pDC, str, rect, DT_SINGLELINE | DT_VCENTER | DT_CENTER);
    ::SetTextColor(Handle(pDC), old);
    Frame(pDC, rect, line);
}

void CMFCVisualManager::OnDrawRibbonCheckBoxOnList(CDC* pDC, CMFCRibbonCheckBox*, CRect rect, BOOL, BOOL) {
    CRect light = rect;
    light.OffsetRect(1, 1);
    DrawImage(pDC, Check, light, White);
    DrawImage(pDC, Check, rect);
}

//=============================================================================
// Functions of this library that are not part of the public class
//=============================================================================

void CMFCVisualManager::OnDrawMenuImage(CDC* pDC, const CRect& rect, const CRect&) { Fill(pDC, rect, Global().brBarFace); }
void CMFCVisualManager::OnDrawButtonSeparator(CDC* pDC, CMFCToolBarButton* pButton, CRect rect, BOOL) {
    OnDrawButtonBorder(pDC, pButton, rect, ButtonsIsHighlighted);
}
void CMFCVisualManager::OnDrawCaptionButton(CDC* dc, CMFCCaptionButton* button, BOOL active, BOOL horizontal, BOOL disabled) {
    OnDrawCaptionButton(dc, button, active, horizontal, FALSE, disabled, -1);
}
void CMFCVisualManager::OnDrawCaptionButtonIcon(CDC* dc, CMFCCaptionButton* button, CMenuImages::IMAGES_IDS image, BOOL active, BOOL disabled) {
    if (button) DrawImage(dc, image, button->GetRect(), disabled ? Gray : active ? White : Black);
}
void CMFCVisualManager::OnDrawDockingBarScrollButton(CDC* pDC, CMFCToolBarButton* pButton, BOOL bUp, BOOL bHorz) {
    if (pButton) DrawImage(pDC, bHorz ? (bUp ? ArrowLeft : ArrowRight) : (bUp ? ArrowUp : ArrowDown), pButton->m_rect);
}
void CMFCVisualManager::OnDrawRibbonDesign(CDC* pDC, CMFCRibbonBar*, CRect rect) { Fill(pDC, rect, Global().brBarFace); }
void CMFCVisualManager::OnDrawRibbonEdit(CDC* pDC, CMFCRibbonEdit*, CRect rect, BOOL bIsHighlighted, BOOL, BOOL bIsDisabled) {
    Fill(pDC, rect, bIsHighlighted && !bIsDisabled ? Global().brWindow : Global().brBarFace);
    Frame(pDC, rect, Global().clrBarShadow);
}
void CMFCVisualManager::OnDrawRibbonQATSeparator(CDC* pDC, CMFCRibbonSeparator* separator, CRect rect) {
    OnDrawRibbonQuickAccessToolBarSeparator(pDC, separator, rect);
}
void CMFCVisualManager::OnDrawTabButton(CDC* pDC, CRect rect, const CMFCBaseTabCtrl* tabs, int, BOOL bIsHilited, BOOL bIsPressed) {
    OnDrawTabCloseButton(pDC, rect, tabs, bIsHilited, bIsPressed, FALSE);
}

// The index of a system colour.
COLORREF CMFCVisualManager::GetHighlightedColor(UINT nColorIndex) const { return ::GetSysColor(static_cast<int>(nColorIndex)); }
// Lighter for a positive and darker for a negative intensity, in per cent.
COLORREF CMFCVisualManager::GetThemeColor(COLORREF clrBase, int nIntensity) {
    const int amount = std::clamp(nIntensity, -100, 100);
    const auto shade = [amount](int channel) { return amount < 0 ? channel * (100 + amount) / 100 : channel + (255 - channel) * amount / 100; };
    return RGB(shade(GetRValue(clrBase)), shade(GetGValue(clrBase)), shade(GetBValue(clrBase)));
}

//=============================================================================
// Drawing functions that other looks use too
//=============================================================================

namespace openmfc::detail::visual {

namespace {
// The slanted left side and the rounded corners of tabs in the style of OneNote. The
// tabs grow down from the page when they are below it.
void SlantedOutline(const CRect& rect, bool top, POINT (&points)[8]) {
    const int height = rect.Height();
    const auto y = [&](int distance) { return top ? rect.bottom - distance : rect.top - 1 + distance; };
    const POINT outline[8] = {{rect.left, y(0)}, {rect.left, y(0)}, {rect.left + 2, y(0)}, {rect.left + height, y(height - 2)},
                              {rect.left + height + 4, y(height)}, {rect.right - 2, y(height)}, {rect.right, y(height - 2)}, {rect.right, y(0)}};
    std::copy(std::begin(outline), std::end(outline), points);
}

// The colour of a tab. Without one of its own the active tab looks like the page.
struct TabColor {
    TabColor(const CMFCBaseTabCtrl* tabs, int index, BOOL active) : fill(tabs->GetTabBkColor(index)) {
        if (fill == CLR_INVALID) fill = active ? Global().clrWindow : Global().clrBtnFace;
    }
    COLORREF fill;
};

// The bar of two lines that joins the active tab to the page.
void Bar(CDC* dc, const CRect& rect, COLORREF own) {
    if (own != CLR_INVALID) Fill(dc, rect, own);
    else Fill(dc, rect, Global().brBarFace);
}

// Steep sides of two lines for each pixel, then a round corner, then the edge away
// from the page. The lines are in drawing order; the steps enclose the same area.
struct RoundedOutline {
    RoundedOutline(const CRect& rect, bool top) {
        const int height = rect.Height();
        for (steep = 0; 2 * steep < height - 4; ++steep) {}
        const int corner = std::max(height - 1 - 2 * steep, 0);
        const int x = steep + corner - (top ? 1 : 0);   // where the corner ends
        const auto add = [&](int x1, int y1, int x2, int y2) { lines.emplace_back(x1, rect.top + y1, x2, rect.top + y2); };
        const auto band = [&](int left, int right, int from, int to) { bands.emplace_back(rect.left + left, rect.top + from, rect.right - right, rect.top + to); };
        const int left = rect.left, right = rect.right - 1;
        if (top) {
            for (int i = 0; i < steep; ++i) add(left + i, height - 2 * i - 2, left + i, height - 2 * i);
            for (int i = 0; i < corner; ++i) add(left + steep + i, corner - i, left + steep + i - 1, corner - i + 1);
            add(left + x, 1, left + x + 2, 1);
            add(left + x + 2, 0, rect.right - x - 2, 0);
            add(rect.right - x - 2, 1, rect.right - x, 1);
            for (int i = 0; i < corner; ++i) add(right - x + i, 1 + i, right - x + i + 1, 2 + i);
            for (int i = steep - 1; i >= 0; --i) add(right - i, height - 2 * i - 2, right - i, height - 2 * i);

            band(x + 2, x + 2, 0, 1);
            for (int i = 0; i < corner; ++i) band(x - i, x - i, 1 + i, 2 + i);
            for (int i = steep - 1; i >= 0; --i) band(i, i, height - 2 * i - 2, height - 2 * i);
        } else {
            for (int i = 0; i < steep; ++i) add(left + i, 2 * i, left + i, 2 * i + 2);
            for (int i = 0; i < corner; ++i) add(left + steep + i, 2 * steep + i, left + steep + i + 1, 2 * steep + i + 1);
            add(left + x, height - 1, left + x + 2, height - 1);
            add(left + x + 2, height, rect.right - x - 2, height);
            add(rect.right - x - 2, height - 1, rect.right - x, height - 1);
            for (int i = corner - 1; i >= 0; --i) add(right - steep - i, 2 * steep + i, right - steep - i - 1, 2 * steep + i + 1);
            for (int i = steep - 1; i >= 0; --i) add(right - i, 2 * i, right - i, 2 * i + 2);

            for (int i = 0; i < steep; ++i) band(i, i, 2 * i, 2 * i + 2);
            for (int i = 0; i < corner; ++i) band(steep + i, steep + i, 2 * steep + i, 2 * steep + i + 1);
            band(x + 2, x + 1, height - 1, height);
        }
    }
    HRGN Region() const {
        std::vector<POINT> points;
        for (const auto& band : bands) {
            points.push_back({band.left, band.top});
            points.push_back({band.left, band.bottom});
        }
        for (auto band = bands.rbegin(); band != bands.rend(); ++band) {
            points.push_back({band->right, band->bottom});
            points.push_back({band->right, band->top});
        }
        return ::CreatePolygonRgn(points.data(), static_cast<int>(points.size()), WINDING);
    }

    int steep = 0;
    std::vector<CRect> lines, bands;
};
}

namespace {
// The colours of Office XP and the looks that derive from it.
struct OfficeXPLook : CMFCVisualManagerOfficeXP {
    using CMFCVisualManagerOfficeXP::m_brHighlight;
    using CMFCVisualManagerOfficeXP::m_brHighlightChecked;
    using CMFCVisualManagerOfficeXP::m_brHighlightDn;
    using CMFCVisualManagerOfficeXP::m_bDrawLastTabLine;
    using CMFCVisualManagerOfficeXP::m_clrInactiveTabText;
    using CMFCVisualManagerOfficeXP::m_clrMenuItemBorder;
    using CMFCVisualManagerOfficeXP::m_clrPressedButtonBorder;
    using CMFCVisualManagerOfficeXP::m_penMenuItemBorder;
    using CMFCVisualManagerOfficeXP::OnFillHighlightedArea;
};
OfficeXPLook* CurrentOfficeXP() {
    auto* manager = CMFCVisualManager::GetInstance();
    return manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerOfficeXP)) ? static_cast<OfficeXPLook*>(manager) : nullptr;
}

// The colours of the looks from Office 2003 on.
struct GradientLook : CMFCVisualManagerOffice2003 {
    using CMFCVisualManagerOfficeXP::m_clrHighlight;
    using CMFCVisualManagerOffice2003::m_clrBarGradientDark;
    using CMFCVisualManagerOffice2003::m_clrBarGradientLight;
    // The gradient colours follow each other as in the public header.
    COLORREF ToolBarDark() const { return m_gradients[0]; }
    COLORREF ToolBarLight() const { return m_gradients[1]; }
};
const GradientLook* CurrentGradients() {
    const auto* manager = CMFCVisualManager::GetInstance();
    return manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerOffice2003)) ? static_cast<const GradientLook*>(manager) : nullptr;
}

bool Below(const CMFCBaseTabCtrl* tabs) { return tabs->GetLocation() == CMFCBaseTabCtrl::LOCATION_BOTTOM; }

// Visual Studio 2008 shows its documents on a gradient over the whole width of the frame.
void FillDocumentBar(CDC* dc, const CRect& rect, const CWnd* window, const GradientLook& look) {
    CRect bar(0, 0, Global().rectVirtual.Width() + 10, rect.bottom);
    if (const auto* frame = window->GetParentFrame()) {
        POINT origin{};
        ::MapWindowPoints(window->m_hWnd, frame->m_hWnd, &origin, 1);
        bar.left -= origin.x;
        bar.right -= origin.x;
        bar.top -= origin.y;
    }
    DrawingManager(*dc).Gradient(bar, look.m_clrBarGradientDark, look.m_clrBarGradientLight, FALSE);
}
}

void EraseTabs(TabStyle style, CDC* dc, CRect bounds, const CMFCBaseTabCtrl* tabs, CMFCButton* button) {
    if (!Handle(dc)) return;
    const auto& global = Global();
    const auto* look = style == TabStyle::Classic ? nullptr : CurrentGradients();
    const bool flat = !tabs || tabs->IsFlatTab();
    if (look && tabs && TabsOnDialog(tabs) && (!flat || style == TabStyle::OfficeXP)) {
        Fill(dc, bounds, global.brBtnFace);
        return;
    }
    if (!look || flat) {
        Fill(dc, bounds, global.brBarFace);
        return;
    }
    if (button) {
        // The button shows the part of the tab area behind it.
        CRect behind, area(0, 0, 0, 0);
        tabs->GetClientRect(behind);
        tabs->GetTabsRect(area);
        if (Below(tabs)) behind.top = area.top;
        else behind.bottom = area.bottom;
        ::MapWindowPoints(tabs->m_hWnd, button->m_hWnd, reinterpret_cast<POINT*>(&behind), 2);
        const HRGN region = ::CreateRectRgnIndirect(bounds);
        ::SelectClipRgn(Handle(dc), region);
        ::DeleteObject(region);
        if (style == TabStyle::VS2008 && tabs->IsVS2005Style()) FillDocumentBar(dc, bounds, button, *look);
        else CMFCVisualManager::GetInstance()->OnEraseTabsArea(dc, behind, tabs);
        ::SelectClipRgn(Handle(dc), nullptr);
        return;
    }
    if (style == TabStyle::OfficeXP) {
        const bool below = Below(tabs);
        DrawingManager(*dc).Gradient(bounds, below ? look->ToolBarDark() : look->ToolBarLight(), below ? look->ToolBarLight() : look->ToolBarDark(), TRUE);
    } else if (style == TabStyle::VS2008 && tabs->IsVS2005Style()) {
        FillDocumentBar(dc, bounds, tabs, *look);
    } else {
        Fill(dc, bounds, tabs->IsOneNoteStyle() || tabs->IsVS2005Style() ? global.brBarFace : global.brBtnFace);
    }
}

BOOL EraseTabFrame(CDC* dc, CRect bounds, const CMFCBaseTabCtrl* tabs) {
    const auto* look = CurrentGradients();
    if (!Handle(dc) || !tabs) return FALSE;
    auto* manager = CMFCVisualManager::GetInstance();
    const COLORREF own = tabs->GetTabBkColor(tabs->GetActiveTab());
    const bool flat = tabs->IsFlatTab() != FALSE;
    if (look && !flat && tabs->IsVS2005Style() && manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerVS2008))) {
        Fill(dc, bounds, own == CLR_INVALID ? look->m_clrHighlight : own);
        return TRUE;
    }
    if (!look || flat || TabsOnDialog(tabs))
        return impl__OnEraseTabsFrame_CMFCVisualManager__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z(manager, dc, bounds, tabs);
    if (own == CLR_INVALID && (tabs->IsOneNoteStyle() || tabs->IsVS2005Style())) {
        Fill(dc, bounds, Global().brWindow);
        return TRUE;
    }
    const COLORREF color = own == CLR_INVALID ? look->m_clrBarGradientDark : own, light = impl__PixelAlpha_CDrawingManager__SAKKH_Z(color, 130);
    const bool below = Below(tabs);
    DrawingManager(*dc).Diagonal(bounds, below ? light : color, below ? color : light);
    return TRUE;
}

void DrawTabButton(CDC* dc, CRect bounds, CMFCButton* button, UINT state) {
    CMFCVisualManager::GetInstance()->CMFCVisualManager::OnDrawTabsButtonBorder(dc, bounds, button, state, nullptr);
}

void DrawResizeBar(CDC* dc, CRect bounds, const CMFCBaseTabCtrl* tabs, BOOL vertical, CBrush* brush, CPen* pen) {
    const auto* look = CurrentGradients();
    if (Handle(dc) && tabs && look && !tabs->IsFlatTab() && CMFCVisualManager::GetInstance()->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerVS2008))) {
        const HRGN region = ::CreateRectRgnIndirect(bounds);
        ::SelectClipRgn(Handle(dc), region);
        ::DeleteObject(region);
        FillDocumentBar(dc, bounds, tabs, *look);
        ::SelectClipRgn(Handle(dc), nullptr);
        return;
    }
    if (brush) Fill(dc, bounds, *brush);
    if (!pen) return;
    const PenScope line(dc, *pen);
    if (vertical) line.Line(bounds.left, bounds.top, bounds.left, bounds.bottom);
    else line.Line(bounds.left, bounds.top, bounds.right, bounds.top);
}

// The tabs of Office 2003 and Visual Studio: gradients in the colour of the tab.
void FillTab(CDC* dc, CRect bounds, CBrush* brush, int index, BOOL active, const CMFCBaseTabCtrl* tabs) {
    if (!Handle(dc) || !tabs) return;
    const COLORREF own = tabs->GetTabBkColor(index);
    const bool colored = own != CLR_INVALID, flat = tabs->IsFlatTab() != FALSE;
    const bool rounded = tabs->IsVS2005Style() || tabs->IsLeftRightRounded(), styled = rounded || tabs->IsOneNoteStyle();
    const auto* look = CurrentGradients();
    if (flat || TabsOnDialog(tabs) || !look) {
        if (colored && !active) Fill(dc, bounds, own);
        else if (active && !colored && styled && !flat) Fill(dc, bounds, Global().brWindow);
        else if (brush && (active || (styled && !flat))) Fill(dc, bounds, *brush);
        return;
    }
    if (!colored) {
        const bool all = rounded || CMFCVisualManager::GetInstance()->AlwaysHighlight3DTabs();
        if (all && active) {
            Fill(dc, bounds, Global().brWindow);
            return;
        }
        if (!all && !active) return;
    }
    const COLORREF color = colored ? own : impl__PixelAlpha_CDrawingManager__SAKKH_Z(look->m_clrBarGradientDark, 105);
    const COLORREF light = impl__PixelAlpha_CDrawingManager__SAKKH_Z(color, 120);
    const bool below = Below(tabs);
    DrawingManager(*dc).Gradient(bounds, below ? light : color, below ? color : light, TRUE);
}

void DrawTabContent(CDC* dc, CRect bounds, int index, BOOL active, const CMFCBaseTabCtrl* tabs, COLORREF text) {
    if (!Handle(dc) || !tabs) return;
    auto* manager = CMFCVisualManager::GetInstance();
    const bool flat = tabs->IsFlatTab() != FALSE;
    const bool centered = !flat && (tabs->IsOneNoteStyle() || tabs->IsVS2005Style());
    if (active && tabs->IsActiveTabCloseButton()) {
        const CRect button = tabs->GetTabCloseButton();
        bounds.right = button.left;
        manager->OnDrawTabCloseButton(dc, button, tabs, tabs->IsTabCloseButtonHighlighted(), tabs->IsTabCloseButtonPressed(), FALSE);
    }

    CString label;
    tabs->GetTabLabel(index, label);
    UINT format = DT_SINGLELINE | DT_VCENTER;
    if (tabs->LabelNoPrefix()) format |= DT_NOPREFIX;
    if (flat) {
        manager->AdjustTabTextRect(bounds);
        Text(dc, label, bounds, format | DT_CENTER);
        return;
    }

    enum { TextMargin = 6, ImageMargin = 4 };
    const HICON icon = tabs->GetTabHicon(index);
    const UINT image = tabs->GetTabIcon(index);
    const bool hasImage = icon || image != static_cast<UINT>(-1);
    const CSize size = hasImage ? tabs->GetImageSize() : CSize(0, 0);
    if (size.cx + 2 * ImageMargin > bounds.Width()) return;
    if (hasImage) {
        const CPoint origin(bounds.left + ImageMargin, bounds.top + (bounds.Height() - size.cy) / 2);
        if (icon) ::DrawIconEx(Handle(dc), origin.x, origin.y, icon, 0, 0, 0, nullptr, DI_NORMAL);
        else if (const auto* list = tabs->GetImageList())
            ::ImageList_Draw(list->GetSafeHandle(), static_cast<int>(image), Handle(dc), origin.x, origin.y, ILD_TRANSPARENT);
        bounds.left += size.cx;

        // A text that is cut needs some room on the right.
        SIZE extent{};
        ::GetTextExtentPoint32W(Handle(dc), label.GetString(), label.GetLength(), &extent);
        if (extent.cx > bounds.Width() && !tabs->IsLeftRightRounded()) bounds.right -= TextMargin / 2;
    }
    bounds.left += TextMargin;

    if (text == CLR_INVALID) text = manager->GetTabTextColor(tabs, index, active);
    const COLORREF old = text == CLR_INVALID ? CLR_INVALID : ::SetTextColor(Handle(dc), text);
    if (!tabs->IsTabIconOnly(index)) Text(dc, label, bounds, format | DT_END_ELLIPSIS | (centered ? DT_CENTER : 0));
    if (old != CLR_INVALID) ::SetTextColor(Handle(dc), old);
}

namespace {

// The text of a tab in its own colour. The region for the outline has replaced the clip box.
void DrawContent(CDC* dc, const CRect& rect, const CRect& clip, int index, BOOL active, const CMFCBaseTabCtrl* tabs) {
    const HDC target = Handle(dc);
    const COLORREF own = active ? CLR_INVALID : tabs->GetTabTextColor(index);
    const COLORREF old = own == CLR_INVALID ? CLR_INVALID : ::SetTextColor(target, own);
    const HRGN region = ::CreateRectRgnIndirect(clip);
    ::SelectClipRgn(target, region);
    ::DeleteObject(region);
    CMFCVisualManager::GetInstance()->OnDrawTabContent(dc, rect, index, active, tabs, CLR_INVALID);
    if (old != CLR_INVALID) ::SetTextColor(target, old);
    ::SelectClipRgn(target, nullptr);
}

void DrawFlatTab(CDC* dc, CRect rect, int index, BOOL active, const CMFCBaseTabCtrl* tabs, const CRect& clip) {
    const HDC target = Handle(dc);
    const bool top = tabs->GetLocation() == CMFCBaseTabCtrl::LOCATION_TOP;
    const int slant = tabs->GetTabsHeight() / 2;
    if (top) ++rect.top;
    else --rect.bottom;
    const POINT below[] = {{rect.left, rect.top}, {rect.left + slant, rect.bottom}, {rect.right - slant, rect.bottom}, {rect.right, rect.top}};
    const POINT above[] = {{rect.left + slant, rect.top}, {rect.left, rect.bottom}, {rect.right, rect.bottom}, {rect.right - slant, rect.top}};
    // The control has selected the brush and the pen; an inactive tab can have its own face.
    const COLORREF color = active ? CLR_INVALID : tabs->GetTabBkColor(index);
    const HBRUSH brush = color == CLR_INVALID ? nullptr : ::CreateSolidBrush(color);
    const HGDIOBJ old = brush ? ::SelectObject(target, brush) : nullptr;
    ::Polygon(target, top ? above : below, 4);
    if (brush) {
        ::SelectObject(target, old);
        ::DeleteObject(brush);
    }
    if (top) rect.left += 2;
    DrawContent(dc, rect, clip, index, active, tabs);
}

void DrawSquareTab(CMFCVisualManager* manager, CDC* dc, const CRect& rect, int index, BOOL active, const CMFCBaseTabCtrl* tabs) {
    const HDC target = Handle(dc);
    const auto& global = Global();
    const bool top = tabs->GetLocation() == CMFCBaseTabCtrl::LOCATION_TOP, wide = Of(manager).m_b3DTabWideBorder != FALSE;
    const COLORREF own = tabs->GetTabBkColor(index);
    if (own != CLR_INVALID || Of(manager).m_bAlwaysFillTab) {
        CBrush brush;
        brush.Attach(::CreateSolidBrush(own == CLR_INVALID ? global.clrBtnFace : own));
        const CRect inside(rect.left + 1, rect.top + (top ? 1 : 0), rect.right - 1, rect.bottom - (top ? 0 : 1));
        manager->OnFillTab(dc, inside, &brush, index, active, tabs);
        ::SelectClipRgn(target, nullptr);
    }

    const COLORREF left = wide ? global.clrBarHilite : global.clrBarShadow, right = wide ? global.clrBarDkShadow : global.clrBarShadow;
    if (top) {
        const int end = active ? rect.bottom : rect.bottom - 1;
        {
            const PenScope pen(dc, right);
            pen.Move(rect.right, end);
            pen.To(rect.right, rect.top + 2);
            pen.To(rect.right - 2, rect.top);
        }
        {
            const PenScope pen(dc, left);
            pen.To(rect.left + 2, rect.top);
            pen.To(rect.left, rect.top + 2);
            pen.To(rect.left, rect.bottom);
        }
        if (wide) PenScope(dc, global.clrBarShadow).Line(rect.right - 1, end, rect.right - 1, rect.top + 1);
        if (active) Bar(dc, CRect(rect.left, rect.bottom, rect.right, rect.bottom + 2), own);
    } else {
        {
            const PenScope pen(dc, left);
            pen.Line(rect.left, rect.top, rect.left, rect.bottom - 2);
        }
        {
            const PenScope pen(dc, right);
            pen.To(rect.left + 2, rect.bottom);
            pen.To(rect.right - 2, rect.bottom);
            pen.To(rect.right, rect.bottom - 2);
            pen.To(rect.right, rect.top - 1);
        }
        if (wide) {
            const PenScope pen(dc, global.clrBarShadow);
            pen.Move(rect.left + 3, rect.bottom - 1);
            pen.To(rect.right - 2, rect.bottom - 1);
            pen.To(rect.right - 1, rect.bottom - 2);
            pen.To(rect.right - 1, rect.top - 1);
        }
        if (active) Bar(dc, CRect(rect.left, rect.top - 2, rect.right, rect.top), own);
    }
}

// Tabs in the style of OneNote and Visual Studio 2005 overlap the tab before them.
CRect DrawSlantedTab(CMFCVisualManager* manager, CDC* dc, const CRect& rect, int index, BOOL active, const CMFCBaseTabCtrl* tabs) {
    const HDC target = Handle(dc);
    const auto& global = Global();
    const bool top = tabs->GetLocation() == CMFCBaseTabCtrl::LOCATION_TOP, studio = tabs->IsVS2005Style() != FALSE;
    const bool wide = Of(manager).m_b3DTabWideBorder != FALSE;
    const int height = rect.Height(), gap = studio ? 3 : 2;
    const TabColor color(tabs, index, active);

    POINT outline[8];
    SlantedOutline(rect, top, outline);
    const HRGN region = ::CreatePolygonRgn(outline, _countof(outline), ALTERNATE);
    ::SelectClipRgn(target, region);
    ::DeleteObject(region);
    CBrush brush;
    brush.Attach(::CreateSolidBrush(color.fill));
    manager->OnFillTab(dc, rect, &brush, index, active, tabs);
    ::SelectClipRgn(target, nullptr);

    CRect area(0, 0, 0, 0);
    RECT client{};
    tabs->GetTabsRect(area);
    ::GetClientRect(tabs->m_hWnd, &client);
    ::ExcludeClipRect(target, client.left, client.top, area.left - 1, client.bottom);
    if (index > 0 && !active && index != tabs->GetFirstVisibleTabNum()) {
        const int above = top ? area.top : area.top - (studio ? 2 : 1), below = top ? area.bottom + (studio ? 2 : 1) : area.bottom;
        ::ExcludeClipRect(target, area.left, above, rect.left + height - 10, below);
    }
    ::Polyline(target, outline, _countof(outline));
    ::ExcludeClipRect(target, rect.right, area.top, area.right, area.bottom);

    {
        const PenScope pen(dc, global.clrBarHilite);
        if (top) {
            for (int i = 0; i < 3; ++i) pen.Line(i ? rect.left + height + i : rect.left + 3, i ? rect.top + 2 : rect.bottom, rect.left + height + 1 + i, rect.top + 2);
            pen.Line(rect.left + height + 3, rect.top + 1, rect.right - 1, rect.top + 1);
        } else {
            pen.Line(rect.right - 1, rect.bottom - 3, rect.right - 1, rect.top - (active ? 2 : 1));
        }
        if (top && (active || !wide)) pen.Line(rect.right - 1, rect.top + 2, rect.right - 1, rect.bottom);
    }
    if (top && !active && wide) {
        const PenScope pen(dc, global.clrBarShadow);
        pen.Line(rect.right - 2, rect.top + 1, rect.right - 1, rect.top + 1);
        pen.Line(rect.right - 1, rect.top + 2, rect.right - 1, rect.bottom);
    }
    if (active) {
        // The active tab and the page have no line between them.
        const int right = studio ? rect.right : rect.right + 1, edge = top ? rect.bottom : rect.top - 2;
        Fill(dc, CRect(rect.left + gap, edge, right, edge + 2), color.fill);
    }

    CRect content = rect;
    if (studio && active) {
        content.left += height * 3 / 4;
        content.right -= 3;
        if (tabs->GetTabHicon(index) || tabs->GetTabIcon(index) != static_cast<UINT>(-1)) content.OffsetRect(4, 0);
    } else {
        content.left += height;
        content.right -= 4;
    }
    return content;
}

// Both sides are slanted steeply and end in round corners.
CRect DrawRoundedTab(CMFCVisualManager* manager, CDC* dc, const CRect& rect, int index, BOOL active, const CMFCBaseTabCtrl* tabs) {
    const HDC target = Handle(dc);
    const bool top = tabs->GetLocation() == CMFCBaseTabCtrl::LOCATION_TOP;
    const RoundedOutline outline(rect, top);
    const HRGN region = outline.Region();
    ::SelectClipRgn(target, region);
    ::DeleteObject(region);
    CBrush brush;
    brush.Attach(::CreateSolidBrush(TabColor(tabs, index, active).fill));
    manager->OnFillTab(dc, rect, &brush, index, active, tabs);
    ::SelectClipRgn(target, nullptr);

    const PenScope pen(dc, Global().clrBarShadow);
    for (const auto& line : outline.lines) pen.Line(line.left, line.top, line.right, line.bottom);
    CRect content = rect;
    content.DeflateRect(outline.steep - (top ? 2 : 1), 0);
    return content;
}
}

namespace {
// Tabs of Office XP: only the active tab has a face, the others are separated by lines.
void DrawSeparatedTab(CMFCVisualManager* manager, CDC* dc, const CRect& rect, int index, BOOL active, const CMFCBaseTabCtrl* tabs) {
    COLORREF dark, black, highlight, face, darkShadow, light;
    CBrush* faceBrush = nullptr;
    CBrush* blackBrush = nullptr;
    manager->GetTabFrameColors(tabs, dark, black, highlight, face, darkShadow, light, faceBrush, blackBrush);
    const auto* look = CurrentOfficeXP();
    const bool last = index >= tabs->GetVisibleTabsNum() - 1;
    if (index + 1 != tabs->GetActiveTab() && (!last || !look || look->m_bDrawLastTabLine)) PenScope(dc, dark).Line(rect.right, rect.top + 3, rect.right, rect.bottom - 3);
    if (active) {
        const bool below = Below(tabs);
        CRect inside = rect;
        if (below) {
            --inside.top;
        } else {
            ++inside.left;
            ++inside.bottom;
        }
        manager->OnFillTab(dc, inside, faceBrush, index, active, tabs);
        {
            const PenScope pen(dc, black);
            pen.Line(rect.right, below ? rect.top : rect.bottom, rect.right, below ? rect.bottom : rect.top);
            if (below) pen.To(rect.left, rect.bottom);
        }
        const PenScope pen(dc, highlight);
        if (!below) {
            pen.To(rect.right, rect.top);
            pen.To(rect.left, rect.top);
        }
        pen.To(rect.left, below ? rect.top - 2 : rect.bottom);
    }

    COLORREF text = black;
    if (!active) text = look && !TabsOnDialog(tabs) ? look->m_clrInactiveTabText : Global().clrBtnText;
    manager->OnDrawTabContent(dc, rect, index, active, tabs, text);
}

bool IsAnyColored(const CMFCBaseTabCtrl* tabs) {
    for (int i = 0; i < tabs->GetTabsNum(); ++i)
        if (tabs->GetTabBkColor(i) != CLR_INVALID) return true;
    return false;
}
}

bool OnDialog(const CMFCBaseTabCtrl* tabs) { return tabs && TabsOnDialog(tabs); }

void DrawTab(TabStyle style, CDC* dc, CRect bounds, int index, BOOL active, const CMFCBaseTabCtrl* tabs) {
    const HDC target = Handle(dc);
    if (!target || !tabs) return;
    auto* manager = CMFCVisualManager::GetInstance();
    if (style == TabStyle::OfficeXP && !tabs->IsFlatTab() && !tabs->IsOneNoteStyle() && !tabs->IsVS2005Style() &&
        !tabs->IsLeftRightRounded() && !IsAnyColored(tabs)) {
        DrawSeparatedTab(manager, dc, bounds, index, active, tabs);
        return;
    }
    RECT clip{};
    ::GetClipBox(target, &clip);
    if (tabs->IsFlatTab()) {
        DrawFlatTab(dc, bounds, index, active, tabs, clip);
        return;
    }
    CRect content = bounds;
    if (tabs->IsLeftRightRounded()) {
        content = DrawRoundedTab(manager, dc, bounds, index, active, tabs);
    } else {
        if (tabs->IsOneNoteStyle() || tabs->IsVS2005Style()) content = DrawSlantedTab(manager, dc, bounds, index, active, tabs);
        else DrawSquareTab(manager, dc, bounds, index, active, tabs);
        ::SelectClipRgn(target, nullptr);
    }
    DrawContent(dc, content, clip, index, active, tabs);
}

void DrawCaptionButton(CDC* dc, CMFCCaptionButton* button, BOOL active, BOOL horizontal, BOOL maximized, BOOL disabled, int image) {
    if (!dc || !button) return;
    const int id = image == -1 ? button->GetIconID(horizontal, maximized) : image;
    if (id < 0) return;
    const auto& global = Global();
    CRect rect = button->GetRect();
    const bool pressed = button->m_bPushed && (button->m_bFocused || button->m_bDroppedDown);
    CRect picture = rect;
    if (pressed) picture.OffsetRect(1, 1);
    DrawImage(dc, id, picture, disabled ? Gray : active && button->m_clrForeground == CLR_INVALID ? White : Black);
    if (pressed) {
        Frame(dc, rect, global.clrBarDkShadow, global.clrBarLight);
        rect.DeflateRect(1, 1);
        Frame(dc, rect, global.clrBarDkShadow, global.clrBarHilite);
    } else if (button->m_bPushed || button->m_bFocused || button->m_bDroppedDown) {
        Frame(dc, rect, global.clrBarHilite, global.clrBarShadow);
    }
}

// The button and its open menu look like one piece.
void ExtendMenuButton(CMFCToolBarMenuButton* button, CRect* rect) {
    struct Members : CMFCPopupMenu { using CMFCPopupMenu::m_DropDirection; };
    const auto* menu = button && rect ? static_cast<const Members*>(button->GetPopupMenu()) : nullptr;
    if (!menu) return;
    enum { Bottom = 1, Top, Right, Left };   // CMFCPopupMenu::DROP_DIRECTION
    enum { Overlap = 4 };
    switch (menu->m_DropDirection) {
    case Bottom: rect->bottom += Overlap; break;
    case Top: rect->top -= Overlap; break;
    case Right: rect->right += Overlap; break;
    case Left: rect->left -= Overlap; break;
    }
}

CMFCRibbonBar* RibbonBar(CWnd* window) {
    if (!window || !window->m_hWnd || !(window->IsKindOf(RUNTIME_CLASS(CFrameWndEx)) || window->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx)))) return nullptr;
    for (HWND child = ::GetWindow(window->m_hWnd, GW_CHILD); child; child = ::GetWindow(child, GW_HWNDNEXT)) {
        auto* bar = static_cast<CWnd*>(CWnd::FromHandlePermanent(child));
        if (bar && bar->IsKindOf(RUNTIME_CLASS(CMFCRibbonBar))) return static_cast<CMFCRibbonBar*>(bar);
    }
    return nullptr;
}
BOOL HasRibbon(CWnd* window) {
    const auto* bar = RibbonBar(window);
    return bar && ::IsWindowVisible(bar->m_hWnd);
}

namespace {
bool HasRibbonCaption(CWnd* window) {
    const auto* bar = RibbonBar(window);
    return bar && bar->m_bReplaceFrameCaption && ::IsWindowVisible(bar->m_hWnd);
}
bool IsComposed() { return impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(&Global()) != FALSE; }

// Office 2007 draws all frames itself, the look of Windows 7 only those with a ribbon in the caption.
CMFCVisualManagerOffice2007* CurrentOffice2007() {
    auto* manager = CMFCVisualManager::GetInstance();
    return manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerOffice2007)) ? static_cast<CMFCVisualManagerOffice2007*>(manager) : nullptr;
}

// The parts of an Office 2007 style that belong to the frame, in the order of the public header.
struct FrameStyle {
    struct Members : CMFCVisualManagerOffice2007 { using CMFCVisualManagerOffice2007::_styleData; using CMFCVisualManagerOffice2007::m_bNcTextCenter; };
    explicit FrameStyle(CMFCVisualManagerOffice2007& manager)
        : center(static_cast<Members&>(manager).m_bNcTextCenter),
          resources(*reinterpret_cast<OfficeResources*>(static_cast<Members&>(manager)._styleData)) {}

    enum { CloseImages = 4, RestoreImages = 6, MaximizeImages = 8, MinimizeImages = 10 };
    enum { ButtonBack = 3, Border = 6, Caption = 8 };
    enum { ActiveText = 4, InactiveText, ActiveTitle, InactiveTitle };
    CMFCControlRenderer& Part(int part) const { return resources.renderers[part]; }
    COLORREF Text(BOOL active) const { return resources.colors[active ? ActiveText : InactiveText]; }
    COLORREF Title(BOOL active) const { return resources.colors[active ? ActiveTitle : InactiveTitle]; }

    BOOL center;
    OfficeResources& resources;
};

// The width of the frame around the caption.
int FrameBorder(DWORD style) {
    const bool sizes = (style & WS_THICKFRAME) != 0, caption = (style & (WS_BORDER | WS_DLGFRAME)) != 0;
    if (!sizes && !caption) return 0;
    return ::GetSystemMetrics(sizes && caption ? SM_CXFRAME : SM_CXFIXEDFRAME);
}

void DrawStyledButton(const FrameStyle& style, CDC* dc, const CRect& rect, UINT command, int state, BOOL reduced, BOOL active) {
    int images;
    switch (command) {
    case SC_CLOSE: images = FrameStyle::CloseImages; break;
    case SC_RESTORE: images = FrameStyle::RestoreImages; break;
    case SC_MAXIMIZE: images = FrameStyle::MaximizeImages; break;
    case SC_MINIMIZE: images = FrameStyle::MinimizeImages; break;
    default: return;
    }
    const int size = reduced ? 1 : 0;
    const bool pressed = state == CMFCVisualManager::ButtonsIsPressed, hot = state == CMFCVisualManager::ButtonsIsHighlighted;
    if (active && (pressed || hot)) style.Part(FrameStyle::ButtonBack + size).Draw(dc, rect, pressed ? 1 : 0);
    enum { Regular, Hot, Pressed, Inactive };
    enum { AlignCenter = 1 };
    auto& list = style.resources.images[images + size];
    list.DrawEx(dc, rect, !active ? Inactive : pressed ? Pressed : hot ? Hot : Regular, AlignCenter, AlignCenter);
}
}

BOOL SetWindowRegion(CWnd* window, CSize size) {
    if (!window || !window->m_hWnd || IsComposed()) return FALSE;
    // Round corners. The window owns the region.
    const auto line = [&](int inset, int from, int to) { return ::CreateRectRgn(inset, from, std::max<int>(size.cx - inset, inset), std::max(to, from)); };
    const HRGN region = line(0, 3, size.cy - 3);
    for (const HRGN part : {line(3, 0, 1), line(1, 1, 3), line(1, size.cy - 3, size.cy - 1), line(3, size.cy - 1, size.cy)}) {
        ::CombineRgn(region, region, part, RGN_OR);
        ::DeleteObject(part);
    }
    ::SetWindowRgn(window->m_hWnd, region, TRUE);
    return TRUE;
}

BOOL IsActive(const CMapPtrToPtr& active, CWnd* window) {
    void* state = nullptr;
    return !window || !active.Lookup(window->m_hWnd, state) || state != nullptr;
}

BOOL Activate(CMapPtrToPtr& active, CWnd* window, BOOL state) {
    if (!window || !window->m_hWnd || IsComposed()) return FALSE;
    auto* office = CurrentOffice2007();
    if (office ? !office->IsOwnerDrawCaption() : !HasRibbonCaption(window)) return FALSE;
    active.SetAt(window->m_hWnd, reinterpret_cast<void*>(static_cast<INT_PTR>(state != FALSE)));
    window->SendMessage(WM_NCPAINT, 0, 0);
    return TRUE;
}

void DrawNcButton(CDC* dc, CRect rect, UINT command, int state, BOOL active, HANDLE theme) {
    if (!Handle(dc)) return;
    if (theme) {
        int part;
        switch (command) {
        case SC_CLOSE: part = WP_CLOSEBUTTON; break;
        case SC_RESTORE: part = WP_RESTOREBUTTON; break;
        case SC_MAXIMIZE: part = WP_MAXBUTTON; break;
        case SC_MINIMIZE: part = WP_MINBUTTON; break;
        case SC_CONTEXTHELP: part = WP_HELPBUTTON; break;
        default: return;
        }
        const int look = state == CMFCVisualManager::ButtonsIsPressed ? CBS_PUSHED : state == CMFCVisualManager::ButtonsIsHighlighted ? CBS_HOT : CBS_NORMAL;
        ::DrawThemeBackground(theme, Handle(dc), part, look, rect, nullptr);
        return;
    }
    if (auto* office = CurrentOffice2007()) {
        const CSize size = office->CaptionButtonSize(FALSE), reducedSize = office->CaptionButtonSize(TRUE);
        const bool reduced = size.cy != reducedSize.cy && rect.Width() == reducedSize.cx && rect.Height() == reducedSize.cy;
        DrawStyledButton(FrameStyle(*office), dc, rect, command, state, reduced, active);
    }
}

void DrawNcText(CDC* dc, CRect bounds, const CString* title, const CString* document, BOOL prefix,
                BOOL active, BOOL rtl, BOOL center, COLORREF glassText) {
    const HDC target = Handle(dc);
    const auto* office = CurrentOffice2007();
    if (!target || !office) return;
    const FrameStyle style(*const_cast<CMFCVisualManagerOffice2007*>(office));
    struct Segment {
        CString text;
        COLORREF color;
        int width;
    };
    const auto segment = [&](const CString* text, COLORREF color) {
        Segment result{text ? *text : CString(), color, 0};
        SIZE extent{};
        ::GetTextExtentPoint32W(target, result.text.GetString(), result.text.GetLength(), &extent);
        result.width = extent.cx;
        return result;
    };
    // The document comes first if the style of the frame says so.
    Segment first = segment(title, style.Title(active)), second = segment(document, style.Text(active));
    if (prefix) std::swap(first, second);

    const int width = first.width + second.width;
    if (width && width < bounds.Width()) {
        if (center) bounds.left += (bounds.Width() - width) / 2;
        bounds.right = bounds.left + width;
    }
    const int oldMode = ::SetBkMode(target, TRANSPARENT);
    const COLORREF oldColor = ::GetTextColor(target);
    const UINT format = DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX | (rtl ? DT_RTLREADING : 0);
    for (const auto* part : {&first, &second}) {
        if (part->text.IsEmpty() || bounds.left >= bounds.right) continue;
        CRect rect = bounds;
        if (rtl) rect.left = std::max(rect.left, rect.right - part->width);
        if (glassText != CLR_INVALID) {
            impl__DrawTextOnGlass_AFX_GLOBAL_DATA__QEAAHPEAXPEAVCDC__HHV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z(
                &Global(), nullptr, dc, 0, 0, part->text, rect, format, 10, glassText);
        } else {
            ::SetTextColor(target, part->color);
            Text(dc, part->text, rect, format);
        }
        if (rtl) bounds.right -= part->width;
        else bounds.left += part->width;
    }
    ::SetBkMode(target, oldMode);
    ::SetTextColor(target, oldColor);
}

void DrawNcCaption(CDC* dc, CRect bounds, DWORD style, DWORD extended, const CString* title,
                   const CString* document, HICON icon, BOOL prefix, BOOL active, BOOL center, const CObList* buttons) {
    auto* office = CurrentOffice2007();
    if (!Handle(dc) || !office || bounds.IsRectEmpty()) return;
    const FrameStyle look(*office);

    // The caption is composed in memory so that the text does not flicker.
    CDC memory;
    CBitmap bitmap;
    if (!memory.Attach(::CreateCompatibleDC(Handle(dc)))) return;
    bitmap.Attach(::CreateCompatibleBitmap(Handle(dc), bounds.Width(), bounds.Height()));
    const HDC target = memory.m_hDC;
    const HGDIOBJ oldBitmap = ::SelectObject(target, bitmap.GetSafeHandle());
    ::BitBlt(target, 0, 0, bounds.Width(), bounds.Height(), Handle(dc), bounds.left, bounds.top, SRCCOPY);

    look.Part(FrameStyle::Caption).Draw(&memory, bounds, active ? 0 : 1);

    const int border = FrameBorder(style);
    const bool maximized = (style & WS_MAXIMIZE) != 0;
    CRect area = bounds;
    area.DeflateRect(border, 0);
    if (maximized) area.top += border;
    if (icon) {
        enum { Margin = 5 };
        const CSize size(::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON));
        ::DrawIconEx(target, area.left + Margin, area.top + std::max<int>(area.Height() - size.cy, 0) / 2, icon, size.cx, size.cy, 0, nullptr, DI_NORMAL);
        area.left += size.cx + 2 * Margin;
    }
    for (auto position = buttons ? buttons->GetHeadPosition() : CObList::POSITION{}; position != nullptr;) {
        const auto* button = static_cast<const CMFCCaptionButton*>(buttons->GetNext(position));
        if (!button) continue;
        UINT command = 0;
        switch (button->m_nHit) {
        case HitClose: command = SC_CLOSE; break;
        case HitMaximize: command = maximized ? SC_RESTORE : SC_MAXIMIZE; break;
        case HitMinimize: command = style & WS_MINIMIZE ? SC_RESTORE : SC_MINIMIZE; break;
        }
        CRect rect = button->GetRect();
        area.right = std::min(area.right, rect.left);
        if (maximized) rect.OffsetRect(border, border);
        const int state = !button->m_bFocused ? CMFCVisualManager::ButtonsIsRegular : button->m_bPushed ? CMFCVisualManager::ButtonsIsPressed : CMFCVisualManager::ButtonsIsHighlighted;
        DrawStyledButton(look, &memory, rect, command, state, FALSE, active);
    }
    --area.right;
    const HGDIOBJ font = look.resources.captionFont.GetSafeHandle(), oldFont = font ? ::SelectObject(target, font) : nullptr;
    DrawNcText(&memory, area, title, document, prefix, active, (extended & WS_EX_LAYOUTRTL) != 0, center, CLR_INVALID);
    if (oldFont) ::SelectObject(target, oldFont);

    ::BitBlt(Handle(dc), bounds.left, bounds.top, bounds.Width(), bounds.Height(), target, 0, 0, SRCCOPY);
    ::SelectObject(target, oldBitmap);
}

BOOL PaintFrame(CWnd* window, const CObList* buttons, CRect redraw, BOOL active) {
    auto* office = CurrentOffice2007();
    if (!window || !window->m_hWnd) return FALSE;
    if (!office) return !IsComposed() && HasRibbonCaption(window);
    if (!office->IsOwnerDrawCaption()) return TRUE;

    const HWND handle = window->m_hWnd;
    const HDC target = ::GetWindowDC(handle);
    if (!target) return TRUE;
    CRect frame, client;
    ::GetWindowRect(handle, frame);
    ::GetClientRect(handle, client);
    ::MapWindowPoints(handle, nullptr, reinterpret_cast<POINT*>(&client), 2);
    client.OffsetRect(-frame.left, -frame.top);
    frame.OffsetRect(-frame.left, -frame.top);
    if (!redraw.IsRectEmpty()) ::IntersectClipRect(target, redraw.left, redraw.top, redraw.right, redraw.bottom);
    ::ExcludeClipRect(target, client.left, client.top, client.right, client.bottom);

    CDC dc;
    dc.Attach(target);
    const FrameStyle look(*office);
    const DWORD style = static_cast<DWORD>(::GetWindowLongW(handle, GWL_STYLE)), extended = static_cast<DWORD>(::GetWindowLongW(handle, GWL_EXSTYLE));
    const int border = FrameBorder(style);
    const bool ribbon = HasRibbonCaption(window), maximized = (style & WS_MAXIMIZE) != 0;
    CRect caption = frame;
    caption.bottom = border + (ribbon ? 0 : ::GetSystemMetrics(SM_CYCAPTION));
    if (!ribbon) {
        const HICON icon = SmallIcon(handle);
        const CString title = WindowText(handle), document;
        // The border of a maximized window is outside of the screen.
        if (maximized) {
            caption.InflateRect(border, 0);
            caption.top -= border;
        }
        DrawNcCaption(&dc, caption, style, extended, &title, &document, icon, (style & FWS_PREFIXTITLE) != 0, active, look.center, buttons);
    } else if (!maximized) {
        look.Part(FrameStyle::Caption).DrawFrame(&dc, caption, active ? 0 : 1);
    }
    if (!maximized) look.Part(FrameStyle::Border).DrawFrame(&dc, CRect(0, caption.bottom, frame.right, frame.bottom), active ? 0 : 1);
    ::ReleaseDC(handle, dc.Detach());
    return TRUE;
}

namespace {
bool IsPanelButton(const CMFCRibbonButton* button) { return openmfc::ribbon_side::IsKindOf(button, "CMFCRibbonDefaultPanelButton"); }

void FillRibbonButton(OfficeXPLook& look, CDC* dc, const CMFCRibbonButton* button) {
    const auto& state = State(button);
    const bool open = !state.bIsDisabled && state.bIsDroppedDown, hot = !state.bIsDisabled && state.bIsHighlighted;
    if (IsEdit(button)) {
        const CRect& edit = button->m_rectCommand;
        if (hot || open) {
            Fill(dc, edit, Global().brWindow);
        } else {
            Fill(dc, edit, Global().brBarFace);
            Highlight(dc, edit);
        }
        Frame(dc, state.rect, Global().clrBarShadow);
        return;
    }
    if (IsPanelButton(button)) return;

    const CRect &menu = button->m_rectMenu, &command = button->m_rectCommand;
    const bool split = !menu.IsRectEmpty();
    if (hot || open) {
        const bool pressed = state.bIsPressed || state.bIsDroppedDown;
        if (!split) {
            look.OnFillHighlightedArea(dc, state.rect, pressed || state.bIsChecked ? &look.m_brHighlightDn : &look.m_brHighlight, nullptr);
            return;
        }
        // The half without the mouse is paler.
        const auto half = [&](const CRect& rect, BOOL under) {
            const bool current = hot && under;
            look.OnFillHighlightedArea(dc, rect, current && pressed ? &look.m_brHighlightDn : &look.m_brHighlight, nullptr);
            if (!current) Highlight(dc, rect);
        };
        half(command, button->m_bIsCommandHighlighted);
        half(menu, button->m_bIsMenuHighlighted);
    } else if (state.bIsChecked) {
        look.OnFillHighlightedArea(dc, split ? command : CRect(state.rect), &look.m_brHighlightChecked, nullptr);
    }
}

void DrawRibbonBorder(OfficeXPLook& look, CDC* dc, const CMFCRibbonButton* button) {
    if (IsEdit(button) || IsPanelButton(button)) return;
    const auto& state = State(button);
    const bool lit = !state.bIsDisabled && (state.bIsHighlighted || state.bIsDroppedDown);
    if (!lit && !state.bIsChecked) return;
    Frame(dc, state.rect, state.bIsPressed || state.bIsDroppedDown ? look.m_clrPressedButtonBorder : look.m_clrMenuItemBorder);
    const CRect& menu = button->m_rectMenu;
    if (menu.IsRectEmpty()) return;
    const PenScope pen(dc, look.m_penMenuItemBorder);
    if (button->m_bMenuOnBottom) pen.Line(menu.left, menu.top, menu.right, menu.top);
    else pen.Line(menu.left, menu.top, menu.left, menu.bottom);
}

void DrawScroll(OfficeXPLook& look, CDC* dc, const CMFCRibbonCategoryScroll* scroll) {
    const auto& state = State(openmfc::ribbon_side::Element(scroll));
    CRect rect = state.rect;
    --rect.bottom;
    look.OnFillHighlightedArea(dc, rect, state.bIsHighlighted ? &look.m_brHighlight : &Global().brBarFace, nullptr);
    DrawImage(dc, scroll->left ? ArrowLeftLarge : ArrowRightLarge, rect);
    Frame(dc, rect, Global().clrBarShadow);
}

void DrawStatusPane(OfficeXPLook& look, CDC* dc, const CMFCRibbonStatusBarPane* pane) {
    const auto& state = State(pane);
    const CRect rect = state.rect;
    if (state.bIsHighlighted) {
        const CRect inside = Deflated(rect);
        look.OnFillHighlightedArea(dc, inside, state.bIsPressed ? &look.m_brHighlightDn : &look.m_brHighlight, nullptr);
        Frame(dc, inside, look.m_clrMenuItemBorder);
    }
    // A line separates the pane from the next one.
    Frame(dc, CRect(rect.right - 1, rect.top + 2, rect.right, rect.bottom - 2), Global().clrBarShadow);
}

// Windows 7 draws the buttons of the frame in the ribbon too.
void DrawRibbonCaptionButton(CMFCVisualManager* manager, CDC* dc, CMFCRibbonCaptionButton* button) {
    if (!manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerWindows7))) {
        manager->CMFCVisualManager::OnDrawRibbonCaptionButton(dc, button);
        return;
    }
    auto* windows = static_cast<CMFCVisualManagerWindows7*>(manager);
    const auto& state = State(button);
    CRect rect = state.rect;
    rect.DeflateRect(2, 2);
    CWnd* parent = nullptr;
    if (state.pRibbonBar) parent = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(state.pRibbonBar->m_hWnd)));
    const auto look = !state.bIsHighlighted ? CMFCVisualManager::ButtonsIsRegular : state.bIsPressed ? CMFCVisualManager::ButtonsIsPressed : CMFCVisualManager::ButtonsIsHighlighted;
    windows->DrawNcBtn(dc, rect, button->GetID(), look, FALSE, IsActive(windows->ActivationFlags(), parent), button->target != nullptr);
}
}

// The parts of the ribbon as Office XP draws them. Looks that do not derive from it use those of the base.
COLORREF DrawRibbon(CDC* dc, const void* element, RibbonPart part, const CRect*) {
    if (!Handle(dc) || !element) return CLR_INVALID;
    auto* look = CurrentOfficeXP();
    auto* manager = CMFCVisualManager::GetInstance();
    auto* object = const_cast<void*>(element);
    auto* button = static_cast<CMFCRibbonButton*>(object);
    switch (part) {
    case RibbonPart::Fill:
        if (!look) return impl__OnFillRibbonButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z(manager, dc, button);
        FillRibbonButton(*look, dc, button);
        break;
    case RibbonPart::Border:
        if (look) DrawRibbonBorder(*look, dc, button);
        else manager->CMFCVisualManager::OnDrawRibbonButtonBorder(dc, button);
        break;
    case RibbonPart::Scroll:
        if (look) DrawScroll(*look, dc, static_cast<const CMFCRibbonCategoryScroll*>(element));
        else manager->CMFCVisualManager::OnDrawRibbonCategoryScroll(dc, static_cast<CMFCRibbonCategoryScroll*>(object));
        break;
    case RibbonPart::Pane:
        if (!look) return manager->CMFCVisualManager::OnDrawRibbonStatusBarPane(dc, nullptr, static_cast<CMFCRibbonStatusBarPane*>(object));
        DrawStatusPane(*look, dc, static_cast<const CMFCRibbonStatusBarPane*>(element));
        break;
    case RibbonPart::Caption:
        DrawRibbonCaptionButton(manager, dc, static_cast<CMFCRibbonCaptionButton*>(object));
        break;
    case RibbonPart::Group:   // groups have no background of their own
        break;
    }
    return CLR_INVALID;
}

}
