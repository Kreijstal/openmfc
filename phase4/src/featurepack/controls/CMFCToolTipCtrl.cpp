// CMFCToolTipCtrl — OpenMFC implementation.

#define OPENMFC_APPCORE_IMPL

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <new>
#include "detail/CMemDCSupport.h"
#include "detail/CMFCToolBarImagesSupport.h"
#include "detail/VirtualCall.h"
#include "GlobalDisplayData.h"

extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" void MS_ABI impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(CDC* pThis, const RECT* rect, unsigned long topLeft, unsigned long bottomRight);
extern "C" void* MS_ABI impl___0CDrawingManager__QEAA_AEAVCDC___Z(void* pThis, void* pDC);
extern "C" void MS_ABI impl___1CDrawingManager__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__FillGradient2_CDrawingManager__QEAAXVCRect__KKH_Z(
    void* pThis, CRect* pRect, unsigned long colorStart, unsigned long colorFinish, int nAngle);
extern "C" int MS_ABI impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z(CMFCToolBar* pThis, CPoint point);
extern "C" void* impl__m_pUserImages_CMFCToolBar__1PEAVCMFCToolBarImages__EA;
extern "C" CMFCToolBarImages impl__m_MenuImages_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" CMFCToolBarImages impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A;

namespace {
using openmfc::detail::controls::Display;

constexpr SIZE kMargin{6, 4};       // between the border and the contents, and between their parts
constexpr int kLargeIcon = 32;     // a wider icon takes the second one of the fixed widths

// The font of the display data in a device context.
class SelectedFont {
public:
    SelectedFont(CDC* dc, const CFont& font) : dc_(dc->GetSafeHdc()), old_(::SelectObject(dc_, font.m_hObject)) {}
    ~SelectedFont() {
        if (old_) ::SelectObject(dc_, old_);
    }
    SelectedFont(const SelectedFont&) = delete;
    SelectedFont& operator=(const SelectedFont&) = delete;

private:
    HDC dc_;
    HGDIOBJ old_;
};

// Draws through a buffer unless the program switched CMemDC off.
class PaintBuffer {
public:
    PaintBuffer(CDC& target, CWnd* window) : target_(target) {
        impl___0CMemDC__QEAA_AEAVCDC__PEAVCWnd___Z(&buffer_, &target, window);
        if (buffer_.m_bMemDC) memory_.Attach(buffer_.m_dcMem.m_hDC);
    }
    ~PaintBuffer() {
        memory_.Detach();
        impl___1CMemDC__UEAA_XZ(&buffer_);
    }
    PaintBuffer(const PaintBuffer&) = delete;
    PaintBuffer& operator=(const PaintBuffer&) = delete;
    CDC& Target() { return buffer_.m_bMemDC ? memory_ : target_; }

private:
    openmfc::detail::cmemdc::S_Cmemdc buffer_{};
    CDC memory_;
    CDC& target_;
};

CString TextOf(const CWnd& window) {
    const int length = ::GetWindowTextLengthW(window.m_hWnd);
    CString text;
    if (length > 0) {
        ::GetWindowTextW(window.m_hWnd, text.GetBuffer(length), length + 1);
        text.ReleaseBuffer();
    }
    return text;
}

int DrawTextIn(CDC* dc, const CString& text, CRect& rect, UINT format) {
    return ::DrawTextW(dc->GetSafeHdc(), text, text.GetLength(), rect, format);
}

COLORREF ColorOr(COLORREF color, int systemColor) { return color == CLR_INVALID ? ::GetSysColor(systemColor) : color; }

// The images that a toolbar draws for one of its buttons. The small ones of menus come first.
CMFCToolBarImages* ImagesOf(CMFCToolBar& bar, const CMFCToolBarButton& button) {
    auto* user = static_cast<CMFCToolBarImages*>(impl__m_pUserImages_CMFCToolBar__1PEAVCMFCToolBarImages__EA);
    if (button.m_bUserButton && user) return user;
    CMFCToolBarImages& menu = bar.m_bLocked ? bar.m_MenuImagesLocked : impl__m_MenuImages_CMFCToolBar__1VCMFCToolBarImages__A;
    if (menu.GetCount() > 0) return &menu;
    return bar.m_bLocked ? &bar.m_ImagesLocked : &impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A;
}

// Moves a tooltip that would leave the screen or hide the pointer. True if the position changed.
bool KeepOnScreen(CRect& rect, bool placedByProgram) {
    POINT pointer;
    MONITORINFO monitor{sizeof(monitor)};
    if (!::GetCursorPos(&pointer) ||
        !::GetMonitorInfoW(::MonitorFromPoint(pointer, MONITOR_DEFAULTTONEAREST), &monitor)) return false;
    const RECT& screen = monitor.rcWork;
    constexpr int border = 2;
    const CSize size = rect.Size();
    CPoint origin(rect.left, rect.top);
    const bool tooLow = rect.bottom + border > screen.bottom ||
                        pointer.y + ::GetSystemMetrics(SM_CYCURSOR) + size.cy > screen.bottom;
    const bool tooWide = rect.right + border > screen.right;
    // Above or beside the pointer there is always room.
    if (tooLow) origin.y = pointer.y - size.cy - 1;
    if (tooWide) origin.x = (tooLow || placedByProgram ? pointer.x : screen.right) - size.cx - 1;
    rect = CRect(origin, size);
    return tooLow || tooWide;
}
}

