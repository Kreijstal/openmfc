#include "detail/RibbonElementSideState.h"
// CMFCRibbonQuickAccessToolBar — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RibbonContainerSupport.h"
#include "detail/RibbonElementSideState.h"
extern "C" CObject* impl__CreateObject_CRuntimeClass__QEAAPEAVCObject__XZ(CRuntimeClass*);
extern "C" void impl__RemoveAll_CMFCRibbonButtonsGroup__QEAAXXZ(CMFCRibbonButtonsGroup*);
extern "C" CMFCRibbonBaseElement* impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(const CMFCRibbonBar*,unsigned,int,int);


#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <limits>

extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonSeparator__SAPEAUCRuntimeClass__XZ();
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(const CMFCRibbonBar*,UINT,int,int);
extern void OpenMfcRibbonGroupRemoveAll(CMFCRibbonButtonsGroup*);
namespace {

using RibbonPointerArray = CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>;
using RibbonUIntList = CList<UINT,UINT>;
void ClearRibbonUIntList(RibbonUIntList* list) { list->RemoveAll(); }
void AppendRibbonUIntList(RibbonUIntList* list, UINT value) { list->AddTail(value); }
void SetRibbonPointerArraySize(RibbonPointerArray* array, INT_PTR size) { array->SetSize(size); }
void AppendRibbonPointer(RibbonPointerArray* array, void* value) { array->Add(static_cast<CMFCRibbonBaseElement*>(value)); }
void RemoveRibbonPointerAt(RibbonPointerArray* array, INT_PTR index) { array->RemoveAt(index); }

} // namespace

extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
    const CObject* pThis, const CRuntimeClass* pClass);
extern "C" CRuntimeClass* MS_ABI
impl__GetThisClass_CMFCRibbonQuickAccessCustomizeButton__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl___1CMFCRibbonButtonsGroup__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__GetVisibleElements_CMFCRibbonButtonsGroup__MEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonButtonsGroup* pThis,CArray<CMFCRibbonBaseElement*,CMFCRibbonBaseElement*>& pElements);
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonButtonsGroup__MEAAXPEAVCDC___Z(
    void* pThis, void* pDC);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement* pThis, CWnd* pParent, CAccessibilityData& data);
extern "C" void MS_ABI impl__OnAccDefaultAction_CMFCRibbonBaseElement__UEAAXXZ(
    CMFCRibbonBaseElement* pThis);
extern "C" void MS_ABI impl__SetKeys_CMFCRibbonBaseElement__UEAAXPEB_W0_Z(
    CMFCRibbonBaseElement* pThis, const wchar_t* lpszKeys, const wchar_t* lpszMenuKeys);
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonButton__MEAAXPEAVCDC___Z(
    void* pThis, void* pDC);
extern "C" void* MS_ABI impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(
    CMFCRibbonBar* pThis);
extern "C" void MS_ABI impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(
    const CWnd* pThis, RECT* pRect);
extern "C" void* impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA;
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerOffice2007__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__GetRibbonQuickAccessToolBarRightMargin_CMFCVisualManagerOffice2007__UEAAHXZ(
    void* pThis);

// SetCommands(CMFCRibbonBar*, const CList<UINT,UINT>&, CMFCRibbonQuickAccessCustomizeButton*)
// is defined further down; Reset/ReplaceCommands forward to it.
extern "C" void MS_ABI impl__SetCommands_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBar__AEBV__CList_II__PEAVCMFCRibbonQuickAccessCustomizeButton___Z(
    void* pThis, void* pRibbonBar, const void* commands, void* pCustomizeButton);
extern "C" int MS_ABI impl__OnSetAccData_CMFCRibbonQuickAccessToolBar__MEAAHJ_Z(
    void* pThis, long nIndex);
extern "C" void MS_ABI impl__RebuildHiddenItems_CMFCRibbonQuickAccessToolBar__IEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__RebuildKeys_CMFCRibbonQuickAccessToolBar__IEAAXXZ(void* pThis);

