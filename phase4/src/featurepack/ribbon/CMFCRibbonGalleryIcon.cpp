// CMFCRibbonGalleryIcon — OpenMFC implementation.
// Sources: retail mfc140u disassembly; local layout below is pinned to those bodies.

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>

namespace {
template <typename Fn>
Fn RibbonVirtual(void* pThis, std::size_t byteOffset) {
    void** vtable = *reinterpret_cast<void***>(pThis);
    return reinterpret_cast<Fn>(vtable[byteOffset / sizeof(void*)]);
}
} // namespace

extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(
    void* pThis, const void* pSource);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonButton__MEAAXVCPoint___Z(
    void* pThis, long long point);


extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(CMFCRibbonBaseElement*,int);
extern "C" void MS_ABI impl__SetNotifyParentID_CMFCRibbonGallery__IEAAXH_Z(CMFCRibbonGallery*,int);
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject*,const CRuntimeClass*);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonGalleryIcon__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(CMFCRibbonButton*,CWnd*,CAccessibilityData&);
extern "C" int MS_ABI impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHI_Z(CString*,unsigned int);
extern "C" void MS_ABI impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(CDC*,int,const CRect*,int,const CSize*);
namespace {
template<class R,class... A> R IconCall(void* p,size_t slot,A... args) {
    return RibbonVirtual<R (MS_ABI*)(void*,A...)>(p,slot)(p,args...);
}
}

// Retail mfc140u RVA 0x111720.
// Symbol: ??0CMFCRibbonGalleryIcon@@QEAA@PEAVCMFCRibbonGallery@@H@Z
extern "C" void* MS_ABI impl___0CMFCRibbonGalleryIcon__QEAA_PEAVCMFCRibbonGallery__H_Z(
    void* pThis, void* pGallery, int flags) {
    auto* p = new(pThis) CMFCRibbonGalleryIcon();
    p->m_pOwner = static_cast<CMFCRibbonGallery*>(pGallery); p->m_nIndex = flags;
    if (p->m_pOwner) p->m_pParent = p->m_pOwner->m_pParent;
    return p;
}

// Retail mfc140u RVA 0x111db0.
// Symbol: ?CopyFrom@CMFCRibbonGalleryIcon@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonGalleryIcon__MEAAXAEBVCMFCRibbonBaseElement___Z(
    void* pThis, const void* pSource) {
    impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(pThis, pSource);
    auto* destination = static_cast<CMFCRibbonGalleryIcon*>(pThis);
    const auto* source = static_cast<const CMFCRibbonGalleryIcon*>(pSource);
    destination->m_nIndex = source->m_nIndex;
    destination->m_pOwner = source->m_pOwner;
    destination->m_bIsChecked = source->m_bIsChecked;
}

// Retail mfc140u RVA 0x1116e0.
// Symbol: ?CreateObject@CMFCRibbonGalleryIcon@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCRibbonGalleryIcon__SAPEAVCObject__XZ() {
    return new CMFCRibbonGalleryIcon();
}

// RVA 0xe0b0 (mfc140u) dispatches vtable byte offset 0x200 on this with the
// CSize result buffer and CDC argument, then returns that result buffer.
// Symbol: ?GetCompactSize@CMFCRibbonGalleryIcon@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetCompactSize_CMFCRibbonGalleryIcon__MEAA_AVCSize__PEAVCDC___Z(
    void* pThis, CSize* pResult, CDC* pDC) {
    using DispatchFn = void (MS_ABI *)(void*, CSize*, CDC*);
    RibbonVirtual<DispatchFn>(pThis, 0x200)(pThis, pResult, pDC);
    return pResult;
}

// Retail mfc140u RVA 0x112060.
// Symbol: ?GetDescription@CMFCRibbonGalleryIcon@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void* MS_ABI impl__GetDescription_CMFCRibbonGalleryIcon__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const void* pThis, void* pResult) {
    using DispatchFn = void (MS_ABI *)(void*, void*, const void*);
    void* pOwner = static_cast<const CMFCRibbonGalleryIcon*>(pThis)->m_pOwner;
    RibbonVirtual<DispatchFn>(pOwner, 0x538)(pOwner, pResult, pThis);
    return pResult;
}

