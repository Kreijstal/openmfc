// CMFCRibbonTabsGroup — OpenMFC implementation.
// This type has no OpenMFC class declaration; retail field offsets used here
// are represented by the local shadow views below.

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <cstddef>
#include <cstdlib>
#include <cstring>
extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();
extern "C" void* MS_ABI impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(
    CMFCRibbonBar* pThis);

// CMFCRibbonButtonsGroup's inherited CArray is a CObject-derived MFC array:
// vfptr, data, size, capacity, grow-by.  The array occupies +0x180 in the
// retail group; the 0x670 allocation size is visible in CreateObject.
struct S_RibbonArrayView {
    void* vfptr;
    void* data;
    long long size;
    long long capacity;
    long long growBy;
};
static_assert(sizeof(S_RibbonArrayView) == 0x28, "retail CArray size");
static_assert(offsetof(S_RibbonArrayView, data) == 0x08, "retail CArray data @+8");
static_assert(offsetof(S_RibbonArrayView, size) == 0x10, "retail CArray size @+0x10");

struct S_CMFCRibbonTabsGroupLayout {
    unsigned char baseThroughParent[0xd8];
    void* m_pParentRibbonBar;                  // +0xd8
    unsigned char baseTail[0xa0];              // through +0x17f
    S_RibbonArrayView m_arButtons;             // +0x180
    unsigned char toolbarImagesAndTail[0x4c8];// total retail size 0x670
};
static_assert(offsetof(S_CMFCRibbonTabsGroupLayout, m_pParentRibbonBar) == 0xd8,
              "CMFCRibbonBaseElement::m_pRibbonBar @+0xd8");
static_assert(offsetof(S_CMFCRibbonTabsGroupLayout, m_arButtons) == 0x180,
              "CMFCRibbonButtonsGroup::m_arButtons @+0x180");
static_assert(offsetof(S_CMFCRibbonTabsGroupLayout, m_arButtons) +
                  offsetof(S_RibbonArrayView, data) == 0x188,
              "m_arButtons data @+0x188");
static_assert(offsetof(S_CMFCRibbonTabsGroupLayout, m_arButtons) +
                  offsetof(S_RibbonArrayView, size) == 0x190,
              "m_arButtons size @+0x190");
static_assert(sizeof(S_CMFCRibbonTabsGroupLayout) == 0x670,
              "CMFCRibbonTabsGroup retail allocation size");

struct S_RibbonCategoryView {
    unsigned char beforeVisible[0xa8];
    int visible;
    unsigned char beforeTab[0xd8 - 0xac];
    unsigned char embeddedTab[0x180];
};
static_assert(offsetof(S_RibbonCategoryView, visible) == 0xa8,
              "CMFCRibbonCategory::m_bIsVisible @+0xa8");
static_assert(offsetof(S_RibbonCategoryView, embeddedTab) == 0xd8,
              "CMFCRibbonCategory::m_Tab @+0xd8");
static_assert(offsetof(S_RibbonCategoryView, embeddedTab) + 0xc8 == 0x1a0,
              "embedded tab rect @category+0x1a0");
static_assert(sizeof(CAccessibilityData) == 0x58, "retail CAccessibilityData size");
static_assert(offsetof(CAccessibilityData, m_strAccName) == 0x00, "acc name @+0x00");
static_assert(offsetof(CAccessibilityData, m_strAccValue) == 0x08, "acc value @+0x08");
static_assert(offsetof(CAccessibilityData, m_strDescription) == 0x10, "description @+0x10");
static_assert(offsetof(CAccessibilityData, m_strAccKeys) == 0x18, "acc keys @+0x18");
static_assert(offsetof(CAccessibilityData, m_strAccHelp) == 0x20, "acc help @+0x20");
static_assert(offsetof(CAccessibilityData, m_strAccDefAction) == 0x28,
              "CAccessibilityData::m_strAccDefAction @+0x28");
static_assert(offsetof(CAccessibilityData, m_nAccRole) == 0x30, "acc role @+0x30");
static_assert(offsetof(CAccessibilityData, m_bAccState) == 0x34, "acc state @+0x34");
static_assert(offsetof(CAccessibilityData, m_nAccHit) == 0x38, "acc hit @+0x38");
static_assert(offsetof(CAccessibilityData, m_rectAccLocation) == 0x3c, "acc rect @+0x3c");
static_assert(offsetof(CAccessibilityData, m_ptAccHit) == 0x4c, "acc point @+0x4c");