namespace {

// Retail CMFCRibbonBaseElement members of the QAT used below:
//   +0x40  m_AccData (CAccessibilityData, 0x58 bytes)
//   +0xa0  m_strText            +0xc8  m_rect
//   +0xd8  m_pRibbonBar         +0xf8  m_pParentMenu      +0x118 m_nID
// and of CMFCRibbonQuickAccessCustomizeButton: +0x270 m_arHidden (its ctor,
// mfc140u RVA 0x121e64, builds that CArray right after the 0x270-byte
// CMFCRibbonButton base).
constexpr std::size_t kOffAccData = 0x40;
constexpr std::size_t kOffText = 0xa0;
constexpr std::size_t kOffRect = 0xc8;
constexpr std::size_t kOffRibbonBar = 0xd8;
constexpr std::size_t kOffParentMenu = 0xf8;
constexpr std::size_t kOffHidden = 0x270;
static_assert(sizeof(CAccessibilityData) == 0x58, "retail CAccessibilityData size");
static_assert(offsetof(CWnd, m_hWnd) == 0x40, "CWnd::m_hWnd @+0x40");
static_assert(offsetof(CMFCRibbonBar, m_bQuickAccessToolbarOnTop) == 0x434, "m_bQuickAccessToolbarOnTop");
static_assert(offsetof(CMFCRibbonBar, m_bReplaceFrameCaption) == 0x468, "m_bReplaceFrameCaption");
static_assert(offsetof(CMFCRibbonBar, m_pMainButton) == 0x480, "m_pMainButton");
static_assert(offsetof(CMFCRibbonBar, m_Tabs) == 0x1a58, "m_Tabs");
static_assert(offsetof(CMFCRibbonBar, m_bWindows7Look) == 0x20c8, "m_bWindows7Look");
static_assert(sizeof(CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>) == 0x28,
              "retail CArray size");

template <class T>
T& FieldAt(void* p, std::size_t off) {
    return *reinterpret_cast<T*>(static_cast<unsigned char*>(p) + off);
}

inline CAccessibilityData& AccDataOf(void* pThis) {
    return FieldAt<CAccessibilityData>(pThis, kOffAccData);
}

inline CMFCRibbonBar* RibbonBarOf(void* pThis) {
    return FieldAt<CMFCRibbonBar*>(pThis, kOffRibbonBar);
}

inline bool BarHasWindow(CMFCRibbonBar* pBar) {
    return pBar != nullptr && static_cast<CWnd*>(pBar)->m_hWnd != nullptr;
}

// The CAccessibilityData reset retail inlines at the head of OnSetAccData
// (RVA 0x123380): scalar tail zeroed, then CSimpleStringT::Empty (RVA 0x33b0)
// on name, value, description, keys, help, name again and default action.
void ResetAccData(CAccessibilityData& data) {
    data.m_nAccRole = 0;
    data.m_bAccState = 0;
    data.m_nAccHit = 0;
    data.m_rectAccLocation.SetRectEmpty();
    data.m_ptAccHit.x = 0;
    data.m_ptAccHit.y = 0;
    data.m_strAccName.Empty();
    data.m_strAccValue.Empty();
    data.m_strDescription.Empty();
    data.m_strAccKeys.Empty();
    data.m_strAccHelp.Empty();
    data.m_strAccName.Empty();
    data.m_strAccDefAction.Empty();
}

using ElementArray = CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>;

// GetVisibleElements(arElements) -- the QAT vftable (0x30b528) slot +0x3f0 is
// ?GetVisibleElements@CMFCRibbonButtonsGroup@@ (RVA 0xeb870); called directly.
inline void GetVisibleElements(void* pThis, ElementArray& ar) {
    impl__GetVisibleElements_CMFCRibbonButtonsGroup__MEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
        static_cast<CMFCRibbonButtonsGroup*>(pThis), ar);
}

// The customize button is the group's last element (retail RVA 0x122e20 /
// 0x122be0): DYNAMIC_DOWNCAST to CMFCRibbonQuickAccessCustomizeButton.
void* LastCustomizeButton(CMFCRibbonButtonsGroup* group) {
    const std::int64_t last = group->m_arButtons.GetSize() - 1;
    if (last < 0 || last >= group->m_arButtons.GetSize()) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return nullptr;
    }
    void* element = reinterpret_cast<void**>(group->m_arButtons.GetData())[last];
    if (element == nullptr ||
        !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            static_cast<const CObject*>(element),
            impl__GetThisClass_CMFCRibbonQuickAccessCustomizeButton__SAPEAUCRuntimeClass__XZ())) {
        return nullptr;
    }
    return element;
}

// CMFCVisualManager::GetInstance() as this tree reads it: the exported
// m_pVisManager static (see CMFCRibbonBar.cpp).  GetRibbonQuickAccessToolBar-
// ChevronOffset / -RightMargin (VM slots +0x4b8 / +0x4c0) are inline virtuals
// returning 0 in the base (vftable 0x31c128 holds the `xor eax,eax` stub at
// RVA 0x71e0); of all retail visual managers only CMFCVisualManagerOffice2007
// overrides one of them (RightMargin, RVA 0x1a94d0), so the dispatch is folded
// to IsKindOf.  With no manager yet, retail would create the default
// CMFCVisualManager, whose answer is the base 0.
int VisualManagerQatRightMargin() {
    void* vm = impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA;
    if (vm != nullptr &&
        impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            static_cast<const CObject*>(vm),
            impl__GetThisClass_CMFCVisualManagerOffice2007__SAPEAUCRuntimeClass__XZ())) {
        return impl__GetRibbonQuickAccessToolBarRightMargin_CMFCVisualManagerOffice2007__UEAAHXZ(vm);
    }
    return 0;
}

constexpr int kVisualManagerQatChevronOffset = 0;   // no retail override exists

} // namespace

// Retail mfc140u RVA 0x1226f0.
// Symbol: ??0CMFCRibbonQuickAccessToolBar@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonQuickAccessToolBar__QEAA_XZ(void* pThis) {
    return new(pThis) CMFCRibbonQuickAccessToolBar();
}

// Retail mfc140u RVA 0x1227e0.
// Symbol: ??1CMFCRibbonQuickAccessToolBar@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonQuickAccessToolBar__UEAA_XZ(void* pThis) {
    static_cast<CMFCRibbonQuickAccessToolBar*>(pThis)->CMFCRibbonQuickAccessToolBar::~CMFCRibbonQuickAccessToolBar();
}

