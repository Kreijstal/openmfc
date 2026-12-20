#define OPENMFC_APPCORE_IMPL
#include "detail/CWinAppSupport.h"
#include "detail/RibbonElementSideState.h"

#include <memory>
#include <string>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
    const CObject* pThis, const CRuntimeClass* pClass);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonButton__SAPEAUCRuntimeClass__XZ();
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];

extern CRuntimeClass classCMFCRibbonRecentFilesList;
extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(CMFCRibbonBaseElement*, int);
extern "C" void MS_ABI impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonButtonsGroup*, CMFCRibbonBaseElement*);
void OpenMfcRibbonGroupRemoveAll(CMFCRibbonButtonsGroup*);

namespace rs = openmfc::ribbon_side;
namespace {

constexpr std::size_t kGlobalDataInitGate = 0x000;
constexpr std::size_t kGlobalDataRibbonScale = 0x2b8;
constexpr std::size_t kGlobalDataIsRibbonScale = 0x2c0;

int ReadGlobalDataInt(std::size_t offset) {
    int value;
    std::memcpy(&value, impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + offset, sizeof(value));
    return value;
}

void EnsureGlobalDataInitialized() {
    if (ReadGlobalDataInt(kGlobalDataInitGate) == 0) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
        const int initialized = 1;
        std::memcpy(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + kGlobalDataInitGate,
                    &initialized, sizeof(initialized));
    }
}

double RibbonImageScale() {
    if (ReadGlobalDataInt(kGlobalDataIsRibbonScale) == 0) {
        return 1.0;
    }
    double scale;
    std::memcpy(&scale, impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + kGlobalDataRibbonScale,
                sizeof(scale));
    return scale;
}

struct RibbonRecentFilesRect {
    std::int32_t left;
    std::int32_t top;
    std::int32_t right;
    std::int32_t bottom;
};

struct RibbonRecentFilesSize {
    std::int32_t cx;
    std::int32_t cy;
};

// CMFCRibbonRecentFilesList is not declared in include/openmfc. These fields
// are the retail CMFCRibbonBaseElement rect, the opaque context passed to the
// first child callback, and the CArray data/size at the front of the inherited
// CMFCRibbonButtonsGroup button array.
struct RibbonRecentFilesListShadow {
    char beforeRect[0xc8];
    RibbonRecentFilesRect rect;
    char beforeContext[0xf8 - 0xd8];
    void* context;
    char beforeButtons[0x188 - 0x100];
    void** buttons;
    std::int64_t buttonCount;
};

static_assert(sizeof(void*) == 8, "ribbon shadow is for the x64 MSVC ABI");
static_assert(sizeof(RibbonRecentFilesRect) == 0x10, "retail RECT size");
static_assert(sizeof(RibbonRecentFilesSize) == 0x08, "retail CSize size");
static_assert(offsetof(RibbonRecentFilesListShadow, rect) == 0xc8,
              "retail ribbon element rect offset");
static_assert(offsetof(RibbonRecentFilesListShadow, context) == 0xf8,
              "retail recent-files child context offset");
static_assert(offsetof(RibbonRecentFilesListShadow, buttons) == 0x188,
              "retail CMFCRibbonButtonsGroup CArray data offset");
static_assert(offsetof(RibbonRecentFilesListShadow, buttonCount) == 0x190,
              "retail CMFCRibbonButtonsGroup CArray size offset");

// The SDK exposes GetCount, GetButton, GetID and GetText as inline reads.
// Keep their fields available even though OpenMFC groups own their buttons
// through the element state shared with the rest of the ribbon.
struct RecentFilesGroup final : CMFCRibbonButtonsGroup {
    CRuntimeClass* GetRuntimeClass() const override { return &classCMFCRibbonRecentFilesList; }
    BYTE storage[0x670 - sizeof(CMFCRibbonButtonsGroup)]{};
};
static_assert(sizeof(RecentFilesGroup) == 0x670);

template<class Base>
struct RecentEntry final : Base {
    BYTE beforeText[0xa0 - sizeof(Base)]{};
    CString text;
    BYTE beforeID[0x118 - 0xa0 - sizeof(CString)]{};
    UINT command;
    BYTE tail[0x270 - 0x11c]{};

    RecentEntry(UINT id, const wchar_t* name) : text(name), command(id) {
        this->SetText(name);
        this->SetID(id);
    }
};
using RecentLabel = RecentEntry<CMFCRibbonLabel>;
using RecentButton = RecentEntry<CMFCRibbonButton>;
static_assert(sizeof(RecentButton) == 0x270 && sizeof(RecentLabel) == 0x270);
static_assert(offsetof(RecentButton, text) == 0xa0 && offsetof(RecentLabel, command) == 0x118);

