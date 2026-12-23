// Category tabs are owned by their categories. The bar's tabs group holds
// borrowed references and exposes them in display order to accessibility.
#define OPENMFC_APPCORE_IMPL
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RibbonElementSideState.h"
#include <oleacc.h>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonTabsGroup__SAPEAUCRuntimeClass__XZ();
extern "C" void* MS_ABI impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(CMFCRibbonBar*);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonTab__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonTab*, CWnd*, CAccessibilityData&);
extern "C" void MS_ABI impl__OnAccDefaultAction_CMFCRibbonTab__UEAAXXZ(CMFCRibbonTab*);
extern "C" long MS_ABI impl__get_accDefaultAction_CMFCRibbonTab__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCRibbonTab*, VARIANT, BSTR*);

namespace rs = openmfc::ribbon_side;
using openmfc::ribbon_state::RibbonCategoryStates;

namespace {
struct TabsGroup final : CMFCRibbonButtonsGroup {
    // The tabs belong to their categories, so this group must not delete them.
    ~TabsGroup() override { m_arButtons.RemoveAll(); }

    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonTabsGroup__SAPEAUCRuntimeClass__XZ();
    }

    void Clear() {
        m_arButtons.RemoveAll();
        rect = {};
    }

    void Append(CMFCRibbonTab* tab) {
        if (!tab) return;
        const RECT bounds = rs::Rect(tab);
        m_arButtons.Add(tab);
        ::UnionRect(&rect, &rect, &bounds);
    }

    CMFCRibbonTab* Child(long child) const {
        return child > 0 && child <= m_arButtons.GetCount() ? static_cast<CMFCRibbonTab*>(m_arButtons[child - 1]) : nullptr;
    }

    CMFCRibbonBar* Parent() const {
        auto* parent = GetTopLevelRibbonBar();
        const auto& bars = openmfc::ribbon_state::RibbonBarStates();
        return parent && bars.count(parent) && parent->GetSafeHwnd() ? parent : nullptr;
    }

    // The virtual functions that this class overrides.
    HRESULT get_accParent(IDispatch** parent) override;
    HRESULT get_accChildCount(long* count) override;
    HRESULT get_accDefaultAction(VARIANT child, BSTR* action) override;
    HRESULT accNavigate(long direction, VARIANT start, VARIANT* end) override;
    HRESULT accHitTest(long x, long y, VARIANT* child) override;
    HRESULT accDoDefaultAction(VARIANT child) override;
    BOOL OnSetAccData(long child) override;
    BOOL SetACCData(CWnd* parent, CAccessibilityData& data) override;
};
static_assert(offsetof(TabsGroup, rect) == 0xc8);
static_assert(sizeof(TabsGroup) == 0x670);

void AppendVisible(TabsGroup& group, CMFCRibbonCategory* category) {
    auto entry = RibbonCategoryStates().find(category);
    if (entry == RibbonCategoryStates().end()) return;
    auto* tab = entry->second.tab.get();
    const auto* state = rs::Find(tab);
    if (!tab || !state || !state->bIsVisible || rs::RectIsEmpty(state->rect)) return;
    if (!group.pRibbonBar) group.pRibbonBar = category->GetParentRibbonBar();
    group.Append(tab);
}
} // namespace

// Called after layout and removal, before releasing the owning category.
void OpenMfcUpdateTabs(CMFCRibbonBar& bar) {
    auto& group = *reinterpret_cast<TabsGroup*>(bar.m_Tabs);
    group.pRibbonBar = &bar;
    group.Clear();
    for (int i = 0; i < bar.GetCategoryCount(); ++i) AppendVisible(group, bar.GetCategory(i));
}

// Symbol: ??0CMFCRibbonTabsGroup@@QEAA@PEAVCMFCRibbonBaseElement@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonTabsGroup__QEAA_PEAVCMFCRibbonBaseElement___Z(
    void* pThis, CMFCRibbonBaseElement* element) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonTabsGroup);
    if (!pThis) return nullptr;
    auto* group = new (pThis) TabsGroup;
    if (rs::IsKindOf(element, "CMFCRibbonTab")) {
        group->pRibbonBar = element->GetTopLevelRibbonBar();
        group->Append(static_cast<CMFCRibbonTab*>(element));
    }
    return group;
}