// CMFCRibbonQuickAccessToolBar::accDoDefaultAction(VARIANT) -- retail mfc140u
// RVA 0x123640:
//     if (varChild.vt != VT_I4) return E_INVALIDARG;
//     if (varChild.lVal == 0) return S_FALSE;
//     CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
//     GetVisibleElements(ar);                              // vtable +0x3f0
//     int i = varChild.lVal - 1;
//     if (i < 0 || i >= ar.GetSize()) return E_INVALIDARG;
//     if (ar[i] == NULL) return S_FALSE;
//     ar[i]->OnAccDefaultAction();                         // vtable +0x2c8
//     return S_OK;
// The child's OnAccDefaultAction is reached through the CMFCRibbonBaseElement
// slot target (vftable 0x2dc5c0 +0x2c8 = RVA 0x115e0); derived overrides are
// therefore not reached.
// Symbol: ?accDoDefaultAction@CMFCRibbonQuickAccessToolBar@@MEAAJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accDoDefaultAction_CMFCRibbonQuickAccessToolBar__MEAAJUtagVARIANT___Z(
    void* pThis, const void* varChild) {
    const auto* var = static_cast<const VARIANT*>(varChild);
    if (var->vt != VT_I4) return E_INVALIDARG;
    const long lVal = var->lVal;
    if (lVal == 0) return S_FALSE;

    ElementArray ar;
    GetVisibleElements(pThis, ar);
    const std::int64_t index = static_cast<std::int64_t>(lVal) - 1;
    if (static_cast<int>(lVal - 1) < 0 || index >= ar.GetSize()) return E_INVALIDARG;
    CMFCRibbonBaseElement* pElem = ar.GetData()[index];
    if (pElem == nullptr) return S_FALSE;
    impl__OnAccDefaultAction_CMFCRibbonBaseElement__UEAAXXZ(pElem);
    return S_OK;
}

// CMFCRibbonQuickAccessToolBar::accHitTest(long, long, VARIANT*) -- retail
// mfc140u RVA 0x1234c0:
//     if (pvarChild == NULL) return E_INVALIDARG;
//     if (m_pRibbonBar == NULL || m_pRibbonBar->m_hWnd == NULL) return S_FALSE;
//     pvarChild->vt = VT_I4; pvarChild->lVal = 0;
//     CPoint pt(xLeft, yTop); ::ScreenToClient(m_pRibbonBar->m_hWnd, &pt);
//     CArray<...> ar; GetVisibleElements(ar);              // vtable +0x3f0
//     for (int i = 0; i < ar.GetSize(); i++)
//         if (::PtInRect(&ar[i]->m_rect, pt)) {            // +0xc8, no NULL check
//             pvarChild->lVal = i + 1;
//             ar[i]->SetACCData(m_pRibbonBar, m_AccData);  // vtable +0x168
//             break;
//         }
//     return S_OK;
// The child's SetACCData goes to the CMFCRibbonBaseElement slot target
// (vftable 0x2dc5c0 +0x168, RVA 0x11200); derived overrides are not reached.
// Symbol: ?accHitTest@CMFCRibbonQuickAccessToolBar@@MEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CMFCRibbonQuickAccessToolBar__MEAAJJJPEAUtagVARIANT___Z(
    void* pThis, long xLeft, long yTop, void* pVarChild) {
    auto* var = static_cast<VARIANT*>(pVarChild);
    if (var == nullptr) return E_INVALIDARG;
    CMFCRibbonBar* pBar = RibbonBarOf(pThis);
    if (!BarHasWindow(pBar)) return S_FALSE;

    var->vt = VT_I4;
    var->lVal = 0;
    POINT pt = {xLeft, yTop};
    ::ScreenToClient(static_cast<CWnd*>(pBar)->m_hWnd, &pt);

    ElementArray ar;
    GetVisibleElements(pThis, ar);
    for (int i = 0; i < ar.GetSize(); ++i) {
        CMFCRibbonBaseElement* pElem = ar.GetData()[i];
        RECT rect;
        std::memcpy(&rect, reinterpret_cast<unsigned char*>(pElem) + kOffRect, sizeof(rect));
        if (::PtInRect(&rect, pt)) {
            var->lVal = i + 1;
            impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
                pElem, pBar, AccDataOf(pThis));
            break;
        }
    }
    return S_OK;
}

