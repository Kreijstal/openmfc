#include "detail/RibbonRetailVtables.h"
// CMFCRibbonContextCaption — OpenMFC implementation.
// Sources: mfccore.cpp, ole_olectors_exports.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/RibbonContainerSupport.h"
#include <oleacc.h>

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#include <new>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif


























extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
extern "C" CMFCRibbonCategory* MS_ABI impl__GetCategory_CMFCRibbonBar__QEBAPEAVCMFCRibbonCategory__H_Z(const CMFCRibbonBar*, int);
extern "C" void MS_ABI impl__GetVisibleContextCaptions_CMFCRibbonBar__QEAAXAEAV__CArray_PEAVCMFCRibbonContextCaption__PEAV1____Z(CMFCRibbonBar*, CArray<CMFCRibbonContextCaption*, CMFCRibbonContextCaption*>&);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(CMFCRibbonButton*, CWnd*, CAccessibilityData&);
extern "C" void* MS_ABI impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(CMFCRibbonBar*);
extern "C" unsigned long MS_ABI impl__ExternalAddRef_CCmdTarget__QEAAKXZ(CCmdTarget*);
extern "C" IUnknown* MS_ABI impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(CCmdTarget*, const void*);

namespace {
using namespace openmfc::ribbon;
using ContextCategories = CArray<CMFCRibbonCategory*, CMFCRibbonCategory*>;
using ContextCaptions = CArray<CMFCRibbonContextCaption*, CMFCRibbonContextCaption*>;
static IDispatch* CaptionDispatch(CCmdTarget* target) {
    static const GUID dispatch = {0x20400, 0, 0, {0xc0, 0, 0, 0, 0, 0, 0, 0x46}};
    impl__ExternalAddRef_CCmdTarget__QEAAKXZ(target);
    return reinterpret_cast<IDispatch*>(impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(target, &dispatch));
}
}

CMFCRibbonContextCaption::CMFCRibbonContextCaption() { m_nRightTabX = -1; OpenMfcInstallRetailVft_CMFCRibbonContextCaption(this); }
CMFCRibbonContextCaption::~CMFCRibbonContextCaption() {}

// Retail mfc140u RVA 0xd7e30.
// Symbol: ??0CMFCRibbonContextCaption@@IEAA@PEB_WIW4AFX_RibbonCategoryColor@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonContextCaption__IEAA_PEB_WIW4AFX_RibbonCategoryColor___Z(
    void* pThis, const wchar_t* pName, unsigned int nContextID, int color) {
    auto* p = new(pThis) CMFCRibbonContextCaption();
    p->m_strText = pName; p->m_uiID = nContextID; p->m_Color = color;
    return p;
}

// Retail mfc140u RVA 0xd7df0.
// Symbol: ?CreateObject@CMFCRibbonContextCaption@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCRibbonContextCaption__SAPEAVCObject__XZ() {
    return new CMFCRibbonContextCaption();
}

// Retail mfc140u RVA 0xd8390.
// Symbol: ?GetContextCaptionIndex@CMFCRibbonContextCaption@@QEAAHPEAV1@@Z
extern "C" int MS_ABI impl__GetContextCaptionIndex_CMFCRibbonContextCaption__QEAAHPEAV1__Z(
    void* pThis, void* pContextCaption)
{
    auto* caption = static_cast<CMFCRibbonContextCaption*>(pThis);
    auto* bar = caption->m_pRibbonBar;
    if (!bar || !bar->m_hWnd) return -1;
    ContextCaptions captions;
    impl__GetVisibleContextCaptions_CMFCRibbonBar__QEAAXAEAV__CArray_PEAVCMFCRibbonContextCaption__PEAV1____Z(bar, captions);
    for (int i = 0; i < static_cast<int>(captions.GetSize()); ++i)
        if (captions[i] == pContextCaption) return i;
    return -1;
}

