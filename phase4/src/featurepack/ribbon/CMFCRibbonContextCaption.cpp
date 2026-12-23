// CMFCRibbonContextCaption — categories sharing the same context ID are
// represented by a single caption, even when some tabs are hidden.
#define OPENMFC_APPCORE_IMPL
#include "detail/MfccoreSupport.h"
#include "detail/RibbonBarElements.h"
#include <oleacc.h>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

namespace rs = openmfc::ribbon_side;
using namespace openmfc::ribbon_bar;

extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement*, CWnd*, CAccessibilityData&);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonTab__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonTab*, CWnd*, CAccessibilityData&);

CMFCRibbonCategory* ContextCaption::Child(long index) const {
    auto* bar = GetTopLevelRibbonBar();
    if (!bar || index <= 0) return nullptr;
    for (int i = 0; i < bar->GetCategoryCount(); ++i) {
        auto* category = bar->GetCategory(i);
        if (Visible(category) && OpenMfcCategoryContext(category).id == id && --index == 0)
            return category;
    }
    return nullptr;
}

void ContextCaption::Draw(CDC* dc) {
    RECT bounds = rs::Rect(this);
    if (!dc || !dc->m_hDC || ::IsRectEmpty(&bounds)) return;
    static constexpr COLORREF colors[] = {
        RGB(225, 228, 230), RGB(246, 202, 166), RGB(245, 219, 135), RGB(180, 218, 183),
        RGB(170, 212, 229), RGB(175, 197, 232), RGB(208, 192, 230), RGB(243, 185, 185)
    };
    const auto brush = ::CreateSolidBrush(colors[color >= 0 && color < 8 ? color : 0]);
    ::FillRect(dc->m_hDC, &bounds, brush);
    ::DeleteObject(brush);
    const int oldMode = ::SetBkMode(dc->m_hDC, TRANSPARENT);
    const auto oldColor = ::SetTextColor(dc->m_hDC, ::GetSysColor(COLOR_BTNTEXT));
    ::DrawTextW(dc->m_hDC, GetText().GetString(), -1, &bounds,
                DT_CENTER | DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    ::SetTextColor(dc->m_hDC, oldColor);
    ::SetBkMode(dc->m_hDC, oldMode);
}

CMFCRibbonContextCaption::CMFCRibbonContextCaption() {  }
CMFCRibbonContextCaption::~CMFCRibbonContextCaption() {}
// Symbol: ??0CMFCRibbonContextCaption@@IEAA@PEB_WIW4AFX_RibbonCategoryColor@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonContextCaption__IEAA_PEB_WIW4AFX_RibbonCategoryColor___Z(
    void* pThis, const wchar_t* pName, unsigned int nContextID, int color) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonContextCaption);
    return pThis ? ::new (pThis) ContextCaption(pName, nContextID, color) : nullptr;
}
// Symbol: ?CreateObject@CMFCRibbonContextCaption@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonContextCaption__SAPEAVCObject__XZ() {
    return new ContextCaption;
}

// Symbol: ?GetContextCaptionIndex@CMFCRibbonContextCaption@@QEAAHPEAV1@@Z
extern "C" int MS_ABI impl__GetContextCaptionIndex_CMFCRibbonContextCaption__QEAAHPEAV1__Z(
    ContextCaption* self, ContextCaption* caption) {
    auto* bar = self ? self->GetTopLevelRibbonBar() : nullptr;
    if (!bar || !bar->GetSafeHwnd()) return -1;
    auto& array = Contexts(bar);
    int visible = 0;
    for (INT_PTR i = 0; i < array.GetCount(); ++i) {
        if (!array[i]->Child(1)) continue;
        if (array[i] == caption) return visible;
        ++visible;
    }
    return -1;
}

// Symbol: ?GetContextCategories@CMFCRibbonContextCaption@@QEAAXAEAV?$CArray@PEAVCMFCRibbonCategory@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetContextCategories_CMFCRibbonContextCaption__QEAAXAEAV__CArray_PEAVCMFCRibbonCategory__PEAV1____Z(
    ContextCaption* self, Categories& categories) {
    auto* bar = self ? self->GetTopLevelRibbonBar() : nullptr;
    if (!bar) return;
    for (int i = 0; i < bar->GetCategoryCount(); ++i) {
        auto* category = bar->GetCategory(i);
        if (Visible(category) && OpenMfcCategoryContext(category).id == self->id) categories.Add(category);
    }
}