// CMFCRibbonQuickAccessToolBar::accLocation(long*, long*, long*, long*,
// VARIANT) -- retail mfc140u RVA 0x1237c0:
//     if (!pxLeft || !pyTop || !pcxWidth || !pcyHeight) return E_INVALIDARG;
//     if (varChild.vt != VT_I4) return S_OK;
//     if (varChild.lVal == 0) {
//         if (m_pRibbonBar != NULL && m_pRibbonBar->m_hWnd != NULL) {
//             CRect rect = m_rect;                          // +0xc8
//             m_pRibbonBar->ClientToScreen(&rect);          // RVA 0x2a3310
//             *pxLeft = rect.left; *pyTop = rect.top;
//             *pcxWidth = rect.Width(); *pcyHeight = rect.Height();
//         }
//     } else if (varChild.lVal > 0) {
//         OnSetAccData(varChild.lVal);                      // vtable +0x160 (own, RVA 0x123380)
//         <the same four values from m_AccData.m_rectAccLocation (+0x7c)>
//     }
//     return S_OK;
// Symbol: ?accLocation@CMFCRibbonQuickAccessToolBar@@MEAAJPEAJ000UtagVARIANT@@@Z
extern "C" long MS_ABI impl__accLocation_CMFCRibbonQuickAccessToolBar__MEAAJPEAJ000UtagVARIANT___Z(
    void* pThis, long* xLeft, long* yTop, long* cxWidth,
    long* cyHeight, const void* varChild) {
    if (!xLeft || !yTop || !cxWidth || !cyHeight) return E_INVALIDARG;
    const auto* var = static_cast<const VARIANT*>(varChild);
    if (var->vt != VT_I4) return S_OK;

    RECT rect;
    if (var->lVal == 0) {
        CMFCRibbonBar* pBar = RibbonBarOf(pThis);
        if (!BarHasWindow(pBar)) return S_OK;
        std::memcpy(&rect, static_cast<unsigned char*>(pThis) + kOffRect, sizeof(rect));
        impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(pBar, &rect);
    } else if (var->lVal > 0) {
        impl__OnSetAccData_CMFCRibbonQuickAccessToolBar__MEAAHJ_Z(pThis, var->lVal);
        std::memcpy(&rect, &AccDataOf(pThis).m_rectAccLocation, sizeof(rect));
    } else {
        return S_OK;
    }
    *xLeft = rect.left;
    *yTop = rect.top;
    *cxWidth = rect.right - rect.left;
    *cyHeight = rect.bottom - rect.top;
    return S_OK;
}

// CMFCRibbonQuickAccessToolBar::accNavigate(long, VARIANT, VARIANT*) -- retail
// mfc140u RVA 0x1238d0:
//     pvarEndUpAt->vt = VT_EMPTY;
//     if (varStart.vt != VT_I4) return E_INVALIDARG;
//     CArray<...> ar; GetVisibleElements(ar);              // vtable +0x3f0
//     switch (navDir) {
//     case NAVDIR_RIGHT: case NAVDIR_NEXT:                 // 4, 5
//         if (varStart.lVal != 0) {
//             vt = VT_I4; lVal = varStart.lVal + 1;
//             if (lVal <= ar.GetSize()) return S_OK;
//             vt = VT_EMPTY; return S_FALSE;
//         }
//         m_pRibbonBar->GetVisibleContextCaptions(arCaptions);   // RVA 0xe47f0
//         pTarget = (arCaptions.GetSize() > 0 && arCaptions[0] != NULL)
//                 ? arCaptions[0] : &m_pRibbonBar->m_Tabs;          // bar +0x1a58
//         break;
//     case NAVDIR_LEFT: case NAVDIR_PREVIOUS:              // 3, 6
//         if (varStart.lVal != 0) {
//             vt = VT_I4; lVal = varStart.lVal - 1;
//             if (lVal > 0) return S_OK;
//             vt = VT_EMPTY; return S_FALSE;
//         }
//         pTarget = m_pRibbonBar->m_pMainButton;           // bar +0x480
//         if (pTarget == NULL) return S_FALSE;
//         break;
//     case NAVDIR_FIRSTCHILD: if (varStart.lVal != 0) return S_FALSE; vt = VT_I4; lVal = 1; return S_OK;
//     case NAVDIR_LASTCHILD:  if (varStart.lVal != 0) return S_FALSE; vt = VT_I4; lVal = ar.GetSize(); return S_OK;
//     default: return S_FALSE;
//     }
//     vt = VT_DISPATCH; pTarget->ExternalAddRef();          // RVA 0x26cd80
//     pdispVal = pTarget->GetInterface(&IID_IDispatch);     // RVA 0x26ce40
//     return S_OK;
// The validation, VT_EMPTY pre-write, index stepping and FIRST/LASTCHILD
// answers are exact.  Deviation (as in CMFCRibbonPanel::accNavigate and
// CMFCRibbonTabsGroup::accNavigate): the lVal == 0 sibling branches hand back
// a CCmdTarget IDispatch, but OpenMFC's ribbon elements derive from CObject and
// carry none, so those branches return S_FALSE with VT_EMPTY (which is also
// retail's answer for a NULL main button).
// Symbol: ?accNavigate@CMFCRibbonQuickAccessToolBar@@MEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonQuickAccessToolBar__MEAAJJUtagVARIANT__PEAU2__Z(
    void* pThis, long navDir, const void* varStart, void* pVarEnd) {
    auto* end = static_cast<VARIANT*>(pVarEnd);
    const auto* start = static_cast<const VARIANT*>(varStart);
    end->vt = VT_EMPTY;
    if (start->vt != VT_I4) return E_INVALIDARG;

    ElementArray ar;
    GetVisibleElements(pThis, ar);
    const long lStart = start->lVal;
    switch (navDir) {
    case 4:   // NAVDIR_RIGHT
    case 5:   // NAVDIR_NEXT
        if (lStart != 0) {
            end->vt = VT_I4;
            end->lVal = lStart + 1;
            if (static_cast<std::int64_t>(end->lVal) <= ar.GetSize()) return S_OK;
            end->vt = VT_EMPTY;
            return S_FALSE;
        }
        return S_FALSE;   // context caption / tabs group: no IDispatch (see above)
    case 3:   // NAVDIR_LEFT
    case 6:   // NAVDIR_PREVIOUS
        if (lStart != 0) {
            end->vt = VT_I4;
            end->lVal = lStart - 1;
            if (end->lVal > 0) return S_OK;
            end->vt = VT_EMPTY;
            return S_FALSE;
        }
        return S_FALSE;   // main button: NULL, or no IDispatch (see above)
    case 7:   // NAVDIR_FIRSTCHILD
        if (lStart != 0) return S_FALSE;
        end->vt = VT_I4;
        end->lVal = 1;
        return S_OK;
    case 8:   // NAVDIR_LASTCHILD
        if (lStart != 0) return S_FALSE;
        end->vt = VT_I4;
        end->lVal = static_cast<long>(ar.GetSize());
        return S_OK;
    default:
        return S_FALSE;
    }
}

