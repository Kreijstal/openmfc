// CMFCVisualManagerOfficeXP — OpenMFC implementation.
//
// The Office XP look: flat bars, a side bar for the images of a menu and
// highlighted items in a pale mix of the selection colour. Everything is
// painted with the colours, brushes and pens of the object, which derived
// managers and programs change. Colours that are not part of the look come
// from the global data.

#define OPENMFC_APPCORE_IMPL

#include "detail/VisualManagerDrawing.h"
#include "detail/MfccoreSupport.h"
#include "detail/VirtualCall.h"
#include "detail/CMFCCaptionBarSupport.h"
#include "detail/CMFCTasksPaneSupport.h"
#include "detail/CMFCTasksPaneTaskGroupSupport.h"
#include "detail/CMFCTasksPaneTaskSupport.h"
#include "detail/CMFCTasksPanePropertyPageSupport.h"
#include <commctrl.h>
#include <algorithm>
#include <cstddef>
#include <string>

// CDC and CDrawingManager
extern "C" void MS_ABI impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(CDC*, const RECT*, unsigned long, unsigned long);
extern "C" unsigned long MS_ABI impl__PixelAlpha_CDrawingManager__SAKKH_Z(unsigned long color, int percent);
extern "C" unsigned long MS_ABI impl__PixelAlpha_CDrawingManager__SAKKNNN_Z(unsigned long color, double red, double green, double blue);
extern "C" void MS_ABI impl__RGBtoHSL_CDrawingManager__SAXKPEAN00_Z(unsigned long color, double* hue, double* saturation, double* luminance);
extern "C" unsigned long MS_ABI impl__HLStoRGB_ONE_CDrawingManager__SAKNNN_Z(double hue, double luminance, double saturation);
extern "C" void* MS_ABI impl___0CDrawingManager__QEAA_AEAVCDC___Z(void* pThis, void* pDC);
extern "C" void MS_ABI impl___1CDrawingManager__UEAA_XZ(void* pThis);
extern "C" int MS_ABI impl__DrawShadow_CDrawingManager__QEAAHVCRect__HHHPEAVCBitmap__1KH_Z(
    void* pThis, CRect* pRect, int nDepth, int iMinBrightness, int iMaxBrightness,
    CBitmap* pBmpSaveBottom, CBitmap* pBmpSaveRight, unsigned long clrBase, int bRightShadow);
extern "C" int MS_ABI impl__HighlightRect_CDrawingManager__QEAAHVCRect__HKHK_Z(
    void* pThis, CRect* pRect, int nPercentage, unsigned long clrTransparent, int nTolerance, unsigned long clrBlend);

// CMenuImages
extern "C" void MS_ABI impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
    CDC* pDC, int nImageID, const CRect& rect, int nImageState, const CSize& sizeImage);
extern "C" void MS_ABI impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCPoint__W4IMAGE_STATE_1_AEBVCSize___Z(
    CDC* pDC, int nImageID, const CPoint& pt, int nImageState, const CSize& sizeImage);
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize* pRet);

// The look that the overrides below fall back to
extern "C" unsigned long MS_ABI impl__GetPropertyGridGroupColor_CMFCVisualManager__UEAAKPEAVCMFCPropertyGridCtrl___Z(
    CMFCVisualManager* pThis, CMFCPropertyGridCtrl* pList);
extern "C" void MS_ABI impl__OnDrawPaneBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, CBasePane* pBar, CRect* pRect);
extern "C" unsigned long MS_ABI impl__OnFillCaptionBarButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCCaptionBar* pBar, CRect rect,
    int bIsPressed, int bIsHighlighted, int bIsDisabled, int bHasDropDownArrow, int bIsSysButton);
extern "C" void MS_ABI impl__OnDrawCaptionBarButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCCaptionBar* pBar, CRect rect,
    int bIsPressed, int bIsHighlighted, int bIsDisabled, int bHasDropDownArrow, int bIsSysButton);
extern "C" void MS_ABI impl__OnDrawMiniFrameBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z(
    CMFCVisualManager* pThis, CDC* pDC, CPaneFrameWnd* pFrameWnd, CRect rectBorder, CRect rectBorderSize);
extern "C" void MS_ABI impl__OnDrawBarGripper_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rectGripper, int bHorz, CBasePane* pBar);
extern "C" void MS_ABI impl__OnDrawSeparator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z(
    CMFCVisualManager* pThis, CDC* pDC, CBasePane* pBar, CRect rect, int bHorz);
extern "C" void MS_ABI impl__OnFillBarBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z(
    CMFCVisualManager* pThis, CDC* pDC, CBasePane* pBar, CRect rectClient, CRect rectClip, int bNCArea);

// Toolbars and their settings
extern "C" std::int32_t impl__m_bFlat_CMFCToolBarEditBoxButton__1HA;
extern "C" std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" std::int32_t impl__m_bAltCustomizeMode_CMFCToolBar__1HA;
extern "C" CSize* MS_ABI impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(CSize* pRet);
extern "C" int MS_ABI impl__GetGutterWidth_CMFCPopupMenuBar__QEAAHXZ(CMFCPopupMenuBar* pThis);

// Classes that get a look of their own
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCTasksPaneFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarPaneButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCBaseToolBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarMenuButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCPopupMenuBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCMenuBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCColorBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CAutoHideDockSite__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonPanelMenuBar__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__UpdateSysColors_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];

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
static_assert(offsetof(GlobalData, clrBtnFace) == 0x28 && offsetof(GlobalData, clrWindow) == 0x78);
static_assert(offsetof(GlobalData, fontRegular) == 0x1a8 && sizeof(GlobalData) <= 720);

GlobalData& Global() { return *reinterpret_cast<GlobalData*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A); }

// afxext.h
enum { SBPS_NOBORDERS = 0x0100, SBPS_POPOUT = 0x0200 };
enum { TBBS_CHECKED = 0x00010000, TBBS_PRESSED = 0x00020000, TBBS_DISABLED = 0x00040000 };

struct Look : CMFCVisualManagerOfficeXP {
    using CMFCVisualManagerOfficeXP::m_clrBarBkgnd;
    using CMFCVisualManagerOfficeXP::m_clrMenuRarelyUsed;
    using CMFCVisualManagerOfficeXP::m_clrMenuLight;
    using CMFCVisualManagerOfficeXP::m_clrInactiveTabText;
    using CMFCVisualManagerOfficeXP::m_clrHighlight;
    using CMFCVisualManagerOfficeXP::m_clrHighlightDn;
    using CMFCVisualManagerOfficeXP::m_clrHighlightChecked;
    using CMFCVisualManagerOfficeXP::m_clrPressedButtonBorder;
    using CMFCVisualManagerOfficeXP::m_clrGripper;
    using CMFCVisualManagerOfficeXP::m_clrSeparator;
    using CMFCVisualManagerOfficeXP::m_clrPaneBorder;
    using CMFCVisualManagerOfficeXP::m_clrMenuBorder;
    using CMFCVisualManagerOfficeXP::m_clrMenuItemBorder;
    using CMFCVisualManagerOfficeXP::m_brGripperHorz;
    using CMFCVisualManagerOfficeXP::m_brGripperVert;
    using CMFCVisualManagerOfficeXP::m_brBarBkgnd;
    using CMFCVisualManagerOfficeXP::m_brMenuRarelyUsed;
    using CMFCVisualManagerOfficeXP::m_brMenuLight;
    using CMFCVisualManagerOfficeXP::m_brTabBack;
    using CMFCVisualManagerOfficeXP::m_brHighlight;
    using CMFCVisualManagerOfficeXP::m_brHighlightDn;
    using CMFCVisualManagerOfficeXP::m_brHighlightChecked;
    using CMFCVisualManagerOfficeXP::m_brFloatToolBarBorder;
    using CMFCVisualManagerOfficeXP::m_penSeparator;
    using CMFCVisualManagerOfficeXP::m_penMenuItemBorder;
    using CMFCVisualManagerOfficeXP::m_bConnectMenuToParent;
    using CMFCVisualManager::m_bEnableToolbarButtonFill;
    using CMFCVisualManager::m_nGroupCaptionHorzOffset;
    using CMFCVisualManager::m_nGroupCaptionVertOffset;
    using CMFCVisualManager::m_nTasksIconHorzOffset;
    using CMFCVisualManager::m_clrMenuShadowBase;

    COLORREF PressedBorder() const {
        return m_clrPressedButtonBorder == CLR_INVALID ? m_clrMenuItemBorder : m_clrPressedButtonBorder;
    }
};
Look& Of(CMFCVisualManagerOfficeXP* manager) { return *static_cast<Look*>(manager); }

bool Is(const CObject* object, CRuntimeClass* type) { return object && object->IsKindOf(type); }

// Images of CMenuImages used here, and their colours.
enum Image {
    ArrowDown = 0, ArrowRight = 1, Minimize = 3, Restore = 4, Close = 5, ArrowUp = 7, ArrowLeft = 9,
    ArrowRightLarge = 14
};
enum ImageColor { Black = 0, Gray = 1, White = 3 };

void DrawImage(CDC* dc, int image, const CRect& rect, ImageColor color = Black) {
    impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
        dc, image, rect, color, CSize(0, 0));
}

// Text and images on a dark background are white.
bool NeedsBlackText(COLORREF background) {
    return GetRValue(background) > 128 && GetGValue(background) > 128 && GetBValue(background) > 128;
}
COLORREF TextOn(COLORREF background) { return NeedsBlackText(background) ? RGB(0, 0, 0) : RGB(255, 255, 255); }
ImageColor ImageOn(COLORREF background) { return NeedsBlackText(background) ? Black : White; }

void Frame(CDC* dc, const CRect& rect, COLORREF topLeft, COLORREF bottomRight) {
    impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(dc, rect, topLeft, bottomRight);
}
void Frame(CDC* dc, const CRect& rect, COLORREF color) { Frame(dc, rect, color, color); }

void Fill(CDC* dc, const CRect& rect, CBrush* brush) {
    ::FillRect(dc->GetSafeHdc(), rect, brush ? static_cast<HBRUSH>(brush->GetSafeHandle()) : nullptr);
}

void Line(CDC* dc, int x1, int y1, int x2, int y2, HPEN pen) {
    const HGDIOBJ old = ::SelectObject(dc->GetSafeHdc(), pen);
    ::MoveToEx(dc->GetSafeHdc(), x1, y1, nullptr);
    ::LineTo(dc->GetSafeHdc(), x2, y2);
    ::SelectObject(dc->GetSafeHdc(), old);
}
HPEN Pen(const CPen& pen) { return static_cast<HPEN>(pen.GetSafeHandle()); }

class SolidPen {
public:
    explicit SolidPen(COLORREF color) : pen_(::CreatePen(PS_SOLID, 1, color)) {}
    ~SolidPen() { ::DeleteObject(pen_); }
    SolidPen(const SolidPen&) = delete;
    SolidPen& operator=(const SolidPen&) = delete;
    operator HPEN() const { return pen_; }
private:
    HPEN pen_;
};

