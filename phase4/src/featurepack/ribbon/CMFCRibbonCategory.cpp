// CMFCRibbonCategory — OpenMFC implementation.
// Sources: cbarcore.cpp, global_mfc-feature-17_impl.cpp, mfccore.cpp, ole_olectors_exports.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/RibbonSerialization.h"
#include "detail/CMFCRibbonCategorySupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/RibbonCategoryLayout.h"
#include "detail/CRibbonCategoryScrollSupport.h"
#include "detail/RibbonAccessible.h"
#include <numeric>

namespace rs = openmfc::ribbon_side;
extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(CMFCRibbonBaseElement*, int);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonButton__MEAAHH_Z(CMFCRibbonButton*, int);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonDefaultPanelButton__UEAAHH_Z(void*, int);

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif


























// Implementations this unit calls that are defined with their own class.
extern "C" int MS_ABI impl__GetHeight_CMFCRibbonPanel__MEBAHPEAVCDC___Z(
    const CMFCRibbonPanel* pThis, CDC* pDC);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonPanel__UEAAPEAVCMFCRibbonBaseElement__VCPoint__H_Z(
    CMFCRibbonPanel* pThis, long long point, int bCheckPanelCaption);
extern "C" int MS_ABI impl__HitTestEx_CMFCRibbonPanel__UEBAHVCPoint___Z(
    const CMFCRibbonPanel* pThis, long long point);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonPanel__UEAAHI_Z(
    CMFCRibbonPanel* pThis, unsigned int nChar);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonPanel__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonPanel* pThis, CWnd* pParent, CAccessibilityData& data);
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonPanel__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
    CMFCRibbonPanel* pThis, CMFCRibbonCmdUI* pCmdUI, CFrameWnd* pTarget, int bDisableIfNoHndler);
extern "C" void MS_ABI impl__Reposition_CMFCRibbonPanel__MEAAXPEAVCDC__AEBVCRect___Z(
    CMFCRibbonPanel* pThis, CDC* pDC, const CRect& rect);
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonPanel__MEAAXH_Z(
    CMFCRibbonPanel* pThis, int bIsRTL);
extern "C" void MS_ABI impl__RecalcWidths_CMFCRibbonPanel__UEAAXPEAVCDC__H_Z(
    CMFCRibbonPanel* pThis, CDC* pDC, int nHeight);
extern "C" int MS_ABI impl__GetMinWidth_CMFCRibbonPanel__IEAAHPEAVCDC___Z(
    CMFCRibbonPanel* pThis, CDC* pDC);
extern "C" int MS_ABI impl__NotifyControlCommand_CMFCRibbonPanel__MEAAHHH_K_J_Z(
    CMFCRibbonPanel* pThis, int bAccelerator, int nNotifyCode, WPARAM wParam, LPARAM lParam);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel* pThis);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetHighlighted_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel* pThis);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel* pThis);
extern "C" int MS_ABI impl__HasElement_CMFCRibbonPanel__QEBAHPEBVCMFCRibbonBaseElement___Z(
    const CMFCRibbonPanel* pThis, const CMFCRibbonBaseElement* pElement);
extern "C" int MS_ABI impl__OnSetAccData_CMFCRibbonPanel__MEAAHJ_Z(
    CMFCRibbonPanel* pThis, long lVal);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFirstTabStop_CMFCRibbonPanel__IEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel* pThis);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetLastTabStop_CMFCRibbonPanel__IEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel* pThis);
extern "C" void MS_ABI impl__Highlight_CMFCRibbonPanel__MEAAXHVCPoint___Z(
    CMFCRibbonPanel* pThis, int bHighlight, long long point);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__MouseButtonDown_CMFCRibbonPanel__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    CMFCRibbonPanel* pThis, long long point);
extern "C" void MS_ABI impl__MouseButtonUp_CMFCRibbonPanel__MEAAXVCPoint___Z(
    CMFCRibbonPanel* pThis, long long point);
extern "C" void MS_ABI impl__OnShow_CMFCRibbonPanel__MEAAXH_Z(
    CMFCRibbonPanel* pThis, int bShow);
extern "C" void MS_ABI impl__SetFocused_CMFCRibbonPanel__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonPanel* pThis, CMFCRibbonBaseElement* pNewFocus);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement___K_Z(
    const CMFCRibbonPanel* pThis, unsigned long long dwData);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__I_Z(
    const CMFCRibbonPanel* pThis, unsigned int nID);
extern "C" void MS_ABI impl__GetElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonPanel* pThis, CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements);
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonPanel__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonPanel* pThis, unsigned int uiCmd, CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements);
extern "C" void MS_ABI impl__GetVisibleElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonPanel* pThis, CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements);
extern "C" void MS_ABI impl__GetItemIDsList_CMFCRibbonPanel__QEBAXAEAV__CList_II___Z(
    const CMFCRibbonPanel* pThis, CList<unsigned int, unsigned int>& lstIDs);
extern "C" void MS_ABI impl__CancelMode_CMFCRibbonPanel__IEAAXXZ(
    CMFCRibbonPanel* pThis);
extern "C" void MS_ABI impl__CleanUpSizes_CMFCRibbonPanel__IEAAXXZ(
    CMFCRibbonPanel* pThis);

namespace {
struct CategoryLayout {
    RibbonCategoryContext context;
    UINT imageID[2]{};
    RibbonCategoryContext* embedded = nullptr;
    CRect rect{0, 0, 0, 0};
    std::vector<std::unique_ptr<CMFCRibbonBaseElement>> hidden;
    using PanelIcon = std::unique_ptr<std::remove_pointer_t<HICON>, decltype(&::DestroyIcon)>;
    std::vector<PanelIcon> icons;
    std::vector<int> order, widths, minimum;
    int offset = 0;
    bool active = false;
    bool rtl = false;
    CMFCRibbonCategoryScroll left, right;
    CMFCRibbonPanel* pressed = nullptr;
    CMFCRibbonPanelMenuBar* menu = nullptr;
    CMFCRibbonBaseElement* parentButton = nullptr;
    std::unique_ptr<CMFCPopupMenu> popup;
    CAccessibilityData accessibility;

    int Width() const {
        return std::accumulate(widths.begin(), widths.end(), 2 + 2 * static_cast<int>(widths.size()));
    }
};

std::unordered_map<const CMFCRibbonCategory*, CategoryLayout>& CategoryLayouts() {
    static std::unordered_map<const CMFCRibbonCategory*, CategoryLayout> layouts;
    return layouts;
}

CategoryLayout& Layout(const CMFCRibbonCategory* category) {
    auto entry = CategoryLayouts().try_emplace(category);
    auto& layout = entry.first->second;
    if (entry.second) {
        layout.left.left = TRUE;
        for (auto* button : {&layout.left, &layout.right})
            button->SetParentCategory(const_cast<CMFCRibbonCategory*>(category));
    }
    return layout;
}

const std::vector<CMFCRibbonPanel*>& Panels(const CMFCRibbonCategory* category) {
    static const std::vector<CMFCRibbonPanel*> empty;
    const auto it = RibbonCategoryStates().find(category);
    return it != RibbonCategoryStates().end() ? it->second.panels : empty;
}

long long Pack(CPoint point) {
    long long value;
    static_assert(sizeof(point) == sizeof(value));
    std::memcpy(&value, &point, sizeof value);
    return value;
}

CWnd* ParentWindow(const CMFCRibbonCategory* category) {
    if (!category) return nullptr;
    if (auto* menu = Layout(category).menu) return reinterpret_cast<CWnd*>(menu);
    return category->GetParentRibbonBar();
}

void RedrawCategory(CMFCRibbonCategory* category) {
    if (auto* window = ParentWindow(category)) {
        auto hwnd = window->GetSafeHwnd();
        if (hwnd) ::InvalidateRect(hwnd, Layout(category).rect, FALSE);
    }
}

struct CategoryImageAccess : CMFCRibbonCategory {
    static HIMAGELIST& List(CMFCRibbonCategory& category, BOOL large) {
        return category.*(large ? &CategoryImageAccess::m_largeRibbonImages :
                                  &CategoryImageAccess::m_smallRibbonImages);
    }
    static void SetSize(CMFCRibbonCategory& category, BOOL large, CSize size) {
        category.*(large ? &CategoryImageAccess::m_largeRibbonImageSize :
                           &CategoryImageAccess::m_smallRibbonImageSize) = size;
    }
    static void Copy(CMFCRibbonCategory* dest, const CMFCRibbonCategory& src) {
        auto copy = [&](auto field) {
            if (dest->*field) ::ImageList_Destroy(dest->*field);
            dest->*field = src.*field ? ::ImageList_Duplicate(src.*field) : nullptr;
        };
        copy(&CategoryImageAccess::m_smallRibbonImages);
        copy(&CategoryImageAccess::m_largeRibbonImages);
        dest->*&CategoryImageAccess::m_smallRibbonImageSize = src.*&CategoryImageAccess::m_smallRibbonImageSize;
        dest->*&CategoryImageAccess::m_largeRibbonImageSize = src.*&CategoryImageAccess::m_largeRibbonImageSize;
    }
};
}

namespace {
// The SDK's inline IsVisible, GetContextID and SetData access these fields
// directly. Keep them in the native storage for exported category instances.
// Classes supplied by OpenMFC clients can still use the compact base layout.
struct NativeCategory final : CMFCRibbonCategory {
    BYTE padding[0xa8 - sizeof(CMFCRibbonCategory)]{};
    RibbonCategoryContext context;
    BYTE tail[0xb30 - 0xa8 - sizeof(RibbonCategoryContext)]{};
    NativeCategory() { Layout(this).embedded = &context; }
};
static_assert(offsetof(NativeCategory, context) == 0xa8);
static_assert(offsetof(RibbonCategoryContext, data) == 0x10);
static_assert(sizeof(NativeCategory) == 0xb30);
}

CMFCRibbonCategory* OpenMfcNewRibbonCategory() {
    return new (std::nothrow) NativeCategory;
}

CMFCRibbonPanel* OpenMfcAddPanelWithIcon(CMFCRibbonCategory& category, LPCWSTR caption, int index) {
    auto images = CategoryImageAccess::List(category, FALSE);
    CategoryLayout::PanelIcon icon(images ? ::ImageList_GetIcon(images, index, ILD_TRANSPARENT) : nullptr,
                                   &::DestroyIcon);
    auto* panel = category.AddPanel(caption, icon.get());
    if (panel && icon) Layout(&category).icons.push_back(std::move(icon));
    return panel;
}

RibbonCategoryContext& OpenMfcCategoryContext(const CMFCRibbonCategory* category) {
    auto& layout = Layout(category);
    return layout.embedded ? *layout.embedded : layout.context;
}

void OpenMfcLayoutRibbonCategory(CMFCRibbonCategory* category, CDC* dc, CRect rect) {
    if (!category) return;
    Layout(category).rect = rect;
    impl__RecalcLayout_CMFCRibbonCategory__UEAAXPEAVCDC___Z(category, dc);
}