IMPLEMENT_DYNCREATE(CMFCToolTipCtrl, CToolTipCtrl)

static_assert(sizeof(CMFCToolTipCtrl) == 424, "size of CMFCToolTipCtrl, as its runtime class says");

CMFCToolTipCtrl::CMFCToolTipCtrl(CMFCToolTipInfo* params) : m_Params(params ? *params : CMFCToolTipInfo{}) {}

CMFCToolTipCtrl::~CMFCToolTipCtrl() = default;

BOOL CMFCToolTipCtrl::Create(CWnd* parent, DWORD style) { return CToolTipCtrl::Create(parent, style); }

// Symbol: ??0CMFCToolTipCtrl@@QEAA@PEAVCMFCToolTipInfo@@@Z
extern "C" void* MS_ABI impl___0CMFCToolTipCtrl__QEAA_PEAVCMFCToolTipInfo___Z(void* storage, CMFCToolTipInfo* params) {
    return storage ? new (storage) CMFCToolTipCtrl(params) : nullptr;
}

// Symbol: ??1CMFCToolTipCtrl@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCToolTipCtrl__UEAA_XZ(CMFCToolTipCtrl* tooltip) {
    if (tooltip) tooltip->CMFCToolTipCtrl::~CMFCToolTipCtrl();
}

// Symbol: ?CreateObject@CMFCToolTipCtrl@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCToolTipCtrl__SAPEAVCObject__XZ() {
    return CMFCToolTipCtrl::CreateObject();
}

// Symbol: ?GetThisClass@CMFCToolTipCtrl@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolTipCtrl__SAPEAUCRuntimeClass__XZ() {
    return CMFCToolTipCtrl::GetThisClass();
}

// Symbol: ?GetRuntimeClass@CMFCToolTipCtrl@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCToolTipCtrl__UEBAPEAUCRuntimeClass__XZ(
        const CMFCToolTipCtrl*) {
    return CMFCToolTipCtrl::GetThisClass();
}

void CMFCToolTipCtrl::SetParams(CMFCToolTipInfo* params) {
    m_Params = params ? *params : CMFCToolTipInfo{};
}

// Symbol: ?SetParams@CMFCToolTipCtrl@@QEAAXPEAVCMFCToolTipInfo@@@Z
extern "C" void MS_ABI impl__SetParams_CMFCToolTipCtrl__QEAAXPEAVCMFCToolTipInfo___Z(
        CMFCToolTipCtrl* tooltip, CMFCToolTipInfo* params) {
    if (tooltip) tooltip->SetParams(params);
}