void FillColor(CDC* dc, const CRect& rect, COLORREF color) {
    const HBRUSH brush = ::CreateSolidBrush(color);
    ::FillRect(dc->GetSafeHdc(), rect, brush);
    ::DeleteObject(brush);
}

// Two colours for the pattern brushes of the grippers. The brushes are made when
// the first gripper is painted.
class PatternColors {
public:
    PatternColors(CMFCVisualManagerOfficeXP* manager, CDC* dc, COLORREF pattern, COLORREF background) : dc_(dc->GetSafeHdc()) {
        if (!Of(manager).m_brGripperHorz.GetSafeHandle()) manager->CreateGripperBrush();
        text_ = ::SetTextColor(dc_, pattern);
        back_ = ::SetBkColor(dc_, background);
    }
    ~PatternColors() {
        ::SetBkColor(dc_, back_);
        ::SetTextColor(dc_, text_);
    }
    PatternColors(const PatternColors&) = delete;
    PatternColors& operator=(const PatternColors&) = delete;
private:
    HDC dc_;
    COLORREF text_, back_;
};

// A filled rectangle with an outline of one pixel.
void Box(CDC* dc, const CRect& rect, HPEN outline, HGDIOBJ fill, bool rounded = false) {
    const HDC target = dc->GetSafeHdc();
    const HGDIOBJ pen = ::SelectObject(target, outline), brush = ::SelectObject(target, fill);
    // On Windows the smallest rounding leaves out the pixels at the corners. Wine draws them.
    if (rounded) ::RoundRect(target, rect.left, rect.top, rect.right, rect.bottom, 2, 2);
    else ::Rectangle(target, rect.left, rect.top, rect.right, rect.bottom);
    ::SelectObject(target, brush);
    ::SelectObject(target, pen);
}

// The frame of a floating window: an outer frame, and an inner one of the
// second brush that leaves out the pixels at the corners.
void FloatingBorder(CDC* dc, CRect border, CRect size, CBrush& outer, CBrush& inner) {
    const HDC target = dc->GetSafeHdc();
    const HGDIOBJ old = ::SelectObject(target, outer.GetSafeHandle());
    ::PatBlt(target, border.left, border.top, size.left, border.Height(), PATCOPY);
    ::PatBlt(target, border.left, border.top, border.Width(), size.top, PATCOPY);
    ::PatBlt(target, border.right - size.right, border.top, size.right, border.Height(), PATCOPY);
    ::PatBlt(target, border.left, border.bottom - size.bottom, border.Width(), size.bottom, PATCOPY);

    border.DeflateRect(2, 2);
    size.DeflateRect(2, 2);
    ::SelectObject(target, inner.GetSafeHandle());
    ::PatBlt(target, border.left, border.top + 1, size.left, border.Height() - 2, PATCOPY);
    ::PatBlt(target, border.left + 1, border.top, border.Width() - 2, size.top, PATCOPY);
    ::PatBlt(target, border.right - size.right, border.top + 1, size.right, border.Height() - 2, PATCOPY);
    ::PatBlt(target, border.left + 1, border.bottom - size.bottom, border.Width() - 2, size.bottom, PATCOPY);
    ::SelectObject(target, old);
}

class DrawingManager {
public:
    explicit DrawingManager(CDC* dc) { impl___0CDrawingManager__QEAA_AEAVCDC___Z(object_, dc); }
    ~DrawingManager() { impl___1CDrawingManager__UEAA_XZ(object_); }
    DrawingManager(const DrawingManager&) = delete;
    DrawingManager& operator=(const DrawingManager&) = delete;
    void Highlight(CRect rect) {
        impl__HighlightRect_CDrawingManager__QEAAHVCRect__HKHK_Z(object_, &rect, -1, CLR_INVALID, 0, CLR_INVALID);
    }
    void Shadow(CRect rect, int depth, int minimum, int maximum, CBitmap* bottom, CBitmap* right, COLORREF base,
                BOOL rightSide) {
        impl__DrawShadow_CDrawingManager__QEAAHVCRect__HHHPEAVCBitmap__1KH_Z(
            object_, &rect, depth, minimum, maximum, bottom, right, base, rightSide);
    }
private:
    alignas(void*) unsigned char object_[16];
};

COLORREF Mix(COLORREF a, int weightA, COLORREF b, int weightB) {
    const int total = weightA + weightB;
    return RGB((GetRValue(a) * weightA + GetRValue(b) * weightB) / total,
               (GetGValue(a) * weightA + GetGValue(b) * weightB) / total,
               (GetBValue(a) * weightA + GetBValue(b) * weightB) / total);
}
COLORREF Scale(COLORREF color, int percent) { return impl__PixelAlpha_CDrawingManager__SAKKH_Z(color, percent); }

void Renew(CBrush& brush, COLORREF color) {
    brush.DeleteObject();
    brush.Attach(::CreateSolidBrush(color));
}
void Renew(CPen& pen, COLORREF color) {
    pen.DeleteObject();
    pen.Attach(::CreatePen(PS_SOLID, 1, color));
}

CSize MenuImageSize() {
    CSize size;
    impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(&size);
    return size;
}

bool IsMenuButton(const CMFCToolBarButton* button) {
    return Is(button, impl__GetThisClass_CMFCToolBarMenuButton__SAPEAUCRuntimeClass__XZ());
}
bool IsInPopupMenu(const CMFCToolBarButton* button) {
    return Is(button->m_pWndParent, impl__GetThisClass_CMFCPopupMenuBar__SAPEAUCRuntimeClass__XZ());
}

// The bars of popup menus with a side bar for images. Colour bars and ribbon
// panels are popup menu bars too, but have none.
CMFCPopupMenuBar* MenuWithImages(CBasePane* bar) {
    if (!Is(bar, impl__GetThisClass_CMFCPopupMenuBar__SAPEAUCRuntimeClass__XZ()) ||
        Is(bar, impl__GetThisClass_CMFCColorBar__SAPEAUCRuntimeClass__XZ()) ||
        Is(bar, impl__GetThisClass_CMFCRibbonPanelMenuBar__SAPEAUCRuntimeClass__XZ()))
        return nullptr;
    return static_cast<CMFCPopupMenuBar*>(bar);
}

// Docking panes have their name on the gripper.
void DrawPaneName(CDC* dc, CRect rect, BOOL horizontal, CBasePane* pane) {
    std::wstring name(pane->GetWindowTextLengthW() + 1, L'\0');
    name.resize(pane->GetWindowTextW(&name[0], static_cast<int>(name.size())));
    name = L" " + name + L" ";
    const int length = static_cast<int>(name.size());

    const HDC target = dc->GetSafeHdc();
    CFont& font = horizontal ? Global().fontVert : Global().fontRegular;
    const HGDIOBJ oldFont = ::SelectObject(target, font.GetSafeHandle());
    const COLORREF oldText = ::SetTextColor(target, Global().clrBarText);
    const COLORREF oldBack = ::SetBkColor(target, Global().clrBarFace);
    const int oldMode = ::SetBkMode(target, horizontal ? TRANSPARENT : OPAQUE);
    SIZE size{};
    ::GetTextExtentPoint32W(target, name.c_str(), length, &size);
    if (horizontal) {
        // The font is turned clockwise: lines start at the right.
        rect.left = rect.right - (rect.Width() - size.cy + 1) / 2;
        rect.right = rect.left + size.cy;
        ::DrawTextW(target, name.c_str(), length, rect, DT_SINGLELINE | DT_NOCLIP);
    } else {
        rect.top += (rect.Height() - size.cy - 1) / 2;
        ::DrawTextW(target, name.c_str(), length, rect, DT_SINGLELINE);
    }
    ::SetBkMode(target, oldMode);
    ::SetBkColor(target, oldBack);
    ::SetTextColor(target, oldText);
    ::SelectObject(target, oldFont);
}

typedef S_Cmfctaskspanetask Task;
typedef S_Cmfctaskspanetaskgroup TaskGroup;
typedef S_Cmfctaskspanepropertypage TasksPage;
typedef S_MfcFeature20Impl TasksPane;

const TasksPane* PaneOf(const TaskGroup* group) {
    const auto* page = group ? static_cast<const TasksPage*>(group->m_pPage) : nullptr;
    return page ? static_cast<const TasksPane*>(page->m_pTaskPane) : nullptr;
}
const CString& Text(void* const& string) { return reinterpret_cast<const CString&>(string); }

// Offsets of a tasks pane are -1 until the program sets them.
int Offset(const TasksPane* pane, int TasksPane::*own, int inherited) {
    return pane && pane->*own != -1 ? pane->*own : inherited;
}

void DrawTasksText(CDC* dc, CRect rect, const CString& text, CFont& font, COLORREF color, UINT format) {
    const HDC target = dc->GetSafeHdc();
    const HGDIOBJ oldFont = ::SelectObject(target, font.GetSafeHandle());
    const COLORREF oldText = ::SetTextColor(target, color);
    const int oldMode = ::SetBkMode(target, TRANSPARENT);
    ::DrawTextW(target, text.GetString(), text.GetLength(), rect, format);
    ::SetBkMode(target, oldMode);
    ::SetTextColor(target, oldText);
    ::SelectObject(target, oldFont);
}

// The open menu looks connected to the button it belongs to: the edge between
// them has the colour of the bar.
void ConnectMenu(CDC* dc, CMFCPopupMenu* menu, const CRect& menuRect, CBrush& brush) {
    const CMFCToolBarMenuButton* button = menu->m_pParentBtn;
    if (!button || !button->m_pWndParent || !button->m_pWndParent->GetSafeHwnd()) return;
    CRect rect = button->m_rect;
    ::MapWindowPoints(button->m_pWndParent->GetSafeHwnd(), menu->GetSafeHwnd(), reinterpret_cast<POINT*>(&rect), 2);

    enum { None, Below, Above, RightOf, LeftOf };  // CMFCPopupMenu::DROP_DIRECTION
    const int direction = menu->m_DropDirection;
    CRect edge = rect;
    edge.DeflateRect(1, 1);
    if (direction == Below || direction == Above) {
        const int y = direction == Below ? menuRect.top : menuRect.bottom;
        if (rect.top > y || rect.bottom < y || edge.Width() > menuRect.Width()) return;
        edge.left = (std::max)(edge.left, menuRect.left);
        edge.right = (std::min)(edge.right, menuRect.right);
        edge.top = direction == Below ? y : y - 1;
        edge.bottom = edge.top + 1;
    } else if (direction == RightOf || direction == LeftOf) {
        const int x = direction == RightOf ? menuRect.left : menuRect.right;
        if (rect.left > x || rect.right < x || edge.Height() > menuRect.Height()) return;
        edge.top = (std::max)(edge.top, menuRect.top);
        edge.bottom = (std::min)(edge.bottom, menuRect.bottom);
        edge.left = direction == RightOf ? x : x - 1;
        edge.right = edge.left + 1;
    } else {
        return;
    }
    if (edge.left < edge.right && edge.top < edge.bottom) Fill(dc, edge, &brush);
}

} // namespace

