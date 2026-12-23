// CMFCRibbonStatusBarPane — OpenMFC implementation.
// Sources: cbarcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/RibbonElementSideState.h"
#include "detail/VirtualCall.h"

namespace rs = openmfc::ribbon_side;


#include <mutex>
#include <unordered_map>

// Sibling thunks (definitions located before declaring them here).
extern "C" void MS_ABI impl__StopAnimation_CMFCRibbonStatusBarPane__QEAAXXZ(CMFCRibbonStatusBarPane* pThis);  // below
extern "C" void MS_ABI impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement* pThis);          // CMFCRibbonBaseElement.cpp
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(
    CMFCRibbonBaseElement* pThis, const CMFCRibbonBaseElement& src);                                       // CMFCRibbonBaseElement.cpp
extern "C" int MS_ABI impl__DrawRibbonText_CMFCRibbonButton__UEAAHPEAVCDC__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__IK_Z(
    CMFCRibbonButton* pThis, CDC* pDC, const CString* strText,
    const CRect* rectText, unsigned int uiDTFlags, unsigned long clrText);                                 // CMFCRibbonButton.cpp

extern "C" int MS_ABI impl__SetAnimationList_CMFCRibbonStatusBarPane__QEAAHIHK_Z(
    CMFCRibbonStatusBarPane*, UINT, int, COLORREF);
extern "C" void MS_ABI impl__SetAnimationList_CMFCRibbonStatusBarPane__QEAAXPEAUHBITMAP____HK_Z(
    CMFCRibbonStatusBarPane*, HBITMAP, int, COLORREF);
extern "C" void MS_ABI impl__AnimTimerProc_CMFCRibbonStatusBarPane__KAXPEAUHWND____I_KK_Z(
    HWND, UINT, UINT_PTR, DWORD);

static_assert(offsetof(CMFCRibbonStatusBarPane, rect) == 0xc8);
static_assert(offsetof(CMFCRibbonStatusBarPane, pRibbonBar) == 0xd8);
static_assert(offsetof(CMFCRibbonStatusBarPane, bTextAlwaysOnRight) == 0x124);
static_assert(offsetof(CMFCRibbonStatusBarPane, m_sizeTextRight) == 0x180);
static_assert(offsetof(CMFCRibbonStatusBarPane, m_szMargin) == 0x190);
static_assert(offsetof(CMFCRibbonStatusBarPane, m_hIcon) == 0x1d8);
static_assert(offsetof(CMFCRibbonStatusBarPane, m_bIsStatic) == 0x270);
static_assert(offsetof(CMFCRibbonStatusBarPane, m_nAnimTimerID) == 0x284);
static_assert(offsetof(CMFCRibbonStatusBarPane, m_AnimImages) == 0x298);
static_assert(sizeof(CMFCRibbonStatusBarPane) == 0x430);

namespace {
std::mutex g_paneAnimationsLock;
std::unordered_map<UINT_PTR, CMFCRibbonStatusBarPane*> g_paneAnimations;

CMFCRibbonStatusBarPane* ConstructPane(void* storage, UINT id, LPCWSTR text, BOOL isStatic,
                                      HICON icon, BOOL alphaBlend) {
    if (!storage) return nullptr;
    auto* pane = new (storage) CMFCRibbonStatusBarPane();
    pane->SetID(id);
    pane->SetText(text);
    auto& fields = *pane;
    fields.m_hIcon = icon;
    fields.m_bAlphaBlendIcon = alphaBlend;
    fields.m_bIsStatic = isStatic;
    return pane;
}

void RedrawPane(CMFCRibbonStatusBarPane* pane) {
    auto* bar = pane->GetTopLevelRibbonBar();
    const auto window = bar ? bar->GetSafeHwnd() : nullptr;
    if (window && ::IsWindow(window)) {
        auto rect = rs::Rect(pane);
        ::InvalidateRect(window, &rect, FALSE);
    } else rs::CallRedraw(pane);
}

bool SetStrip(CMFCRibbonStatusBarPane* pane, HBITMAP bitmap, int width, COLORREF transparent) {
    if (!pane) return false;
    impl__StopAnimation_CMFCRibbonStatusBarPane__QEAAXXZ(pane);
    auto* images = &pane->m_AnimImages;
    images->Clear();
    BITMAP bm{};
    if (!bitmap || !::GetObjectW(bitmap, sizeof bm, &bm) || width <= 0 ||
        bm.bmWidth < width || bm.bmHeight <= 0) return false;
    images->SetImageSize(SIZE{width, bm.bmHeight});
    images->SetTransparentColor(transparent);
    return images->AddImage(bitmap) >= 0 && images->GetCount() != 0;
}
}