// Retail mfc140u RVA 0xd82f0.
// Symbol: ?GetContextCategories@CMFCRibbonContextCaption@@QEAAXAEAV?$CArray@PEAVCMFCRibbonCategory@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetContextCategories_CMFCRibbonContextCaption__QEAAXAEAV__CArray_PEAVCMFCRibbonCategory__PEAV1____Z(
    void* pThis, void* pCategories)
{
    auto* caption = static_cast<CMFCRibbonContextCaption*>(pThis);
    auto& categories = *static_cast<ContextCategories*>(pCategories);
    auto* bar = caption->m_pRibbonBar;
    if (!bar || !bar->m_hWnd) return;
    for (int i = 0; i < static_cast<int>(caption->m_pRibbonBar->m_arCategories.GetSize()); ++i) {
        auto* category = impl__GetCategory_CMFCRibbonBar__QEBAPEAVCMFCRibbonCategory__H_Z(caption->m_pRibbonBar, i);
        if (category && category->m_uiContextID == caption->m_uiID && category->m_bIsVisible)
            categories.Add(category);
    }
}

// Retail mfc140u RVA 0xd8170.
// Symbol: ?GetContextCategoryCount@CMFCRibbonContextCaption@@QEAAHXZ
extern "C" int MS_ABI impl__GetContextCategoryCount_CMFCRibbonContextCaption__QEAAHXZ(void* pThis)
{
    auto* caption = static_cast<CMFCRibbonContextCaption*>(pThis);
    auto* bar = caption->m_pRibbonBar;
    if (!bar || !bar->m_hWnd) return 0;
    int count = 0;
    for (int i = 0; i < static_cast<int>(caption->m_pRibbonBar->m_arCategories.GetSize()); ++i) {
        auto* category = impl__GetCategory_CMFCRibbonBar__QEBAPEAVCMFCRibbonCategory__H_Z(caption->m_pRibbonBar, i);
        if (category && category->m_uiContextID == caption->m_uiID && category->m_bIsVisible) ++count;
    }
    return count;
}

// Retail mfc140u RVA 0xd7f30.
// Symbol: ?OnDraw@CMFCRibbonContextCaption@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonContextCaption__MEAAXPEAVCDC___Z(void* pThis, void* pDC)
{
    auto* caption = static_cast<CMFCRibbonContextCaption*>(pThis);
    auto* dc = static_cast<CDC*>(pDC);
    if (caption->m_rect.IsRectEmpty()) return;
    auto* manager = CMFCVisualManager::GetInstance();
    using DrawCaption = COLORREF (MS_ABI*)(void*, CDC*, CMFCRibbonContextCaption*);
    COLORREF color = Slot<DrawCaption>(manager, 0x520)(manager, dc, caption);
    using SetColor = COLORREF (MS_ABI*)(void*, COLORREF);
    COLORREF oldColor = Slot<SetColor>(dc, 0x70)(dc, color);
    CRect rect = caption->m_rect;
    if (caption->m_pRibbonBar->m_bIsTransparentCaption) {
        auto* parent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(caption->m_pRibbonBar->m_hWnd));
        BOOL maximized = ::IsZoomed(parent->m_hWnd);
        manager = CMFCVisualManager::GetInstance();
        using GlassText = BOOL (MS_ABI*)(void*, CDC*, CString, CRect, DWORD, int, COLORREF);
        Slot<GlassText>(manager, 0x5a8)(manager, dc, caption->m_strText, rect, 0x8825,
            maximized ? 0 : 10, maximized ? 0x00ffffff : 0xffffffff);
    } else {
        using DrawText = int (MS_ABI*)(void*, const wchar_t*, int, CRect*, UINT);
        Slot<DrawText>(dc, 0xe0)(dc, caption->m_strText.GetString(), caption->m_strText.GetLength(), &rect, 0x8825);
    }
    Slot<SetColor>(dc, 0x70)(dc, oldColor);
}