// Symbol: ?SetLocation@CMFCToolTipCtrl@@QEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__SetLocation_CMFCToolTipCtrl__QEAAXVCPoint___Z(
        CMFCToolTipCtrl* tooltip, CPoint location) {
    if (tooltip) tooltip->SetLocation(location);
}

// Symbol: ?SetHotRibbonButton@CMFCToolTipCtrl@@QEAAXPEAVCMFCRibbonButton@@@Z
extern "C" void MS_ABI impl__SetHotRibbonButton_CMFCToolTipCtrl__QEAAXPEAVCMFCRibbonButton___Z(
        CMFCToolTipCtrl* tooltip, CMFCRibbonButton* button) {
    if (tooltip) tooltip->SetHotRibbonButton(button);
}

void CMFCToolTipCtrl::SetDescription(const CString description) { m_strDescription = description; }

// Symbol: ?SetDescription@CMFCToolTipCtrl@@UEAAXV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__SetDescription_CMFCToolTipCtrl__UEAAXV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        CMFCToolTipCtrl* tooltip, CString* description) {
    if (!description) return;
    const CString text = *description;
    description->~CString();   // passed by value
    if (tooltip) tooltip->CMFCToolTipCtrl::SetDescription(text);
}

void CMFCToolTipCtrl::GetHotButton() {
    m_pHotButton = nullptr;
    m_pToolBarImages = nullptr;
    if (!m_pToolBar || !m_pToolBar->GetSafeHwnd()) return;
    POINT point;
    if (!::GetCursorPos(&point)) return;
    ::ScreenToClient(m_pToolBar->m_hWnd, &point);
    const int index = openmfc::detail::Virtual<230>(impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z)(m_pToolBar, CPoint(point.x, point.y));
    if (index < 0 || index >= m_pToolBar->GetCount()) return;
    m_pHotButton = m_pToolBar->GetButton(index);
    if (m_pHotButton) m_pToolBarImages = ImagesOf(*m_pToolBar, *m_pHotButton);
}

// Symbol: ?GetHotButton@CMFCToolTipCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__GetHotButton_CMFCToolTipCtrl__IEAAXXZ(CMFCToolTipCtrl* tooltip) {
    if (tooltip) tooltip->GetHotButton();
}

int CMFCToolTipCtrl::GetFixedWidth() {
    return m_sizeImage.cx > kLargeIcon ? m_nFixedWidthWithImage : m_nFixedWidthRegular;
}

// Symbol: ?GetFixedWidth@CMFCToolTipCtrl@@IEAAHXZ
extern "C" int MS_ABI impl__GetFixedWidth_CMFCToolTipCtrl__IEAAHXZ(CMFCToolTipCtrl* tooltip) {
    return tooltip ? tooltip->GetFixedWidth() : 0;
}

CSize CMFCToolTipCtrl::GetIconSize() {
    if (m_pRibbonButton) {
        if (!m_pRibbonButton->IsDrawTooltipImage()) return CSize(0, 0);
        const bool large = m_pRibbonButton->m_bIsLargeImage || m_pRibbonButton->IsLargeImage();
        const auto type = large ? CMFCRibbonBaseElement::RibbonImageLarge : CMFCRibbonBaseElement::RibbonImageSmall;
        m_nRibbonImageType = type;
        const bool hasImage = m_pRibbonButton->GetImageIndex(large) >= 0 || m_pRibbonButton->GetIcon(large);
        return hasImage ? m_pRibbonButton->GetImageSize(type) : CSize(0, 0);
    }
    if (!m_pHotButton || !m_pToolBarImages || m_pHotButton->GetImage() < 0) return CSize(0, 0);
    return m_pToolBarImages->GetImageSize();
}

// Symbol: ?GetIconSize@CMFCToolTipCtrl@@UEAA?AVCSize@@XZ
extern "C" CSize* MS_ABI impl__GetIconSize_CMFCToolTipCtrl__UEAA_AVCSize__XZ(CMFCToolTipCtrl* tooltip, CSize* result) {
    if (result) *result = tooltip ? tooltip->CMFCToolTipCtrl::GetIconSize() : CSize(0, 0);
    return result;
}

