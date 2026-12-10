// CCheckListBox — OpenMFC implementation.
// Sources: ctrl_checklist.cpp

#define OPENMFC_APPCORE_IMPL
#include "detail/RetailControlVftables.h"

#include "detail/CCheckListBoxSupport.h"
#include <uxtheme.h>

extern "C" LONGLONG MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" DWORD MS_ABI impl__GetStyle_CWnd__QEBAKXZ(const CWnd* pThis);
extern "C" IMAGE_DOS_HEADER __ImageBase;
extern "C" CRect* MS_ABI impl__OnGetCheckPosition_CCheckListBox__UEAA_AVCRect__V2_0_Z(
    CCheckListBox* pThis, CRect* pRet, CRect rectItem, CRect rectCheck);
extern "C" int MS_ABI impl__CompareItem_CListBox__UEAAHPEAUtagCOMPAREITEMSTRUCT___Z(
    CListBox* pThis, COMPAREITEMSTRUCT* pCompare);   // core/controls/CListBox.cpp
namespace {
// Retail _AFX_CHECK_DATA: SetCheck 0x297818, Enable 0x29791b.
struct CheckItemData { int check; BOOL enabled; DWORD_PTR userData; };
static_assert(sizeof(CheckItemData) == 0x10);
CheckItemData* CheckData(CCheckListBox* p, int index, bool create) {
    LRESULT result = CheckListBoxSend(p, LB_GETITEMDATA, index, 0);
    if (result == LB_ERR) return nullptr;
    auto* data = reinterpret_cast<CheckItemData*>(result);
    if (!data && create) data = new CheckItemData{0, TRUE, 0};
    return data;
}
} // namespace