// Symbol: ??0CMFCRibbonTabsGroup@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonTabsGroup__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonTabsGroup);
    return pThis ? new (pThis) TabsGroup : nullptr;
}

// Symbol: ?CreateObject@CMFCRibbonTabsGroup@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonTabsGroup__SAPEAVCObject__XZ() {
    return new TabsGroup;
}

// Symbol: ??1CMFCRibbonTabsGroup@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonTabsGroup__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<TabsGroup*>(pThis)->TabsGroup::~TabsGroup();
}

// Symbol: ?OnSetAccData@CMFCRibbonTabsGroup@@MEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CMFCRibbonTabsGroup__MEAAHJ_Z(TabsGroup* group, long child) {
    if (!group) return FALSE;
    group->m_AccData = CAccessibilityData();
    auto* tab = group->Child(child);
    auto* parent = group->Parent();
    return tab && parent && openmfc::detail::Virtual<45>(impl__SetACCData_CMFCRibbonTab__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z)(
        tab, parent, group->m_AccData);
}

// Symbol: ?SetACCData@CMFCRibbonTabsGroup@@MEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonTabsGroup__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    TabsGroup* group, CWnd* /*parent*/, CAccessibilityData& data) {
    if (!group) return FALSE;
    data = CAccessibilityData();
    data.m_strAccName = L"Ribbon Tabs";
    data.m_nAccRole = ROLE_SYSTEM_GROUPING;
    RECT rect = group->rect;
    if (auto* parent = group->Parent())
        ::MapWindowPoints(parent->GetSafeHwnd(), nullptr, reinterpret_cast<POINT*>(&rect), 2);
    data.m_rectAccLocation = CRect(rect);
    group->m_AccData = data;
    return TRUE;
}

// Symbol: ?UpdateTabs@CMFCRibbonTabsGroup@@QEAAXAEAV?$CArray@PEAVCMFCRibbonCategory@@PEAV1@@@@Z
extern "C" void MS_ABI impl__UpdateTabs_CMFCRibbonTabsGroup__QEAAXAEAV__CArray_PEAVCMFCRibbonCategory__PEAV1____Z(
    TabsGroup* group, CArray<CMFCRibbonCategory*, CMFCRibbonCategory*>& categories) {
    if (!group) return;
    group->Clear();
    for (INT_PTR i = 0; i < categories.GetCount(); ++i) AppendVisible(*group, categories[i]);
}

// Symbol: ?accDoDefaultAction@CMFCRibbonTabsGroup@@MEAAJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accDoDefaultAction_CMFCRibbonTabsGroup__MEAAJUtagVARIANT___Z(
    TabsGroup* group, VARIANT child) {
    if (!group || child.vt != VT_I4 || child.lVal < 0 || child.lVal > group->m_arButtons.GetCount()) return E_INVALIDARG;
    auto* tab = group->Child(child.lVal);
    if (!tab || !group->Parent()) return S_FALSE;
    openmfc::detail::Virtual<89>(impl__OnAccDefaultAction_CMFCRibbonTab__UEAAXXZ)(tab);
    return S_OK;
}

// Symbol: ?accHitTest@CMFCRibbonTabsGroup@@MEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CMFCRibbonTabsGroup__MEAAJJJPEAUtagVARIANT___Z(
    TabsGroup* group, long x, long y, VARIANT* child) {
    if (!group || !child) return E_INVALIDARG;
    auto* bar = group->Parent();
    if (!bar) return S_FALSE;
    child->vt = VT_I4;
    child->lVal = CHILDID_SELF;
    POINT point{x, y};
    ::ScreenToClient(bar->GetSafeHwnd(), &point);
    for (long i = 0; i < group->m_arButtons.GetCount(); ++i) {
        const RECT rect = rs::Rect(group->m_arButtons[i]);
        if (::PtInRect(&rect, point)) {
            child->lVal = i + 1;
            openmfc::detail::Virtual<44>(impl__OnSetAccData_CMFCRibbonTabsGroup__MEAAHJ_Z)(group, i + 1);
            break;
        }
    }
    return S_OK;
}