// Symbol: ??0CMFCRibbonStatusBarPane@@QEAA@IPEB_WHPEAUHICON__@@0H@Z
extern "C" void* MS_ABI impl___0CMFCRibbonStatusBarPane__QEAA_IPEB_WHPEAUHICON____0H_Z(
    void* pThis, UINT nID, LPCWSTR text, BOOL isStatic, HICON icon, LPCWSTR almostLargeText, BOOL alphaBlend) {
    auto* pane = ConstructPane(pThis, nID, text, isStatic, icon, alphaBlend);
    if (pane && almostLargeText) pane->m_strAlmostLargeText = almostLargeText;
    return pane;
}
// Symbol: ??0CMFCRibbonStatusBarPane@@QEAA@IPEB_WIHKPEAUHICON__@@HH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonStatusBarPane__QEAA_IPEB_WIHKPEAUHICON____HH_Z(
    void* pThis, UINT nID, LPCWSTR text, UINT resource, int width, COLORREF transparent,
    HICON icon, BOOL isStatic, BOOL alphaBlend) {
    auto* pane = ConstructPane(pThis, nID, text, isStatic, icon, alphaBlend);
    if (pane) impl__SetAnimationList_CMFCRibbonStatusBarPane__QEAAHIHK_Z(pane, resource, width, transparent);
    return pane;
}
// Symbol: ??0CMFCRibbonStatusBarPane@@QEAA@IPEB_WPEAUHBITMAP__@@HKPEAUHICON__@@HH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonStatusBarPane__QEAA_IPEB_WPEAUHBITMAP____HKPEAUHICON____HH_Z(
    void* pThis, UINT nID, LPCWSTR text, HBITMAP bitmap, int width, COLORREF transparent,
    HICON icon, BOOL isStatic, BOOL alphaBlend) {
    auto* pane = ConstructPane(pThis, nID, text, isStatic, icon, alphaBlend);
    if (pane) SetStrip(pane, bitmap, width, transparent);
    return pane;
}
extern "C" void MS_ABI impl__OnCalcTextSize_CMFCRibbonStatusBarPane__MEAAXPEAVCDC___Z(CMFCRibbonStatusBarPane*, CDC*);

