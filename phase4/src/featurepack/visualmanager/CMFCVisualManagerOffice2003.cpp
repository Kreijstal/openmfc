// CMFCVisualManagerOffice2003 — OpenMFC implementation.
//
// The Office 2003 look: gradients in the colours of the Windows XP theme, or
// mixed from the system colours without one. The palette lives in the members
// of the class, where derived managers and programs change it. Displays with
// few colours and high contrast get the look of Office XP.

#define OPENMFC_APPCORE_IMPL

#include "detail/VisualManagerDrawing.h"
#include "detail/MfccoreSupport.h"
#include "detail/OfficeVisualSupport.h"
#include "detail/VirtualCall.h"
#include "detail/CMFCAutoHideButtonSupport.h"
#include "detail/FeaturePackDockSite.h"
#include "detail/CMFCTasksPaneSupport.h"
#include "detail/CMFCTasksPaneTaskGroupSupport.h"
#include "detail/CMFCTasksPaneTaskSupport.h"
#include "detail/CMFCTasksPanePropertyPageSupport.h"
#include <commctrl.h>
#include <uxtheme.h>
#include <vssym32.h>
#include <algorithm>
#include <cstddef>

// CDC and CDrawingManager
extern "C" void MS_ABI impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(CDC*, const RECT*, unsigned long, unsigned long);
extern "C" unsigned long MS_ABI impl__PixelAlpha_CDrawingManager__SAKKH_Z(unsigned long color, int percent);
extern "C" unsigned long MS_ABI impl__PixelAlpha_CDrawingManager__SAKKNNN_Z(unsigned long color, double red, double green, double blue);
extern "C" unsigned long MS_ABI impl__SmartMixColors_CDrawingManager__SAKKKNHH_Z(
    unsigned long color1, unsigned long color2, double dblLumRatio, int k1, int k2);
extern "C" void* MS_ABI impl___0CDrawingManager__QEAA_AEAVCDC___Z(void* pThis, void* pDC);
extern "C" void MS_ABI impl___1CDrawingManager__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__FillGradient_CDrawingManager__QEAAXVCRect__KKHHH_Z(
    void* pThis, CRect* pRect, unsigned long colorStart, unsigned long colorFinish, int bHorz,
    int nStartFlatPercentage, int nEndFlatPercentage);
extern "C" void MS_ABI impl__DrawEllipse_CDrawingManager__QEAAXAEBVCRect__KK_Z(
    void* pThis, const CRect* pRect, unsigned long clrFill, unsigned long clrLine);
extern "C" int MS_ABI impl__DrawGradientRing_CDrawingManager__QEAAHVCRect__KKKHHK_Z(
    void* pThis, CRect* pRect, unsigned long colorStart, unsigned long colorFinish, unsigned long colorBorder,
    int nAngle, int nWidth, unsigned long clrFace);

// CMenuImages
extern "C" void MS_ABI impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
    CDC* pDC, int nImageID, const CRect& rect, int nImageState, const CSize& sizeImage);
extern "C" void MS_ABI impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCPoint__W4IMAGE_STATE_1_AEBVCSize___Z(
    CDC* pDC, int nImageID, const CPoint& pt, int nImageState, const CSize& sizeImage);
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize* pRet);

// Toolbars
extern "C" std::int32_t impl__m_bLargeIcons_CMFCToolBar__1HA;
extern "C" CSize impl__m_sizeImage_CMFCToolBar__1VCSize__A;
extern "C" CSize impl__m_sizeCurImage_CMFCToolBar__1VCSize__A;
extern "C" CSize* MS_ABI impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(CSize* pRet);
extern "C" int MS_ABI impl__GetGutterWidth_CMFCPopupMenuBar__QEAAHXZ(CMFCPopupMenuBar* pThis);

// Classes that get a look of their own
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCMenuBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCPopupMenuBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCColorBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonPanelMenuBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCReBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCStatusBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonStatusBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCCaptionBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCCustomizeButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarMenuButton__SAPEAUCRuntimeClass__XZ();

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
static_assert(sizeof(GlobalData) <= sizeof(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A));

GlobalData& Global() { return *reinterpret_cast<GlobalData*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A); }
bool FewColors() { return Global().bitsPerPixel <= 8; }
bool HighContrast() { return Global().isBlackHighContrast || Global().isWhiteHighContrast; }
// Without gradients this look is that of Office XP.
bool Plain() { return FewColors() || HighContrast(); }

// The colours of the gradients, in the order of the public header.
struct Palette {
    COLORREF toolBarDark, toolBarLight, toolBarDisabled, toolBarVertLight, toolBarVertDark;
    COLORREF customizeDark, customizeLight, toolBarBottomLine, cornerTop, cornerBottom;
    COLORREF highlightMenuItem, highlightLight, highlightDark, highlightDnLight, highlightDnDark;
    COLORREF highlightCheckedLight, highlightCheckedDark, gripper, captionBarLight, captionBarDark;
    COLORREF taskPaneDark, taskPaneLight, groupCaptionDark, groupCaptionLight, groupCaptionSpecDark, groupCaptionSpecLight;
    COLORREF groupAreaLight, groupAreaDark, groupAreaSpecLight, groupAreaSpecDark, groupBorder;
};

struct Look : CMFCVisualManagerOffice2003 {
    using CMFCVisualManagerOfficeXP::m_clrMenuLight;
    using CMFCVisualManagerOfficeXP::m_clrMenuRarelyUsed;
    using CMFCVisualManagerOfficeXP::m_clrHighlight;
    using CMFCVisualManagerOfficeXP::m_clrHighlightDn;
    using CMFCVisualManagerOfficeXP::m_clrMenuBorder;
    using CMFCVisualManagerOfficeXP::m_clrMenuItemBorder;
    using CMFCVisualManagerOfficeXP::m_brMenuLight;
    using CMFCVisualManagerOfficeXP::m_brTabBack;
    using CMFCVisualManagerOfficeXP::m_brHighlight;
    using CMFCVisualManagerOfficeXP::m_brHighlightDn;
    using CMFCVisualManagerOfficeXP::m_brHighlightChecked;
    using CMFCVisualManagerOfficeXP::m_brFloatToolBarBorder;
    using CMFCVisualManagerOfficeXP::m_penSeparator;
    using CMFCVisualManager::m_clrMenuShadowBase;
    using CMFCVisualManager::m_nGroupCaptionHorzOffset;
    using CMFCVisualManager::m_nGroupCaptionVertOffset;
    using CMFCVisualManagerOffice2003::m_WinXPTheme;
    using CMFCVisualManagerOffice2003::m_bIsStandardWinXPTheme;
    using CMFCVisualManagerOffice2003::m_clrBarGradientDark;
    using CMFCVisualManagerOffice2003::m_clrBarGradientLight;
    using CMFCVisualManagerOffice2003::m_penBottomLine;
    using CMFCVisualManagerOffice2003::m_penSeparatorLight;
    using CMFCVisualManagerOffice2003::m_penTaskPaneGroupBorder;
    using CMFCVisualManagerOffice2003::m_brTearOffCaption;
    using CMFCVisualManagerOffice2003::m_brFace;

    static_assert(sizeof(m_gradients) == sizeof(Palette));
    Palette& Colors() { return reinterpret_cast<Palette&>(m_gradients); }
};
Look& Of(CMFCVisualManagerOffice2003* manager) { return *static_cast<Look*>(manager); }
Palette& Colors(CMFCVisualManagerOffice2003* manager) { return Of(manager).Colors(); }

HDC Handle(CDC* dc) { return dc ? dc->GetSafeHdc() : nullptr; }
bool Is(const CObject* object, CRuntimeClass* type) { return object && object->IsKindOf(type); }

// Images of CMenuImages used here, and their colours.
enum Image {
    ArrowDown = 0, ArrowUp = 7, ArrowShowAll = 8,
    CustomizeArrowDown = 29, CustomizeArrowLeft, CustomizeMoreButtonsHorz, CustomizeMoreButtonsVert
};
enum ImageColor { Black = 0, White = 3 };

void DrawImage(CDC* dc, int image, const CRect& rect, ImageColor color = Black) {
    impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(dc, image, rect, color, CSize(0, 0));
    // The library has no picture for CMenuImages yet, so the arrows are drawn here.
    constexpr COLORREF colors[]{RGB(0, 0, 0), RGB(128, 128, 128), RGB(192, 192, 192), RGB(255, 255, 255), RGB(72, 72, 72), RGB(0, 0, 0)};
    if (dc && dc->GetSafeHdc()) openmfc::office_visual::DrawArrow(dc->GetSafeHdc(), image, rect, colors[color]);
}
void DrawImage(CDC* dc, int image, const CPoint& position, ImageColor color, const CSize& size) {
    impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCPoint__W4IMAGE_STATE_1_AEBVCSize___Z(dc, image, position, color, size);
}
CSize ImageSize() {
    CSize size;
    impl__Size_CMenuImages__SA_AVCSize__XZ(&size);
    return size;
}
CSize MenuImageSize() {
    CSize size;
    impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(&size);
    return size;
}

void Frame(CDC* dc, const CRect& rect, COLORREF topLeft, COLORREF bottomRight) {
    impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(dc, rect, topLeft, bottomRight);
}
void Frame(CDC* dc, const CRect& rect, COLORREF color) { Frame(dc, rect, color, color); }

void Fill(CDC* dc, const CRect& rect, const CBrush& brush) {
    ::FillRect(Handle(dc), rect, static_cast<HBRUSH>(brush.GetSafeHandle()));
}
void Fill(CDC* dc, const CRect& rect, COLORREF color) {
    const HBRUSH brush = ::CreateSolidBrush(color);
    ::FillRect(Handle(dc), rect, brush);
    ::DeleteObject(brush);
}

void Line(CDC* dc, int x1, int y1, int x2, int y2, HGDIOBJ pen) {
    const HGDIOBJ old = ::SelectObject(Handle(dc), pen);
    ::MoveToEx(Handle(dc), x1, y1, nullptr);
    ::LineTo(Handle(dc), x2, y2);
    ::SelectObject(Handle(dc), old);
}
void Line(CDC* dc, int x1, int y1, int x2, int y2, const CPen& pen) { Line(dc, x1, y1, x2, y2, pen.GetSafeHandle()); }

class SolidPen {
public:
    explicit SolidPen(COLORREF color) : pen_(::CreatePen(PS_SOLID, 1, color)) {}
    ~SolidPen() { ::DeleteObject(pen_); }
    SolidPen(const SolidPen&) = delete;
    SolidPen& operator=(const SolidPen&) = delete;
    operator HGDIOBJ() const { return pen_; }
private:
    HPEN pen_;
};

class DrawingManager {
public:
    explicit DrawingManager(CDC* dc) { impl___0CDrawingManager__QEAA_AEAVCDC___Z(object_, dc); }
    ~DrawingManager() { impl___1CDrawingManager__UEAA_XZ(object_); }
    DrawingManager(const DrawingManager&) = delete;
    DrawingManager& operator=(const DrawingManager&) = delete;
    // From the bottom to the top, or from the left to the right. Some percent at
    // the top or the left, and at the other end, can keep their colour.
    void Gradient(CRect rect, COLORREF first, COLORREF last, BOOL up, int flatTopLeft, int flatEnd) {
        impl__FillGradient_CDrawingManager__QEAAXVCRect__KKHHH_Z(object_, &rect, first, last, up, flatTopLeft, flatEnd);
    }
    void Ellipse(const CRect& rect, COLORREF fill, COLORREF line) {
        impl__DrawEllipse_CDrawingManager__QEAAXAEBVCRect__KK_Z(object_, &rect, fill, line);
    }
    void Ring(CRect rect, COLORREF first, COLORREF last, COLORREF border, int angle, int width) {
        impl__DrawGradientRing_CDrawingManager__QEAAHVCRect__KKKHHK_Z(object_, &rect, first, last, border, angle, width, CLR_INVALID);
    }
private:
    alignas(void*) unsigned char object_[16];
};
void Rise(CDC* dc, const CRect& rect, COLORREF bottom, COLORREF top, int flatTop = 0) {
    if (dc) DrawingManager(dc).Gradient(rect, bottom, top, TRUE, flatTop, 0);
}
void Across(CDC* dc, const CRect& rect, COLORREF left, COLORREF right, int flatLeft = 0) {
    if (dc) DrawingManager(dc).Gradient(rect, left, right, FALSE, flatLeft, 0);
}

COLORREF Scale(COLORREF color, int percent) { return impl__PixelAlpha_CDrawingManager__SAKKH_Z(color, percent); }
// The hue of both colours, with the brightness of the second one.
COLORREF Tint(COLORREF hue, COLORREF brightness, int weightHue = 1, int weightBrightness = 1, double luminance = 1.) {
    return impl__SmartMixColors_CDrawingManager__SAKKKNHH_Z(hue, brightness, luminance, weightHue, weightBrightness);
}

void Renew(CBrush& brush, COLORREF color) {
    brush.DeleteObject();
    brush.Attach(::CreateSolidBrush(color));
}
void Renew(CPen& pen, COLORREF color) {
    pen.DeleteObject();
    pen.Attach(::CreatePen(PS_SOLID, 1, color));
}

