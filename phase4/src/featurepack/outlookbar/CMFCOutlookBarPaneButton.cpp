// CMFCOutlookBarPaneButton — OpenMFC implementation.

#include "detail/CMFCOutlookBarPaneSupport.h"
#include "detail/SdkVirtual.h"

#include <algorithm>
#include <new>
#include "detail/VirtualCall.h"

using openmfc::detail::sdk::Callback;
using ButtonState = CMFCVisualManager::AFX_BUTTON_STATE;

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarPaneButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarPane__SAPEAUCRuntimeClass__XZ();
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" void* MS_ABI impl___0CDrawingManager__QEAA_AEAVCDC___Z(void*, void*);
extern "C" void MS_ABI impl___1CDrawingManager__UEAA_XZ(void*);
extern "C" int MS_ABI impl__HighlightRect_CDrawingManager__QEAAHVCRect__HKHK_Z(
    void*, CRect*, int, unsigned long, int, unsigned long);
extern "C" std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerWindows__SAPEAUCRuntimeClass__XZ();
extern "C" CSize* MS_ABI impl__GetButtonExtraBorder_CMFCVisualManagerWindows__UEBA_AVCSize__XZ(
    const CMFCVisualManagerWindows*, CSize*);
extern "C" unsigned long MS_ABI impl__GetToolbarButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z(
    CMFCVisualManagerOfficeXP*, CMFCToolBarButton*, int);
extern "C" unsigned long MS_ABI impl__GetToolbarButtonTextColor_CMFCVisualManagerWindows__UEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z(
    CMFCVisualManagerWindows*, CMFCToolBarButton*, int);
extern "C" void MS_ABI impl__OnFillButtonInterior_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z(
    CMFCVisualManagerOfficeXP*, CDC*, CMFCToolBarButton*, CRect, int);
extern "C" void MS_ABI impl__OnFillButtonInterior_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z(
    CMFCVisualManagerOffice2003*, CDC*, CMFCToolBarButton*, CRect, ButtonState);
extern "C" void MS_ABI impl__OnFillButtonInterior_CMFCVisualManagerVS2008__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z(
    void*, CDC*, CMFCToolBarButton*, CRect, ButtonState);
extern "C" void MS_ABI impl__OnFillButtonInterior_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z(
    CMFCVisualManagerWindows*, CDC*, CMFCToolBarButton*, CRect, int);
extern "C" void MS_ABI impl__OnDrawButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z(
    CMFCVisualManagerOfficeXP*, CDC*, CMFCToolBarButton*, CRect, int);

namespace openmfc::detail::outlook {
namespace {
constexpr UINT kChecked = UINT(TBSTATE_CHECKED) << 16;
constexpr UINT kPressed = UINT(TBSTATE_PRESSED) << 16;
constexpr UINT kDisabled = UINT(TBSTATE_ENABLED) << 16;
constexpr int kImageMargin = 5;

const unsigned char* GlobalData() {
    auto* data = impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    auto& initialized = *reinterpret_cast<int*>(data);
    if (!initialized) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);
        initialized = TRUE;
    }
    return data;
}

// Slots of the SDK CMFCVisualManager table (afxvisualmanager.h order).
constexpr unsigned kFillInteriorSlot = 0x118;
constexpr unsigned kDrawBorderSlot = 0x120;
constexpr unsigned kTextColorSlot = 0x178;
constexpr unsigned kExtraBorderSlot = 0x290;

CSize* MS_ABI BuiltInExtraBorder(const CMFCVisualManager* manager, CSize* size) {
    *size = CSize(0, 0);
    if (manager->IsKindOf(impl__GetThisClass_CMFCVisualManagerWindows__SAPEAUCRuntimeClass__XZ()))
        openmfc::detail::Virtual<82>(impl__GetButtonExtraBorder_CMFCVisualManagerWindows__UEBA_AVCSize__XZ)(
            static_cast<const CMFCVisualManagerWindows*>(manager), size);
    return size;
}