namespace {

// CArray::SetSize for pointer arrays, using the retail CArray field offsets
// above.  Retail frees a zero-sized array and grows a non-empty array in
// pointer-sized slots; allocation failures leave the prior allocation intact.
bool SetPointerArraySize(S_RibbonArrayView* array, long long newSize) {
    if (newSize < 0) return false;

    if (newSize == 0) {
        std::free(array->data);
        array->data = nullptr;
        array->size = 0;
        array->capacity = 0;
        return true;
    }

    if (array->data == nullptr) {
        const long long newCapacity = newSize > array->growBy ? newSize : array->growBy;
        void* data = std::calloc(static_cast<size_t>(newCapacity), sizeof(void*));
        if (data == nullptr) {
            impl__AfxThrowMemoryException__YAXXZ();
            return false;
        }
        array->data = data;
        array->size = newSize;
        array->capacity = newCapacity;
        return true;
    }

    if (newSize <= array->capacity) {
        if (newSize > array->size) {
            std::memset(static_cast<unsigned char*>(array->data) +
                            array->size * static_cast<long long>(sizeof(void*)),
                        0, static_cast<size_t>((newSize - array->size) *
                                               static_cast<long long>(sizeof(void*))));
        }
        array->size = newSize;
        return true;
    }

    long long grow = array->growBy;
    if (grow == 0) {
        grow = (array->size + 7) / 8;
        if (grow < 4) grow = 4;
        if (grow > 1024) grow = 1024;
    }
    const long long newCapacity =
        newSize < array->capacity + grow ? array->capacity + grow : newSize;
    void* data = std::realloc(array->data,
                              static_cast<size_t>(newCapacity) * sizeof(void*));
    if (data == nullptr) {
        impl__AfxThrowMemoryException__YAXXZ();
        return false;
    }
    std::memset(static_cast<unsigned char*>(data) +
                    array->size * static_cast<long long>(sizeof(void*)),
                0, static_cast<size_t>((newSize - array->size) *
                                       static_cast<long long>(sizeof(void*))));
    array->data = data;
    array->size = newSize;
    array->capacity = newCapacity;
    return true;
}

bool AppendPointer(S_RibbonArrayView* array, void* value) {
    const long long index = array->size;
    if (!SetPointerArraySize(array, index + 1)) return false;
    static_cast<void**>(array->data)[index] = value;
    return true;
}

// The CAccessibilityData reset retail inlines at the head of OnSetAccData
// (RVA 0xebc30) and SetACCData (RVA 0xebb50), in its exact order: the scalar
// tail (+0x30 role/state as one qword, +0x38 hit, +0x3c rect, +0x4c point) is
// zeroed, then CSimpleStringT::Empty (RVA 0x33b0) runs on name, value,
// description, keys, help, name again, and default action.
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

} // namespace

// CMFCRibbonBaseElement::m_AccData (+0x40) and m_rect (+0xc8) of the retail
// group, and the CMFCRibbonBar fields accNavigate reads.  The bar layout is the
// retail one OpenMFC declares (sizeof 8400): +0x480 m_pMainButton, +0xb08
// m_pActiveCategory, the m_TabElements group at +0x498 (its m_arButtons data at
// +0x620 / size +0x628), the embedded QAT at +0x1380 whose m_bIsVisible (base
// element +0x15c) is +0x14dc.
constexpr size_t kOffAccData = 0x40;
// oleacc.h NAVDIR_* values (retail's `sub $3 / sub $1 ...` dispatch chain).
constexpr long NAVDIR_LEFT = 3, NAVDIR_RIGHT = 4, NAVDIR_NEXT = 5, NAVDIR_PREVIOUS = 6,
               NAVDIR_FIRSTCHILD = 7, NAVDIR_LASTCHILD = 8;
constexpr size_t kOffRect = 0xc8;
static_assert(offsetof(CWnd, m_hWnd) == 0x40, "CWnd::m_hWnd @+0x40");
static_assert(offsetof(CMFCRibbonBar, m_pMainButton) == 0x480, "m_pMainButton @+0x480");
static_assert(offsetof(CMFCRibbonBar, m_TabElements) == 0x498, "m_TabElements @+0x498");
static_assert(offsetof(CMFCRibbonBar, m_TabElements) + 0x188 == 0x620, "tab elements data @+0x620");
static_assert(offsetof(CMFCRibbonBar, m_pActiveCategory) == 0xb08, "m_pActiveCategory @+0xb08");
static_assert(offsetof(CMFCRibbonBar, m_QAToolbar) == 0x1380, "m_QAToolbar @+0x1380");

