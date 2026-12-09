// CMFCRibbonStatusBarPane — OpenMFC implementation.
// Sources: cbarcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/RibbonStatusPaneFields.h"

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

// Symbol: ??0CMFCRibbonStatusBarPane@@QEAA@IPEB_WHPEAUHICON__@@0H@Z
extern "C" void* MS_ABI impl___0CMFCRibbonStatusBarPane__QEAA_IPEB_WHPEAUHICON____0H_Z(
    void* pThis, UINT nID, const wchar_t* lpszText, int /*bIsStatic*/, HICON /*hIcon*/, HICON /*hIconDisabled*/, int /*nTextAlign*/) {
    if (!pThis) return nullptr;
    auto* pPane = new(pThis) CMFCRibbonStatusBarPane();
    pPane->SetID(nID);
    pPane->SetText(lpszText);
    return pPane;
}
// Symbol: ??0CMFCRibbonStatusBarPane@@QEAA@IPEB_WIHKPEAUHICON__@@HH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonStatusBarPane__QEAA_IPEB_WIHKPEAUHICON____HH_Z(
    void* pThis, UINT nID, const wchar_t* lpszText, UINT /*cxText*/, int /*bAlmostLargeText*/, DWORD /*dwStyle*/,
    HICON /*hIcon*/, int /*nTextAlign*/, int /*bIsExtended*/) {
    if (!pThis) return nullptr;
    auto* pPane = new(pThis) CMFCRibbonStatusBarPane();
    pPane->SetID(nID);
    pPane->SetText(lpszText);
    return pPane;
}
// Symbol: ??0CMFCRibbonStatusBarPane@@QEAA@IPEB_WPEAUHBITMAP__@@HKPEAUHICON__@@HH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonStatusBarPane__QEAA_IPEB_WPEAUHBITMAP____HKPEAUHICON____HH_Z(
    void* pThis, UINT nID, const wchar_t* lpszText, HBITMAP hBmpAnimation, int cxAnimation, DWORD dwAnimationSpeed,
    HICON /*hIcon*/, int /*nTextAlign*/, int /*bIsExtended*/) {
    if (!pThis) return nullptr;
    auto* pPane = new(pThis) CMFCRibbonStatusBarPane();
    pPane->SetID(nID);
    pPane->SetText(lpszText);
    auto& state = g_statusPaneStates[pPane->GetID()];
    state.hAnimationBitmap = hBmpAnimation;
    state.cxAnimation = cxAnimation;
    state.dwAnimationDelay = dwAnimationSpeed;
    return pPane;
}
// Symbol: ?GetIntermediateSize@CMFCRibbonStatusBarPane@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" void MS_ABI impl__GetIntermediateSize_CMFCRibbonStatusBarPane__MEAA_AVCSize__PEAVCDC___Z(void* pRet, const CMFCRibbonStatusBarPane* pThis, CDC* /*pDC*/) {
    BuildCSizeResult(pRet, 96 + RibbonTextPixels(pThis), 22);
}
// Symbol: ?OnCalcTextSize@CMFCRibbonStatusBarPane@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnCalcTextSize_CMFCRibbonStatusBarPane__MEAAXPEAVCDC___Z(CMFCRibbonStatusBarPane* pThis, CDC* pDC) {
    if (!pThis) return;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    g_ribbonTextSizeById[pThis] = MeasureRibbonText(pThis, pDC);
}
// Symbol: ?OnDraw@CMFCRibbonStatusBarPane@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonStatusBarPane__MEAAXPEAVCDC___Z(CMFCRibbonStatusBarPane* pThis, CDC* pDC) {
    if (pThis == nullptr || pDC == nullptr) {
        return;
    }
    if (CMFCVisualManager* manager = CMFCVisualManager::GetInstance(); manager != nullptr) {
        manager->OnDrawRibbonStatusBarPane(pDC, nullptr, pThis);
    }
}
// Symbol: ?OnFillBackground@CMFCRibbonStatusBarPane@@UEAAKPEAVCDC@@@Z
extern "C" unsigned long MS_ABI impl__OnFillBackground_CMFCRibbonStatusBarPane__UEAAKPEAVCDC___Z(CMFCRibbonStatusBarPane* /*pThis*/, CDC* /*pDC*/) {
    const COLORREF color = SystemColor(COLOR_BTNFACE);
    return color;
}
// Symbol: ?GetToolTipText@CMFCRibbonStatusBarPane@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void MS_ABI impl__GetToolTipText_CMFCRibbonStatusBarPane__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    void* pRet, const CMFCRibbonStatusBarPane* pThis) {
    if (!pThis) {
        BuildCStringResult(pRet, L"");
        return;
    }
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    auto it = g_ribbonToolTips.find(RibbonElementID(pThis));
    if (it != g_ribbonToolTips.end()) {
        BuildCStringResult(pRet, it->second);
        return;
    }
    CString text = pThis->GetText();
    BuildCStringResult(pRet, (const wchar_t*)text);
}
// Symbol: ?SetAnimationList@CMFCRibbonStatusBarPane@@QEAAHIHK@Z
extern "C" int MS_ABI impl__SetAnimationList_CMFCRibbonStatusBarPane__QEAAHIHK_Z(
    CMFCRibbonStatusBarPane* pThis, UINT nAnimationListResID, int cxAnimation, DWORD dwAnimationSpeed) {
    if (!pThis) return FALSE;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    auto& state = g_statusPaneStates[pThis->GetID()];
    state.hAnimationBitmap = nullptr;
    state.cxAnimation = cxAnimation;
    state.dwAnimationDelay = dwAnimationSpeed;
    state.nAnimationCount = 0;
    return (nAnimationListResID != 0);
}
// Symbol: ?SetAnimationList@CMFCRibbonStatusBarPane@@QEAAXPEAUHBITMAP__@@HK@Z
extern "C" void MS_ABI impl__SetAnimationList_CMFCRibbonStatusBarPane__QEAAXPEAUHBITMAP____HK_Z(
    CMFCRibbonStatusBarPane* pThis, HBITMAP hAnimationList, int cxAnimation, DWORD dwAnimationSpeed) {
    if (!pThis) return;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    auto& state = g_statusPaneStates[pThis->GetID()];
    state.hAnimationBitmap = hAnimationList;
    state.cxAnimation = cxAnimation;
    state.dwAnimationDelay = dwAnimationSpeed;
    state.nAnimationCount = 0;
}
// Symbol: ?StartAnimation@CMFCRibbonStatusBarPane@@QEAAXII@Z
extern "C" void MS_ABI impl__StartAnimation_CMFCRibbonStatusBarPane__QEAAXII_Z(
    CMFCRibbonStatusBarPane* pThis, UINT nAnimationDuration, UINT nAnimationDelay) {
    if (!pThis) return;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    auto& state = g_statusPaneStates[pThis->GetID()];
    state.bAnimating = true;
    state.nAnimationFrame = 0;
    state.nAnimationCount = nAnimationDuration;
    if (nAnimationDelay != 0) state.dwAnimationDelay = nAnimationDelay;
}
// Symbol: ?StopAnimation@CMFCRibbonStatusBarPane@@QEAAXXZ
extern "C" void MS_ABI impl__StopAnimation_CMFCRibbonStatusBarPane__QEAAXXZ(CMFCRibbonStatusBarPane* pThis) {
    if (!pThis) return;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    g_statusPaneStates[pThis->GetID()].bAnimating = false;
}
CMFCRibbonStatusBarPane::CMFCRibbonStatusBarPane() { memset(_pad, 0, sizeof(_pad)); }
// The side-table entry (detail/RibbonStatusPaneFields.h) dies with the pane,
// together with its m_AnimImages object -- the members retail's destructor
// (RVA 0x127af0, mfc140u: StopAnimation, ~CMFCToolBarImages on +0x298, release
// of the +0x290 CString) tears down.
CMFCRibbonStatusBarPane::~CMFCRibbonStatusBarPane() { openmfc::ribbon_status_pane::ErasePaneFields(this); }