// Retail mfc140u RVA 0x111e00.
// Symbol: ?GetRegularSize@CMFCRibbonGalleryIcon@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonGalleryIcon__MEAA_AVCSize__PEAVCDC___Z(
    void* pThis, CSize* pResult, CDC* pDC) {
    void* pOwner = static_cast<CMFCRibbonGalleryIcon*>(pThis)->m_pOwner;
    using DispatchFn = void (MS_ABI *)(void*, CSize*, CDC*);
    RibbonVirtual<DispatchFn>(pOwner, 0x528)(pOwner, pResult, pDC);
    if (static_cast<CMFCRibbonGallery*>(pOwner)->m_bSmallIcons == 0) {
        auto* components = reinterpret_cast<std::uint32_t*>(pResult);
        components[0] += 8;
        components[1] += 8;
    }
    return pResult;
}

// Retail mfc140u RVA 0x112030.
// Symbol: ?GetToolTipText@CMFCRibbonGalleryIcon@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void* MS_ABI impl__GetToolTipText_CMFCRibbonGalleryIcon__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const void* pThis, void* pResult) {
    using DispatchFn = void (MS_ABI *)(void*, void*, const void*);
    void* pOwner = static_cast<const CMFCRibbonGalleryIcon*>(pThis)->m_pOwner;
    RibbonVirtual<DispatchFn>(pOwner, 0x530)(pOwner, pResult, pThis);
    return pResult;
}

// Retail mfc140u RVA 0x111e70.
// Symbol: ?IsAutoRepeatMode@CMFCRibbonGalleryIcon@@MEBAHAEAH@Z
extern "C" int MS_ABI impl__IsAutoRepeatMode_CMFCRibbonGalleryIcon__MEBAHAEAH_Z(
    const void* pThis, int* nDelay) {
    (void)nDelay;
    const std::uint32_t adjusted =
        static_cast<std::uint32_t>(static_cast<const CMFCRibbonGalleryIcon*>(pThis)->m_nIndex) + 2U;
    return adjusted <= 1U;
}

// Retail mfc140u RVA 0x111e50.
// Symbol: ?IsFirst@CMFCRibbonGalleryIcon@@QEBAHXZ
extern "C" int MS_ABI impl__IsFirst_CMFCRibbonGalleryIcon__QEBAHXZ(const void* pThis) {
    return static_cast<const CMFCRibbonGalleryIcon*>(pThis)->m_nIndex == -1;
}

// Retail mfc140u RVA 0x111e60.
// Symbol: ?IsLast@CMFCRibbonGalleryIcon@@QEBAHXZ
extern "C" int MS_ABI impl__IsLast_CMFCRibbonGalleryIcon__QEBAHXZ(const void* pThis) {
    return static_cast<const CMFCRibbonGalleryIcon*>(pThis)->m_nIndex == -3;
}

// Retail mfc140u RVA 0x111ed0.
// Symbol: ?OnAddToQAToolbar@CMFCRibbonGalleryIcon@@MEAAHAEAVCMFCRibbonQuickAccessToolBar@@@Z
extern "C" int MS_ABI impl__OnAddToQAToolbar_CMFCRibbonGalleryIcon__MEAAHAEAVCMFCRibbonQuickAccessToolBar___Z(
    void* pThis, void* pQAT) {
    void* pOwner = static_cast<CMFCRibbonGalleryIcon*>(pThis)->m_pOwner;
    using DispatchFn = void (MS_ABI *)(void*, void*);
    RibbonVirtual<DispatchFn>(pOwner, 0x370)(pOwner, pQAT);
    return 1;
}