inline CAccessibilityData& AccDataOf(void* pThis) {
    return *reinterpret_cast<CAccessibilityData*>(static_cast<unsigned char*>(pThis) + kOffAccData);
}

extern "C" int MS_ABI impl__SetACCData_CMFCRibbonTab__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonTab* pThis, CWnd* pParentWnd, CAccessibilityData& data);
extern "C" void MS_ABI impl__OnAccDefaultAction_CMFCRibbonTab__UEAAXXZ(CMFCRibbonTab* pThis);
extern "C" void MS_ABI impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(
    const CWnd* pThis, RECT* pRect);

// Symbol: ??0CMFCRibbonTabsGroup@@QEAA@PEAVCMFCRibbonBaseElement@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonTabsGroup__QEAA_PEAVCMFCRibbonBaseElement___Z(
    void* pThis, void* pBaseElement) {
    (void)pBaseElement;
    return pThis;
}
// Symbol: ??0CMFCRibbonTabsGroup@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonTabsGroup__QEAA_XZ(void* pThis) {
    return pThis;
}

// Retail mfc140u RVA 0xeba20 allocates 0x670 bytes and invokes the no-argument
// constructor, but OpenMFC has no correctly-sized CMFCRibbonButtonsGroup base or local ribbon
// vtable with which to construct that object. Keep dynamic creation explicit.
// STUB: needs a retail-layout CMFCRibbonButtonsGroup base ctor and the group vftable (0x300ab8).
// Symbol: ?CreateObject@CMFCRibbonTabsGroup@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonTabsGroup__SAPEAVCObject__XZ() {
    return nullptr;
}

// Retail mfc140u RVA 0xebb20 clears the inherited button array, adjusts the
// vptr to the base, then runs CMFCRibbonButtonsGroup's destructor (which also
// destroys image/list members not modeled by the OpenMFC placeholder). Release
// the button-array allocation owned by UpdateTabs, but do not invoke that
// incompatible base destructor.
// Symbol: ??1CMFCRibbonTabsGroup@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonTabsGroup__UEAA_XZ(void* pThis) {
    if (pThis == nullptr) return;
    auto* layout = reinterpret_cast<S_CMFCRibbonTabsGroupLayout*>(pThis);
    SetPointerArraySize(&layout->m_arButtons, 0);
}

// CMFCRibbonTabsGroup::OnSetAccData(long) -- retail mfc140u RVA 0xebc30:
//     m_AccData reset (see ResetAccData);
//     if (m_pRibbonBar (+0xd8) == NULL || m_pRibbonBar->m_hWnd == NULL) return FALSE;
//     int i = nIndex - 1;
//     if (i < 0 || i >= m_arButtons.GetSize()) return FALSE;
//     return m_arButtons[i]->SetACCData(m_pRibbonBar, m_AccData);   // vtable +0x168
// The m_arButtons entries are the categories' embedded CMFCRibbonTab objects
// (see UpdateTabs below); slot +0x168 of the CMFCRibbonTab vftable (0x301bd0)
// is ?SetACCData@CMFCRibbonTab@@ (RVA 0xec690), called here directly.
// Symbol: ?OnSetAccData@CMFCRibbonTabsGroup@@MEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CMFCRibbonTabsGroup__MEAAHJ_Z(
    void* pThis, long nIndex) {
    auto* layout = reinterpret_cast<S_CMFCRibbonTabsGroupLayout*>(pThis);
    CAccessibilityData& data = AccDataOf(pThis);
    ResetAccData(data);

    auto* parentBar = static_cast<CWnd*>(
        reinterpret_cast<CMFCRibbonBar*>(layout->m_pParentRibbonBar));
    if (parentBar == nullptr || parentBar->m_hWnd == nullptr) return FALSE;
    const long long index = static_cast<long long>(nIndex) - 1;
    if (static_cast<int>(nIndex - 1) < 0 || index >= layout->m_arButtons.size) return FALSE;
    auto* pTab = static_cast<CMFCRibbonTab**>(layout->m_arButtons.data)[index];
    return impl__SetACCData_CMFCRibbonTab__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
        pTab, parentBar, data);
}