std::wstring MenuText(size_t index, const std::wstring& path, const std::wstring& directory) {
    std::wstring label = std::to_wstring(index + 1);
    label.insert(label.size() - 1, 1, L'&');
    label.push_back(L' ');
    const auto* name = FindFileNamePart(path.c_str());
    const size_t prefix = name - path.c_str();
    if (prefix != directory.size() || _wcsnicmp(directory.c_str(), path.c_str(), prefix))
        name = path.c_str();
    for (; *name; ++name) {
        if (*name == L'&') label.push_back(L'&');
        label.push_back(*name);
    }
    return label;
}
} // namespace

// Symbol: ?CreateObject@CMFCRibbonRecentFilesList@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonRecentFilesList__SAPEAVCObject__XZ() {
    return new (std::nothrow) RecentFilesGroup;
}

void OpenMfcSyncRecentFileButtons(CMFCRibbonButtonsGroup* group) {
    if (!rs::IsKindOf(group, "CMFCRibbonRecentFilesList")) return;
    auto* layout = reinterpret_cast<RibbonRecentFilesListShadow*>(group);
    auto& buttons = rs::State(group).items;
    layout->buttons = buttons.empty() ? nullptr : reinterpret_cast<void**>(buttons.data());
    layout->buttonCount = static_cast<INT_PTR>(buttons.size());
}

// Symbol: ?FillList@CMFCRibbonRecentFilesList@@QEAAXXZ
extern "C" void MS_ABI impl__FillList_CMFCRibbonRecentFilesList__QEAAXXZ(CMFCRibbonButtonsGroup* group) {
    if (!group) return;
    OpenMfcRibbonGroupRemoveAll(group);
    const auto add = [&](std::unique_ptr<CMFCRibbonBaseElement> button) {
        impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(group, button.get());
        button.release();
    };
    add(std::make_unique<RecentLabel>(0, group->GetText().GetString()));
    const auto app = g_appRuntimeStates.find(AfxGetApp());
    if (app == g_appRuntimeStates.end()) return;

    std::wstring directory;
    DWORD length = ::GetCurrentDirectoryW(0, nullptr);
    if (length) {
        directory.resize(length);
        const DWORD copied = ::GetCurrentDirectoryW(length, directory.data());
        directory.resize(copied < length ? copied : 0);
        if (!directory.empty() && directory.back() != L'\\') directory += L'\\';
    }
    const auto& paths = app->second.recentEntries;
    for (size_t i = 0; i < paths.size() && i < 16; ++i) {
        if (paths[i].empty()) continue;
        auto label = MenuText(i, paths[i], directory);
        add(std::make_unique<RecentButton>(kDefaultRecentFileMenuFirstId + static_cast<UINT>(i), label.c_str()));
    }
}

// Retail mfc140u RVA 0x10f480 calls child slots +0x310 and +0x1f8, returns a
// height of 4 plus each child height and 8 pixels, and sets width to 300 at
// scale 1.0 or trunc(scale * 300) otherwise. The scale comes from the shared
// AFX_GLOBAL_DATA blob (+0x2c0 flag, +0x2b8 double); this reads the OpenMFC
// blob. Its Initialize implementation does not populate +0x2c0, unlike the
// retail constructor (mfc140u RVA 0x6a590), so the current blob selects 1.0.
// Symbol: ?GetRegularSize@CMFCRibbonRecentFilesList@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" void* MS_ABI impl__GetRegularSize_CMFCRibbonRecentFilesList__MEAA_AVCSize__PEAVCDC___Z(
    void* pThis, void* pResult, void* pDC) {
    auto* pList = static_cast<RibbonRecentFilesListShadow*>(pThis);
    auto* result = static_cast<RibbonRecentFilesSize*>(pResult);
    std::uint32_t height = 4;

    const auto* state = rs::Find(pThis);
    const auto count = state ? static_cast<INT_PTR>(state->items.size()) : pList->buttonCount;
    for (INT_PTR i = 0; i < count; ++i) {
        void* pButton = state ? state->items[i] : pList->buttons[i];
        if (rs::IsOwnObject(pButton)) {
            const CSize size = rs::MeasureElement(static_cast<CMFCRibbonBaseElement*>(pButton), static_cast<CDC*>(pDC));
            height += size.cy + 8;
            continue;
        }
        void** vtable = *reinterpret_cast<void***>(pButton);
        using ChildCallback = void (MS_ABI *)(void*, void*);
        using ChildSize = RibbonRecentFilesSize* (MS_ABI *)(void*, RibbonRecentFilesSize*, void*);
        auto calcChild = reinterpret_cast<ChildCallback>(vtable[0x310 / sizeof(void*)]);
        auto getSize = reinterpret_cast<ChildSize>(vtable[0x1f8 / sizeof(void*)]);

        calcChild(pButton, pDC);
        RibbonRecentFilesSize childSize{};
        getSize(pButton, &childSize, pDC);
        height += static_cast<std::uint32_t>(childSize.cy) + 8;
    }

    EnsureGlobalDataInitialized();
    const double scale = RibbonImageScale();
    if (scale == 1.0) {
        result->cx = 300;
    } else {
        const double scaledWidth = scale * 300.0;
        // Retail CVTTSD2SI yields INT_MIN for NaN and out-of-range values.
        if (scaledWidth != scaledWidth || scaledWidth < -2147483648.0 ||
            scaledWidth >= 2147483648.0) {
            const std::uint32_t invalidConversion = 0x80000000u;
            std::memcpy(&result->cx, &invalidConversion, sizeof(invalidConversion));
        } else {
            result->cx = static_cast<std::int32_t>(scaledWidth);
        }
    }
    std::memcpy(&result->cy, &height, sizeof(height));
    return pResult;
}