void OpenMfcAttachCategoryMenu(CMFCRibbonCategory* category, CMFCRibbonPanelMenuBar* menu,
                               CMFCRibbonBaseElement* parent) {
    if (!category) return;
    auto& layout = Layout(category);
    layout.menu = menu;
    layout.parentButton = parent;
    for (auto* panel : Panels(category)) OpenMfcAttachPanelMenu(panel, menu, parent);
}

extern "C" void MS_ABI impl___1CMFCRibbonPanel__UEAA_XZ(void* pThis);

// Symbol: ??0CMFCRibbonCategory@@IEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonCategory__IEAA_XZ(void* pThis) {
    if (!pThis) return nullptr;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    return new(pThis) NativeCategory();
}
// Symbol: ??1CMFCRibbonCategory@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonCategory__UEAA_XZ(void* pThis) {
    auto* category = reinterpret_cast<CMFCRibbonCategory*>(pThis);
    if (!category) return;

    std::vector<CMFCRibbonPanel*> ownedPanels;
    {
        std::lock_guard<std::mutex> lock(g_ribbonMutex);
        if (auto it = g_ribbonCategories.find(category); it != g_ribbonCategories.end()) {
            ownedPanels.assign(it->second.ownedPanels.begin(), it->second.ownedPanels.end());
            g_ribbonCategories.erase(it);
        }
        for (auto& [_, barState] : g_ribbonBars) {
            if (barState.activeCategory == category) {
                barState.activeCategory = nullptr;
            }
            barState.ownedCategories.erase(category);
            auto& categories = barState.categories;
            categories.erase(std::remove(categories.begin(), categories.end(), category), categories.end());
        }
    }

    for (CMFCRibbonPanel* panel : ownedPanels) {
        if (panel) {
            impl___1CMFCRibbonPanel__UEAA_XZ(panel);
            ::operator delete(panel);
        }
    }

    category->CMFCRibbonCategory::~CMFCRibbonCategory();
}
// Symbol: ?AddPanel@CMFCRibbonCategory@@QEAAPEAVCMFCRibbonPanel@@PEB_WPEAUHICON__@@PEAUCRuntimeClass@@@Z
extern "C" CMFCRibbonPanel* MS_ABI impl__AddPanel_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__PEB_WPEAUHICON____PEAUCRuntimeClass___Z(
    CMFCRibbonCategory* pThis, const wchar_t* lpszLabel, HICON__* hIcon, CRuntimeClass*) {
    if (!pThis) return nullptr;

    auto* panel = new CMFCRibbonPanel(lpszLabel, hIcon);
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    auto& state = g_ribbonCategories[pThis];
    state.panels.push_back(panel);
    state.ownedPanels.insert(panel);
    g_ribbonPanels.try_emplace(panel);
    return panel;
}
// Symbol: ?GetPanel@CMFCRibbonCategory@@QEAAPEAVCMFCRibbonPanel@@H@Z
extern "C" CMFCRibbonPanel* MS_ABI impl__GetPanel_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__H_Z(
    CMFCRibbonCategory* pThis, int nIndex) {
    if (!pThis || nIndex < 0) return nullptr;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    auto it = g_ribbonCategories.find(pThis);
    if (it == g_ribbonCategories.end()) return nullptr;
    const auto& panels = it->second.panels;
    if (nIndex >= static_cast<int>(panels.size())) return nullptr;
    return panels[static_cast<size_t>(nIndex)];
}
// Symbol: ?GetPanelCount@CMFCRibbonCategory@@QEBAHXZ
extern "C" int MS_ABI impl__GetPanelCount_CMFCRibbonCategory__QEBAHXZ(const CMFCRibbonCategory* pThis) {
    if (!pThis) return 0;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    auto it = g_ribbonCategories.find(const_cast<CMFCRibbonCategory*>(pThis));
    return (it == g_ribbonCategories.end()) ? 0 : static_cast<int>(it->second.panels.size());
}
// Symbol: ?CreateObject@CMFCRibbonCategory@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonCategory__SAPEAVCObject__XZ() {
    return CMFCRibbonCategory::GetThisClass()->CreateObject();
}
// Symbol: ?GetRuntimeClass@CMFCRibbonCategory@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCRibbonCategory__UEBAPEAUCRuntimeClass__XZ(
    const CMFCRibbonCategory* pThis) {
    return CMFCRibbonCategory::GetThisClass();
}
// Symbol: ?GetThisClass@CMFCRibbonCategory@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonCategory__SAPEAUCRuntimeClass__XZ() {
    return CMFCRibbonCategory::GetThisClass();
}
// Symbol: ?AddHidden@CMFCRibbonCategory@@QEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__AddHidden_CMFCRibbonCategory__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonCategory* pThis, CMFCRibbonBaseElement* pElem) {
    if (!pThis || !pElem) return;
    auto& hidden = Layout(pThis).hidden;
    for (const auto& item : hidden) if (item.get() == pElem) return;
    rs::CallSetParentCategory(pElem, pThis);
    rs::CallSetParentRibbonBar(pElem, pThis->GetParentRibbonBar());
    hidden.emplace_back(pElem);
}
// Symbol: ?CleanUpSizes@CMFCRibbonCategory@@IEAAXXZ
extern "C" void MS_ABI impl__CleanUpSizes_CMFCRibbonCategory__IEAAXXZ(
    CMFCRibbonCategory* pThis) {
    if (!pThis) return;
    auto& layout = Layout(pThis);
    layout.widths.clear();
    layout.minimum.clear();
    for (auto* panel : Panels(pThis)) impl__CleanUpSizes_CMFCRibbonPanel__IEAAXXZ(panel);
    for (const auto& item : layout.hidden) rs::CallCleanUpSizes(item.get());
}
// Symbol: ?CommonInit@CMFCRibbonCategory@@IEAAXPEAVCMFCRibbonBar@@PEB_WIIVCSize@@2@Z
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonCategory__IEAAXPEAVCMFCRibbonBar__PEB_WIIVCSize__2_Z(
    CMFCRibbonCategory* category, CMFCRibbonBar* bar, const wchar_t* name,
    UINT smallResource, UINT large, CSize smallSize, CSize largeSize)
{
    if (category) category->CommonInit(bar, name, smallResource, large, smallSize, largeSize);
}
// Symbol: ?CopyFrom@CMFCRibbonCategory@@UEAAXAEAV1@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonCategory__UEAAXAEAV1__Z(
    CMFCRibbonCategory* pThis, CMFCRibbonCategory& src) {
    if (!pThis || pThis == &src) return;
    auto& contents = RibbonCategoryStates()[pThis];
    auto old = std::move(contents.ownedPanels);
    contents.panels.clear();
    for (auto* panel : old) delete panel;
    auto& target = Layout(pThis);
    auto& source = Layout(&src);
    target.hidden.clear();
    target.order = source.order;
    target.rect = source.rect;
    target.rtl = source.rtl;
    target.offset = 0;
    target.widths.clear();
    target.minimum.clear();
    pThis->CommonInit(src.GetParentRibbonBar(), src.GetName(), 0, 0,
                      src.GetImageSize(FALSE), src.GetImageSize(TRUE));
    CategoryImageAccess::Copy(pThis, src);
    const auto& original = RibbonCategoryStates()[&src].tab;
    if (original) {
        contents.tab->SetOriginal(original.get());
        rs::State(contents.tab.get()).keys = rs::State(original.get()).keys;
    }
    for (auto* panel : Panels(&src)) {
        auto copy = std::make_unique<CMFCRibbonPanel>();
        impl__CopyFrom_CMFCRibbonPanel__MEAAXAEAV1__Z(copy.get(), *panel);
        for (int i = 0; i < copy->GetCount(); ++i)
            if (auto* item = copy->GetElement(i)) rs::CallSetParentCategory(item, pThis);
        pThis->AddPanel(copy.release());
    }
    for (const auto& item : source.hidden) {
        auto copy = rs::CloneElement(item.get());
        if (!copy) continue;
        copy->SetOriginal(item.get());
        impl__AddHidden_CMFCRibbonCategory__QEAAXPEAVCMFCRibbonBaseElement___Z(pThis, copy.release());
    }
}
// Symbol: ?EnsureVisible@CMFCRibbonCategory@@IEAAXPEAVCMFCRibbonButton@@@Z
extern "C" void MS_ABI impl__EnsureVisible_CMFCRibbonCategory__IEAAXPEAVCMFCRibbonButton___Z(
    CMFCRibbonCategory* pThis, CMFCRibbonButton* pButton) {
    if (!pThis || !pButton) return;
    auto* panel = impl__FindPanelWithElem_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__PEBVCMFCRibbonBaseElement___Z(pThis, pButton);
    if (!panel) return;
    const auto area = Layout(pThis).rect;
    const auto bounds = OpenMfcPanelRect(panel);
    if (bounds.left < area.left) impl__OnScrollHorz_CMFCRibbonCategory__UEAAHHH_Z(pThis, TRUE, area.left - bounds.left);
    else if (bounds.right > area.right) impl__OnScrollHorz_CMFCRibbonCategory__UEAAHHH_Z(pThis, FALSE, bounds.right - area.right);
}
// Symbol: ?FindByData@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@_KH@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement___KH_Z(
    const CMFCRibbonCategory* pThis, DWORD_PTR dwData, int visibleOnly) {
    if (!pThis) return nullptr;
    for (auto* panel : Panels(pThis))
        if (auto* match = impl__FindByData_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement___K_Z(panel, dwData)) return match;
    if (!visibleOnly) {
        for (const auto& item : Layout(pThis).hidden)
            if (auto* match = rs::CallFindByData(item.get(), dwData)) return match;
    }
    return nullptr;
}
// Symbol: ?FindByID@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@IH@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__IH_Z(
    const CMFCRibbonCategory* pThis, UINT nID, int visibleOnly) {
    if (!pThis) return nullptr;
    for (auto* panel : Panels(pThis))
        if (auto* match = impl__FindByID_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__I_Z(panel, nID)) return match;
    if (!visibleOnly) {
        for (const auto& item : Layout(pThis).hidden)
            if (auto* match = rs::CallFindByID(item.get(), nID)) return match;
    }
    return nullptr;
}
// Symbol: ?FindPanelWithElem@CMFCRibbonCategory@@QEAAPEAVCMFCRibbonPanel@@PEBVCMFCRibbonBaseElement@@@Z
extern "C" CMFCRibbonPanel* MS_ABI impl__FindPanelWithElem_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__PEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonCategory* pThis, const CMFCRibbonBaseElement* pElement) {
    if (!pElement) return nullptr;
    for (auto* panel : Panels(pThis))
        if (impl__HasElement_CMFCRibbonPanel__QEBAHPEBVCMFCRibbonBaseElement___Z(panel, pElement)) return panel;
    return nullptr;
}
// Symbol: ?GetDroppedDown@CMFCRibbonCategory@@QEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonCategory* pThis) {
    for (auto* panel : Panels(pThis))
        if (auto* item = impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(panel)) return item;
    return nullptr;
}
// Symbol: ?GetElements@CMFCRibbonCategory@@QEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElements_CMFCRibbonCategory__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonCategory* pThis,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements) {
    arElements.RemoveAll();
    if (!pThis) return;
    for (auto* panel : Panels(pThis)) impl__GetElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(panel, arElements);
    for (const auto& item : Layout(pThis).hidden) arElements.Add(item.get());
}
// Symbol: ?GetElementsByID@CMFCRibbonCategory@@QEAAXIAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonCategory__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonCategory* pThis, unsigned int uiCmd,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements) {
    if (!pThis) return;
    for (auto* panel : Panels(pThis)) impl__GetElementsByID_CMFCRibbonPanel__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(panel, uiCmd, arElements);
    for (const auto& item : Layout(pThis).hidden) rs::CallGetElementsByID(item.get(), uiCmd, arElements);
}
// Symbol: ?GetFirstVisibleElement@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFirstVisibleElement_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonCategory* pThis) {
    if (!pThis) return nullptr;
    RibbonElementArray items;
    impl__GetVisibleElements_CMFCRibbonCategory__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(const_cast<CMFCRibbonCategory*>(pThis), items);
    return items.GetSize() ? items[0] : nullptr;
}
// Symbol: ?GetFocused@CMFCRibbonCategory@@QEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonCategory* pThis) {
    for (auto* panel : Panels(pThis))
        if (auto* item = impl__GetFocused_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(panel)) return item;
    return nullptr;
}
// Symbol: ?GetHighlighted@CMFCRibbonCategory@@QEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetHighlighted_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonCategory* pThis) {
    for (auto* panel : Panels(pThis))
        if (auto* item = impl__GetHighlighted_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(panel)) return item;
    return nullptr;
}
// Symbol: ?GetImageSize@CMFCRibbonCategory@@QEBA?AVCSize@@H@Z
extern "C" CSize* MS_ABI impl__GetImageSize_CMFCRibbonCategory__QEBA_AVCSize__H_Z(
    const CMFCRibbonCategory* category, CSize* result, BOOL large)
{
    if (result) *result = category ? category->GetImageSize(large) : CSize(0, 0);
    return result;
}
// Symbol: ?GetItemIDsList@CMFCRibbonCategory@@QEBAXAEAV?$CList@II@@H@Z
extern "C" void MS_ABI impl__GetItemIDsList_CMFCRibbonCategory__QEBAXAEAV__CList_II__H_Z(
    const CMFCRibbonCategory* pThis, CList<UINT, UINT>& lstIDs, int hiddenOnly) {
    if (!pThis) return;
    if (!hiddenOnly)
        for (auto* panel : Panels(pThis)) impl__GetItemIDsList_CMFCRibbonPanel__QEBAXAEAV__CList_II___Z(panel, lstIDs);
    for (const auto& item : Layout(pThis).hidden) rs::CallGetItemIDsList(item.get(), lstIDs);
}
// Symbol: ?GetLastVisibleElement@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetLastVisibleElement_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonCategory* pThis) {
    if (!pThis) return nullptr;
    RibbonElementArray items;
    impl__GetVisibleElements_CMFCRibbonCategory__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(const_cast<CMFCRibbonCategory*>(pThis), items);
    return items.GetSize() ? items[items.GetSize() - 1] : nullptr;
}
// Symbol: ?GetMaxHeight@CMFCRibbonCategory@@QEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__GetMaxHeight_CMFCRibbonCategory__QEAAHPEAVCDC___Z(
    CMFCRibbonCategory* pThis, CDC* pDC) {
    int height = 0;
    for (auto* panel : Panels(pThis))
        height = std::max(height, impl__GetHeight_CMFCRibbonPanel__MEBAHPEAVCDC___Z(panel, pDC));
    return height;
}
// Symbol: ?GetMinWidth@CMFCRibbonCategory@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__GetMinWidth_CMFCRibbonCategory__IEAAHPEAVCDC___Z(
    CMFCRibbonCategory* pThis, CDC* pDC) {
    if (!pThis) return 0;
    int width = 2;
    for (auto* panel : Panels(pThis))
        width += impl__GetMinWidth_CMFCRibbonPanel__IEAAHPEAVCDC___Z(panel, pDC) + 2;
    return width;
}
// Symbol: ?GetPanelFromPoint@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonPanel@@VCPoint@@@Z
extern "C" CMFCRibbonPanel* MS_ABI impl__GetPanelFromPoint_CMFCRibbonCategory__QEBAPEAVCMFCRibbonPanel__VCPoint___Z(
    const CMFCRibbonCategory* pThis, CPoint pt) {
    for (auto* panel : Panels(pThis)) {
        const auto bounds = OpenMfcPanelRect(panel);
        if (::PtInRect(&bounds, {pt.x, pt.y})) return panel;
    }
    return nullptr;
}
// CMFCRibbonCategory::GetPanelIndex(const CMFCRibbonPanel*) const -- retail
// scans the panel CArray for the pointer and returns its index or -1.
// Implemented over the side-table panel list.
// Symbol: ?GetPanelIndex@CMFCRibbonCategory@@QEBAHPEBVCMFCRibbonPanel@@@Z
extern "C" int MS_ABI impl__GetPanelIndex_CMFCRibbonCategory__QEBAHPEBVCMFCRibbonPanel___Z(
    const CMFCRibbonCategory* pThis, const CMFCRibbonPanel* pPanel)
{
    if (!pThis || !pPanel) return -1;

    std::lock_guard<std::mutex> lock(RibbonMutex());
    auto it = RibbonCategoryStates().find(pThis);
    if (it == RibbonCategoryStates().end()) return -1;

    const auto& panels = it->second.panels;
    for (size_t i = 0; i < panels.size(); i++) {
        if (panels[i] == pPanel) {
            return static_cast<int>(i);
        }
    }
    return -1;
}
// Symbol: ?GetParentButton@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetParentButton_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonCategory* pThis) {
    return pThis ? Layout(pThis).parentButton : nullptr;
}
namespace {
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t*, const wchar_t*);
extern "C" BOOL MS_ABI impl__Load_CPngImage__QEAAHIPEAUHINSTANCE_____Z(void*, UINT, HINSTANCE);