// CMFCRibbonTabsGroup::SetACCData(CWnd*, CAccessibilityData&) -- retail mfc140u
// RVA 0xebb50 ignores both arguments and fills its own m_AccData (+0x40):
//     m_AccData reset;
//     m_AccData.m_strAccName = L"Ribbon Tabs";            // literal at RVA 0x340d30
//     m_AccData.m_nAccRole = ROLE_SYSTEM_PAGETABLIST (0x14); m_bAccState = 0;
//     m_AccData.m_rectAccLocation = m_rect (+0xc8);
//     if (m_pRibbonBar != NULL && m_pRibbonBar->m_hWnd != NULL)
//         m_pRibbonBar->ClientToScreen(&m_AccData.m_rectAccLocation);
//     return TRUE;
// Symbol: ?SetACCData@CMFCRibbonTabsGroup@@MEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonTabsGroup__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, CWnd* /*pParent*/, CAccessibilityData& /*accData*/) {
    auto* layout = reinterpret_cast<S_CMFCRibbonTabsGroupLayout*>(pThis);
    CAccessibilityData& data = AccDataOf(pThis);
    ResetAccData(data);
    data.m_strAccName = L"Ribbon Tabs";
    data.m_nAccRole = 0x14;
    data.m_bAccState = 0;
    std::memcpy(&data.m_rectAccLocation, static_cast<unsigned char*>(pThis) + kOffRect, sizeof(RECT));

    auto* parentBar = static_cast<CWnd*>(
        reinterpret_cast<CMFCRibbonBar*>(layout->m_pParentRibbonBar));
    if (parentBar != nullptr && parentBar->m_hWnd != nullptr) {
        impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(
            parentBar, reinterpret_cast<RECT*>(&data.m_rectAccLocation));
    }
    return TRUE;
}

// The ANSI twin body at RVA 0xecca0 (mfc140.dll) clears m_arButtons, then
// appends each non-null, visible category's embedded tab (+0xd8) when that
// tab's rect (category+0x1a0) is non-empty. The Unicode export has no resolved
// RVA; the retail bodies are byte-identical between the twins. The local
// SetSize helper follows the native pointer-array growth policy and throws the
// MFC memory exception if allocation fails. IsRectEmpty (IAT 0x1802c52c8) was
// resolved with iat.py.
// Symbol: ?UpdateTabs@CMFCRibbonTabsGroup@@QEAAXAEAV?$CArray@PEAVCMFCRibbonCategory@@PEAV1@@@@Z
extern "C" void MS_ABI impl__UpdateTabs_CMFCRibbonTabsGroup__QEAAXAEAV__CArray_PEAVCMFCRibbonCategory__PEAV1____Z(
    void* pThis, CArray<CMFCRibbonCategory*, CMFCRibbonCategory*>& categoriesArg) {
    auto* layout = reinterpret_cast<S_CMFCRibbonTabsGroupLayout*>(pThis);
    auto* categories = reinterpret_cast<const S_RibbonArrayView*>(&categoriesArg);
    SetPointerArraySize(&layout->m_arButtons, 0);

    auto** categoryData = static_cast<void**>(categories->data);
    for (long long i = 0; i < categories->size; ++i) {
        void* category = categoryData[i];
        if (category == nullptr) continue;
        auto* categoryBytes = static_cast<unsigned char*>(category);
        if (*reinterpret_cast<int*>(categoryBytes + 0xa8) == 0) continue;
        auto* tabRect = reinterpret_cast<RECT*>(categoryBytes + 0x1a0);
        if (::IsRectEmpty(tabRect)) continue;
        if (!AppendPointer(&layout->m_arButtons, categoryBytes + 0xd8)) return;
    }
}

