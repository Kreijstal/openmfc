#include "detail/RibbonRetailVtables.h"
// CMFCRibbonTab — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/RibbonContainerSupport.h"
#include <oleacc.h>

extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(
    CMFCRibbonBaseElement* pThis, const CMFCRibbonBaseElement& src);

#include <cstring>
#include <ctime>

extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(CMFCRibbonBaseElement*, CWnd*, CAccessibilityData&);
extern "C" int MS_ABI impl__GetButtonIndex_CMFCRibbonButtonsGroup__QEBAHPEBVCMFCRibbonBaseElement___Z(const CMFCRibbonButtonsGroup*, const CMFCRibbonBaseElement*);
extern "C" unsigned long MS_ABI impl__ExternalAddRef_CCmdTarget__QEAAKXZ(CCmdTarget*);
extern "C" IUnknown* MS_ABI impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(CCmdTarget*, const void*);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonBar__IEAAXIVCPoint___Z(CMFCRibbonBar*, unsigned int, CPoint);
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonBar__IEAAXIVCPoint___Z(CMFCRibbonBar*, unsigned int, CPoint);
extern "C" void MS_ABI impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(CMFCRibbonBar*, CObject*, int);
extern "C" void MS_ABI impl__ShowElements_CMFCRibbonCategory__IEAAXH_Z(CMFCRibbonCategory*, int);
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);

namespace {
using namespace openmfc::ribbon;
static IDispatch* TabDispatch(CCmdTarget* target) {
    static const GUID dispatch = {0x20400, 0, 0, {0xc0, 0, 0, 0, 0, 0, 0, 0x46}};
    impl__ExternalAddRef_CCmdTarget__QEAAKXZ(target);
    return reinterpret_cast<IDispatch*>(impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(target, &dispatch));
}
static void ActivateTab(CMFCRibbonBar* bar, CMFCRibbonCategory* category) {
    using Activate = BOOL (MS_ABI*)(void*, CMFCRibbonCategory*, BOOL);
    Slot<Activate>(bar, 0x668)(bar, category, FALSE);
}
// Retail 0xec3db and 0xec521 measure and horizontally inset the tab label.
static CRect TabLabelRect(CMFCRibbonTab* tab, CDC* dc, CRect& measured) {
    CRect rect = tab->m_rect;
    measured = rect;
    const CString& name = tab->m_pParent->m_strName;
    using DrawText = int (MS_ABI*)(void*, const wchar_t*, int, CRect*, UINT);
    Slot<DrawText>(dc, 0xe0)(dc, name.GetString(), name.GetLength(), &measured, 0x424);
    rect.DeflateRect(std::max(4, (rect.Width() - measured.Width()) / 2), 0);
    return rect;
}
}


CMFCRibbonTab::CMFCRibbonTab() { OpenMfcInstallRetailVft_CMFCRibbonTab(this); }
CMFCRibbonTab::~CMFCRibbonTab() {}

// Retail mfc140u RVA 0xeca40 checks the output pointer, then writes VT_I4 / 0.
// The coordinates and this pointer do not affect the result.
// Symbol: ?accHitTest@CMFCRibbonTab@@UEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CMFCRibbonTab__UEAAJJJPEAUtagVARIANT___Z(
    CMFCRibbonTab* /*pThis*/, long /*xLeft*/, long /*yTop*/, VARIANT* pvarChild)
{
    if (!pvarChild) return E_INVALIDARG;
    pvarChild->vt = VT_I4;
    pvarChild->lVal = 0;
    return S_OK;
}

// Retail mfc140u RVA 0xecae0.
// Symbol: ?accLocation@CMFCRibbonTab@@UEAAJPEAJ000UtagVARIANT@@@Z
extern "C" long MS_ABI impl__accLocation_CMFCRibbonTab__UEAAJPEAJ000UtagVARIANT___Z(
    CMFCRibbonTab* pThis, long* pxLeft, long* pyTop, long* pcxWidth,
    long* pcyHeight, VARIANT varChild)
{
    if(!pxLeft || !pyTop || !pcxWidth || !pcyHeight) return E_INVALIDARG;
    auto* bar=pThis->m_pParent ? pThis->m_pParent->GetParentRibbonBar() : nullptr;
    if(!bar || !bar->m_hWnd) return S_FALSE;
    if(varChild.vt==VT_I4 && varChild.lVal==CHILDID_SELF) {
        CRect rect=pThis->m_rect;
        ::MapWindowPoints(bar->m_hWnd,nullptr,reinterpret_cast<POINT*>(&rect),2);
        *pxLeft=rect.left; *pyTop=rect.top; *pcxWidth=rect.Width(); *pcyHeight=rect.Height();
    }
    return S_OK;
}

