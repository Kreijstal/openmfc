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

namespace {

// CMFCRibbonQuickAccessToolBar is not declared in include/openmfc. Retail's
// constructor at RVA 0x1226f0 (mfc140u) calls the 0x670-byte
// CMFCRibbonButtonsGroup base constructor, then places its two CArrays and
// command rectangle at the offsets below. CreateObject at RVA 0x1226b0
// (mfc140u) allocates 0x6d0 bytes.
struct RibbonRectShadow {
    std::int32_t left;
    std::int32_t top;
    std::int32_t right;
    std::int32_t bottom;
};

struct RibbonCArrayShadow {
    void* vfptr;
    void* data;
    std::int64_t size;
    std::int64_t capacity;
    std::int64_t growBy;
};

struct RibbonButtonsGroupArrayShadow {
    unsigned char beforeElements[0x180];
    RibbonCArrayShadow elements;
};

struct RibbonQuickAccessToolBarShadow {
    unsigned char baseGroup[0x670];
    RibbonCArrayShadow defaultCommands;
    RibbonCArrayShadow defaultVisible;
    RibbonRectShadow commandsRect;
};

struct RibbonElementRectShadow {
    unsigned char beforeRect[0xc8];
    RibbonRectShadow rect;
};

// MFC's x64 CList layout and node/block shape used by the retail helpers at
// RVAs 0x8350 (RemoveAll), 0x121f8 (NewNode), and 0x12284 (AddTail), mfc140u.
struct RibbonUIntListNode {
    RibbonUIntListNode* next;
    RibbonUIntListNode* prev;
    std::uint32_t value;
    std::uint32_t padding;
};

struct RibbonUIntListBlock {
    RibbonUIntListBlock* next;
};

struct RibbonUIntListShadow {
    void* vfptr;
    RibbonUIntListNode* head;
    RibbonUIntListNode* tail;
    std::int64_t count;
    RibbonUIntListNode* freeList;
    RibbonUIntListBlock* blocks;
    std::int64_t blockSize;
};

static_assert(sizeof(void*) == 8, "ribbon shadow is for the x64 MSVC ABI");
static_assert(sizeof(RibbonRectShadow) == 0x10, "retail RECT size");
static_assert(sizeof(RibbonCArrayShadow) == 0x28, "retail CArray size");
static_assert(offsetof(RibbonCArrayShadow, data) == 0x08, "CArray data offset");
static_assert(offsetof(RibbonCArrayShadow, size) == 0x10, "CArray size offset");
static_assert(offsetof(RibbonButtonsGroupArrayShadow, elements) == 0x180,
              "retail CMFCRibbonButtonsGroup element CArray offset");
static_assert(offsetof(RibbonButtonsGroupArrayShadow, elements) +
                  offsetof(RibbonCArrayShadow, data) == 0x188,
              "retail CMFCRibbonButtonsGroup element data offset");
static_assert(offsetof(RibbonButtonsGroupArrayShadow, elements) +
                  offsetof(RibbonCArrayShadow, size) == 0x190,
              "retail CMFCRibbonButtonsGroup element count offset");
static_assert(offsetof(RibbonQuickAccessToolBarShadow, defaultCommands) == 0x670,
              "retail QAT default command CArray offset");
static_assert(offsetof(RibbonQuickAccessToolBarShadow, defaultVisible) == 0x698,
              "retail QAT default visibility CArray offset");
static_assert(offsetof(RibbonQuickAccessToolBarShadow, commandsRect) == 0x6c0,
              "retail QAT command rectangle offset");
static_assert(sizeof(RibbonQuickAccessToolBarShadow) == 0x6d0,
              "retail CMFCRibbonQuickAccessToolBar size");
static_assert(offsetof(RibbonElementRectShadow, rect) == 0xc8,
              "retail CMFCRibbonBaseElement rectangle offset");
static_assert(sizeof(RibbonUIntListNode) == 0x18, "retail CList node size");
static_assert(offsetof(RibbonUIntListShadow, head) == 0x08, "CList head offset");
static_assert(offsetof(RibbonUIntListShadow, tail) == 0x10, "CList tail offset");
static_assert(offsetof(RibbonUIntListShadow, count) == 0x18, "CList count offset");
static_assert(offsetof(RibbonUIntListShadow, freeList) == 0x20, "CList free-list offset");
static_assert(offsetof(RibbonUIntListShadow, blocks) == 0x28, "CList blocks offset");
static_assert(offsetof(RibbonUIntListShadow, blockSize) == 0x30, "CList block-size offset");
static_assert(sizeof(RibbonUIntListShadow) == 0x38, "retail CList size");

void InitializeRibbonCArray(RibbonCArrayShadow* array) {
    // OpenMFC has no retail CArray vtable to install; the implemented thunks
    // access only these storage fields and never dispatch through this pointer.
    array->vfptr = nullptr;
    array->data = nullptr;
    array->size = 0;
    array->capacity = 0;
    array->growBy = 0;
}

void ClearRibbonUIntList(RibbonUIntListShadow* list) {
    RibbonUIntListBlock* block = list->blocks;
    list->head = nullptr;
    list->tail = nullptr;
    list->count = 0;
    list->freeList = nullptr;
    list->blocks = nullptr;
    while (block != nullptr) {
        RibbonUIntListBlock* next = block->next;
        std::free(block);
        block = next;
    }
}

void AppendRibbonUIntList(RibbonUIntListShadow* list, std::uint32_t value) {
    if (list->freeList == nullptr) {
        if (list->blockSize == 0) {
            impl__AfxThrowInvalidArgException__YAXXZ();
            return;
        }
        if (list->blockSize < 0 ||
            static_cast<std::uint64_t>(list->blockSize) >
                (std::numeric_limits<std::size_t>::max() - sizeof(RibbonUIntListBlock)) /
                    sizeof(RibbonUIntListNode)) {
            impl__AfxThrowMemoryException__YAXXZ();
            return;
        }
        const std::size_t nodes = static_cast<std::size_t>(list->blockSize);
        auto* block = static_cast<RibbonUIntListBlock*>(
            std::malloc(sizeof(RibbonUIntListBlock) + nodes * sizeof(RibbonUIntListNode)));
        if (block == nullptr) {
            impl__AfxThrowMemoryException__YAXXZ();
            return;
        }
        block->next = list->blocks;
        list->blocks = block;
        auto* first = reinterpret_cast<RibbonUIntListNode*>(block + 1);
        for (std::size_t i = 0; i < nodes; ++i) {
            first[i].next = (i + 1 < nodes) ? &first[i + 1] : nullptr;
        }
        list->freeList = first;
    }

    RibbonUIntListNode* node = list->freeList;
    list->freeList = node->next;
    node->prev = list->tail;
    node->next = nullptr;
    ++list->count;
    node->value = value;
    if (list->tail != nullptr) {
        list->tail->next = node;
    } else {
        list->head = node;
    }
    list->tail = node;
}

// CArray<CMFCRibbonBaseElement*>::SetSize on a retail-layout pointer array
// (the helper at mfc140u RVA 0x11f48): a zero size frees the block, a first
// allocation takes max(nNewSize, grow-by), growth within capacity zero-fills,
// and growth beyond it follows MFC's grow-by policy.  The block is CRT-heap
// memory, matching the std::free in this file's destructor.
void SetRibbonPointerArraySize(RibbonCArrayShadow* array, std::int64_t newSize) {
    if (newSize < 0) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    if (newSize == 0) {
        std::free(array->data);
        array->data = nullptr;
        array->size = 0;
        array->capacity = 0;
        return;
    }
    if (array->data == nullptr) {
        const std::int64_t capacity = newSize > array->growBy ? newSize : array->growBy;
        void* data = std::calloc(static_cast<std::size_t>(capacity), sizeof(void*));
        if (data == nullptr) {
            impl__AfxThrowMemoryException__YAXXZ();
            return;
        }
        array->data = data;
        array->size = newSize;
        array->capacity = capacity;
        return;
    }
    if (newSize <= array->capacity) {
        if (newSize > array->size) {
            std::memset(static_cast<void**>(array->data) + array->size, 0,
                        static_cast<std::size_t>(newSize - array->size) * sizeof(void*));
        }
        array->size = newSize;
        return;
    }
    std::int64_t grow = array->growBy;
    if (grow == 0) {
        grow = array->size / 8;
        if (grow < 4) grow = 4;
        if (grow > 1024) grow = 1024;
    }
    const std::int64_t capacity =
        newSize < array->capacity + grow ? array->capacity + grow : newSize;
    void* data = std::realloc(array->data, static_cast<std::size_t>(capacity) * sizeof(void*));
    if (data == nullptr) {
        impl__AfxThrowMemoryException__YAXXZ();
        return;
    }
    std::memset(static_cast<void**>(data) + array->size, 0,
                static_cast<std::size_t>(newSize - array->size) * sizeof(void*));
    array->data = data;
    array->size = newSize;
    array->capacity = capacity;
}

void AppendRibbonPointer(RibbonCArrayShadow* array, void* value) {
    const std::int64_t index = array->size;
    SetRibbonPointerArraySize(array, index + 1);
    static_cast<void**>(array->data)[index] = value;
}

// CArray<CMFCRibbonBaseElement*>::RemoveAt(nIndex, 1) as inlined at mfc140u
// RVA 0xe4aac: bounds-checked, memmove of the tail, size decremented.
void RemoveRibbonPointerAt(RibbonCArrayShadow* array, std::int64_t index) {
    if (index < 0 || index + 1 > array->size) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    const std::int64_t tail = array->size - (index + 1);
    if (tail != 0) {
        void** data = static_cast<void**>(array->data);
        std::memmove(data + index, data + index + 1, static_cast<std::size_t>(tail) * sizeof(void*));
    }
    --array->size;
}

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
void* LastCustomizeButton(RibbonButtonsGroupArrayShadow* group) {
    const std::int64_t last = group->elements.size - 1;
    if (last < 0 || last >= group->elements.size) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return nullptr;
    }
    void* element = static_cast<void**>(group->elements.data)[last];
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

// Symbol: ??0CMFCRibbonQuickAccessToolBar@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonQuickAccessToolBar__QEAA_XZ(void* pThis) {
    // Retail 0x1226f0.
    openmfc::ribbon::ConstructGroup(pThis,g_retailVft_CMFCRibbonQuickAccessToolBar);return pThis;
}