void MS_ABI BuiltInFill(CMFCVisualManager* manager, CDC* dc, CMFCToolBarButton* button, CRect rect, ButtonState state) {
    if (manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerWindows)))
        openmfc::detail::Virtual<35>(impl__OnFillButtonInterior_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z)(
            static_cast<CMFCVisualManagerWindows*>(manager), dc, button, rect, state);
    else if (manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerVS2008)))
        openmfc::detail::Virtual<35>(impl__OnFillButtonInterior_CMFCVisualManagerVS2008__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z)(
            manager, dc, button, rect, state);
    else if (manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerOffice2003)))
        openmfc::detail::Virtual<35>(impl__OnFillButtonInterior_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z)(
            static_cast<CMFCVisualManagerOffice2003*>(manager), dc, button, rect, state);
    else if (manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerOfficeXP)))
        openmfc::detail::Virtual<35>(impl__OnFillButtonInterior_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z)(
            static_cast<CMFCVisualManagerOfficeXP*>(manager), dc, button, rect, state);
    // The default manager leaves the interior of an Outlook button alone.
}

void Edge(CDC* dc, const CRect& rect, COLORREF topLeft, COLORREF bottomRight) {
    const HDC hdc = dc->GetSafeHdc();
    const HBRUSH brush = static_cast<HBRUSH>(::GetStockObject(DC_BRUSH));
    const COLORREF old = ::SetDCBrushColor(hdc, topLeft);
    const RECT top{rect.left, rect.top, rect.right - 1, rect.top + 1};
    const RECT left{rect.left, rect.top, rect.left + 1, rect.bottom - 1};
    ::FillRect(hdc, &top, brush);
    ::FillRect(hdc, &left, brush);
    ::SetDCBrushColor(hdc, bottomRight);
    const RECT right{rect.right - 1, rect.top, rect.right, rect.bottom};
    const RECT bottom{rect.left, rect.bottom - 1, rect.right, rect.bottom};
    ::FillRect(hdc, &right, brush);
    ::FillRect(hdc, &bottom, brush);
    ::SetDCBrushColor(hdc, old);
}

void MS_ABI BuiltInBorder(CMFCVisualManager* manager, CDC* dc, CMFCToolBarButton* button, CRect rect, ButtonState state) {
    if (manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerWindows))) {
        manager->OnDrawButtonBorder(dc, button, rect, state);
        return;
    }
    if (manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerOfficeXP))) {
        openmfc::detail::Virtual<36>(impl__OnDrawButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z)(
            static_cast<CMFCVisualManagerOfficeXP*>(manager), dc, button, rect, state);
        return;
    }
    const COLORREF light = GetGlobalColor(GlobalColor::BarHilite), dark = GetGlobalColor(GlobalColor::BarDkShadow);
    if (state == CMFCVisualManager::ButtonsIsPressed) Edge(dc, rect, dark, light);
    else if (state == CMFCVisualManager::ButtonsIsHighlighted) Edge(dc, rect, light, dark);
}

COLORREF MS_ABI BuiltInTextColor(CMFCVisualManager* manager, CMFCToolBarButton* button, ButtonState state) {
    if (manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerWindows)))
        return openmfc::detail::Virtual<47>(impl__GetToolbarButtonTextColor_CMFCVisualManagerWindows__UEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z)(
            static_cast<CMFCVisualManagerWindows*>(manager), button, state);
    if (manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerOfficeXP)))
        return openmfc::detail::Virtual<47>(impl__GetToolbarButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z)(
            static_cast<CMFCVisualManagerOfficeXP*>(manager), button, state);
    const bool disabled = !impl__m_bCustomizeMode_CMFCToolBar__1HA && (button->m_nStyle & kDisabled);
    return GetGlobalColor(disabled ? GlobalColor::BtnFace : GlobalColor::Window);
}

void ShadeRect(CDC* dc, CRect rect) {
    alignas(void*) unsigned char storage[16]{};
    impl___0CDrawingManager__QEAA_AEAVCDC___Z(storage, dc);
    impl__HighlightRect_CDrawingManager__QEAAHVCRect__HKHK_Z(storage, &rect, 85, CLR_INVALID, 0, CLR_INVALID);
    impl___1CDrawingManager__UEAA_XZ(storage);
}
} // namespace