HIMAGELIST LoadRibbonImageStrip(UINT resource, CSize size) {
    if (!resource || resource > 0xffff || size.cx <= 0 || size.cy <= 0) return nullptr;
    const wchar_t* name = MAKEINTRESOURCEW(resource);
    const HINSTANCE pngModule = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, L"PNG");
    CBitmap png;
    const bool decodedPng = pngModule && ::FindResourceW(pngModule, name, L"PNG") &&
        impl__Load_CPngImage__QEAAHIPEAUHINSTANCE_____Z(&png, resource, pngModule);
    const HINSTANCE bitmapModule = decodedPng ? nullptr :
        impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_BITMAP);
    const auto image = decodedPng ? static_cast<HBITMAP>(png.Detach()) :
        static_cast<HBITMAP>(::LoadImageW(bitmapModule ? bitmapModule : AfxGetInstanceHandle(), name,
                                        IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION));
    if (!image) return nullptr;
    std::unique_ptr<std::remove_pointer_t<HBITMAP>, decltype(&::DeleteObject)> bitmap(image, &::DeleteObject);
    BITMAP info{};
    if (!::GetObjectW(image, sizeof(info), &info) || info.bmWidth <= 0 ||
        info.bmHeight != size.cy || info.bmWidth % size.cx != 0) return nullptr;

    const int count = info.bmWidth / size.cx;
    bool hasAlpha = decodedPng;
    if (!hasAlpha && info.bmBitsPixel == 32 && info.bmBits) {
        const auto* pixels = static_cast<const BYTE*>(info.bmBits);
        for (int row = 0; row < info.bmHeight && !hasAlpha; ++row) {
            const auto* line = pixels + static_cast<size_t>(row) * info.bmWidthBytes;
            for (int column = 0; column < info.bmWidth; ++column) {
                if (line[static_cast<size_t>(column) * 4 + 3]) {
                    hasAlpha = true;
                    break;
                }
            }
        }
    }
    const HIMAGELIST list = ::ImageList_Create(size.cx, size.cy, ILC_COLOR32 | (hasAlpha ? 0 : ILC_MASK), count, 1);
    if (!list) return nullptr;
    const int start = hasAlpha ? ::ImageList_Add(list, image, nullptr) :
        ::ImageList_AddMasked(list, image, RGB(255, 0, 255));
    if (start >= 0 && ::ImageList_GetImageCount(list) == count) return list;
    ::ImageList_Destroy(list);
    return nullptr;
}
}

void CMFCRibbonCategory::SetImageResources(UINT smallResource, UINT large, CSize smallSize, CSize largeSize) {
    auto& layout = Layout(this);
    layout.imageID[0] = smallResource;
    layout.imageID[1] = large;
    const auto smallList = LoadRibbonImageStrip(smallResource, smallSize);
    const auto largeList = LoadRibbonImageStrip(large, largeSize);
    if (m_smallRibbonImages) ::ImageList_Destroy(m_smallRibbonImages);
    if (m_largeRibbonImages) ::ImageList_Destroy(m_largeRibbonImages);
    m_smallRibbonImages = smallList;
    m_largeRibbonImages = largeList;
    m_smallRibbonImageSize = smallSize;
    m_largeRibbonImageSize = largeSize;
}

CSize CMFCRibbonCategory::GetImageSize(BOOL large) const {
    return large ? m_largeRibbonImageSize : m_smallRibbonImageSize;
}

int CMFCRibbonCategory::GetImageCount(BOOL large) const {
    const HIMAGELIST list = large ? m_largeRibbonImages : m_smallRibbonImages;
    return list ? ::ImageList_GetImageCount(list) : 0;
}

BOOL CMFCRibbonCategory::OnDrawImage(CDC* dc, CRect rect, CMFCRibbonBaseElement*, BOOL large, int index, BOOL center) {
    const HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || rect.IsRectEmpty() || index < 0 || index >= GetImageCount(large)) return FALSE;
    const HIMAGELIST list = large ? m_largeRibbonImages : m_smallRibbonImages;
    const CSize size = GetImageSize(large);
    const int width = (std::min)(size.cx, rect.Width());
    const int height = (std::min)(size.cy, rect.Height());
    const int x = rect.left + (center ? (rect.Width() - width) / 2 : 0);
    const int y = rect.top + (center ? (rect.Height() - height) / 2 : 0);
    if (width == size.cx && height == size.cy)
        return ::ImageList_Draw(list, index, hdc, x, y, ILD_TRANSPARENT);

    const HICON icon = ::ImageList_GetIcon(list, index, ILD_TRANSPARENT);
    if (!icon) return FALSE;
    const BOOL drawn = ::DrawIconEx(hdc, x, y, icon, width, height, 0, nullptr, DI_NORMAL);
    ::DestroyIcon(icon);
    return drawn;
}