// Retail mfc140u RVA 0x10f340 prepares each child with vtable slot +0x2e8
// and +0x310, obtains its CSize through +0x1f8, assigns a rect at child +0xc8,
// and calls child slot +0x258. The offsets are pinned above and this loop
// transcribes those calls and rectangle updates.
// Symbol: ?OnAfterChangeRect@CMFCRibbonRecentFilesList@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonRecentFilesList__MEAAXPEAVCDC___Z(
    void* pThis, void* pDC) {
    auto* pList = static_cast<RibbonRecentFilesListShadow*>(pThis);
    if (const auto* state = rs::Find(pThis)) {
        auto* dc = static_cast<CDC*>(pDC);
        auto bounds = state->rect;
        ++bounds.left;
        --bounds.right;
        bounds.top += 2;
        for (auto* child : state->items) {
            rs::CallSetParentMenu(child, state->pParentMenu);
            bounds.bottom = bounds.top + rs::MeasureElement(child, dc).cy + 8;
            rs::PlaceElement(child, dc, bounds);
            bounds.top = bounds.bottom;
        }
        return;
    }
    std::int32_t top = pList->rect.top + 2;

    for (std::int32_t i = 0; i < pList->buttonCount; ++i) {
        void* pButton = pList->buttons[i];
        void** vtable = *reinterpret_cast<void***>(pButton);

        using ChildContext = void (MS_ABI *)(void*, void*);
        using ChildSize = RibbonRecentFilesSize* (MS_ABI *)(void*, RibbonRecentFilesSize*, void*);
        auto setContext = reinterpret_cast<ChildContext>(vtable[0x2e8 / sizeof(void*)]);
        auto calcChild = reinterpret_cast<ChildContext>(vtable[0x310 / sizeof(void*)]);
        auto getSize = reinterpret_cast<ChildSize>(vtable[0x1f8 / sizeof(void*)]);
        auto afterChange = reinterpret_cast<ChildContext>(vtable[0x258 / sizeof(void*)]);

        setContext(pButton, pList->context);
        calcChild(pButton, pDC);

        RibbonRecentFilesSize size{};
        getSize(pButton, &size, pDC);

        RibbonRecentFilesRect rect = pList->rect;
        // Retail calls InflateRect(&rect, -1, 0), shrinking the horizontal
        // bounds by one pixel on each side.
        ++rect.left;
        --rect.right;
        rect.top = top;
        rect.bottom = rect.top + size.cy + 8;
        *reinterpret_cast<RibbonRecentFilesRect*>(
            static_cast<char*>(pButton) + 0xc8) = rect;
        afterChange(pButton, pDC);
        top = rect.bottom;
    }
}

// Retail mfc140u RVA 0x10f8c0 calls USER32!IsRectEmpty on the rect at +0xc8,
// then, only for a nonempty rect, invokes every button's virtual slot +0x308
// with pDC. The Win32 empty-rect check is inlined with RECT semantics to avoid
// introducing a new OS import; the observed loop and early return are retained.
// Symbol: ?OnDraw@CMFCRibbonRecentFilesList@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonRecentFilesList__MEAAXPEAVCDC___Z(
    void* pThis, void* pDC) {
    auto* pList = static_cast<RibbonRecentFilesListShadow*>(pThis);
    if (const auto* state = rs::Find(pThis)) {
        if (!rs::RectIsEmpty(state->rect))
            for (auto* child : state->items) rs::DrawElement(child, static_cast<CDC*>(pDC));
        return;
    }
    const RibbonRecentFilesRect& rect = pList->rect;
    if (rect.left >= rect.right || rect.top >= rect.bottom) {
        return;
    }

    for (std::int32_t i = 0; i < pList->buttonCount; ++i) {
        void* pButton = pList->buttons[i];
        void** vtable = *reinterpret_cast<void***>(pButton);
        using DrawChild = void (MS_ABI *)(void*, void*);
        auto draw = reinterpret_cast<DrawChild>(vtable[0x308 / sizeof(void*)]);
        draw(pButton, pDC);
    }
}