COLORREF GetGlobalColor(GlobalColor color) {
    return *reinterpret_cast<const COLORREF*>(GlobalData() + static_cast<unsigned>(color));
}
CFont* GetRegularFont() {
    return reinterpret_cast<CFont*>(const_cast<unsigned char*>(GlobalData()) + 0x1a8);
}
int GetScreenColorDepth() {
    return *reinterpret_cast<const int*>(GlobalData() + 0x288);
}

CSize ButtonExtraBorder() {
    CSize size(0, 0);
    auto* manager = CMFCVisualManager::GetInstance();
    Callback(manager, kExtraBorderSlot, &BuiltInExtraBorder)(manager, &size);
    return size;
}
void FillButtonInterior(CDC* dc, CMFCToolBarButton* button, const CRect& rect, ButtonState state) {
    auto* manager = CMFCVisualManager::GetInstance();
    Callback(manager, kFillInteriorSlot, &BuiltInFill)(manager, dc, button, rect, state);
}
void DrawButtonBorder(CDC* dc, CMFCToolBarButton* button, const CRect& rect, ButtonState state) {
    auto* manager = CMFCVisualManager::GetInstance();
    Callback(manager, kDrawBorderSlot, &BuiltInBorder)(manager, dc, button, rect, state);
}
COLORREF ButtonTextColor(CMFCToolBarButton* button, ButtonState state) {
    auto* manager = CMFCVisualManager::GetInstance();
    return Callback(manager, kTextColorSlot, &BuiltInTextColor)(manager, button, state);
}
} // namespace openmfc::detail::outlook

using namespace openmfc::detail::outlook;

extern "C" CObject* MS_ABI impl__CreateObject_CMFCOutlookBarPaneButton__SAPEAVCObject__XZ();
namespace {
// Drag and drop archives a button and creates it again by class name.
CRuntimeClass* SerialClass() {
    auto* type = impl__GetThisClass_CMFCOutlookBarPaneButton__SAPEAUCRuntimeClass__XZ();
    type->m_pfnCreateObject = &impl__CreateObject_CMFCOutlookBarPaneButton__SAPEAVCObject__XZ;
    return type;
}
AFX_CLASSINIT paneButtonClass(SerialClass());
}

CRuntimeClass* CMFCOutlookBarPaneButton::GetRuntimeClass() const {
    return impl__GetThisClass_CMFCOutlookBarPaneButton__SAPEAUCRuntimeClass__XZ();
}

BOOL CMFCOutlookBarPaneButton::CanBeDropped(CMFCToolBar* toolbar) {
    return toolbar && toolbar->IsKindOf(impl__GetThisClass_CMFCOutlookBarPane__SAPEAUCRuntimeClass__XZ());
}

void CMFCOutlookBarPaneButton::OnChangeParentWnd(CWnd* parent) {
    CMFCToolBarButton::OnChangeParentWnd(parent);
    m_pWndParentBar = parent && parent->IsKindOf(impl__GetThisClass_CMFCOutlookBarPane__SAPEAUCRuntimeClass__XZ())
        ? static_cast<CMFCOutlookBarPane*>(parent) : nullptr;
}

void CMFCOutlookBarPaneButton::SetImage(int image) { m_iImage = image; }