// Symbol: ?CreateObject@CMFCVisualManagerOfficeXP@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCVisualManagerOfficeXP__SAPEAVCObject__XZ() { return new CMFCVisualManagerOfficeXP(); }
// Symbol: ?GetThisClass@CMFCVisualManagerOfficeXP@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerOfficeXP__SAPEAUCRuntimeClass__XZ() { return CMFCVisualManagerOfficeXP::GetThisClass(); }
// Symbol: ?GetRuntimeClass@CMFCVisualManagerOfficeXP@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCVisualManagerOfficeXP__UEBAPEAUCRuntimeClass__XZ(CMFCVisualManagerOfficeXP* pThis) { return CMFCVisualManagerOfficeXP::GetThisClass(); }
// Symbol: ??0CMFCVisualManagerOfficeXP@@IEAA@H@Z
extern "C" void* MS_ABI impl___0CMFCVisualManagerOfficeXP__IEAA_H_Z(void* pThis, int temporary) {
    return new(pThis) CMFCVisualManagerOfficeXP(temporary);
}
// Symbol: ?OnDrawPropertySheetListItem@CMFCVisualManagerOfficeXP@@MEAAKPEAVCDC@@PEAVCMFCPropertySheet@@VCRect@@HH@Z
extern "C" unsigned long MS_ABI impl__OnDrawPropertySheetListItem_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z(
    void* pThis, CDC* pDC, void* pPropSheet, const CRect& rect, int nItem, int nState)
{
    // Highlighted, selected
    auto* manager = static_cast<CMFCVisualManagerOfficeXP*>(pThis);
    Look& look = Of(manager);
    CBrush* brush = nullptr;
    if (nState) brush = nItem ? &look.m_brHighlightDn : &look.m_brHighlightChecked;
    else if (nItem) brush = &look.m_brHighlight;
    manager->OnFillHighlightedArea(pDC, rect, brush, nullptr);
    Frame(pDC, rect, look.m_clrMenuItemBorder);
    return Global().clrBtnText;
}
CMFCVisualManagerOfficeXP::CMFCVisualManagerOfficeXP(int temporary) : CMFCVisualManager(temporary) {
    m_bOfficeXPStyleMenus = m_bMenuFlatLook = TRUE;
    m_bShadowHighlightedImage = m_bFadeInactiveImage = TRUE;
    m_bEmbossDisabledImage = m_bActiveCaptions = m_bFrameMenuCheckedItems = FALSE;
    m_nMenuBorderSize = 1;
    m_nMenuShadowDepth = 4;
    m_nVertMargin = m_nHorzMargin = m_nGroupVertOffset = 4;
    m_nGroupCaptionHeight = m_nGroupCaptionHorzOffset = m_nGroupCaptionVertOffset = 0;
    m_nTasksHorzOffset = 12;
    m_nTasksIconHorzOffset = 5;
    m_nTasksIconVertOffset = 4;
    m_clrPressedButtonBorder = CLR_INVALID;
    GlobalData& global = Global();
    if (!global.initialized) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(&global);
        global.initialized = TRUE;
    }
    impl__UpdateSysColors_AFX_GLOBAL_DATA__QEAAXXZ(&global);
    CMFCVisualManagerOfficeXP::OnUpdateSystemColors();
    ApplyVisualPaletteForClass(GetThisClass());
}
CMFCVisualManagerOfficeXP::~CMFCVisualManagerOfficeXP() {}
CObject* CMFCVisualManagerOfficeXP::CreateObject() { return new CMFCVisualManagerOfficeXP(); }
void CMFCVisualManagerOfficeXP::CreateGripperBrush() {
    // Every second line. Clear bits take the text colour.
    const WORD rows[8] = {0xff, 0, 0xff, 0, 0xff, 0, 0xff, 0};
    const WORD columns[8] = {0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa};
    const auto create = [](CBrush& brush, const WORD* pattern) {
        const HBITMAP bitmap = ::CreateBitmap(8, 8, 1, 1, pattern);
        brush.DeleteObject();
        brush.Attach(::CreatePatternBrush(bitmap));
        ::DeleteObject(bitmap);
    };
    create(m_brGripperHorz, rows);
    create(m_brGripperVert, columns);
}
// Symbol: ?CreateGripperBrush@CMFCVisualManagerOfficeXP@@MEAAXXZ
extern "C" void MS_ABI impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ(CMFCVisualManagerOfficeXP* pThis) {
    if (pThis) pThis->CMFCVisualManagerOfficeXP::CreateGripperBrush();
}

// Symbol: ?ExtendMenuButton@CMFCVisualManagerOfficeXP@@MEAAXPEAVCMFCToolBarMenuButton@@AEAVCRect@@@Z
extern "C" void MS_ABI impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z(
    CMFCVisualManagerOfficeXP* pThis, CMFCToolBarMenuButton* pMenuButton, CRect* pRect) {
    openmfc::detail::visual::ExtendMenuButton(pMenuButton, pRect);
}

// Symbol: ?GetAutoHideButtonTextColor@CMFCVisualManagerOfficeXP@@MEAAKPEAVCMFCAutoHideButton@@@Z
extern "C" unsigned long MS_ABI impl__GetAutoHideButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCAutoHideButton___Z(
    CMFCVisualManagerOfficeXP* /*pThis*/, void* /*pButton*/ /* CMFCAutoHideButton* */)
{
    return Global().clrBtnDkShadow;
}

// Symbol: ?GetHighlightedMenuItemTextColor@CMFCVisualManagerOfficeXP@@MEAAKPEAVCMFCToolBarMenuButton@@@Z
extern "C" unsigned long MS_ABI impl__GetHighlightedMenuItemTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarMenuButton___Z(
    CMFCVisualManagerOfficeXP* pThis, CMFCToolBarButton* pButton)
{
    if (pButton && (pButton->m_nStyle & TBBS_DISABLED)) return Global().clrGrayedText;
    return TextOn(Of(pThis).m_clrHighlight);
}

// Symbol: ?GetPropertyGridGroupColor@CMFCVisualManagerOfficeXP@@MEAAKPEAVCMFCPropertyGridCtrl@@@Z
extern "C" unsigned long MS_ABI impl__GetPropertyGridGroupColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCPropertyGridCtrl___Z(
    CMFCVisualManagerOfficeXP* pThis, CMFCPropertyGridCtrl* pList)
{
    const COLORREF color = impl__GetPropertyGridGroupColor_CMFCVisualManager__UEAAKPEAVCMFCPropertyGridCtrl___Z(pThis, pList);
    return Global().bitsPerPixel > 8 ? Scale(color, 94) : color;
}

// Symbol: ?GetPropertyGridGroupTextColor@CMFCVisualManagerOfficeXP@@MEAAKPEAVCMFCPropertyGridCtrl@@@Z
extern "C" unsigned long MS_ABI impl__GetPropertyGridGroupTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCPropertyGridCtrl___Z(
    CMFCVisualManagerOfficeXP* /*pThis*/, CMFCPropertyGridCtrl* /*pList*/)
{
    return Global().clrBtnShadow;
}


// Symbol: ?GetRibbonSliderColors@CMFCVisualManagerOfficeXP@@MEAAXPEAVCMFCRibbonSlider@@HHHAEAK1@Z
extern "C" void MS_ABI impl__GetRibbonSliderColors_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z(
    CMFCVisualManagerOfficeXP* pThis, void* /*pSlider*/ /* CMFCRibbonSlider* */,
    int bIsHighlighted, int bIsPressed, int bIsDisabled,
    unsigned long* pclrLine, unsigned long* pclrFill)
{
    const Look& look = Of(pThis);
    *pclrLine = bIsDisabled ? Global().clrBarShadow
              : bIsHighlighted || bIsPressed ? look.m_clrMenuItemBorder : Global().clrBarDkShadow;
    *pclrFill = !bIsHighlighted ? Global().clrBarFace : bIsPressed ? look.m_clrHighlightDn : look.m_clrHighlight;
}


// Symbol: ?GetSmartDockingBaseGuideColors@CMFCVisualManagerOfficeXP@@MEAAXAEAK0@Z
extern "C" void MS_ABI impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOfficeXP__MEAAXAEAK0_Z(
    CMFCVisualManagerOfficeXP* pThis, unsigned long* pclrBaseGroupBackground,
    unsigned long* pclrBaseGroupBorder)
{
    *pclrBaseGroupBackground = Of(pThis).m_clrBarBkgnd;
    *pclrBaseGroupBorder = Of(pThis).m_clrMenuBorder;
}

// Symbol: ?GetToolbarButtonTextColor@CMFCVisualManagerOfficeXP@@MEAAKPEAVCMFCToolBarButton@@W4AFX_BUTTON_STATE@CMFCVisualManager@@@Z
extern "C" unsigned long MS_ABI impl__GetToolbarButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z(
    CMFCVisualManagerOfficeXP* pThis, CMFCToolBarButton* pButton, int state)
{
    const UINT style = pButton ? pButton->m_nStyle : 0;
    const bool hot = state == CMFCVisualManager::ButtonsIsHighlighted &&
                     !Is(pButton, impl__GetThisClass_CMFCOutlookBarPaneButton__SAPEAUCRuntimeClass__XZ());
    if (hot && (style & (TBBS_CHECKED | TBBS_PRESSED))) return Global().clrTextHilite;
    if (style & TBBS_DISABLED) return Global().clrGrayedText;
    return hot ? Global().clrBtnText : Global().clrBarText;
}

// Symbol: ?GetWindowColor@CMFCVisualManagerOfficeXP@@MEBAKXZ
extern "C" unsigned long MS_ABI impl__GetWindowColor_CMFCVisualManagerOfficeXP__MEBAKXZ(
    const CMFCVisualManagerOfficeXP* /*pThis*/)
{
    return Global().clrWindow;
}

// Symbol: ?OnDrawBarGripper@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@HPEAVCBasePane@@@Z
extern "C" void MS_ABI impl__OnDrawBarGripper_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rectGripper, int bHorz, CBasePane* pBar)
{
    if (pBar && pBar->m_bIsDlgControl) {
        impl__OnDrawBarGripper_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z(pThis, pDC, rectGripper, bHorz, pBar);
        return;
    }
    Look& look = Of(pThis);
    const PatternColors colors(pThis, pDC, look.m_clrGripper, look.m_clrBarBkgnd);
    CRect grip = rectGripper;
    if (Is(pBar, impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ())) {
        grip.DeflateRect(4, 0);
        Fill(pDC, grip, bHorz ? &look.m_brGripperVert : &look.m_brGripperHorz);
        DrawPaneName(pDC, rectGripper, bHorz, pBar);
        return;
    }
    const CPoint center = rectGripper.CenterPoint();
    if (bHorz) {
        grip.DeflateRect(0, 5);
        grip.left = center.x - 1;
        grip.right = center.x + 2;
    } else {
        grip.DeflateRect(5, 0);
        grip.top = center.y - 1;
        grip.bottom = center.y + 2;
    }
    Fill(pDC, grip, bHorz ? &look.m_brGripperHorz : &look.m_brGripperVert);
}