// Retail mfc140u RVA 0x122fe0.
// Symbol: ?Add@CMFCRibbonQuickAccessToolBar@@IEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__Add_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(
    void* pThis, void* pElement) {
    auto* qat=static_cast<CMFCRibbonQuickAccessToolBar*>(pThis); auto* source=static_cast<CMFCRibbonBaseElement*>(pElement);
    auto* clone=static_cast<CMFCRibbonBaseElement*>(source->GetRuntimeClass()->CreateObject());
    openmfc::ribbon_side::CallCopyFrom(clone,*source); clone->m_pRibbonBar=qat->m_pRibbonBar;
    openmfc::ribbon_side::CallSetOriginal(clone,source->m_pOriginal ? source->m_pOriginal : source);
    clone->m_bQuickAccessMode=TRUE; qat->m_arButtons.InsertAt(qat->m_arButtons.GetSize()-1,clone);
    impl__RebuildKeys_CMFCRibbonQuickAccessToolBar__IEAAXXZ(qat);
}

// Retail mfc140u RVA 0x1226b0.
// Symbol: ?CreateObject@CMFCRibbonQuickAccessToolBar@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCRibbonQuickAccessToolBar__SAPEAVCObject__XZ() {
    return new CMFCRibbonQuickAccessToolBar();
}

// CMFCRibbonQuickAccessToolBar::get_accChildCount(long*) -- retail mfc140u
// RVA 0x123730:
//     if (pcountChildren == NULL) return E_INVALIDARG;
//     CArray<...> ar; GetVisibleElements(ar);              // vtable +0x3f0
//     *pcountChildren = (long)ar.GetSize();
//     return S_OK;
// Symbol: ?get_accChildCount@CMFCRibbonQuickAccessToolBar@@MEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CMFCRibbonQuickAccessToolBar__MEAAJPEAJ_Z(
    void* pThis, long* pcountChildren) {
    if (pcountChildren == nullptr) return E_INVALIDARG;
    ElementArray ar;
    GetVisibleElements(pThis, ar);
    *pcountChildren = static_cast<long>(ar.GetSize());
    return S_OK;
}

// CMFCRibbonQuickAccessToolBar::get_accParent(IDispatch**) -- retail mfc140u
// RVA 0xd8470 (identical-code-folded with the application-button / context-
// caption versions):
//     if (ppdispParent == NULL) return E_INVALIDARG;
//     *ppdispParent = NULL;
//     if (m_pRibbonBar == NULL || m_pRibbonBar->m_hWnd == NULL) return S_FALSE;
//     IDispatch* p = m_pRibbonBar->GetAccessibleDispatch();   // RVA 0xe2230
//     if (p != NULL) *ppdispParent = p;
//     return S_OK;
// Symbol: ?get_accParent@CMFCRibbonQuickAccessToolBar@@MEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCRibbonQuickAccessToolBar__MEAAJPEAPEAUIDispatch___Z(
    void* pThis, void** ppdispParent) {
    if (ppdispParent == nullptr) return E_INVALIDARG;
    *ppdispParent = nullptr;
    CMFCRibbonBar* pBar = RibbonBarOf(pThis);
    if (!BarHasWindow(pBar)) return S_FALSE;
    void* pDisp = impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(pBar);
    if (pDisp != nullptr) *ppdispParent = pDisp;
    return S_OK;
}

// Retail mfc140u RVA 0x122b90.
// Symbol: ?GetActualWidth@CMFCRibbonQuickAccessToolBar@@IEBAHXZ
extern "C" int MS_ABI impl__GetActualWidth_CMFCRibbonQuickAccessToolBar__IEBAHXZ(
    const void* pThis) {
    const auto* group = static_cast<const CMFCRibbonButtonsGroup*>(pThis);
    if (group->m_arButtons.GetSize() == 0) {
        return 0;
    }
    if (group->m_arButtons.GetSize() < 0) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return 0;
    }
    const std::int64_t lastIndex = group->m_arButtons.GetSize() - 1;
    if (lastIndex >= group->m_arButtons.GetSize()) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return 0;
    }
    const auto* elements = reinterpret_cast<void* const*>(group->m_arButtons.GetData());
    const auto* last = static_cast<const CMFCRibbonBaseElement*>(
        elements[lastIndex]);
    const auto* selfRect = static_cast<const CMFCRibbonBaseElement*>(pThis);
    return last->m_rect.right - selfRect->m_rect.left;
}