// Retail mfc140u RVA 0xd80d0.
// Symbol: ?OnLButtonUp@CMFCRibbonContextCaption@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonContextCaption__MEAAXVCPoint___Z(void* pThis, long long /*point*/)
{
    auto* caption = static_cast<CMFCRibbonContextCaption*>(pThis);
    auto* bar = caption->m_pRibbonBar;
    if (bar->m_pActiveCategory && bar->m_pActiveCategory->m_uiContextID == caption->m_uiID && !(bar->m_dwHideFlags & 1)) return;
    for (int i = 0; i < static_cast<int>(caption->m_pRibbonBar->m_arCategories.GetSize()); ++i) {
        auto* category = impl__GetCategory_CMFCRibbonBar__QEBAPEAVCMFCRibbonCategory__H_Z(caption->m_pRibbonBar, i);
        bar = caption->m_pRibbonBar;
        if (category->m_uiContextID == caption->m_uiID) {
            using Activate = BOOL (MS_ABI*)(void*, CMFCRibbonCategory*, BOOL);
            Slot<Activate>(bar, 0x668)(bar, category, bar->m_dwHideFlags & 1);
            return;
        }
    }
}

// Retail mfc140u RVA 0xd8200.
// Symbol: ?OnSetAccData@CMFCRibbonContextCaption@@MEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CMFCRibbonContextCaption__MEAAHJ_Z(void* pThis, long lVal)
{
    auto* caption = static_cast<CMFCRibbonContextCaption*>(pThis);
    if (!caption->m_pRibbonBar || !caption->m_pRibbonBar->m_hWnd) return FALSE;
    ContextCategories categories;
    impl__GetContextCategories_CMFCRibbonContextCaption__QEAAXAEAV__CArray_PEAVCMFCRibbonCategory__PEAV1____Z(caption, &categories);
    auto index = static_cast<int>(static_cast<unsigned int>(lVal) - 1);
    if (index < 0 || index >= static_cast<int>(categories.GetSize())) return FALSE;
    auto* category = categories[index];
    if (!category) return FALSE;
    auto* tab = reinterpret_cast<CMFCRibbonTab*>(category->m_Tab);
    using SetData = BOOL (MS_ABI*)(void*, CWnd*, CAccessibilityData&);
    return Slot<SetData>(tab, 0x168)(tab, caption->m_pRibbonBar, caption->m_AccData);
}

// Retail mfc140u RVA 0xd8440.
// Symbol: ?SetACCData@CMFCRibbonContextCaption@@MEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonContextCaption__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, void* pParentWnd, void* pData)
{
    auto& data = *static_cast<CAccessibilityData*>(pData);
    impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
        static_cast<CMFCRibbonContextCaption*>(pThis), static_cast<CWnd*>(pParentWnd), data);
    data.m_nAccRole = 0x2b;
    data.m_bAccState = 0;
    return TRUE;
}

// Retail mfc140u RVA 0xd84f0.
// Symbol: ?accDoDefaultAction@CMFCRibbonContextCaption@@MEAAJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accDoDefaultAction_CMFCRibbonContextCaption__MEAAJUtagVARIANT___Z(void* pThis, VARIANT varChild)
{
    if (varChild.vt != VT_I4) return E_INVALIDARG;
    ContextCategories categories;
    impl__GetContextCategories_CMFCRibbonContextCaption__QEAAXAEAV__CArray_PEAVCMFCRibbonCategory__PEAV1____Z(pThis, &categories);
    int index;
    if (varChild.lVal == CHILDID_SELF) {
        if (static_cast<int>(categories.GetSize()) <= 0) return S_FALSE;
        index = 0;
    } else {
        index = static_cast<int>(static_cast<unsigned int>(varChild.lVal) - 1);
        if (index < 0 || index >= static_cast<int>(categories.GetSize())) return E_INVALIDARG;
    }
    auto* category = categories[index];
    if (!category) return S_FALSE;
    auto* tab = reinterpret_cast<CMFCRibbonTab*>(category->m_Tab);
    Slot<void (MS_ABI*)(void*)>(tab, 0x2c8)(tab);
    return S_OK;
}