// Retail mfc140u RVA 0xecc40.
// Symbol: ?accNavigate@CMFCRibbonTab@@UEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonTab__UEAAJJUtagVARIANT__PEAU2__Z(
    CMFCRibbonTab* pThis, long navDir, VARIANT varStart, VARIANT* pvarEndUpAt)
{
    pvarEndUpAt->vt = VT_EMPTY;
    if (varStart.vt != VT_I4) return E_INVALIDARG;
    auto* bar = pThis->m_pParent ? pThis->m_pParent->m_pParentRibbonBar : nullptr;
    if (!bar || !bar->m_hWnd) return S_FALSE;
    bool next = navDir == NAVDIR_RIGHT || navDir == NAVDIR_NEXT;
    if ((!next && navDir != NAVDIR_LEFT && navDir != NAVDIR_PREVIOUS) || varStart.lVal != CHILDID_SELF) return S_FALSE;
    auto* group = reinterpret_cast<CMFCRibbonButtonsGroup*>(bar->m_Tabs);
    int index = impl__GetButtonIndex_CMFCRibbonButtonsGroup__QEBAHPEBVCMFCRibbonBaseElement___Z(group, pThis) + (next ? 1 : -1);
    auto& buttons = group->m_arButtons;
    if (next ? index >= static_cast<int>(buttons.GetSize()) : index < 0) return S_FALSE;
    auto* target = buttons[index];
    if (!target) return S_FALSE;
    pvarEndUpAt->vt = VT_DISPATCH;
    pvarEndUpAt->pdispVal = TabDispatch(target);
    return S_OK;
}

// Retail RVA 0xec2f0 (mfc140u):
//     CMFCRibbonBaseElement::CopyFrom(src);                       // 0x10350
//     m_Color = src.m_Color;                                      // +0x180
//     m_nFullWidth = src.m_nFullWidth;                            // +0x188
// (offsets from the retail afxribbonbar.h CMFCRibbonTab record: m_Color
// +0x180, m_bIsTruncated +0x184, m_nFullWidth +0x188; sizeof 0x190.)
// Symbol: ?CopyFrom@CMFCRibbonTab@@UEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonTab__UEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonTab* pThis, const CMFCRibbonBaseElement& src)
{
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(pThis, src);
    std::memcpy(reinterpret_cast<char*>(pThis) + 0x180, reinterpret_cast<const char*>(&src) + 0x180, sizeof(int));
    std::memcpy(reinterpret_cast<char*>(pThis) + 0x188, reinterpret_cast<const char*>(&src) + 0x188, sizeof(int));
}

// Retail RVA 0xecbc0 (mfc140u) accepts only VT_I4/CHILDID_SELF (otherwise
// S_FALSE), allocates the literal "Switch" with OLEAUT32 #4 (SysAllocStringLen),
// and throws the MFC memory exception if allocation fails.
// IAT slot 0x1802c6b50 (mfc140u) resolves to OLEAUT32 #4 via iatu.py.
// Symbol: ?get_accDefaultAction@CMFCRibbonTab@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accDefaultAction_CMFCRibbonTab__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCRibbonTab* /*pThis*/, VARIANT varChild, wchar_t** pszDefaultAction)
{
    if (varChild.vt != VT_I4 || varChild.lVal != CHILDID_SELF) return S_FALSE;
    BSTR action = ::SysAllocStringLen(L"Switch", 6);
    if (action == nullptr) impl__AfxThrowMemoryException__YAXXZ();
    *pszDefaultAction = action;
    return S_OK;
}

// Retail mfc140u RVA 0xeca60.
// Symbol: ?get_accParent@CMFCRibbonTab@@UEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCRibbonTab__UEAAJPEAPEAUIDispatch___Z(CMFCRibbonTab* pThis, IDispatch** ppdispParent)
{
    auto* bar = pThis->m_pParent ? pThis->m_pParent->m_pParentRibbonBar : nullptr;
    if (!bar || !bar->m_hWnd || !ppdispParent) return E_INVALIDARG;
    *ppdispParent = TabDispatch(reinterpret_cast<CCmdTarget*>(bar->m_Tabs));
    return *ppdispParent ? S_OK : S_FALSE;
}