// Symbol: ?GetIntermediateSize@CMFCRibbonStatusBarPane@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetIntermediateSize_CMFCRibbonStatusBarPane__MEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonStatusBarPane* pane, CSize* size, CDC* dc) {
    if (!size) return nullptr;
    *size = CSize();
    if (!pane) return size;
    const auto margin = pane->m_szMargin;
    if (pane->m_AnimImages.GetCount()) {
        const auto image = pane->m_AnimImages.GetImageSize();
        *size = CSize(image.cx + 2 * margin.cx, image.cy + 2 * margin.cy);
        return size;
    }
    openmfc::detail::Virtual<98>(impl__OnCalcTextSize_CMFCRibbonStatusBarPane__MEAAXPEAVCDC___Z)(pane, dc);
    const auto text = pane->m_sizeTextRight;
    const CSize icon = pane->m_hIcon
        ? CSize(::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON)) : CSize();
    size->cx = text.cx + margin.cx + icon.cx + (icon.cx && text.cx ? 4 : 0);
    size->cy = std::max<int>(text.cy, icon.cy) + 2 * margin.cy + 4;
    return size;
}
// Symbol: ?OnCalcTextSize@CMFCRibbonStatusBarPane@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnCalcTextSize_CMFCRibbonStatusBarPane__MEAAXPEAVCDC___Z(CMFCRibbonStatusBarPane* pThis, CDC* pDC) {
    if (!pThis) return;
    const CSize right = pThis->MeasureButtonText(pDC);
    const CSize bottom = pThis->MeasureButtonText(pDC, true);
    auto& text = pThis->m_sizeTextRight;
    text = right;
    pThis->m_sizeTextBottom = bottom;
    const auto& sample = pThis->m_strAlmostLargeText;
    if (sample.IsEmpty()) return;
    SIZE measured{sample.GetLength() * 7, text.cy};
    if (pDC && pDC->GetSafeHdc())
        ::GetTextExtentPoint32W(pDC->GetSafeHdc(), sample.GetString(), sample.GetLength(), &measured);
    pThis->m_bIsTextTruncated = measured.cx < text.cx;
    text.cx = measured.cx;
}
// Symbol: ?OnDraw@CMFCRibbonStatusBarPane@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonStatusBarPane__MEAAXPEAVCDC___Z(CMFCRibbonStatusBarPane* pThis, CDC* pDC) {
    if (!pThis || !pDC || !pDC->GetSafeHdc()) return;
    auto rect = rs::Rect(pThis);
    if (::IsRectEmpty(&rect)) return;
    auto& fields = *pThis;
    auto& flags = rs::State(pThis);
    HDC hdc = pDC->GetSafeHdc();
    const int saved = ::SaveDC(hdc);
    ::IntersectClipRect(hdc, rect.left, rect.top, rect.right, rect.bottom);
    if (!fields.m_bIsStatic && (flags.bIsHighlighted || flags.bIsPressed))
        ::FillRect(hdc, &rect, ::GetSysColorBrush(flags.bIsPressed ? COLOR_3DSHADOW : COLOR_3DLIGHT));
    ::InflateRect(&rect, -fields.m_szMargin.cx, 0);
    auto* images = &fields.m_AnimImages;
    const bool animated = fields.m_nAnimationIndex >= 0 && fields.m_nAnimationIndex < images->GetCount();
    HICON icon = animated ? images->ExtractIcon(fields.m_nAnimationIndex) : fields.m_hIcon;
    if (icon) {
        const auto size = animated ? images->GetImageSize() : CSize(16, 16);
        ::DrawIconEx(hdc, rect.left, (rect.top + rect.bottom - size.cy) / 2, icon, size.cx, size.cy,
                     0, nullptr, DI_NORMAL);
        if (animated) ::DestroyIcon(icon);
        rect.left += size.cx + 4;
    }
    const auto label = pThis->GetText();
    SIZE extent{};
    ::GetTextExtentPoint32W(hdc, label.GetString(), label.GetLength(), &extent);
    fields.m_bIsTextTruncated = extent.cx > rect.right - rect.left;
    ::SetBkMode(hdc, TRANSPARENT);
    ::SetTextColor(hdc, ::GetSysColor(flags.bIsDisabled ? COLOR_GRAYTEXT : COLOR_BTNTEXT));
    const auto alignment = fields.m_nTextAlign == TA_CENTER ? DT_CENTER :
                           fields.m_nTextAlign == TA_RIGHT ? DT_RIGHT : DT_LEFT;
    ::DrawTextW(hdc, label.GetString(), label.GetLength(), &rect,
                DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX | alignment);
    if (saved) ::RestoreDC(hdc, saved);
}
// Symbol: ?OnFillBackground@CMFCRibbonStatusBarPane@@UEAAKPEAVCDC@@@Z
extern "C" unsigned long MS_ABI impl__OnFillBackground_CMFCRibbonStatusBarPane__UEAAKPEAVCDC___Z(CMFCRibbonStatusBarPane* pThis, CDC* pDC) {
    if (!pThis) return CLR_DEFAULT;
    const auto& flags = rs::State(pThis);
    auto bounds = rs::Rect(pThis);
    if (pDC && pDC->GetSafeHdc() && !pThis->m_bIsStatic && (flags.bIsHighlighted || flags.bIsPressed))
        ::FillRect(pDC->GetSafeHdc(), &bounds, ::GetSysColorBrush(flags.bIsPressed ? COLOR_3DSHADOW : COLOR_3DLIGHT));
    return ::GetSysColor(flags.bIsDisabled ? COLOR_GRAYTEXT : COLOR_BTNTEXT);
}
// Symbol: ?GetToolTipText@CMFCRibbonStatusBarPane@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetToolTipText_CMFCRibbonStatusBarPane__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonStatusBarPane* pane, CString* result) {
    if (!result) return nullptr;
    if (!pane) return new (result) CString();
    if (pane->m_bIsTextTruncated) return new (result) CString(pane->GetText());
    return new (result) CString(pane->ToolTip());
}
// Symbol: ?SetAnimationList@CMFCRibbonStatusBarPane@@QEAAHIHK@Z
extern "C" int MS_ABI impl__SetAnimationList_CMFCRibbonStatusBarPane__QEAAHIHK_Z(
    CMFCRibbonStatusBarPane* pThis, UINT resource, int width, COLORREF transparent) {
    if (!pThis || !resource) return FALSE;
    auto bitmap = static_cast<HBITMAP>(::LoadImageW(AfxGetResourceHandle(), MAKEINTRESOURCEW(resource),
                                                     IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION));
    if (!bitmap) return FALSE;
    const BOOL success = SetStrip(pThis, bitmap, width, transparent);
    ::DeleteObject(bitmap);
    return success;
}
// Symbol: ?SetAnimationList@CMFCRibbonStatusBarPane@@QEAAXPEAUHBITMAP__@@HK@Z
extern "C" void MS_ABI impl__SetAnimationList_CMFCRibbonStatusBarPane__QEAAXPEAUHBITMAP____HK_Z(
    CMFCRibbonStatusBarPane* pThis, HBITMAP bitmap, int width, COLORREF transparent) {
    SetStrip(pThis, bitmap, width, transparent);
}
// Symbol: ?StartAnimation@CMFCRibbonStatusBarPane@@QEAAXII@Z
extern "C" void MS_ABI impl__StartAnimation_CMFCRibbonStatusBarPane__QEAAXII_Z(
    CMFCRibbonStatusBarPane* pThis, UINT frameDelay, UINT duration) {
    if (!pThis) return;
    impl__StopAnimation_CMFCRibbonStatusBarPane__QEAAXXZ(pThis);
    auto& fields = *pThis;
    if (!fields.m_AnimImages.GetCount()) return;
    const UINT_PTR timer = ::SetTimer(nullptr, 0, frameDelay,
        impl__AnimTimerProc_CMFCRibbonStatusBarPane__KAXPEAUHWND____I_KK_Z);
    if (!timer) return;
    {
        std::lock_guard<std::mutex> lock(g_paneAnimationsLock);
        g_paneAnimations.emplace(timer, pThis);
    }
    fields.m_nAnimTimerID = static_cast<UINT>(timer);
    fields.m_nAnimationDuration = duration;
    fields.m_dwAnimationStartTime = ::GetTickCount();
    fields.m_nAnimationIndex = 0;
    RedrawPane(pThis);
}
// Symbol: ?StopAnimation@CMFCRibbonStatusBarPane@@QEAAXXZ
extern "C" void MS_ABI impl__StopAnimation_CMFCRibbonStatusBarPane__QEAAXXZ(CMFCRibbonStatusBarPane* pThis) {
    if (!pThis) return;
    auto& fields = *pThis;
    if (!fields.m_nAnimTimerID) return;
    ::KillTimer(nullptr, fields.m_nAnimTimerID);
    {
        std::lock_guard<std::mutex> lock(g_paneAnimationsLock);
        g_paneAnimations.erase(fields.m_nAnimTimerID);
    }
    fields.m_nAnimTimerID = 0;
    fields.m_nAnimationIndex = -1;
    fields.m_dwAnimationStartTime = fields.m_nAnimationDuration = 0;
    RedrawPane(pThis);
}
CMFCRibbonStatusBarPane::CMFCRibbonStatusBarPane() {
    bTextAlwaysOnRight = TRUE;
    m_szMargin = CSize(9, 0);
}