int CMFCToolTipCtrl::OnCreate(CREATESTRUCTW* create) {
    if (impl__Default_CWnd__IEAA_JXZ(this) == -1) return -1;
    // OnDrawBorder draws the frame, and the control that of a balloon.
    LONG_PTR style = ::GetWindowLongPtrW(m_hWnd, GWL_STYLE) & ~LONG_PTR{WS_BORDER};
    if (m_Params.m_bBalloonTooltip) style |= TTS_BALLOON;
    ::SetWindowLongPtrW(m_hWnd, GWL_STYLE, style);
    auto* owner = create ? static_cast<CWnd*>(CWnd::FromHandlePermanent(create->hwndParent)) : nullptr;
    m_pToolBar = owner && owner->IsKindOf(RUNTIME_CLASS(CMFCToolBar)) ? static_cast<CMFCToolBar*>(owner) : nullptr;
    return 0;
}

// Symbol: ?OnCreate@CMFCToolTipCtrl@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCToolTipCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(CMFCToolTipCtrl* tooltip, CREATESTRUCTW* create) {
    return tooltip ? tooltip->OnCreate(create) : -1;
}

BOOL CMFCToolTipCtrl::OnEraseBkgnd(CDC* pDC) {
    CRect client;
    GetClientRect(client);
    COLORREF unused = 0;
    OnFillBackground(pDC, client, unused, unused);
    return TRUE;
}

// Symbol: ?OnEraseBkgnd@CMFCToolTipCtrl@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCToolTipCtrl__IEAAHPEAVCDC___Z(CMFCToolTipCtrl* tooltip, CDC* dc) {
    return tooltip ? tooltip->OnEraseBkgnd(dc) : TRUE;
}

void CMFCToolTipCtrl::OnFillBackground(CDC* pDC, CRect rect, COLORREF& text, COLORREF& line) {
    if (!pDC) return;
    if (m_Params.m_clrFill == CLR_INVALID) {
        CMFCVisualManager::GetInstance()->OnFillToolTip(pDC, this, rect, text, line);
    } else if (m_Params.m_clrFillGradient == CLR_INVALID) {
        const HBRUSH brush = ::CreateSolidBrush(m_Params.m_clrFill);
        ::FillRect(pDC->GetSafeHdc(), rect, brush);
        ::DeleteObject(brush);
    } else {
        constexpr int vertical = 90;
        alignas(void*) unsigned char manager[64];
        impl___0CDrawingManager__QEAA_AEAVCDC___Z(manager, pDC);
        impl__FillGradient2_CDrawingManager__QEAAXVCRect__KKH_Z(manager, &rect, m_Params.m_clrFillGradient, m_Params.m_clrFill,
                                                                m_Params.m_nGradientAngle == -1 ? vertical : m_Params.m_nGradientAngle);
        impl___1CDrawingManager__UEAA_XZ(manager);
    }
}

// Symbol: ?OnFillBackground@CMFCToolTipCtrl@@UEAAXPEAVCDC@@VCRect@@AEAK2@Z
extern "C" void MS_ABI impl__OnFillBackground_CMFCToolTipCtrl__UEAAXPEAVCDC__VCRect__AEAK2_Z(
        CMFCToolTipCtrl* tooltip, CDC* dc, CRect rect, COLORREF* text, COLORREF* line) {
    if (tooltip && text && line) tooltip->CMFCToolTipCtrl::OnFillBackground(dc, rect, *text, *line);
}

void CMFCToolTipCtrl::OnDrawBorder(CDC* pDC, CRect rect, COLORREF clrLine) {
    if (pDC) impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(pDC, rect, clrLine, clrLine);
}