// Symbol: ?OnDrawBrowseButton@CMFCVisualManagerOfficeXP@@MEAAHPEAVCDC@@VCRect@@PEAVCMFCEditBrowseCtrl@@W4AFX_BUTTON_STATE@CMFCVisualManager@@AEAK@Z
extern "C" int MS_ABI impl__OnDrawBrowseButton_CMFCVisualManagerOfficeXP__MEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_CMFCVisualManager__AEAK_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rect,
    void* /*pEdit*/ /* CMFCEditBrowseCtrl* */, int state, unsigned long* /*pclrText*/)
{
    Look& look = Of(pThis);
    const bool pressed = state == CMFCVisualManager::ButtonsIsPressed;
    if (pressed || state == CMFCVisualManager::ButtonsIsHighlighted) {
        // Covers the border of the edit box.
        rect.InflateRect(CRect(0, 1, 1, 1));
        Fill(pDC, rect, pressed ? &look.m_brHighlightDn : &look.m_brHighlight);
        Frame(pDC, rect, look.m_clrMenuItemBorder);
        if (pressed) pDC->SetTextColor(Global().clrWindow);
    } else {
        Fill(pDC, rect, &Global().brBtnFace);
        Frame(pDC, rect, Global().clrBarHilite);
    }
    return TRUE;
}

// Symbol: ?OnDrawButtonBorder@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCToolBarButton@@VCRect@@W4AFX_BUTTON_STATE@CMFCVisualManager@@@Z
extern "C" void MS_ABI impl__OnDrawButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CMFCToolBarButton* pButton, CRect rect, int state)
{
    const bool pressed = state == CMFCVisualManager::ButtonsIsPressed;
    if (!pressed && state != CMFCVisualManager::ButtonsIsHighlighted) return;
    const Look& look = Of(pThis);
    COLORREF color = pressed ? look.PressedBorder() : look.m_clrMenuItemBorder;
    if (pButton) {
        const bool checked = (pButton->m_nStyle & TBBS_CHECKED) != 0;
        const bool inMenu = IsMenuButton(pButton) && IsInPopupMenu(pButton);
        if (checked || inMenu || pButton->IsDroppedDown()) color = look.m_clrMenuItemBorder;
        if (checked && inMenu) ++rect.bottom;
    }
    Frame(pDC, rect, color);
}

// Symbol: ?OnDrawButtonSeparator@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCToolBarButton@@VCRect@@W4AFX_BUTTON_STATE@CMFCVisualManager@@H@Z
extern "C" void MS_ABI impl__OnDrawButtonSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager__H_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CMFCToolBarButton* /*pButton*/,
    CRect rect, int /*state*/, int bHorz)
{
    const HPEN pen = Pen(Of(pThis).m_penMenuItemBorder);
    if (bHorz) Line(pDC, rect.left, rect.top, rect.left, rect.bottom, pen);
    else Line(pDC, rect.left, rect.top, rect.right, rect.top, pen);
}

// Symbol: ?OnDrawCaptionBarButtonBorder@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCCaptionBar@@VCRect@@HHHHH@Z
extern "C" void MS_ABI impl__OnDrawCaptionBarButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CMFCCaptionBar* pBar, CRect rect,
    int bIsPressed, int bIsHighlighted, int bIsDisabled, int bHasDropDownArrow, int bIsSysButton)
{
    if (!pBar || !pBar->m_bIsMessageBarMode) {
        impl__OnDrawCaptionBarButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z(
            pThis, pDC, pBar, rect, bIsPressed, bIsHighlighted, bIsDisabled, bHasDropDownArrow, bIsSysButton);
        return;
    }
    const Look& look = Of(pThis);
    if (bIsHighlighted) Frame(pDC, rect, bIsSysButton && bIsPressed ? look.PressedBorder() : look.m_clrMenuItemBorder);
    else if (!bIsSysButton) Frame(pDC, rect, Global().clrBarDkShadow);
}

// Symbol: ?OnDrawCaptionBarInfoArea@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCCaptionBar@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z(
    CMFCVisualManagerOfficeXP* /*pThis*/, CDC* pDC, void* /*pBar*/ /* CMFCCaptionBar* */, CRect rect)
{
    ::FillRect(pDC->GetSafeHdc(), rect, ::GetSysColorBrush(COLOR_INFOBK));
    Frame(pDC, rect, Global().clrBarShadow);
}

// Symbol: ?OnDrawCaptionButton@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCCaptionButton@@HHHHH@Z
extern "C" void MS_ABI impl__OnDrawCaptionButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CMFCCaptionButton* pButton,
    int bActive, int bHorz, int bMaximized, int bDisabled, int nImageID)
{
    if (!pButton) return;
    Look& look = Of(pThis);
    const CRect rect = pButton->GetRect();
    const bool hot = pButton->m_bFocused || pButton->m_bDroppedDown;
    if (hot || pButton->m_bPushed) {
        const bool pressed = hot && pButton->m_bPushed;
        if (!bDisabled)
            pThis->OnFillHighlightedArea(pDC, rect, pressed ? &look.m_brHighlightDn : &look.m_brHighlight, nullptr);
        bActive = pressed && !bDisabled;
    }
    const int image = nImageID == CMenuImages::IdInvalid ? pButton->GetIconID(bHorz, bMaximized) : nImageID;
    if (image != CMenuImages::IdInvalid) {
        CSize size;
        impl__Size_CMenuImages__SA_AVCSize__XZ(&size);
        const CPoint position(rect.left + (rect.Width() - size.cx) / 2, rect.top + (rect.Height() - size.cy) / 2);
        pThis->OnDrawCaptionButtonIcon(pDC, pButton, static_cast<CMenuImages::IMAGES_IDS>(image), bActive, bDisabled, position);
    }
    if ((hot || pButton->m_bPushed) && !bDisabled) Frame(pDC, rect, Global().clrBarDkShadow);
}

// Symbol: ?OnDrawCaptionButtonIcon@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCCaptionButton@@W4IMAGES_IDS@CMenuImages@@HHVCPoint@@@Z
extern "C" void MS_ABI impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CMFCCaptionButton* pButton,
    int id, int bActive, int bDisabled, long long ptImage /* CPoint by value */)
{
    const Look& look = Of(pThis);
    ImageColor color = bActive ? White : Black;
    if (bDisabled) {
        color = Gray;
    } else if (pButton && pButton->m_bPushed) {
        color = ImageOn(look.m_clrHighlightDn);
    } else if (pButton && pButton->m_bFocused) {
        color = ImageOn(look.m_clrHighlight);
    } else if (pButton && pButton->m_clrForeground != CLR_INVALID) {
        const COLORREF text = pButton->m_clrForeground;
        color = GetRValue(text) > 192 && GetGValue(text) > 192 && GetBValue(text) > 192 ? White : Black;
    }
    const CPoint position(static_cast<int>(ptImage), static_cast<int>(ptImage >> 32));
    impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCPoint__W4IMAGE_STATE_1_AEBVCSize___Z(
        pDC, id, position, color, CSize(0, 0));
}

// Symbol: ?OnDrawComboBorder@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@HHHPEAVCMFCToolBarComboBoxButton@@@Z
extern "C" void MS_ABI impl__OnDrawComboBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rect,
    int /*bDisabled*/, int bIsDropped, int bIsHighlighted,
    void* /*pButton*/ /* CMFCToolBarComboBoxButton* */)
{
    if (!bIsDropped && !bIsHighlighted) return;
    rect.DeflateRect(1, 1);
    Frame(pDC, rect, Of(pThis).m_clrMenuItemBorder);
}

// Symbol: ?OnDrawComboDropButton@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@HHHPEAVCMFCToolBarComboBoxButton@@@Z
extern "C" void MS_ABI impl__OnDrawComboDropButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rect,
    int bDisabled, int bIsDropped, int bIsHighlighted,
    void* /*pButton*/ /* CMFCToolBarComboBoxButton* */)
{
    Look& look = Of(pThis);
    if (bIsDropped || bIsHighlighted) {
        pThis->OnFillHighlightedArea(pDC, rect, bIsDropped ? &look.m_brHighlightDn : &look.m_brHighlight, nullptr);
        Line(pDC, rect.left, rect.top, rect.left, rect.bottom, Pen(look.m_penMenuItemBorder));
    } else {
        Fill(pDC, rect, &Global().brBarFace);
        Frame(pDC, rect, Global().clrBarWindow);
    }
    DrawImage(pDC, ArrowDown, rect, bDisabled ? Gray : bIsDropped && bIsHighlighted ? White : Black);
}

// Symbol: ?OnDrawEditBorder@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@HHPEAVCMFCToolBarEditBoxButton@@@Z
extern "C" void MS_ABI impl__OnDrawEditBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rect,
    int /*bDisabled*/, int bIsHighlighted,
    void* /*pButton*/ /* CMFCToolBarEditBoxButton* */)
{
    if (!bIsHighlighted) return;
    if (impl__m_bFlat_CMFCToolBarEditBoxButton__1HA) Frame(pDC, rect, Of(pThis).m_clrMenuItemBorder);
    else ::DrawEdge(pDC->GetSafeHdc(), rect, EDGE_SUNKEN, BF_RECT);
}

// Symbol: ?OnDrawFloatingToolbarBorder@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCBaseToolBar@@VCRect@@2@Z
extern "C" void MS_ABI impl__OnDrawFloatingToolbarBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CMFCBaseToolBar* /*pToolBar*/,
    CRect rectBorder, CRect rectBorderSize)
{
    FloatingBorder(pDC, rectBorder, rectBorderSize, Of(pThis).m_brFloatToolBarBorder, Global().brBarFace);
}

// Symbol: ?OnDrawMenuArrowOnCustomizeList@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@H@Z
extern "C" void MS_ABI impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rectCommand, int /*bSelected*/)
{
    const COLORREF highlight = Of(pThis).m_clrHighlight;
    rectCommand.left = rectCommand.right - 10;
    Line(pDC, rectCommand.left, rectCommand.top + 2, rectCommand.left, rectCommand.bottom - 2, SolidPen(TextOn(highlight)));
    DrawImage(pDC, ArrowRightLarge, rectCommand, ImageOn(highlight));
}

// Symbol: ?OnDrawMenuBorder@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCPopupMenu@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawMenuBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CMFCPopupMenu* pMenu, CRect rect)
{
    Look& look = Of(pThis);
    Frame(pDC, rect, look.m_clrMenuBorder);
    CRect inner = rect;
    inner.DeflateRect(1, 1);
    Frame(pDC, inner, look.m_clrMenuLight);

    // The side bar for images reaches the border.
    const CRect side(1, 1, 2, rect.bottom - 2);
    Fill(pDC, side, &look.m_brBarBkgnd);
    if (look.m_bConnectMenuToParent && pMenu) ConnectMenu(pDC, pMenu, rect, look.m_brBarBkgnd);
}