void CMFCRibbonStatusBarPane::SetParentRibbonBar(CMFCRibbonBar* bar) {
    CMFCRibbonButton::SetParentRibbonBar(bar);
}

CMFCRibbonStatusBarPane::~CMFCRibbonStatusBarPane() {
    impl__StopAnimation_CMFCRibbonStatusBarPane__QEAAXXZ(this);
}
// Symbol: ?AnimTimerProc@CMFCRibbonStatusBarPane@@KAXPEAUHWND__@@I_KK@Z
extern "C" void MS_ABI impl__AnimTimerProc_CMFCRibbonStatusBarPane__KAXPEAUHWND____I_KK_Z(
    HWND /*hwnd*/, UINT /*uMsg*/, UINT_PTR idEvent, DWORD dwTime) {
    CMFCRibbonStatusBarPane* pPane = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_paneAnimationsLock);
        auto it = g_paneAnimations.find(idEvent);
        if (it == g_paneAnimations.end()) return;
        pPane = it->second;
    }
    auto& f = *pPane;
    if (f.m_nAnimationDuration != 0 &&
        static_cast<UINT>(dwTime - f.m_dwAnimationStartTime) > f.m_nAnimationDuration) {
        impl__StopAnimation_CMFCRibbonStatusBarPane__QEAAXXZ(pPane);
        return;
    }
    if (++f.m_nAnimationIndex >= f.m_AnimImages.GetCount()) {
        f.m_nAnimationIndex = 0;
    }
    RedrawPane(pPane);
}