// Retail mfc140u RVA 0xec4c0.
// Symbol: ?GetKeyTipRect@CMFCRibbonTab@@UEAA?AVCRect@@PEAVCDC@@H@Z
extern "C" CRect* MS_ABI impl__GetKeyTipRect_CMFCRibbonTab__UEAA_AVCRect__PEAVCDC__H_Z(
    CMFCRibbonTab* pThis, CRect* pRet, CDC* pDC, int bIsMenu)
{
    CSize size;
    using KeySize = CSize* (MS_ABI*)(void*, CSize*, CDC*, BOOL);
    Slot<KeySize>(pThis, 0x3b8)(pThis, &size, pDC, bIsMenu);
    if ((size.cx == 0 && size.cy == 0) || pThis->m_rect.IsRectEmpty()) {
        pRet->SetRectEmpty();
        return pRet;
    }
    CRect measured;
    CRect rect = TabLabelRect(pThis, pDC, measured);
    int left = (rect.left + rect.right) / 2 - size.cx / 2;
    int top = measured.bottom - 2;
    pRet->SetRect(left, top, left + size.cx, top + size.cy);
    return pRet;
}

// Retail RVA 0x88e0 (mfc140u, identical-code-folded with
// CMFCVisualManager::GetNcBtnSize): stores CSize(0, 0) in the hidden return
// buffer (RDX, after `this`) and returns it.
// Symbol: ?GetRegularSize@CMFCRibbonTab@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonTab__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonTab* /*pThis*/, CSize* pRet, CDC* /*pDC*/)
{
    pRet->cx = 0;
    pRet->cy = 0;
    return pRet;
}

// Symbol: ?GetToolTipText@CMFCRibbonTab@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetToolTipText_CMFCRibbonTab__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(const CMFCRibbonTab* pThis,CString* pRet) {
    // Retail 0xec250.
    using namespace openmfc::ribbon;
    CString text;if(Field<BOOL>(pThis,0x184)) {auto* parent=Field<void*>(pThis,0xe0);text=Field<CString>(parent,0xd0);text.Remove(L'&');}
    new(pRet) CString(text);return pRet;
}

// Retail RVA 0xdef0 (mfc140u): `mov 0x140(%rcx),%eax; ret` -- returns the
// base element's m_bIsFocused (+0x140 in the retail CMFCRibbonBaseElement record).
// Symbol: ?IsSelected@CMFCRibbonTab@@QEBAHXZ
extern "C" int MS_ABI impl__IsSelected_CMFCRibbonTab__QEBAHXZ(
    const CMFCRibbonTab* pThis)
{
    int v;
    std::memcpy(&v, reinterpret_cast<const char*>(pThis) + 0x140, sizeof v);
    return v;
}

// Retail mfc140u RVA 0xec8c0.
// Symbol: ?OnAccDefaultAction@CMFCRibbonTab@@UEAAXXZ
extern "C" void MS_ABI impl__OnAccDefaultAction_CMFCRibbonTab__UEAAXXZ(CMFCRibbonTab* pThis)
{
    auto* category = pThis->m_pParent;
    auto* bar = category ? category->m_pParentRibbonBar : nullptr;
    if (!bar || !bar->m_hWnd) return;
    if (!bar->m_bSingleLevelAccessibilityMode && (bar->m_dwHideFlags & 1)) {
        impl__OnLButtonDown_CMFCRibbonBar__IEAAXIVCPoint___Z(bar, 0, CPoint(pThis->m_rect.left, pThis->m_rect.top));
        impl__OnLButtonUp_CMFCRibbonBar__IEAAXIVCPoint___Z(bar, 0, CPoint(pThis->m_rect.left, pThis->m_rect.top));
    } else ActivateTab(bar, category);
}

// Retail mfc140u RVA 0xec330.
// Symbol: ?OnDraw@CMFCRibbonTab@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonTab__UEAAXPEAVCDC___Z(CMFCRibbonTab* pThis, CDC* pDC)
{
    if (pThis->m_rect.IsRectEmpty()) return;
    auto* manager = CMFCVisualManager::GetInstance();
    using DrawTab = COLORREF (MS_ABI*)(void*, CDC*, CMFCRibbonTab*, BOOL);
    auto draw = Slot<DrawTab>(manager, 0x440);
    BOOL active = pThis->m_pParent->m_bIsActive || Slot<void* (MS_ABI*)(void*)>(pThis, 0x398)(pThis) != nullptr;
    COLORREF color = draw(manager, pDC, pThis, active);
    using SetColor = COLORREF (MS_ABI*)(void*, COLORREF);
    COLORREF oldColor = Slot<SetColor>(pDC, 0x70)(pDC, color);
    CRect measured;
    CRect rect = TabLabelRect(pThis, pDC, measured);
    rect.top += 3;
    const CString& name = pThis->m_pParent->m_strName;
    using DrawText = int (MS_ABI*)(void*, const wchar_t*, int, CRect*, UINT);
    Slot<DrawText>(pDC, 0xe0)(pDC, name.GetString(), name.GetLength(), &rect, 0x24);
    Slot<SetColor>(pDC, 0x70)(pDC, oldColor);
}