// Symbol: ?OnDrawMenuLabel@CMFCVisualManagerOfficeXP@@MEAAKPEAVCDC@@VCRect@@@Z
extern "C" unsigned long MS_ABI impl__OnDrawMenuLabel_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rect)
{
    Fill(pDC, rect, &Of(pThis).m_brBarBkgnd);
    rect.top = rect.bottom - 2;
    Frame(pDC, rect, Global().clrBarShadow, Global().clrBarHilite);
    return Global().clrBarText;
}


// Symbol: ?OnDrawMenuResizeBar@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@H@Z
extern "C" void MS_ABI impl__OnDrawMenuResizeBar_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rect, int nResizeFlags)
{
    enum { BottomRight = 1, TopRight = 3 };  // CMFCPopupMenu::MENU_RESIZE_TYPE
    Look& look = Of(pThis);
    Fill(pDC, rect, &look.m_brMenuLight);
    rect.DeflateRect(1, 1);
    pThis->OnFillHighlightedArea(pDC, rect, &look.m_brBarBkgnd, nullptr);

    const int size = rect.Height() - 4;
    CRect grip = rect;
    grip.DeflateRect(0, 2);
    grip.left = nResizeFlags == BottomRight || nResizeFlags == TopRight ? rect.right - size - 2
                                                                        : rect.CenterPoint().x - size / 2;
    grip.right = grip.left + size;
    const PatternColors colors(pThis, pDC, Global().clrBarShadow, look.m_clrBarBkgnd);
    Fill(pDC, grip, &look.m_brGripperHorz);
}

// Symbol: ?OnDrawMenuScrollButton@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@HHHH@Z
extern "C" void MS_ABI impl__OnDrawMenuScrollButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHH_Z(
    CMFCVisualManagerOfficeXP* /*pThis*/, CDC* pDC, CRect rect,
    int bIsScrollDown, int bIsHighlited, int /*bIsPressed*/, int /*bIsDisabled*/)
{
    --rect.top;
    Fill(pDC, rect, &Global().brBarFace);
    DrawImage(pDC, bIsScrollDown ? ArrowDown : ArrowUp, rect);
    if (bIsHighlited) {
        rect.DeflateRect(1, 1);
        Box(pDC, rect, SolidPen(Global().clrBarShadow), ::GetStockObject(NULL_BRUSH), true);
    }
}

// Symbol: ?OnDrawMenuShadow@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@AEBVCRect@@1HHHPEAVCBitmap@@2H@Z
extern "C" void MS_ABI impl__OnDrawMenuShadow_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, const CRect* rectClient, const CRect* rectExclude,
    int nDepth, int iMinBrightness, int iMaxBrightness,
    CBitmap* pBmpSaveBottom, CBitmap* pBmpSaveRight, int bRTL)
{
    // Nothing is painted over the excluded part.
    const HDC target = pDC->GetSafeHdc();
    const int saved = ::SaveDC(target);
    if (rectExclude && !rectExclude->IsRectEmpty())
        ::ExcludeClipRect(target, rectExclude->left, rectExclude->top, rectExclude->right, rectExclude->bottom);
    DrawingManager(pDC).Shadow(*rectClient, nDepth, iMinBrightness, iMaxBrightness, pBmpSaveBottom, pBmpSaveRight,
                               Of(pThis).m_clrMenuShadowBase, !bRTL);
    ::RestoreDC(target, saved);
}


// Symbol: ?OnDrawMenuSystemButton@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@IIH@Z
extern "C" void MS_ABI impl__OnDrawMenuSystemButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__IIH_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rect,
    unsigned int uiSystemCommand, unsigned int nStyle, int bHighlight)
{
    int image;
    switch (uiSystemCommand) {
    case SC_CLOSE: image = Close; break;
    case SC_MINIMIZE: image = Minimize; break;
    case SC_RESTORE: image = Restore; break;
    default: return;
    }
    Look& look = Of(pThis);
    const bool disabled = (nStyle & TBBS_DISABLED) != 0;
    if (bHighlight && !disabled) {
        pThis->OnFillHighlightedArea(pDC, rect, &look.m_brHighlight, nullptr);
        Frame(pDC, rect, look.m_clrMenuItemBorder);
    }
    DrawImage(pDC, image, rect, disabled ? Gray : bHighlight ? White : Black);
}

// Symbol: ?OnDrawMiniFrameBorder@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCPaneFrameWnd@@VCRect@@2@Z
extern "C" void MS_ABI impl__OnDrawMiniFrameBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CPaneFrameWnd* pFrameWnd,
    CRect rectBorder, CRect rectBorderSize)
{
    if (Is(pFrameWnd, impl__GetThisClass_CMFCTasksPaneFrameWnd__SAPEAUCRuntimeClass__XZ()))
        FloatingBorder(pDC, rectBorder, rectBorderSize, Of(pThis).m_brFloatToolBarBorder, Global().brLight);
    else
        impl__OnDrawMiniFrameBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z(
            pThis, pDC, pFrameWnd, rectBorder, rectBorderSize);
}

// Symbol: ?OnDrawPaneBorder@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCBasePane@@AEAVCRect@@@Z
extern "C" void MS_ABI impl__OnDrawPaneBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CBasePane* pBar, CRect* pRect)
{
    if (!pBar) return;
    if (pBar->m_bIsDlgControl) {
        impl__OnDrawPaneBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z(pThis, pDC, pBar, pRect);
        return;
    }
    const DWORD style = pBar->GetPaneStyle();
    if (!(style & CBRS_BORDER_ANY)) return;

    // Window coordinates start at 0 whatever the rectangle.
    const int width = pRect->Width(), height = pRect->Height(), right = pRect->right, bottom = pRect->bottom;
    const SolidPen pen(Global().clrBarFace);
    if (style & CBRS_BORDER_LEFT) {
        Line(pDC, 0, 0, 0, height - 1, pen);
        ++pRect->left;
    }
    if (style & CBRS_BORDER_TOP) {
        Line(pDC, 0, 0, width - 1, 0, pen);
        ++pRect->top;
    }
    if (style & CBRS_BORDER_RIGHT) {
        Line(pDC, right - 1, 0, right - 1, height, pen);
        --pRect->right;
    }
    if (style & CBRS_BORDER_BOTTOM) {
        Line(pDC, 0, bottom - 1, width - 1, bottom - 1, pen);
        --pRect->bottom;
    }
}

// Symbol: ?OnDrawPaneCaption@CMFCVisualManagerOfficeXP@@MEAAKPEAVCDC@@PEAVCDockablePane@@HVCRect@@2@Z
extern "C" unsigned long MS_ABI impl__OnDrawPaneCaption_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z(
    CMFCVisualManagerOfficeXP* /*pThis*/, CDC* pDC, void* /*pBar*/ /* CDockablePane* */,
    int bActive, CRect rectCaption, CRect /*rectButtons*/)
{
    if (!bActive) {
        Box(pDC, rectCaption, SolidPen(Global().clrBarShadow), Global().brBarFace.GetSafeHandle(), true);
        return Global().clrBarText;
    }
    rectCaption.InflateRect(1, 1);
    Box(pDC, rectCaption, SolidPen(Global().clrBarLight), Global().brActiveCaption.GetSafeHandle(), true);
    return Global().clrCaptionText;
}


// Symbol: ?OnDrawPopupWindowBorder@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawPopupWindowBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rect)
{
    Frame(pDC, rect, Of(pThis).m_clrMenuBorder);
    rect.DeflateRect(1, 1);
    Frame(pDC, rect, Of(pThis).m_clrMenuLight);
}

// Symbol: ?OnDrawPopupWindowButtonBorder@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@PEAVCMFCDesktopAlertWndButton@@@Z
extern "C" void MS_ABI impl__OnDrawPopupWindowButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rect,
    void* pButton /* CMFCDesktopAlertWndButton* */)
{
    const auto* button = static_cast<const CMFCDesktopAlertWndButton*>(pButton);
    if (button && (button->m_bPushed || button->m_bHighlighted || button->m_bIsCaptionButton))
        Frame(pDC, rect, Of(pThis).m_clrMenuItemBorder);
}

// Symbol: ?OnDrawPopupWindowCaption@CMFCVisualManagerOfficeXP@@MEAAKPEAVCDC@@VCRect@@PEAVCMFCDesktopAlertWnd@@@Z
extern "C" unsigned long MS_ABI impl__OnDrawPopupWindowCaption_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rectCaption,
    void* /*pPopupWnd*/ /* CMFCDesktopAlertWnd* */)
{
    Fill(pDC, rectCaption, &Of(pThis).m_brHighlight);
    return Global().clrBarText;
}

// Symbol: ?OnDrawRibbonButtonBorder@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCRibbonButton@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CMFCRibbonButton* pButton) {
    using namespace openmfc::detail::visual;
    DrawRibbon(pDC, pButton, RibbonPart::Border);
}

// Symbol: ?OnDrawRibbonCategoryScroll@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCRibbonCategoryScroll@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonCategoryScroll_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, void* pScroll) {
    using namespace openmfc::detail::visual;
    DrawRibbon(pDC, pScroll, RibbonPart::Scroll);
}

// Symbol: ?OnDrawRibbonColorPaletteBox@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCRibbonColorButton@@PEAVCMFCRibbonGalleryIcon@@KVCRect@@HHHHH@Z
extern "C" void MS_ABI impl__OnDrawRibbonColorPaletteBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, void* /*pColorButton*/, void* /*pIcon*/,
    unsigned long color, CRect rect, int bDrawTopEdge, int bDrawBottomEdge,
    int bIsHighlighted, int bIsChecked, int /*bIsDisabled*/)
{
    Look& look = Of(pThis);
    CRect inner = rect;
    if (bIsHighlighted || bIsChecked) {
        pThis->OnFillHighlightedArea(pDC, rect, &look.m_brHighlight, nullptr);
        inner.DeflateRect(2, 2);
        if (color != CLR_INVALID) FillColor(pDC, inner, color);
        Frame(pDC, rect, bIsChecked ? look.m_clrPressedButtonBorder : look.m_clrMenuItemBorder);
        return;
    }

    inner.DeflateRect(1, 0);
    if (color != CLR_INVALID) FillColor(pDC, inner, color);
    // Boxes above each other share a frame.
    const COLORREF border = RGB(197, 197, 197);
    if (bDrawTopEdge && bDrawBottomEdge) {
        Frame(pDC, rect, border);
        return;
    }
    const SolidPen pen(border);
    Line(pDC, rect.left, rect.top, rect.left, rect.bottom, pen);
    Line(pDC, rect.right - 1, rect.top, rect.right - 1, rect.bottom, pen);
    if (bDrawTopEdge) Line(pDC, rect.left, rect.top, rect.right, rect.top, pen);
    if (bDrawBottomEdge) Line(pDC, rect.left, rect.bottom - 1, rect.right, rect.bottom - 1, pen);
}