// Symbol: ?CommonInit@CMFCRibbonStatusBarPane@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonStatusBarPane__IEAAXXZ(CMFCRibbonStatusBarPane* pThis) {
    if (!pThis) return;
    pThis->m_bIsStatic = TRUE;
    pThis->m_bIsExtended = FALSE;
    pThis->bTextAlwaysOnRight = TRUE;
    pThis->m_szMargin = CSize(9, 0);
    pThis->m_bIsTextTruncated = FALSE;
    pThis->m_nTextAlign = TA_LEFT;
    pThis->m_nAnimationIndex = -1;
    pThis->m_nAnimTimerID = 0;
    pThis->m_nAnimationDuration = 0;
    pThis->m_dwAnimationStartTime = 0;
}

// CMFCRibbonStatusBarPane::CopyFrom(const CMFCRibbonBaseElement& s) -- retail
// RVA 0x127d70 (mfc140u), transcribed:
//     CMFCRibbonBaseElement::CopyFrom(s);                    // 0x10350 (direct call)
//     CMFCRibbonStatusBarPane& src = (CMFCRibbonStatusBarPane&)s;
//     m_bIsStatic = src.m_bIsStatic;                         // +0x270
//     m_bIsExtended = src.m_bIsExtended;                     // +0x274
//     m_strAlmostLargeText = src.m_strAlmostLargeText;       // +0x290, CSimpleStringT::operator=
//     m_nTextAlign = src.m_nTextAlign;                       // +0x27c
//     m_bIsTextTruncated = src.m_bIsTextTruncated;           // +0x278
//     src.m_AnimImages.CopyTo(m_AnimImages);                 // tail call 0x16f2f0
// Retail casts without checking the source's class; the side table does the
// same (an entry is created for the source if it has none).
// Symbol: ?CopyFrom@CMFCRibbonStatusBarPane@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonStatusBarPane__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonStatusBarPane* pThis, const CMFCRibbonBaseElement& src) {
    if (!pThis) return;
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(pThis, src);
    auto& d = *pThis;
    if (!rs::IsKindOf(&src, "CMFCRibbonStatusBarPane")) return;
    const auto& s = static_cast<const CMFCRibbonStatusBarPane&>(src);
    if (&d == &s) return;
    d.m_hIcon = s.m_hIcon;
    d.m_bAlphaBlendIcon = s.m_bAlphaBlendIcon;
    d.m_szMargin = s.m_szMargin;
    d.m_bIsStatic = s.m_bIsStatic;
    d.m_bIsExtended = s.m_bIsExtended;
    d.m_strAlmostLargeText = s.m_strAlmostLargeText;
    d.m_nTextAlign = s.m_nTextAlign;
    d.m_bIsTextTruncated = s.m_bIsTextTruncated;
    s.m_AnimImages.CopyTo(d.m_AnimImages);
}