CMFCRibbonBar* CMFCRibbonCategory::GetParentRibbonBar() const {
    const auto found = g_ribbonBarStates.find(m_parentRibbonBar);
    return found == g_ribbonBarStates.end() ? nullptr : m_parentRibbonBar;
}

extern "C" void MS_ABI impl__SetName_CMFCRibbonCategory__QEAAXPEB_W_Z(
    CMFCRibbonCategory*, const wchar_t*);

void CMFCRibbonCategory::CommonInit(CMFCRibbonBar* bar, const wchar_t* name, UINT smallResource, UINT large,
                                    CSize smallSize, CSize largeSize) {
    auto& tab = g_ribbonCategoryStates[this].tab;
    if (!tab) tab = std::make_unique<CMFCRibbonTab>();
    tab->CMFCRibbonBaseElement::SetParentCategory(this);
    impl__SetName_CMFCRibbonCategory__QEAAXPEB_W_Z(this, name);
    SetParentRibbonBar(bar);
    SetImageResources(smallResource, large, smallSize, largeSize);
}

CMFCRibbonCategory::CMFCRibbonCategory(const wchar_t* name, UINT smallResource, UINT large) {
    CommonInit(nullptr, name, smallResource, large, CSize(16, 16), CSize(32, 32));
}
CMFCRibbonCategory::~CMFCRibbonCategory() {
    // Removing a floating category may destroy a second, cloned category.
    auto layout = CategoryLayouts().extract(this);
    if (!layout.empty()) layout.mapped().popup.reset();
    ClearRibbonCategoryState(this);
    if (m_smallRibbonImages) ::ImageList_Destroy(m_smallRibbonImages);
    if (m_largeRibbonImages) ::ImageList_Destroy(m_largeRibbonImages);
}
CMFCRibbonPanel* CMFCRibbonCategory::AddPanel(const wchar_t* lpszLabel, HICON hIcon, CRuntimeClass*) {
    auto* panel = new (std::nothrow) CMFCRibbonPanel(lpszLabel, hIcon);
    if (!panel) return nullptr;

    RibbonCategoryState& state = g_ribbonCategoryStates[this];
    state.panels.push_back(panel);
    state.ownedPanels.insert(panel);
    return panel;
}
void CMFCRibbonCategory::AddPanel(CMFCRibbonPanel* pPanel) {
    if (!pPanel) return;
    RibbonCategoryState& state = g_ribbonCategoryStates[this];
    if (std::find(state.panels.begin(), state.panels.end(), pPanel) == state.panels.end()) {
        state.panels.push_back(pPanel);
    }
    state.ownedPanels.insert(pPanel);
    g_ribbonPanelStates[pPanel];
}
int CMFCRibbonCategory::GetPanelCount() const {
    auto it = g_ribbonCategoryStates.find(this);
    return it == g_ribbonCategoryStates.end() ? 0 : static_cast<int>(it->second.panels.size());
}
CMFCRibbonPanel* CMFCRibbonCategory::GetPanel(int nIndex) const {
    auto it = g_ribbonCategoryStates.find(this);
    if (it == g_ribbonCategoryStates.end()) return nullptr;
    if (nIndex < 0 || nIndex >= static_cast<int>(it->second.panels.size())) return nullptr;
    return it->second.panels[static_cast<size_t>(nIndex)];
}
CString CMFCRibbonCategory::GetName() const { return m_strName; }
// Symbol: ??0CMFCRibbonCategory@@IEAA@PEAVCMFCRibbonBar@@PEB_WIIVCSize@@2@Z
extern "C" void* MS_ABI impl___0CMFCRibbonCategory__IEAA_PEAVCMFCRibbonBar__PEB_WIIVCSize__2_Z(
    void* storage, CMFCRibbonBar* bar, const wchar_t* name, UINT smallResource, UINT large,
    CSize smallSize, CSize largeSize) {
    if (!storage) return nullptr;
    auto* category = new (storage) NativeCategory();
    category->CommonInit(bar, name, smallResource, large, smallSize, largeSize);
    return category;
}
//=============================================================================
// CMFCRibbonCategory — remaining exports.
//
// Every body below was decoded from the retail mfc140 export (ordinal -> RVA
// -> objdump); the RVA is cited on each one.  Two facts shape the whole block:
//
//  * The retail category carries far more state than the clean-room class —
//    the bodies below reference members out past +0xb00.  The ones that
//    matter here are
//    the panel CArray (m_arPanels at +0x7a0 — its data pointer at +0x7a8 and
//    its size at +0x7b0), the parent ribbon bar (m_pParentRibbonBar at
//    +0x760), the category rect (m_rect at +0xc0), the per-child rect
//    (+0x7c..+0x88), the horizontal scroll offset (m_nScrollOffset at
//    +0x758), the two embedded scroll buttons (m_ScrollLeft at +0x268 and
//    m_ScrollRight at +0x4e0) plus the parent menu bar (m_pParentMenuBar at
//    +0x768), the embedded tab element (m_Tab at +0xd8), the base class's
//    CAccessibilityData block (+0x40), the two CMFCToolBarImages lists
//    (m_SmallImages at +0x7d0 and m_LargeImages at +0x968, each with its
//    image size at +0x68 into it, i.e. +0x838 / +0x9d0), the collapse-order
//    CArray (m_arCollapseOrder at +0x778) and the non-visible element CArray
//    (m_arElements at +0xb00, data +0xb08 / size +0xb10).  OpenMFC's clean-room
//    CMFCRibbonCategory declares only m_strName plus a 64-byte opaque pad, so
//    NONE of those members exists here.
//  * The one thing OpenMFC does model is the panel list, kept in the
//    ribbon_state side table (see detail/RibbonState.h and AddPanel above).
//    Wherever retail only needs m_arPanels, the body is transcribed in full
//    against that side table; everywhere else the function is left a
//    documented no-op rather than a guess.
//
// Where retail has a branch for "no parent ribbon bar" or "no image size",
// that branch is the only reachable state in OpenMFC and is called out as
// such.  Deviations from retail are named explicitly.
//=============================================================================

namespace {

// m_strName is protected and the exported entry points are free functions.
// A derived class may reach a protected base member through a pointer to
// itself; no object of this type is ever created (it exists only to name the
// access path).  Reading the name has a public accessor — CMFCRibbonCategory::
// GetName() — so only the setter needs this.
struct RibbonCategoryNameAccess : public CMFCRibbonCategory {
    static void Set(CMFCRibbonCategory* pCategory, const CString& str) {
        static_cast<RibbonCategoryNameAccess*>(pCategory)->m_strName = str;
    }
};

} // namespace

// Symbol: ?accHitTest@CMFCRibbonCategory@@UEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CMFCRibbonCategory__UEAAJJJPEAUtagVARIANT___Z(
    CMFCRibbonCategory* pThis, long xLeft, long yTop, VARIANT* pvarChild) {
    if (!pThis || !pvarChild) return E_INVALIDARG;
    pvarChild->vt = VT_EMPTY;
    POINT pt{xLeft, yTop};
    if (auto* parent = ParentWindow(pThis))
        ::ScreenToClient(parent->GetSafeHwnd(), &pt);
    auto* panel = impl__GetPanelFromPoint_CMFCRibbonCategory__QEBAPEAVCMFCRibbonPanel__VCPoint___Z(pThis, CPoint(pt));
    if (!panel && !::PtInRect(Layout(pThis).rect, pt)) return S_FALSE;
    pvarChild->vt = VT_I4;
    pvarChild->lVal = panel ? impl__GetPanelIndex_CMFCRibbonCategory__QEBAHPEBVCMFCRibbonPanel___Z(pThis, panel) + 1 : 0;
    return S_OK;
}

// Symbol: ?accLocation@CMFCRibbonCategory@@UEAAJPEAJ000UtagVARIANT@@@Z
extern "C" long MS_ABI impl__accLocation_CMFCRibbonCategory__UEAAJPEAJ000UtagVARIANT___Z(
    CMFCRibbonCategory* pThis, long* pxLeft, long* pyTop, long* pcxWidth,
    long* pcyHeight, VARIANT varChild) {
    if (!pThis || !pxLeft || !pyTop || !pcxWidth || !pcyHeight || varChild.vt != VT_I4) return E_INVALIDARG;
    CRect rect = Layout(pThis).rect;
    if (varChild.lVal != 0) {
        auto* panel = pThis->GetPanel(varChild.lVal - 1);
        if (!panel) return S_FALSE;
        rect = CRect(OpenMfcPanelRect(panel));
    }
    if (auto* parent = ParentWindow(pThis))
        ::MapWindowPoints(parent->GetSafeHwnd(), nullptr, reinterpret_cast<POINT*>(&rect), 2);
    *pxLeft = rect.left;
    *pyTop = rect.top;
    *pcxWidth = rect.Width();
    *pcyHeight = rect.Height();
    return S_OK;
}

// CMFCRibbonCategory::accNavigate(long, VARIANT, VARIANT*) — transcribed in
// full from retail RVA 0xf1200.  The only category state it reads is the
// panel count (m_arPanels size at +0x7b0), which OpenMFC keeps in the ribbon
// state side table, so the whole control flow carries over:
//
//   pvarEnd->vt = VT_EMPTY;                        (written before any check)
//   if (varStart.vt != VT_I4) return E_INVALIDARG;
//   NAVDIR_LEFT(3) / NAVDIR_PREVIOUS(6):
//       lVal == 0 -> the parent bar's last tab (see below), else
//       --lVal; pvarEnd = VT_I4/lVal; > 0 ? S_OK : (VT_EMPTY, S_FALSE)
//   NAVDIR_RIGHT(4) / NAVDIR_NEXT(5):
//       lVal == 0 -> S_FALSE, else
//       ++lVal; pvarEnd = VT_I4/lVal; > panel count ? (VT_EMPTY, S_FALSE) : S_OK
//   NAVDIR_FIRSTCHILD(7): lVal != 0 ? S_FALSE : (VT_I4/1, S_OK)
//   NAVDIR_LASTCHILD(8):  lVal != 0 ? S_FALSE : (VT_I4/panel count, S_OK)
//   anything else: S_FALSE
//
// The one branch that cannot be reproduced is LEFT/PREVIOUS with lVal == 0:
// retail walks to m_pParentRibbonBar (+0x760), and when it is NULL or has no
// window (+0x40) returns S_FALSE — which is what happens here, since OpenMFC
// declares no ribbon-bar member.  With a bar it would hand back, as a
// VT_DISPATCH, the last element of the CArray inside the bar's m_TabElements
// group (data at +0x620, size at +0x628) — or the bar's m_Tabs group itself
// (+0x1a58) when that array is empty — via ExternalAddRef + GetInterface with
// the IID at 0x1802d7a98, which objdump reads as
// {00020400-0000-0000-C000-000000000046} = IID_IDispatch.
// Deviation: retail writes through pvarEnd with no NULL check; this guards it.
// Symbol: ?accNavigate@CMFCRibbonCategory@@UEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonCategory__UEAAJJUtagVARIANT__PEAU2__Z(
    CMFCRibbonCategory* pThis, long navDir, VARIANT varStart, VARIANT* pvarEnd)
{
    if (!pThis || !pvarEnd) return E_INVALIDARG;

    pvarEnd->vt = 0 /*VT_EMPTY*/;
    if (varStart.vt != 3 /*VT_I4*/) return E_INVALIDARG;

    const long nPanels = static_cast<long>(
        impl__GetPanelCount_CMFCRibbonCategory__QEBAHXZ(pThis));

    switch (navDir) {
    case 3 /*NAVDIR_LEFT*/:
    case 6 /*NAVDIR_PREVIOUS*/: {
        long nChild = varStart.lVal;
        if (nChild == 0) return S_FALSE;   // retail: last tab of m_pParentRibbonBar
        nChild--;
        pvarEnd->vt = 3 /*VT_I4*/;
        pvarEnd->lVal = nChild;
        if (nChild > 0) return S_OK;
        pvarEnd->vt = 0 /*VT_EMPTY*/;
        return S_FALSE;
    }
    case 4 /*NAVDIR_RIGHT*/:
    case 5 /*NAVDIR_NEXT*/: {
        long nChild = varStart.lVal;
        if (nChild == 0) return S_FALSE;
        nChild++;
        pvarEnd->vt = 3 /*VT_I4*/;
        pvarEnd->lVal = nChild;
        if (nChild > nPanels) {
            pvarEnd->vt = 0 /*VT_EMPTY*/;
            return S_FALSE;
        }
        return S_OK;
    }
    case 7 /*NAVDIR_FIRSTCHILD*/:
        if (varStart.lVal != 0) return S_FALSE;
        pvarEnd->vt = 3 /*VT_I4*/;
        pvarEnd->lVal = 1;
        return S_OK;
    case 8 /*NAVDIR_LASTCHILD*/:
        if (varStart.lVal != 0) return S_FALSE;
        pvarEnd->vt = 3 /*VT_I4*/;
        pvarEnd->lVal = nPanels;
        return S_OK;
    default:
        return S_FALSE;
    }
}