// Symbol: ?GetContextCategoryCount@CMFCRibbonContextCaption@@QEAAHXZ
extern "C" int MS_ABI impl__GetContextCategoryCount_CMFCRibbonContextCaption__QEAAHXZ(
    ContextCaption* self) {
    Categories categories;
    impl__GetContextCategories_CMFCRibbonContextCaption__QEAAXAEAV__CArray_PEAVCMFCRibbonCategory__PEAV1____Z(
        self, categories);
    return static_cast<int>(categories.GetCount());
}

// Symbol: ?OnDraw@CMFCRibbonContextCaption@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonContextCaption__MEAAXPEAVCDC___Z(
    ContextCaption* self, CDC* dc) {
    if (self) self->Draw(dc);
}

// Symbol: ?OnLButtonUp@CMFCRibbonContextCaption@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonContextCaption__MEAAXVCPoint___Z(
    ContextCaption* self, CPoint /*point*/) {
    if (self) impl__ActivateContextCategory_CMFCRibbonBar__QEAAHI_Z(self->GetTopLevelRibbonBar(), self->id);
}

// Symbol: ?OnSetAccData@CMFCRibbonContextCaption@@MEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CMFCRibbonContextCaption__MEAAHJ_Z(
    ContextCaption* self, long child) {
    if (!self) return FALSE;
    self->m_AccData = CAccessibilityData();
    auto* tab = Tab(self->Child(child));
    return tab && openmfc::detail::Virtual<45>(impl__SetACCData_CMFCRibbonTab__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z)(
        tab, self->GetTopLevelRibbonBar(), self->m_AccData);
}

// Symbol: ?SetACCData@CMFCRibbonContextCaption@@MEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonContextCaption__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    ContextCaption* self, CWnd* parent, CAccessibilityData& data) {
    if (!self || !impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
        self, parent ? parent : self->GetTopLevelRibbonBar(), data)) return FALSE;
    data.m_nAccRole = ROLE_SYSTEM_PAGETABLIST;
    self->m_AccData = data;
    return TRUE;
}

// Symbol: ?accDoDefaultAction@CMFCRibbonContextCaption@@MEAAJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accDoDefaultAction_CMFCRibbonContextCaption__MEAAJUtagVARIANT___Z(
    ContextCaption* self, VARIANT child) {
    if (!self || child.vt != VT_I4 || child.lVal < 0) return E_INVALIDARG;
    auto* category = self->Child(child.lVal ? child.lVal : 1);
    auto* bar = self->GetTopLevelRibbonBar();
    if (!category || !bar) return S_FALSE;
    return bar->SetActiveCategory(category, TRUE) ? S_OK : S_FALSE;
}

// Symbol: ?accNavigate@CMFCRibbonContextCaption@@MEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonContextCaption__MEAAJJUtagVARIANT__PEAU2__Z(
    ContextCaption* self, long direction, VARIANT start, VARIANT* result) {
    if (!self || !result || start.vt != VT_I4 || start.lVal < 0) return E_INVALIDARG;
    ::VariantInit(result);
    int count = impl__GetContextCategoryCount_CMFCRibbonContextCaption__QEAAHXZ(self);
    if (start.lVal > count) return E_INVALIDARG;
    long child = 0;
    switch (direction) {
    case NAVDIR_FIRSTCHILD: case NAVDIR_DOWN: child = 1; break;
    case NAVDIR_LASTCHILD: child = count; break;
    case NAVDIR_NEXT: case NAVDIR_RIGHT: child = start.lVal + 1; break;
    case NAVDIR_PREVIOUS: case NAVDIR_LEFT: child = start.lVal - 1; break;
    default: return S_FALSE;
    }
    if (child < 1 || child > count) return S_FALSE;
    result->vt = VT_I4;
    result->lVal = child;
    return S_OK;
}

// Symbol: ?get_accChildCount@CMFCRibbonContextCaption@@MEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CMFCRibbonContextCaption__MEAAJPEAJ_Z(
    ContextCaption* self, long* count) {
    if (!self || !count) return E_INVALIDARG;
    *count = impl__GetContextCategoryCount_CMFCRibbonContextCaption__QEAAHXZ(self);
    return S_OK;
}

// Symbol: ?get_accParent@CMFCRibbonContextCaption@@MEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCRibbonContextCaption__MEAAJPEAPEAUIDispatch___Z(
    ContextCaption* self, IDispatch** parent) {
    if (!self || !parent) return E_INVALIDARG;
    *parent = static_cast<IDispatch*>(impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(
        self->GetTopLevelRibbonBar()));
    return *parent ? S_OK : S_FALSE;
}