// CMFCRibbonStatusBarPane::DrawRibbonText(CDC*, const CString&, CRect,
// UINT, COLORREF) -- retail RVA 0x127c70 (mfc140u), transcribed:
//     UINT uiFlags;
//     if (m_nTextAlign == TA_CENTER) uiFlags = DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS|DT_CENTER;  // 6 -> 0x8025
//     else { uiFlags = DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS;                                  // 0x8024
//            if (m_nTextAlign == TA_RIGHT) { uiFlags |= DT_RIGHT; rectText.right -= m_szMargin.cx; } } // 2 -> 0x8026, +0x190
//     return CMFCRibbonButton::DrawRibbonText(pDC, strText, rectText, uiFlags, (COLORREF)-1);   // 0xe8a30
// The caller's uiDTFlags and clrText are ignored, exactly as retail ignores
// them.  The CRect by-value argument is a pointer to a caller copy (MS x64).
// Symbol: ?DrawRibbonText@CMFCRibbonStatusBarPane@@MEAAHPEAVCDC@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@VCRect@@IK@Z
extern "C" int MS_ABI impl__DrawRibbonText_CMFCRibbonStatusBarPane__MEAAHPEAVCDC__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__IK_Z(
    CMFCRibbonStatusBarPane* pThis, CDC* pDC, const CString& strText, const CRect* pRectText,
    UINT /*uiDTFlags*/, COLORREF /*clrText*/) {
    if (!pThis || !pRectText) return 0;
    const auto& f = *pThis;
    CRect rectText = *pRectText;
    UINT uiFlags;
    if (f.m_nTextAlign == TA_CENTER) {
        uiFlags = 0x8025;
    } else {
        uiFlags = 0x8024;
        if (f.m_nTextAlign == TA_RIGHT) {
            uiFlags = 0x8026;
            rectText.right -= f.m_szMargin.cx;
        }
    }
    return impl__DrawRibbonText_CMFCRibbonButton__UEAAHPEAVCDC__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__IK_Z(
        pThis, pDC, &strText, &rectText, uiFlags, static_cast<unsigned long>(-1));
}

// CMFCRibbonStatusBarPane::OnRTLChanged(BOOL) -- retail RVA 0x128530 (mfc140u):
//     m_AnimImages.Mirror();          // add $0x298,%rcx ; jmp 0x170810
// (bIsRTL is not used).
// Symbol: ?OnRTLChanged@CMFCRibbonStatusBarPane@@MEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonStatusBarPane__MEAAXH_Z(
    CMFCRibbonStatusBarPane* pThis, BOOL /*bIsRTL*/) {
    if (!pThis) return;
    pThis->m_AnimImages.Mirror();
}