// Symbol: ?get_accChild@CMFCRibbonCategory@@UEAAJUtagVARIANT@@PEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accChild_CMFCRibbonCategory__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z(
    CMFCRibbonCategory* pThis, VARIANT varChild, IDispatch** ppdispChild) {
    if (!pThis || !ppdispChild) return E_INVALIDARG;
    *ppdispChild = nullptr;
    if (varChild.vt != VT_I4 || varChild.lVal < 1) return S_FALSE;
    auto* panel = pThis->GetPanel(varChild.lVal - 1);
    if (!panel) return S_FALSE;
    *ppdispChild = OpenMfcCategoryAccessible(pThis, panel);
    return *ppdispChild ? S_OK : E_OUTOFMEMORY;
}

// CMFCRibbonCategory::get_accChildCount(long*) — transcribed in full from
// retail RVA 0xf1040:
//   if (pcountChildren == NULL) return E_INVALIDARG;
//   *pcountChildren = (long)m_arPanels.GetSize();   (32-bit store)
//   return S_OK;
// The panel count is the one piece of category state OpenMFC models.
// Symbol: ?get_accChildCount@CMFCRibbonCategory@@UEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CMFCRibbonCategory__UEAAJPEAJ_Z(
    CMFCRibbonCategory* pThis, long* pcountChildren)
{
    if (!pThis) return E_INVALIDARG;
    if (!pcountChildren) return E_INVALIDARG;
    *pcountChildren =
        static_cast<long>(impl__GetPanelCount_CMFCRibbonCategory__QEBAHXZ(pThis));
    return S_OK;
}

extern "C" void* MS_ABI impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(CMFCRibbonBar*);

// Symbol: ?get_accParent@CMFCRibbonCategory@@UEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCRibbonCategory__UEAAJPEAPEAUIDispatch___Z(
    CMFCRibbonCategory* pThis, IDispatch** ppdispParent) {
    if (!pThis || !ppdispParent) return E_INVALIDARG;
    *ppdispParent = static_cast<IDispatch*>(
        impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(pThis->GetParentRibbonBar()));
    return *ppdispParent ? S_OK : S_FALSE;
}

// Symbol: ?GetTextTopLine@CMFCRibbonCategory@@QEBAHXZ
extern "C" int MS_ABI impl__GetTextTopLine_CMFCRibbonCategory__QEBAHXZ(
    const CMFCRibbonCategory* category)
{
    if (!category) return -1;
    const CSize size = category->GetImageSize(TRUE);
    return size.cx || size.cy ? size.cy + 5 : -1;
}

// Symbol: ?GetVisibleElements@CMFCRibbonCategory@@QEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetVisibleElements_CMFCRibbonCategory__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonCategory* pThis,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements) {
    for (auto* panel : Panels(pThis)) impl__GetVisibleElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(panel, arElements);
}

// Symbol: ?HighlightPanel@CMFCRibbonCategory@@QEAAPEAVCMFCRibbonPanel@@PEAV2@VCPoint@@@Z
extern "C" CMFCRibbonPanel* MS_ABI impl__HighlightPanel_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__PEAV2_VCPoint___Z(
    CMFCRibbonCategory* pThis, CMFCRibbonPanel* pHighlighted, CPoint point) {
    if (!pThis) return nullptr;
    CMFCRibbonPanel* previous = nullptr;
    for (auto* panel : Panels(pThis)) {
        const bool highlighted = OpenMfcPanelHighlighted(panel);
        if (highlighted) previous = panel;
        if (!highlighted && panel != pHighlighted) continue;
        if (rs::IsOwnObject(panel)) {
            impl__Highlight_CMFCRibbonPanel__MEAAXHVCPoint___Z(panel, panel == pHighlighted, Pack(point));
        } else {
            using Highlight = void (*)(void*, BOOL, CPoint);
            rs::VSlot<Highlight>(panel, 0x238)(panel, panel == pHighlighted, point);
        }
    }
    if (auto* parent = ParentWindow(pThis))
        if (auto window = parent->GetSafeHwnd()) ::UpdateWindow(window);
    return previous;
}

// Symbol: ?HitTest@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@VCPoint@@H@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__VCPoint__H_Z(
    const CMFCRibbonCategory* pThis, CPoint point, int bCheckPanelCaption) {
    if (auto* scroll = impl__HitTestScrollButtons_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__VCPoint___Z(pThis, point)) return scroll;
    auto* panel = impl__GetPanelFromPoint_CMFCRibbonCategory__QEBAPEAVCMFCRibbonPanel__VCPoint___Z(pThis, point);
    return panel ? impl__HitTest_CMFCRibbonPanel__UEAAPEAVCMFCRibbonBaseElement__VCPoint__H_Z(panel, Pack(point), bCheckPanelCaption) : nullptr;
}

// Symbol: ?HitTestEx@CMFCRibbonCategory@@QEBAHVCPoint@@@Z
extern "C" int MS_ABI impl__HitTestEx_CMFCRibbonCategory__QEBAHVCPoint___Z(
    const CMFCRibbonCategory* pThis, CPoint point) {
    auto* panel = impl__GetPanelFromPoint_CMFCRibbonCategory__QEBAPEAVCMFCRibbonPanel__VCPoint___Z(pThis, point);
    return panel ? impl__HitTestEx_CMFCRibbonPanel__UEBAHVCPoint___Z(panel, Pack(point)) : -1;
}

// Symbol: ?HitTestScrollButtons@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTestScrollButtons_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    const CMFCRibbonCategory* pThis, CPoint point) {
    if (!pThis) return nullptr;
    auto& layout = Layout(pThis);
    for (auto* button : {&layout.left, &layout.right}) {
        auto bounds = rs::Rect(button);
        if (::PtInRect(&bounds, {point.x, point.y})) return button;
    }
    return nullptr;
}

// Symbol: ?IsWindows7Look@CMFCRibbonCategory@@QEBAHXZ
extern "C" int MS_ABI impl__IsWindows7Look_CMFCRibbonCategory__QEBAHXZ(
    const CMFCRibbonCategory* pThis) {
    auto* bar = pThis ? pThis->GetParentRibbonBar() : nullptr;
    return bar && bar->m_bWindows7Look;
}

// Symbol: ?NormalizeFloatingRect@CMFCRibbonCategory@@AEAAXPEAVCMFCRibbonBar@@AEAVCRect@@@Z
extern "C" void MS_ABI impl__NormalizeFloatingRect_CMFCRibbonCategory__AEAAXPEAVCMFCRibbonBar__AEAVCRect___Z(
    CMFCRibbonCategory* pThis, CMFCRibbonBar* pBar, CRect& rect) {
    if (!pThis || !pBar) return;
    MONITORINFO info{sizeof(MONITORINFO)};
    HMONITOR monitor = ::MonitorFromPoint({rect.left, rect.top}, MONITOR_DEFAULTTONEAREST);
    if (!::GetMonitorInfoW(monitor, &info) &&
        !::SystemParametersInfoW(SPI_GETWORKAREA, 0, &info.rcWork, 0)) return;
    rect.left = std::max<LONG>(rect.left, info.rcWork.left);
    rect.bottom = std::min<LONG>(rect.bottom, info.rcWork.bottom);
}

// Symbol: ?NotifyControlCommand@CMFCRibbonCategory@@UEAAHHH_K_J@Z
extern "C" int MS_ABI impl__NotifyControlCommand_CMFCRibbonCategory__UEAAHHH_K_J_Z(
    CMFCRibbonCategory* pThis, int bAccelerator, int notifyCode,
    unsigned long long wParam, long long lParam) {
    for (auto* panel : Panels(pThis))
        if (impl__NotifyControlCommand_CMFCRibbonPanel__MEAAHHH_K_J_Z(panel, bAccelerator, notifyCode, wParam, lParam)) return TRUE;
    return FALSE;
}

// Symbol: ?OnCancelMode@CMFCRibbonCategory@@UEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCRibbonCategory__UEAAXXZ(
    CMFCRibbonCategory* pThis) {
    if (!pThis) return;
    auto& layout = Layout(pThis);
    layout.pressed = nullptr;
    for (auto* panel : Panels(pThis)) impl__CancelMode_CMFCRibbonPanel__IEAAXXZ(panel);
    if (layout.popup) {
        if (auto* tab = RibbonCategoryStates()[pThis].tab.get()) rs::CallClosePopupMenu(tab);
        layout.popup.reset();
    }
    RedrawCategory(pThis);
}

// Symbol: ?OnDraw@CMFCRibbonCategory@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonCategory__UEAAXPEAVCDC___Z(
    CMFCRibbonCategory* pThis, CDC* pDC) {
    if (!pThis || !pDC || !pDC->GetSafeHdc()) return;
    auto& state = Layout(pThis);
    const auto rect = state.rect;
    if (rect.IsRectEmpty()) return;
    HDC dc = pDC->GetSafeHdc();
    const int saved = ::SaveDC(dc);
    ::IntersectClipRect(dc, rect.left, rect.top, rect.right, rect.bottom);
    ::FillRect(dc, rect, ::GetSysColorBrush(COLOR_BTNFACE));
    for (auto* panel : Panels(pThis)) {
        const auto bounds = OpenMfcPanelRect(panel);
        if (::RectVisible(dc, &bounds)) impl__DoPaint_CMFCRibbonPanel__MEAAXPEAVCDC___Z(panel, pDC);
    }
    for (auto* button : {&state.left, &state.right})
        impl__OnDraw_CRibbonCategoryScroll__EEAAXPEAVCDC___Z(button, pDC);
    if (saved) ::RestoreDC(dc, saved);
}

