#include "detail/RibbonElementSideState.h"
#include "detail/RibbonRetailVtables.h"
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

extern "C" int MS_ABI impl__SetAnimationList_CMFCRibbonStatusBarPane__QEAAHIHK_Z(CMFCRibbonStatusBarPane*, UINT, int, DWORD);
extern "C" void MS_ABI impl__SetAnimationList_CMFCRibbonStatusBarPane__QEAAXPEAUHBITMAP____HK_Z(CMFCRibbonStatusBarPane*, HBITMAP, int, DWORD);
extern "C" void MS_ABI impl__AnimTimerProc_CMFCRibbonStatusBarPane__KAXPEAUHWND____I_KK_Z(HWND, UINT, UINT_PTR, DWORD);
namespace { std::mutex g_paneAnimationsLock; std::unordered_map<UINT_PTR, CMFCRibbonStatusBarPane*> g_paneAnimations; }

extern "C" void MS_ABI impl__OnCalcTextSize_CMFCRibbonButton__UEAAXPEAVCDC___Z(CMFCRibbonButton*,CDC*);
// Retail mfc140u RVA 0x1277a0.
// Symbol: ??0CMFCRibbonStatusBarPane@@QEAA@IPEB_WHPEAUHICON__@@0H@Z
extern "C" void* MS_ABI impl___0CMFCRibbonStatusBarPane__QEAA_IPEB_WHPEAUHICON____0H_Z(
    void* pThis, UINT nID, const wchar_t* lpszText, BOOL isStatic, HICON icon, const wchar_t* almostLargeText, BOOL alpha) {
    auto* p = new(pThis) CMFCRibbonStatusBarPane();
    p->m_nID = nID; p->SetText(lpszText); p->m_hIcon = icon; p->m_bAlphaBlendIcon = alpha;
    p->m_strAlmostLargeText = almostLargeText ? almostLargeText : L""; p->m_bIsStatic = isStatic; return p;
}

// Retail mfc140u RVA 0x1279b0.
// Symbol: ??0CMFCRibbonStatusBarPane@@QEAA@IPEB_WIHKPEAUHICON__@@HH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonStatusBarPane__QEAA_IPEB_WIHKPEAUHICON____HH_Z(
    void* pThis, UINT nID, const wchar_t* lpszText, UINT resource, int width, COLORREF transparent,
    HICON icon, BOOL isStatic, BOOL alpha) {
    auto* p = new(pThis) CMFCRibbonStatusBarPane();
    p->m_nID = nID; p->SetText(lpszText); p->m_hIcon = icon; p->m_bAlphaBlendIcon = alpha; p->m_bIsStatic = isStatic;
    impl__SetAnimationList_CMFCRibbonStatusBarPane__QEAAHIHK_Z(p,resource,width,transparent); return p;
}

// Retail mfc140u RVA 0x1278b0.
// Symbol: ??0CMFCRibbonStatusBarPane@@QEAA@IPEB_WPEAUHBITMAP__@@HKPEAUHICON__@@HH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonStatusBarPane__QEAA_IPEB_WPEAUHBITMAP____HKPEAUHICON____HH_Z(
    void* pThis, UINT nID, const wchar_t* lpszText, HBITMAP hBmpAnimation, int cxAnimation, DWORD dwAnimationSpeed,
    HICON icon, BOOL isStatic, BOOL alpha) {
    auto* p = new(pThis) CMFCRibbonStatusBarPane();
    p->m_nID = nID; p->SetText(lpszText); p->m_hIcon = icon; p->m_bAlphaBlendIcon = alpha; p->m_bIsStatic = isStatic;
    impl__SetAnimationList_CMFCRibbonStatusBarPane__QEAAXPEAUHBITMAP____HK_Z(p,hBmpAnimation,cxAnimation,dwAnimationSpeed); return p;
}