SIZE CMFCOutlookBarPaneButton::OnCalculateSize(CDC* dc, const CSize& defaultSize, BOOL horizontal) {
    m_bIsWholeText = TRUE;
    const int available = defaultSize.cx - 9;
    CSize text(0, 0);
    if (m_bTextBelow && dc) {
        // One pixel gives the width of the longest word. Windows measures nothing for an empty width.
        RECT bounds{0, 0, horizontal ? 1 : available, 0};
        const int height = ::DrawTextW(dc->GetSafeHdc(), m_strText.GetString(), m_strText.GetLength(), &bounds,
                                       DT_CALCRECT | DT_WORDBREAK);
        text = CSize(bounds.right - bounds.left, (std::max)(height, static_cast<int>(bounds.bottom - bounds.top)));
        if (m_strText.IsEmpty()) {
            TEXTMETRICW metrics{};
            ::GetTextMetricsW(dc->GetSafeHdc(), &metrics);
            text = CSize(0, metrics.tmHeight);
        }
    }

    CSize size(0, 0);
    if (horizontal) {
        size.cx = defaultSize.cx + 2 * kImageMargin + text.cx;
        size.cy = m_bTextBelow ? (std::min)(text.cy, defaultSize.cy) : defaultSize.cy;
        size.cy = (std::max)(size.cy, m_sizeImage.cy);
    } else {
        size.cy = defaultSize.cy + 2 * kImageMargin + text.cy;
        if (m_bTextBelow) {
            if (text.cx > defaultSize.cx) m_bIsWholeText = FALSE;
            size.cx = (std::min)(text.cx, defaultSize.cx);
        } else {
            size.cx = available;
        }
        size.cx = (std::max)(size.cx, m_sizeImage.cx + 4);
    }
    return size;
}

void CMFCOutlookBarPaneButton::OnDraw(CDC* dc, const CRect& rect, CMFCToolBarImages* images, BOOL horizontal,
                                      BOOL customize, BOOL highlight, BOOL, BOOL) {
    if (!dc || !dc->GetSafeHdc()) return;
    const auto* pane = m_pWndParentBar;
    const bool pressed = (m_nStyle & kPressed) != 0, checked = (m_nStyle & kChecked) != 0;
    const bool disabled = (m_nStyle & kDisabled) != 0;
    const bool hasImage = images && GetImage() >= 0;

    // The image is centered above or beside the label, inside a highlight
    // frame that also covers the extra border the visual manager asks for.
    CRect frame(rect), image(rect), label(rect);
    label.top += kImageMargin;
    bool centerLabel = false;
    if (hasImage) {
        const CSize extra = ButtonExtraBorder(), size = images->GetImageSize();
        const bool grow = extra.cx || extra.cy;
        const CSize inflate = grow ? CSize(extra.cx / 2 + 1, extra.cy / 2 + 1) : CSize(2, 2);
        const CSize shift = grow ? inflate : CSize(0, 0);
        const int x = horizontal ? rect.left + kImageMargin + shift.cx : rect.left + (rect.Width() - size.cx) / 2;
        const int y = horizontal ? rect.top + (rect.Height() - size.cy) / 2 : rect.top + kImageMargin + shift.cy;
        image = CRect(x, y, x + size.cx, y + size.cy);
        frame = image;
        frame.InflateRect(inflate.cx, inflate.cy);
        if (horizontal) {
            label = CRect(rect.left + 2 * kImageMargin + size.cx, rect.top, rect.right, rect.bottom);
            label.OffsetRect(extra.cx, 0);
            centerLabel = true;
        } else {
            label.top = rect.top + kImageMargin + size.cy + 2;
            label.OffsetRect(0, extra.cy);
        }
    }

    const ButtonState state = highlight ? CMFCVisualManager::ButtonsIsHighlighted :
        checked || pressed ? CMFCVisualManager::ButtonsIsPressed : CMFCVisualManager::ButtonsIsRegular;
    if (pane && pane->m_bDrawShadedHighlight) {
        if (highlight && !customize) ShadeRect(dc, frame);
    } else if (hasImage) {
        FillButtonInterior(dc, this, frame, state);
    }

    const bool down = pressed && highlight && !customize;
    if (hasImage)
        images->Draw(dc, image.left + down, image.top + down, GetImage(), FALSE, disabled);
    if (!customize) {
        if (checked || down) DrawButtonBorder(dc, this, frame, CMFCVisualManager::ButtonsIsPressed);
        else if (highlight || pressed) DrawButtonBorder(dc, this, frame, CMFCVisualManager::ButtonsIsHighlighted);
    }

    if (!m_bTextBelow || m_strText.IsEmpty()) return;
    COLORREF color = pane ? pane->m_clrRegText : CLR_INVALID;
    if (disabled || color == CLR_INVALID) {
        if (pane && pane->m_bmpBack.GetCount())
            color = GetGlobalColor(disabled ? GlobalColor::GrayedText : GlobalColor::WindowText);
        else
            color = ButtonTextColor(this, state);
    }
    ::SetTextColor(dc->GetSafeHdc(), color);
    const UINT format = (m_bIsWholeText ? DT_CENTER : DT_LEFT | DT_END_ELLIPSIS) | DT_WORDBREAK;
    if (centerLabel) {
        RECT bounds{0, 0, label.Width(), 0};
        ::DrawTextW(dc->GetSafeHdc(), m_strText.GetString(), m_strText.GetLength(), &bounds, format | DT_CALCRECT);
        label.top = rect.top + (rect.Height() - bounds.bottom) / 2;
    }
    ::DrawTextW(dc->GetSafeHdc(), m_strText.GetString(), m_strText.GetLength(), label, format);
}