// Symbol: ?accNavigate@CMFCRibbonTabsGroup@@MEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonTabsGroup__MEAAJJUtagVARIANT__PEAU2__Z(
    TabsGroup* group, long direction, VARIANT start, VARIANT* end) {
    if (!group || !end) return E_INVALIDARG;
    end->vt = VT_EMPTY;
    if (start.vt != VT_I4) return E_INVALIDARG;
    if (!group->Parent() || group->m_arButtons.IsEmpty()) return S_FALSE;
    long child = start.lVal;
    const auto count = static_cast<long>(group->m_arButtons.GetCount());
    switch (direction) {
    case NAVDIR_RIGHT:
    case NAVDIR_NEXT:
        if (child <= 0 || child >= count) return S_FALSE;
        ++child;
        break;
    case NAVDIR_LEFT:
    case NAVDIR_PREVIOUS:
        if (child <= 1 || child > count) return S_FALSE;
        --child;
        break;
    case NAVDIR_FIRSTCHILD:
    case NAVDIR_LASTCHILD:
        if (child != CHILDID_SELF) return S_FALSE;
        child = direction == NAVDIR_FIRSTCHILD ? 1 : count;
        break;
    default:
        return S_FALSE;
    }
    end->vt = VT_I4;
    end->lVal = child;
    return S_OK;
}

// Symbol: ?get_accChildCount@CMFCRibbonTabsGroup@@MEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CMFCRibbonTabsGroup__MEAAJPEAJ_Z(
    TabsGroup* group, long* count) {
    if (!group || !count) return E_INVALIDARG;
    *count = static_cast<long>(group->m_arButtons.GetCount());
    return S_OK;
}

// Symbol: ?get_accDefaultAction@CMFCRibbonTabsGroup@@MEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accDefaultAction_CMFCRibbonTabsGroup__MEAAJUtagVARIANT__PEAPEA_W_Z(
    TabsGroup* group, VARIANT child, BSTR* action) {
    if (!group || !action) return E_INVALIDARG;
    if (child.vt != VT_I4) return S_FALSE;
    auto* tab = group->Child(child.lVal);
    if (!tab) return S_FALSE;
    child.lVal = CHILDID_SELF;
    return openmfc::detail::Virtual<35>(impl__get_accDefaultAction_CMFCRibbonTab__UEAAJUtagVARIANT__PEAPEA_W_Z)(tab, child, action);
}

// Symbol: ?get_accParent@CMFCRibbonTabsGroup@@MEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCRibbonTabsGroup__MEAAJPEAPEAUIDispatch___Z(
    TabsGroup* group, IDispatch** parent) {
    if (!group || !parent) return E_INVALIDARG;
    *parent = static_cast<IDispatch*>(impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(group->Parent()));
    return *parent ? S_OK : S_FALSE;
}

namespace {
HRESULT TabsGroup::get_accParent(IDispatch** parent) {
    return impl__get_accParent_CMFCRibbonTabsGroup__MEAAJPEAPEAUIDispatch___Z(this, parent);
}

HRESULT TabsGroup::get_accChildCount(long* count) {
    return impl__get_accChildCount_CMFCRibbonTabsGroup__MEAAJPEAJ_Z(this, count);
}

HRESULT TabsGroup::get_accDefaultAction(VARIANT child, BSTR* action) {
    return impl__get_accDefaultAction_CMFCRibbonTabsGroup__MEAAJUtagVARIANT__PEAPEA_W_Z(this, child, action);
}

HRESULT TabsGroup::accNavigate(long direction, VARIANT start, VARIANT* end) {
    return impl__accNavigate_CMFCRibbonTabsGroup__MEAAJJUtagVARIANT__PEAU2__Z(this, direction, start, end);
}

HRESULT TabsGroup::accHitTest(long x, long y, VARIANT* child) {
    return impl__accHitTest_CMFCRibbonTabsGroup__MEAAJJJPEAUtagVARIANT___Z(this, x, y, child);
}

HRESULT TabsGroup::accDoDefaultAction(VARIANT child) {
    return impl__accDoDefaultAction_CMFCRibbonTabsGroup__MEAAJUtagVARIANT___Z(this, child);
}

BOOL TabsGroup::OnSetAccData(long child) {
    return impl__OnSetAccData_CMFCRibbonTabsGroup__MEAAHJ_Z(this, child);
}

BOOL TabsGroup::SetACCData(CWnd* parent, CAccessibilityData& data) {
    return impl__SetACCData_CMFCRibbonTabsGroup__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(this, parent, data);
}
}