extern "C" void* MS_ABI impl__GetIntermediateSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(const CMFCRibbonButton*,void*,CDC*);
// Retail mfc140u RVA 0x127f10.
// Symbol: ?GetIntermediateSize@CMFCRibbonStatusBarPane@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" void* MS_ABI impl__GetIntermediateSize_CMFCRibbonStatusBarPane__MEAA_AVCSize__PEAVCDC___Z(const CMFCRibbonStatusBarPane* pThis, void* pRet, CDC* pDC) {
    if(pThis->m_AnimImages.GetCount()>0) { CSize size=pThis->m_AnimImages.GetImageSize(); BuildCSizeResult(pRet,size.cx+2*pThis->m_szMargin.cx,size.cy+2*pThis->m_szMargin.cy); }
    else { impl__GetIntermediateSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(pThis,pRet,pDC);
        static_cast<CSize*>(pRet)->cx-=openmfc::ribbon_side::VSlot<int (MS_ABI*)(const void*)>(pThis,0x500)(pThis)+1; }
    return pRet;
}

// Retail mfc140u RVA 0x127c10.
// Symbol: ?OnCalcTextSize@CMFCRibbonStatusBarPane@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnCalcTextSize_CMFCRibbonStatusBarPane__MEAAXPEAVCDC___Z(CMFCRibbonStatusBarPane* pThis, CDC* pDC) {
    impl__OnCalcTextSize_CMFCRibbonButton__UEAAXPEAVCDC___Z(pThis,pDC);
    if(!pThis->m_strAlmostLargeText.IsEmpty()) {
        SIZE text{}; ::GetTextExtentPoint32W(pDC->m_hAttribDC,pThis->m_strAlmostLargeText,pThis->m_strAlmostLargeText.GetLength(),&text);
        pThis->m_bIsTextTruncated=text.cx<pThis->m_sizeTextRight.cx; pThis->m_sizeTextRight.cx=text.cx;
    }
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
extern "C" unsigned long MS_ABI impl__OnFillBackground_CMFCRibbonStatusBarPane__UEAAKPEAVCDC___Z(CMFCRibbonStatusBarPane* /*pThis*/, CDC* pDC) {
    const COLORREF color = SystemColor(COLOR_BTNFACE);
    return color;
}

extern "C" CString* MS_ABI impl__GetToolTipText_CMFCRibbonButton__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(const CMFCRibbonButton*,CString*);
// Retail mfc140u RVA 0x127cd0.
// Symbol: ?GetToolTipText@CMFCRibbonStatusBarPane@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void* MS_ABI impl__GetToolTipText_CMFCRibbonStatusBarPane__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonStatusBarPane* pThis, void* pRet) {
    auto* text=static_cast<CString*>(pRet);
    impl__GetToolTipText_CMFCRibbonButton__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(pThis,text);
    if(text->IsEmpty() && (pThis->m_bIsTextTruncated || pThis->m_AnimImages.GetCount()>0)) *text=pThis->m_strText;
    if(text->IsEmpty() && !pThis->m_strDescription.IsEmpty()) *text=pThis->m_strText;
    return pRet;
}

// Retail mfc140u RVA 0x127e80.
// Symbol: ?SetAnimationList@CMFCRibbonStatusBarPane@@QEAAHIHK@Z
extern "C" int MS_ABI impl__SetAnimationList_CMFCRibbonStatusBarPane__QEAAHIHK_Z(
    CMFCRibbonStatusBarPane* pThis, UINT nAnimationListResID, int cxAnimation, DWORD dwAnimationSpeed) {
    if(*reinterpret_cast<HBITMAP*>(reinterpret_cast<char*>(&pThis->m_AnimImages)+0xa0)) pThis->m_AnimImages.Clear();
    if(!nAnimationListResID) return TRUE;
    *reinterpret_cast<COLORREF*>(reinterpret_cast<char*>(&pThis->m_AnimImages)+0xd8)=dwAnimationSpeed;
    if(!pThis->m_AnimImages.Load(LOWORD(nAnimationListResID))) return FALSE;
    BITMAP bitmap{}; HBITMAP image=*reinterpret_cast<HBITMAP*>(reinterpret_cast<char*>(&pThis->m_AnimImages)+0xa0);
    ::GetObjectW(image,sizeof(bitmap),&bitmap);
    *reinterpret_cast<CSize*>(reinterpret_cast<char*>(&pThis->m_AnimImages)+0x68)=CSize(cxAnimation,bitmap.bmHeight);
    return TRUE;
}