COLORREF ThemeColor(HANDLE theme, int index) {
    return theme ? ::GetThemeSysColor(theme, index) : ::GetSysColor(index);
}
COLORREF ButtonColor(CMFCVisualManagerOffice2003* manager, int index) { return ThemeColor(manager->Theme(CMFCBaseVisualManager::Button), index); }
COLORREF WindowColor(CMFCVisualManagerOffice2003* manager, int index) { return ThemeColor(manager->Theme(CMFCBaseVisualManager::Window), index); }
// A colour that the theme gives as a hint for the parts of a button.
COLORREF Hint(CMFCVisualManagerOffice2003* manager, int part, int state, int property) {
    COLORREF color = RGB(0, 0, 0);
    if (const HANDLE theme = manager->Theme(CMFCBaseVisualManager::Button)) ::GetThemeColor(theme, part, state, property, &color);
    return color;
}

bool IsToolBar(const CBasePane* bar) { return Is(bar, impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ()); }
bool IsMenuBar(const CBasePane* bar) { return Is(bar, impl__GetThisClass_CMFCMenuBar__SAPEAUCRuntimeClass__XZ()); }
bool IsPopupMenuBar(const CBasePane* bar) { return Is(bar, impl__GetThisClass_CMFCPopupMenuBar__SAPEAUCRuntimeClass__XZ()); }
bool IsColorBar(const CBasePane* bar) { return Is(bar, impl__GetThisClass_CMFCColorBar__SAPEAUCRuntimeClass__XZ()); }
bool IsStatusBar(const CBasePane* bar) {
    return Is(bar, impl__GetThisClass_CMFCStatusBar__SAPEAUCRuntimeClass__XZ()) ||
           Is(bar, impl__GetThisClass_CMFCRibbonStatusBar__SAPEAUCRuntimeClass__XZ());
}

// Bars can have a size of their own, and stay small when the others grow.
CSize ImageSizeOf(const CMFCToolBar& bar) {
    if (bar.m_bLocked) return bar.m_bLargeIconsAreEnbaled ? bar.m_sizeCurImageLocked : bar.m_sizeImageLocked;
    return bar.m_bLargeIconsAreEnbaled ? impl__m_sizeCurImage_CMFCToolBar__1VCSize__A : impl__m_sizeImage_CMFCToolBar__1VCSize__A;
}

// The menu button of an open menu, and an item inside of a menu.
bool IsMenuButton(const CMFCToolBarButton* button) {
    return Is(button, impl__GetThisClass_CMFCToolBarMenuButton__SAPEAUCRuntimeClass__XZ());
}
bool IsMenuItem(const CMFCToolBarButton* button) {
    return IsMenuButton(button) && Is(button->m_pWndParent, impl__GetThisClass_CMFCPopupMenuBar__SAPEAUCRuntimeClass__XZ());
}

// The gradient is as wide as the screen, so all bars of a frame look alike.
void FillFrameGradient(Look& look, CDC* dc, const CRect& rect) {
    CRect wide = rect;
    wide.right = wide.left + Global().rectVirtual.Width() + 10;
    Across(dc, wide, look.m_clrBarGradientDark, look.m_clrBarGradientLight);
}

// The part of a toolbar near the light end keeps its colour.
void FillToolBar(Look& look, CDC* dc, const CRect& rect, bool horizontal) {
    const int flat = 25;
    const Palette& colors = look.Colors();
    if (horizontal) Rise(dc, rect, colors.toolBarDark, colors.toolBarLight, flat);
    else Across(dc, rect, colors.toolBarVertLight, colors.toolBarVertDark, flat);
}

bool IsHorizontal(const CMFCToolBar& bar) { return (bar.GetPaneStyle() & CBRS_ORIENT_HORZ) != 0; }

// The frame of a docked toolbar: the corners show the dock site.
void FillDockedToolBar(CMFCVisualManagerOffice2003* manager, CDC* dc, CMFCToolBar* bar, CDockSite* site, CRect rect) {
    Look& look = Of(manager);
    const Palette& colors = look.Colors();
    const HDC target = Handle(dc);
    CRect area, place;
    site->GetClientRect(area);
    ::GetWindowRect(bar->GetSafeHwnd(), place);
    ::MapWindowPoints(nullptr, site->GetSafeHwnd(), reinterpret_cast<POINT*>(&place), 2);
    POINT origin;
    ::SetWindowOrgEx(target, place.left, place.top, &origin);
    manager->OnFillBarBackground(dc, site, area, area, FALSE);
    ::SetWindowOrgEx(target, origin.x, origin.y, nullptr);

    if (IsHorizontal(*bar)) {
        FillToolBar(look, dc, CRect(rect.left + 1, rect.top, rect.right - 1, rect.bottom), true);
        Rise(dc, CRect(rect.left, rect.top + 1, rect.left + 1, rect.bottom), colors.toolBarDark, colors.toolBarLight);
        Rise(dc, CRect(rect.right - 1, rect.top, rect.right, rect.bottom), colors.toolBarDark, colors.toolBarLight);
        Line(dc, rect.left + 2, rect.bottom - 1, rect.right, rect.bottom - 1, look.m_penBottomLine);
    } else {
        FillToolBar(look, dc, CRect(rect.left + 1, rect.top, rect.right - 1, rect.bottom), false);
        Across(dc, CRect(rect.left, rect.top + 1, rect.left + 1, rect.bottom), colors.toolBarVertLight, colors.toolBarVertDark);
        Across(dc, CRect(rect.right - 1, rect.top, rect.right, rect.bottom), colors.toolBarVertLight, colors.toolBarVertDark);
        Line(dc, rect.right - 1, rect.top + 2, rect.right - 1, rect.bottom - 2, look.m_penBottomLine);
    }
}

// A dot of a gripper: a dark square with a light one behind it.
void Dot(CDC* dc, int x, int y, int size, COLORREF light, COLORREF dark) {
    const auto square = [&](int left, int top, COLORREF color) {
        const RECT area{left, top, left + size, top + size};
        ::SetBkColor(Handle(dc), color);
        ::ExtTextOutW(Handle(dc), 0, 0, ETO_OPAQUE, &area, nullptr, 0, nullptr);
    };
    square(x + 1, y + 1, light);
    square(x, y, dark);
}

} // namespace

namespace {

COLORREF HighlightedItem(Look& look) {
    const COLORREF color = look.Colors().highlightMenuItem;
    return color == CLR_INVALID ? look.m_clrHighlight : color;
}

// Text on a dark background is white.
COLORREF TextOn(COLORREF background) {
    const bool light = GetRValue(background) > 128 && GetGValue(background) > 128 && GetBValue(background) > 128;
    return light ? RGB(0, 0, 0) : RGB(255, 255, 255);
}

bool HasThemeColors(const Look& look) { return look.m_bIsStandardWinXPTheme && !Plain(); }

typedef S_Cmfctaskspanetaskgroup TaskGroup;
typedef S_Cmfctaskspanetask Task;
typedef S_MfcFeature20Impl TasksPane;

const TasksPane* PaneOf(const TaskGroup& group) {
    const auto* page = static_cast<const S_Cmfctaskspanepropertypage*>(group.m_pPage);
    return page ? static_cast<const TasksPane*>(page->m_pTaskPane) : nullptr;
}

// Office XP mixes its palette with the window colour, which this look takes from the theme.
void UpdateOfficeXPColors(CMFCVisualManagerOffice2003* manager) {
    GlobalData& global = Global();
    const COLORREF window = global.clrWindow;
    if (!Plain()) global.clrWindow = manager->GetWindowColor();
    manager->CMFCVisualManagerOfficeXP::OnUpdateSystemColors();
    global.clrWindow = window;
}

// The colours of the Windows XP themes, on the base of the selection colour.
void MixThemeColors(CMFCVisualManagerOffice2003* manager, COLORREF base) {
    enum { BorderColorHint = 3822, AccentColorHint = 3823, FillColorHint = 3821 };
    Look& look = Of(manager);
    Palette& colors = look.Colors();
    GlobalData& global = Global();
    const COLORREF navy = RGB(7, 57, 142);
    const COLORREF window = WindowColor(manager, COLOR_WINDOW), face = WindowColor(manager, COLOR_BTNFACE);
    const COLORREF frame = Hint(manager, BP_RADIOBUTTON, 0, BorderColorHint);
    const COLORREF accent = Hint(manager, BP_PUSHBUTTON, PBS_DEFAULTED, AccentColorHint);

    look.m_clrBarGradientLight = Tint(base, window, 1, 1, 1.03);
    colors.customizeDark = navy;
    if (look.m_WinXPTheme == CMFCBaseVisualManager::WinXpTheme_Blue) {
        look.m_clrBarGradientDark = Tint(base, WindowColor(manager, COLOR_3DLIGHT), 2, 1, .99);
        colors.toolBarDark = Tint(base, face, 2, 1, .93);
        colors.toolBarLight = look.m_clrBarGradientLight;
        colors.toolBarBottomLine = Scale(colors.toolBarDark, 50);
        colors.customizeLight = Tint(navy, base, 3, 1, 1.61);
        // The orange of Office
        colors.highlightMenuItem = RGB(252, 230, 186);
        colors.highlightLight = RGB(248, 230, 213);
        colors.highlightDark = RGB(250, 199, 97);
        colors.highlightDnLight = RGB(229, 125, 70);
        colors.highlightCheckedDark = RGB(255, 150, 84);
    } else {
        if (look.m_WinXPTheme == CMFCBaseVisualManager::WinXpTheme_Olive) {
            look.m_clrBarGradientDark = Tint(base, face, 1, 3, .87);
            colors.toolBarDark = Scale(base, 120);
            colors.toolBarLight = Tint(base, window, 2, 1);
            colors.toolBarBottomLine = Scale(colors.toolBarDark, 50);
            colors.customizeDark = Tint(frame, base, 1, 3, .63);
            colors.customizeLight = Tint(accent, base, 1, 3, 1.2);
        } else {
            look.m_clrBarGradientDark = Scale(base, 120);
            colors.toolBarDark = Tint(base, face, 2, 1, .75);
            colors.toolBarLight = Tint(base, WindowColor(manager, COLOR_BTNHILIGHT), 1, 1, .98);
            colors.toolBarBottomLine = Scale(colors.toolBarDark, 80);
            colors.customizeLight = Tint(navy, base, 3, 1);
        }
        const COLORREF hot = Hint(manager, BP_PUSHBUTTON, 0, AccentColorHint), pressed = Hint(manager, BP_RADIOBUTTON, 0, AccentColorHint);
        COLORREF fill = RGB(0, 0, 0);
        if (const HANDLE theme = manager->Theme(CMFCBaseVisualManager::Window)) ::GetThemeColor(theme, WP_CLOSEBUTTON, 0, FillColorHint, &fill);
        colors.highlightMenuItem = Tint(hot, pressed, 1, 1, 1.3);
        colors.highlightLight = Tint(hot, fill, 2, 1, 1.55);
        colors.highlightDark = Tint(hot, pressed, 2, 1, 1.03);
        colors.highlightDnLight = Tint(hot, fill, 1, 2, 1.03);
        colors.highlightCheckedDark = Scale(colors.highlightDnLight, 120);
    }
    colors.highlightDnDark = colors.highlightCheckedLight = colors.highlightDark;
    colors.captionBarDark = colors.customizeDark;
    colors.captionBarLight = colors.customizeLight;

    global.clrBarDkShadow = colors.customizeDark;
    if (look.m_WinXPTheme != CMFCBaseVisualManager::WinXpTheme_Silver) global.clrBarShadow = Tint(accent, base, 1, 3, 1.4);
    look.m_clrMenuBorder = Scale(base, 80);
    look.m_clrMenuLight = impl__PixelAlpha_CDrawingManager__SAKKNNN_Z(global.clrWindow, .96, .96, .96);
    Renew(look.m_brMenuLight, look.m_clrMenuLight);
    Renew(look.m_brFloatToolBarBorder, Tint(frame, base, 1, 4, .84));
}

void MixSystemColors(CMFCVisualManagerOffice2003* manager, COLORREF base) {
    Look& look = Of(manager);
    Palette& colors = look.Colors();
    const GlobalData& global = Global();
    look.m_clrBarGradientDark = Tint(base, WindowColor(manager, COLOR_3DLIGHT), 2, 1, .99);
    look.m_clrBarGradientLight = Tint(base, WindowColor(manager, COLOR_WINDOW), 1, 4);
    colors.toolBarDark = Tint(base, WindowColor(manager, COLOR_BTNFACE), 2, 1, .93);
    colors.toolBarLight = look.m_clrBarGradientLight;
    colors.toolBarBottomLine = Scale(colors.toolBarDark, 75);
    colors.customizeDark = colors.gripper = colors.captionBarLight = global.clrBarShadow;
    colors.customizeLight = Tint(global.clrBarShadow, global.clrBarFace);
    colors.captionBarDark = global.clrBarDkShadow;
    colors.cornerTop = global.clrBarLight;
    colors.cornerBottom = colors.toolBarDark;
    Renew(look.m_penSeparator, global.clrBarShadow);

    colors.highlightMenuItem = CLR_INVALID;
    colors.highlightLight = look.m_clrHighlight;
    colors.highlightDark = colors.highlightDnDark = colors.highlightCheckedLight = look.m_clrHighlightDn;
    colors.highlightDnLight = Scale(colors.highlightLight, 120);
    colors.highlightCheckedDark = Scale(colors.highlightDnLight, 120);
}

HWND MainWindow() {
    CWnd* window = ::AfxGetMainWnd();
    return window ? window->GetSafeHwnd() : nullptr;
}

// The settings change the palette of the current look.
void RefreshCurrent() {
    auto* manager = CMFCVisualManager::GetInstance();
    if (manager && manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerOffice2003))) manager->OnUpdateSystemColors();
}

} // namespace