// Retail mfc140u RVA 0x122b00.
// Symbol: ?GetCommands@CMFCRibbonQuickAccessToolBar@@IEAAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__GetCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(
    void* pThis, void* pList) {
    auto* group = static_cast<CMFCRibbonButtonsGroup*>(pThis);
    auto* list = static_cast<RibbonUIntList*>(pList);
    ClearRibbonUIntList(list);
    auto* const separatorClass = impl__GetThisClass_CMFCRibbonSeparator__SAPEAUCRuntimeClass__XZ();
    auto* const elements = reinterpret_cast<void**>(group->m_arButtons.GetData());
    for (std::int64_t i = 0; i < group->m_arButtons.GetSize(); ++i) {
        void* element = elements[i];
        const auto id = *reinterpret_cast<const std::uint32_t*>(
            static_cast<const unsigned char*>(element) + 0x118);
        if (id != 0 || impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                           static_cast<const CObject*>(element), separatorClass)) {
            AppendRibbonUIntList(list, id);
        }
    }
}

// Retail mfc140u RVA 0x123130.
// Symbol: ?GetDefaultCommands@CMFCRibbonQuickAccessToolBar@@IEAAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__GetDefaultCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(
    void* pThis, void* pList) {
    auto* qat = static_cast<CMFCRibbonQuickAccessToolBar*>(pThis);
    auto* list = static_cast<RibbonUIntList*>(pList);
    ClearRibbonUIntList(list);
    const auto* commands = reinterpret_cast<const std::uint32_t*>(qat->m_DefaultState.m_arCommands.GetData());
    const auto* visible = reinterpret_cast<const std::uint32_t*>(qat->m_DefaultState.m_arVisible.GetData());
    const std::int64_t count = qat->m_DefaultState.m_arCommands.GetSize();
    for (std::int64_t i = 0; i < count; ++i) {
        if (i >= qat->m_DefaultState.m_arVisible.GetSize()) {
            impl__AfxThrowInvalidArgException__YAXXZ();
            return;
        }
        if (visible[i] != 0) {
            AppendRibbonUIntList(list, commands[i]);
        }
    }
}

// Retail RVA 0x122d60 (mfc140u) calls base sizing and consults ribbon-bar and
// global sizing state before returning CSize. This safe placeholder zeroes the
// hidden result and preserves its ABI return pointer; it is not the retail size.
// Symbol: ?GetRegularSize@CMFCRibbonQuickAccessToolBar@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" void* MS_ABI impl__GetRegularSize_CMFCRibbonQuickAccessToolBar__MEAA_AVCSize__PEAVCDC___Z(
    void* /*pThis*/, void* pResult, void* /*pDC*/) {
    if (pResult != nullptr) {
        *static_cast<std::int64_t*>(pResult) = 0;
    }
    return pResult;
}

// Retail mfc140u RVA 0x122be0.
// Symbol: ?OnAfterChangeRect@CMFCRibbonQuickAccessToolBar@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonQuickAccessToolBar__MEAAXPEAVCDC___Z(
    void* pThis, void* pDC) {
    impl__OnAfterChangeRect_CMFCRibbonButtonsGroup__MEAAXPEAVCDC___Z(pThis, pDC);
    impl__RebuildHiddenItems_CMFCRibbonQuickAccessToolBar__IEAAXXZ(pThis);

    auto* group = static_cast<CMFCRibbonButtonsGroup*>(pThis);
    auto* qat = static_cast<CMFCRibbonQuickAccessToolBar*>(pThis);
    std::memcpy(&qat->m_rectCommands, static_cast<unsigned char*>(pThis) + kOffRect,
                sizeof(CRect));
    if (group->m_arButtons.GetSize() <= 0) return;

    void* pCustomize = LastCustomizeButton(group);
    RECT rect;
    std::memcpy(&rect, static_cast<unsigned char*>(pCustomize) + kOffRect, sizeof(rect));
    qat->m_rectCommands.right = rect.left;

    if (group->m_arButtons.GetSize() > 1) {
        CMFCRibbonBar* pBar = RibbonBarOf(pThis);
        if (pBar->m_bQuickAccessToolbarOnTop && pBar->m_bReplaceFrameCaption) {
            if (!pBar->m_bWindows7Look) {
                ::OffsetRect(&rect, kVisualManagerQatChevronOffset, 0);
            }
            if (VisualManagerQatRightMargin() > 0) {
                rect.top -= 2;
                rect.bottom--;
            }
        } else {
            ::OffsetRect(&rect, 6, 0);
            rect.bottom++;
        }
    }
    std::memcpy(static_cast<unsigned char*>(pCustomize) + kOffRect, &rect, sizeof(rect));
    openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,void*)>(pCustomize,0x258)(pCustomize,pDC);
}