// Retail mfc140u RVA 0x127df0.
// Symbol: ?SetAnimationList@CMFCRibbonStatusBarPane@@QEAAXPEAUHBITMAP__@@HK@Z
extern "C" void MS_ABI impl__SetAnimationList_CMFCRibbonStatusBarPane__QEAAXPEAUHBITMAP____HK_Z(
    CMFCRibbonStatusBarPane* pThis, HBITMAP hAnimationList, int cxAnimation, DWORD dwAnimationSpeed) {
    pThis->m_AnimImages.Clear();
    if (hAnimationList) {
        BITMAP bitmap{}; GetObjectW(hAnimationList, sizeof(bitmap), &bitmap);
        *reinterpret_cast<CSize*>(reinterpret_cast<char*>(&pThis->m_AnimImages)+0x68) = CSize(cxAnimation, bitmap.bmHeight);
        *reinterpret_cast<COLORREF*>(reinterpret_cast<char*>(&pThis->m_AnimImages)+0xd8) = dwAnimationSpeed;
        pThis->m_AnimImages.AddImage(hAnimationList, TRUE);
    }
}

// Retail mfc140u RVA 0x1282b0.
// Symbol: ?StartAnimation@CMFCRibbonStatusBarPane@@QEAAXII@Z
extern "C" void MS_ABI impl__StartAnimation_CMFCRibbonStatusBarPane__QEAAXII_Z(
    CMFCRibbonStatusBarPane* pThis, UINT frameDelay, UINT duration) {
    if (!pThis->m_AnimImages.GetCount()) return;
    impl__StopAnimation_CMFCRibbonStatusBarPane__QEAAXXZ(pThis);
    pThis->m_nAnimationIndex = 0; pThis->m_nAnimationDuration = duration;
    if (duration) pThis->m_dwAnimationStartTime = GetTickCount();
    pThis->m_nAnimTimerID = static_cast<UINT>(SetTimer(nullptr,0,frameDelay,impl__AnimTimerProc_CMFCRibbonStatusBarPane__KAXPEAUHWND____I_KK_Z));
    std::lock_guard<std::mutex> lock(g_paneAnimationsLock);
    g_paneAnimations[pThis->m_nAnimTimerID] = pThis;
}

// Retail mfc140u RVA 0x128350.
// Symbol: ?StopAnimation@CMFCRibbonStatusBarPane@@QEAAXXZ
extern "C" void MS_ABI impl__StopAnimation_CMFCRibbonStatusBarPane__QEAAXXZ(CMFCRibbonStatusBarPane* pThis) {
    if (!pThis->m_nAnimTimerID) return;
    KillTimer(nullptr,pThis->m_nAnimTimerID);
    { std::lock_guard<std::mutex> lock(g_paneAnimationsLock); g_paneAnimations.erase(pThis->m_nAnimTimerID); }
    pThis->m_nAnimTimerID = 0; pThis->m_nAnimationIndex = -1;
    auto** v = *reinterpret_cast<void***>(pThis);
    reinterpret_cast<void (MS_ABI*)(void*)>(v[0x510/8])(pThis);
    reinterpret_cast<void (MS_ABI*)(void*)>(v[0x380/8])(pThis);
}
CMFCRibbonStatusBarPane::CMFCRibbonStatusBarPane() { m_bIsStatic = m_bTextAlwaysOnRight = TRUE; m_nAnimationIndex = -1; m_szMargin = CSize(9,0); OpenMfcInstallRetailVft_CMFCRibbonStatusBarPane(this); }
// Retail RVA 0x127af0 stops animation before destroying the embedded images and string.
CMFCRibbonStatusBarPane::~CMFCRibbonStatusBarPane() { OpenMfcInstallRetailVft_CMFCRibbonStatusBarPane(this); impl__StopAnimation_CMFCRibbonStatusBarPane__QEAAXXZ(this); }