// Symbol: ?OnDrawBorder@CMFCToolTipCtrl@@UEAAXPEAVCDC@@VCRect@@K@Z
extern "C" void MS_ABI impl__OnDrawBorder_CMFCToolTipCtrl__UEAAXPEAVCDC__VCRect__K_Z(CMFCToolTipCtrl* tooltip, CDC* dc, CRect rect, COLORREF line) {
    if (tooltip) tooltip->CMFCToolTipCtrl::OnDrawBorder(dc, rect, line);
}

BOOL CMFCToolTipCtrl::OnDrawIcon(CDC* pDC, CRect rectImage) {
    if (m_pRibbonButton) {
        m_pRibbonButton->DrawImage(pDC, static_cast<CMFCRibbonBaseElement::RibbonImageType>(m_nRibbonImageType), rectImage);
        return TRUE;
    }
    if (!m_pHotButton || !m_pToolBarImages) return FALSE;
    const CSize size = m_pToolBarImages->GetImageSize();
    tagAFXDrawState drawing{};
    if (!m_pToolBarImages->PrepareDrawImage(drawing)) return FALSE;
    m_pToolBarImages->Draw(pDC, rectImage.left + (rectImage.Width() - size.cx) / 2,
                           rectImage.top + (rectImage.Height() - size.cy) / 2, m_pHotButton->GetImage());
    m_pToolBarImages->EndDrawImage(drawing);
    return TRUE;
}

// Symbol: ?OnDrawIcon@CMFCToolTipCtrl@@UEAAHPEAVCDC@@VCRect@@@Z
extern "C" int MS_ABI impl__OnDrawIcon_CMFCToolTipCtrl__UEAAHPEAVCDC__VCRect___Z(CMFCToolTipCtrl* tooltip, CDC* dc, CRect rect) {
    return tooltip && tooltip->CMFCToolTipCtrl::OnDrawIcon(dc, rect);
}

CSize CMFCToolTipCtrl::OnDrawLabel(CDC* pDC, CRect rect, BOOL bCalcOnly) {
    if (!pDC) return CSize(0, 0);
    const CString text = TextOf(*this);
    const bool heading = m_Params.m_bDrawDescription && !m_strDescription.IsEmpty();
    const SelectedFont font(pDC, heading && m_Params.m_bBoldLabel ? Display().fontBold : Display().fontTooltip);
    UINT format = DT_NOCLIP;
    if (bCalcOnly) {
        if (text.IsEmpty()) return CSize(0, 0);
        format = DT_CALCRECT | DT_NOPREFIX;
    } else if (!heading) {
        format = text.Find(L'\n') < 0 ? DT_SINGLELINE | DT_VCENTER | DT_NOCLIP : 0;
    }
    const int height = DrawTextIn(pDC, text, rect, format);
    return CSize(rect.Width(), height);
}

// Symbol: ?OnDrawLabel@CMFCToolTipCtrl@@UEAA?AVCSize@@PEAVCDC@@VCRect@@H@Z
extern "C" CSize* MS_ABI impl__OnDrawLabel_CMFCToolTipCtrl__UEAA_AVCSize__PEAVCDC__VCRect__H_Z(
        CMFCToolTipCtrl* tooltip, CSize* result, CDC* dc, CRect rect, BOOL calculate) {
    if (result) *result = tooltip ? tooltip->CMFCToolTipCtrl::OnDrawLabel(dc, rect, calculate) : CSize(0, 0);
    return result;
}

CSize CMFCToolTipCtrl::OnDrawDescription(CDC* pDC, CRect rect, BOOL bCalcOnly) {
    if (!pDC || !m_Params.m_bDrawDescription) return CSize(0, 0);
    const SelectedFont font(pDC, Display().fontTooltip);
    int width = GetFixedWidth();
    if (width <= 0) width = m_Params.m_nMaxDescrWidth;
    else if (m_sizeImage.cx > 0) width -= m_sizeImage.cx + kMargin.cx;
    rect.right = rect.left + width;
    const int height = DrawTextIn(pDC, m_strDescription, rect, DT_WORDBREAK | (bCalcOnly ? DT_CALCRECT : DT_NOCLIP));
    return CSize(rect.Width(), height);
}

