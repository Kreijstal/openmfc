#include "detail/RibbonElementSideState.h"
extern double OpenMfcRibbonImageScale();
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void* MS_ABI impl__GetHandCursor_AFX_GLOBAL_DATA__QEAAPEAUHICON____XZ(void*);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t*,const wchar_t*);
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonButton__MEAAXVCPoint___Z(CMFCRibbonButton*,long long);
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonButton__UEAAXPEAVCDC___Z(CMFCRibbonButton*,CDC*);

// CMFCRibbonLinkCtrl — OpenMFC implementation.
// Sources: retail mfc140/mfc140u disassembly; manual_small_stub_implementations.cpp.

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <cstddef>
#include <cstdint>
#include <shellapi.h>

extern "C" void* MS_ABI impl___0CMFCRibbonButton__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CMFCRibbonButton__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___0__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAA_XZ(
    void* pThis);
extern "C" void MS_ABI impl___1__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAA_XZ(
    void* pThis);
extern "C" void* MS_ABI impl___4__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAAEAV01_AEBV01__Z(
    void* pThis, const void* pSource);
extern "C" void MS_ABI impl__SetID_CMFCRibbonBaseElement__UEAAXI_Z(
    CMFCRibbonBaseElement* pThis, unsigned int id);
extern "C" void MS_ABI impl__SetText_CMFCRibbonButton__UEAAXPEB_W_Z(
    CMFCRibbonButton* pThis, const wchar_t* text);
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonButton* pThis, const CMFCRibbonBaseElement* pSource);
extern "C" int MS_ABI impl__OpenLink_CMFCRibbonLinkCtrl__QEAAHXZ(void* pThis);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonButton* pThis, CWnd* pWnd, CAccessibilityData& data);
extern "C" void* MS_ABI impl__GetCompactSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(
    const CMFCRibbonButton* pThis, void* pResult, CDC* pDC);
extern "C" void* MS_ABI impl__GetRegularSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(
    const CMFCRibbonButton* pThis, void* pResult, CDC* pDC);
extern "C" void MS_ABI impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(
    void* pThis, const wchar_t* text);

namespace {
// CMFCRibbonLinkCtrl is not declared in include/openmfc. Retail's Unicode
// default constructor stores m_strLink at +0x270 (RVA 0x10ec30, mfc140u),
// and CreateObject allocates 0x278 bytes (RVA 0x10ebf0, mfc140u).
CString* link_string(void* pThis) {
    return &static_cast<CMFCRibbonLinkCtrl*>(pThis)->m_strLink;
}
const CString* link_string(const void* pThis) {
    return &static_cast<const CMFCRibbonLinkCtrl*>(pThis)->m_strLink;
}

void construct_link_ctrl(void* pThis) {
    new(pThis) CMFCRibbonLinkCtrl();
}
} // namespace

// Retail constructors set a LinkCtrl vptr that OpenMFC does not provide. Build
// the modeled button subobject and initialize the offset-asserted CString so
// the non-virtual link operations have a valid lifetime; virtual dispatch still
// uses the clean-room button vtable rather than retail's derived vtable.
// Symbol: ??0CMFCRibbonLinkCtrl@@QEAA@IPEB_W0@Z
extern "C" void* MS_ABI impl___0CMFCRibbonLinkCtrl__QEAA_IPEB_W0_Z(
    void* pThis, unsigned int id, const wchar_t* text, const wchar_t* link) {
    construct_link_ctrl(pThis);
    if (text != nullptr && link != nullptr) {
        impl__SetID_CMFCRibbonBaseElement__UEAAXI_Z(
            static_cast<CMFCRibbonBaseElement*>(pThis), id);
        impl__SetText_CMFCRibbonButton__UEAAXPEB_W_Z(
            static_cast<CMFCRibbonButton*>(pThis), text);
        impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(
            link_string(pThis), link);
    }
    return pThis;
}
// Symbol: ??0CMFCRibbonLinkCtrl@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonLinkCtrl__QEAA_XZ(void* pThis) {
    construct_link_ctrl(pThis);
    return pThis;
}

// Retail mfc140u RVA 0x10ed60.
// Symbol: ??1CMFCRibbonLinkCtrl@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonLinkCtrl__UEAA_XZ(void* pThis) {
    static_cast<CMFCRibbonLinkCtrl*>(pThis)->CMFCRibbonLinkCtrl::~CMFCRibbonLinkCtrl();
}