namespace {

// Tabs in the style of OneNote have a slanted left side and a light upper half.
// Each covers the end of the one before it.
void DrawOneNoteTab(CMFCVisualManagerOffice2003* manager, CDC* dc, CRect rect, int index, bool active, const CMFCBaseTabCtrl* tabs) {
    const HDC target = Handle(dc);
    const Palette& colors = Colors(manager);
    const bool top = tabs->GetLocation() == CMFCBaseTabCtrl::LOCATION_TOP;
    RECT clip{}, client{};
    ::GetClipBox(target, &clip);
    ::GetClientRect(tabs->GetSafeHwnd(), &client);
    CRect area(0, 0, 0, 0);
    tabs->GetTabsRect(area);

    if (!top) rect.OffsetRect(0, -1);
    CRect face = rect;
    if (!top) ++face.top;
    const int height = rect.Height();
    // From the page to the outer edge.
    const int inner = top ? rect.bottom : rect.top, outer = top ? rect.top : rect.bottom, bevel = top ? outer + 2 : outer - 2;
    const POINT outline[] = {{rect.left, inner}, {rect.left + height, outer}, {rect.right - 2, outer}, {rect.right, bevel}, {rect.right, inner}};

    struct Members : CMFCBaseTabCtrl { using CMFCBaseTabCtrl::m_iHighlighted; };
    const COLORREF own = tabs->GetTabBkColor(index), color = own == CLR_INVALID ? Global().clrWindow : own;
    const auto lighter = [](COLORREF base) { return impl__PixelAlpha_CDrawingManager__SAKKNNN_Z(base, 1.22, 1.22, 1.22); };
    COLORREF dark = color, light = lighter(color);
    const bool hot = index == static_cast<const Members*>(tabs)->m_iHighlighted;
    if (hot && colors.highlightMenuItem != CLR_INVALID) {
        dark = colors.highlightMenuItem;
        light = lighter(dark);
    } else if (hot || (own == CLR_INVALID && !active)) {
        dark = colors.toolBarDark;
        light = colors.toolBarLight;
    }

    const auto excludeLeft = [&] { ::ExcludeClipRect(target, client.left, client.top, area.left - 1, client.bottom); };
    const HRGN region = ::CreatePolygonRgn(outline, _countof(outline), ALTERNATE);
    ::SelectClipRgn(target, region);
    ::DeleteObject(region);
    excludeLeft();
    const int middle = face.CenterPoint().y;
    Fill(dc, CRect(face.left, face.top, face.right, middle - 1), light);
    Rise(dc, CRect(face.left, middle - 1, face.right, middle + 2), dark, light);
    Fill(dc, CRect(face.left, middle + 2, face.right, face.bottom), dark);
    ::SelectClipRgn(target, nullptr);

    excludeLeft();
    if (index > 0 && !active && index != tabs->GetFirstVisibleTabNum()) {
        if (top) ::ExcludeClipRect(target, area.left, area.top, rect.left + height - 10, area.bottom + 1);
        else ::ExcludeClipRect(target, area.left, area.top - 2, rect.left + height - 11, area.bottom);
    }
    {
        const SolidPen pen(Global().clrBarDkShadow);
        const HGDIOBJ old = ::SelectObject(target, pen);
        ::Polyline(target, outline, _countof(outline));
        ::SelectObject(target, old);
    }
    ::ExcludeClipRect(target, rect.right, area.top, area.right, area.bottom);
    if (top) {
        const SolidPen pen(Global().clrBarHilite);
        Line(dc, rect.left + 1, rect.bottom, rect.left + height, rect.top + 1, pen);
        Line(dc, rect.left + height, rect.top + 1, rect.right - 1, rect.top + 1, pen);
    }
    if (active) {
        // The tab and the page have no line between them.
        if (top) Fill(dc, CRect(rect.left + 2, rect.bottom, rect.right + 1, rect.bottom + 1), color);
        else Fill(dc, CRect(rect.left + 1, rect.top, rect.right, rect.top + 1), color);
    }

    const HRGN visible = ::CreateRectRgnIndirect(&clip);
    ::SelectClipRgn(target, visible);
    ::DeleteObject(visible);
    CRect content = rect;
    content.left += height;
    content.right -= 4;
    if (!top) content.OffsetRect(4, 0);
    const COLORREF text = active ? CLR_INVALID : tabs->GetTabTextColor(index);
    const COLORREF old = text == CLR_INVALID ? CLR_INVALID : ::SetTextColor(target, text);
    manager->OnDrawTabContent(dc, content, index, active, tabs, CLR_INVALID);
    if (old != CLR_INVALID) ::SetTextColor(target, old);
    ::SelectClipRgn(target, nullptr);
}

const DWORD HideRibbonElements = 0x0001;  // AFX_RIBBONBAR_HIDE_ELEMENTS

// Tabs of the ribbon have bevelled upper corners and open to the category below them.
struct RibbonTabShape {
    explicit RibbonTabShape(const CRect& rect)
        : bounds(rect), points{{rect.left, rect.bottom}, {rect.left + 1, rect.bottom - 1}, {rect.left + 1, rect.top + 2}, {rect.left + 3, rect.top},
                               {rect.right - 3, rect.top}, {rect.right - 1, rect.top + 2}, {rect.right - 1, rect.bottom - 1}, {rect.right, rect.bottom}} {}
    void FillWith(CDC* dc, COLORREF bottom, COLORREF top) const {
        const HRGN region = ::CreatePolygonRgn(points, _countof(points), ALTERNATE);
        ::SelectClipRgn(Handle(dc), region);
        ::DeleteObject(region);
        Rise(dc, bounds, bottom, top);
        ::SelectClipRgn(Handle(dc), nullptr);
    }
    void Outline(CDC* dc, COLORREF color) const {
        const SolidPen pen(color);
        const HGDIOBJ old = ::SelectObject(Handle(dc), pen);
        ::Polyline(Handle(dc), points, _countof(points));
        ::SelectObject(Handle(dc), old);
    }
    // Moves every corner one pixel to the middle.
    void Shrink() {
        const CPoint center = bounds.CenterPoint();
        for (POINT& point : points) {
            point.x += point.x < center.x ? 1 : -1;
            point.y += point.y < center.y ? 1 : -1;
        }
    }
    CRect bounds;
    POINT points[8];
};

} // namespace

// Symbol: ?OnDrawRibbonSliderChannel@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@PEAVCMFCRibbonSlider@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonSliderChannel_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCRibbonSlider* pSlider, CRect rect)
{
    const HANDLE theme = pThis->Theme(CMFCBaseVisualManager::Track);
    if (!theme || Plain()) {
        pThis->CMFCVisualManagerOfficeXP::OnDrawRibbonSliderChannel(pDC, pSlider, rect);
        return;
    }
    rect.InflateRect(0, 1);
    ::DrawThemeBackground(theme, Handle(pDC), TKP_TRACK, TRS_NORMAL, rect, nullptr);
}

// Symbol: ?OnDrawRibbonSliderThumb@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@PEAVCMFCRibbonSlider@@VCRect@@HHH@Z
extern "C" void MS_ABI impl__OnDrawRibbonSliderThumb_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCRibbonSlider* pSlider, CRect rect,
    int bIsHighlighted, int bIsPressed, int bIsDisabled)
{
    const HANDLE theme = pThis->Theme(CMFCBaseVisualManager::Track);
    if (!theme || Plain()) {
        pThis->CMFCVisualManagerOfficeXP::OnDrawRibbonSliderThumb(pDC, pSlider, rect, bIsHighlighted, bIsPressed, bIsDisabled);
        return;
    }
    const int state = bIsPressed ? TUBS_PRESSED : bIsHighlighted ? TUBS_HOT : TUBS_NORMAL;
    ::DrawThemeBackground(theme, Handle(pDC), TKP_THUMBBOTTOM, state, rect, nullptr);
}

// Symbol: ?OnDrawRibbonSliderZoomButton@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@PEAVCMFCRibbonSlider@@VCRect@@HHHH@Z
extern "C" void MS_ABI impl__OnDrawRibbonSliderZoomButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCRibbonSlider* pSlider, CRect rect,
    int bIsZoomOut, int bIsHighlighted, int bIsPressed, int bIsDisabled)
{
    if (Plain()) {
        pThis->CMFCVisualManagerOfficeXP::OnDrawRibbonSliderZoomButton(pDC, pSlider, rect, bIsZoomOut, bIsHighlighted, bIsPressed, bIsDisabled);
        return;
    }
    const Palette& colors = Colors(pThis);
    const COLORREF line = bIsHighlighted || bIsPressed ? Global().clrBarDkShadow : Global().clrBtnDkShadow;
    const COLORREF fill = bIsPressed ? colors.highlightDnLight : bIsHighlighted ? colors.highlightDnDark : CLR_INVALID;
    const CPoint center = rect.CenterPoint();
    if (pDC) DrawingManager(pDC).Ellipse(CRect(center.x - 7, center.y - 7, center.x + 8, center.y + 8), fill, line);
    const SolidPen pen(line);
    Line(pDC, center.x - 3, center.y, center.x + 4, center.y, pen);
    if (!bIsZoomOut) Line(pDC, center.x, center.y - 3, center.x, center.y + 4, pen);
}

// Symbol: ?OnDrawRibbonStatusBarPane@CMFCVisualManagerOffice2003@@UEAAKPEAVCDC@@PEAVCMFCRibbonStatusBar@@PEAVCMFCRibbonStatusBarPane@@@Z
extern "C" unsigned long MS_ABI impl__OnDrawRibbonStatusBarPane_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCRibbonStatusBar* pBar, CMFCRibbonStatusBarPane* pPane)
{
    if (Plain() || !pPane) return pThis->CMFCVisualManagerOfficeXP::OnDrawRibbonStatusBarPane(pDC, pBar, pPane);
    const auto& state = openmfc::ribbon_side::State(pPane);
    if (state.bIsHighlighted) {
        Look& look = Of(pThis);
        CRect rect = state.rect;
        rect.DeflateRect(1, 1);
        pThis->OnFillHighlightedArea(pDC, rect, state.bIsPressed ? &look.m_brHighlightDn : &look.m_brHighlight, nullptr);
        Frame(pDC, rect, look.m_clrMenuItemBorder);
    }
    return CLR_INVALID;
}

// Symbol: ?OnDrawScrollButtons@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@AEBVCRect@@HHH@Z
extern "C" void MS_ABI impl__OnDrawScrollButtons_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEBVCRect__HHH_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, const CRect& rect,
    int nBorderSize, int iImage, int bHilited)
{
    Look& look = Of(pThis);
    CRect area = rect;
    area.top -= nBorderSize;
    Fill(pDC, area, Global().brBarFace);
    if (bHilited) {
        Fill(pDC, rect, Plain() ? Global().clrWindow : HighlightedItem(look));
        Frame(pDC, rect, look.m_clrMenuItemBorder);
    } else {
        Frame(pDC, rect, Global().clrBarShadow);
    }
    DrawImage(pDC, iImage, rect);
}

// Symbol: ?OnDrawSeparator@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@PEAVCBasePane@@VCRect@@H@Z
extern "C" void MS_ABI impl__OnDrawSeparator_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CBasePane* pBar, CRect rect, int bHorz)
{
    const HANDLE theme = pThis->Theme(CMFCBaseVisualManager::Status);
    if (theme && Is(pBar, impl__GetThisClass_CMFCRibbonStatusBar__SAPEAUCRuntimeClass__XZ())) {
        rect.InflateRect(1, 5);
        ::DrawThemeBackground(theme, Handle(pDC), SP_PANE, 0, rect, nullptr);
        return;
    }
    if (Plain() || !IsToolBar(pBar) || IsPopupMenuBar(pBar) || IsColorBar(pBar) || pBar->m_bIsDlgControl) {
        pThis->CMFCVisualManagerOfficeXP::OnDrawSeparator(pDC, pBar, rect, bHorz);
        return;
    }
    // A dark line with a light one beside it.
    const Look& look = Of(pThis);
    const CPoint center = rect.CenterPoint();
    if (bHorz) {
        Line(pDC, center.x - 1, rect.top + 3, center.x - 1, rect.bottom - 4, look.m_penSeparator);
        Line(pDC, center.x, rect.top + 4, center.x, rect.bottom - 3, look.m_penSeparatorLight);
    } else {
        Line(pDC, rect.left + 3, center.y - 1, rect.right - 4, center.y - 1, look.m_penSeparator);
        Line(pDC, rect.left + 4, center.y, rect.right - 3, center.y, look.m_penSeparatorLight);
    }
}