// CMFCRibbonRecentFilesList::OnMenuKey(UINT) -- retail mfc140u RVA 0x10f950:
//     for (int i = 0; i < m_arButtons.GetSize(); i++) {          // +0x188/+0x190
//         CMFCRibbonBaseElement* pElem = m_arButtons[i];
//         if (pElem == NULL || !pElem->IsKindOf(RUNTIME_CLASS(CMFCRibbonButton)))
//             continue;                                         // IsKindOf 0x234cf0
//         CString strText = pElem->m_strText;                   // +0xa0
//         if (strText.GetLength() <= 0) continue;
//         const wchar_t* pAmp = wcschr(strText, L'&');
//         if (pAmp == NULL) continue;
//         int nIndex = (int)(pAmp - strText);
//         if (nIndex < 0 || nIndex >= strText.GetLength() - 1) continue;
//         wchar_t szChar[2] = { strText[nIndex + 1], 0 };
//         CharUpperW(szChar);
//         if (szChar[0] == nUpperChar && !pElem->IsDisabled()) {   // vtable +0x1c8
//             pElem->OnClick(pElem->m_rect.TopLeft());             // vtable +0x4d8, rect +0xc8
//             return TRUE;
//         }
//     }
//     return FALSE;
// In the CMFCRibbonButton vftable (0x300570) slot +0x1c8 is the inline
// IsDisabled (RVA 0xdf10: `mov 0x148(%rcx),%eax`) and +0x4d8 is
// ?OnClick@CMFCRibbonButton@@ (RVA 0xe7480).  Like the other bodies in this
// file the child calls go through the child's vtable at the retail slots.
// Symbol: ?OnMenuKey@CMFCRibbonRecentFilesList@@MEAAHI@Z
extern "C" int MS_ABI impl__OnMenuKey_CMFCRibbonRecentFilesList__MEAAHI_Z(
    void* pThis, unsigned int nUpperChar) {
    auto* pList = static_cast<RibbonRecentFilesListShadow*>(pThis);
    if (const auto* state = rs::Find(pThis)) {
        for (auto* child : state->items) {
            const UINT id = child->GetID();
            if (id < kDefaultRecentFileMenuFirstId || id >= kDefaultRecentFileMenuFirstId + 16 ||
                rs::State(child).bIsDisabled) continue;
            const auto text = child->GetText();
            const auto* key = std::wcschr(text.GetString(), L'&');
            if (!key || !key[1] || static_cast<UINT>(std::towupper(key[1])) != nUpperChar) continue;
            impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(child, TRUE);
            return TRUE;
        }
        return FALSE;
    }
    for (int i = 0; i < pList->buttonCount; ++i) {
        void* pButton = pList->buttons[i];
        if (pButton == nullptr ||
            !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                static_cast<const CObject*>(pButton),
                impl__GetThisClass_CMFCRibbonButton__SAPEAUCRuntimeClass__XZ())) {
            continue;
        }
        const CString strText(*reinterpret_cast<const CString*>(
            static_cast<const char*>(pButton) + 0xa0));
        const int nLength = strText.GetLength();
        if (nLength <= 0) continue;
        const wchar_t* pszText = strText.GetString();
        const wchar_t* pAmp = std::wcschr(pszText, L'&');
        if (pAmp == nullptr) continue;
        const int nIndex = static_cast<int>(pAmp - pszText);
        if (nIndex < 0 || nIndex >= nLength - 1) continue;

        wchar_t szChar[2] = {pszText[nIndex + 1], 0};
        ::CharUpperW(szChar);
        if (static_cast<unsigned int>(szChar[0]) != nUpperChar) continue;

        void** vtable = *reinterpret_cast<void***>(pButton);
        using IsDisabledFn = int (MS_ABI *)(void*);
        using OnClickFn = void (MS_ABI *)(void*, long long);
        if (reinterpret_cast<IsDisabledFn>(vtable[0x1c8 / sizeof(void*)])(pButton) != 0) {
            continue;
        }
        long long topLeft;
        std::memcpy(&topLeft, static_cast<const char*>(pButton) + 0xc8, sizeof(topLeft));
        reinterpret_cast<OnClickFn>(vtable[0x4d8 / sizeof(void*)])(pButton, topLeft);
        return TRUE;
    }
    return FALSE;
}
