#pragma once
#include "detail/ClassTables.h"

#include "detail/RibbonCategoryLayout.h"

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonCaptionButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonContextCaption__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__ActivateContextCategory_CMFCRibbonBar__QEAAHI_Z(CMFCRibbonBar*, UINT);
extern "C" void* MS_ABI impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(CMFCRibbonBar*);

namespace openmfc::ribbon_bar {
struct CaptionButton final : CMFCRibbonCaptionButton {
    CaptionButton() { const detail::tables::InstallOnReturn installTable(this, detail::tables::of::CMFCRibbonCaptionButton); }
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonCaptionButton__SAPEAUCRuntimeClass__XZ();
    }
    void Click();
};

struct ContextCaption final : CMFCRibbonContextCaption {
    ContextCaption(const wchar_t* name = nullptr, UINT context = 0, int categoryColor = 0) {
        const detail::tables::InstallOnReturn installTable(this, detail::tables::of::CMFCRibbonContextCaption);
        color = categoryColor;
        id = context;
        SetText(name ? name : L"");
    }
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonContextCaption__SAPEAUCRuntimeClass__XZ();
    }
    CMFCRibbonCategory* Child(long index) const;
    void Draw(CDC* dc);
};

static_assert(sizeof(CaptionButton) == 0x278);
static_assert(offsetof(CaptionButton, target) == 0x270);
static_assert(sizeof(ContextCaption) == 0x280);
static_assert(offsetof(ContextCaption, id) == 0x274);
using Captions = CArray<ContextCaption*, ContextCaption*>;
using Categories = CArray<CMFCRibbonCategory*, CMFCRibbonCategory*>;
using SavedIndices = CArray<int, int>;
struct CaptionButtons { CaptionButton items[3]; };
static_assert(sizeof(CaptionButtons) == sizeof(CMFCRibbonBar::m_CaptionButtons));
static_assert(sizeof(Captions) == sizeof(CMFCRibbonBar::m_arContextCaptions));

inline CaptionButtons& Buttons(CMFCRibbonBar* bar) {
    return *reinterpret_cast<CaptionButtons*>(bar->m_CaptionButtons);
}
inline Captions& Contexts(CMFCRibbonBar* bar) {
    return *reinterpret_cast<Captions*>(bar->m_arContextCaptions);
}
inline ContextCaption* Caption(const CMFCRibbonBar* bar, UINT id) {
    if (!bar || !id) return nullptr;
    auto& array = Contexts(const_cast<CMFCRibbonBar*>(bar));
    for (INT_PTR i = 0; i < array.GetCount(); ++i)
        if (array[i]->id == id) return array[i];
    return nullptr;
}
inline Categories& CategoryArray(CMFCRibbonBar* bar) {
    return *reinterpret_cast<Categories*>(bar->m_arCategories);
}
inline CMFCRibbonTab* Tab(const CMFCRibbonCategory* category) {
    const auto& states = openmfc::ribbon_state::RibbonCategoryStates();
    auto it = states.find(category);
    return it != states.end() ? it->second.tab.get() : nullptr;
}
inline bool Visible(const CMFCRibbonCategory* category) {
    auto* tab = Tab(category);
    return tab && openmfc::ribbon_side::State(tab).bIsVisible;
}
} // namespace openmfc::ribbon_bar