// Symbol: ??1CMFCRibbonQuickAccessToolBar@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonQuickAccessToolBar__UEAA_XZ(void* pThis) {
    *static_cast<void* const**>(pThis)=g_retailVft_CMFCRibbonQuickAccessToolBar;
    // Retail 0x1227e0.
    openmfc::ribbon::DestroyGroup(pThis);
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

// Symbol: ?Add@CMFCRibbonQuickAccessToolBar@@IEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__Add_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(void* pThis,CMFCRibbonBaseElement* pElement) {
    // Retail 0x122fe0.
    using namespace openmfc::ribbon;namespace side=openmfc::ribbon_side;
    auto* clone=static_cast<CMFCRibbonBaseElement*>(impl__CreateObject_CRuntimeClass__QEAAPEAVCObject__XZ(pElement->GetRuntimeClass()));
    side::CallCopyFrom(clone,*pElement);
    if(IsCompactElement(clone)) side::State(clone).pRibbonBar=Field<CMFCRibbonBar*>(pThis,0xd8);else Field<CMFCRibbonBar*>(clone,0xd8)=Field<CMFCRibbonBar*>(pThis,0xd8);
    auto* original=IsCompactElement(pElement)?side::State(pElement).pOriginal:Field<CMFCRibbonBaseElement*>(pElement,0xe8);
    side::CallSetOriginal(clone,original?original:pElement);ElementBool(clone,0x138)=TRUE;
    auto& buttons=Field<ElementArray>(pThis,0x180);buttons.InsertAt(buttons.GetSize()-1,clone);
    impl__RebuildKeys_CMFCRibbonQuickAccessToolBar__IEAAXXZ(pThis);
}