// CMFCRibbonQuickAccessToolBar::OnSetAccData(long) -- retail mfc140u RVA
// 0x123380:
//     m_AccData reset (see ResetAccData);
//     if (m_pRibbonBar == NULL || m_pRibbonBar->m_hWnd == NULL) return FALSE;
//     CArray<...> ar; GetVisibleElements(ar);              // vtable +0x3f0
//     int i = nIndex - 1;
//     if (i < 0 || i >= ar.GetSize()) return FALSE;
//     return ar[i]->SetACCData(m_pRibbonBar, m_AccData);   // vtable +0x168
// The child's SetACCData goes to the CMFCRibbonBaseElement slot target
// (vftable 0x2dc5c0 +0x168, RVA 0x11200).
// Symbol: ?OnSetAccData@CMFCRibbonQuickAccessToolBar@@MEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CMFCRibbonQuickAccessToolBar__MEAAHJ_Z(
    void* pThis, long nIndex) {
    CAccessibilityData& data = AccDataOf(pThis);
    ResetAccData(data);
    CMFCRibbonBar* pBar = RibbonBarOf(pThis);
    if (!BarHasWindow(pBar)) return FALSE;

    ElementArray ar;
    GetVisibleElements(pThis, ar);
    const std::int64_t index = static_cast<std::int64_t>(nIndex) - 1;
    if (static_cast<int>(nIndex - 1) < 0 || index >= ar.GetSize()) return FALSE;
    return impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
        ar.GetData()[index], pBar, data);
}

// Retail mfc140u RVA 0x122e20.
// Symbol: ?RebuildHiddenItems@CMFCRibbonQuickAccessToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__RebuildHiddenItems_CMFCRibbonQuickAccessToolBar__IEAAXXZ(
    void* pThis) {
    auto* group = static_cast<CMFCRibbonButtonsGroup*>(pThis);
    if (group->m_arButtons.GetSize() == 0) return;
    void* pCustomize = LastCustomizeButton(group);
    auto* hidden = &FieldAt<RibbonPointerArray>(pCustomize, kOffHidden);
    SetRibbonPointerArraySize(hidden, 0);

    for (int i = 0; i < group->m_arButtons.GetSize() - 1; ++i) {
        void* pElem = reinterpret_cast<void**>(group->m_arButtons.GetData())[i];
        RECT rect;
        std::memcpy(&rect, static_cast<unsigned char*>(pElem) + kOffRect, sizeof(rect));
        if (::IsRectEmpty(&rect)) {
            AppendRibbonPointer(hidden, pElem);
        }
    }
    if (hidden->GetSize() > 0 && FieldAt<void*>(pThis, kOffParentMenu) == nullptr) {
        AppendRibbonPointer(hidden, pCustomize);
    }
}

// Retail mfc140u RVA 0x1231c0.
// Symbol: ?RebuildKeys@CMFCRibbonQuickAccessToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__RebuildKeys_CMFCRibbonQuickAccessToolBar__IEAAXXZ(
    void* pThis) {
    auto* group = static_cast<CMFCRibbonButtonsGroup*>(pThis);
    for (int i = 0; i < group->m_arButtons.GetSize() - 1; ++i) {
        if (i >= group->m_arButtons.GetSize()) {
            impl__AfxThrowInvalidArgException__YAXXZ();
            return;
        }
        auto* pElem = static_cast<CMFCRibbonBaseElement*>(
            reinterpret_cast<void**>(group->m_arButtons.GetData())[i]);
        CString strKeys;
        if (i < 9) {
            strKeys.Format(L"%d", i + 1);
        } else if (i < 18) {
            strKeys.Format(L"0%d", 18 - i);
        } else if (i - 18 < 26) {
            const wchar_t keys[3] = {static_cast<wchar_t>(L'0' + (i - 18) / 26),
                                     static_cast<wchar_t>(L'a' + (i - 18) % 26), 0};
            strKeys = keys;
        }
        openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,const wchar_t*,const wchar_t*)>(pElem,0x180)(pElem,strKeys.GetString(),nullptr);
    }
}

// Retail mfc140u RVA 0x123090.
// Symbol: ?Remove@CMFCRibbonQuickAccessToolBar@@IEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__Remove_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(
    void* pThis, void* pElement) {
    auto* group = static_cast<CMFCRibbonButtonsGroup*>(pThis);
    const std::int64_t count = group->m_arButtons.GetSize() - 1;
    for (int i = 0; i < count; ++i) {
        if (i >= group->m_arButtons.GetSize()) {
            impl__AfxThrowInvalidArgException__YAXXZ();
            return;
        }
        void* p = reinterpret_cast<void**>(group->m_arButtons.GetData())[i];
        if (FieldAt<std::uint32_t>(p, 0x118) != FieldAt<std::uint32_t>(pElement, 0x118)) continue;

        RemoveRibbonPointerAt(&group->m_arButtons, i);
        using DeletingDtor = void* (MS_ABI *)(void*, unsigned int);
        void** vtable = *static_cast<void***>(p);
        reinterpret_cast<DeletingDtor>(vtable[1])(p, 1);
        impl__RebuildHiddenItems_CMFCRibbonQuickAccessToolBar__IEAAXXZ(pThis);
        impl__RebuildKeys_CMFCRibbonQuickAccessToolBar__IEAAXXZ(pThis);
        return;
    }
}

// CMFCRibbonQuickAccessToolBar::ReplaceCommands(const CList<UINT,UINT>&) --
// retail mfc140u RVA 0x122f40 is the tail call
//     SetCommands(m_pRibbonBar /* +0xd8 */, lstCommands, (CMFCRibbonQuickAccessCustomizeButton*)NULL);
// Symbol: ?ReplaceCommands@CMFCRibbonQuickAccessToolBar@@IEAAXAEBV?$CList@II@@@Z
extern "C" void MS_ABI impl__ReplaceCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEBV__CList_II___Z(
    void* pThis, const void* commands) {
    impl__SetCommands_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBar__AEBV__CList_II__PEAVCMFCRibbonQuickAccessCustomizeButton___Z(
        pThis, RibbonBarOf(pThis), commands, nullptr);
}