// Symbol: ?OnDrawDescription@CMFCToolTipCtrl@@UEAA?AVCSize@@PEAVCDC@@VCRect@@H@Z
extern "C" CSize* MS_ABI impl__OnDrawDescription_CMFCToolTipCtrl__UEAA_AVCSize__PEAVCDC__VCRect__H_Z(
        CMFCToolTipCtrl* tooltip, CSize* result, CDC* dc, CRect rect, BOOL calculate) {
    if (result) *result = tooltip ? tooltip->CMFCToolTipCtrl::OnDrawDescription(dc, rect, calculate) : CSize(0, 0);
    return result;
}

void CMFCToolTipCtrl::OnDrawSeparator(CDC* pDC, int x1, int x2, int y) {
    // In the color of the border: painting has selected its pen.
    if (!pDC) return;
    ::MoveToEx(pDC->GetSafeHdc(), x1, y, nullptr);
    ::LineTo(pDC->GetSafeHdc(), x2, y);
}

// Symbol: ?OnDrawSeparator@CMFCToolTipCtrl@@UEAAXPEAVCDC@@HHH@Z
extern "C" void MS_ABI impl__OnDrawSeparator_CMFCToolTipCtrl__UEAAXPEAVCDC__HHH_Z(CMFCToolTipCtrl* tooltip, CDC* dc, int x1, int x2, int y) {
    if (tooltip) tooltip->CMFCToolTipCtrl::OnDrawSeparator(dc, x1, x2, y);
}

void CMFCToolTipCtrl::DrawTooltip(CDC& dc) {
    CRect rect;
    GetClientRect(rect);
    COLORREF text = ColorOr(m_Params.m_clrText, COLOR_INFOTEXT);
    COLORREF line = ColorOr(m_Params.m_clrBorder, COLOR_INFOTEXT);
    OnFillBackground(&dc, rect, text, line);

    const HPEN pen = ::CreatePen(PS_SOLID, 1, line);
    const HGDIOBJ previousPen = ::SelectObject(dc.GetSafeHdc(), pen);
    OnDrawBorder(&dc, rect, line);

    CRect margin(0, 0, 0, 0);
    ::SendMessageW(m_hWnd, TTM_GETMARGIN, 0, reinterpret_cast<LPARAM>(static_cast<RECT*>(margin)));
    rect = CRect(rect.left + margin.left + m_ptMargin.x, rect.top + margin.top + m_ptMargin.y,
                 rect.right - margin.right - m_ptMargin.x, rect.bottom - margin.bottom - m_ptMargin.y);
    const COLORREF previousText = ::SetTextColor(dc.GetSafeHdc(), text);
    const int previousMode = ::SetBkMode(dc.GetSafeHdc(), TRANSPARENT);
    if (m_Params.m_bDrawIcon && m_sizeImage.cx > 0 && m_sizeImage.cy > 0) {
        OnDrawIcon(&dc, CRect(rect.TopLeft(), m_sizeImage));
        rect.left += m_sizeImage.cx + m_ptMargin.x;
    }
    const CSize label = OnDrawLabel(&dc, rect, FALSE);
    if (m_Params.m_bDrawDescription && !m_strDescription.IsEmpty()) {
        rect.top += label.cy + m_ptMargin.y;
        if (m_Params.m_bDrawSeparator) OnDrawSeparator(&dc, rect.left, rect.right, rect.top);
        rect.top += m_ptMargin.y / 2;
        OnDrawDescription(&dc, rect, FALSE);
    }
    ::SetBkMode(dc.GetSafeHdc(), previousMode);
    ::SetTextColor(dc.GetSafeHdc(), previousText);
    ::SelectObject(dc.GetSafeHdc(), previousPen);
    ::DeleteObject(pen);
}