// Symbol: ?CreateObject@CMFCRibbonQuickAccessToolBar@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCRibbonQuickAccessToolBar__SAPEAVCObject__XZ() {
    // Retail 0x1226b0.
    return impl___0CMFCRibbonQuickAccessToolBar__QEAA_XZ(::operator new(0x6d0));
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

// Retail RVA 0x122b90 (mfc140u) returns zero for an empty element array;
// otherwise it returns the final element's right edge minus the QAT's left
// edge. A negative/out-of-range final index takes AfxThrowInvalidArgException.
// The CArray and CRect offsets below are pinned from the retail body and the
// constructor at RVA 0x1226f0 (mfc140u).
// Symbol: ?GetActualWidth@CMFCRibbonQuickAccessToolBar@@IEBAHXZ
extern "C" int MS_ABI impl__GetActualWidth_CMFCRibbonQuickAccessToolBar__IEBAHXZ(
    const void* pThis) {
    const auto* group = static_cast<const RibbonButtonsGroupArrayShadow*>(pThis);
    if (group->elements.size == 0) {
        return 0;
    }
    if (group->elements.size < 0) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return 0;
    }
    const std::int64_t lastIndex = group->elements.size - 1;
    if (lastIndex >= group->elements.size) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return 0;
    }
    const auto* elements = static_cast<void* const*>(group->elements.data);
    const auto* last = static_cast<const RibbonElementRectShadow*>(
        elements[lastIndex]);
    const auto* selfRect = static_cast<const RibbonElementRectShadow*>(pThis);
    return last->rect.right - selfRect->rect.left;
}