// Symbol: ?OnDrawShowAllMenuItems@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@W4AFX_BUTTON_STATE@CMFCVisualManager@@@Z
extern "C" void MS_ABI impl__OnDrawShowAllMenuItems_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect, CMFCVisualManager::AFX_BUTTON_STATE state)
{
    if (Plain()) {
        pThis->CMFCVisualManager::OnDrawShowAllMenuItems(pDC, rect, state);
        return;
    }
    // A ball with the light at the upper left.
    const int size = 16;
    const CPoint center = rect.CenterPoint();
    const CRect ball(CPoint(center.x - size / 2 + 1, center.y - size / 2 + 1), CSize(size, size));
    if (pDC) DrawingManager(pDC).Ring(ball, Colors(pThis).toolBarDark, Of(pThis).m_clrMenuLight, CLR_INVALID, 45, size / 2);
    DrawImage(pDC, ArrowShowAll, ball);
}

// Symbol: ?OnDrawStatusBarPaneBorder@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@PEAVCMFCStatusBar@@VCRect@@II@Z
extern "C" void MS_ABI impl__OnDrawStatusBarPaneBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCStatusBar* pBar, CRect rectPane,
    unsigned int uiID, unsigned int nStyle)
{
    const HANDLE theme = pThis->Theme(CMFCBaseVisualManager::Status);
    if (!theme || !impl__m_bStatusBarOfficeXPLook_CMFCVisualManagerOffice2003__1HA)
        pThis->CMFCVisualManagerOfficeXP::OnDrawStatusBarPaneBorder(pDC, pBar, rectPane, uiID, nStyle);
    const UINT noBorders = 0x0100;  // SBPS_NOBORDERS
    if (theme && !(nStyle & noBorders)) ::DrawThemeBackground(theme, Handle(pDC), SP_PANE, 0, rectPane, nullptr);
}

// Symbol: ?OnDrawStatusBarSizeBox@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@PEAVCMFCStatusBar@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawStatusBarSizeBox_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCStatusBar* pBar, CRect rectSizeBox)
{
    if (const HANDLE theme = pThis->Theme(CMFCBaseVisualManager::Scroll))
        ::DrawThemeBackground(theme, Handle(pDC), SBP_SIZEBOX, SZB_RIGHTALIGN, rectSizeBox, nullptr);
    else
        pThis->CMFCVisualManagerOfficeXP::OnDrawStatusBarSizeBox(pDC, pBar, rectSizeBox);
}

// Symbol: ?OnDrawTab@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@HHPEBVCMFCBaseTabCtrl@@@Z
extern "C" void MS_ABI impl__OnDrawTab_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rectTab, int iTab, int bIsActive,
    const CMFCBaseTabCtrl* pTabWnd)
{
    if (!Plain() && pTabWnd && pTabWnd->IsOneNoteStyle()) DrawOneNoteTab(pThis, pDC, rectTab, iTab, bIsActive != FALSE, pTabWnd);
    else openmfc::detail::visual::DrawTab(openmfc::detail::visual::TabStyle::OfficeXP, pDC, rectTab, iTab, bIsActive, pTabWnd);
}

// Symbol: ?OnDrawTabsButtonBorder@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@AEAVCRect@@PEAVCMFCButton@@IPEAVCMFCBaseTabCtrl@@@Z
extern "C" void MS_ABI impl__OnDrawTabsButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect& rect, CMFCButton* pButton,
    unsigned int uiState, CMFCBaseTabCtrl* pWndTab)
{
    if (pButton && (pButton->m_bPushed || pButton->m_bHighlighted)) Frame(pDC, rect, Of(pThis).m_clrMenuItemBorder);
}

// Symbol: ?OnDrawTask@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@PEAVCMFCTasksPaneTask@@PEAVCImageList@@HH@Z
extern "C" void MS_ABI impl__OnDrawTask_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCTasksPaneTask* pTask, CImageList* pIcons,
    int bIsHighlighted, int bIsSelected)
{
    if (!pTask) return;
    const auto& task = *reinterpret_cast<const Task*>(pTask);
    if (task.m_bIsSeparator) {
        const CRect bounds = task.m_rect;
        const int y = bounds.CenterPoint().y;
        Line(pDC, bounds.left, y, bounds.right, y, Of(pThis).m_penSeparator);
        return;
    }
    if (!pIcons) AfxThrowInvalidArgException();
    if (!bIsHighlighted || !task.m_bEnabled || task.m_uiCommandID == 0 || task.m_clrTextHot != CLR_INVALID) {
        pThis->CMFCVisualManagerOfficeXP::OnDrawTask(pDC, pTask, pIcons, bIsHighlighted, bIsSelected);
        return;
    }
    // A link under the mouse has the selection colour here.
    Task link = task;
    link.m_clrTextHot = Global().clrHilite;
    pThis->CMFCVisualManagerOfficeXP::OnDrawTask(pDC, reinterpret_cast<CMFCTasksPaneTask*>(&link), pIcons, bIsHighlighted, bIsSelected);
}

// Symbol: ?OnDrawTasksGroupAreaBorder@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawTasksGroupAreaBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HH_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect, int bSpecial, int bNoTitle)
{
    const HDC target = Handle(pDC);
    const HGDIOBJ old = ::SelectObject(target, Of(pThis).m_penTaskPaneGroupBorder.GetSafeHandle());
    ::MoveToEx(target, rect.left, rect.top, nullptr);
    ::LineTo(target, rect.right - 1, rect.top);
    ::LineTo(target, rect.right - 1, rect.bottom - 1);
    ::LineTo(target, rect.left, rect.bottom - 1);
    ::LineTo(target, rect.left, rect.top);
    ::SelectObject(target, old);
}

// Symbol: ?OnDrawTasksGroupCaption@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@PEAVCMFCTasksPaneTaskGroup@@HHH@Z
extern "C" void MS_ABI impl__OnDrawTasksGroupCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCTasksPaneTaskGroup* pGroup,
    int bIsHighlighted, int bIsSelected, int bCanCollapse)
{
    if (!pGroup) return;
    const auto& group = *reinterpret_cast<const TaskGroup*>(pGroup);
    if (Plain()) {
        pThis->CMFCVisualManagerOfficeXP::OnDrawTasksGroupCaption(pDC, pGroup, bIsHighlighted, bIsSelected, bCanCollapse);
        return;
    }
    Look& look = Of(pThis);
    const Palette& colors = look.Colors();
    const CRect bounds = group.m_rect;
    const HDC target = Handle(pDC);

    // The upper left corner is round.
    const int left = bounds.left, top = bounds.top;
    const POINT outline[] = {{left + 4, top}, {bounds.right, top}, {bounds.right, bounds.bottom}, {left, bounds.bottom}, {left, top + 4},
                             {left + 1, top + 4}, {left + 1, top + 2}, {left + 2, top + 2}, {left + 2, top + 1}, {left + 4, top + 1}};
    const HRGN region = ::CreatePolygonRgn(outline, _countof(outline), WINDING);
    ::SelectClipRgn(target, region);
    ::DeleteObject(region);
    if (group.m_bIsSpecial) Across(pDC, bounds, colors.groupCaptionSpecDark, colors.groupCaptionSpecLight);
    else Across(pDC, bounds, colors.groupCaptionLight, colors.groupCaptionDark);
    ::SelectClipRgn(target, nullptr);

    const CString& name = reinterpret_cast<const CString&>(group.m_strName);
    if (name.IsEmpty()) return;
    // Offsets of a tasks pane are -1 until the program sets them.
    const TasksPane* pane = PaneOf(group);
    const int across = pane && pane->m_nGroupCaptionHorzOffset != -1 ? pane->m_nGroupCaptionHorzOffset : look.m_nGroupCaptionHorzOffset;
    const int down = pane && pane->m_nGroupCaptionVertOffset != -1 ? pane->m_nGroupCaptionVertOffset : look.m_nGroupCaptionVertOffset;
    CRect text = bounds;
    if (group.m_hIcon && group.m_sizeIcon.cx < bounds.Width() - bounds.Height()) {
        const int offset = 5;
        pThis->OnDrawTasksGroupIcon(pDC, pGroup, offset, bIsHighlighted, bIsSelected, bCanCollapse);
        text.left += group.m_sizeIcon.cx + offset;
    } else {
        text.left += across;
    }
    text.top += down;
    text.right = (std::max)(static_cast<int>(text.left), static_cast<int>(bounds.right) - (bCanCollapse ? bounds.Height() : across));

    COLORREF color = bCanCollapse && bIsHighlighted ? group.m_clrTextHot : group.m_clrText;
    if (color == CLR_INVALID) color = group.m_bIsSpecial ? colors.groupBorder : Global().clrHilite;
    const HGDIOBJ oldFont = ::SelectObject(target, Global().fontBold.GetSafeHandle());
    const COLORREF oldColor = ::SetTextColor(target, color);
    const int oldMode = ::SetBkMode(target, TRANSPARENT);
    ::DrawTextW(target, name.GetString(), name.GetLength(), text, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    ::SetBkMode(target, oldMode);
    ::SetTextColor(target, oldColor);
    ::SelectObject(target, oldFont);

    // The arrow is in a square at the right end.
    const CSize size = ImageSize();
    const int height = bounds.Height();
    if (!bCanCollapse || height <= size.cy) return;
    const CPoint corner((std::max)(static_cast<int>(bounds.left), static_cast<int>(bounds.right) - height + (height - size.cx - 1) / 2),
                        bounds.top + (height - size.cy - 1) / 2);
    const CRect button(corner, size);
    if (bIsHighlighted) Frame(pDC, button, Global().clrWindow, Global().clrBarShadow);
    DrawImage(pDC, group.m_bIsCollapsed ? ArrowDown : ArrowUp, button);
}

// Symbol: ?OnDrawTearOffCaption@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@H@Z
extern "C" void MS_ABI impl__OnDrawTearOffCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__H_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rectCaption, int bIsActive)
{
    if (Plain()) {
        pThis->CMFCVisualManagerOfficeXP::OnDrawTearOffCaption(pDC, rectCaption, bIsActive);
        return;
    }
    Look& look = Of(pThis);
    Fill(pDC, rectCaption, look.m_brMenuLight);
    rectCaption.DeflateRect(1, 1);
    if (bIsActive) pThis->OnFillHighlightedArea(pDC, rectCaption, &look.m_brHighlight, nullptr);
    else Fill(pDC, rectCaption, look.m_brTearOffCaption);
    pThis->OnDrawBarGripper(pDC, rectCaption, FALSE, nullptr);
    if (bIsActive) Frame(pDC, rectCaption, look.m_clrMenuBorder);
}

// Symbol: ?OnErasePopupWindowButton@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@PEAVCMFCDesktopAlertWndButton@@@Z
extern "C" void MS_ABI impl__OnErasePopupWindowButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect, CMFCDesktopAlertWndButton* pButton)
{
    if (Plain() || !pButton || (!pButton->m_bPushed && !pButton->m_bHighlighted)) {
        pThis->CMFCVisualManagerOfficeXP::OnErasePopupWindowButton(pDC, rect, pButton);
        return;
    }
    Look& look = Of(pThis);
    Fill(pDC, rect, pButton->m_bPushed && pButton->m_bHighlighted ? look.Colors().highlightDnLight : HighlightedItem(look));
}

// Symbol: ?OnEraseTabsArea@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@PEBVCMFCBaseTabCtrl@@@Z
extern "C" void MS_ABI impl__OnEraseTabsArea_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rectArea, const CMFCBaseTabCtrl* pTabWnd)
{
    if (Plain()) pThis->CMFCVisualManagerOfficeXP::OnEraseTabsArea(pDC, rectArea, pTabWnd);
    else openmfc::detail::visual::EraseTabs(openmfc::detail::visual::TabStyle::OfficeXP, pDC, rectArea, pTabWnd);
}

// Symbol: ?OnEraseTabsButton@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@PEAVCMFCButton@@PEAVCMFCBaseTabCtrl@@@Z
extern "C" void MS_ABI impl__OnEraseTabsButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect, CMFCButton* pButton, CMFCBaseTabCtrl* pWndTab)
{
    using namespace openmfc::detail::visual;
    if (Plain() || !pWndTab || pWndTab->IsFlatTab()) {
        pThis->CMFCVisualManagerOfficeXP::OnEraseTabsButton(pDC, rect, pButton, pWndTab);
        return;
    }
    const Palette& colors = Colors(pThis);
    if (pButton && pButton->m_bHighlighted && !OnDialog(pWndTab) && (pWndTab->IsOneNoteStyle() || pWndTab->IsVS2005Style())) {
        const bool pressed = pButton->m_bPushed != FALSE;
        Rise(pDC, rect, pressed ? colors.highlightDnDark : colors.highlightDark, pressed ? colors.highlightDnLight : colors.highlightLight);
        return;
    }
    EraseTabs(TabStyle::OfficeXP, pDC, rect, pWndTab, pButton);
}