// Retail mfc140u RVA 0x10f050 calls CMFCRibbonButton::CopyFrom (entry RVA
// 0xe7aa0, mfc140u), then assigns the source CString at +0x270 (operator= entry
// RVA 0xde30, mfc140u). The existing button CopyFrom thunk is a no-op, so
// this only copies the modeled link member and leaves button state unchanged.
// Symbol: ?CopyFrom@CMFCRibbonLinkCtrl@@UEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonLinkCtrl__UEAAXAEBVCMFCRibbonBaseElement___Z(
    void* pThis, const CMFCRibbonBaseElement* pSource) {
    if (pThis == nullptr || pSource == nullptr) return;
    impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(
        static_cast<CMFCRibbonButton*>(pThis), pSource);
    impl___4__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAAEAV01_AEBV01__Z(
        link_string(pThis), link_string(pSource));
}

// Retail mfc140u RVA 0x10ebf0.
// Symbol: ?CreateObject@CMFCRibbonLinkCtrl@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCRibbonLinkCtrl__SAPEAVCObject__XZ() {
    return new CMFCRibbonLinkCtrl();
}

// Retail mfc140u RVA 0xe0b0.
// Symbol: ?GetCompactSize@CMFCRibbonLinkCtrl@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" void* MS_ABI impl__GetCompactSize_CMFCRibbonLinkCtrl__UEAA_AVCSize__PEAVCDC___Z(
    void* pThis, void* pResult, CDC* pDC) {
    return openmfc::ribbon_side::VSlot<void* (MS_ABI*)(void*,void*,CDC*)>(pThis,0x200)(pThis,pResult,pDC);
}

// Retail mfc140u RVA 0x10edb0.
// Symbol: ?GetRegularSize@CMFCRibbonLinkCtrl@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" void* MS_ABI impl__GetRegularSize_CMFCRibbonLinkCtrl__UEAA_AVCSize__PEAVCDC___Z(
    void* pThis, void* pResult, CDC* pDC) {
    auto* link=static_cast<CMFCRibbonLinkCtrl*>(pThis);
    openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*)>(link,0x510)(link);
    CSize size;
    if(!link->m_bQuickAccessMode && !link->m_bFloatyMode) ::GetTextExtentPoint32W(pDC->m_hAttribDC,link->m_strText,link->m_strText.GetLength(),reinterpret_cast<SIZE*>(&size));
    else openmfc::ribbon_side::VSlot<CSize* (MS_ABI*)(void*,CSize*,int)>(link,0x238)(link,&size,1);
    size.cx+=2*link->m_szMargin.cx; size.cy+=2*link->m_szMargin.cy; *static_cast<CSize*>(pResult)=size; return pResult;
}

// Retail mfc140u entry RVA 0x10f2d0 tail-jumps to the OpenLink helper at
// RVA 0x10f090 (mfc140u).
// Symbol: ?OnAccDefaultAction@CMFCRibbonLinkCtrl@@MEAAXXZ
extern "C" void MS_ABI impl__OnAccDefaultAction_CMFCRibbonLinkCtrl__MEAAXXZ(void* pThis) {
    (void)impl__OpenLink_CMFCRibbonLinkCtrl__QEAAHXZ(pThis);
}

// Retail mfc140u RVA 0x10ee60.
// Symbol: ?OnDraw@CMFCRibbonLinkCtrl@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonLinkCtrl__UEAAXPEAVCDC___Z(
    void* pThis, CDC* pDC) {
    using openmfc::ribbon_side::VSlot;
    auto* link=static_cast<CMFCRibbonLinkCtrl*>(pThis);
    if(link->m_rect.IsRectEmpty()) return;
    if(link->m_bQuickAccessMode || link->m_bFloatyMode) {
        VSlot<void (MS_ABI*)(void*)>(link,0x510)(link);
        impl__OnDraw_CMFCRibbonButton__UEAAXPEAVCDC___Z(link,pDC); return;
    }
    OpenMfcRibbonImageScale();
    void* oldFont=VSlot<void* (MS_ABI*)(void*,void*)>(pDC,0x60)(pDC,impl__afxGlobalData__3UAFX_GLOBAL_DATA__A+0x1e8);
    if(!oldFont) AfxThrowInvalidArgException();
    auto* manager=CMFCVisualManager::GetInstance();
    COLORREF color=VSlot<COLORREF (MS_ABI*)(void*,void*)>(manager,0x588)(manager,link);
    COLORREF oldColor=VSlot<COLORREF (MS_ABI*)(void*,COLORREF)>(pDC,0x70)(pDC,color);
    CRect text=link->m_rect; text.DeflateRect(link->m_szMargin.cx,link->m_szMargin.cy);
    CRect copy=text;
    VSlot<int (MS_ABI*)(void*,CDC*,const CString*,CRect*,UINT,COLORREF)>(link,0x4d0)(link,pDC,&link->m_strText,&copy,0x824,CLR_INVALID);
    VSlot<void* (MS_ABI*)(void*,void*)>(pDC,0x60)(pDC,oldFont);
    VSlot<COLORREF (MS_ABI*)(void*,COLORREF)>(pDC,0x70)(pDC,oldColor);
    if(VSlot<int (MS_ABI*)(void*)>(link,0x1b8)(link)) { text.InflateRect(1,1); ::DrawFocusRect(pDC->m_hDC,text); }
}