// Retail RVA 0x122b00 (mfc140u) clears the output CList, then appends each
// nonzero element ID and the ID of a zero-ID quick-access customize button.
// The associated CList helper entries (0x8350, 0x121f8, 0x12284) and
// IsKindOf at RVA 0x234cf0 (mfc140u) were disassembled; mirror offsets are
// pinned above.
// Symbol: ?GetCommands@CMFCRibbonQuickAccessToolBar@@IEAAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__GetCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(
    void* pThis, void* pList) {
    auto* group = static_cast<RibbonButtonsGroupArrayShadow*>(pThis);
    auto* list = static_cast<RibbonUIntListShadow*>(pList);
    ClearRibbonUIntList(list);
    auto* const customizeClass = impl__GetThisClass_CMFCRibbonQuickAccessCustomizeButton__SAPEAUCRuntimeClass__XZ();
    auto* const elements = static_cast<void**>(group->elements.data);
    for (std::int64_t i = 0; i < group->elements.size; ++i) {
        void* element = elements[i];
        const auto id = *reinterpret_cast<const std::uint32_t*>(
            static_cast<const unsigned char*>(element) + 0x118);
        if (id != 0 || impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                           static_cast<const CObject*>(element), customizeClass)) {
            AppendRibbonUIntList(list, id);
        }
    }
}

