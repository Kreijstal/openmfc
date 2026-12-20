// CMFCRibbonStatusBarPane — OpenMFC implementation.
// Sources: cbarcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/RibbonStatusPaneFields.h"
#include "detail/RibbonElementSideState.h"

namespace rs = openmfc::ribbon_side;
using openmfc::ribbon_status_pane::FieldsOf;

#include <mutex>
#include <unordered_map>

// Sibling thunks (definitions located before declaring them here).
extern "C" void MS_ABI impl__StopAnimation_CMFCRibbonStatusBarPane__QEAAXXZ(CMFCRibbonStatusBarPane* pThis);  // below
extern "C" void MS_ABI impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement* pThis);          // CMFCRibbonBaseElement.cpp
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(
    CMFCRibbonBaseElement* pThis, const CMFCRibbonBaseElement& src);                                       // CMFCRibbonBaseElement.cpp
extern "C" int MS_ABI impl__CopyTo_CMFCToolBarImages__QEAAHAEAV1__Z(
    CMFCToolBarImages* pThis, CMFCToolBarImages* pDst);                                                    // toolbar/CMFCToolBarImages.cpp
extern "C" int MS_ABI impl__Mirror_CMFCToolBarImages__QEAAHXZ(CMFCToolBarImages* pThis);                  // toolbar/CMFCToolBarImages.cpp
extern "C" int MS_ABI impl__DrawRibbonText_CMFCRibbonButton__UEAAHPEAVCDC__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__IK_Z(
    CMFCRibbonButton* pThis, CDC* pDC, const CString* strText,
    const CRect* rectText, unsigned int uiDTFlags, unsigned long clrText);                                 // CMFCRibbonButton.cpp

extern "C" int MS_ABI impl__SetAnimationList_CMFCRibbonStatusBarPane__QEAAHIHK_Z(
    CMFCRibbonStatusBarPane*, UINT, int, COLORREF);
extern "C" void MS_ABI impl__SetAnimationList_CMFCRibbonStatusBarPane__QEAAXPEAUHBITMAP____HK_Z(
    CMFCRibbonStatusBarPane*, HBITMAP, int, COLORREF);
extern "C" void MS_ABI impl__AnimTimerProc_CMFCRibbonStatusBarPane__KAXPEAUHWND____I_KK_Z(
    HWND, UINT, UINT_PTR, DWORD);