// Symbol: ?OnDrawImage@CMFCRibbonCategory@@UEAAHPEAVCDC@@VCRect@@PEAVCMFCRibbonBaseElement@@HHH@Z
extern "C" int MS_ABI impl__OnDrawImage_CMFCRibbonCategory__UEAAHPEAVCDC__VCRect__PEAVCMFCRibbonBaseElement__HHH_Z(
    CMFCRibbonCategory* category, CDC* dc, CRect bounds,
    CMFCRibbonBaseElement* element, BOOL large, int index, BOOL center)
{
    return category && category->CMFCRibbonCategory::OnDrawImage(dc, bounds, element, large, index, center);
}

// Symbol: ?OnKey@CMFCRibbonCategory@@UEAAHI@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonCategory__UEAAHI_Z(
    CMFCRibbonCategory* pThis, unsigned int nChar) {
    if (!pThis) return FALSE;
    auto* current = impl__GetFocused_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(pThis);
    if (nChar == VK_RETURN || nChar == VK_SPACE) {
        if (!current) return FALSE;
        if (rs::IsKindOf(current, "CMFCRibbonDefaultPanelButton"))
            return impl__OnKey_CMFCRibbonDefaultPanelButton__UEAAHH_Z(current, FALSE);
        if (rs::KindOf(current) == rs::OwnKind::Button)
            return impl__OnKey_CMFCRibbonButton__MEAAHH_Z(static_cast<CMFCRibbonButton*>(current), FALSE);
        return impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(current, TRUE);
    }
    const bool backwards = nChar == VK_LEFT || nChar == VK_UP ||
                           (nChar == VK_TAB && (::GetKeyState(VK_SHIFT) < 0));
    if (!backwards && nChar != VK_TAB && nChar != VK_RIGHT && nChar != VK_DOWN) return FALSE;
    RibbonElementArray visible;
    impl__GetVisibleElements_CMFCRibbonCategory__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(pThis, visible);
    std::vector<CMFCRibbonBaseElement*> stops;
    for (INT_PTR i = 0; i < visible.GetSize(); ++i)
        if (auto* item = rs::CallTabStop(visible[i], true)) stops.push_back(item);
    if (stops.empty()) return FALSE;
    const auto it = std::find(stops.begin(), stops.end(), current);
    const auto count = stops.size();
    size_t index = it == stops.end() ? (backwards ? count - 1 : 0)
                   : (static_cast<size_t>(it - stops.begin()) + (backwards ? count - 1 : 1)) % count;
    auto* next = stops[index];
    auto* selected = impl__FindPanelWithElem_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__PEBVCMFCRibbonBaseElement___Z(pThis, next);
    for (auto* panel : Panels(pThis)) impl__SetFocused_CMFCRibbonPanel__QEAAXPEAVCMFCRibbonBaseElement___Z(panel, panel == selected ? next : nullptr);
    if (rs::KindOf(next) == rs::OwnKind::Button)
        impl__EnsureVisible_CMFCRibbonCategory__IEAAXPEAVCMFCRibbonButton___Z(pThis, static_cast<CMFCRibbonButton*>(next));
    return TRUE;
}

// Symbol: ?OnLButtonDown@CMFCRibbonCategory@@UEAAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__OnLButtonDown_CMFCRibbonCategory__UEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    CMFCRibbonCategory* pThis, CPoint point) {
    if (!pThis) return nullptr;
    auto& layout = Layout(pThis);
    if (auto* scroll = impl__HitTestScrollButtons_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__VCPoint___Z(pThis, point)) {
        impl__OnAutoRepeat_CRibbonCategoryScroll__EEAAHXZ(static_cast<CMFCRibbonCategoryScroll*>(scroll));
        return scroll;
    }
    auto* panel = impl__GetPanelFromPoint_CMFCRibbonCategory__QEBAPEAVCMFCRibbonPanel__VCPoint___Z(pThis, point);
    layout.pressed = panel;
    impl__HighlightPanel_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__PEAV2_VCPoint___Z(pThis, panel, point);
    return panel ? impl__MouseButtonDown_CMFCRibbonPanel__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(panel, Pack(point)) : nullptr;
}

// Symbol: ?OnLButtonUp@CMFCRibbonCategory@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonCategory__UEAAXVCPoint___Z(
    CMFCRibbonCategory* pThis, CPoint point) {
    if (!pThis) return;
    auto& layout = Layout(pThis);
    auto* panel = layout.pressed;
    layout.pressed = nullptr;
    if (panel && impl__GetPanelIndex_CMFCRibbonCategory__QEBAHPEBVCMFCRibbonPanel___Z(pThis, panel) >= 0) impl__MouseButtonUp_CMFCRibbonPanel__MEAAXVCPoint___Z(panel, Pack(point));
}

// Symbol: ?OnMouseMove@CMFCRibbonCategory@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonCategory__UEAAXVCPoint___Z(
    CMFCRibbonCategory* pThis, CPoint point) {
    if (!pThis) return;
    auto& layout = Layout(pThis);
    auto* scroll = impl__HitTestScrollButtons_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__VCPoint___Z(pThis, point);
    for (auto* button : {&layout.left, &layout.right})
        impl__OnMouseMove_CRibbonCategoryScroll__EEAAXVCPoint___Z(button, point);
    impl__HighlightPanel_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__PEAV2_VCPoint___Z(pThis, scroll ? nullptr : impl__GetPanelFromPoint_CMFCRibbonCategory__QEBAPEAVCMFCRibbonPanel__VCPoint___Z(pThis, point), point);
}

// Symbol: ?OnRTLChanged@CMFCRibbonCategory@@UEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonCategory__UEAAXH_Z(
    CMFCRibbonCategory* pThis, int bIsRTL) {
    if (!pThis) return;
    Layout(pThis).rtl = bIsRTL != FALSE;
    for (auto* panel : Panels(pThis)) impl__OnRTLChanged_CMFCRibbonPanel__MEAAXH_Z(panel, bIsRTL);
    for (const auto& hidden : Layout(pThis).hidden) rs::CallOnRTLChanged(hidden.get(), bIsRTL);
    impl__ReposPanels_CMFCRibbonCategory__UEAAXPEAVCDC___Z(pThis, nullptr);
    RedrawCategory(pThis);
}

// Symbol: ?OnScrollHorz@CMFCRibbonCategory@@UEAAHHH@Z
extern "C" int MS_ABI impl__OnScrollHorz_CMFCRibbonCategory__UEAAHHH_Z(
    CMFCRibbonCategory* pThis, int bScrollLeft, int nScrollOffset) {
    if (!pThis) return FALSE;
    auto& layout = Layout(pThis);
    const int limit = std::max(0, layout.Width() - layout.rect.Width());
    const int step = nScrollOffset ? nScrollOffset : 50;
    const int adjusted = static_cast<int>(std::clamp<long long>(
        static_cast<long long>(layout.offset) + (bScrollLeft ? -static_cast<long long>(step) : step), 0, limit));
    if (adjusted == layout.offset) return FALSE;
    layout.offset = adjusted;
    impl__ReposPanels_CMFCRibbonCategory__UEAAXPEAVCDC___Z(pThis, nullptr);
    RedrawCategory(pThis);
    return TRUE;
}

// Symbol: ?OnSetAccData@CMFCRibbonCategory@@UEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CMFCRibbonCategory__UEAAHJ_Z(
    CMFCRibbonCategory* pThis, long lVal) {
    if (!pThis || lVal < 0) return FALSE;
    auto& data = Layout(pThis).accessibility;
    auto* parent = ParentWindow(pThis);
    if (!lVal) return impl__SetACCData_CMFCRibbonCategory__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(pThis, parent, data);
    auto* panel = pThis->GetPanel(lVal - 1);
    return panel && impl__SetACCData_CMFCRibbonPanel__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(panel, parent, data);
}

// Symbol: ?OnUpdateCmdUI@CMFCRibbonCategory@@UEAAXPEAVCMFCRibbonCmdUI@@PEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonCategory__UEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
    CMFCRibbonCategory* pThis, void* pCmdUI, CFrameWnd* pTarget,
    int bDisableIfNoHndler) {
    auto* ui = static_cast<CMFCRibbonCmdUI*>(pCmdUI);
    for (auto* panel : Panels(pThis)) impl__OnUpdateCmdUI_CMFCRibbonPanel__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(panel, ui, pTarget, bDisableIfNoHndler);
}

// Symbol: ?RecalcLayout@CMFCRibbonCategory@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__RecalcLayout_CMFCRibbonCategory__UEAAXPEAVCDC___Z(
    CMFCRibbonCategory* pThis, CDC* pDC) {
    if (!pThis) return;
    auto& layout = Layout(pThis);
    if (layout.rect.IsRectEmpty()) {
        auto* bar = pThis->GetParentRibbonBar();
        RECT area{};
        if (bar && bar->GetSafeHwnd() && ::GetClientRect(bar->GetSafeHwnd(), &area)) {
            area.top = std::max<LONG>(area.top, bar->m_rectCaption.bottom) + bar->m_nTabsHeight;
            layout.rect = CRect(area);
        }
    }
    impl__RecalcPanelWidths_CMFCRibbonCategory__IEAAXPEAVCDC___Z(pThis, pDC);
    auto order = layout.order;
    if (order.empty())
        for (int i = pThis->GetPanelCount(); i > 0; --i) order.push_back(i - 1);
    for (int index : order) {
        if (impl__SetPanelsLayout_CMFCRibbonCategory__IEAAHH_Z(pThis, layout.rect.Width())) break;
        if (index >= 0 && static_cast<size_t>(index) < layout.widths.size())
            layout.widths[index] = layout.minimum[index];
    }
    layout.offset = std::min(layout.offset, std::max(0, layout.Width() - layout.rect.Width()));
    impl__ReposPanels_CMFCRibbonCategory__UEAAXPEAVCDC___Z(pThis, pDC);
}

// Symbol: ?RecalcPanelWidths@CMFCRibbonCategory@@IEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__RecalcPanelWidths_CMFCRibbonCategory__IEAAXPEAVCDC___Z(
    CMFCRibbonCategory* pThis, CDC* pDC) {
    if (!pThis) return;
    auto& layout = Layout(pThis);
    layout.widths.clear();
    layout.minimum.clear();
    const int height = layout.rect.IsRectEmpty() ? impl__GetMaxHeight_CMFCRibbonCategory__QEAAHPEAVCDC___Z(pThis, pDC) : layout.rect.Height() - 4;
    for (auto* panel : Panels(pThis)) {
        impl__RecalcWidths_CMFCRibbonPanel__UEAAXPEAVCDC__H_Z(panel, pDC, height);
        const int preferred = OpenMfcPanelPreferredWidth(panel);
        layout.widths.push_back(preferred);
        layout.minimum.push_back(std::min(preferred, impl__GetMinWidth_CMFCRibbonPanel__IEAAHPEAVCDC___Z(panel, pDC)));
    }
}