// CMFCRibbonStatusBarPane::m_mapAnimations / m_CriticalSection -- retail keeps
// the timer-id -> pane map (CMap at 0x3b1e40) under a critical section
// (0x3b1e88).  Modeled file-locally; entries are added by the retail
// StartAnimation (RVA 0x1282b0: SetTimer(NULL, 0, nFrameDelay, AnimTimerProc),
// m_mapAnimations.SetAt(m_nAnimTimerID, this)).
namespace {
std::mutex g_paneAnimationsLock;                                   // m_CriticalSection
std::unordered_map<UINT_PTR, CMFCRibbonStatusBarPane*> g_paneAnimations;   // m_mapAnimations
} // namespace

// CMFCRibbonStatusBarPane::AnimTimerProc(HWND, UINT, UINT_PTR idEvent, DWORD
// dwTime) -- retail RVA 0x128480 (mfc140u), transcribed:
//     m_CriticalSection.Lock();                            // EnterCriticalSection(0x3b1e88)
//     CMFCRibbonStatusBarPane* pPane;
//     if (!m_mapAnimations.Lookup((UINT)idEvent, pPane)) { Unlock(); return; }
//     m_CriticalSection.Unlock();
//     if (pPane->m_nAnimationDuration != 0 &&               // +0x288
//         dwTime - pPane->m_dwAnimationStartTime > m_nAnimationDuration)  // +0x28c, unsigned
//         pPane->StopAnimation();                           // 0x128350
//     else {
//         if (++pPane->m_nAnimationIndex >= pPane->m_AnimImages.GetCount())  // +0x280, +0x2a0
//             pPane->m_nAnimationIndex = 0;
//         pPane->Redraw();                                  // vtable +0x380 (= CMFCRibbonBaseElement::Redraw)
//     }
// The pane members live in detail/RibbonStatusPaneFields.h.  This tree's
// StartAnimation (above) is not the retail body -- it creates no timer and
// does not register the pane -- so the map stays empty until it is.
// Symbol: ?AnimTimerProc@CMFCRibbonStatusBarPane@@KAXPEAUHWND__@@I_KK@Z
extern "C" void MS_ABI impl__AnimTimerProc_CMFCRibbonStatusBarPane__KAXPEAUHWND____I_KK_Z(
    HWND /*hwnd*/, UINT /*uMsg*/, UINT_PTR idEvent, DWORD dwTime) {
    CMFCRibbonStatusBarPane* pPane = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_paneAnimationsLock);
        auto it = g_paneAnimations.find(static_cast<UINT>(idEvent));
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
    impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(pPane);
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
    auto& s = openmfc::ribbon_status_pane::FieldsOf(&src);
    if (&d == &s) return;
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