// Symbol: ?OnDrawRibbonMenuCheckFrame@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCRibbonButton@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, void* /*pButton*/ /* CMFCRibbonButton* */,
    CRect rect)
{
    pThis->OnFillHighlightedArea(pDC, rect, &Of(pThis).m_brHighlight, nullptr);
    Frame(pDC, rect, Of(pThis).m_clrMenuItemBorder);
}


// Symbol: ?OnDrawRibbonQuickAccessToolBarSeparator@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCRibbonSeparator@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC,
    void* /*pSeparator*/ /* CMFCRibbonSeparator* */, CRect rect)
{
    const int x = rect.CenterPoint().x;
    Line(pDC, x, rect.top, x, rect.bottom - 1, Pen(Of(pThis).m_penSeparator));
}

// Symbol: ?OnDrawRibbonRecentFilesFrame@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCRibbonMainPanel@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, void* /*pPanel*/ /* CMFCRibbonMainPanel* */,
    CRect rect)
{
    Fill(pDC, rect, &Of(pThis).m_brBarBkgnd);
    rect.right = rect.left + 2;
    Frame(pDC, rect, Global().clrBarShadow, Global().clrBarHilite);
}

// Symbol: ?OnDrawRibbonStatusBarPane@CMFCVisualManagerOfficeXP@@MEAAKPEAVCDC@@PEAVCMFCRibbonStatusBar@@PEAVCMFCRibbonStatusBarPane@@@Z
extern "C" unsigned long MS_ABI impl__OnDrawRibbonStatusBarPane_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CMFCRibbonStatusBar* pBar, CMFCRibbonStatusBarPane* pPane) {
    using namespace openmfc::detail::visual;
    return DrawRibbon(pDC, pPane, RibbonPart::Pane);
}

// Symbol: ?OnDrawScrollButtons@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@AEBVCRect@@HHH@Z
extern "C" void MS_ABI impl__OnDrawScrollButtons_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEBVCRect__HHH_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, const CRect* pRect,
    int nBorderSize, int iImage, int bHilited)
{
    Look& look = Of(pThis);
    CRect area = *pRect;
    area.top -= nBorderSize;
    Fill(pDC, area, &Global().brWindow);
    if (bHilited) {
        Fill(pDC, *pRect, &look.m_brHighlight);
        Frame(pDC, *pRect, look.m_clrMenuItemBorder);
    }
    DrawImage(pDC, iImage, *pRect);
}

// Symbol: ?OnDrawSeparator@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCBasePane@@VCRect@@H@Z
extern "C" void MS_ABI impl__OnDrawSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CBasePane* pBar, CRect rect, int bHorz)
{
    if (pBar && pBar->m_bIsDlgControl) {
        impl__OnDrawSeparator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z(pThis, pDC, pBar, rect, bHorz);
        return;
    }
    const HPEN pen = Pen(Of(pThis).m_penSeparator);
    const CPoint center = rect.CenterPoint();
    if (bHorz) {
        Line(pDC, center.x, rect.top, center.x, rect.bottom - 1, pen);
        return;
    }
    if (auto* menu = MenuWithImages(pBar)) {
        // Starts beside the images and ends at the border of the menu, unless
        // more columns follow.
        const int offset = menu->GetCurrentMenuImageSize().cx + pThis->GetMenuImageMargin() + 1;
        rect.left = menu->m_bDisableSideBarInXPMode ? 0 : rect.left + offset;
        CRect client;
        menu->GetClientRect(client);
        if (client.right - rect.right < 50) rect.right = client.right;
    }
    Line(pDC, rect.left, center.y, rect.right, center.y, pen);
}

// Symbol: ?OnDrawSpinButtons@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@HHPEAVCMFCSpinButtonCtrl@@@Z
extern "C" void MS_ABI impl__OnDrawSpinButtons_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rectSpin, int nState, int bOrientation,
    void* /*pSpinCtrl*/ /* CMFCSpinButtonCtrl* */)
{
    enum { PressedUp = 1, PressedDown = 2, HotUp = 4, HotDown = 8, Disabled = 16 };  // AFX_SPIN_...
    CRect up = rectSpin, down = rectSpin;
    if (bOrientation) {
        up.left = down.right = rectSpin.left + (rectSpin.Width() + 1) / 2;
    } else {
        up.bottom = rectSpin.top + (rectSpin.Height() + 1) / 2;
        down.top = up.bottom + 1;
    }
    // Contradicting states: nothing is pressed, and the first button is hot.
    const int pressed = (nState & PressedUp) && (nState & PressedDown) ? 0 : nState;
    const bool upHot = (nState & HotUp) != 0, downHot = !upHot && (nState & HotDown);

    Look& look = Of(pThis);
    const auto draw = [&](const CRect& rect, bool isPressed, bool isHot, int image) {
        if (isPressed || isHot) {
            pThis->OnFillHighlightedArea(pDC, rect, isPressed ? &look.m_brHighlightDn : &look.m_brHighlight, nullptr);
        } else {
            Fill(pDC, rect, &Global().brBarFace);
        }
        if (!isPressed && !isHot) Frame(pDC, rect, Global().clrBarHilite);
        DrawImage(pDC, image, rect, nState & Disabled ? Gray : Black);
    };
    draw(up, (pressed & PressedUp) != 0, upHot, bOrientation ? ArrowRight : ArrowUp);
    draw(down, (pressed & PressedDown) != 0, downHot, bOrientation ? ArrowLeft : ArrowDown);
    if (upHot || downHot) Frame(pDC, upHot ? up : down, look.m_clrMenuItemBorder);
}

// Symbol: ?OnDrawSplitterBorder@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCSplitterWndEx@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawSplitterBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z(
    CMFCVisualManagerOfficeXP* /*pThis*/, CDC* pDC,
    void* /*pSplitter*/ /* CSplitterWndEx* */, CRect rect)
{
    Frame(pDC, rect, Global().clrBarShadow);
    rect.DeflateRect(1, 1);
    Frame(pDC, rect, Global().clrBarFace);
}

// Symbol: ?OnDrawSplitterBox@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCSplitterWndEx@@AEAVCRect@@@Z
extern "C" void MS_ABI impl__OnDrawSplitterBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z(
    CMFCVisualManagerOfficeXP* /*pThis*/, CDC* pDC,
    void* /*pSplitter*/ /* CSplitterWndEx* */, CRect* pRect)
{
    Frame(pDC, *pRect, Global().clrBarFace);
}

// Symbol: ?OnDrawStatusBarPaneBorder@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCStatusBar@@VCRect@@II@Z
extern "C" void MS_ABI impl__OnDrawStatusBarPaneBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC,
    void* /*pBar*/ /* CMFCStatusBar* */, CRect rectPane,
    unsigned int /*uiID*/, unsigned int nStyle)
{
    if (nStyle & SBPS_NOBORDERS) return;
    if (nStyle & SBPS_POPOUT) {
        if (Global().bitsPerPixel > 8) DrawingManager(pDC).Highlight(rectPane);
        else Fill(pDC, rectPane, &Global().brLight);
    }
    Frame(pDC, rectPane, Of(pThis).m_clrPaneBorder);
}

// Symbol: ?OnDrawTab@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@HHPEBVCMFCBaseTabCtrl@@@Z
extern "C" void MS_ABI impl__OnDrawTab_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rectTab, int iTab, int bIsActive,
    const CMFCBaseTabCtrl* pTabWnd) {
    using namespace openmfc::detail::visual;
    DrawTab(TabStyle::OfficeXP, pDC, rectTab, iTab, bIsActive, pTabWnd);
}


// Symbol: ?OnDrawTabCloseButton@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@PEBVCMFCBaseTabCtrl@@HHH@Z
extern "C" void MS_ABI impl__OnDrawTabCloseButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rect,
    const void* /*pTabWnd*/ /* const CMFCBaseTabCtrl* */,
    int bIsHighlighted, int bIsPressed, int /*bIsDisabled*/)
{
    Look& look = Of(pThis);
    if (bIsHighlighted) pThis->OnFillHighlightedArea(pDC, rect, bIsPressed ? &look.m_brHighlightDn : &look.m_brHighlight, nullptr);
    DrawImage(pDC, Close, rect);
    if (bIsHighlighted) Frame(pDC, rect, look.m_clrMenuItemBorder);
}

// Symbol: ?OnDrawTabsButtonBorder@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@AEAVCRect@@PEAVCMFCButton@@IPEAVCMFCBaseTabCtrl@@@Z
extern "C" void MS_ABI impl__OnDrawTabsButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect* pRect, CMFCButton* pButton,
    unsigned int uiState, CMFCBaseTabCtrl* pWndTab)
{
    if (!pButton || (!pButton->m_bPushed && !pButton->m_bHighlighted)) return;
    const COLORREF dark = Global().clrBarDkShadow, light = Of(pThis).m_clrGripper;
    if (pWndTab && pWndTab->IsFlatTab()) Frame(pDC, *pRect, dark);
    else if (pButton->m_bPushed && pButton->m_bHighlighted) Frame(pDC, *pRect, dark, light);
    else Frame(pDC, *pRect, light, dark);
}

// Symbol: ?OnDrawTask@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCTasksPaneTask@@PEAVCImageList@@HH@Z
extern "C" void MS_ABI impl__OnDrawTask_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CMFCTasksPaneTask* pTask, CImageList* pIcons,
    int bIsHighlighted, int /*bIsSelected*/)
{
    if (!pTask) return;
    const auto& task = *reinterpret_cast<const Task*>(pTask);
    const CRect bounds = task.m_rect;
    if (task.m_bIsSeparator) {
        const int y = bounds.CenterPoint().y;
        Line(pDC, bounds.left, y, bounds.right, y, Pen(Global().penBarShadow));
        return;
    }

    int width = 0, height = 0;
    if (pIcons) {
        ::ImageList_GetIconSize(pIcons->GetSafeHandle(), &width, &height);
        if (task.m_nIcon >= 0)
            ::ImageList_Draw(pIcons->GetSafeHandle(), task.m_nIcon, pDC->GetSafeHdc(), bounds.left, bounds.top, ILD_TRANSPARENT);
    }
    const TasksPane* pane = PaneOf(static_cast<const TaskGroup*>(task.m_pGroup));
    CRect text = bounds;
    text.left += width + Offset(pane, &TasksPane::m_nTasksIconHorzOffset, Of(pThis).m_nTasksIconHorzOffset);

    // Tasks without a command are labels.
    const bool label = task.m_uiCommandID == 0;
    CFont* font = &Global().fontRegular;
    COLORREF color = task.m_clrText == CLR_INVALID ? Global().clrWindowText : task.m_clrText;
    if (label) {
        if (task.m_bIsBold) font = &Global().fontBold;
    } else if (!task.m_bEnabled) {
        color = Global().clrGrayedText;
    } else if (bIsHighlighted) {
        font = &Global().fontUnderline;
        color = task.m_clrTextHot == CLR_INVALID ? Global().clrHotLinkNormalText : task.m_clrTextHot;
    }
    const bool wrap = pane && (label ? pane->m_bWrapLabels : pane->m_bWrapTasks);
    DrawTasksText(pDC, text, Text(task.m_strName), *font, color,
                  wrap ? DT_WORDBREAK : DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
}

// Symbol: ?OnDrawTasksGroupAreaBorder@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawTasksGroupAreaBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HH_Z(
    CMFCVisualManagerOfficeXP* /*pThis*/, CDC* /*pDC*/, CRect /*rect*/, int /*bSpecial*/, int /*bNoTitle*/)
{}