// CMFCRibbonCategory::RemovePanel(int, BOOL) — transcribed in full from
// retail RVA 0xee510:
//   if (nIndex < 0 || nIndex >= m_arPanels.GetSize()) return FALSE;
//   CMFCRibbonPanel* pPanel = m_arPanels[nIndex];
//   m_arPanels.RemoveAt(nIndex);                 (memmove + size--)
//   if (bDelete && pPanel != NULL) delete pPanel; (vtable slot 1, flag 1)
//   return TRUE;
// The panel list lives in the ribbon state side table here, so the same
// sequence runs against it.  Deviation forced by the port: the side table
// also tracks which panels the category owns, and the entry is dropped from
// that set either way — after RemovePanel the category no longer references
// the panel, so leaving it owned would make ~CMFCRibbonCategory free a panel
// this call either already destroyed or handed back to the caller.
// The destroy path mirrors ~CMFCRibbonCategory above: run the panel's
// exported destructor thunk, then release the storage.
// Symbol: ?RemovePanel@CMFCRibbonCategory@@QEAAHHH@Z
extern "C" int MS_ABI impl__RemovePanel_CMFCRibbonCategory__QEAAHHH_Z(
    CMFCRibbonCategory* pThis, int nIndex, int bDelete)
{
    if (!pThis || nIndex < 0) return 0;

    CMFCRibbonPanel* pPanel = nullptr;
    {
        std::lock_guard<std::mutex> lock(RibbonMutex());
        auto it = RibbonCategoryStates().find(pThis);
        if (it == RibbonCategoryStates().end()) return 0;

        auto& panels = it->second.panels;
        if (nIndex >= static_cast<int>(panels.size())) return 0;

        pPanel = panels[static_cast<size_t>(nIndex)];
        panels.erase(panels.begin() + nIndex);
        it->second.ownedPanels.erase(pPanel);
    }

    if (bDelete && pPanel) {
        impl___1CMFCRibbonPanel__UEAA_XZ(pPanel);
        ::operator delete(pPanel);
    }
    return 1;
}

// Symbol: ?ReposPanels@CMFCRibbonCategory@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__ReposPanels_CMFCRibbonCategory__UEAAXPEAVCDC___Z(
    CMFCRibbonCategory* pThis, CDC* pDC) {
    if (!pThis) return;
    auto& layout = Layout(pThis);
    if (layout.widths.size() != Panels(pThis).size()) impl__RecalcPanelWidths_CMFCRibbonCategory__IEAAXPEAVCDC___Z(pThis, pDC);
    const auto area = layout.rect;
    int x = layout.rtl ? area.right - 2 + layout.offset : area.left + 2 - layout.offset;
    size_t index = 0;
    for (auto* panel : Panels(pThis)) {
        const int width = layout.widths[index++];
        const int left = layout.rtl ? x - width : x;
        CRect bounds(left, area.top + 2, left + width, area.bottom - 2);
        if (area.IsRectEmpty()) bounds.SetRectEmpty();
        impl__Reposition_CMFCRibbonPanel__MEAAXPEAVCDC__AEBVCRect___Z(panel, pDC, bounds);
        x += (layout.rtl ? -1 : 1) * (width + 2);
    }
    impl__UpdateScrollButtons_CMFCRibbonCategory__IEAAXXZ(pThis);
}

// Symbol: ?ResetPanelsLayout@CMFCRibbonCategory@@IEAAXXZ
extern "C" void MS_ABI impl__ResetPanelsLayout_CMFCRibbonCategory__IEAAXXZ(
    CMFCRibbonCategory* pThis) {
    if (!pThis) return;
    auto& layout = Layout(pThis);
    layout.offset = 0;
    layout.widths.clear();
    for (auto* panel : Panels(pThis)) layout.widths.push_back(OpenMfcPanelPreferredWidth(panel));
    impl__UpdateScrollButtons_CMFCRibbonCategory__IEAAXXZ(pThis);
}

// Symbol: ?SetACCData@CMFCRibbonCategory@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonCategory__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonCategory* pThis, CWnd* pParent, CAccessibilityData& data) {
    if (!pThis) return FALSE;
    data.m_strAccName = pThis->GetName();
    data.m_nAccRole = 0x16; // ROLE_SYSTEM_TOOLBAR
    data.m_strAccValue = L"Group";
    data.m_rectAccLocation = Layout(pThis).rect;
    if (pParent && pParent->GetSafeHwnd())
        ::MapWindowPoints(pParent->GetSafeHwnd(), nullptr, reinterpret_cast<POINT*>(&data.m_rectAccLocation), 2);
    data.m_bAccState = 0;
    return TRUE;
}

// Symbol: ?SetActive@CMFCRibbonCategory@@IEAAXH@Z
extern "C" void MS_ABI impl__SetActive_CMFCRibbonCategory__IEAAXH_Z(
    CMFCRibbonCategory* pThis, int bIsActive) {
    if (!pThis) return;
    auto& layout = Layout(pThis);
    if (layout.active == (bIsActive != FALSE)) return;
    layout.active = bIsActive != FALSE;
    auto* bar = pThis->GetParentRibbonBar();
    if (bar && (bar->m_dwHideFlags & 1)) return;
    for (auto* panel : Panels(pThis)) impl__OnShow_CMFCRibbonPanel__MEAAXH_Z(panel, bIsActive);
    RibbonCategoryStates()[pThis].activationTime = bIsActive ? ::GetTickCount() : DWORD(-1);
    RedrawCategory(pThis);
}

// Symbol: ?SetCollapseOrder@CMFCRibbonCategory@@QEAAXAEBV?$CArray@HH@@@Z
extern "C" void MS_ABI impl__SetCollapseOrder_CMFCRibbonCategory__QEAAXAEBV__CArray_HH___Z(
    CMFCRibbonCategory* pThis, const CArray<int, int>& arCollapseOrder) {
    if (!pThis) return;
    auto& order = Layout(pThis).order;
    order.clear();
    for (INT_PTR index = 0; index < arCollapseOrder.GetSize(); ++index)
        order.push_back(arCollapseOrder[index]);
}

// Symbol: ?SetKeys@CMFCRibbonCategory@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetKeys_CMFCRibbonCategory__QEAAXPEB_W_Z(
    CMFCRibbonCategory* pThis, const wchar_t* lpszKeys) {
    if (!pThis) return;
    if (auto* tab = RibbonCategoryStates()[pThis].tab.get())
        rs::State(tab).keys = lpszKeys ? lpszKeys : L"";
}

// CMFCRibbonCategory::SetName(LPCTSTR) — the retail image on this host is
// the ANSI mfc140.dll, so what was disassembled is this export's char twin,
// ?SetName@CMFCRibbonCategory@@QEAAXPEBD@Z at RVA 0xf01c0 (the Unicode export
// carries no RVA here):
//   m_strName = lpszName ? lpszName : _T("");     (+0xd0)
//   CString strKeys;
//   for (int i = 0; i < m_strName.GetLength(); i++)
//       if (m_strName[i] == _T('&')) {
//           m_strName.Delete(i, 1);
//           if (i < m_strName.GetLength()) strKeys += m_strName[i];
//       }
//   m_Tab.SetKeys(strKeys);   // virtual at vtable+0x180 of the tab at +0xd8
// The name half is transcribed exactly, including the in-place '&' stripping.
// Deviation: the embedded tab element at +0xd8 has no clean-room member, so
// the collected key tips are computed and then dropped (SetKeys above is a
// no-op for the same reason).
// Symbol: ?SetName@CMFCRibbonCategory@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetName_CMFCRibbonCategory__QEAAXPEB_W_Z(
    CMFCRibbonCategory* pThis, const wchar_t* lpszName)
{
    if (!pThis) return;

    CString strName(lpszName ? lpszName : L"");
    CString strKeys;

    for (int i = 0; i < strName.GetLength(); i++) {
        if (strName.GetAt(i) == L'&') {
            strName.Delete(i, 1);
            if (i < strName.GetLength()) {
                const wchar_t szKey[2] = { strName.GetAt(i), L'\0' };
                strKeys += szKey;
            }
        }
    }

    if (auto* tab = g_ribbonCategoryStates[pThis].tab.get()) {
        tab->SetText(strName.GetString());
        openmfc::ribbon_side::State(tab).keys = strKeys;
    }
    RibbonCategoryNameAccess::Set(pThis, strName);
}

// Symbol: ?SetPanelsLayout@CMFCRibbonCategory@@IEAAHH@Z
extern "C" int MS_ABI impl__SetPanelsLayout_CMFCRibbonCategory__IEAAHH_Z(
    CMFCRibbonCategory* pThis, int nWidth) {
    if (!pThis) return FALSE;
    if (Layout(pThis).widths.size() != Panels(pThis).size()) impl__RecalcPanelWidths_CMFCRibbonCategory__IEAAXPEAVCDC___Z(pThis, nullptr);
    return Layout(pThis).Width() <= nWidth;
}

// Symbol: ?ShowElements@CMFCRibbonCategory@@IEAAXH@Z
extern "C" void MS_ABI impl__ShowElements_CMFCRibbonCategory__IEAAXH_Z(
    CMFCRibbonCategory* pThis, int bShow) {
    if (!pThis) return;
    if (auto* bar = pThis->GetParentRibbonBar()) {
        bar->m_dwHideFlags = bShow ? 0 : 1;
        openmfc::ribbon_state::RibbonBarStates()[bar].minimized = !bShow;
    }
    for (auto* panel : Panels(pThis)) impl__OnShow_CMFCRibbonPanel__MEAAXH_Z(panel, bShow);
    RedrawCategory(pThis);
}

// Symbol: ?ShowFloating@CMFCRibbonCategory@@IEAAXVCRect@@@Z
extern "C" void MS_ABI impl__ShowFloating_CMFCRibbonCategory__IEAAXVCRect___Z(
    CMFCRibbonCategory* pThis, CRect rect) {
    auto* bar = pThis ? pThis->GetParentRibbonBar() : nullptr;
    if (!bar || !(bar->m_dwHideFlags & 1)) return;
    impl__NormalizeFloatingRect_CMFCRibbonCategory__AEAAXPEAVCMFCRibbonBar__AEAVCRect___Z(pThis, bar, rect);
    if (rect.IsRectEmpty()) return;
    auto& layout = Layout(pThis);
    auto* popup = OpenMfcShowCategoryPopup(pThis, bar, rect);
    if (!popup) return;
    layout.popup.reset(popup);
    if (auto* tab = RibbonCategoryStates()[pThis].tab.get()) {
        rs::State(tab).bIsDroppedDown = TRUE;
        rs::State(tab).pPopupMenu = popup;
    }
}