// Symbol: ?OnEraseTabsFrame@CMFCVisualManagerOffice2003@@UEAAHPEAVCDC@@VCRect@@PEBVCMFCBaseTabCtrl@@@Z
extern "C" int MS_ABI impl__OnEraseTabsFrame_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect, const CMFCBaseTabCtrl* pTabWnd)
{
    if (Plain()) return pThis->CMFCVisualManager::OnEraseTabsFrame(pDC, rect, pTabWnd);
    return openmfc::detail::visual::EraseTabFrame(pDC, rect, pTabWnd);
}

// Symbol: ?OnFillAutoHideButtonBackground@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@PEAVCMFCAutoHideButton@@@Z
extern "C" void MS_ABI impl__OnFillAutoHideButtonBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect, void* pButton /* CMFCAutoHideButton* -- not declared in headers */)
{
    if (Plain()) {
        pThis->CMFCVisualManagerOfficeXP::OnFillAutoHideButtonBackground(pDC, rect, static_cast<CMFCAutoHideButton*>(pButton));
        return;
    }
    Look& look = Of(pThis);
    const auto* button = static_cast<const CMFCAutoHideButton*>(pButton);
    if (button && button->IsHorizontal()) Rise(pDC, rect, look.m_clrBarGradientLight, look.m_clrBarGradientDark);
    else Across(pDC, rect, look.m_clrBarGradientLight, look.m_clrBarGradientDark);
}

// Symbol: ?OnFillBarBackground@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@PEAVCBasePane@@VCRect@@2H@Z
extern "C" void MS_ABI impl__OnFillBarBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CBasePane* pBar, CRect rectClient, CRect rectClip, int bNCArea)
{
    if (!pDC || !pBar) AfxThrowInvalidArgException();
    Look& look = Of(pThis);
    if (Is(pBar, impl__GetThisClass_CMFCReBar__SAPEAUCRuntimeClass__XZ())) {
        pThis->FillReBarPane(pDC, pBar, rectClient);
        return;
    }
    const bool plainBar = pBar->m_bIsDlgControl || IsColorBar(pBar) || Is(pBar, impl__GetThisClass_CMFCRibbonPanelMenuBar__SAPEAUCRuntimeClass__XZ());
    if (Plain() || plainBar) {
        pThis->CMFCVisualManagerOfficeXP::OnFillBarBackground(pDC, pBar, rectClient, rectClip, bNCArea);
        return;
    }
    if (IsStatusBar(pBar)) {
        if (const HANDLE theme = pThis->Theme(CMFCBaseVisualManager::Status)) {
            ::DrawThemeBackground(theme, Handle(pDC), 0, 0, rectClient, nullptr);
            return;
        }
    }
    if (Is(pBar, impl__GetThisClass_CMFCCaptionBar__SAPEAUCRuntimeClass__XZ())) {
        Rise(pDC, rectClient, look.Colors().captionBarDark, look.Colors().captionBarLight);
        return;
    }
    if (IsPopupMenuBar(pBar)) {
        auto* menu = static_cast<CMFCPopupMenuBar*>(pBar);
        Fill(pDC, rectClip.IsRectEmpty() ? rectClient : rectClip, look.m_brMenuLight);
        if (!menu->m_bDisableSideBarInXPMode) {
            CRect side = rectClient;
            side.right = side.left + impl__GetGutterWidth_CMFCPopupMenuBar__QEAAHXZ(menu);
            side.DeflateRect(0, 1);
            Across(pDC, side, look.Colors().toolBarLight, look.Colors().toolBarDark);
        }
        return;
    }
    if (!IsToolBar(pBar) || IsMenuBar(pBar)) {
        FillFrameGradient(look, pDC, rectClient);
        return;
    }
    auto* toolbar = static_cast<CMFCToolBar*>(pBar);
    if (CDockSite* site = toolbar->IsDocked() ? toolbar->GetParentDockSite() : nullptr) {
        if (bNCArea) {
            FillDockedToolBar(pThis, pDC, toolbar, site, rectClient);
            return;
        }
        // The gradient continues that of the frame.
        rectClient.InflateRect(1, 1);
    }
    FillToolBar(look, pDC, rectClient, IsHorizontal(*toolbar));
}

// Symbol: ?OnFillButtonInterior@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@PEAVCMFCToolBarButton@@VCRect@@W4AFX_BUTTON_STATE@CMFCVisualManager@@@Z
extern "C" void MS_ABI impl__OnFillButtonInterior_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCToolBarButton* pButton, CRect rect, CMFCVisualManager::AFX_BUTTON_STATE state)
{
    if (!Plain() && Is(pButton, impl__GetThisClass_CMFCCustomizeButton__SAPEAUCRuntimeClass__XZ())) return;
    pThis->CMFCVisualManagerOfficeXP::OnFillButtonInterior(pDC, pButton, rect, state);
}

// Symbol: ?OnFillCommandsListBackground@CMFCVisualManagerOffice2003@@UEAAKPEAVCDC@@VCRect@@H@Z
extern "C" unsigned long MS_ABI impl__OnFillCommandsListBackground_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__VCRect__H_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect, int bIsSelected)
{
    if (Plain()) return pThis->CMFCVisualManagerOfficeXP::OnFillCommandsListBackground(pDC, rect, bIsSelected);
    Look& look = Of(pThis);
    if (bIsSelected) {
        rect.left = 0;
        Fill(pDC, rect, HighlightedItem(look));
        Frame(pDC, rect, look.m_clrMenuItemBorder);
        return TextOn(HighlightedItem(look));
    }
    Fill(pDC, rect, look.m_brMenuLight);
    rect.right = rect.left + MenuImageSize().cx + 5;
    Across(pDC, rect, look.Colors().toolBarLight, look.Colors().toolBarDark);
    return Global().clrBarText;
}

// Symbol: ?OnFillHeaderCtrlBackground@CMFCVisualManagerOffice2003@@UEAAXPEAVCMFCHeaderCtrl@@PEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillHeaderCtrlBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z(
    CMFCVisualManagerOffice2003* pThis, CMFCHeaderCtrl* pHeaderCtrl, CDC* pDC, CRect rect)
{ pThis->CMFCVisualManager::OnFillHeaderCtrlBackground(pHeaderCtrl, pDC, rect); }

// Symbol: ?OnFillHighlightedArea@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@PEAVCBrush@@PEAVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__OnFillHighlightedArea_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect, CBrush* pBrush, CMFCToolBarButton* pButton)
{
    if (Plain()) {
        pThis->CMFCVisualManagerOfficeXP::OnFillHighlightedArea(pDC, rect, pBrush, pButton);
        return;
    }
    Look& look = Of(pThis);
    const Palette& colors = look.Colors();
    const bool item = IsMenuItem(pButton);
    if (item && pBrush == &look.m_brHighlight && colors.highlightMenuItem != CLR_INVALID) {
        Fill(pDC, rect, colors.highlightMenuItem);
        return;
    }
    if (look.m_bIsStandardWinXPTheme) {
        if (pBrush == &look.m_brHighlight) {
            if (item) Fill(pDC, rect, colors.highlightDark);
            else Rise(pDC, rect, colors.highlightDark, colors.highlightLight);
            return;
        }
        if (pBrush == &look.m_brHighlightDn) {
            if (item) Fill(pDC, rect, colors.highlightDnLight);
            else Rise(pDC, rect, colors.highlightDnDark, colors.highlightDnLight);
            return;
        }
        if (pBrush == &look.m_brHighlightChecked) {
            if (item) Fill(pDC, rect, colors.highlightCheckedLight);
            else Rise(pDC, rect, colors.highlightCheckedDark, colors.highlightCheckedLight);
            return;
        }
    }
    if (IsMenuButton(pButton) && !item && pButton->IsDroppedDown()) {
        // The button looks like the start of its menu.
        const COLORREF dark = Scale(colors.toolBarDark, look.m_bIsStandardWinXPTheme ? 101 : 120);
        Rise(pDC, rect, dark, Scale(colors.toolBarLight, 110));
        return;
    }
    pThis->CMFCVisualManagerOfficeXP::OnFillHighlightedArea(pDC, rect, pBrush, pButton);
}

// Symbol: ?OnFillOutlookBarCaption@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@AEAK@Z
extern "C" void MS_ABI impl__OnFillOutlookBarCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__AEAK_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rectCaption, unsigned long& clrText)
{
    if (Plain()) {
        pThis->CMFCVisualManagerOfficeXP::OnFillOutlookBarCaption(pDC, rectCaption, clrText);
        return;
    }
    Rise(pDC, rectCaption, Colors(pThis).captionBarDark, Colors(pThis).captionBarLight);
    clrText = Global().clrBarHilite;
}

// Symbol: ?OnFillOutlookPageButton@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@AEBVCRect@@HHAEAK@Z
extern "C" void MS_ABI impl__OnFillOutlookPageButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, const CRect& rect, int bIsHighlighted, int bIsPressed, unsigned long& clrText)
{
    if (Plain()) {
        pThis->CMFCVisualManagerOfficeXP::OnFillOutlookPageButton(pDC, rect, bIsHighlighted, bIsPressed, clrText);
        return;
    }
    const Palette& colors = Colors(pThis);
    if (bIsPressed && bIsHighlighted) Rise(pDC, rect, colors.highlightDnDark, colors.highlightDnLight);
    else if (bIsPressed) Rise(pDC, rect, colors.highlightDnLight, colors.highlightDnDark);
    else if (bIsHighlighted) Rise(pDC, rect, colors.highlightDark, colors.highlightLight);
    else Rise(pDC, rect, Of(pThis).m_clrBarGradientDark, Of(pThis).m_clrBarGradientLight);
    clrText = Global().clrBtnText;
}

// Symbol: ?OnFillPopupWindowBackground@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillPopupWindowBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect)
{
    if (Plain()) pThis->CMFCVisualManagerOfficeXP::OnFillPopupWindowBackground(pDC, rect);
    else Rise(pDC, rect, Of(pThis).m_clrBarGradientDark, Of(pThis).m_clrBarGradientLight);
}

// Symbol: ?OnFillTab@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@PEAVCBrush@@HHPEBVCMFCBaseTabCtrl@@@Z
extern "C" void MS_ABI impl__OnFillTab_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rectFill, CBrush* pBrush, int iTab, int bIsActive, const CMFCBaseTabCtrl* pTabWnd)
{
    if (Plain()) pThis->CMFCVisualManagerOfficeXP::OnFillTab(pDC, rectFill, pBrush, iTab, bIsActive, pTabWnd);
    else openmfc::detail::visual::FillTab(pDC, rectFill, pBrush, iTab, bIsActive, pTabWnd);
}

// Symbol: ?OnFillTasksGroupInterior@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@H@Z
extern "C" void MS_ABI impl__OnFillTasksGroupInterior_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__H_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect, int bSpecial)
{
    const Palette& colors = Colors(pThis);
    if (Plain()) pThis->CMFCVisualManagerOfficeXP::OnFillTasksGroupInterior(pDC, rect, bSpecial);
    else if (bSpecial) Rise(pDC, rect, colors.groupCaptionSpecDark, colors.groupCaptionSpecLight);
    else Rise(pDC, rect, colors.groupAreaDark, colors.groupAreaLight);
}

// Symbol: ?CreateObject@CMFCVisualManagerOffice2003@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCVisualManagerOffice2003__SAPEAVCObject__XZ() { return new CMFCVisualManagerOffice2003(); }

// Symbol: ?GetThisClass@CMFCVisualManagerOffice2003@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerOffice2003__SAPEAUCRuntimeClass__XZ()
{ return CMFCVisualManagerOffice2003::GetThisClass(); }

// Symbol: ?GetRuntimeClass@CMFCVisualManagerOffice2003@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCVisualManagerOffice2003__UEBAPEAUCRuntimeClass__XZ(CMFCVisualManagerOffice2003* pThis)
{ return CMFCVisualManagerOffice2003::GetThisClass(); }

// Symbol: ?OnDrawRibbonProgressBar@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@PEAVCMFCRibbonProgressBar@@VCRect@@2H@Z
extern "C" void MS_ABI impl__OnDrawRibbonProgressBar_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCRibbonProgressBar* pProgress,
    CRect rectProgress, CRect rectChunk, int bInfiniteMode)
{
    const HANDLE theme = pThis->Theme(CMFCBaseVisualManager::Progress);
    if (!theme || Plain()) {
        pThis->CMFCVisualManagerOfficeXP::OnDrawRibbonProgressBar(pDC, pProgress, rectProgress, rectChunk, bInfiniteMode);
        return;
    }
    ::DrawThemeBackground(theme, Handle(pDC), PP_BAR, 0, rectProgress, nullptr);
    if (rectChunk.IsRectEmpty()) return;
    rectChunk.DeflateRect(2, 2);
    ::DrawThemeBackground(theme, Handle(pDC), PP_CHUNK, 0, rectChunk, nullptr);
}