// Symbol: ?OnDrawTasksGroupCaption@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCTasksPaneTaskGroup@@HHH@Z
extern "C" void MS_ABI impl__OnDrawTasksGroupCaption_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CMFCTasksPaneTaskGroup* pGroup,
    int bIsHighlighted, int bIsSelected, int bCanCollapse)
{
    if (!pGroup) return;
    const auto& group = *reinterpret_cast<const TaskGroup*>(pGroup);
    const CString& name = Text(group.m_strName);
    if (name.IsEmpty()) return;

    Look& look = Of(pThis);
    const TasksPane* pane = PaneOf(&group);
    const CRect bounds = group.m_rect;
    CRect text = bounds;
    if (group.m_hIcon && group.m_sizeIcon.cx < bounds.Width() - bounds.Height()) {
        const int offset = 5;
        pThis->OnDrawTasksGroupIcon(pDC, pGroup, offset, bIsHighlighted, bIsSelected, bCanCollapse);
        text.left += group.m_sizeIcon.cx + offset;
    } else {
        text.left += Offset(pane, &TasksPane::m_nGroupCaptionHorzOffset, look.m_nGroupCaptionHorzOffset);
    }
    COLORREF color = bCanCollapse && bIsHighlighted ? group.m_clrTextHot : group.m_clrText;
    if (color == CLR_INVALID) color = Global().clrWindowText;
    text.top += Offset(pane, &TasksPane::m_nGroupCaptionVertOffset, look.m_nGroupCaptionVertOffset);
    if (bCanCollapse) text.right -= bounds.Height();
    DrawTasksText(pDC, text, name, Global().fontBold, color, DT_SINGLELINE | DT_VCENTER);

    if (!bCanCollapse) return;
    CSize size;
    impl__Size_CMenuImages__SA_AVCSize__XZ(&size);
    CRect button = bounds;
    button.left = button.right - size.cx;
    button.top = button.bottom - size.cy;
    if (button.left < bounds.left || button.top < bounds.top) return;
    if (bIsHighlighted) Box(pDC, button, Pen(Global().penHilite), look.m_brHighlight.GetSafeHandle());
    DrawImage(pDC, group.m_bIsCollapsed ? ArrowDown : ArrowUp, button);
}

// Symbol: ?OnDrawTearOffCaption@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@H@Z
extern "C" void MS_ABI impl__OnDrawTearOffCaption_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rect, int bIsActive)
{
    const int gripWidth = 32;
    Look& look = Of(pThis);
    Fill(pDC, rect, &look.m_brMenuLight);
    rect.DeflateRect(1, 1);
    pThis->OnFillHighlightedArea(pDC, rect, bIsActive ? &look.m_brHighlight : &look.m_brBarBkgnd, nullptr);

    CRect grip = rect;
    grip.DeflateRect(bIsActive ? 1 : 0, bIsActive ? 2 : 1);
    grip.DeflateRect((grip.Width() - gripWidth) / 2, 0);
    {
        const PatternColors colors(pThis, pDC, bIsActive ? Global().clrBarDkShadow : look.m_clrGripper,
                                   bIsActive ? look.m_clrHighlight : look.m_clrBarBkgnd);
        Fill(pDC, grip, &look.m_brGripperHorz);
    }
    if (bIsActive) Frame(pDC, rect, Global().clrBarDkShadow);
}


// Symbol: ?OnErasePopupWindowButton@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@PEAVCMFCDesktopAlertWndButton@@@Z
extern "C" void MS_ABI impl__OnErasePopupWindowButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rect,
    void* pButton /* CMFCDesktopAlertWndButton* */)
{
    auto* button = static_cast<CMFCDesktopAlertWndButton*>(pButton);
    const Look& look = Of(pThis);
    if (button && (button->m_bPushed || button->m_bHighlighted)) {
        FillColor(pDC, rect, button->m_bPushed && button->m_bHighlighted ? look.m_clrHighlightDn : look.m_clrHighlight);
        return;
    }
    // Continue the background of the window.
    const HWND window = button ? button->GetSafeHwnd() : nullptr;
    const HWND parent = window ? ::GetParent(window) : nullptr;
    if (parent) {
        ::GetClientRect(parent, rect);
        ::MapWindowPoints(parent, window, reinterpret_cast<POINT*>(&rect), 2);
    }
    pThis->OnFillPopupWindowBackground(pDC, rect);
}

// Symbol: ?OnEraseTabsArea@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@PEBVCMFCBaseTabCtrl@@@Z
extern "C" void MS_ABI impl__OnEraseTabsArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rect, const CMFCBaseTabCtrl* pTabWnd)
{
    CBrush* brush = &Of(pThis).m_brTabBack;
    if (openmfc::detail::visual::OnDialog(pTabWnd)) brush = &Global().brBtnFace;
    else if (pTabWnd && pTabWnd->IsFlatTab()) brush = &Global().brBarFace;
    Fill(pDC, rect, brush);
}

// Symbol: ?OnEraseTabsButton@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@PEAVCMFCButton@@PEAVCMFCBaseTabCtrl@@@Z
extern "C" void MS_ABI impl__OnEraseTabsButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rect, CMFCButton* pButton,
    CMFCBaseTabCtrl* pWndTab)
{
    Look& look = Of(pThis);
    if (!pWndTab || !pWndTab->IsFlatTab()) {
        Fill(pDC, rect, openmfc::detail::visual::OnDialog(pWndTab) ? &Global().brBtnFace : &look.m_brTabBack);
        return;
    }
    CBrush* brush = &Global().brBarFace;
    if (pButton && pButton->m_bHighlighted) brush = pButton->m_bPushed ? &look.m_brHighlightDn : &look.m_brHighlight;
    pThis->OnFillHighlightedArea(pDC, rect, brush, nullptr);
}

// Symbol: ?OnFillBarBackground@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCBasePane@@VCRect@@2H@Z
extern "C" void MS_ABI impl__OnFillBarBackground_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CBasePane* pBar, CRect rectClient, CRect rectClip, int bNCArea)
{
    Look& look = Of(pThis);
    const CRect area = rectClip.IsRectEmpty() ? rectClient : rectClip;
    if (pBar && !pBar->m_bIsDlgControl && Is(pBar, impl__GetThisClass_CAutoHideDockSite__SAPEAUCRuntimeClass__XZ())) {
        Fill(pDC, area, &look.m_brTabBack);
        return;
    }
    if (Is(pBar, impl__GetThisClass_CMFCRibbonPanelMenuBar__SAPEAUCRuntimeClass__XZ())) {
        Fill(pDC, area, &look.m_brMenuLight);
        return;
    }
    if (auto* menu = MenuWithImages(pBar)) {
        Fill(pDC, area, &look.m_brMenuLight);
        if (!menu->m_bDisableSideBarInXPMode) {
            CRect side = rectClient;
            side.right = side.left + impl__GetGutterWidth_CMFCPopupMenuBar__QEAAHXZ(menu);
            side.DeflateRect(0, 1);
            Fill(pDC, side, &look.m_brBarBkgnd);
        }
        return;
    }
    const bool toolbar = Is(pBar, impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ()) &&
                         !Is(pBar, impl__GetThisClass_CMFCMenuBar__SAPEAUCRuntimeClass__XZ());
    if (toolbar && !pBar->m_bIsDlgControl)
        Fill(pDC, area, &look.m_brBarBkgnd);
    else
        impl__OnFillBarBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z(
            pThis, pDC, pBar, rectClient, rectClip, bNCArea);
}

// Symbol: ?OnFillButtonInterior@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCToolBarButton@@VCRect@@W4AFX_BUTTON_STATE@CMFCVisualManager@@@Z
extern "C" void MS_ABI impl__OnFillButtonInterior_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CMFCToolBarButton* pButton, CRect rect, int state)
{
    const bool pressed = state == CMFCVisualManager::ButtonsIsPressed;
    const bool hot = state == CMFCVisualManager::ButtonsIsHighlighted;
    Look& look = Of(pThis);
    if (!look.m_bEnableToolbarButtonFill || (!pressed && !hot)) return;
    if (impl__m_bCustomizeMode_CMFCToolBar__1HA && !impl__m_bAltCustomizeMode_CMFCToolBar__1HA) return;

    const UINT style = pButton ? pButton->m_nStyle : 0;
    const bool menuButton = IsMenuButton(pButton), inMenu = menuButton && IsInPopupMenu(pButton);
    const bool open = menuButton && !inMenu && pButton->IsDroppedDown();
    if (open) pThis->ExtendMenuButton(static_cast<CMFCToolBarMenuButton*>(pButton), rect);

    CBrush* brush = &look.m_brHighlight;
    if (menuButton && (style & TBBS_DISABLED)) brush = &look.m_brMenuLight;
    else if (style & TBBS_CHECKED) brush = hot ? &look.m_brHighlightDn : &look.m_brHighlightChecked;
    else if (open) brush = &look.m_brBarBkgnd;
    else if ((style & TBBS_PRESSED) && !inMenu) brush = &look.m_brHighlightDn;
    // Checked buttons are filled up to the outside.
    if (!(style & TBBS_CHECKED)) rect.DeflateRect(1, 1);
    pThis->OnFillHighlightedArea(pDC, rect, brush, pButton);
}

// Symbol: ?OnFillCaptionBarButton@CMFCVisualManagerOfficeXP@@MEAAKPEAVCDC@@PEAVCMFCCaptionBar@@VCRect@@HHHHH@Z
extern "C" unsigned long MS_ABI impl__OnFillCaptionBarButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CMFCCaptionBar* pBar, CRect rect,
    int bIsPressed, int bIsHighlighted, int bIsDisabled, int bHasDropDownArrow, int bIsSysButton)
{
    if (!pBar || !pBar->m_bIsMessageBarMode)
        return impl__OnFillCaptionBarButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z(
            pThis, pDC, pBar, rect, bIsPressed, bIsHighlighted, bIsDisabled, bHasDropDownArrow, bIsSysButton);
    if (bIsDisabled) return CLR_INVALID;
    Look& look = Of(pThis);
    if (bIsHighlighted) {
        pThis->OnFillHighlightedArea(pDC, rect, &look.m_brHighlight, nullptr);
        return TextOn(look.m_clrHighlight);
    }
    if (!bIsSysButton) Fill(pDC, rect, &look.m_brMenuLight);
    return Global().clrBarText;
}