// Retail RVA 0x123130 (mfc140u) walks the visible-state CArray at +0x698 and
// appends its corresponding command IDs from the CArray at +0x670. The output
// CList operations use the verified retail helper layouts pinned above.
// Symbol: ?GetDefaultCommands@CMFCRibbonQuickAccessToolBar@@IEAAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__GetDefaultCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(
    void* pThis, void* pList) {
    auto* qat = static_cast<RibbonQuickAccessToolBarShadow*>(pThis);
    auto* list = static_cast<RibbonUIntListShadow*>(pList);
    ClearRibbonUIntList(list);
    const auto* commands = static_cast<const std::uint32_t*>(qat->defaultCommands.data);
    const auto* visible = static_cast<const std::uint32_t*>(qat->defaultVisible.data);
    const std::int64_t count = qat->defaultCommands.size;
    for (std::int64_t i = 0; i < count; ++i) {
        if (i >= qat->defaultVisible.size) {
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

// CMFCRibbonQuickAccessToolBar::OnAfterChangeRect(CDC*) -- retail mfc140u
// RVA 0x122be0:
//     CMFCRibbonButtonsGroup::OnAfterChangeRect(pDC);       // RVA 0xea580
//     RebuildHiddenItems();
//     m_rectCommands = m_rect;                              // +0x6c0 <- +0xc8
//     if (m_arButtons.GetSize() <= 0) return;
//     pCustomize = DYNAMIC_DOWNCAST(CMFCRibbonQuickAccessCustomizeButton, last element);
//     CRect rect = pCustomize->m_rect;                      // no NULL check
//     m_rectCommands.right = rect.left;                     // 4-byte movss to +0x6c8
//     if (m_arButtons.GetSize() > 1) {
//         if (bar->m_bQuickAccessToolbarOnTop && bar->m_bReplaceFrameCaption) {   // +0x434/+0x468
//             if (!bar->m_bWindows7Look)                    // +0x20c8
//                 rect.OffsetRect(VM->GetRibbonQuickAccessToolBarChevronOffset(), 0);
//             if (VM->GetRibbonQuickAccessToolBarRightMargin() > 0) { rect.top -= 2; rect.bottom--; }
//         } else {
//             rect.OffsetRect(6, 0); rect.bottom++;
//         }
//     }
//     pCustomize->m_rect = rect;
//     pCustomize->OnAfterChangeRect(pDC);                   // vtable +0x258
// The base-group call goes to its thunk (CMFCRibbonButtonsGroup.cpp); the
// customize button's +0x258 slot (vftable 0x30ba48) is
// ?OnAfterChangeRect@CMFCRibbonButton@@ (RVA 0xe91b0), called directly.  The
// visual-manager queries are folded as described at VisualManagerQatRightMargin.
// Symbol: ?OnAfterChangeRect@CMFCRibbonQuickAccessToolBar@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonQuickAccessToolBar__MEAAXPEAVCDC___Z(
    void* pThis, void* pDC) {
    impl__OnAfterChangeRect_CMFCRibbonButtonsGroup__MEAAXPEAVCDC___Z(pThis, pDC);
    impl__RebuildHiddenItems_CMFCRibbonQuickAccessToolBar__IEAAXXZ(pThis);

    auto* group = static_cast<RibbonButtonsGroupArrayShadow*>(pThis);
    auto* qat = static_cast<RibbonQuickAccessToolBarShadow*>(pThis);
    std::memcpy(&qat->commandsRect, static_cast<unsigned char*>(pThis) + kOffRect,
                sizeof(RibbonRectShadow));
    if (group->elements.size <= 0) return;

    void* pCustomize = LastCustomizeButton(group);
    RECT rect;
    std::memcpy(&rect, static_cast<unsigned char*>(pCustomize) + kOffRect, sizeof(rect));
    qat->commandsRect.right = rect.left;

    if (group->elements.size > 1) {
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
    impl__OnAfterChangeRect_CMFCRibbonButton__MEAAXPEAVCDC___Z(pCustomize, pDC);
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

// CMFCRibbonQuickAccessToolBar::RebuildHiddenItems() -- retail mfc140u RVA
// 0x122e20:
//     if (m_arButtons.GetSize() == 0) return;
//     pCustomize = DYNAMIC_DOWNCAST(CMFCRibbonQuickAccessCustomizeButton, last element);
//     pCustomize->m_arHidden.RemoveAll();                   // +0x270, SetSize(0)
//     for (int i = 0; i < m_arButtons.GetSize() - 1; i++)
//         if (::IsRectEmpty(&m_arButtons[i]->m_rect))       // +0xc8
//             pCustomize->m_arHidden.Add(m_arButtons[i]);
//     if (pCustomize->m_arHidden.GetSize() > 0 && m_pParentMenu == NULL)   // +0xf8
//         pCustomize->m_arHidden.Add(pCustomize);
// Retail does not NULL-check the downcast; neither does this.
// Symbol: ?RebuildHiddenItems@CMFCRibbonQuickAccessToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__RebuildHiddenItems_CMFCRibbonQuickAccessToolBar__IEAAXXZ(
    void* pThis) {
    auto* group = static_cast<RibbonButtonsGroupArrayShadow*>(pThis);
    if (group->elements.size == 0) return;
    void* pCustomize = LastCustomizeButton(group);
    auto* hidden = &FieldAt<RibbonCArrayShadow>(pCustomize, kOffHidden);
    SetRibbonPointerArraySize(hidden, 0);

    for (int i = 0; i < group->elements.size - 1; ++i) {
        void* pElem = static_cast<void**>(group->elements.data)[i];
        RECT rect;
        std::memcpy(&rect, static_cast<unsigned char*>(pElem) + kOffRect, sizeof(rect));
        if (::IsRectEmpty(&rect)) {
            AppendRibbonPointer(hidden, pElem);
        }
    }
    if (hidden->size > 0 && FieldAt<void*>(pThis, kOffParentMenu) == nullptr) {
        AppendRibbonPointer(hidden, pCustomize);
    }
}

// CMFCRibbonQuickAccessToolBar::RebuildKeys() -- retail mfc140u RVA 0x1231c0:
//     for (int i = 0; i < m_arButtons.GetSize() - 1; i++) {
//         CString strKeys;
//         if (i < 9)       strKeys.Format(L"%d", i + 1);              // "1".."9"
//         else if (i < 18) strKeys.Format(L"0%d", 18 - i);            // "09".."01"
//         else if (i - 18 < 26)
//             strKeys.Format(L"%Tc%Tc", L'0' + (i - 18) / 26, L'a' + (i - 18) % 26);
//         m_arButtons[i]->SetKeys(strKeys, NULL);                     // vtable +0x180
//     }
// The two-character key is assembled directly (the format only places two
// characters; for the reachable range the first is always '0').  SetKeys goes
// to the CMFCRibbonBaseElement slot target (vftable 0x2dc5c0 +0x180 =
// ?SetKeys@CMFCRibbonBaseElement@@, RVA 0xff80).
// Symbol: ?RebuildKeys@CMFCRibbonQuickAccessToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__RebuildKeys_CMFCRibbonQuickAccessToolBar__IEAAXXZ(
    void* pThis) {
    auto* group = static_cast<RibbonButtonsGroupArrayShadow*>(pThis);
    for (int i = 0; i < group->elements.size - 1; ++i) {
        if (i >= group->elements.size) {
            impl__AfxThrowInvalidArgException__YAXXZ();
            return;
        }
        auto* pElem = static_cast<CMFCRibbonBaseElement*>(
            static_cast<void**>(group->elements.data)[i]);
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
        if(openmfc::ribbon::IsCompactElement(pElem)) impl__SetKeys_CMFCRibbonBaseElement__UEAAXPEB_W0_Z(pElem,strKeys.GetString(),nullptr);
        else openmfc::ribbon::Call<void>(pElem,0x180,strKeys.GetString(),static_cast<const wchar_t*>(nullptr));
    }
}

// CMFCRibbonQuickAccessToolBar::Remove(CMFCRibbonBaseElement*) -- retail
// mfc140u RVA 0x123090:
//     for (int i = 0; i < m_arButtons.GetSize() - 1; i++) {
//         CMFCRibbonBaseElement* p = m_arButtons[i];
//         if (p->m_nID == pElem->m_nID) {                   // +0x118
//             m_arButtons.RemoveAt(i);                      // inlined, RVA 0xe4aac
//             delete p;                                     // vtable slot 1, flag 1
//             RebuildHiddenItems();
//             RebuildKeys();
//             return;
//         }
//     }
// Symbol: ?Remove@CMFCRibbonQuickAccessToolBar@@IEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__Remove_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(
    void* pThis, void* pElement) {
    auto* group = static_cast<RibbonButtonsGroupArrayShadow*>(pThis);
    const std::int64_t count = group->elements.size - 1;
    for (int i = 0; i < count; ++i) {
        if (i >= group->elements.size) {
            impl__AfxThrowInvalidArgException__YAXXZ();
            return;
        }
        void* p = static_cast<void**>(group->elements.data)[i];
        if (FieldAt<std::uint32_t>(p, 0x118) != FieldAt<std::uint32_t>(pElement, 0x118)) continue;

        RemoveRibbonPointerAt(&group->elements, i);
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

// CMFCRibbonQuickAccessToolBar::ResetCommands() -- retail mfc140u RVA 0x122f60:
//     CList<UINT,UINT> lstCmds;                 // block size 10 (constant at 0x350150)
//     GetDefaultCommands(lstCmds);              // RVA 0x123130
//     SetCommands(m_pRibbonBar, lstCmds, (CMFCRibbonQuickAccessCustomizeButton*)NULL);
//     // ~CList: RemoveAll (RVA 0x8350)
// The temporary list uses this file's retail CList shadow; as for the other
// retail-layout containers here no CList vftable is installed (none is dispatched).
// Symbol: ?ResetCommands@CMFCRibbonQuickAccessToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__ResetCommands_CMFCRibbonQuickAccessToolBar__IEAAXXZ(
    void* pThis) {
    RibbonUIntListShadow list = {};
    list.blockSize = 10;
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

// Retail mfc140u RVA 0x1228a0: RemoveAll on the group, then per command either a
// new CMFCRibbonSeparator(TRUE) or pRibbonBar->FindByID() cloned through
// GetRuntimeClass()->CreateObject() + CopyFrom/SetOriginal with +0xd8/+0x138
// writes; then appends the customize button and calls RebuildKeys (0x1231c0).
// Symbol: ?SetCommands@CMFCRibbonQuickAccessToolBar@@IEAAXPEAVCMFCRibbonBar@@AEBV?$CList@II@@PEAVCMFCRibbonQuickAccessCustomizeButton@@@Z
extern "C" void MS_ABI impl__SetCommands_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBar__AEBV__CList_II__PEAVCMFCRibbonQuickAccessCustomizeButton___Z(void* pThis,void* pRibbonBar,const void* commands,void* pCustomizeButton) {
    // Retail 0x1228a0.
    using namespace openmfc::ribbon;namespace side=openmfc::ribbon_side;
    auto& buttons=Field<ElementArray>(pThis,0x180);auto* customize=static_cast<CMFCRibbonBaseElement*>(pCustomizeButton);
    BOOL supplied=customize!=nullptr;
    if(!customize) {
      if(buttons.IsEmpty()) return;
      customize=buttons[buttons.GetUpperBound()];
      if(!side::IsKindOf(customize,"CMFCRibbonQuickAccessCustomizeButton")) customize=nullptr;
      buttons.SetSize(buttons.GetSize()-1);
    }
    impl__RemoveAll_CMFCRibbonButtonsGroup__QEAAXXZ(static_cast<CMFCRibbonButtonsGroup*>(pThis));
    Field<CMFCRibbonBar*>(pThis,0xd8)=static_cast<CMFCRibbonBar*>(pRibbonBar);
    BOOL saveDefault=supplied&&Field<CArray<UINT,UINT>>(pThis,0x670).IsEmpty();
    auto setBar=[&](CMFCRibbonBaseElement* item) {
      if(IsCompactElement(item)) side::State(item).pRibbonBar=static_cast<CMFCRibbonBar*>(pRibbonBar);
      else Field<void*>(item,0xd8)=pRibbonBar;
    };
    const auto& ids=*static_cast<const CList<UINT,UINT>*>(commands);
    auto position=ids.GetHeadPosition();
    while(position.pNode) {
      UINT id=ids.GetNext(position);
      if(!id) {
        void* separator=::operator new(0x188);ConstructEmbeddedElement(separator,g_retailVft_CMFCRibbonSeparator,0x188,false);Field<BOOL>(separator,0x180)=TRUE;
        auto* item=static_cast<CMFCRibbonBaseElement*>(separator);setBar(item);ElementBool(item,0x138)=TRUE;buttons.Add(item);continue;
      }
      auto* original=impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(static_cast<CMFCRibbonBar*>(pRibbonBar),id,FALSE,FALSE);
      if(!original) continue;
      auto* clone=static_cast<CMFCRibbonBaseElement*>(impl__CreateObject_CRuntimeClass__QEAAPEAVCObject__XZ(original->GetRuntimeClass()));
      side::CallCopyFrom(clone,*original);setBar(clone);side::CallSetOriginal(clone,original);ElementBool(clone,0x138)=TRUE;buttons.Add(clone);
      if(saveDefault) {Field<CArray<UINT,UINT>>(pThis,0x670).Add(id);Field<CArray<BOOL,BOOL>>(pThis,0x698).Add(TRUE);}
    }
    setBar(customize);buttons.Add(customize);impl__RebuildKeys_CMFCRibbonQuickAccessToolBar__IEAAXXZ(pThis);
}

// STUB: the internal customize-button runtime factory still constructs a compact
// button; this overload needs its native 0x2a0 layout and derived virtual methods.
// Symbol: ?SetCommands@CMFCRibbonQuickAccessToolBar@@IEAAXPEAVCMFCRibbonBar@@AEBV?$CList@II@@PEB_W@Z
extern "C" void MS_ABI impl__SetCommands_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBar__AEBV__CList_II__PEB_W_Z(
    void* /*pThis*/, void* /*pRibbonBar*/, const void* /*commands*/,
    const wchar_t* /*toolTip*/) {}