// Retail mfc140u RVA 0xebea0 validates VT_I4 and the 1-based child index,
// returns S_FALSE for child 0 or a null child, and otherwise invokes the
// child's OnAccDefaultAction (vtable +0x2c8; in the CMFCRibbonTab vftable
// 0x301bd0 that slot is ?OnAccDefaultAction@CMFCRibbonTab@@, RVA 0xec8c0,
// called here directly) and returns S_OK.
// Symbol: ?accDoDefaultAction@CMFCRibbonTabsGroup@@MEAAJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accDoDefaultAction_CMFCRibbonTabsGroup__MEAAJUtagVARIANT___Z(
    void* pThis, VARIANT varChild) {
    if (varChild.vt != VT_I4) return E_INVALIDARG;
    if (varChild.lVal == 0) return S_FALSE;
    if (varChild.lVal < 0) return E_INVALIDARG;
    const long index = varChild.lVal - 1;

    auto* layout = reinterpret_cast<S_CMFCRibbonTabsGroupLayout*>(pThis);
    if (index >= layout->m_arButtons.size) return E_INVALIDARG;
    auto** buttons = static_cast<void**>(layout->m_arButtons.data);
    if (buttons[index] == nullptr) return S_FALSE;
    impl__OnAccDefaultAction_CMFCRibbonTab__UEAAXXZ(static_cast<CMFCRibbonTab*>(buttons[index]));
    return S_OK;
}

// CMFCRibbonTabsGroup::accHitTest(long, long, VARIANT*) -- retail mfc140u
// RVA 0xebd10:
//     if (pvarChild == NULL) return E_INVALIDARG;
//     if (m_pRibbonBar == NULL || m_pRibbonBar->m_hWnd == NULL) return S_FALSE;
//     pvarChild->vt = VT_I4; pvarChild->lVal = 0;
//     CPoint pt(xLeft, yTop); ::ScreenToClient(m_pRibbonBar->m_hWnd, &pt);
//     for (int i = 0; i < m_arButtons.GetSize(); i++) {
//         CMFCRibbonBaseElement* pTab = m_arButtons[i];
//         if (pTab != NULL && ::PtInRect(&pTab->m_rect (+0xc8), pt)) {
//             pvarChild->lVal = i + 1;
//             pTab->SetACCData(m_pRibbonBar, m_AccData);       // vtable +0x168
//             break;
//         }
//     }
//     return S_OK;
// The tab's SetACCData is ?SetACCData@CMFCRibbonTab@@ (slot +0x168 of the
// CMFCRibbonTab vftable 0x301bd0, RVA 0xec690), called here directly; its
// result is ignored, as in retail.
// Symbol: ?accHitTest@CMFCRibbonTabsGroup@@MEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CMFCRibbonTabsGroup__MEAAJJJPEAUtagVARIANT___Z(
    void* pThis, long xLeft, long yTop, VARIANT* pvarChild) {
    if (pvarChild == nullptr) return E_INVALIDARG;
    auto* layout = reinterpret_cast<S_CMFCRibbonTabsGroupLayout*>(pThis);
    auto* parentBar = static_cast<CWnd*>(
        reinterpret_cast<CMFCRibbonBar*>(layout->m_pParentRibbonBar));
    if (parentBar == nullptr || parentBar->m_hWnd == nullptr) return S_FALSE;

    pvarChild->vt = VT_I4;
    pvarChild->lVal = 0;
    POINT pt = {xLeft, yTop};
    ::ScreenToClient(parentBar->m_hWnd, &pt);

    for (int i = 0; i < layout->m_arButtons.size; ++i) {
        auto* pTab = static_cast<unsigned char*>(static_cast<void**>(layout->m_arButtons.data)[i]);
        if (pTab == nullptr) continue;
        RECT rect;
        std::memcpy(&rect, pTab + kOffRect, sizeof(rect));
        if (::PtInRect(&rect, pt)) {
            pvarChild->lVal = i + 1;
            impl__SetACCData_CMFCRibbonTab__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
                reinterpret_cast<CMFCRibbonTab*>(pTab), parentBar, AccDataOf(pThis));
            break;
        }
    }
    return S_OK;
}