// Symbol: ?OnDrawStatusBarProgress@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@PEAVCMFCStatusBar@@VCRect@@HHKKKH@Z
extern "C" void MS_ABI impl__OnDrawStatusBarProgress_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCStatusBar* pBar,
    CRect rectProgress, int nProgressTotal, int nProgressCurr,
    unsigned long clrBar, unsigned long clrProgressBarDest, unsigned long clrProgressText, int bProgressText)
{
    if (!pThis->DrawStatusBarProgress(pDC, pBar, rectProgress, nProgressTotal, nProgressCurr, clrBar, clrProgressBarDest,
                                      clrProgressText, bProgressText))
        pThis->CMFCVisualManagerOfficeXP::OnDrawStatusBarProgress(pDC, pBar, rectProgress, nProgressTotal, nProgressCurr, clrBar,
                                                                  clrProgressBarDest, clrProgressText, bProgressText);
}

// Symbol: ?DrawCustomizeButton@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@HW4AFX_BUTTON_STATE@CMFCVisualManager@@HH@Z
extern "C" void MS_ABI impl__DrawCustomizeButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HW4AFX_BUTTON_STATE_CMFCVisualManager__HH_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect, int bIsHorz,
    CMFCVisualManager::AFX_BUTTON_STATE state, int bIsCustomize, int bIsMoreButtons)
{
    // The button closes the bar with a curve on its side.
    const POINT across[] = {{rect.left, rect.top}, {rect.left + 3, rect.top + 2}, {rect.left + 3, rect.bottom - 3},
                            {rect.left, rect.bottom}, {rect.right, rect.bottom}, {rect.right, rect.top}};
    const POINT down[] = {{rect.left, rect.top}, {rect.left + 3, rect.top + 2}, {rect.right - 3, rect.top + 3},
                          {rect.right, rect.top}, {rect.right, rect.bottom}, {rect.left, rect.bottom}};
    const HDC target = Handle(pDC);
    const HRGN region = ::CreatePolygonRgn(bIsHorz ? across : down, 6, WINDING);
    ::SelectClipRgn(target, region);
    ::DeleteObject(region);

    const Palette& colors = Colors(pThis);
    const bool regular = state == CMFCVisualManager::ButtonsIsRegular;
    const COLORREF dark = regular ? colors.customizeDark : colors.highlightDark;
    const COLORREF light = regular ? colors.customizeLight : colors.highlightLight;
    if (bIsHorz) Rise(pDC, rect, dark, light);
    else Across(pDC, rect, dark, light);

    CSize size = ImageSize();
    if (impl__m_bLargeIcons_CMFCToolBar__1HA) size = CSize(2 * size.cx, 2 * size.cy);
    const int margin = 3;
    const auto draw = [&](int image, bool atEnd) {
        CPoint position;
        if (bIsHorz) {
            position.x = rect.left + (rect.Width() - size.cx) / 2 + 1;
            position.y = atEnd ? rect.bottom - size.cy - margin : rect.top + margin;
        } else {
            position.x = atEnd ? rect.right - size.cx - margin : rect.left + margin;
            position.y = rect.top + (rect.Height() - size.cy + 3) / 2;
        }
        DrawImage(pDC, image, CPoint(position.x + 1, position.y + 1), White, size);
        DrawImage(pDC, image, position, Black, size);
    };
    if (bIsCustomize) draw(bIsHorz ? CustomizeArrowDown : CustomizeArrowLeft, true);
    if (bIsMoreButtons) draw(bIsHorz ? CustomizeMoreButtonsHorz : CustomizeMoreButtonsVert, false);
    ::SelectClipRgn(target, nullptr);
}

// Symbol: ?GetBaseThemeColor@CMFCVisualManagerOffice2003@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__GetBaseThemeColor_CMFCVisualManagerOffice2003__UEAAKXZ(
    CMFCVisualManagerOffice2003* pThis) { return Of(pThis).m_bIsStandardWinXPTheme ? WindowColor(pThis, COLOR_MENUHILIGHT) : Global().clrBarFace; }

// Symbol: ?GetPropertyGridGroupColor@CMFCVisualManagerOffice2003@@UEAAKPEAVCMFCPropertyGridCtrl@@@Z
extern "C" unsigned long MS_ABI impl__GetPropertyGridGroupColor_CMFCVisualManagerOffice2003__UEAAKPEAVCMFCPropertyGridCtrl___Z(
    CMFCVisualManagerOffice2003* pThis, CMFCPropertyGridCtrl* pGrid) { return pThis->CMFCVisualManager::GetPropertyGridGroupColor(pGrid); }

// Symbol: ?GetPropertyGridGroupTextColor@CMFCVisualManagerOffice2003@@UEAAKPEAVCMFCPropertyGridCtrl@@@Z
extern "C" unsigned long MS_ABI impl__GetPropertyGridGroupTextColor_CMFCVisualManagerOffice2003__UEAAKPEAVCMFCPropertyGridCtrl___Z(
    CMFCVisualManagerOffice2003* pThis, CMFCPropertyGridCtrl* pGrid) { return pThis->CMFCVisualManager::GetPropertyGridGroupTextColor(pGrid); }

// Symbol: ?GetShowAllMenuItemsHeight@CMFCVisualManagerOffice2003@@UEAAHPEAVCDC@@AEBVCSize@@@Z
extern "C" int MS_ABI impl__GetShowAllMenuItemsHeight_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__AEBVCSize___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, const CSize& sizeDefault) { return ImageSize().cy + 2 * 5; }

// Symbol: ?GetSmartDockingBaseGuideColors@CMFCVisualManagerOffice2003@@UEAAXAEAK0@Z
extern "C" void MS_ABI impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOffice2003__UEAAXAEAK0_Z(
    CMFCVisualManagerOffice2003* /*pThis*/, unsigned long& clrBaseGroupBackground,
    unsigned long& clrBaseGroupBorder)
{
    clrBaseGroupBackground = RGB(228, 228, 228);
    clrBaseGroupBorder = RGB(181, 181, 181);
}

// Symbol: ?GetSmartDockingHighlightToneColor@CMFCVisualManagerOffice2003@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__GetSmartDockingHighlightToneColor_CMFCVisualManagerOffice2003__UEAAKXZ(
    CMFCVisualManagerOffice2003* pThis)
{
    if (!Plain()) {
        switch (pThis->GetStandardWindowsTheme()) {
        case CMFCBaseVisualManager::WinXpTheme_Blue: return RGB(61, 123, 241);
        case CMFCBaseVisualManager::WinXpTheme_Olive: return RGB(190, 146, 109);
        case CMFCBaseVisualManager::WinXpTheme_Silver: return RGB(134, 130, 169);
        default: break;
        }
    }
    return pThis->CMFCVisualManager::GetSmartDockingHighlightToneColor();
}

// Symbol: ?GetTabFrameColors@CMFCVisualManagerOffice2003@@UEAAXPEBVCMFCBaseTabCtrl@@AEAK11111AEAPEAVCBrush@@2@Z
extern "C" void MS_ABI impl__GetTabFrameColors_CMFCVisualManagerOffice2003__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z(
    CMFCVisualManagerOffice2003* pThis, const CMFCBaseTabCtrl* pTabWnd, unsigned long& clrDark,
    unsigned long& clrBlack, unsigned long& clrHighlight, unsigned long& clrFace,
    unsigned long& clrDarkShadow, unsigned long& clrLight, CBrush*& pbrFace, CBrush*& pbrBlack)
{
    pThis->CMFCVisualManager::GetTabFrameColors(pTabWnd, clrDark, clrBlack, clrHighlight, clrFace, clrDarkShadow, clrLight, pbrFace, pbrBlack);
    if (!pTabWnd) return;
    const GlobalData& global = Global();
    const COLORREF own = pTabWnd->GetTabBkColor(pTabWnd->GetActiveTab());
    if (HasThemeColors(Of(pThis)) && !pTabWnd->IsOneNoteStyle() && !openmfc::detail::visual::OnDialog(pTabWnd)) {
        // Soft lines, and the active tab continues the page.
        if (own == CLR_INVALID) clrFace = global.clrWindow;
        clrDark = clrDarkShadow = global.clrBarShadow;
        clrBlack = global.clrBarDkShadow;
        clrHighlight = pTabWnd->IsVS2005Style() ? global.clrBarShadow : global.clrBarLight;
        clrLight = global.clrBarFace;
    }
    if (pTabWnd->IsOneNoteStyle() && own != CLR_INVALID) clrFace = own;
}

// Symbol: ?GetThemeColor@CMFCVisualManagerOffice2003@@IEBAKPEAXH@Z
extern "C" unsigned long MS_ABI impl__GetThemeColor_CMFCVisualManagerOffice2003__IEBAKPEAXH_Z(
    const CMFCVisualManagerOffice2003* /*pThis*/, void* hTheme, int nColorId) { return ThemeColor(hTheme, nColorId); }

// Symbol: ?GetToolTipInfo@CMFCVisualManagerOffice2003@@UEAAHAEAVCMFCToolTipInfo@@I@Z
extern "C" int MS_ABI impl__GetToolTipInfo_CMFCVisualManagerOffice2003__UEAAHAEAVCMFCToolTipInfo__I_Z(
    CMFCVisualManagerOffice2003* pThis, CMFCToolTipInfo& params, unsigned int nType)
{
    const GlobalData& global = Global();
    if (Plain()) return pThis->CMFCVisualManager::GetToolTipInfo(params, nType);
    params.m_bBoldLabel = params.m_bDrawDescription = params.m_bDrawIcon = params.m_bRoundedCorners = TRUE;
    params.m_bDrawSeparator = FALSE;
    params.m_clrFill = global.clrBarHilite;
    params.m_clrFillGradient = global.clrBarFace;
    params.m_clrText = global.clrBarText;
    params.m_clrBorder = global.clrBarShadow;
    return TRUE;
}

// Symbol: ?GetWindowColor@CMFCVisualManagerOffice2003@@MEBAKXZ
extern "C" unsigned long MS_ABI impl__GetWindowColor_CMFCVisualManagerOffice2003__MEBAKXZ(
    const CMFCVisualManagerOffice2003* pThis) { return WindowColor(const_cast<CMFCVisualManagerOffice2003*>(pThis), COLOR_WINDOW); }

// Symbol: ?IsToolbarRoundShape@CMFCVisualManagerOffice2003@@UEAAHPEAVCMFCToolBar@@@Z
extern "C" int MS_ABI impl__IsToolbarRoundShape_CMFCVisualManagerOffice2003__UEAAHPEAVCMFCToolBar___Z(
    CMFCVisualManagerOffice2003* /*pThis*/, CMFCToolBar* pToolBar)
{
    if (!pToolBar) AfxThrowInvalidArgException();
    return !IsMenuBar(pToolBar);
}

// Symbol: ?ModifyGlobalColors@CMFCVisualManagerOffice2003@@MEAAXXZ
extern "C" void MS_ABI impl__ModifyGlobalColors_CMFCVisualManagerOffice2003__MEAAXXZ(
    CMFCVisualManagerOffice2003* pThis)
{
    // The bars have the colours of the look, whatever the system colours are.
    GlobalData& global = Global();
    if (Of(pThis).m_bIsStandardWinXPTheme && !Plain()) {
        const COLORREF base = pThis->GetBaseThemeColor();
        COLORREF face;
        switch (Of(pThis).m_WinXPTheme) {
        case CMFCBaseVisualManager::WinXpTheme_Olive:
            face = Tint(Scale(base, 120), Tint(base, WindowColor(pThis, COLOR_WINDOW), 2, 1), 2, 1);
            break;
        case CMFCBaseVisualManager::WinXpTheme_Silver:
            face = Scale(Tint(Tint(base, WindowColor(pThis, COLOR_BTNFACE), 2, 1, .75), Tint(base, WindowColor(pThis, COLOR_WINDOW), 1, 1, 1.03)), 95);
            break;
        default:
            face = Tint(WindowColor(pThis, COLOR_MENUHILIGHT), WindowColor(pThis, COLOR_WINDOW));
            break;
        }
        global.clrBarFace = face;
        global.clrBarShadow = Scale(face, 70);
        global.clrBarHilite = Scale(face, 130);
        global.clrBarDkShadow = Scale(face, 50);
        global.clrBarLight = Scale(face, 110);
    } else {
        global.clrBarFace = ButtonColor(pThis, COLOR_BTNFACE);
        global.clrBarShadow = ButtonColor(pThis, COLOR_BTNSHADOW);
        global.clrBarHilite = ButtonColor(pThis, COLOR_BTNHILIGHT);
        global.clrBarDkShadow = ButtonColor(pThis, COLOR_3DDKSHADOW);
        global.clrBarLight = ButtonColor(pThis, COLOR_3DLIGHT);
    }
    Renew(global.brBarFace, global.clrBarFace);
}

// Symbol: ?OnDrawAutoHideButtonBorder@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@1PEAVCMFCAutoHideButton@@@Z
extern "C" void MS_ABI impl__OnDrawAutoHideButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rectBounds, CRect rectBorderSize,
    void* pButton /* CMFCAutoHideButton* -- not declared in the OpenMFC headers */)
{
    pThis->CMFCVisualManager::OnDrawAutoHideButtonBorder(pDC, rectBounds, rectBorderSize, static_cast<CMFCAutoHideButton*>(pButton));
}