namespace {
std::mutex g_paneAnimationsLock;
std::unordered_map<UINT_PTR, CMFCRibbonStatusBarPane*> g_paneAnimations;

CMFCRibbonStatusBarPane* ConstructPane(void* storage, UINT id, LPCWSTR text, BOOL isStatic,
                                      HICON icon, BOOL alphaBlend) {
    if (!storage) return nullptr;
    auto* pane = new (storage) CMFCRibbonStatusBarPane();
    pane->SetID(id);
    pane->SetText(text);
    auto& fields = FieldsOf(pane);
    fields.icon = icon;
    fields.alphaBlend = alphaBlend;
    fields.bIsStatic = isStatic;
    return pane;
}

void RedrawPane(CMFCRibbonStatusBarPane* pane) {
    const auto window = FieldsOf(pane).parent;
    if (window && ::IsWindow(window)) {
        auto rect = rs::Rect(pane);
        ::InvalidateRect(window, &rect, FALSE);
    } else rs::CallRedraw(pane);
}

bool SetStrip(CMFCRibbonStatusBarPane* pane, HBITMAP bitmap, int width, COLORREF transparent) {
    if (!pane) return false;
    impl__StopAnimation_CMFCRibbonStatusBarPane__QEAAXXZ(pane);
    auto* images = FieldsOf(pane).animImages->Get();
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
    if (pane && almostLargeText) FieldsOf(pane).strAlmostLargeText = almostLargeText;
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
// Symbol: ?GetIntermediateSize@CMFCRibbonStatusBarPane@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetIntermediateSize_CMFCRibbonStatusBarPane__MEAA_AVCSize__PEAVCDC___Z(
    const CMFCRibbonStatusBarPane* pane, CSize* size, CDC* dc) {
    if (!size) return nullptr;
    *size = CSize();
    if (!pane) return size;
    const auto& fields = FieldsOf(pane);
    const auto label = fields.strAlmostLargeText.IsEmpty() ? pane->GetText() : fields.strAlmostLargeText;
    SIZE extent{label.GetLength() * 7, 16};
    if (dc && dc->GetSafeHdc() && !label.IsEmpty())
        ::GetTextExtentPoint32W(dc->GetSafeHdc(), label.GetString(), label.GetLength(), &extent);
    CSize image;
    if (fields.animImages->Get()->GetCount()) image = fields.animImages->Get()->GetImageSize();
    else if (fields.icon) image = CSize(::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON));
    size->cx = extent.cx + 2 * fields.cxMargin + image.cx + (image.cx && extent.cx ? 4 : 0);
    size->cy = std::max<int>(extent.cy, image.cy) + 4;
    return size;
}
// Symbol: ?OnCalcTextSize@CMFCRibbonStatusBarPane@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnCalcTextSize_CMFCRibbonStatusBarPane__MEAAXPEAVCDC___Z(CMFCRibbonStatusBarPane* pThis, CDC* pDC) {
    if (!pThis) return;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    g_ribbonTextSizeById[pThis] = MeasureRibbonText(pThis, pDC);
}
// Symbol: ?OnDraw@CMFCRibbonStatusBarPane@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonStatusBarPane__MEAAXPEAVCDC___Z(CMFCRibbonStatusBarPane* pThis, CDC* pDC) {
    if (!pThis || !pDC || !pDC->GetSafeHdc()) return;
    auto rect = rs::Rect(pThis);
    if (::IsRectEmpty(&rect)) return;
    auto& fields = FieldsOf(pThis);
    auto& flags = rs::State(pThis);
    HDC hdc = pDC->GetSafeHdc();
    const int saved = ::SaveDC(hdc);
    ::IntersectClipRect(hdc, rect.left, rect.top, rect.right, rect.bottom);
    if (!fields.bIsStatic && (flags.bIsHighlighted || flags.bIsPressed))
        ::FillRect(hdc, &rect, ::GetSysColorBrush(flags.bIsPressed ? COLOR_3DSHADOW : COLOR_3DLIGHT));
    ::InflateRect(&rect, -fields.cxMargin, 0);
    auto* images = fields.animImages->Get();
    const bool animated = fields.nAnimationIndex >= 0 && fields.nAnimationIndex < images->GetCount();
    HICON icon = animated ? images->ExtractIcon(fields.nAnimationIndex) : fields.icon;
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
    fields.bIsTextTruncated = extent.cx > rect.right - rect.left;
    ::SetBkMode(hdc, TRANSPARENT);
    ::SetTextColor(hdc, ::GetSysColor(flags.bIsDisabled ? COLOR_GRAYTEXT : COLOR_BTNTEXT));
    const auto alignment = fields.nTextAlign == TA_CENTER ? DT_CENTER :
                           fields.nTextAlign == TA_RIGHT ? DT_RIGHT : DT_LEFT;
    ::DrawTextW(hdc, label.GetString(), label.GetLength(), &rect,
                DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX | alignment);
    if (saved) ::RestoreDC(hdc, saved);
}
// Symbol: ?OnFillBackground@CMFCRibbonStatusBarPane@@UEAAKPEAVCDC@@@Z
extern "C" unsigned long MS_ABI impl__OnFillBackground_CMFCRibbonStatusBarPane__UEAAKPEAVCDC___Z(CMFCRibbonStatusBarPane* pThis, CDC* pDC) {
    if (!pThis) return CLR_DEFAULT;
    const auto& flags = rs::State(pThis);
    auto bounds = rs::Rect(pThis);
    if (pDC && pDC->GetSafeHdc() && !FieldsOf(pThis).bIsStatic && (flags.bIsHighlighted || flags.bIsPressed))
        ::FillRect(pDC->GetSafeHdc(), &bounds, ::GetSysColorBrush(flags.bIsPressed ? COLOR_3DSHADOW : COLOR_3DLIGHT));
    return ::GetSysColor(flags.bIsDisabled ? COLOR_GRAYTEXT : COLOR_BTNTEXT);
}
// Symbol: ?GetToolTipText@CMFCRibbonStatusBarPane@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetToolTipText_CMFCRibbonStatusBarPane__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonStatusBarPane* pane, CString* result) {
    if (!result) return nullptr;
    if (!pane) return new (result) CString();
    if (FieldsOf(pane).bIsTextTruncated) return new (result) CString(pane->GetText());
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    auto it = g_ribbonToolTips.find(RibbonElementID(pane));
    return it != g_ribbonToolTips.end() ? new (result) CString(it->second.c_str()) : new (result) CString();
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
    auto& fields = FieldsOf(pThis);
    if (!fields.animImages->Get()->GetCount()) return;
    const UINT_PTR timer = ::SetTimer(nullptr, 0, frameDelay,
        impl__AnimTimerProc_CMFCRibbonStatusBarPane__KAXPEAUHWND____I_KK_Z);
    if (!timer) return;
    {
        std::lock_guard<std::mutex> lock(g_paneAnimationsLock);
        g_paneAnimations.emplace(timer, pThis);
    }
    fields.nAnimTimerID = timer;
    fields.nAnimationDuration = duration;
    fields.dwAnimationStartTime = ::GetTickCount();
    fields.nAnimationIndex = 0;
    RedrawPane(pThis);
}
// Symbol: ?StopAnimation@CMFCRibbonStatusBarPane@@QEAAXXZ
extern "C" void MS_ABI impl__StopAnimation_CMFCRibbonStatusBarPane__QEAAXXZ(CMFCRibbonStatusBarPane* pThis) {
    if (!pThis) return;
    auto& fields = FieldsOf(pThis);
    if (!fields.nAnimTimerID) return;
    ::KillTimer(nullptr, fields.nAnimTimerID);
    {
        std::lock_guard<std::mutex> lock(g_paneAnimationsLock);
        g_paneAnimations.erase(fields.nAnimTimerID);
    }
    fields.nAnimTimerID = 0;
    fields.nAnimationIndex = -1;
    fields.dwAnimationStartTime = fields.nAnimationDuration = 0;
    RedrawPane(pThis);
}
CMFCRibbonStatusBarPane::CMFCRibbonStatusBarPane() { memset(_pad, 0, sizeof(_pad)); }
CMFCRibbonStatusBarPane::~CMFCRibbonStatusBarPane() {
    impl__StopAnimation_CMFCRibbonStatusBarPane__QEAAXXZ(this);
    openmfc::ribbon_status_pane::ErasePaneFields(this);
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
    auto& f = openmfc::ribbon_status_pane::FieldsOf(pPane);
    if (f.nAnimationDuration != 0 &&
        static_cast<UINT>(dwTime - f.dwAnimationStartTime) > f.nAnimationDuration) {
        impl__StopAnimation_CMFCRibbonStatusBarPane__QEAAXXZ(pPane);
        return;
    }
    if (++f.nAnimationIndex >= f.animImages->Get()->GetCount()) {
        f.nAnimationIndex = 0;
    }
    RedrawPane(pPane);
}