// Retail mfc140u RVA 0x128480.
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
    auto& f = RibbonPane(pPane);
    if (f.m_nAnimationDuration != 0 &&
        static_cast<UINT>(dwTime - f.m_dwAnimationStartTime) > f.m_nAnimationDuration) {
        impl__StopAnimation_CMFCRibbonStatusBarPane__QEAAXXZ(pPane);
        return;
    }
    if (++f.m_nAnimationIndex >= f.m_AnimImages.GetCount()) {
        f.m_nAnimationIndex = 0;
    }
    reinterpret_cast<void (MS_ABI*)(void*)>((*reinterpret_cast<void***>(pPane))[0x380/8])(pPane);
}

// Retail mfc140u RVA 0x127ab0.
// Symbol: ?CommonInit@CMFCRibbonStatusBarPane@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonStatusBarPane__IEAAXXZ(CMFCRibbonStatusBarPane* pThis) {
    if (!pThis) return;
    auto& f = RibbonPane(pThis);
    f.m_bIsStatic = TRUE;
    f.m_bIsExtended = FALSE;
    f.m_szMargin = CSize(9,0);
    f.m_bTextAlwaysOnRight = TRUE;
    f.m_bIsTextTruncated = FALSE;
    f.m_nTextAlign = TA_LEFT;
    f.m_nAnimTimerID = 0;
    f.m_nAnimationIndex = -1;
    f.m_nAnimationDuration = 0;
    f.m_dwAnimationStartTime = 0;
}

// Retail mfc140u RVA 0x127d70.
// Symbol: ?CopyFrom@CMFCRibbonStatusBarPane@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonStatusBarPane__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonStatusBarPane* pThis, const CMFCRibbonBaseElement& src) {
    if (!pThis) return;
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(pThis, src);
    auto& d = RibbonPane(pThis);
    auto& s = RibbonPane(&src);
    if (&d == &s) return;
    d.m_bIsStatic = s.m_bIsStatic;
    d.m_bIsExtended = s.m_bIsExtended;
    d.m_strAlmostLargeText = s.m_strAlmostLargeText;
    d.m_nTextAlign = s.m_nTextAlign;
    d.m_bIsTextTruncated = s.m_bIsTextTruncated;
    impl__CopyTo_CMFCToolBarImages__QEAAHAEAV1__Z(&s.m_AnimImages, &d.m_AnimImages);
}

// Retail mfc140u RVA 0x127c70.
// Symbol: ?DrawRibbonText@CMFCRibbonStatusBarPane@@MEAAHPEAVCDC@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@VCRect@@IK@Z
extern "C" int MS_ABI impl__DrawRibbonText_CMFCRibbonStatusBarPane__MEAAHPEAVCDC__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__IK_Z(
    CMFCRibbonStatusBarPane* pThis, CDC* pDC, const CString& strText, const CRect* pRectText,
    UINT /*uiDTFlags*/, COLORREF /*clrText*/) {
    if (!pThis || !pRectText) return 0;
    const auto& f = RibbonPane(pThis);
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
        reinterpret_cast<CMFCRibbonButton*>(pThis), pDC, &strText, &rectText, uiFlags, static_cast<unsigned long>(-1));
}

// Retail mfc140u RVA 0x128530.
// Symbol: ?OnRTLChanged@CMFCRibbonStatusBarPane@@MEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonStatusBarPane__MEAAXH_Z(
    CMFCRibbonStatusBarPane* pThis, BOOL /*bIsRTL*/) {
    if (!pThis) return;
    impl__Mirror_CMFCToolBarImages__QEAAHXZ(&RibbonPane(pThis).m_AnimImages);
}