// Retail mfc140u RVA 0x122f60.
// Symbol: ?ResetCommands@CMFCRibbonQuickAccessToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__ResetCommands_CMFCRibbonQuickAccessToolBar__IEAAXXZ(
    void* pThis) {
    RibbonUIntList list;
    impl__GetDefaultCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(pThis, &list);
    impl__SetCommands_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBar__AEBV__CList_II__PEAVCMFCRibbonQuickAccessCustomizeButton___Z(
        pThis, RibbonBarOf(pThis), &list, nullptr);
    ClearRibbonUIntList(&list);
}

// CMFCRibbonQuickAccessToolBar::SetACCData(CWnd*, CAccessibilityData&) --
// retail mfc140u RVA 0x123300:
//     CMFCRibbonBaseElement::SetACCData(pParent, data);     // RVA 0x11200
//     if (m_strText.IsEmpty())                              // +0xa0
//         data.m_strAccName = L"Quick Access Toolbar";      // literal at RVA 0x341b98
//     else
//         data.m_strAccName = m_strText;
//     data.m_strAccValue = data.m_strAccName;
//     data.m_nAccRole = ROLE_SYSTEM_TOOLBAR (0x16); data.m_bAccState = 0;
//     return TRUE;
// Symbol: ?SetACCData@CMFCRibbonQuickAccessToolBar@@MEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonQuickAccessToolBar__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, void* pParent, void* pData) {
    auto& data = *static_cast<CAccessibilityData*>(pData);
    impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
        static_cast<CMFCRibbonBaseElement*>(pThis), static_cast<CWnd*>(pParent), data);
    const CString& strText = FieldAt<CString>(pThis, kOffText);
    if (strText.GetLength() == 0) {
        data.m_strAccName = L"Quick Access Toolbar";
    } else {
        data.m_strAccName = strText;
    }
    data.m_strAccValue = data.m_strAccName;
    data.m_nAccRole = 0x16;
    data.m_bAccState = 0;
    return TRUE;
}

// Retail mfc140u RVA 0x1228a0.
// Symbol: ?SetCommands@CMFCRibbonQuickAccessToolBar@@IEAAXPEAVCMFCRibbonBar@@AEBV?$CList@II@@PEAVCMFCRibbonQuickAccessCustomizeButton@@@Z
extern "C" void MS_ABI impl__SetCommands_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBar__AEBV__CList_II__PEAVCMFCRibbonQuickAccessCustomizeButton___Z(
    void* pThis, void* pRibbonBar, const void* commands,
    void* pCustomizeButton) {
    auto* qat=static_cast<CMFCRibbonQuickAccessToolBar*>(pThis);
    bool supplied=pCustomizeButton!=nullptr;
    auto* customize=static_cast<CMFCRibbonBaseElement*>(pCustomizeButton);
    if(!customize) {
        if(qat->m_arButtons.IsEmpty()) return;
        customize=static_cast<CMFCRibbonBaseElement*>(LastCustomizeButton(qat));
        qat->m_arButtons.RemoveAt(qat->m_arButtons.GetSize()-1);
    }
    OpenMfcRibbonGroupRemoveAll(qat); qat->m_pRibbonBar=static_cast<CMFCRibbonBar*>(pRibbonBar);
    bool defaults=supplied && qat->m_DefaultState.m_arCommands.GetSize()==0;
    auto& list=*static_cast<const CList<UINT,UINT>*>(commands);
    for(auto position=list.GetHeadPosition();position.pNode;) {
        UINT id=list.GetNext(position); CMFCRibbonBaseElement* clone;
        if(id==0) clone=new CMFCRibbonSeparator(TRUE);
        else {
            auto* source=impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(qat->m_pRibbonBar,id,FALSE,FALSE);
            if(!source) continue;
            clone=static_cast<CMFCRibbonBaseElement*>(source->GetRuntimeClass()->CreateObject());
            openmfc::ribbon_side::CallCopyFrom(clone,*source);
            clone->m_pRibbonBar=qat->m_pRibbonBar; // retail 0x122a29 precedes the callback
            openmfc::ribbon_side::CallSetOriginal(clone,source);
            if(defaults) { qat->m_DefaultState.m_arCommands.Add(id); qat->m_DefaultState.m_arVisible.Add(TRUE); }
        }
        clone->m_pRibbonBar=qat->m_pRibbonBar; clone->m_bQuickAccessMode=TRUE; qat->m_arButtons.Add(clone);
    }
    customize->m_pRibbonBar=qat->m_pRibbonBar; qat->m_arButtons.Add(customize);
    impl__RebuildKeys_CMFCRibbonQuickAccessToolBar__IEAAXXZ(qat);
}

// Retail mfc140u RVA 0x122830.
// Symbol: ?SetCommands@CMFCRibbonQuickAccessToolBar@@IEAAXPEAVCMFCRibbonBar@@AEBV?$CList@II@@PEB_W@Z
extern "C" void MS_ABI impl__SetCommands_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBar__AEBV__CList_II__PEB_W_Z(
    void* /*pThis*/, void* /*pRibbonBar*/, const void* /*commands*/,
    const wchar_t* /*toolTip*/) {}