// Symbol: ?OnFillCommandsListBackground@CMFCVisualManagerOfficeXP@@MEAAKPEAVCDC@@VCRect@@H@Z
extern "C" unsigned long MS_ABI impl__OnFillCommandsListBackground_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect__H_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rect, int bIsSelected)
{
    Look& look = Of(pThis);
    const int side = MenuImageSize().cx + pThis->GetMenuImageMargin() + 2;
    if (bIsSelected) {
        rect.left = 0;
        pThis->OnFillHighlightedArea(pDC, rect, &look.m_brHighlight, nullptr);
        Frame(pDC, rect, look.m_clrMenuItemBorder);
        return TextOn(look.m_clrHighlight);
    }
    Fill(pDC, rect, &look.m_brMenuLight);
    rect.right = rect.left + side;
    Fill(pDC, rect, &look.m_brBarBkgnd);
    return Global().clrBarText;
}


// Symbol: ?OnFillHighlightedArea@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@PEAVCBrush@@PEAVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__OnFillHighlightedArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z(
    CMFCVisualManagerOfficeXP* /*pThis*/, CDC* pDC, CRect rect, CBrush* pBrush,
    CMFCToolBarButton* /*pButton*/)
{
    Fill(pDC, rect, pBrush);
}

// Symbol: ?OnFillMiniFrameCaption@CMFCVisualManagerOfficeXP@@MEAAKPEAVCDC@@VCRect@@PEAVCPaneFrameWnd@@H@Z
extern "C" unsigned long MS_ABI impl__OnFillMiniFrameCaption_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rectCaption, CPaneFrameWnd* pFrameWnd, int bActive)
{
    const CWnd* pane = pFrameWnd ? pFrameWnd->GetPane() : nullptr;
    if (Is(pFrameWnd, impl__GetThisClass_CMFCTasksPaneFrameWnd__SAPEAUCRuntimeClass__XZ())) {
        Fill(pDC, rectCaption, &Global().brBarFace);
        return Global().clrBarText;
    }
    CBrush* brush = bActive ? &Global().brActiveCaption : &Global().brInactiveCaption;
    if (Is(pane, impl__GetThisClass_CMFCBaseToolBar__SAPEAUCRuntimeClass__XZ())) brush = &Of(pThis).m_brFloatToolBarBorder;
    Fill(pDC, rectCaption, brush);
    return Global().clrCaptionText;
}


// Symbol: ?OnFillPopupWindowBackground@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillPopupWindowBackground_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rect)
{
    Fill(pDC, rect, &Of(pThis).m_brMenuLight);
}

// Symbol: ?OnFillRibbonButton@CMFCVisualManagerOfficeXP@@MEAAKPEAVCDC@@PEAVCMFCRibbonButton@@@Z
extern "C" unsigned long MS_ABI impl__OnFillRibbonButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCRibbonButton___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CMFCRibbonButton* pButton) {
    using namespace openmfc::detail::visual;
    return DrawRibbon(pDC, pButton, RibbonPart::Fill);
}


// Symbol: ?OnFillRibbonMenuFrame@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCRibbonMainPanel@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillRibbonMenuFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, void* /*pPanel*/ /* CMFCRibbonMainPanel* */,
    CRect rect)
{
    Fill(pDC, rect, &Of(pThis).m_brMenuLight);
}

// Symbol: ?OnFillTab@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@PEAVCBrush@@HHPEBVCMFCBaseTabCtrl@@@Z
extern "C" void MS_ABI impl__OnFillTab_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rectFill, CBrush* pbrFill,
    int iTab, int bIsActive, const CMFCBaseTabCtrl* pTabWnd)
{
    if (!pTabWnd) {
        if (bIsActive) Fill(pDC, rectFill, pbrFill);
        return;
    }
    const COLORREF own = pTabWnd->GetTabBkColor(iTab);
    if (own != CLR_INVALID) {
        if (bIsActive) {
            Fill(pDC, rectFill, pbrFill);
        } else {
            const HBRUSH brush = ::CreateSolidBrush(own);
            if (pDC) ::FillRect(pDC->GetSafeHdc(), rectFill, brush);
            ::DeleteObject(brush);
        }
        return;
    }
    const bool shaped = pTabWnd->IsOneNoteStyle() || pTabWnd->IsVS2005Style() || pTabWnd->IsLeftRightRounded();
    if (shaped) Fill(pDC, rectFill, bIsActive ? &Global().brWindow : pbrFill);
    else if (bIsActive) Fill(pDC, rectFill, pbrFill);
}

// Symbol: ?OnFillTasksGroupInterior@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@H@Z
extern "C" void MS_ABI impl__OnFillTasksGroupInterior_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z(
    CMFCVisualManagerOfficeXP* /*pThis*/, CDC* pDC, CRect rect, int /*bSpecial*/)
{
    Line(pDC, rect.left, rect.top, rect.right, rect.top, Pen(Global().penBarShadow));
}

// Symbol: ?OnHighlightMenuItem@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCToolBarMenuButton@@VCRect@@AEAK@Z
extern "C" void MS_ABI impl__OnHighlightMenuItem_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CMFCToolBarButton* pButton, CRect rect,
    unsigned long* pclrText)
{
    Look& look = Of(pThis);
    rect.DeflateRect(1, 0);
    const bool disabled = pButton && (pButton->m_nStyle & TBBS_DISABLED);
    pThis->OnFillHighlightedArea(pDC, rect, disabled ? &look.m_brMenuLight : &look.m_brHighlight, pButton);
    Frame(pDC, rect, look.m_clrMenuItemBorder);
    *pclrText = pThis->GetHighlightedMenuItemTextColor(static_cast<CMFCToolBarMenuButton*>(pButton));
}

// Symbol: ?OnHighlightQuickCustomizeMenuButton@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@PEAVCMFCToolBarMenuButton@@VCRect@@@Z
extern "C" void MS_ABI impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CMFCToolBarMenuButton* /*pButton*/, CRect rect)
{
    Fill(pDC, rect, &Of(pThis).m_brBarBkgnd);
    Frame(pDC, rect, Of(pThis).m_clrMenuBorder);
}

// Symbol: ?OnHighlightRarelyUsedMenuItems@CMFCVisualManagerOfficeXP@@MEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect___Z(
    CMFCVisualManagerOfficeXP* pThis, CDC* pDC, CRect rectRarelyUsed)
{
    --rectRarelyUsed.left;
    rectRarelyUsed.right = rectRarelyUsed.left + MenuImageSize().cx + 2 * pThis->GetMenuImageMargin() + 2;
    Fill(pDC, rectRarelyUsed, &Of(pThis).m_brMenuRarelyUsed);
}

// Symbol: ?OnUpdateSystemColors@CMFCVisualManagerOfficeXP@@MEAAXXZ
extern "C" void MS_ABI impl__OnUpdateSystemColors_CMFCVisualManagerOfficeXP__MEAAXXZ(CMFCVisualManagerOfficeXP* pThis)
{
    Look& look = Of(pThis);
    const GlobalData& global = Global();
    const bool highContrast = global.isBlackHighContrast || global.isWhiteHighContrast;
    COLORREF tabs, floating;
    if (highContrast || global.bitsPerPixel <= 8) {
        // Mixed colours are not available here.
        const bool black = global.isBlackHighContrast != FALSE;
        look.m_clrBarBkgnd = tabs = global.clrBtnFace;
        look.m_clrMenuLight = global.clrWindow;
        look.m_clrMenuRarelyUsed = black ? global.clrBtnFace : global.clrBarLight;
        look.m_clrHighlight = look.m_clrHighlightDn = black ? global.clrHilite : global.clrBtnFace;
        look.m_clrHighlightChecked = black ? global.clrHilite : global.clrWindow;
        look.m_clrGripper = look.m_clrSeparator = look.m_clrPaneBorder = floating = global.clrBtnShadow;
        look.m_clrInactiveTabText = look.m_clrMenuBorder = global.clrBtnDkShadow;
        look.m_clrMenuItemBorder = highContrast ? global.clrBtnDkShadow : global.clrHilite;
    } else {
        const COLORREF face = global.clrBarFace, window = global.clrWindow, selection = global.clrHilite;
        look.m_clrBarBkgnd = Mix(face, 215, window, 40);
        look.m_clrMenuLight = Mix(face, 36, window, 219);
        look.m_clrMenuRarelyUsed = Scale(look.m_clrBarBkgnd, 94);
        look.m_clrGripper = Scale(global.clrBarShadow, 110);
        look.m_clrSeparator = impl__PixelAlpha_CDrawingManager__SAKKNNN_Z(face, .86, .86, .86);
        look.m_clrPaneBorder = global.clrBarShadow;
        look.m_clrInactiveTabText = look.m_clrMenuBorder = Scale(face, 55);
        look.m_clrMenuItemBorder = selection;
        floating = impl__PixelAlpha_CDrawingManager__SAKKNNN_Z(global.clrBarShadow, .85, .85, .85);

        double hue, saturation, luminance;
        impl__RGBtoHSL_CDrawingManager__SAXKPEAN00_Z(face, &hue, &saturation, &luminance);
        tabs = impl__HLStoRGB_ONE_CDrawingManager__SAKNNN_Z(hue, luminance + (1 - luminance) / 2, (std::min)(1., saturation * 2));

        // A light selection colour would be hard to tell from the menu.
        impl__RGBtoHSL_CDrawingManager__SAXKPEAN00_Z(selection, &hue, &saturation, &luminance);
        const bool light = luminance > .8;
        const COLORREF mixed = Mix(selection, 77, look.m_clrMenuLight, 178);
        look.m_clrHighlight = Scale(mixed, light ? 91 : 102);
        look.m_clrHighlightDn = light ? Scale(mixed, 98) : Scale(look.m_clrHighlight, 87);
        look.m_clrHighlightChecked = Mix(selection, 1, look.m_clrMenuLight, 5);
    }

    Renew(look.m_brBarBkgnd, look.m_clrBarBkgnd);
    Renew(look.m_brMenuRarelyUsed, look.m_clrMenuRarelyUsed);
    Renew(look.m_brMenuLight, look.m_clrMenuLight);
    Renew(look.m_brTabBack, tabs);
    Renew(look.m_brHighlight, look.m_clrHighlight);
    Renew(look.m_brHighlightDn, look.m_clrHighlightDn);
    Renew(look.m_brHighlightChecked, look.m_clrHighlightChecked);
    Renew(look.m_brFloatToolBarBorder, floating);
    Renew(look.m_penSeparator, look.m_clrSeparator);
    Renew(look.m_penMenuItemBorder, look.m_clrMenuItemBorder);
}

void CMFCVisualManagerOfficeXP::OnDrawTab(CDC* dc, CRect bounds, int index, BOOL active, const CMFCBaseTabCtrl* tabs) {
    using namespace openmfc::detail::visual;
    DrawTab(TabStyle::OfficeXP, dc, bounds, index, active, tabs);
}