// CMFCRibbonTabsGroup::accNavigate(long, VARIANT, VARIANT*) -- retail mfc140u
// RVA 0xebf30:
//     pvarEndUpAt->vt = VT_EMPTY;                   // written before any check
//     if (varStart.vt != VT_I4) return E_INVALIDARG;
//     if (m_pRibbonBar == NULL || m_pRibbonBar->m_hWnd == NULL) return S_FALSE;
//     switch (navDir) {
//     case NAVDIR_RIGHT: case NAVDIR_NEXT:          // 4, 5
//         if (varStart.lVal != 0) {
//             pvarEndUpAt->vt = VT_I4; pvarEndUpAt->lVal = varStart.lVal + 1;
//             if (pvarEndUpAt->lVal > m_arButtons.GetSize()) { vt = VT_EMPTY; return S_FALSE; }
//             return S_OK;
//         }
//         pElem = bar->m_TabElements.m_arButtons.GetSize() > 0
//               ? bar->m_TabElements.m_arButtons[0] : bar->m_pActiveCategory;
//         break;
//     case NAVDIR_LEFT: case NAVDIR_PREVIOUS:       // 3, 6
//         if (varStart.lVal != 0) {
//             pvarEndUpAt->vt = VT_I4; pvarEndUpAt->lVal = varStart.lVal - 1;
//             if (pvarEndUpAt->lVal > 0) return S_OK;
//             pvarEndUpAt->vt = VT_EMPTY; return S_FALSE;
//         }
//         if (bar->m_QAToolbar.m_bIsVisible) pElem = &bar->m_QAToolbar;
//         else pElem = bar->m_pMainButton;
//         break;
//     case NAVDIR_FIRSTCHILD:                       // 7
//         if (varStart.lVal != 0) return S_FALSE;
//         pvarEndUpAt->vt = VT_I4; pvarEndUpAt->lVal = 1; return S_OK;
//     case NAVDIR_LASTCHILD:                        // 8
//         if (varStart.lVal != 0) return S_FALSE;
//         pvarEndUpAt->vt = VT_I4; pvarEndUpAt->lVal = (int)m_arButtons.GetSize(); return S_OK;
//     default: return S_FALSE;
//     }
//     if (pElem == NULL) return S_FALSE;
//     pvarEndUpAt->vt = VT_DISPATCH; pElem->ExternalAddRef();          // 0x26cd80
//     pvarEndUpAt->pdispVal = (IDispatch*)pElem->GetInterface(&IID_IDispatch);  // 0x26ce40
//     return S_OK;
// The control flow, the VT_EMPTY pre-write and the index stepping are exact.
// Deviation (same as CMFCRibbonPanel::accNavigate): the lVal == 0 branches
// hand back the IDispatch of a CCmdTarget-derived retail element, but OpenMFC's
// ribbon elements/categories derive from CObject and carry no IDispatch, so
// once retail would have found such an element this returns S_FALSE with
// VT_EMPTY.  A NULL target yields S_FALSE in both.
// Symbol: ?accNavigate@CMFCRibbonTabsGroup@@MEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonTabsGroup__MEAAJJUtagVARIANT__PEAU2__Z(
    void* pThis, long navDir, VARIANT varStart, VARIANT* pvarEndUpAt) {
    pvarEndUpAt->vt = VT_EMPTY;
    if (varStart.vt != VT_I4) return E_INVALIDARG;

    auto* layout = reinterpret_cast<S_CMFCRibbonTabsGroupLayout*>(pThis);
    auto* bar = reinterpret_cast<CMFCRibbonBar*>(layout->m_pParentRibbonBar);
    if (bar == nullptr || static_cast<CWnd*>(bar)->m_hWnd == nullptr) return S_FALSE;
    auto* barBytes = reinterpret_cast<unsigned char*>(bar);

    void* pElem = nullptr;
    switch (navDir) {
    case NAVDIR_RIGHT:
    case NAVDIR_NEXT:
        if (varStart.lVal != 0) {
            pvarEndUpAt->vt = VT_I4;
            pvarEndUpAt->lVal = varStart.lVal + 1;
            if (static_cast<long long>(pvarEndUpAt->lVal) > layout->m_arButtons.size) {
                pvarEndUpAt->vt = VT_EMPTY;
                return S_FALSE;
            }
            return S_OK;
        } else {
            const auto* tabElements = reinterpret_cast<const S_RibbonArrayView*>(
                bar->m_TabElements + offsetof(S_CMFCRibbonTabsGroupLayout, m_arButtons));
            if (static_cast<int>(tabElements->size) > 0) {
                pElem = static_cast<void**>(tabElements->data)[0];
            } else {
                pElem = bar->m_pActiveCategory;
            }
        }
        break;
    case NAVDIR_LEFT:
    case NAVDIR_PREVIOUS:
        if (varStart.lVal != 0) {
            pvarEndUpAt->vt = VT_I4;
            pvarEndUpAt->lVal = varStart.lVal - 1;
            if (pvarEndUpAt->lVal > 0) return S_OK;
            pvarEndUpAt->vt = VT_EMPTY;
            return S_FALSE;
        }
        if (*reinterpret_cast<const int*>(barBytes + 0x14dc) != 0) {
            pElem = bar->m_QAToolbar;
        } else {
            pElem = bar->m_pMainButton;
        }
        break;
    case NAVDIR_FIRSTCHILD:
        if (varStart.lVal != 0) return S_FALSE;
        pvarEndUpAt->vt = VT_I4;
        pvarEndUpAt->lVal = 1;
        return S_OK;
    case NAVDIR_LASTCHILD:
        if (varStart.lVal != 0) return S_FALSE;
        pvarEndUpAt->vt = VT_I4;
        pvarEndUpAt->lVal = static_cast<long>(layout->m_arButtons.size);
        return S_OK;
    default:
        return S_FALSE;
    }
    (void)pElem;   // found or NULL: no IDispatch to hand back (see deviation above)
    return S_FALSE;
}