void CMFCToolTipCtrl::OnPaint() {
    // The control knows the shape of balloons.
    if (m_Params.m_bBalloonTooltip) {
        impl__Default_CWnd__IEAA_JXZ(this);
        return;
    }
    PAINTSTRUCT paint{};
    CDC dc;
    dc.Attach(::BeginPaint(m_hWnd, &paint));
    {
        PaintBuffer buffer(dc, this);
        DrawTooltip(buffer.Target());
    }
    dc.Detach();
    ::EndPaint(m_hWnd, &paint);
}

// Symbol: ?OnPaint@CMFCToolTipCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCToolTipCtrl__IEAAXXZ(CMFCToolTipCtrl* tooltip) {
    if (tooltip) tooltip->OnPaint();
}

void CMFCToolTipCtrl::OnPop(NMHDR*, LRESULT* pResult) {
    // Everything here belonged to the tool that was shown.
    m_pHotButton = nullptr;
    m_pToolBarImages = nullptr;
    m_pRibbonButton = nullptr;
    m_nRibbonImageType = 0;
    m_strDescription.Empty();
    if (pResult) *pResult = 0;
}

// Symbol: ?OnPop@CMFCToolTipCtrl@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnPop_CMFCToolTipCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(CMFCToolTipCtrl* tooltip, NMHDR* notification, LRESULT* result) {
    if (tooltip) tooltip->OnPop(notification, result);
    else if (result) *result = 0;
}

void CMFCToolTipCtrl::OnShow(NMHDR*, LRESULT* pResult) {
    if (pResult) *pResult = 0;
    if (m_Params.m_bBalloonTooltip) return;
    if (m_Params.m_bVislManagerTheme) {
        CMFCToolTipInfo params;
        if (CMFCVisualManager::GetInstance()->GetToolTipInfo(params, UINT(-1))) {
            m_Params = params;
            m_Params.m_bVislManagerTheme = TRUE;
        }
    }

    m_ptMargin = CPoint(kMargin.cx, kMargin.cy);
    if (!m_pRibbonButton) GetHotButton();
    m_sizeImage = m_Params.m_bDrawIcon ? GetIconSize() : CSize(0, 0);

    CRect client;
    GetClientRect(client);
    CDC dc;
    dc.Attach(::GetDC(m_hWnd));
    CSize size = OnDrawLabel(&dc, client, TRUE);
    const bool described = m_Params.m_bDrawDescription && !m_strDescription.IsEmpty();
    if (described) {
        const CSize description = OnDrawDescription(&dc, client, TRUE);
        size.cx = std::max<LONG>(size.cx, description.cx);
        size.cy += description.cy + 2 * m_ptMargin.y;
    }
    ::ReleaseDC(m_hWnd, dc.Detach());
    if (m_sizeImage.cx > 0 && m_sizeImage.cy > 0) {
        size.cx += m_sizeImage.cx + m_ptMargin.x;
        size.cy = std::max<LONG>(size.cy, m_sizeImage.cy);
    }
    size.cx += 2 * m_ptMargin.x;
    size.cy += 2 * m_ptMargin.y;
    if (described) size.cx = std::max<LONG>(size.cx, GetFixedWidth());

    const bool placed = m_ptLocation.x != -1 || m_ptLocation.y != -1;
    CRect window;
    GetWindowRect(window);
    CRect rect(placed ? m_ptLocation : window.TopLeft(), size);
    const bool moved = KeepOnScreen(rect, placed) || placed;
    ::SetWindowPos(m_hWnd, nullptr, moved ? rect.left : -1, moved ? rect.top : -1, size.cx, size.cy,
                   SWP_NOZORDER | SWP_NOACTIVATE | (moved ? 0 : SWP_NOMOVE));
    ::SetWindowPos(m_hWnd, nullptr, -1, -1, -1, -1, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    // The control must not move the window back.
    if (moved && pResult) *pResult = TRUE;
}

// Symbol: ?OnShow@CMFCToolTipCtrl@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnShow_CMFCToolTipCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(CMFCToolTipCtrl* tooltip, NMHDR* notification, LRESULT* result) {
    if (tooltip) tooltip->OnShow(notification, result);
}