// Symbol: ?OnDrawBarGripper@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@HPEAVCBasePane@@@Z
extern "C" void MS_ABI impl__OnDrawBarGripper_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rectGripper, int bHorz, CBasePane* pBar)
{
    if (FewColors() || (pBar && pBar->m_bIsDlgControl)) {
        pThis->CMFCVisualManagerOfficeXP::OnDrawBarGripper(pDC, rectGripper, bHorz, pBar);
        return;
    }
    const int distance = 4, size = 2;
    if (IsToolBar(pBar)) {
        // As far from the ends as the images from the edges of their buttons.
        const auto* toolbar = static_cast<const CMFCToolBar*>(pBar);
        const int width = impl__m_bLargeIcons_CMFCToolBar__1HA ? toolbar->GetColumnWidth() : toolbar->GetButtonSize().cx;
        const int margin = (std::max)(0, (width - static_cast<int>(ImageSizeOf(*toolbar).cx)) / 2);
        rectGripper.DeflateRect(bHorz ? 0 : margin, bHorz ? margin : 0);
    }
    const int length = bHorz ? rectGripper.Height() : rectGripper.Width();
    const int count = length / distance - 1;
    const int margin = (length - count * distance) / 2;
    for (int i = 0; i < count; ++i) {
        const int along = margin + i * distance;
        const CPoint dot = bHorz ? CPoint(rectGripper.right - distance, rectGripper.top + along)
                                 : CPoint(rectGripper.left + along, rectGripper.bottom - distance);
        Dot(pDC, dot.x, dot.y, size, Global().clrBtnHilite, Colors(pThis).gripper);
    }
}

// Symbol: ?OnDrawBrowseButton@CMFCVisualManagerOffice2003@@UEAAHPEAVCDC@@VCRect@@PEAVCMFCEditBrowseCtrl@@W4AFX_BUTTON_STATE@CMFCVisualManager@@AEAK@Z
extern "C" int MS_ABI impl__OnDrawBrowseButton_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_CMFCVisualManager__AEAK_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect,
    void* /*pEdit*/ /* CMFCEditBrowseCtrl* -- not declared in the OpenMFC headers */,
    CMFCVisualManager::AFX_BUTTON_STATE state, unsigned long& /*clrText*/)
{
    Look& look = Of(pThis);
    if (state == CMFCVisualManager::ButtonsIsRegular) {
        Rise(pDC, rect, Global().clrBtnFace, Global().clrBtnHilite);
        Frame(pDC, rect, Global().clrBarHilite);
        return TRUE;
    }
    pThis->OnFillHighlightedArea(pDC, rect, state == CMFCVisualManager::ButtonsIsPressed ? &look.m_brHighlightDn : &look.m_brHighlight, nullptr);
    // Covers the border of the edit box.
    rect.InflateRect(CRect(0, 1, 1, 1));
    Frame(pDC, rect, look.Colors().toolBarDark);
    return TRUE;
}

// Symbol: ?OnDrawButtonBorder@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@PEAVCMFCToolBarButton@@VCRect@@W4AFX_BUTTON_STATE@CMFCVisualManager@@@Z
extern "C" void MS_ABI impl__OnDrawButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCToolBarButton* pButton, CRect rect,
    CMFCVisualManager::AFX_BUTTON_STATE state)
{
    if (!Plain() && Is(pButton, impl__GetThisClass_CMFCCustomizeButton__SAPEAUCRuntimeClass__XZ())) return;
    pThis->CMFCVisualManagerOfficeXP::OnDrawButtonBorder(pDC, pButton, rect, state);
}

// Symbol: ?OnDrawCaptionBarBorder@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@PEAVCMFCCaptionBar@@VCRect@@KH@Z
extern "C" void MS_ABI impl__OnDrawCaptionBarBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCCaptionBar* pBar, CRect rect,
    unsigned long clrBarBorder, int bFlatBorder)
{
    if (clrBarBorder == CLR_INVALID) Fill(pDC, rect, Global().brBarFace);
    else Fill(pDC, rect, clrBarBorder);
    if (!bFlatBorder) Frame(pDC, rect, Of(pThis).m_clrBarGradientLight, Colors(pThis).toolBarBottomLine);
}

// Symbol: ?OnDrawCheckBoxEx@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@HHHH@Z
extern "C" void MS_ABI impl__OnDrawCheckBoxEx_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHH_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect,
    int nState, int bHighlighted, int bPressed, int bEnabled)
{
    if (!pThis->DrawCheckBox(pDC, rect, bHighlighted, nState, bEnabled, bPressed))
        pThis->CMFCVisualManager::OnDrawCheckBoxEx(pDC, rect, nState, bHighlighted, bPressed, bEnabled);
}

// Symbol: ?OnDrawComboBorder@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@HHHPEAVCMFCToolBarComboBoxButton@@@Z
extern "C" void MS_ABI impl__OnDrawComboBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect, int bDisabled, int bIsDropped,
    int bIsHighlighted, CMFCToolBarComboBoxButton* pButton)
{
    if (bDisabled && !Plain()) {
        rect.DeflateRect(1, 1);
        Frame(pDC, rect, Global().clrBtnShadow);
        return;
    }
    pThis->CMFCVisualManagerOfficeXP::OnDrawComboBorder(pDC, rect, bDisabled, bIsDropped, bIsHighlighted, pButton);
}

// Symbol: ?OnDrawComboDropButton@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@HHHPEAVCMFCToolBarComboBoxButton@@@Z
extern "C" void MS_ABI impl__OnDrawComboDropButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect, int bDisabled, int bIsDropped,
    int bIsHighlighted, CMFCToolBarComboBoxButton* pButton)
{
    if (Plain()) {
        pThis->CMFCVisualManagerOfficeXP::OnDrawComboDropButton(pDC, rect, bDisabled, bIsDropped, bIsHighlighted, pButton);
        return;
    }
    Look& look = Of(pThis);
    if (!bDisabled) {
        if (bIsDropped || bIsHighlighted) {
            pThis->OnFillHighlightedArea(pDC, rect, bIsDropped ? &look.m_brHighlightDn : &look.m_brHighlight, nullptr);
            Line(pDC, rect.left, rect.top, rect.left, rect.bottom, SolidPen(look.m_clrMenuItemBorder));
        } else {
            Rise(pDC, rect, look.Colors().toolBarDark, look.Colors().toolBarLight);
            Frame(pDC, rect, Global().clrWindow);
        }
    }
    DrawImage(pDC, ArrowDown, rect);
}

// Symbol: ?OnDrawControlBorder@CMFCVisualManagerOffice2003@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnDrawControlBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCWnd___Z(
    CMFCVisualManagerOffice2003* pThis, CWnd* pWndCtrl)
{
    // The line that the theme draws around a combo box.
    const HANDLE theme = pThis->Theme(CMFCBaseVisualManager::Combo);
    COLORREF border = RGB(0, 0, 0);
    if (!theme || !pWndCtrl || !pWndCtrl->GetSafeHwnd() || FAILED(::GetThemeColor(theme, CP_READONLY, 0, TMT_BORDERCOLOR, &border))) {
        pThis->CMFCVisualManagerOfficeXP::OnDrawControlBorder(pWndCtrl);
        return;
    }
    CWindowDC dc(pWndCtrl);
    RECT window{};
    ::GetWindowRect(pWndCtrl->GetSafeHwnd(), &window);
    CRect rect(0, 0, window.right - window.left, window.bottom - window.top);
    Frame(&dc, rect, border);
    rect.DeflateRect(1, 1);
    Frame(&dc, rect, Global().clrWindow);
}

// Symbol: ?OnDrawExpandingBox@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@HK@Z
extern "C" void MS_ABI impl__OnDrawExpandingBox_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HK_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect, int bIsOpened, unsigned long colorBox)
{
    if (const HANDLE theme = pThis->Theme(CMFCBaseVisualManager::Tree))
        ::DrawThemeBackground(theme, Handle(pDC), TVP_GLYPH, bIsOpened ? GLPS_OPENED : GLPS_CLOSED, rect, nullptr);
    else
        pThis->CMFCVisualManager::OnDrawExpandingBox(pDC, rect, bIsOpened, colorBox);
}

// Symbol: ?OnDrawHeaderCtrlBorder@CMFCVisualManagerOffice2003@@UEAAXPEAVCMFCHeaderCtrl@@PEAVCDC@@AEAVCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawHeaderCtrlBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z(
    CMFCVisualManagerOffice2003* pThis, CMFCHeaderCtrl* pCtrl, CDC* pDC, CRect& rect,
    int bIsPressed, int bIsHighlighted)
{
    if (const HANDLE theme = pThis->Theme(CMFCBaseVisualManager::Header))
        ::DrawThemeBackground(theme, Handle(pDC), HP_HEADERITEM, bIsPressed ? HIS_PRESSED : bIsHighlighted ? HIS_HOT : HIS_NORMAL, rect, nullptr);
    else
        pThis->CMFCVisualManager::OnDrawHeaderCtrlBorder(pCtrl, pDC, rect, bIsPressed, bIsHighlighted);
}

// Symbol: ?OnDrawMenuBorder@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@PEAVCMFCPopupMenu@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawMenuBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCPopupMenu* pMenu, CRect rect)
{ pThis->CMFCVisualManagerOfficeXP::OnDrawMenuBorder(pDC, pMenu, rect); }

// Symbol: ?OnDrawOutlookBarSplitter@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawOutlookBarSplitter_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rectSplitter)
{
    if (Plain()) {
        pThis->CMFCVisualManagerOfficeXP::OnDrawOutlookBarSplitter(pDC, rectSplitter);
        return;
    }
    Rise(pDC, rectSplitter, Colors(pThis).captionBarDark, Colors(pThis).captionBarLight);
    // A row of dots in the middle, each followed by a gap of its size.
    const int count = 10, distance = rectSplitter.Height() - 3;
    const int left = rectSplitter.CenterPoint().x - count * distance / 2;
    for (int i = 0; i < count; ++i)
        Dot(pDC, left + i * distance, rectSplitter.top + 2, distance / 2, Global().clrBtnHilite, Colors(pThis).gripper);
}

// Symbol: ?OnDrawOutlookPageButtonBorder@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@AEAVCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawOutlookPageButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEAVCRect__HH_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect& rect, int bIsHighlighted, int bIsPressed)
{
    if (Plain()) pThis->CMFCVisualManagerOfficeXP::OnDrawOutlookPageButtonBorder(pDC, rect, bIsHighlighted, bIsPressed);
    else Frame(pDC, rect, Global().clrBtnHilite, Colors(pThis).gripper);
}

// Symbol: ?OnDrawPaneBorder@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@PEAVCBasePane@@AEAVCRect@@@Z
extern "C" void MS_ABI impl__OnDrawPaneBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CBasePane* pBar, CRect& rect)
{
    // The background of the frame reaches the edges.
    if (Plain() || (pBar && pBar->m_bIsDlgControl)) pThis->CMFCVisualManagerOfficeXP::OnDrawPaneBorder(pDC, pBar, rect);
}

// Symbol: ?OnDrawPaneCaption@CMFCVisualManagerOffice2003@@UEAAKPEAVCDC@@PEAVCDockablePane@@HVCRect@@2@Z
extern "C" unsigned long MS_ABI impl__OnDrawPaneCaption_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CDockablePane* pBar, int bActive,
    CRect rectCaption, CRect rectButtons)
{
    if (Plain()) return pThis->CMFCVisualManagerOfficeXP::OnDrawPaneCaption(pDC, pBar, bActive, rectCaption, rectButtons);
    const Palette& colors = Colors(pThis);
    if (bActive) Rise(pDC, rectCaption, colors.highlightDark, colors.highlightLight);
    else Rise(pDC, rectCaption, colors.toolBarDark, colors.toolBarLight);
    return Global().clrBarText;
}

// Symbol: ?OnDrawPopupWindowBorder@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawPopupWindowBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect) { Frame(pDC, rect, Of(pThis).m_clrMenuItemBorder); }

// Symbol: ?OnDrawPopupWindowButtonBorder@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@PEAVCMFCDesktopAlertWndButton@@@Z
extern "C" void MS_ABI impl__OnDrawPopupWindowButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect, CMFCDesktopAlertWndButton* pButton)
{ pThis->CMFCVisualManagerOfficeXP::OnDrawPopupWindowButtonBorder(pDC, rect, pButton); }

// Symbol: ?OnDrawPopupWindowCaption@CMFCVisualManagerOffice2003@@UEAAKPEAVCDC@@VCRect@@PEAVCMFCDesktopAlertWnd@@@Z
extern "C" unsigned long MS_ABI impl__OnDrawPopupWindowCaption_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rectCaption, CMFCDesktopAlertWnd* pPopupWnd)
{
    if (Plain()) return pThis->CMFCVisualManagerOfficeXP::OnDrawPopupWindowCaption(pDC, rectCaption, pPopupWnd);
    Rise(pDC, rectCaption, Colors(pThis).captionBarDark, Colors(pThis).captionBarLight);
    if (!pPopupWnd || !pPopupWnd->m_bSmallCaption) return Global().clrBarHilite;
    const CSize grip(40, 6);
    const CPoint center = rectCaption.CenterPoint();
    pThis->OnDrawBarGripper(pDC, CRect(CPoint(center.x - grip.cx / 2, center.y - 4), grip), FALSE, nullptr);
    return Global().clrBarHilite;
}