// Symbol: ?Create@CCheckListBox@@UEAAHKAEBUtagRECT@@PEAVCWnd@@I@Z
extern "C" int MS_ABI impl__Create_CCheckListBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z(
    CCheckListBox* pThis, DWORD dwStyle, const RECT* pRect, CWnd* pParentWnd, UINT nID) {
    return (pThis && pRect) ? pThis->CCheckListBox::Create(dwStyle, *pRect, pParentWnd, nID) : FALSE;
}
// Symbol: ?SetCheck@CCheckListBox@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetCheck_CCheckListBox__QEAAXHH_Z(CCheckListBox* pThis, int nIndex, int nCheck) {
    if (pThis) pThis->SetCheck(nIndex, nCheck);
}
// Symbol: ?GetCheck@CCheckListBox@@QEAAHH@Z
extern "C" int MS_ABI impl__GetCheck_CCheckListBox__QEAAHH_Z(CCheckListBox* pThis, int nIndex) {
    return pThis ? pThis->GetCheck(nIndex) : 0;
}
// Symbol: ?SetSelectionCheck@CCheckListBox@@IEAAXH@Z
extern "C" void MS_ABI impl__SetSelectionCheck_CCheckListBox__IEAAXH_Z(CCheckListBox* pThis, int nCheck) {
    if (!pThis || !pThis->m_hWnd) return;
    int nSel = (int)::SendMessageW(pThis->m_hWnd, LB_GETCURSEL, 0, 0);
    if (nSel != LB_ERR) {
        impl__SetCheck_CCheckListBox__QEAAXHH_Z(pThis, nSel, nCheck);
    }
}
// Symbol: ?Enable@CCheckListBox@@QEAAXHH@Z
extern "C" void MS_ABI impl__Enable_CCheckListBox__QEAAXHH_Z(CCheckListBox* pThis, int nIndex, int bEnabled) {
    if (pThis) pThis->Enable(nIndex, bEnabled);
}
// Symbol: ?IsEnabled@CCheckListBox@@QEAAHH@Z
extern "C" int MS_ABI impl__IsEnabled_CCheckListBox__QEAAHH_Z(CCheckListBox* pThis, int nIndex) {
    return pThis ? pThis->IsEnabled(nIndex) : FALSE;
}
// Symbol: ?accDoDefaultAction@CCheckListBox@@MEAAJUtagVARIANT@@@Z
extern "C" HRESULT MS_ABI impl__accDoDefaultAction_CCheckListBox__MEAAJUtagVARIANT___Z(
    CCheckListBox* pThis, VARIANT varChild) {
    if (!pThis) return E_POINTER;
    int nIndex = CheckListBoxVariantIndex(varChild);
    if (nIndex == CHILDID_SELF) nIndex = pThis->m_hWnd ? (int)::SendMessageW(pThis->m_hWnd, LB_GETCURSEL, 0, 0) : LB_ERR;
    if (nIndex == LB_ERR || nIndex < 0) return E_INVALIDARG;
    pThis->SetCheck(nIndex, pThis->GetCheck(nIndex) ? 0 : 1);
    RECT rc = {};
    if (pThis->m_hWnd && ::SendMessageW(pThis->m_hWnd, LB_GETITEMRECT, nIndex, (LPARAM)&rc) != LB_ERR) {
        ::InvalidateRect(pThis->m_hWnd, &rc, TRUE);
    }
    return S_OK;
}
// Symbol: ?CalcMinimumItemHeight@CCheckListBox@@IEAAHXZ
extern "C" int MS_ABI impl__CalcMinimumItemHeight_CCheckListBox__IEAAHXZ(CCheckListBox* pThis) {
    return CheckListBoxMinimumItemHeight(pThis ? pThis->m_hWnd : nullptr);
}
// Symbol: ?CheckFromPoint@CCheckListBox@@IEAAHVCPoint@@AEAH@Z
extern "C" int MS_ABI impl__CheckFromPoint_CCheckListBox__IEAAHVCPoint__AEAH_Z(
    CCheckListBox* pThis, CPoint pt, int* pbInCheck) {
    if (pbInCheck) *pbInCheck = FALSE;
    if (!pThis || !pThis->m_hWnd) return LB_ERR;
    int nIndex = ListBoxItemFromPoint_CtrlChecklist(pThis->m_hWnd, pt);
    if (nIndex == LB_ERR) return LB_ERR;

    RECT rc = {};
    if (::SendMessageW(pThis->m_hWnd, LB_GETITEMRECT, nIndex, (LPARAM)&rc) == LB_ERR) return LB_ERR;
    CRect checkRect = CheckListBoxCheckRect(rc);
    if (pbInCheck) *pbInCheck = checkRect.PtInRect(pt) ? TRUE : FALSE;
    return nIndex;
}
// Symbol: ?DrawItem@CCheckListBox@@UEAAXPEAUtagDRAWITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__DrawItem_CCheckListBox__UEAAXPEAUtagDRAWITEMSTRUCT___Z(
    CCheckListBox* pThis, DRAWITEMSTRUCT* pDraw) {
    if (!pDraw || !pDraw->hDC) return;
    HBRUSH brush = ::GetSysColorBrush((pDraw->itemState & ODS_SELECTED) ? COLOR_HIGHLIGHT : COLOR_WINDOW);
    ::FillRect(pDraw->hDC, &pDraw->rcItem, brush);

    CRect checkRect = CheckListBoxCheckRect(pDraw->rcItem);
    UINT state = DFCS_BUTTONCHECK;
    if (pThis && pThis->GetCheck((int)pDraw->itemID)) state |= DFCS_CHECKED;
    if (pThis && !pThis->IsEnabled((int)pDraw->itemID)) state |= DFCS_INACTIVE;
    ::DrawFrameControl(pDraw->hDC, checkRect, DFC_BUTTON, state);
}
// Symbol: ?get_accDefaultAction@CCheckListBox@@MEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" HRESULT MS_ABI impl__get_accDefaultAction_CCheckListBox__MEAAJUtagVARIANT__PEAPEA_W_Z(
    CCheckListBox* pThis, VARIANT varChild, WCHAR** ppszDefaultAction) {
    (void)pThis;
    int nIndex = CheckListBoxVariantIndex(varChild);
    if (!ppszDefaultAction) return E_POINTER;
    *ppszDefaultAction = nullptr;
    if (nIndex < 0) return E_INVALIDARG;
    *ppszDefaultAction = ::SysAllocString(L"Toggle");
    return *ppszDefaultAction ? S_OK : E_OUTOFMEMORY;
}
// Symbol: ?get_accRole@CCheckListBox@@MEAAJUtagVARIANT@@PEAU2@@Z
extern "C" HRESULT MS_ABI impl__get_accRole_CCheckListBox__MEAAJUtagVARIANT__PEAU2__Z(
    CCheckListBox* pThis, VARIANT varChild, VARIANT* pRole) {
    (void)pThis;
    int nIndex = CheckListBoxVariantIndex(varChild);
    if (!pRole) return E_POINTER;
    if (nIndex < 0) return E_INVALIDARG;
    ::VariantInit(pRole);
    pRole->vt = VT_I4;
    pRole->lVal = (nIndex == CHILDID_SELF) ? ROLE_SYSTEM_LIST : ROLE_SYSTEM_CHECKBUTTON;
    return S_OK;
}
// Symbol: ?get_accState@CCheckListBox@@MEAAJUtagVARIANT@@PEAU2@@Z
extern "C" HRESULT MS_ABI impl__get_accState_CCheckListBox__MEAAJUtagVARIANT__PEAU2__Z(
    CCheckListBox* pThis, VARIANT varChild, VARIANT* pState) {
    if (!pState) return E_POINTER;
    if (!pThis) return E_POINTER;
    int nIndex = CheckListBoxVariantIndex(varChild);
    if (nIndex < 0) return E_INVALIDARG;
    ::VariantInit(pState);
    pState->vt = VT_I4;
    pState->lVal = 0;
    if (nIndex != CHILDID_SELF) {
        if (pThis->GetCheck(nIndex)) pState->lVal |= STATE_SYSTEM_CHECKED;
        if (!pThis->IsEnabled(nIndex)) pState->lVal |= STATE_SYSTEM_UNAVAILABLE;
    }
    return S_OK;
}
// Symbol: ?GetMessageMap@CCheckListBox@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CCheckListBox__MEBAPEBUAFX_MSGMAP__XZ(
    const CCheckListBox* pThis) {
    (void)pThis;
    return CWnd::GetThisMessageMap();
}
// Symbol: ?GetRuntimeClass@CCheckListBox@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CCheckListBox__UEBAPEAUCRuntimeClass__XZ(
    const CCheckListBox* pThis) {
    (void)pThis;
    return CCheckListBox::GetThisClass();
}
// Symbol: ?GetThisClass@CCheckListBox@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CCheckListBox__SAPEAUCRuntimeClass__XZ() {
    return CCheckListBox::GetThisClass();
}
// Symbol: ?GetThisMessageMap@CCheckListBox@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CCheckListBox__KAPEBUAFX_MSGMAP__XZ() {
    return CWnd::GetThisMessageMap();
}
// Symbol: ?InvalidateCheck@CCheckListBox@@IEAAXH@Z
extern "C" void MS_ABI impl__InvalidateCheck_CCheckListBox__IEAAXH_Z(CCheckListBox* pThis, int nIndex) {
    if (!pThis || !pThis->m_hWnd || nIndex < 0) return;
    RECT rc = {};
    if (::SendMessageW(pThis->m_hWnd, LB_GETITEMRECT, nIndex, (LPARAM)&rc) == LB_ERR) return;
    CRect checkRect = CheckListBoxCheckRect(rc);
    ::InvalidateRect(pThis->m_hWnd, checkRect, TRUE);
}
// Symbol: ?InvalidateItem@CCheckListBox@@IEAAXH@Z
extern "C" void MS_ABI impl__InvalidateItem_CCheckListBox__IEAAXH_Z(CCheckListBox* pThis, int nIndex) {
    if (!pThis || !pThis->m_hWnd || nIndex < 0) return;
    RECT rc = {};
    if (::SendMessageW(pThis->m_hWnd, LB_GETITEMRECT, nIndex, (LPARAM)&rc) != LB_ERR) {
        ::InvalidateRect(pThis->m_hWnd, &rc, TRUE);
    }
}
// Symbol: ?MeasureItem@CCheckListBox@@UEAAXPEAUtagMEASUREITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__MeasureItem_CCheckListBox__UEAAXPEAUtagMEASUREITEMSTRUCT___Z(
    CCheckListBox* pThis, MEASUREITEMSTRUCT* pMeasure) {
    if (!pMeasure) return;
    pMeasure->itemHeight = (UINT)CheckListBoxMinimumItemHeight(pThis ? pThis->m_hWnd : nullptr);
}
// Symbol: ?OnChildNotify@CCheckListBox@@MEAAHI_K_JPEA_J@Z
extern "C" int MS_ABI impl__OnChildNotify_CCheckListBox__MEAAHI_K_JPEA_J_Z(
    CCheckListBox* pThis, UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult) {
    if (pResult) *pResult = 0;
    if (!pThis) return FALSE;
    if (message == WM_DRAWITEM && lParam) {
        impl__DrawItem_CCheckListBox__UEAAXPEAUtagDRAWITEMSTRUCT___Z(pThis, (DRAWITEMSTRUCT*)lParam);
        if (pResult) *pResult = TRUE;
        return TRUE;
    }
    if (message == WM_MEASUREITEM && lParam) {
        impl__MeasureItem_CCheckListBox__UEAAXPEAUtagMEASUREITEMSTRUCT___Z(pThis, (MEASUREITEMSTRUCT*)lParam);
        if (pResult) *pResult = TRUE;
        return TRUE;
    }
    return FALSE;
}
// Retail RVA 0x298d30 (mfc140u): call CWnd::Default and return -1 if it does;
// when GetStyle() has both 0x10 and 0x40 set, set listbox item 0's height to
// the low word of CalcMinimumItemHeight(). The CREATESTRUCT argument is unused.
// Symbol: ?OnCreate@CCheckListBox@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CCheckListBox__IEAAHPEAUtagCREATESTRUCTW___Z(
    CCheckListBox* pThis, CREATESTRUCTW* pCreateStruct) {
    (void)pCreateStruct;
    if (impl__Default_CWnd__IEAA_JXZ(pThis) == -1) return -1;
    if ((impl__GetStyle_CWnd__QEBAKXZ(pThis) & 0x50) == 0x50) {
        ::SendMessageW(pThis->m_hWnd, LB_SETITEMHEIGHT, 0,
                       static_cast<WORD>(impl__CalcMinimumItemHeight_CCheckListBox__IEAAHXZ(pThis)));
    }
    return 0;
}
// Retail RVA 0x2979c0 (mfc140u): `*ret = rectCheckBox; return ret;` -- the
// default check position is the rectangle the caller computed. (MSVC member
// ABI: this in RCX, hidden return slot in RDX, by-value CRects by address.)
// Symbol: ?OnGetCheckPosition@CCheckListBox@@UEAA?AVCRect@@V2@0@Z
extern "C" CRect* MS_ABI impl__OnGetCheckPosition_CCheckListBox__UEAA_AVCRect__V2_0_Z(
    CCheckListBox* pThis, CRect* pRet, CRect rectItem, CRect rectCheck) {
    (void)pThis;
    (void)rectItem;
    *pRet = rectCheck;
    return pRet;
}
// Symbol: ?OnKeyDown@CCheckListBox@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnKeyDown_CCheckListBox__IEAAXIII_Z(
    CCheckListBox* pThis, UINT nChar, UINT nRepCnt, UINT nFlags) {
    (void)nRepCnt;
    (void)nFlags;
    if (!pThis || !pThis->m_hWnd || nChar != VK_SPACE) return;
    int nSel = (int)::SendMessageW(pThis->m_hWnd, LB_GETCURSEL, 0, 0);
    if (nSel == LB_ERR) return;
    pThis->SetCheck(nSel, pThis->GetCheck(nSel) ? 0 : 1);
    impl__InvalidateItem_CCheckListBox__IEAAXH_Z(pThis, nSel);
}
// Symbol: ?OnLBAddString@CCheckListBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBAddString_CCheckListBox__IEAA_J_K_J_Z(
    CCheckListBox* pThis, WPARAM wParam, LPARAM lParam) {
    return CheckListBoxSend(pThis, LB_ADDSTRING, wParam, lParam);
}
// Symbol: ?OnLBFindString@CCheckListBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBFindString_CCheckListBox__IEAA_J_K_J_Z(
    CCheckListBox* pThis, WPARAM wParam, LPARAM lParam) {
    return CheckListBoxSend(pThis, LB_FINDSTRING, wParam, lParam);
}
// Symbol: ?OnLBFindStringExact@CCheckListBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBFindStringExact_CCheckListBox__IEAA_J_K_J_Z(
    CCheckListBox* pThis, WPARAM wParam, LPARAM lParam) {
    return CheckListBoxSend(pThis, LB_FINDSTRINGEXACT, wParam, lParam);
}
// Symbol: ?OnLBGetItemData@CCheckListBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBGetItemData_CCheckListBox__IEAA_J_K_J_Z(
    CCheckListBox* pThis, WPARAM wParam, LPARAM lParam) {
    LRESULT raw = CheckListBoxSend(pThis, LB_GETITEMDATA, wParam, lParam);
    if (raw == LB_ERR || raw == 0) return raw;
    return static_cast<LRESULT>(reinterpret_cast<CheckItemData*>(raw)->userData);
}
// Symbol: ?OnLBGetText@CCheckListBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBGetText_CCheckListBox__IEAA_J_K_J_Z(
    CCheckListBox* pThis, WPARAM wParam, LPARAM lParam) {
    return CheckListBoxSend(pThis, LB_GETTEXT, wParam, lParam);
}
// Symbol: ?OnLBInsertString@CCheckListBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBInsertString_CCheckListBox__IEAA_J_K_J_Z(
    CCheckListBox* pThis, WPARAM wParam, LPARAM lParam) {
    return CheckListBoxSend(pThis, LB_INSERTSTRING, wParam, lParam);
}
// Symbol: ?OnLBSelectString@CCheckListBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBSelectString_CCheckListBox__IEAA_J_K_J_Z(
    CCheckListBox* pThis, WPARAM wParam, LPARAM lParam) {
    return CheckListBoxSend(pThis, LB_SELECTSTRING, wParam, lParam);
}
// Symbol: ?OnLBSetItemData@CCheckListBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBSetItemData_CCheckListBox__IEAA_J_K_J_Z(
    CCheckListBox* pThis, WPARAM wParam, LPARAM lParam) {
    LRESULT raw = CheckListBoxSend(pThis, LB_GETITEMDATA, wParam, 0);
    if (raw == LB_ERR) return LB_ERR;
    auto* data = raw ? reinterpret_cast<CheckItemData*>(raw) : new CheckItemData{0, TRUE, 0};
    data->userData = lParam;
    LRESULT result = CheckListBoxSend(pThis, LB_SETITEMDATA, wParam, reinterpret_cast<LPARAM>(data));
    // Retail 0x299204 frees the wrapper on installation failure.
    if (result == LB_ERR) delete data;
    return result;
}
// Symbol: ?OnLBSetItemHeight@CCheckListBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBSetItemHeight_CCheckListBox__IEAA_J_K_J_Z(
    CCheckListBox* pThis, WPARAM wParam, LPARAM lParam) {
    return CheckListBoxSend(pThis, LB_SETITEMHEIGHT, wParam, lParam);
}
// Symbol: ?OnLButtonDown@CCheckListBox@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CCheckListBox__IEAAXIVCPoint___Z(
    CCheckListBox* pThis, UINT nFlags, CPoint point) {
    (void)nFlags;
    if (!pThis || !pThis->m_hWnd) return;
    int bInCheck = FALSE;
    int nIndex = impl__CheckFromPoint_CCheckListBox__IEAAHVCPoint__AEAH_Z(pThis, point, &bInCheck);
    if (nIndex == LB_ERR) return;
    ::SendMessageW(pThis->m_hWnd, LB_SETCURSEL, nIndex, 0);
    if (bInCheck) {
        pThis->SetCheck(nIndex, pThis->GetCheck(nIndex) ? 0 : 1);
        impl__InvalidateItem_CCheckListBox__IEAAXH_Z(pThis, nIndex);
    }
}
// Symbol: ?OnLButtonDblClk@CCheckListBox@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CCheckListBox__IEAAXIVCPoint___Z(
    CCheckListBox* pThis, UINT nFlags, CPoint point) {
    impl__OnLButtonDown_CCheckListBox__IEAAXIVCPoint___Z(pThis, nFlags, point);
}
// Symbol: ?OnSetFont@CCheckListBox@@IEAAXPEAVCFont@@H@Z
extern "C" void MS_ABI impl__OnSetFont_CCheckListBox__IEAAXPEAVCFont__H_Z(
    CCheckListBox* pThis, CFont* pFont, int bRedraw) {
    if (!pThis || !pThis->m_hWnd) return;
    ::SendMessageW(pThis->m_hWnd, WM_SETFONT, (WPARAM)(pFont ? pFont->GetSafeHandle() : nullptr), MAKELPARAM(bRedraw, 0));
}
// Retail RVA 0x2983c0 (mfc140u): copy the COMPAREITEMSTRUCT; for itemData1
// (+0x18) and itemData2 (+0x28) that are neither 0 nor LB_ERR (-1), substitute
// the AFX_CHECK_DATA wrapper's m_dwUserData (+8); then return
// this->CompareItem(&copy) through vtable slot +0x2f0.
// Both client-built and DLL-built objects dispatch through the retail slot.
// Symbol: ?PreCompareItem@CCheckListBox@@IEAAHPEAUtagCOMPAREITEMSTRUCT@@@Z
extern "C" int MS_ABI impl__PreCompareItem_CCheckListBox__IEAAHPEAUtagCOMPAREITEMSTRUCT___Z(
    CCheckListBox* pThis, COMPAREITEMSTRUCT* pCompare) {
    COMPAREITEMSTRUCT cis = *pCompare;
    if (cis.itemData1 && cis.itemData1 != DWORD_PTR(LB_ERR)) cis.itemData1 = reinterpret_cast<CheckItemData*>(cis.itemData1)->userData;
    if (cis.itemData2 && cis.itemData2 != DWORD_PTR(LB_ERR)) cis.itemData2 = reinterpret_cast<CheckItemData*>(cis.itemData2)->userData;
    using CompareItemFn = int (MS_ABI*)(void*, COMPAREITEMSTRUCT*);
    return reinterpret_cast<CompareItemFn>((*reinterpret_cast<void* const* const*>(pThis))[0x2f0 / 8])(pThis, &cis);
}
// Symbol: ?PreDeleteItem@CCheckListBox@@IEAAXPEAUtagDELETEITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__PreDeleteItem_CCheckListBox__IEAAXPEAUtagDELETEITEMSTRUCT___Z(
    CCheckListBox* pThis, DELETEITEMSTRUCT* pDelete) {
    if (!pThis || !pDelete) return;
    DELETEITEMSTRUCT copy = *pDelete;
    if (!copy.itemData) {
        LRESULT raw = CheckListBoxSend(pThis, LB_GETITEMDATA, copy.itemID, 0);
        if (raw != LB_ERR) copy.itemData = DWORD_PTR(raw);
    }
    if (copy.itemData && copy.itemData != DWORD_PTR(LB_ERR)) {
        auto* data = reinterpret_cast<CheckItemData*>(copy.itemData);
        copy.itemData = data->userData;
        delete data;
    }
    using DeleteItemFn = void (MS_ABI*)(void*, DELETEITEMSTRUCT*);
    reinterpret_cast<DeleteItemFn>((*reinterpret_cast<void***>(pThis))[95])(pThis, &copy);
}
// Symbol: ?PreDrawItem@CCheckListBox@@IEAAXPEAUtagDRAWITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__PreDrawItem_CCheckListBox__IEAAXPEAUtagDRAWITEMSTRUCT___Z(
    CCheckListBox* pThis, DRAWITEMSTRUCT* pDraw) {
    impl__DrawItem_CCheckListBox__UEAAXPEAUtagDRAWITEMSTRUCT___Z(pThis, pDraw);
}
// Symbol: ?PreDrawItemHelper@CCheckListBox@@IEAAXPEAUtagDRAWITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__PreDrawItemHelper_CCheckListBox__IEAAXPEAUtagDRAWITEMSTRUCT___Z(
    CCheckListBox* pThis, DRAWITEMSTRUCT* pDraw) {
    impl__DrawItem_CCheckListBox__UEAAXPEAUtagDRAWITEMSTRUCT___Z(pThis, pDraw);
}
// Symbol: ?PreDrawItemNonThemed@CCheckListBox@@IEAAXPEAVCDC@@AEAUtagDRAWITEMSTRUCT@@HH@Z
extern "C" void MS_ABI impl__PreDrawItemNonThemed_CCheckListBox__IEAAXPEAVCDC__AEAUtagDRAWITEMSTRUCT__HH_Z(
    CCheckListBox* pThis, CDC* pDC, DRAWITEMSTRUCT* pDraw, int nCheck, int bEnabled) {
    (void)pDC;
    (void)nCheck;
    (void)bEnabled;
    impl__DrawItem_CCheckListBox__UEAAXPEAUtagDRAWITEMSTRUCT___Z(pThis, pDraw);
}
// Retail RVA 0x297c70 (mfc140u). The fourth parameter is the item height (cyItem).
//   bool bRet = false;
//   if (IsAppThemed() && (hTheme = OpenThemeData(m_hWnd, L"Button"))) {
//     state = nCheck==1 ? CBS_CHECKEDNORMAL(5) : nCheck==2 ? CBS_MIXEDNORMAL(9) : CBS_UNCHECKEDNORMAL(1);
//     if (SUCCEEDED(GetThemePartSize(hTheme, pDC->m_hDC, BP_CHECKBOX, state, NULL, TS_TRUE, &size))) {
//       CopyRect(&rcCheck, &rcItem); rcCheck.left += 1;
//       rcCheck.top += 1 + max(0, (cyItem - size.cy) / 2);
//       rcCheck.right = rcCheck.left + size.cx; rcCheck.bottom = rcCheck.top + size.cy;
//       CopyRect(&rcBox, &rcItem); rcBox.right = rcBox.left + size.cx + 2;
//       rc = this->OnGetCheckPosition(rcBox, rcCheck);            // vtable slot +0x310
//       if (SUCCEEDED(DrawThemeBackground(hTheme, pDC->m_hDC, BP_CHECKBOX, state, &rc, NULL))) {
//         bRet = true; drawItem.rcItem.left += size.cx + 3; }
//     }
//     CloseThemeData(hTheme);
//   }
//   return bRet;
// Symbol: ?PreDrawItemThemed@CCheckListBox@@IEAA_NPEAVCDC@@AEAUtagDRAWITEMSTRUCT@@HH@Z
extern "C" bool MS_ABI impl__PreDrawItemThemed_CCheckListBox__IEAA_NPEAVCDC__AEAUtagDRAWITEMSTRUCT__HH_Z(
    CCheckListBox* pThis, CDC* pDC, DRAWITEMSTRUCT* pDraw, int nCheck, int cyItem) {
    bool bRet = false;
    if (!::IsAppThemed()) return bRet;
    HTHEME hTheme = ::OpenThemeData(pThis->m_hWnd, L"Button");
    if (!hTheme) return bRet;
    int nState = (nCheck == 1) ? 5 : (nCheck == 2) ? 9 : 1;
    SIZE size;
    if (SUCCEEDED(::GetThemePartSize(hTheme, pDC->m_hDC, 3 /*BP_CHECKBOX*/, nState, nullptr, TS_TRUE, &size))) {
        RECT rectCheck;
        ::CopyRect(&rectCheck, &pDraw->rcItem);
        rectCheck.left += 1;
        int nOffset = (cyItem - size.cy) / 2;
        rectCheck.top += 1 + (nOffset < 0 ? 0 : nOffset);
        rectCheck.right = rectCheck.left + size.cx;
        rectCheck.bottom = rectCheck.top + size.cy;
        RECT rectItem;
        ::CopyRect(&rectItem, &pDraw->rcItem);
        rectItem.right = rectItem.left + size.cx + 2;
        CRect rectCheckBox;
        using OnGetCheckPositionFn = CRect* (MS_ABI*)(void*, CRect*, CRect, CRect);
        reinterpret_cast<OnGetCheckPositionFn>((*reinterpret_cast<void* const* const*>(pThis))[0x310 / 8])(
            pThis, &rectCheckBox, CRect(rectItem), CRect(rectCheck));
        RECT rc = {rectCheckBox.left, rectCheckBox.top, rectCheckBox.right, rectCheckBox.bottom};
        if (SUCCEEDED(::DrawThemeBackground(hTheme, pDC->m_hDC, 3 /*BP_CHECKBOX*/, nState, &rc, nullptr))) {
            bRet = true;
            pDraw->rcItem.left += size.cx + 3;
        }
    }
    ::CloseThemeData(hTheme);
    return bRet;
}
// Symbol: ?PreMeasureItem@CCheckListBox@@IEAAXPEAUtagMEASUREITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__PreMeasureItem_CCheckListBox__IEAAXPEAUtagMEASUREITEMSTRUCT___Z(
    CCheckListBox* pThis, MEASUREITEMSTRUCT* pMeasure) {
    impl__MeasureItem_CCheckListBox__UEAAXPEAUtagMEASUREITEMSTRUCT___Z(pThis, pMeasure);
}
// Symbol: ?SetCheckStyle@CCheckListBox@@QEAAXI@Z
extern "C" void MS_ABI impl__SetCheckStyle_CCheckListBox__QEAAXI_Z(CCheckListBox* pThis, unsigned int nStyle) {
    if (!pThis) return;
    pThis->m_nStyle = nStyle;
    if (pThis->m_hWnd) ::InvalidateRect(pThis->m_hWnd, nullptr, TRUE);
}
extern "C" int MS_ABI impl__Create_CListBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z(CListBox*, DWORD, const RECT*, CWnd*, UINT);
int MS_ABI ChecklistCreateList(CListBox* self, DWORD style, const RECT* rect, CWnd* parent, UINT id) {
    return impl__Create_CListBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z(self, style, rect, parent, id);
}
int CCheckListBox::Create(DWORD style, const RECT& rect, CWnd* parent, UINT id) {
    if (!(style & LBS_OWNERDRAWVARIABLE)) style |= LBS_OWNERDRAWFIXED;
    extern int MS_ABI ChecklistCreateList(CListBox*, DWORD, const RECT*, CWnd*, UINT);
    return ChecklistCreateList(this, style, &rect, parent, id);
}
CCheckListBox::~CCheckListBox() { InstallControlVft(this, g_retailVft_CCheckListBox); }
// Retail 0x2977c0 / 0x2978e0: check state is the native list item's owned data.
void CCheckListBox::SetCheck(int index, int check) {
    if (check == 2 && (m_nStyle == BS_CHECKBOX || m_nStyle == BS_AUTOCHECKBOX)) {
        ::NotifyWinEvent(EVENT_OBJECT_STATECHANGE, m_hWnd, OBJID_CLIENT, index + 1);
        return;
    }
    auto* data = CheckData(this, index, true);
    if (!data) return;
    data->check = check;
    CheckListBoxSend(this, LB_SETITEMDATA, index, reinterpret_cast<LPARAM>(data));
    impl__InvalidateCheck_CCheckListBox__IEAAXH_Z(this, index);
    ::NotifyWinEvent(EVENT_OBJECT_STATECHANGE, m_hWnd, OBJID_CLIENT, index + 1);
}
int CCheckListBox::GetCheck(int index) {
    auto* data = CheckData(this, index, false);
    return data ? data->check : 0;
}
void CCheckListBox::Enable(int index, int enabled) {
    auto* data = CheckData(this, index, true);
    if (!data) return;
    data->enabled = enabled;
    CheckListBoxSend(this, LB_SETITEMDATA, index, reinterpret_cast<LPARAM>(data));
    impl__InvalidateItem_CCheckListBox__IEAAXH_Z(this, index);
}
int CCheckListBox::IsEnabled(int index) {
    auto* data = CheckData(this, index, false);
    return data ? data->enabled : TRUE;
}