// Retail mfc140u RVA 0x10f110.
// Symbol: ?OnMouseMove@CMFCRibbonLinkCtrl@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonLinkCtrl__UEAAXVCPoint___Z(
    void* pThis, long long point) {
    impl__OnMouseMove_CMFCRibbonButton__MEAAXVCPoint___Z(static_cast<CMFCRibbonButton*>(pThis),point);
    OpenMfcRibbonImageScale();
    ::SetCursor(static_cast<HCURSOR>(impl__GetHandCursor_AFX_GLOBAL_DATA__QEAAPEAUHICON____XZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A)));
}

// Retail mfc140u RVA 0x10f160.
// Symbol: ?OnSetIcon@CMFCRibbonLinkCtrl@@UEAAXXZ
extern "C" void MS_ABI impl__OnSetIcon_CMFCRibbonLinkCtrl__UEAAXXZ(void* pThis) {
    auto* link=static_cast<CMFCRibbonLinkCtrl*>(pThis);
    if(link->m_hIcon) return;
    OpenMfcRibbonImageScale();
    auto& cached=*reinterpret_cast<HICON*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A+0x190);
    if(!cached) {
        const wchar_t* resource=MAKEINTRESOURCEW(0x42cc);
        cached=static_cast<HICON>(::LoadImageW(impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(resource,RT_GROUP_ICON),resource,IMAGE_ICON,16,16,LR_SHARED));
    }
    link->m_hIcon=cached;
}

// The mfc140u export has no resolved entry; helper entry RVA 0x10f090
// (mfc140u) returns FALSE for an empty CString at +0x270, otherwise fills the
// 0x70-byte SHELLEXECUTEINFOW and calls SHELL32!ShellExecuteExW (delay-load
// slot 0x1803e91b0, mfc140u). The fields below match that structure setup.
// Symbol: ?OpenLink@CMFCRibbonLinkCtrl@@QEAAHXZ
extern "C" int MS_ABI impl__OpenLink_CMFCRibbonLinkCtrl__QEAAHXZ(void* pThis) {
    if (pThis == nullptr || link_string(pThis)->IsEmpty()) return FALSE;
    SHELLEXECUTEINFOW info{};
    info.cbSize = sizeof(info);
    info.fMask = 0x40;
    info.lpFile = link_string(pThis)->GetString();
    info.nShow = SW_SHOWNORMAL;
    return ::ShellExecuteExW(&info) ? TRUE : FALSE;
}

// The mfc140u map has no resolved entry. ANSI twin entry RVA 0x110030
// (mfc140.dll) delegates to CMFCRibbonButton::SetACCData; on success it sets
// role 0x1e, action text "Jump", and state 0x400000. The OpenMFC base thunk
// currently only returns TRUE and does not initialize the other data fields;
// this body writes the link-specific fields but remains an incomplete approximation.
// Symbol: ?SetACCData@CMFCRibbonLinkCtrl@@MEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonLinkCtrl__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, CWnd* pWnd, CAccessibilityData* pData) {
    if (!impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
            static_cast<CMFCRibbonButton*>(pThis), pWnd, *pData)) {
        return FALSE;
    }
    pData->m_nAccRole = 0x1e;
    impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(
        &pData->m_strAccDefAction, L"Jump");
    pData->m_bAccState = 0x400000;
    return TRUE;
}

// No mfc140u export RVA resolves. ANSI entry RVA 0x10fff0 (mfc140.dll)
// chooses length zero for null input, otherwise calls strlen through slot
// 0x1802c5890 and assigns the CString at +0x270 with SetString. OpenMFC's
// SetString thunk likewise empties the Unicode member for null input.
// Symbol: ?SetLink@CMFCRibbonLinkCtrl@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetLink_CMFCRibbonLinkCtrl__QEAAXPEB_W_Z(
    void* pThis, const wchar_t* link) {
    if (pThis == nullptr) return;
    impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(
        link_string(pThis), link);
}