// Symbol: ?OnDrawRibbonButtonsGroup@CMFCVisualManagerOffice2003@@UEAAKPEAVCDC@@PEAVCMFCRibbonButtonsGroup@@VCRect@@@Z
extern "C" unsigned long MS_ABI impl__OnDrawRibbonButtonsGroup_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonButtonsGroup__VCRect___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCRibbonButtonsGroup* pGroup, CRect rectGroup)
{
    using namespace openmfc::detail::visual;
    return DrawRibbon(pDC, pGroup, RibbonPart::Group, &rectGroup);
}

// Symbol: ?OnDrawRibbonCategoryCaption@CMFCVisualManagerOffice2003@@UEAAKPEAVCDC@@PEAVCMFCRibbonContextCaption@@@Z
extern "C" unsigned long MS_ABI impl__OnDrawRibbonCategoryCaption_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCRibbonContextCaption* pCaption)
{
    if (Plain() || !pCaption) return pThis->CMFCVisualManagerOfficeXP::OnDrawRibbonCategoryCaption(pDC, pCaption);
    const COLORREF color = pThis->RibbonCategoryColorToRGB(static_cast<AFX_RibbonCategoryColor>(pCaption->color));
    if (color != CLR_INVALID) Rise(pDC, CRect(openmfc::ribbon_side::State(pCaption).rect), color, Global().clrBarFace);
    return Global().clrBarText;
}

// Symbol: ?OnDrawRibbonCategoryTab@CMFCVisualManagerOffice2003@@UEAAKPEAVCDC@@PEAVCMFCRibbonTab@@H@Z
extern "C" unsigned long MS_ABI impl__OnDrawRibbonCategoryTab_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCRibbonTab* pTab, int bIsActive)
{
    if (Plain() || !pTab) return pThis->CMFCVisualManagerOfficeXP::OnDrawRibbonCategoryTab(pDC, pTab, bIsActive);
    const GlobalData& global = Global();
    const Palette& colors = Colors(pThis);
    const auto& state = openmfc::ribbon_side::State(pTab);
    const auto* category = pTab->GetParentCategory();
    const CMFCRibbonBar* bar = category ? category->GetParentRibbonBar() : nullptr;
    const bool minimized = bar && (bar->m_dwHideFlags & HideRibbonElements), dropped = state.bIsDroppedDown != FALSE, focused = state.bIsFocused != FALSE;
    const bool active = bIsActive && (!minimized || dropped);
    const bool hot = !dropped && (state.bIsHighlighted || (minimized && focused));
    CRect rect = state.rect;
    rect.top += 3;

    // Truncated tabs get a line between them that is darker the less they show.
    if (const int ratio = bar ? bar->m_nTabTruncateRatio : 0; ratio > 0) {
        const COLORREF dark = Scale(global.clrBarShadow, 100 - ratio / 2);
        Rise(pDC, CRect(rect.right - 1, rect.top, rect.right, rect.bottom), dark, Scale(dark, 120));
    }
    if (!active && !hot) return global.clrBarText;
    rect.right -= 2;

    // The colour of the context, unless the focus shows.
    const COLORREF color = focused ? colors.highlightDark : pThis->RibbonCategoryColorToRGB(
        static_cast<AFX_RibbonCategoryColor>(category ? OpenMfcCategoryContext(category).color : pTab->m_Color));
    COLORREF bottom = global.clrBarFace, top;
    if (active) {
        top = hot ? colors.highlightLight : color == CLR_INVALID ? Scale(bottom, 120) : color;
    } else {
        bottom = color == CLR_INVALID ? colors.highlightDark : color;
        top = color == CLR_INVALID ? colors.highlightLight : Scale(bottom, 120);
    }
    RibbonTabShape shape(rect);
    shape.FillWith(pDC, bottom, top);
    shape.Outline(pDC, global.clrBarShadow);
    if (active && hot && !focused) {
        shape.Shrink();
        shape.Outline(pDC, colors.highlightDark);
    }
    return global.clrBarText;
}

// Symbol: ?OnDrawRibbonQuickAccessToolBarSeparator@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@PEAVCMFCRibbonSeparator@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCRibbonSeparator* /*pSeparator*/, CRect rect)
{
    const int x = rect.CenterPoint().x;
    Line(pDC, x, rect.top, x, rect.bottom - 1, Of(pThis).m_penSeparator);
    Line(pDC, x + 1, rect.top + 1, x + 1, rect.bottom, Of(pThis).m_penSeparatorLight);
}

// Symbol: ?OnFillTasksPaneBackground@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillTasksPaneBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect)
{
    if (Plain()) pThis->CMFCVisualManager::OnFillTasksPaneBackground(pDC, rect);
    else Rise(pDC, rect, Colors(pThis).taskPaneDark, Colors(pThis).taskPaneLight);
}

// Symbol: ?OnHighlightQuickCustomizeMenuButton@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@PEAVCMFCToolBarMenuButton@@VCRect@@@Z
extern "C" void MS_ABI impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CMFCToolBarMenuButton* pButton, CRect rect)
{
    if (HighContrast()) {
        pThis->CMFCVisualManagerOfficeXP::OnHighlightQuickCustomizeMenuButton(pDC, pButton, rect);
        return;
    }
    Fill(pDC, rect, Colors(pThis).toolBarLight);
    Frame(pDC, rect, Of(pThis).m_clrMenuBorder);
}

// Symbol: ?OnHighlightRarelyUsedMenuItems@CMFCVisualManagerOffice2003@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z(
    CMFCVisualManagerOffice2003* pThis, CDC* pDC, CRect rect)
{
    --rect.left;
    if (Plain()) {
        pThis->CMFCVisualManagerOfficeXP::OnHighlightRarelyUsedMenuItems(pDC, rect);
        return;
    }
    rect.right = rect.left + MenuImageSize().cx + 2 * pThis->GetMenuImageMargin() + 2;
    Across(pDC, rect, Of(pThis).m_clrMenuRarelyUsed, Colors(pThis).toolBarDark);
}

// Symbol: ?OnUpdateSystemColors@CMFCVisualManagerOffice2003@@UEAAXXZ
extern "C" void MS_ABI impl__OnUpdateSystemColors_CMFCVisualManagerOffice2003__UEAAXXZ(
    CMFCVisualManagerOffice2003* pThis)
{
    Look& look = Of(pThis);
    Palette& colors = look.Colors();
    pThis->UpdateSystemColors();
    // The theme matters if the program uses it: by the setting, or in its main window.
    const bool themed = impl__m_bUseGlobalTheme_CMFCVisualManagerOffice2003__1HA || ::GetWindowTheme(MainWindow());
    look.m_WinXPTheme = themed ? pThis->GetStandardWindowsTheme() : CMFCBaseVisualManager::WinXpTheme_None;
    if (look.m_WinXPTheme != CMFCBaseVisualManager::WinXpTheme_None && !impl__m_bDefaultWinXPColors_CMFCVisualManagerOffice2003__1HA)
        look.m_WinXPTheme = CMFCBaseVisualManager::WinXpTheme_NonStandard;
    look.m_bIsStandardWinXPTheme = look.m_WinXPTheme == CMFCBaseVisualManager::WinXpTheme_Blue ||
                                   look.m_WinXPTheme == CMFCBaseVisualManager::WinXpTheme_Olive ||
                                   look.m_WinXPTheme == CMFCBaseVisualManager::WinXpTheme_Silver;
    pThis->ModifyGlobalColors();
    UpdateOfficeXPColors(pThis);

    GlobalData& global = Global();
    if (Plain()) {
        // The gradients are not painted now and keep their colours.
        look.m_clrBarGradientLight = colors.toolBarLight = global.clrBarLight;
        colors.toolBarDisabled = global.clrBtnHilite;
        colors.taskPaneDark = colors.taskPaneLight = global.clrWindow;
        colors.groupCaptionDark = colors.groupCaptionLight = colors.groupCaptionSpecDark = colors.groupCaptionSpecLight = global.clrBarFace;
        colors.groupAreaLight = colors.groupAreaDark = colors.groupAreaSpecLight = colors.groupAreaSpecDark = global.clrWindow;
        colors.groupBorder = global.clrBtnShadow;
        Renew(look.m_penTaskPaneGroupBorder, colors.groupBorder);
        Renew(look.m_penSeparator, global.clrBtnShadow);
        return;
    }

    const COLORREF base = pThis->GetBaseThemeColor();
    if (look.m_bIsStandardWinXPTheme) MixThemeColors(pThis, base);
    else MixSystemColors(pThis, base);

    colors.toolBarVertLight = colors.toolBarLight;
    colors.toolBarVertDark = Scale(colors.toolBarDark, 98);
    colors.toolBarDisabled = Tint(colors.toolBarDark, colors.toolBarLight, 1, 1, .92);
    if (look.m_bIsStandardWinXPTheme) {
        colors.gripper = look.m_clrMenuItemBorder = Scale(colors.toolBarVertDark, 40);
        colors.cornerTop = Scale(colors.toolBarLight, 92);
        colors.cornerBottom = Scale(colors.toolBarDark, 97);
        Renew(look.m_penSeparator, Scale(colors.toolBarVertDark, 81));
    }
    Renew(look.m_penSeparatorLight, global.clrBarHilite);
    Renew(look.m_penBottomLine, colors.toolBarBottomLine);
    Renew(look.m_brTearOffCaption, global.clrBarFace);
    Renew(look.m_brTabBack, colors.toolBarLight);
    Renew(look.m_brFace, colors.toolBarLight);
    look.m_clrMenuShadowBase = global.clrBarFace;

    colors.taskPaneDark = colors.groupCaptionDark = look.m_clrBarGradientDark;
    colors.taskPaneLight = colors.groupCaptionLight = colors.toolBarLight;
    colors.groupCaptionSpecDark = Tint(colors.customizeDark, Scale(global.clrBarShadow, 125));
    colors.groupCaptionSpecLight = colors.customizeLight;
    colors.groupAreaLight = colors.groupAreaDark = colors.groupAreaSpecLight = colors.groupAreaSpecDark = colors.toolBarLight;
    colors.groupBorder = colors.toolBarLight;
    Renew(look.m_penTaskPaneGroupBorder, colors.groupBorder);
}

// Symbol: ?SetDefaultWinXPColors@CMFCVisualManagerOffice2003@@SAXH@Z
extern "C" void MS_ABI impl__SetDefaultWinXPColors_CMFCVisualManagerOffice2003__SAXH_Z(int bDefaultWinXPColors)
{
    impl__m_bDefaultWinXPColors_CMFCVisualManagerOffice2003__1HA = bDefaultWinXPColors;
    RefreshCurrent();
}

// Symbol: ?SetStatusBarOfficeXPLook@CMFCVisualManagerOffice2003@@SAXH@Z
extern "C" void MS_ABI impl__SetStatusBarOfficeXPLook_CMFCVisualManagerOffice2003__SAXH_Z(int bStatusBarOfficeXPLook)
{ impl__m_bStatusBarOfficeXPLook_CMFCVisualManagerOffice2003__1HA = bStatusBarOfficeXPLook; }

// Symbol: ?SetUseGlobalTheme@CMFCVisualManagerOffice2003@@SAXH@Z
extern "C" void MS_ABI impl__SetUseGlobalTheme_CMFCVisualManagerOffice2003__SAXH_Z(int bUseGlobalTheme)
{
    impl__m_bUseGlobalTheme_CMFCVisualManagerOffice2003__1HA = bUseGlobalTheme;
    RefreshCurrent();
}

CMFCVisualManagerOffice2003::CMFCVisualManagerOffice2003() {
    m_nMenuShadowDepth = 3;
    m_bShadowHighlightedImage = m_bFadeInactiveImage = m_bEmbossDisabledImage = FALSE;
    m_nVertMargin = m_nHorzMargin = m_nGroupVertOffset = 8;
    m_nGroupCaptionHeight = 18;
    m_nGroupCaptionHorzOffset = m_nGroupCaptionVertOffset = 3;
    m_nTasksHorzOffset = 8;
    m_nTasksIconHorzOffset = 5;
    m_nTasksIconVertOffset = 4;
    CMFCVisualManagerOffice2003::OnUpdateSystemColors();
}
CMFCVisualManagerOffice2003::~CMFCVisualManagerOffice2003() {}
CObject* CMFCVisualManagerOffice2003::CreateObject() { return new CMFCVisualManagerOffice2003(); }
BOOL CMFCVisualManagerOffice2003::IsWindowsThemingSupported() const { return Theme(Window) != nullptr; }
COLORREF CMFCVisualManagerOffice2003::GetHighlightMenuItemColor() const {
    return Colors(const_cast<CMFCVisualManagerOffice2003*>(this)).highlightMenuItem;
}
COLORREF CMFCVisualManagerOffice2003::GetToolbarDisabledColor() const {
    return Colors(const_cast<CMFCVisualManagerOffice2003*>(this)).toolBarDisabled;
}