// Symbol: ?UpdateScrollButtons@CMFCRibbonCategory@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateScrollButtons_CMFCRibbonCategory__IEAAXXZ(
    CMFCRibbonCategory* pThis) {
    if (!pThis) return;
    auto& layout = Layout(pThis);
    const auto area = layout.rect;
    const bool before = layout.offset > 0;
    const bool after = layout.offset + area.Width() < layout.Width();
    const int width = std::min(16, area.Width() / 2);
    const RECT left{area.left, area.top, area.left + width, area.bottom};
    const RECT right{area.right - width, area.top, area.right, area.bottom};
    layout.left.SetBounds((layout.rtl ? after : before) ? left : RECT{});
    layout.right.SetBounds((layout.rtl ? before : after) ? right : RECT{});
}

extern "C" long MS_ABI impl__accHitTest_CMFCRibbonPanel__MEAAJJJPEAUtagVARIANT___Z(
    CMFCRibbonPanel*, long, long, VARIANT*);
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonPanel__MEAAJJUtagVARIANT__PEAU2__Z(
    CMFCRibbonPanel*, long, const VARIANT*, VARIANT*);
extern "C" long MS_ABI impl__accDoDefaultAction_CMFCRibbonPanel__MEAAJUtagVARIANT___Z(
    CMFCRibbonPanel*, const VARIANT*);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement*, CWnd*, CAccessibilityData&);

namespace {
class CategoryAccessible final : public RibbonAccessible {
    CMFCRibbonCategory* category;
    CMFCRibbonPanel* panel;
    HWND hwnd;

    bool Connected() const {
        auto it = RibbonCategoryStates().find(category);
        if (it == RibbonCategoryStates().end()) return false;
        const auto& panels = it->second.panels;
        if (panel && std::find(panels.begin(), panels.end(), panel) == panels.end()) return false;
        auto* window = ParentWindow(category);
        return window && window->GetSafeHwnd() == hwnd && ::IsWindow(hwnd);
    }

    HRESULT Data(VARIANT child, CAccessibilityData& data) const override {
        if (!Connected()) return RPC_E_DISCONNECTED;
        if (child.vt != VT_I4 || child.lVal < 0) return E_INVALIDARG;
        auto* owner = ParentWindow(category);
        if (!child.lVal && !panel)
            return impl__SetACCData_CMFCRibbonCategory__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
                category, owner, data) ? S_OK : S_FALSE;
        if (!panel || !child.lVal) {
            auto* target = panel ? panel : category->GetPanel(child.lVal - 1);
            if (!target) return E_INVALIDARG;
            return impl__SetACCData_CMFCRibbonPanel__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
                target, owner, data) ? S_OK : S_FALSE;
        }
        RibbonElementArray items;
        impl__GetVisibleElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(panel, items);
        if (child.lVal > items.GetSize()) return E_INVALIDARG;
        return impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
            items[child.lVal - 1], owner, data) ? S_OK : S_FALSE;
    }

    HRESULT Current(VARIANT* result, bool focus) const override {
        if (!result) return E_POINTER;
        result->vt = VT_EMPTY;
        if (!Connected()) return RPC_E_DISCONNECTED;
        if (!panel) {
            auto* item = focus ? impl__GetFocused_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(category)
                               : impl__GetHighlighted_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(category);
            if (!item) return S_FALSE;
            auto* group = impl__FindPanelWithElem_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__PEBVCMFCRibbonBaseElement___Z(category, item);
            if (!group) return S_FALSE;
            result->lVal = impl__GetPanelIndex_CMFCRibbonCategory__QEBAHPEBVCMFCRibbonPanel___Z(category, group) + 1;
            result->vt = VT_I4;
            return S_OK;
        }
        RibbonElementArray items;
        impl__GetVisibleElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(panel, items);
        for (INT_PTR index = 0; index < items.GetSize(); ++index) {
            const auto& state = rs::State(items[index]);
            if (focus ? state.bIsFocused : state.bIsChecked) {
                result->vt = VT_I4;
                result->lVal = static_cast<long>(index) + 1;
                return S_OK;
            }
        }
        return S_FALSE;
    }

public:
    CategoryAccessible(CMFCRibbonCategory* owner, CMFCRibbonPanel* group) : category(owner), panel(group) {
        auto* window = ParentWindow(category);
        hwnd = window ? window->GetSafeHwnd() : nullptr;
    }

    HRESULT STDMETHODCALLTYPE get_accParent(IDispatch** result) override {
        if (!result) return E_POINTER;
        *result = nullptr;
        if (!Connected()) return RPC_E_DISCONNECTED;
        if (!panel) return impl__get_accParent_CMFCRibbonCategory__UEAAJPEAPEAUIDispatch___Z(category, result);
        *result = OpenMfcCategoryAccessible(category);
        return *result ? S_OK : E_OUTOFMEMORY;
    }

    HRESULT STDMETHODCALLTYPE get_accChildCount(long* count) override {
        if (!count) return E_POINTER;
        if (!Connected()) return RPC_E_DISCONNECTED;
        if (!panel) {
            *count = category->GetPanelCount();
            return S_OK;
        }
        RibbonElementArray items;
        impl__GetVisibleElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(panel, items);
        *count = static_cast<long>(items.GetSize());
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE get_accChild(VARIANT child, IDispatch** result) override {
        if (!result) return E_POINTER;
        *result = nullptr;
        if (!Connected()) return RPC_E_DISCONNECTED;
        // Panel commands are MSAA simple children addressed by a one-based ID.
        if (panel) return S_FALSE;
        return impl__get_accChild_CMFCRibbonCategory__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z(category, child, result);
    }

    HRESULT STDMETHODCALLTYPE accSelect(long flags, VARIANT child) override {
        if (!Connected()) return RPC_E_DISCONNECTED;
        if (child.vt != VT_I4 || child.lVal < 0) return E_INVALIDARG;
        if (!flags || (flags & ~(SELFLAG_TAKEFOCUS | SELFLAG_TAKESELECTION))) return E_INVALIDARG;
        if (flags & SELFLAG_TAKEFOCUS) ::SetFocus(hwnd);
        if (!child.lVal) return S_OK;
        if (!panel) return category->GetPanel(child.lVal - 1) ? S_OK : E_INVALIDARG;
        RibbonElementArray items;
        impl__GetVisibleElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(panel, items);
        if (child.lVal > items.GetSize()) return E_INVALIDARG;
        impl__SetFocused_CMFCRibbonPanel__QEAAXPEAVCMFCRibbonBaseElement___Z(panel, items[child.lVal - 1]);
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE accNavigate(long direction, VARIANT start, VARIANT* out) override {
        if (!Connected()) return RPC_E_DISCONNECTED;
        return panel ? impl__accNavigate_CMFCRibbonPanel__MEAAJJUtagVARIANT__PEAU2__Z(panel, direction, &start, out)
                     : impl__accNavigate_CMFCRibbonCategory__UEAAJJUtagVARIANT__PEAU2__Z(category, direction, start, out);
    }

    HRESULT STDMETHODCALLTYPE accHitTest(long x, long y, VARIANT* out) override {
        if (!Connected()) return RPC_E_DISCONNECTED;
        return panel ? impl__accHitTest_CMFCRibbonPanel__MEAAJJJPEAUtagVARIANT___Z(panel, x, y, out)
                     : impl__accHitTest_CMFCRibbonCategory__UEAAJJJPEAUtagVARIANT___Z(category, x, y, out);
    }

    HRESULT STDMETHODCALLTYPE accDoDefaultAction(VARIANT child) override {
        if (!Connected()) return RPC_E_DISCONNECTED;
        return panel ? impl__accDoDefaultAction_CMFCRibbonPanel__MEAAJUtagVARIANT___Z(panel, &child) : S_FALSE;
    }
};
}

IDispatch* OpenMfcCategoryAccessible(CMFCRibbonCategory* category, CMFCRibbonPanel* panel) {
    return new (std::nothrow) CategoryAccessible(category, panel);
}

namespace openmfc::ribbon_info {
void GetHidden(const CMFCRibbonCategory& category, std::vector<CMFCRibbonBaseElement*>& items) {
    const auto it = CategoryLayouts().find(&category);
    if (it != CategoryLayouts().end())
        for (auto& command : it->second.hidden) items.push_back(command.get());
}

// Images may have been loaded by name or from a module supplied to the
// loader. Preserve those strips independently of the resource's lifetime.
void SetCategoryImages(CMFCRibbonCategory& category, const RI_XImage& smallImages, const RI_XImage& largeImages) {
    for (int i = 0; i < 2; ++i) {
        const auto& model = i ? largeImages : smallImages;
        const auto& strip = Images(model);
        const auto size = strip.GetImageSize();
        if (!strip.GetImageWell() || strip.GetCount() <= 0 || size.cx <= 0 || size.cy <= 0) continue;
        HIMAGELIST list = ::ImageList_Create(size.cx, size.cy, ILC_COLOR32 | ILC_MASK, strip.GetCount(), 1);
        if (!list) continue;
        if (::ImageList_AddMasked(list, strip.GetImageWell(), RGB(255, 0, 255)) < 0) {
            ::ImageList_Destroy(list);
            continue;
        }
        auto& current = CategoryImageAccess::List(category, i);
        if (current) ::ImageList_Destroy(current);
        current = list;
        CategoryImageAccess::SetSize(category, i, size);
        Layout(&category).imageID[i] = model.m_ID.m_Value;
    }
}

HIMAGELIST ImageList(const CMFCRibbonCategory& category, BOOL large) {
    return CategoryImageAccess::List(const_cast<CMFCRibbonCategory&>(category), large);
}

UINT ImageResource(const CMFCRibbonCategory& category, BOOL large) {
    const auto it = CategoryLayouts().find(&category);
    return it != CategoryLayouts().end() ? it->second.imageID[large != FALSE] : 0;
}
} // namespace openmfc::ribbon_info

extern "C" void MS_ABI impl__PopTooltip_CMFCRibbonBar__QEAAXXZ(CMFCRibbonBar*);
extern "C" void MS_ABI impl__PopTooltip_CMFCRibbonPanelMenuBar__QEAAXXZ(void*);

void OpenMfcRibbonScrollChanged(CMFCRibbonCategory* category, const RECT& rect) {
    if (!category || RibbonCategoryStates().find(category) == RibbonCategoryStates().end()) return;
    if (auto* menu = Layout(category).menu)
        impl__PopTooltip_CMFCRibbonPanelMenuBar__QEAAXXZ(menu);
    else if (auto* bar = category->GetParentRibbonBar())
        impl__PopTooltip_CMFCRibbonBar__QEAAXXZ(bar);
    if (auto* window = ParentWindow(category)) {
        const auto hwnd = window->GetSafeHwnd();
        if (hwnd) ::InvalidateRect(hwnd, &rect, FALSE);
    }
}