// CMFCRibbonStatusBarPane::CommonInit() -- retail RVA 0x127ab0 (mfc140u):
//     m_bIsStatic = TRUE; m_bIsExtended = FALSE;            // movq $1,0x270
//     m_szMargin = CSize(9, 0);                             // movq $9,0x190
//     m_bIsTextTruncated = FALSE; m_nTextAlign = TA_LEFT;   // mov %rdx,0x278
//     m_nAnimTimerID = 0; m_nAnimationIndex = -1;           // 0x284 / 0x280
//     m_bTextAlwaysOnRight = TRUE;                          // +0x124 (base element)
//     m_nAnimationDuration = 0; m_dwAnimationStartTime = 0; // mov %rdx,0x288
// The pane's own members are reset in the side table.  Deviation:
// CMFCRibbonBaseElement::m_bTextAlwaysOnRight (+0x124) is not a member of the
// clean-room base element, so that one store is not made.
// Symbol: ?CommonInit@CMFCRibbonStatusBarPane@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonStatusBarPane__IEAAXXZ(CMFCRibbonStatusBarPane* pThis) {
    if (!pThis) return;
    auto& f = openmfc::ribbon_status_pane::FieldsOf(pThis);
    f.bIsStatic = TRUE;
    f.bIsExtended = FALSE;
    f.cxMargin = 9;
    f.bIsTextTruncated = FALSE;
    f.nTextAlign = TA_LEFT;
    f.nAnimTimerID = 0;
    f.nAnimationIndex = -1;
    f.nAnimationDuration = 0;
    f.dwAnimationStartTime = 0;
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
    auto& d = openmfc::ribbon_status_pane::FieldsOf(pThis);
    if (!rs::IsKindOf(&src, "CMFCRibbonStatusBarPane")) return;
    auto& s = openmfc::ribbon_status_pane::FieldsOf(&src);
    if (&d == &s) return;
    d.icon = s.icon;
    d.alphaBlend = s.alphaBlend;
    d.cxMargin = s.cxMargin;
    d.bIsStatic = s.bIsStatic;
    d.bIsExtended = s.bIsExtended;
    d.strAlmostLargeText = s.strAlmostLargeText;
    d.nTextAlign = s.nTextAlign;
    d.bIsTextTruncated = s.bIsTextTruncated;
    impl__CopyTo_CMFCToolBarImages__QEAAHAEAV1__Z(s.animImages->Get(), d.animImages->Get());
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
    const auto& f = openmfc::ribbon_status_pane::FieldsOf(pThis);
    CRect rectText = *pRectText;
    UINT uiFlags;
    if (f.nTextAlign == TA_CENTER) {
        uiFlags = 0x8025;
    } else {
        uiFlags = 0x8024;
        if (f.nTextAlign == TA_RIGHT) {
            uiFlags = 0x8026;
            rectText.right -= f.cxMargin;
        }
    }
    return impl__DrawRibbonText_CMFCRibbonButton__UEAAHPEAVCDC__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__IK_Z(
        reinterpret_cast<CMFCRibbonButton*>(pThis), pDC, &strText, &rectText, uiFlags, static_cast<unsigned long>(-1));
}

// CMFCRibbonStatusBarPane::OnRTLChanged(BOOL) -- retail RVA 0x128530 (mfc140u):
//     m_AnimImages.Mirror();          // add $0x298,%rcx ; jmp 0x170810
// (bIsRTL is not used).  m_AnimImages lives in the side table.
// Symbol: ?OnRTLChanged@CMFCRibbonStatusBarPane@@MEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonStatusBarPane__MEAAXH_Z(
    CMFCRibbonStatusBarPane* pThis, BOOL /*bIsRTL*/) {
    if (!pThis) return;
    impl__Mirror_CMFCToolBarImages__QEAAHXZ(openmfc::ribbon_status_pane::FieldsOf(pThis).animImages->Get());
}