// Symbol: ?CanBeDropped@CMFCOutlookBarPaneButton@@UEAAHPEAVCMFCToolBar@@@Z
extern "C" int MS_ABI impl__CanBeDropped_CMFCOutlookBarPaneButton__UEAAHPEAVCMFCToolBar___Z(
    CMFCOutlookBarPaneButton* button, CMFCToolBar* toolbar) {
    return button && button->CMFCOutlookBarPaneButton::CanBeDropped(toolbar);
}
// Symbol: ?CreateObject@CMFCOutlookBarPaneButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCOutlookBarPaneButton__SAPEAVCObject__XZ() {
    return new (std::nothrow) CMFCOutlookBarPaneButton;
}
// Symbol: ?OnCalculateSize@CMFCOutlookBarPaneButton@@UEAA?AUtagSIZE@@PEAVCDC@@AEBVCSize@@H@Z
extern "C" SIZE* MS_ABI impl__OnCalculateSize_CMFCOutlookBarPaneButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
    CMFCOutlookBarPaneButton* button, SIZE* result, CDC* dc, const CSize* defaultSize, int horizontal) {
    if (result) *result = button && defaultSize ?
        button->CMFCOutlookBarPaneButton::OnCalculateSize(dc, *defaultSize, horizontal) : SIZE{};
    return result;
}
// Symbol: ?OnChangeParentWnd@CMFCOutlookBarPaneButton@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCOutlookBarPaneButton__UEAAXPEAVCWnd___Z(
    CMFCOutlookBarPaneButton* button, CWnd* parent) {
    if (button) button->CMFCOutlookBarPaneButton::OnChangeParentWnd(parent);
}
// Symbol: ?OnDraw@CMFCOutlookBarPaneButton@@UEAAXPEAVCDC@@AEBVCRect@@PEAVCMFCToolBarImages@@HHHHH@Z
extern "C" void MS_ABI impl__OnDraw_CMFCOutlookBarPaneButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    CMFCOutlookBarPaneButton* button, CDC* dc, const CRect* rect, CMFCToolBarImages* images, int horizontal,
    int customize, int highlight, int drawBorder, int grayDisabled) {
    if (button && rect)
        button->CMFCOutlookBarPaneButton::OnDraw(dc, *rect, images, horizontal, customize, highlight, drawBorder,
                                                 grayDisabled);
}
// Symbol: ?SetImage@CMFCOutlookBarPaneButton@@UEAAXH@Z
extern "C" void MS_ABI impl__SetImage_CMFCOutlookBarPaneButton__UEAAXH_Z(CMFCOutlookBarPaneButton* button, int image) {
    if (button) button->CMFCOutlookBarPaneButton::SetImage(image);
}
// Symbol: ??1CMFCOutlookBarPaneButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCOutlookBarPaneButton__UEAA_XZ(CMFCOutlookBarPaneButton* button) {
    if (button) button->CMFCOutlookBarPaneButton::~CMFCOutlookBarPaneButton();
}
// Symbol: ??0CMFCOutlookBarPaneButton@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCOutlookBarPaneButton__QEAA_XZ(void* storage) {
    return storage ? new (storage) CMFCOutlookBarPaneButton : nullptr;
}