// Retail mfc140u RVA 0xd85f0.
// Symbol: ?accNavigate@CMFCRibbonContextCaption@@MEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonContextCaption__MEAAJJUtagVARIANT__PEAU2__Z(
    void* pThis, long navDir, VARIANT varStart, VARIANT* pvarEndUpAt)
{
    pvarEndUpAt->vt = VT_EMPTY;
    if (varStart.vt != VT_I4) return E_INVALIDARG;
    auto* caption = static_cast<CMFCRibbonContextCaption*>(pThis);
    auto* bar = caption->m_pRibbonBar;
    if (!bar || !bar->m_hWnd) return S_FALSE;
    ContextCategories categories;
    impl__GetContextCategories_CMFCRibbonContextCaption__QEAAXAEAV__CArray_PEAVCMFCRibbonCategory__PEAV1____Z(caption, &categories);
    if (navDir == NAVDIR_FIRSTCHILD || navDir == NAVDIR_LASTCHILD) {
        if (varStart.lVal != CHILDID_SELF) return S_FALSE;
        pvarEndUpAt->vt = VT_I4;
        pvarEndUpAt->lVal = navDir == NAVDIR_FIRSTCHILD ? 1 : static_cast<long>(categories.GetSize());
        return S_OK;
    }
    bool next = navDir == NAVDIR_RIGHT || navDir == NAVDIR_NEXT;
    if (!next && navDir != NAVDIR_LEFT && navDir != NAVDIR_PREVIOUS) return S_FALSE;
    if (varStart.lVal != CHILDID_SELF) {
        pvarEndUpAt->vt = VT_I4;
        pvarEndUpAt->lVal = static_cast<long>(static_cast<unsigned int>(varStart.lVal) + (next ? 1u : -1u));
        if (next ? pvarEndUpAt->lVal <= static_cast<int>(categories.GetSize()) : pvarEndUpAt->lVal > 0) return S_OK;
        pvarEndUpAt->vt = VT_EMPTY;
        return S_FALSE;
    }
    ContextCaptions captions;
    impl__GetVisibleContextCaptions_CMFCRibbonBar__QEAAXAEAV__CArray_PEAVCMFCRibbonContextCaption__PEAV1____Z(caption->m_pRibbonBar, captions);
    int index = impl__GetContextCaptionIndex_CMFCRibbonContextCaption__QEAAHPEAV1__Z(caption, caption) + (next ? 1 : -1);
    CCmdTarget* target = nullptr;
    if (next) {
        if (index < static_cast<int>(captions.GetSize())) target = captions[index];
        if (!target) target = reinterpret_cast<CCmdTarget*>(caption->m_pRibbonBar->m_Tabs);
    } else {
        // Retail uses a strict > 0 test for the previous caption (0xd8805).
        if (index > 0) target = captions[index];
        if (!target) {
            auto* qat = reinterpret_cast<CMFCRibbonBaseElement*>(caption->m_pRibbonBar->m_QAToolbar);
            target = qat->m_bIsVisible ? qat : caption->m_pRibbonBar->m_pMainButton;
        }
    }
    if (!target) return S_FALSE;
    pvarEndUpAt->vt = VT_DISPATCH;
    pvarEndUpAt->pdispVal = CaptionDispatch(target);
    return S_OK;
}

// Retail mfc140u RVA 0xd84c0.
// Symbol: ?get_accChildCount@CMFCRibbonContextCaption@@MEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CMFCRibbonContextCaption__MEAAJPEAJ_Z(
    void* pThis, long* pCountChildren)
{
    if (pCountChildren == nullptr) return static_cast<long>(0x80070057u);
    *pCountChildren = impl__GetContextCategoryCount_CMFCRibbonContextCaption__QEAAHXZ(pThis);
    return 0;
}

// Retail mfc140u RVA 0xd8470.
// Symbol: ?get_accParent@CMFCRibbonContextCaption@@MEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCRibbonContextCaption__MEAAJPEAPEAUIDispatch___Z(void* pThis, void** ppdispParent)
{
    if (!ppdispParent) return E_INVALIDARG;
    *ppdispParent = nullptr;
    auto* bar = static_cast<CMFCRibbonContextCaption*>(pThis)->m_pRibbonBar;
    if (!bar || !bar->m_hWnd) return S_FALSE;
    if (auto* dispatch = impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(bar)) *ppdispParent = dispatch;
    return S_OK;
}