// Retail mfc140u RVA 0x111e90.
// Symbol: ?OnAutoRepeat@CMFCRibbonGalleryIcon@@MEAAHXZ
extern "C" int MS_ABI impl__OnAutoRepeat_CMFCRibbonGalleryIcon__MEAAHXZ(void* pThis) {
    auto* pIcon = static_cast<CMFCRibbonGalleryIcon*>(pThis);
    if (pIcon->m_bIsDisabled != 0) {
        return 0;
    }
    void* pOwner = pIcon->m_pOwner;
    using DispatchFn = void (MS_ABI *)(void*, void*);
    RibbonVirtual<DispatchFn>(pOwner, 0x520)(pOwner, pThis);
    return 1;
}

// Symbol: ?OnClick@CMFCRibbonGalleryIcon@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnClick_CMFCRibbonGalleryIcon__MEAAXVCPoint___Z(
    void* pThis, long long point) {
    // Retail RVA 0x111c40.
    auto* p=static_cast<CMFCRibbonGalleryIcon*>(pThis); auto* owner=p->m_pOwner;
    CPoint pt; std::memcpy(&pt,&point,sizeof(pt));
    if (!IconCall<int>(owner,0x518,pThis,&pt)) return;
    IconCall<void>(owner,0x520,p->m_pOriginal?static_cast<void*>(p->m_pOriginal):pThis);
    if (p->m_nIndex<0) return;
    auto* menu=p->m_pParentMenu?p->m_pParentMenu:owner->m_pParentMenu;
    if (!menu) { impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(owner,0); return; }
    if (owner->m_nPaletteID) impl__SetNotifyParentID_CMFCRibbonGallery__IEAAXH_Z(owner,1);
    owner->m_bIsFocused=FALSE;
    IconCall<void>(owner,0x458,0);
    std::memcpy(&point,&pt,sizeof(pt));
    IconCall<void>(menu,0x8b0,owner,point);
}

// Symbol: ?OnDraw@CMFCRibbonGalleryIcon@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonGalleryIcon__MEAAXPEAVCDC___Z(
    void* pThis, CDC* pDC) {
    // Retail RVA 0x111a10.
    auto* p=static_cast<CMFCRibbonGalleryIcon*>(pThis); auto* owner=p->m_pOwner;
    if (::IsRectEmpty(reinterpret_cast<const RECT*>(&p->m_rect))) return;
    if (p->m_nIndex>=0) {
        if (IconCall<int>(owner,0x1c8)) return;
        unsigned long text=0xffffffffUL;
        if (owner->m_bDefaultButtonStyle || !owner->m_bIsOwnerDraw) text=IconCall<unsigned long>(pThis,0x4f0,pDC);
        CRect rect=p->m_rect;
        IconCall<void>(owner,0x558,pDC,&rect,p->m_nIndex,pThis,text);
        if (owner->m_bDefaultButtonStyle || !owner->m_bIsOwnerDraw) IconCall<void>(pThis,0x4f8,pDC);
        return;
    }
    auto* vm=CMFCVisualManager::GetInstance();
    IconCall<void>(vm,0x508,pDC,pThis);
    CRect rect=p->m_rect;
    int id=p->m_nIndex==-1?7:(p->m_nIndex==-2?0:29);
    if (p->m_nIndex==-3 && rect.Height()>rect.Width()+2) rect.bottom=rect.top+rect.Width()+2;
    CRect shadow=rect; ::OffsetRect(reinterpret_cast<RECT*>(&shadow),0,1); CSize zero(0,0);
    impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(pDC,id,&shadow,3,&zero);
    impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(pDC,id,&rect,p->m_bIsDisabled?1:0,&zero);
}