// Retail mfc140u RVA 0xec600.
// Symbol: ?OnKey@CMFCRibbonTab@@UEAAHH@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonTab__UEAAHH_Z(CMFCRibbonTab* pThis, int /*bIsMenuKey*/)
{
    auto* bar = pThis->m_pParent->m_pParentRibbonBar;
    if (Slot<BOOL (MS_ABI*)(void*)>(pThis, 0x1c8)(pThis)) return FALSE;
    if (pThis->m_pParent->m_pParentMenuBar) return TRUE;
    ActivateTab(bar, pThis->m_pParent);
    if (!(bar->m_dwHideFlags & 1))
        impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(bar, pThis->m_pParent, TRUE);
    return FALSE;
}

// Retail mfc140u RVA 0xec950.
// Symbol: ?OnLButtonDblClk@CMFCRibbonTab@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCRibbonTab__UEAAXVCPoint___Z(CMFCRibbonTab* pThis, long long /*point*/)
{
    auto* category = pThis->m_pParent;
    if (!category->m_bIsActive) return;
    // Retail compares clock()'s milliseconds with GetDoubleClickTime (0xec97f).
    if (category->m_ActiveTime != -1) {
        int activeTime = category->m_ActiveTime;
        int elapsed = static_cast<int>(static_cast<unsigned int>(std::clock()) - static_cast<unsigned int>(activeTime));
        if (elapsed < static_cast<int>(::GetDoubleClickTime())) return;
    }
    auto* bar = pThis->m_pParent->m_pParentRibbonBar;
    BOOL show = FALSE;
    if (bar->m_dwHideFlags & 1) {
        if (Slot<BOOL (MS_ABI*)(void*)>(pThis, 0x1d8)(pThis))
            Slot<void (MS_ABI*)(void*)>(pThis, 0x340)(pThis);
        show = TRUE;
    }
    impl__ShowElements_CMFCRibbonCategory__IEAAXH_Z(pThis->m_pParent, show);
    auto* frame = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(bar);
    Slot<void (MS_ABI*)(void*, BOOL)>(frame, 0x300)(frame, TRUE);
    ::RedrawWindow(bar->m_hWnd, nullptr, nullptr, 0x105);
}

// Retail mfc140u RVA 0xec890.
// Symbol: ?OnLButtonDown@CMFCRibbonTab@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonTab__UEAAXVCPoint___Z(CMFCRibbonTab* pThis, long long /*point*/)
{
    ActivateTab(pThis->m_pParent->m_pParentRibbonBar, pThis->m_pParent);
}

// Retail mfc140u RVA 0xec800.
// Symbol: ?Redraw@CMFCRibbonTab@@UEAAXXZ
extern "C" void MS_ABI impl__Redraw_CMFCRibbonTab__UEAAXXZ(
    CMFCRibbonTab* pThis)
{
    if(pThis->m_rect.IsRectEmpty()) return;
    auto* bar=pThis->m_pParent->GetParentRibbonBar();
    CRect rect=pThis->m_rect; rect.InflateRect(10,10);
    ::RedrawWindow(bar->m_hWnd,reinterpret_cast<const RECT*>(&rect),nullptr,0x105);
}

// Retail mfc140u RVA 0xec690.
// Symbol: ?SetACCData@CMFCRibbonTab@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonTab__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonTab* pThis, CWnd* pParentWnd, CAccessibilityData& data)
{
    auto* bar = pThis->m_pParent ? pThis->m_pParent->m_pParentRibbonBar : nullptr;
    if (!bar || !bar->m_hWnd) return FALSE;
    DWORD hideFlags = bar->m_dwHideFlags;
    if (!impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(pThis, pParentWnd, data)) return FALSE;
    data.m_bAccState = 0x300000;
    if (hideFlags & 1) {
        data.m_bAccState = 0x40300000;
        if (Slot<BOOL (MS_ABI*)(void*)>(pThis, 0x1d8)(pThis)) {
            data.m_bAccState |= 0xa;
            data.m_strAccDefAction = L"Close";
        } else data.m_strAccDefAction = L"Open";
    } else {
        if (pThis->m_pParent->m_bIsActive) data.m_bAccState = 0x300002;
        data.m_strAccDefAction = L"Switch";
    }
    data.m_strAccName = pThis->m_pParent->m_strName.GetString();
    data.m_nAccRole = 0x25;
    data.m_strAccKeys = L"Alt, ";
    data.m_strAccKeys += pThis->m_strKeys;
    return TRUE;
}