// Retail mfc140u RVA 0xebf10 returns E_INVALIDARG for a null output pointer;
// otherwise it writes the inherited m_arButtons count and returns S_OK.
// Symbol: ?get_accChildCount@CMFCRibbonTabsGroup@@MEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CMFCRibbonTabsGroup__MEAAJPEAJ_Z(
    void* pThis, long* childCount) {
    if (childCount == nullptr) return E_INVALIDARG;
    *childCount = static_cast<long>(reinterpret_cast<S_CMFCRibbonTabsGroupLayout*>(pThis)
                                        ->m_arButtons.size);
    return S_OK;
}

// CMFCRibbonTabsGroup::get_accDefaultAction(VARIANT, BSTR*) -- retail mfc140u
// RVA 0xebe40:
//     if (varChild.vt != VT_I4 || varChild.lVal < 1) return S_FALSE;
//     OnSetAccData(varChild.lVal);                              // vtable +0x160
//     *pszDefaultAction = m_AccData.m_strAccDefAction.AllocSysString();
//     return S_OK;
// AllocSysString is inlined as SysAllocStringLen (OLEAUT32 #4) on the +0x68
// string; a NULL result throws through CSimpleStringT::ThrowMemoryException
// (RVA 0x3160).  Slot +0x160 of the group's vftable (0x300ab8) is this class's
// own OnSetAccData (RVA 0xebc30), called directly.  Retail does not NULL-check
// the output pointer.
// Symbol: ?get_accDefaultAction@CMFCRibbonTabsGroup@@MEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accDefaultAction_CMFCRibbonTabsGroup__MEAAJUtagVARIANT__PEAPEA_W_Z(
    void* pThis, VARIANT varChild, wchar_t** pszDefaultAction) {
    if (varChild.vt != VT_I4 || varChild.lVal < 1) return S_FALSE;
    impl__OnSetAccData_CMFCRibbonTabsGroup__MEAAHJ_Z(pThis, varChild.lVal);
    const CString& action = AccDataOf(pThis).m_strAccDefAction;
    BSTR bstr = ::SysAllocStringLen(action.GetString(), static_cast<UINT>(action.GetLength()));
    if (bstr == nullptr) impl__AfxThrowMemoryException__YAXXZ();
    *pszDefaultAction = bstr;
    return S_OK;
}

// The ANSI twin body at RVA 0xd9090 (mfc140.dll) validates and clears the
// output, then calls CMFCRibbonBar::GetAccessibleDispatch when the parent bar
// at +0xd8 has an HWND at +0x40; it returns S_OK on that path even if the helper
// returns null, and S_FALSE when the parent or HWND is absent. The helper thunk
// exists, but OpenMFC's implementation returns null because its CWnd accessibility
// dispatch member is not modeled. The Unicode export has no resolved RVA.
// Symbol: ?get_accParent@CMFCRibbonTabsGroup@@MEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCRibbonTabsGroup__MEAAJPEAPEAUIDispatch___Z(
    void* pThis, IDispatch** parent) {
    if (parent == nullptr) return E_INVALIDARG;
    *parent = nullptr;

    auto* layout = reinterpret_cast<S_CMFCRibbonTabsGroupLayout*>(pThis);
    auto* parentBar = reinterpret_cast<CMFCRibbonBar*>(layout->m_pParentRibbonBar);
    if (parentBar == nullptr || parentBar->GetSafeHwnd() == nullptr) return S_FALSE;

    *parent = reinterpret_cast<IDispatch*>(
        impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(parentBar));
    return S_OK;
}