// Symbol: ?OnHighlight@CMFCRibbonGalleryIcon@@MEAAXH@Z
extern "C" void MS_ABI impl__OnHighlight_CMFCRibbonGalleryIcon__MEAAXH_Z(
    void* pThis, int highlight) {
    // Retail RVA 0x111f00.
    auto* p=static_cast<CMFCRibbonGalleryIcon*>(pThis);
    if (!highlight) {
        POINT pt{}; ::GetCursorPos(&pt); void* hit=nullptr;
        if (p->m_pParentMenu) {
            ::ScreenToClient(p->m_pParentMenu->m_hWnd,&pt);
            void* panel=IconCall<void*>(pThis,0x270);
            if (!panel) goto notify;
            long long packed; std::memcpy(&packed,&pt,sizeof(packed));
            hit=IconCall<void*>(panel,0x180,packed,0);
        } else {
            auto* wnd=IconCall<CWnd*>(p->m_pOwner,0x158);
            ::ScreenToClient(wnd->m_hWnd,&pt);
            long long packed; std::memcpy(&packed,&pt,sizeof(packed));
            hit=IconCall<void*>(p->m_pOwner,0x268,packed);
        }
        if (hit && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(static_cast<CObject*>(hit),impl__GetThisClass_CMFCRibbonGalleryIcon__SAPEAUCRuntimeClass__XZ()) && static_cast<CMFCRibbonGalleryIcon*>(hit)->m_nIndex>=0) return;
    }
notify:
    if (p->m_nIndex>=0) IconCall<void>(p->m_pOwner,0x410,highlight?p->m_nIndex:-1);
}

// Retail mfc140u RVA 0x111d50.
// Symbol: ?OnLButtonDown@CMFCRibbonGalleryIcon@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonGalleryIcon__MEAAXVCPoint___Z(
    void* pThis, long long point) {
    auto* icon = static_cast<CMFCRibbonGalleryIcon*>(pThis);
    if (icon->m_nIndex != -3) {
        impl__OnLButtonDown_CMFCRibbonButton__MEAAXVCPoint___Z(pThis, point);
        return;
    }

    icon->m_bIsPressed = 0;
    icon->m_bIsHighlighted = 0;
    using IconDispatchFn = void (MS_ABI *)(void*, long long);
    RibbonVirtual<IconDispatchFn>(pThis, 0x380)(pThis, point);
    void* owner = icon->m_pOwner;
    using OwnerDispatchFn = void (MS_ABI *)(void*);
    RibbonVirtual<OwnerDispatchFn>(owner, 0x288)(owner);
}

// Symbol: ?SetACCData@CMFCRibbonGalleryIcon@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonGalleryIcon__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, void* pParent, void* pData) {
    // Retail RVA 0x1117e0.
    auto* p=static_cast<CMFCRibbonGalleryIcon*>(pThis); auto& data=*static_cast<CAccessibilityData*>(pData);
    impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(p,static_cast<CWnd*>(pParent),data);
    auto tooltip=[&]() {
        // Retail 0x111855 supplies uninitialized hidden-return storage; the
        // getter constructs it (0x107da), and 0x111883 releases it once.
        alignas(CString) unsigned char storage[sizeof(CString)];
        auto* value=IconCall<CString*>(pThis,0x190,static_cast<void*>(storage));
        auto destroy=[](CString* result) { result->~CString(); };
        std::unique_ptr<CString,decltype(destroy)> temporary(reinterpret_cast<CString*>(storage),destroy);
        return CString(*value);
    };
    if (p->m_nIndex!=-3 && static_cast<unsigned>(p->m_nIndex)+2U>1U) {
        data.m_bAccState=0x300000;
        if (IconCall<int>(pThis,0x1b0)) data.m_bAccState|=6;
        if (IconCall<int>(pThis,0x1d0)) data.m_bAccState|=0x10;
        data.m_strAccName=tooltip(); data.m_nAccRole=0x22; data.m_strAccDefAction=L"DoubleClick";
        return TRUE;
    }
    if (p->m_nIndex==-3) {
        data.m_nAccRole=0x3a; data.m_bAccState|=0x40000000; data.m_strAccDefAction=L"Open";
        if (IconCall<int>(pThis,0x1d8)) { data.m_bAccState|=8; data.m_strAccDefAction=L"Close"; }
        if (p->m_pOwner) data.m_strAccName=p->m_pOwner->m_strText;
    } else {
        // Retail 0x111a01 throws invalid argument if the resource cannot be loaded.
        if (!impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHI_Z(&data.m_strAccName,p->m_nIndex==-1?0x42db:0x42dc)) AfxThrowInvalidArgException();
    }
    data.m_strAccValue=tooltip();
    return TRUE;
}
