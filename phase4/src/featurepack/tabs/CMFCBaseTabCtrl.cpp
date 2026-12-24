// CMFCBaseTabCtrl — OpenMFC implementation.
// Sources: ctrl_mfcbasetabctrl_addtab.cpp, global_cmfcbasetabctrl.cpp, global_mfc-feature-30_impl.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CMFCBaseTabCtrlSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/VirtualCall.h"
#include "TabLayout.h"



#include "openmfc/afx.h"
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#include <windows.h>
#include <windowsx.h>
#include <oleacc.h>

#include <cstdint>
#include <utility>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

extern "C" UINT impl__AFX_WM_ON_RENAME_TAB__3IA;
extern "C" UINT impl__AFX_WM_ON_MOVE_TAB__3IA;
extern "C" int impl__AfxRegisterClass__YAHPEAUtagWNDCLASSW___Z(WNDCLASSW*);

//---------------------------------------------------------------------------
// Cross-file impl helpers, plus forward declarations of exports defined
// further down in this file.
//---------------------------------------------------------------------------
extern "C" int MS_ABI impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z(
    const CMFCBaseTabCtrl* pThis, int iTab);
extern "C" int MS_ABI impl__GetTabID_CMFCBaseTabCtrl__QEBAHH_Z(
    const CMFCBaseTabCtrl* pThis, int iTab);
extern "C" CWnd* MS_ABI impl__GetFirstVisibleTab_CMFCBaseTabCtrl__UEAAPEAVCWnd__HAEAH_Z(
    const CMFCBaseTabCtrl* pThis, int iStartTab, int& iTab);
extern "C" int MS_ABI impl__GetTabRect_CMFCBaseTabCtrl__UEBAHHAEAVCRect___Z(
    const CMFCBaseTabCtrl* pThis, int iTab, CRect& rect);
extern "C" unsigned long MS_ABI impl__GetTabBkColor_CMFCBaseTabCtrl__UEBAKH_Z(
    const CMFCBaseTabCtrl* pThis, int iTab);

// Base-class message handlers / helpers defined in sibling translation units.
//------------------------------------------------------------------------------
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" void MS_ABI impl__OnDestroy_CWnd__IEAAXXZ(CWnd* pThis);
extern "C" void MS_ABI impl__OnSysColorChange_CWnd__IEAAXXZ(CWnd* pThis);
extern "C" int MS_ABI impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(
    CWnd* pThis, MSG* pMsg);

extern "C" UINT impl__AFX_WM_CHANGING_ACTIVE_TAB__3IA;
extern "C" UINT impl__AFX_WM_CHANGE_ACTIVE_TAB__3IA;
extern "C" CRuntimeClass* impl__GetThisClass_CDockablePaneAdapter__SAPEAUCRuntimeClass__XZ();
extern "C" void* impl__CreateObject_CDockablePaneAdapter__SAPEAVCObject__XZ();
extern "C" int impl__SetWrappedWnd_CDockablePaneAdapter__UEAAHPEAVCWnd___Z(void*, void*);
extern "C" int impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__AEBUtagRECT__HIKKKPEAUCCreateContext___Z(
    CDockablePane*, const wchar_t*, CWnd*, const RECT&, int, UINT, DWORD, DWORD, DWORD, CCreateContext*);
extern "C" int impl__SetACCData_CMFCBaseTabCtrl__MEAAHPEAVCMFCTabInfo__AEAVCAccessibilityData__H_Z(
    CMFCBaseTabCtrl*, void*, CAccessibilityData&, int);

namespace openmfc { namespace detail {
CWnd* UnwrapTabWindow(CWnd*);
} }

namespace {
const TabEntry* TabAt(const CMFCBaseTabCtrl* control, int index) {
    const auto* state = FindTabCtrlState(control);
    if (!state || index < 0 || index >= static_cast<int>(state->tabs.size())) return nullptr;
    return &state->tabs[index];
}

int FirstVisibleTab(const TabCtrlState& state, int preferred) {
    const int count = static_cast<int>(state.tabs.size());
    for (int offset = 0; offset < count; ++offset) {
        const int index = (preferred + offset) % count;
        if (state.tabs[index].visible) return index;
    }
    return -1;
}
}

// Symbol: ?AddTab@CMFCBaseTabCtrl@@UEAAXPEAVCWnd@@IIH@Z
extern "C" void MS_ABI impl__AddTab_CMFCBaseTabCtrl__UEAAXPEAVCWnd__IIH_Z(
    CMFCBaseTabCtrl* pThis, CWnd* pTabWnd, unsigned int uiResTabLabel,
    unsigned int uiImageId, int bDetachable)
{
    if (!pThis) return;

    wchar_t label[kMaxTabLabel];
    const bool haveLabel = LoadTabLabel(uiResTabLabel, label, kMaxTabLabel);
    pThis->AddTab(pTabWnd, haveLabel ? label : L"", uiImageId, bDetachable);
}
// Symbol: ?AddTab@CMFCBaseTabCtrl@@UEAAXPEAVCWnd@@PEB_WIH@Z
extern "C" void MS_ABI impl__AddTab_CMFCBaseTabCtrl__UEAAXPEAVCWnd__PEB_WIH_Z(
    CMFCBaseTabCtrl* pThis, CWnd* pTabWnd, const wchar_t* lpszTabLabel,
    unsigned int uiImageId, int bDetachable)
{
    if (!pThis) return;
    pThis->CMFCBaseTabCtrl::AddTab(pTabWnd, lpszTabLabel, uiImageId, bDetachable);
}
extern "C" CBasePane* MS_ABI impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z(
    CDockingManager*, UINT, int);
extern "C" void* MS_ABI impl__AttachToTabWnd_CDockablePane__UEAAPEAV1_PEAV1_W4AFX_DOCK_METHOD__HPEAPEAV1__Z(
    CDockablePane*, CDockablePane*, int, int, CDockablePane**);

namespace {
int PageControlId(const TabEntry& tab) {
    return tab.window && tab.window->m_hWnd ? ::GetDlgCtrlID(tab.window->m_hWnd) : 0;
}

void RecoverTabPages(CMFCBaseTabCtrl& control, const std::vector<RestoredTab>& saved) {
    const HWND hwnd = control.m_hWnd;
    auto* parent = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(hwnd)));
    if (!parent || !parent->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) return;
    auto* group = static_cast<CBaseTabbedPane*>(parent);
    CGlobalUtils utils;
    auto* manager = utils.GetDockingManager(control.GetParentFrame());
    if (!manager) return;
    for (const auto& tab : saved) {
        if (CWnd::FromHandlePermanent(hwnd) != &control) return;
        if (!tab.controlId || tab.controlId == -1) continue;
        const auto& current = EnsureTabCtrlState(&control).tabs;
        if (std::any_of(current.begin(), current.end(), [&](const auto& item) {
                return !item.temporary && PageControlId(item) == tab.controlId;
            })) continue;
        auto* page = openmfc::detail::Virtual<11>(impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z)(
            manager, static_cast<UINT>(tab.controlId), TRUE);
        if (!page || page == group || !page->IsKindOf(RUNTIME_CLASS(CDockablePane)) ||
            page->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) continue;
        openmfc::detail::Virtual<213>(impl__AttachToTabWnd_CDockablePane__UEAAPEAV1_PEAV1_W4AFX_DOCK_METHOD__HPEAPEAV1__Z)(
            static_cast<CDockablePane*>(page), group, 3 /* DM_SHOW */, FALSE, nullptr);
    }
}
}

// Symbol: ?ApplyRestoredTabInfo@CMFCBaseTabCtrl@@UEAAXH@Z
extern "C" void MS_ABI impl__ApplyRestoredTabInfo_CMFCBaseTabCtrl__UEAAXH_Z(
    CMFCBaseTabCtrl* control, int useTabIndexes) {
    const auto* pending = control ? FindTabCtrlState(control) : nullptr;
    if (!pending || !pending->restoredTabs) return;
    const auto saved = *pending->restoredTabs;
    const int savedActive = pending->restoredActiveTab;
    const HWND hwnd = control->m_hWnd;
    RecoverTabPages(*control, saved);
    if (hwnd && CWnd::FromHandlePermanent(hwnd) != control) return;
    auto& state = EnsureTabCtrlState(control);
    std::vector<TabEntry> reordered;
    if (useTabIndexes) reordered.reserve(state.tabs.size());
    std::vector<bool> matched(state.tabs.size());
    int active = -1;
    for (size_t i = 0; i < saved.size(); ++i) {
        const auto& record = saved[i];
        for (size_t j = 0; j < state.tabs.size(); ++j) {
            auto& tab = state.tabs[j];
            if (matched[j] || tab.temporary || PageControlId(tab) != record.controlId) continue;
            matched[j] = true;
            tab.label = record.label;
            tab.visible = record.visible;
            tab.detachable = record.detachable;
            tab.textColor = record.textColor;
            tab.backgroundColor = record.backgroundColor;
            if (static_cast<int>(i) == savedActive && tab.visible)
                active = static_cast<int>(useTabIndexes ? reordered.size() : j);
            if (useTabIndexes) reordered.push_back(std::move(tab));
            break;
        }
    }
    if (useTabIndexes) {
        for (size_t i = 0; i < state.tabs.size(); ++i)
            if (!matched[i]) reordered.push_back(std::move(state.tabs[i]));
        state.tabs = std::move(reordered);
        state.displayTabIds.clear();
    }
    if (active < 0) active = FirstVisibleTab(state, 0);
    control->SetActiveTab(active);
}
// Symbol: ?CleanUp@CMFCBaseTabCtrl@@UEAAXXZ
extern "C" void MS_ABI impl__CleanUp_CMFCBaseTabCtrl__UEAAXXZ(
    CMFCBaseTabCtrl* pThis)
{
    if (pThis) pThis->DestroyTabRecords(FALSE);
}
// Symbol: ?ClearImageList@CMFCBaseTabCtrl@@UEAAXXZ
extern "C" void MS_ABI impl__ClearImageList_CMFCBaseTabCtrl__UEAAXXZ(CMFCBaseTabCtrl* pThis)
{
    if (pThis) pThis->CMFCBaseTabCtrl::ClearImageList();
}
// Symbol: ?CreateWrapper@CMFCBaseTabCtrl@@MEAAPEAVCWnd@@PEAV2@PEB_WH@Z
extern "C" CWnd* MS_ABI impl__CreateWrapper_CMFCBaseTabCtrl__MEAAPEAVCWnd__PEAV2_PEB_WH_Z(
    CMFCBaseTabCtrl* pThis, CWnd* window, const wchar_t* text,
    int detachable)
{
    return pThis ? pThis->CMFCBaseTabCtrl::CreateWrapper(window, text, detachable) : nullptr;
}
// Symbol: ?DetachTab@CMFCBaseTabCtrl@@UEAAHW4AFX_DOCK_METHOD@@HH@Z
extern "C" int MS_ABI impl__DetachTab_CMFCBaseTabCtrl__UEAAHW4AFX_DOCK_METHOD__HH_Z(
    CMFCBaseTabCtrl* pThis, int method, int index, int hide)
{
    return pThis && pThis->CMFCBaseTabCtrl::DetachTab(method, index, hide);
}
// Symbol: ?EnableAutoColor@CMFCBaseTabCtrl@@QEAAXH@Z
extern "C" void MS_ABI impl__InitAutoColors_CMFCBaseTabCtrl__MEAAXXZ(CMFCBaseTabCtrl*);
extern "C" void MS_ABI impl__EnableAutoColor_CMFCBaseTabCtrl__QEAAXH_Z(
    CMFCBaseTabCtrl* pThis, BOOL enable)
{
    if (!pThis) return;
    auto& state = EnsureTabCtrlState(pThis);
    if (state.autoColor && !enable) {
        for (auto& tab : state.tabs) tab.backgroundColor = COLORREF(-1);
    }
    state.autoColor = enable;
    openmfc::detail::Virtual<180>(impl__InitAutoColors_CMFCBaseTabCtrl__MEAAXXZ)(pThis);
    pThis->SyncTabInfo();
    if (pThis->m_hWnd) ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
}
// Symbol: ?EnableCustomToolTips@CMFCBaseTabCtrl@@QEAAHH@Z
extern "C" int MS_ABI impl__EnableCustomToolTips_CMFCBaseTabCtrl__QEAAHH_Z(
    CMFCBaseTabCtrl* pThis, int enable)
{
    return pThis && pThis->EnableCustomToolTips(enable);
}
// Symbol: ?EnableTabDetach@CMFCBaseTabCtrl@@UEAAHHH@Z
extern "C" int MS_ABI impl__EnableTabDetach_CMFCBaseTabCtrl__UEAAHHH_Z(
    CMFCBaseTabCtrl* tabs, int index, int detachable) {
    if (!TabAt(tabs, index)) return FALSE;
    EnsureTabCtrlState(tabs).tabs[index].detachable = detachable;
    tabs->SyncTabInfo();
    return TRUE;
}
// Symbol: ?EnterDragMode@CMFCBaseTabCtrl@@QEAAXXZ
extern "C" void MS_ABI impl__EnterDragMode_CMFCBaseTabCtrl__QEAAXXZ(
    CMFCBaseTabCtrl* pThis)
{
    if (pThis) pThis->EnterDragMode();
}
// Symbol: ?FindTabInfo@CMFCBaseTabCtrl@@IEAAHHPEAPEAVCMFCTabInfo@@@Z
extern "C" int MS_ABI impl__FindTabInfo_CMFCBaseTabCtrl__IEAAHHPEAPEAVCMFCTabInfo___Z(
    CMFCBaseTabCtrl* pThis, int id, void** ppTabInfo)
{
    if (!ppTabInfo) return 0;
    *ppTabInfo = nullptr;
    if (!pThis) return 0;
    pThis->SyncTabInfo();
    for (int i = 0; i < pThis->GetTabsCount(); ++i) {
        auto* tab = pThis->GetTabInfo(i);
        if (tab && tab->m_pWnd && ::GetDlgCtrlID(tab->m_pWnd->GetSafeHwnd()) == id) {
            *ppTabInfo = tab;
            return i;
        }
    }
    return 0;
}
// Symbol: ?FireChangeActiveTab@CMFCBaseTabCtrl@@UEAAXH@Z
extern "C" void MS_ABI impl__FireChangeActiveTab_CMFCBaseTabCtrl__UEAAXH_Z(
    CMFCBaseTabCtrl* pThis, int index)
{
    if (pThis) pThis->CMFCBaseTabCtrl::FireChangeActiveTab(index);
}
// Symbol: ?FireChangingActiveTab@CMFCBaseTabCtrl@@UEAAHH@Z
extern "C" int MS_ABI impl__FireChangingActiveTab_CMFCBaseTabCtrl__UEAAHH_Z(
    CMFCBaseTabCtrl* pThis, int index)
{
    return pThis && pThis->CMFCBaseTabCtrl::FireChangingActiveTab(index);
}
// Symbol: ?GetActiveWnd@CMFCBaseTabCtrl@@UEBAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__GetActiveWnd_CMFCBaseTabCtrl__UEBAPEAVCWnd__XZ(
    const CMFCBaseTabCtrl* pThis)
{
    if (!pThis) return nullptr;
    const int nActive = pThis->GetActiveTab();
    if (nActive < 0) return nullptr;
    return pThis->GetTabWnd(nActive);
}
// Symbol: ?GetFirstVisibleTab@CMFCBaseTabCtrl@@UEAAPEAVCWnd@@AEAH@Z
extern "C" CWnd* MS_ABI impl__GetFirstVisibleTab_CMFCBaseTabCtrl__UEAAPEAVCWnd__AEAH_Z(
    const CMFCBaseTabCtrl* pThis, int& iTab)
{
    if (!pThis) {
        iTab = -1;
        return nullptr;
    }
    return impl__GetFirstVisibleTab_CMFCBaseTabCtrl__UEAAPEAVCWnd__HAEAH_Z(
        pThis, 0, iTab);
}
// Symbol: ?GetFirstVisibleTab@CMFCBaseTabCtrl@@UEAAPEAVCWnd@@HAEAH@Z
extern "C" CWnd* MS_ABI impl__GetFirstVisibleTab_CMFCBaseTabCtrl__UEAAPEAVCWnd__HAEAH_Z(
    const CMFCBaseTabCtrl* pThis, int iStartTab, int& iTab)
{
    iTab = -1;
    if (!pThis) return nullptr;
    if (iStartTab < 0) AfxThrowInvalidArgException();
    for (int i = iStartTab; i < pThis->GetTabsCount(); ++i) {
        if (!openmfc::detail::Virtual<161>(impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z)(pThis, i)) continue;
        iTab = i;
        return pThis->GetTabWnd(i);
    }
    return nullptr;
}
// Symbol: ?GetLastVisibleTab@CMFCBaseTabCtrl@@UEAAPEAVCWnd@@AEAH@Z
extern "C" CWnd* MS_ABI impl__GetLastVisibleTab_CMFCBaseTabCtrl__UEAAPEAVCWnd__AEAH_Z(
    const CMFCBaseTabCtrl* pThis, int& iTab)
{
    if (!pThis) {
        iTab = -1;
        return nullptr;
    }
    for (int i = pThis->GetTabsCount() - 1; i >= 0; --i) {
        if (openmfc::detail::Virtual<161>(impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z)(pThis, i)) {
            iTab = i;
            return pThis->GetTabWnd(i);
        }
    }
    iTab = -1;
    return nullptr;
}
// Symbol: ?GetMaxWindowSize@CMFCBaseTabCtrl@@UEBA?AVCSize@@XZ
extern "C" CSize* MS_ABI impl__GetMaxWindowSize_CMFCBaseTabCtrl__UEBA_AVCSize__XZ(
    const CMFCBaseTabCtrl* pThis, CSize* pRet)
{
    if (!pRet) return nullptr;
    *pRet = CSize(0, 0);
    if (!pThis) return pRet;
    for (int i = 0; i < pThis->GetTabsCount(); ++i) {
        CWnd* page = pThis->GetTabWnd(i);
        if (!page) continue;
        CSize size;
        if (page->IsKindOf(RUNTIME_CLASS(CBasePane))) {
            size = static_cast<CBasePane*>(page)->CalcFixedLayout(FALSE, TRUE);
        } else {
            RECT rect{};
            if (!::GetClientRect(page->GetSafeHwnd(), &rect)) continue;
            size = CSize(rect.right - rect.left, rect.bottom - rect.top);
        }
        pRet->cx = (std::max)(pRet->cx, size.cx);
        pRet->cy = (std::max)(pRet->cy, size.cy);
    }
    return pRet;
}
// Symbol: ?GetTabBkColor@CMFCBaseTabCtrl@@UEBAKH@Z
extern "C" unsigned long MS_ABI impl__GetTabBkColor_CMFCBaseTabCtrl__UEBAKH_Z(
    const CMFCBaseTabCtrl* pThis, int iTab)
{
    const auto* tab = TabAt(pThis, iTab);
    if (!tab) return COLORREF(-1);
    if (tab->backgroundColor != COLORREF(-1)) return tab->backgroundColor;
    const auto& state = *FindTabCtrlState(pThis);
    return state.autoColor && !state.autoColors.empty()
        ? state.autoColors[iTab % state.autoColors.size()] : COLORREF(-1);
}
// Symbol: ?GetTabByID@CMFCBaseTabCtrl@@UEBAHH@Z
extern "C" int MS_ABI impl__GetTabByID_CMFCBaseTabCtrl__UEBAHH_Z(
    const CMFCBaseTabCtrl* pThis, int nID)
{
    if (!pThis) return -1;
    for (int i = 0; i < pThis->GetTabsCount(); ++i) {
        if (impl__GetTabID_CMFCBaseTabCtrl__QEBAHH_Z(pThis, i) == nID) {
            return i;
        }
    }
    return -1;
}
// Symbol: ?GetTabFromHwnd@CMFCBaseTabCtrl@@UEBAHPEAUHWND__@@@Z
extern "C" int MS_ABI impl__GetTabFromHwnd_CMFCBaseTabCtrl__UEBAHPEAUHWND_____Z(
    const CMFCBaseTabCtrl* pThis, HWND hWnd)
{
    if (!pThis) return -1;
    for (int i = 0; i < pThis->GetTabsCount(); ++i) {
        CWnd* pTab = pThis->GetTabWnd(i);
        if (!pTab) continue;
        CWnd* contents = openmfc::detail::UnwrapTabWindow(pTab);
        if (pTab->GetSafeHwnd() == hWnd || (contents && contents->GetSafeHwnd() == hWnd)) {
            return i;
        }
    }
    return -1;
}
// Symbol: ?GetTabFromPoint@CMFCBaseTabCtrl@@UEBAHAEAVCPoint@@@Z
extern "C" int MS_ABI impl__GetTabFromPoint_CMFCBaseTabCtrl__UEBAHAEAVCPoint___Z(
    const CMFCBaseTabCtrl* pThis, CPoint& point)
{
    if (!pThis) return -1;
    for (int i = 0; i < pThis->GetTabsCount(); ++i) {
        const auto* tab = TabAt(pThis, i);
        if (tab && tab->visible && ::PtInRect(tab->rect, point)) return i;
    }
    return -1;
}
// Symbol: ?GetTabFullWidth@CMFCBaseTabCtrl@@UEBAHH@Z
extern "C" int MS_ABI impl__GetTabFullWidth_CMFCBaseTabCtrl__UEBAHH_Z(
    const CMFCBaseTabCtrl* pThis, int iTab)
{
    const auto* tab = TabAt(pThis, iTab);
    if (!tab) return 0;
    const auto& widths = FindTabCtrlState(pThis)->tabNaturalWidths;
    return iTab < static_cast<int>(widths.size()) ? widths[iTab] : tab->rect.Width();
}
// Symbol: ?GetTabHicon@CMFCBaseTabCtrl@@UEBAPEAUHICON__@@H@Z
extern "C" HICON MS_ABI impl__GetTabHicon_CMFCBaseTabCtrl__UEBAPEAUHICON____H_Z(
    const CMFCBaseTabCtrl* pThis, int index)
{
    return pThis ? pThis->CMFCBaseTabCtrl::GetTabHicon(index) : nullptr;
}
// Symbol: ?GetTabID@CMFCBaseTabCtrl@@QEBAHH@Z
extern "C" int MS_ABI impl__GetTabID_CMFCBaseTabCtrl__QEBAHH_Z(
    const CMFCBaseTabCtrl* pThis, int iTab)
{
    const auto* tab = TabAt(pThis, iTab);
    return tab ? tab->id : -1;
}
// Symbol: ?GetTabIcon@CMFCBaseTabCtrl@@UEBAIH@Z
extern "C" unsigned int MS_ABI impl__GetTabIcon_CMFCBaseTabCtrl__UEBAIH_Z(
    const CMFCBaseTabCtrl* pThis, int iTab)
{
    const auto* tab = TabAt(pThis, iTab);
    return tab ? tab->image : static_cast<UINT>(-1);
}
// Symbol: ?GetTabLabel@CMFCBaseTabCtrl@@UEBAHHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI
impl__GetTabLabel_CMFCBaseTabCtrl__UEBAHHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CMFCBaseTabCtrl* pThis, int iTab, CString& strLabel)
{
    const auto* tab = TabAt(pThis, iTab);
    if (!tab) return FALSE;
    strLabel = tab->iconOnly ? L"" : tab->label.c_str();
    return TRUE;
}
// Symbol: ?GetTabNumberToDetach@CMFCBaseTabCtrl@@MEBAHH@Z
extern "C" int MS_ABI impl__GetTabNumberToDetach_CMFCBaseTabCtrl__MEBAHH_Z(
    const CMFCBaseTabCtrl* pThis, int iTab)
{
    if (!pThis) return -1;
    if (iTab == -1) {
        return pThis->GetActiveTab();
    }
    return iTab;
}
// Symbol: ?GetTabRect@CMFCBaseTabCtrl@@UEBAHHAEAVCRect@@@Z
extern "C" int MS_ABI impl__GetTabRect_CMFCBaseTabCtrl__UEBAHHAEAVCRect___Z(
    const CMFCBaseTabCtrl* pThis, int iTab, CRect& rect)
{
    const auto* tab = TabAt(pThis, iTab);
    if (!tab) return FALSE;
    rect = tab->visible ? tab->rect : CRect();
    return tab->visible;
}
// Symbol: ?GetTabTextColor@CMFCBaseTabCtrl@@UEBAKH@Z
extern "C" unsigned long MS_ABI impl__GetTabTextColor_CMFCBaseTabCtrl__UEBAKH_Z(
    const CMFCBaseTabCtrl* pThis, int iTab)
{
    const auto* tab = TabAt(pThis, iTab);
    return tab ? tab->textColor : static_cast<COLORREF>(-1);
}
// Symbol: ?GetTabWndNoWrapper@CMFCBaseTabCtrl@@UEBAPEAVCWnd@@H@Z
extern "C" CWnd* MS_ABI impl__GetTabWndNoWrapper_CMFCBaseTabCtrl__UEBAPEAVCWnd__H_Z(
    const CMFCBaseTabCtrl* pThis, int iTab)
{
    return pThis ? openmfc::detail::UnwrapTabWindow(pThis->GetTabWnd(iTab)) : nullptr;
}
// Symbol: ?GetVisibleTabsNum@CMFCBaseTabCtrl@@UEBAHXZ
extern "C" int MS_ABI impl__GetVisibleTabsNum_CMFCBaseTabCtrl__UEBAHXZ(
    const CMFCBaseTabCtrl* pThis)
{
    if (!pThis) return 0;
    int nVisible = 0;
    for (int i = 0; i < pThis->GetTabsCount(); ++i) {
        if (openmfc::detail::Virtual<161>(impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z)(pThis, i)) {
            ++nVisible;
        }
    }
    return nVisible;
}
// Symbol: ?HasImage@CMFCBaseTabCtrl@@UEBAHH@Z
extern "C" int MS_ABI impl__HasImage_CMFCBaseTabCtrl__UEBAHH_Z(const CMFCBaseTabCtrl* pThis, int index)
{
    return pThis && pThis->CMFCBaseTabCtrl::HasImage(index);
}
// Symbol: ?HideSingleTab@CMFCBaseTabCtrl@@UEAAXH@Z
extern "C" void MS_ABI impl__HideSingleTab_CMFCBaseTabCtrl__UEAAXH_Z(
    CMFCBaseTabCtrl* pThis, int bHide)
{
    if (pThis) pThis->CMFCBaseTabCtrl::HideSingleTab(bHide);
}
// Symbol: ?InitAutoColors@CMFCBaseTabCtrl@@MEAAXXZ
extern "C" void MS_ABI impl__InitAutoColors_CMFCBaseTabCtrl__MEAAXXZ(CMFCBaseTabCtrl* pThis)
{
    if (!pThis) return;
    const HDC display = ::GetDC(nullptr);
    const int depth = display ? ::GetDeviceCaps(display, BITSPIXEL) * ::GetDeviceCaps(display, PLANES) : 32;
    if (display) ::ReleaseDC(nullptr, display);
    auto& colors = EnsureTabCtrlState(pThis).autoColors;
    if (depth <= 8) colors = {0x00ff00, 0xffff00, 0xff00ff, 0xc0c0c0, 0x00ffff};
    else colors = {0xf2d4c5, 0x78dcff, 0xa1cebe, 0xa1a0f0, 0xe1a8bc, 0xb6c19c, 0x86b8f7, 0xc2add9,
        0xd7c2a5, 0xbea6b3, 0xa3d6ea, 0x7dfaf6, 0x9de9b5, 0xcfc35f, 0x8383c1, 0xd5caca};
}
// Symbol: ?InsertTab@CMFCBaseTabCtrl@@UEAAXPEAVCWnd@@IHIH@Z
extern "C" void MS_ABI impl__InsertTab_CMFCBaseTabCtrl__UEAAXPEAVCWnd__IHIH_Z(
    CMFCBaseTabCtrl* pThis, CWnd* window, UINT labelId,
    int index, UINT image, int detachable)
{
    if (!pThis) return;
    wchar_t label[kMaxTabLabel];
    const bool haveLabel = LoadTabLabel(labelId, label, kMaxTabLabel);
    pThis->InsertTab(window, haveLabel ? label : L"", index, image, detachable);
}
// Symbol: ?InsertTab@CMFCBaseTabCtrl@@UEAAXPEAVCWnd@@PEB_WHIH@Z
extern "C" void MS_ABI impl__InsertTab_CMFCBaseTabCtrl__UEAAXPEAVCWnd__PEB_WHIH_Z(
    CMFCBaseTabCtrl* pThis, CWnd* window, const wchar_t* label,
    int index, UINT image, int detachable)
{
    if (!pThis) return;
    if (!window || !label) AfxThrowInvalidArgException();
    pThis->CMFCBaseTabCtrl::InsertTab(window, label, index, image, detachable);
}
// Symbol: ?InvalidateTab@CMFCBaseTabCtrl@@QEAAXH@Z
extern "C" void MS_ABI impl__InvalidateTab_CMFCBaseTabCtrl__QEAAXH_Z(
    CMFCBaseTabCtrl* pThis, int iTab)
{
    if (!pThis) return;
    if (iTab < 0) return;
    CRect rect;
    if (openmfc::detail::Virtual<112>(impl__GetTabRect_CMFCBaseTabCtrl__UEBAHHAEAVCRect___Z)(pThis, iTab, rect)) {
        pThis->InvalidateRect(rect, TRUE);
        pThis->UpdateWindow();
    }
}
// Symbol: ?IsColored@CMFCBaseTabCtrl@@UEBAHXZ
extern "C" int MS_ABI impl__IsColored_CMFCBaseTabCtrl__UEBAHXZ(
    const CMFCBaseTabCtrl* pThis)
{
    if (!pThis) return FALSE;
    for (int i = 0; i < pThis->GetTabsCount(); ++i) {
        if (openmfc::detail::Virtual<121>(impl__GetTabBkColor_CMFCBaseTabCtrl__UEBAKH_Z)(pThis, i) !=
            (unsigned long)-1) {
            return TRUE;
        }
    }
    return FALSE;
}
// Symbol: ?SetTabIcon@CMFCBaseTabCtrl@@UEAAHHI@Z
extern "C" int MS_ABI impl__SetTabIcon_CMFCBaseTabCtrl__UEAAHHI_Z(CMFCBaseTabCtrl* pThis, int index, UINT icon)
{
    return pThis && pThis->CMFCBaseTabCtrl::SetTabIcon(index, icon);
}
// Symbol: ?SetTabIconOnly@CMFCBaseTabCtrl@@UEAAHHHH@Z
extern "C" int MS_ABI impl__SetTabIconOnly_CMFCBaseTabCtrl__UEAAHHHH_Z(
    CMFCBaseTabCtrl* pThis, int index, BOOL iconOnly, BOOL tooltipAlways)
{
    return pThis && pThis->CMFCBaseTabCtrl::SetTabIconOnly(index, iconOnly, tooltipAlways);
}
// Symbol: ?SetTabLabel@CMFCBaseTabCtrl@@UEAAHHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI
impl__SetTabLabel_CMFCBaseTabCtrl__UEAAHHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CMFCBaseTabCtrl* pThis, int index, const CString& label)
{
    return pThis && pThis->CMFCBaseTabCtrl::SetTabLabel(index, label);
}
// Symbol: ?SetTabTextColor@CMFCBaseTabCtrl@@UEAAHHK@Z
extern "C" int MS_ABI impl__SetTabTextColor_CMFCBaseTabCtrl__UEAAHHK_Z(
    CMFCBaseTabCtrl* pThis, int iTab, unsigned long color)
{
    if (!TabAt(pThis, iTab)) return FALSE;
    EnsureTabCtrlState(pThis).tabs[iTab].textColor = color;
    pThis->SyncTabInfo();
    if (pThis->m_hWnd) ::InvalidateRect(pThis->m_hWnd, nullptr, FALSE);
    return TRUE;
}
// Symbol: ?SetTabsOrder@CMFCBaseTabCtrl@@QEAAHAEBV?$CArray@HH@@@Z
extern "C" int MS_ABI impl__SetTabsOrder_CMFCBaseTabCtrl__QEAAHAEBV__CArray_HH___Z(
    CMFCBaseTabCtrl* pThis, const CArray<int, int>& order)
{
    return pThis && pThis->SetTabsOrder(order);
}
// Symbol: ?ShowTab@CMFCBaseTabCtrl@@UEAAHHHHH@Z
extern "C" int MS_ABI impl__ShowTab_CMFCBaseTabCtrl__UEAAHHHHH_Z(
    CMFCBaseTabCtrl* pThis, int iTab, int bShow, int bDontShowActive,
    int bChangeActiveTab)
{
    return pThis && pThis->CMFCBaseTabCtrl::ShowTab(iTab, bShow, bDontShowActive, bChangeActiveTab);
}
// Symbol: ?StartRenameTab@CMFCBaseTabCtrl@@UEAAHH@Z
extern "C" int MS_ABI impl__StartRenameTab_CMFCBaseTabCtrl__UEAAHH_Z(CMFCBaseTabCtrl* pThis, int index)
{
    return pThis && pThis->CMFCBaseTabCtrl::StartRenameTab(index);
}
// Symbol: ?SwapTabs@CMFCBaseTabCtrl@@UEAAXHH@Z
extern "C" void MS_ABI impl__SwapTabs_CMFCBaseTabCtrl__UEAAXHH_Z(
    CMFCBaseTabCtrl* pThis, int first, int second)
{
    if (pThis) pThis->CMFCBaseTabCtrl::SwapTabs(first, second);
}
namespace {
bool AccessibleTab(const TabEntry& tab) {
    return tab.visible && !tab.rect.IsRectEmpty();
}

long AccessibleTabCount(const CMFCBaseTabCtrl* tabs) {
    const auto* state = FindTabCtrlState(tabs);
    return state ? static_cast<long>(std::count_if(state->tabs.begin(), state->tabs.end(), AccessibleTab)) : 0;
}

HRESULT TabString(BSTR* result, const wchar_t* text) {
    if (!result) return E_INVALIDARG;
    *result = ::SysAllocString(text);
    return *result ? S_OK : E_OUTOFMEMORY;
}
}

// Symbol: ?accDoDefaultAction@CMFCBaseTabCtrl@@MEAAJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accDoDefaultAction_CMFCBaseTabCtrl__MEAAJUtagVARIANT___Z(
    CMFCBaseTabCtrl* pThis, VARIANT varChildID)
{
    if (!pThis || varChildID.vt != VT_I4) return E_INVALIDARG;
    const auto* state = FindTabCtrlState(pThis);
    if (!state || varChildID.lVal <= 0) return S_OK;
    // The exported default action consumes a zero-based visible position
    // after reserving zero for the control. Other MSAA queries use index+1.
    long visible = 0;
    for (int i = 0; i < static_cast<int>(state->tabs.size()); ++i) {
        if (!AccessibleTab(state->tabs[i]) || visible++ != varChildID.lVal) continue;
        if (state->liveLayout) {
            static_cast<CMFCTabCtrl*>(pThis)->ActivateTab(i);
        } else {
            pThis->SetActiveTab(i);
            pThis->CMFCBaseTabCtrl::FireChangeActiveTab(i);
        }
        break;
    }
    return S_OK;
}
// Symbol: ?accHitTest@CMFCBaseTabCtrl@@MEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CMFCBaseTabCtrl__MEAAJJJPEAUtagVARIANT___Z(
    CMFCBaseTabCtrl* pThis, long xLeft, long yTop, VARIANT* pVarID)
{
    if (!pThis || !pVarID) return E_INVALIDARG;
    pVarID->vt = VT_I4;
    pVarID->lVal = CHILDID_SELF;
    POINT pt{xLeft, yTop};
    if (::ScreenToClient(pThis->GetSafeHwnd(), &pt)) {
        CPoint point(pt.x, pt.y);
        pVarID->lVal = 1 + openmfc::detail::Virtual<136>(impl__GetTabFromPoint_CMFCBaseTabCtrl__UEBAHAEAVCPoint___Z)(pThis, point);
    }
    return S_OK;
}
// Symbol: ?accLocation@CMFCBaseTabCtrl@@MEAAJPEAJ000UtagVARIANT@@@Z
extern "C" long MS_ABI impl__accLocation_CMFCBaseTabCtrl__MEAAJPEAJ000UtagVARIANT___Z(
    CMFCBaseTabCtrl* pThis, long* pxLeft, long* pyTop, long* pcxWidth,
    long* pcyHeight, VARIANT varID)
{
    if (!pThis || !pxLeft || !pyTop || !pcxWidth || !pcyHeight) return E_INVALIDARG;
    if (varID.vt != VT_I4 || varID.lVal < 0) return S_OK;
    CRect rect{};
    if (varID.lVal == CHILDID_SELF) {
        if (pThis->GetSafeHwnd()) pThis->GetWindowRect(rect);
    } else {
        pThis->CMFCBaseTabCtrl::OnSetAccData(varID.lVal);
        rect = pThis->GetTabAccData().m_rectAccLocation;
    }
    *pxLeft = rect.left;
    *pyTop = rect.top;
    *pcxWidth = rect.Width();
    *pcyHeight = rect.Height();
    return S_OK;
}
// Symbol: ?accNavigate@CMFCBaseTabCtrl@@MEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCBaseTabCtrl__MEAAJJUtagVARIANT__PEAU2__Z(
    CMFCBaseTabCtrl* pThis, long navDir, VARIANT varStart, VARIANT* pvarEnd)
{
    if (!pThis || !pvarEnd || varStart.vt != VT_I4) return E_INVALIDARG;
    pvarEnd->vt = VT_EMPTY;
    const long start = varStart.lVal;
    const long count = AccessibleTabCount(pThis);
    bool found = false;
    switch (navDir) {
    case NAVDIR_FIRSTCHILD:
        if (start != CHILDID_SELF) return S_FALSE;
        pvarEnd->lVal = 1;
        found = true;
        break;
    case NAVDIR_LASTCHILD:
        if (start != CHILDID_SELF) return S_FALSE;
        pvarEnd->lVal = count;
        found = true;
        break;
    case NAVDIR_NEXT:
    case NAVDIR_RIGHT:
        if (start == CHILDID_SELF) return S_FALSE;
        pvarEnd->lVal = start + 1;
        found = pvarEnd->lVal <= count;
        break;
    case NAVDIR_PREVIOUS:
    case NAVDIR_LEFT:
        if (start == CHILDID_SELF) return S_FALSE;
        pvarEnd->lVal = start - 1;
        found = pvarEnd->lVal > 0;
        break;
    default:
        return S_FALSE;
    }
    if (!found) return S_FALSE;
    pvarEnd->vt = VT_I4;
    return S_OK;
}
// Symbol: ?get_accChild@CMFCBaseTabCtrl@@MEAAJUtagVARIANT@@PEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accChild_CMFCBaseTabCtrl__MEAAJUtagVARIANT__PEAPEAUIDispatch___Z(
    CMFCBaseTabCtrl* pThis, VARIANT /*varChildID*/, IDispatch** ppDispChild)
{
    if (!pThis) return S_FALSE;
    if (!ppDispChild) return E_INVALIDARG;
    return S_FALSE;
}
// Symbol: ?get_accChildCount@CMFCBaseTabCtrl@@MEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CMFCBaseTabCtrl__MEAAJPEAJ_Z(
    CMFCBaseTabCtrl* pThis, long* pCountChildren)
{
    if (!pThis || !pCountChildren) return E_INVALIDARG;
    *pCountChildren = AccessibleTabCount(pThis);
    return S_OK;
}
// Symbol: ?get_accDefaultAction@CMFCBaseTabCtrl@@MEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accDefaultAction_CMFCBaseTabCtrl__MEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCBaseTabCtrl* pThis, VARIANT varChildID, wchar_t** pszDefaultAction)
{
    if (!pThis || !pszDefaultAction) return E_INVALIDARG;
    if (varChildID.vt != VT_I4 && varChildID.lVal != 0) return E_INVALIDARG;
    if (!pThis->CMFCBaseTabCtrl::OnSetAccData(varChildID.lVal)) return S_FALSE;
    return TabString(pszDefaultAction, pThis->GetTabAccData().m_strAccDefAction.GetString());
}
// Symbol: ?get_accName@CMFCBaseTabCtrl@@MEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accName_CMFCBaseTabCtrl__MEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCBaseTabCtrl* pThis, VARIANT varChildID, wchar_t** pszName)
{
    if (!pThis || !pszName) return E_INVALIDARG;
    if (varChildID.vt != VT_I4) return S_OK;
    if (varChildID.lVal < 0) {
        *pszName = nullptr;
        return S_OK;
    }
    if (varChildID.lVal == 0) {
        std::wstring caption;
        if (const HWND window = pThis->GetSafeHwnd()) {
            caption.resize(::GetWindowTextLengthW(window) + 1);
            caption.resize(::GetWindowTextW(window, caption.data(), static_cast<int>(caption.size())));
        }
        return TabString(pszName, caption.c_str());
    }
    if (!pThis->CMFCBaseTabCtrl::OnSetAccData(varChildID.lVal)) return S_FALSE;
    return TabString(pszName, pThis->GetTabAccData().m_strAccName.GetString());
}
// Symbol: ?get_accRole@CMFCBaseTabCtrl@@MEAAJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__get_accRole_CMFCBaseTabCtrl__MEAAJUtagVARIANT__PEAU2__Z(
    CMFCBaseTabCtrl* pThis, VARIANT varChildID, VARIANT* pvarRole)
{
    if (!pThis || !pvarRole || varChildID.vt != VT_I4) return E_INVALIDARG;
    if (varChildID.lVal < 0) return S_OK;
    pvarRole->vt = VT_I4;
    pvarRole->lVal = ROLE_SYSTEM_PAGETABLIST;
    if (varChildID.lVal > 0) {
        pThis->CMFCBaseTabCtrl::OnSetAccData(varChildID.lVal);
        pvarRole->lVal = pThis->GetTabAccData().m_nAccRole;
    }
    return S_OK;
}
// Symbol: ?get_accState@CMFCBaseTabCtrl@@MEAAJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__get_accState_CMFCBaseTabCtrl__MEAAJUtagVARIANT__PEAU2__Z(
    CMFCBaseTabCtrl* pThis, VARIANT varChildID, VARIANT* pvarState)
{
    if (!pThis || !pvarState || varChildID.vt != VT_I4 || varChildID.lVal < 0) return E_INVALIDARG;
    pvarState->vt = VT_I4;
    pvarState->lVal = 0;
    if (varChildID.lVal > 0) {
        pThis->CMFCBaseTabCtrl::OnSetAccData(varChildID.lVal);
        pvarState->lVal = pThis->GetTabAccData().m_bAccState;
    }
    return S_OK;
}
// Symbol: ?get_accValue@CMFCBaseTabCtrl@@MEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accValue_CMFCBaseTabCtrl__MEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCBaseTabCtrl* pThis, VARIANT varChildID, wchar_t** pszValue)
{
    if (!pThis || !pszValue) return E_INVALIDARG;
    if (varChildID.vt != VT_I4) return S_FALSE;
    if (varChildID.lVal == CHILDID_SELF) {
        const auto* tab = TabAt(pThis, pThis->GetActiveTab());
        return tab ? TabString(pszValue, tab->label.c_str()) : S_FALSE;
    }
    if (!pThis->CMFCBaseTabCtrl::OnSetAccData(varChildID.lVal)) return S_FALSE;
    const auto& text = pThis->GetTabAccData().m_strAccValue;
    return text.IsEmpty() ? S_FALSE : TabString(pszValue, text.GetString());
}
// Symbol: ?IsTabIconOnly@CMFCBaseTabCtrl@@UEBAHH@Z
extern "C" int MS_ABI impl__IsTabIconOnly_CMFCBaseTabCtrl__UEBAHH_Z(const CMFCBaseTabCtrl* pThis, int index)
{
    return pThis && pThis->CMFCBaseTabCtrl::IsTabIconOnly(index);
}
// Symbol: ?IsTabVisible@CMFCBaseTabCtrl@@UEBAHH@Z
extern "C" int MS_ABI impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z(
    const CMFCBaseTabCtrl* pThis, int iTab)
{
    const auto* tab = TabAt(pThis, iTab);
    return tab && tab->visible;
}
// Symbol: ?MoveTab@CMFCBaseTabCtrl@@UEAAXHH@Z
extern "C" void MS_ABI impl__MoveTab_CMFCBaseTabCtrl__UEAAXHH_Z(
    CMFCBaseTabCtrl* pThis, int from, int to)
{
    if (pThis) pThis->CMFCBaseTabCtrl::MoveTab(from, to);
}
// Symbol: ?OnCancelMode@CMFCBaseTabCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCBaseTabCtrl__IEAAXXZ(CMFCBaseTabCtrl* pThis)
{
    if (pThis) pThis->OnCancelMode();
}
// Symbol: ?OnCreate@CMFCBaseTabCtrl@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCBaseTabCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMFCBaseTabCtrl* pThis, CREATESTRUCTW* /*lpCreateStruct*/)
{
    if (!pThis) return -1;
    const __int64 nResult = impl__Default_CWnd__IEAA_JXZ(pThis);
    if (nResult == -1) return -1;
    pThis->InitializeTabWindow();
    return 0;
}
// Symbol: ?OnDestroy@CMFCBaseTabCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCBaseTabCtrl__IEAAXXZ(
    CMFCBaseTabCtrl* pThis)
{
    if (!pThis) return;
    pThis->DestroyTabWindow();
    impl__OnDestroy_CWnd__IEAAXXZ(pThis);
}
// Symbol: ?OnLButtonDblClk@CMFCBaseTabCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCBaseTabCtrl__IEAAXIVCPoint___Z(
    CMFCBaseTabCtrl* pThis, UINT flags, CPoint point)
{
    if (pThis) pThis->OnLButtonDblClk(flags, point);
}
// Symbol: ?OnLButtonDown@CMFCBaseTabCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCBaseTabCtrl__IEAAXIVCPoint___Z(
    CMFCBaseTabCtrl* pThis, unsigned int flags, CPoint point)
{
    if (pThis) pThis->HandleTabMouse(WM_LBUTTONDOWN, flags, point);
}
// Symbol: ?OnLButtonUp@CMFCBaseTabCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCBaseTabCtrl__IEAAXIVCPoint___Z(
    CMFCBaseTabCtrl* pThis, unsigned int flags, CPoint point)
{
    if (pThis) pThis->HandleTabMouse(WM_LBUTTONUP, flags, point);
}
// Symbol: ?OnMouseMove@CMFCBaseTabCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCBaseTabCtrl__IEAAXIVCPoint___Z(
    CMFCBaseTabCtrl* pThis, unsigned int flags, CPoint point)
{
    if (pThis) pThis->HandleTabMouse(WM_MOUSEMOVE, flags, point);
}
// Symbol: ?OnNeedTipText@CMFCBaseTabCtrl@@IEAAHIPEAUtagNMHDR@@PEA_J@Z
extern "C" int MS_ABI impl__OnNeedTipText_CMFCBaseTabCtrl__IEAAHIPEAUtagNMHDR__PEA_J_Z(
    CMFCBaseTabCtrl* pThis, UINT id, NMHDR* header, LRESULT* result)
{
    return pThis && pThis->OnNeedTipText(id, header, result);
}
// Symbol: ?OnRButtonDown@CMFCBaseTabCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnRButtonDown_CMFCBaseTabCtrl__IEAAXIVCPoint___Z(
    CMFCBaseTabCtrl* pThis, unsigned int flags, CPoint point)
{
    if (pThis) pThis->HandleTabMouse(WM_RBUTTONDOWN, flags, point);
}
// Symbol: ?OnSetAccData@CMFCBaseTabCtrl@@MEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CMFCBaseTabCtrl__MEAAHJ_Z(
    CMFCBaseTabCtrl* pThis, long lVal)
{
    return pThis && pThis->CMFCBaseTabCtrl::OnSetAccData(lVal);
}
// Symbol: ?OnSysColorChange@CMFCBaseTabCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CMFCBaseTabCtrl__IEAAXXZ(
    CMFCBaseTabCtrl* pThis)
{
    if (!pThis) return;
    impl__OnSysColorChange_CWnd__IEAAXXZ(pThis);
    openmfc::detail::Virtual<180>(impl__InitAutoColors_CMFCBaseTabCtrl__MEAAXXZ)(pThis);
    pThis->SyncTabInfo();
    if (pThis->m_hWnd) ::InvalidateRect(pThis->m_hWnd, nullptr, FALSE);
}
// Symbol: ?OnWindowPosChanged@CMFCBaseTabCtrl@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanged_CMFCBaseTabCtrl__IEAAXPEAUtagWINDOWPOS___Z(
    CMFCBaseTabCtrl* pThis, WINDOWPOS* /*pWndPos*/)
{
    if (!pThis) return;
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
    pThis->MarkTabPositionChanged();
}
// Symbol: ?PreTranslateMessage@CMFCBaseTabCtrl@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCBaseTabCtrl__UEAAHPEAUtagMSG___Z(
    CMFCBaseTabCtrl* pThis, MSG* message)
{
    return pThis && pThis->CMFCBaseTabCtrl::PreTranslateMessage(message);
}
// Symbol: ?RemoveAllTabs@CMFCBaseTabCtrl@@UEAAXXZ
extern "C" void MS_ABI impl__RemoveAllTabs_CMFCBaseTabCtrl__UEAAXXZ(
    CMFCBaseTabCtrl* pThis)
{
    if (pThis) pThis->DestroyTabRecords(TRUE);
}
// Symbol: ?RenameTab@CMFCBaseTabCtrl@@UEAAHXZ
extern "C" int MS_ABI impl__RenameTab_CMFCBaseTabCtrl__UEAAHXZ(CMFCBaseTabCtrl* pThis)
{
    return pThis && pThis->CMFCBaseTabCtrl::RenameTab();
}
// Symbol: ?ResetImageList@CMFCBaseTabCtrl@@QEAAXXZ
extern "C" void MS_ABI impl__ResetImageList_CMFCBaseTabCtrl__QEAAXXZ(CMFCBaseTabCtrl* pThis)
{
    if (pThis) pThis->ResetImageList();
}
// Symbol: ?Serialize@CMFCBaseTabCtrl@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMFCBaseTabCtrl__UEAAXAEAVCArchive___Z(
    CMFCBaseTabCtrl* control, CArchive& ar) {
    if (!control) return;
    auto& state = EnsureTabCtrlState(control);
    if (ar.IsStoring()) {
        const auto count = std::count_if(state.tabs.begin(), state.tabs.end(),
            [](const auto& tab) { return !tab.temporary; });
        ar << static_cast<int>(count);
        int active = -1;
        int index = 0;
        for (size_t i = 0; i < state.tabs.size(); ++i) {
            const auto& tab = state.tabs[i];
            if (tab.temporary) continue;
            if (static_cast<int>(i) == state.activeTab) active = index;
            ar << CString(tab.label.c_str()) << tab.visible << PageControlId(tab) << tab.detachable
                << tab.textColor << tab.backgroundColor;
            ++index;
        }
        ar << active << state.location;
        return;
    }

    int count = 0;
    ar >> count;
    if (count < 0 || count > 65535) AfxThrowArchiveException(CArchiveException::badIndex, nullptr);
    std::vector<RestoredTab> saved;
    for (int index = 0; index < count; ++index) {
        CString label;
        RestoredTab tab;
        ar >> label >> tab.visible >> tab.controlId >> tab.detachable >> tab.textColor >> tab.backgroundColor;
        tab.label.assign(label.GetString(), label.GetLength());
        saved.push_back(std::move(tab));
    }
    int active = -1;
    int savedLocation = 0;
    ar >> active >> savedLocation;
    state.restoredTabs = std::move(saved);
    state.restoredActiveTab = active;
}
// Symbol: ?SetACCData@CMFCBaseTabCtrl@@MEAAHPEAVCMFCTabInfo@@AEAVCAccessibilityData@@H@Z
extern "C" int MS_ABI impl__SetACCData_CMFCBaseTabCtrl__MEAAHPEAVCMFCTabInfo__AEAVCAccessibilityData__H_Z(
    CMFCBaseTabCtrl* pThis, void* pTabInfo, CAccessibilityData& accData,
    int bSelected)
{
    if (!pThis || !pTabInfo) return FALSE;
    const auto& tab = *static_cast<const CMFCTabInfo*>(pTabInfo);
    accData = CAccessibilityData{};
    accData.m_strAccName = tab.m_strText;
    accData.m_strAccDefAction = L"Switch";
    accData.m_nAccRole = ROLE_SYSTEM_PAGETAB;
    accData.m_bAccState = bSelected ? STATE_SYSTEM_SELECTED : 0;
    accData.m_nAccHit = 1;
    accData.m_rectAccLocation = tab.m_rect;
    ::MapWindowPoints(pThis->GetSafeHwnd(), nullptr, reinterpret_cast<POINT*>(&accData.m_rectAccLocation), 2);
    return TRUE;
}
// Symbol: ?SetActiveTabColor@CMFCBaseTabCtrl@@UEAAXK@Z
extern "C" void MS_ABI impl__SetActiveTabColor_CMFCBaseTabCtrl__UEAAXK_Z(CMFCBaseTabCtrl* pThis, COLORREF color)
{
    if (pThis) pThis->CMFCBaseTabCtrl::SetActiveTabColor(color);
}
// Symbol: ?SetActiveTabTextColor@CMFCBaseTabCtrl@@UEAAXK@Z
extern "C" void MS_ABI impl__SetActiveTabTextColor_CMFCBaseTabCtrl__UEAAXK_Z(CMFCBaseTabCtrl* pThis, COLORREF color)
{
    if (pThis) pThis->CMFCBaseTabCtrl::SetActiveTabTextColor(color);
}
// Symbol: ?SetAutoColors@CMFCBaseTabCtrl@@QEAAXAEBV?$CArray@KK@@@Z
extern "C" void MS_ABI impl__SetAutoColors_CMFCBaseTabCtrl__QEAAXAEBV__CArray_KK___Z(
    CMFCBaseTabCtrl* pThis, const CArray<COLORREF, COLORREF>& colors)
{
    if (!pThis) return;
    auto& state = EnsureTabCtrlState(pThis);
    for (auto& tab : state.tabs) tab.backgroundColor = COLORREF(-1);
    state.autoColors.clear();
    if (colors.GetSize()) state.autoColors.assign(colors.GetData(), colors.GetData() + colors.GetSize());
    pThis->SyncTabInfo();
    if (pThis->m_hWnd) ::InvalidateRect(pThis->m_hWnd, nullptr, FALSE);
}
// Symbol: ?SetDrawNoPrefix@CMFCBaseTabCtrl@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetDrawNoPrefix_CMFCBaseTabCtrl__QEAAXHH_Z(
    CMFCBaseTabCtrl* pThis, int bDrawNoPrefix, int bPostPaint)
{
    if (!pThis) return;
    pThis->SetDrawNoPrefix(bDrawNoPrefix);
    if (bPostPaint && pThis->m_hWnd) ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
}
// Symbol: ?SetImageList@CMFCBaseTabCtrl@@UEAAHIHK@Z
extern "C" int MS_ABI impl__SetImageList_CMFCBaseTabCtrl__UEAAHIHK_Z(
    CMFCBaseTabCtrl* pThis, UINT resource, int width, COLORREF transparent)
{
    return pThis && pThis->CMFCBaseTabCtrl::SetImageList(resource, width, transparent);
}
// Symbol: ?SetImageList@CMFCBaseTabCtrl@@UEAAHPEAU_IMAGELIST@@@Z
extern "C" int MS_ABI impl__SetImageList_CMFCBaseTabCtrl__UEAAHPEAU_IMAGELIST___Z(
    CMFCBaseTabCtrl* pThis, HIMAGELIST images)
{
    return pThis && pThis->CMFCBaseTabCtrl::SetImageList(images);
}
// Symbol: ?SetLocation@CMFCBaseTabCtrl@@UEAAXW4Location@1@@Z
extern "C" void MS_ABI impl__SetLocation_CMFCBaseTabCtrl__UEAAXW4Location_1__Z(
    CMFCBaseTabCtrl* pThis, int location)
{
    if (pThis) pThis->CMFCBaseTabCtrl::SetLocation(location);
}
// Symbol: ?SetTabBkColor@CMFCBaseTabCtrl@@UEAAHHK@Z
extern "C" int MS_ABI impl__SetTabBkColor_CMFCBaseTabCtrl__UEAAHHK_Z(
    CMFCBaseTabCtrl* pThis, int iTab, unsigned long color)
{
    if (!TabAt(pThis, iTab)) return FALSE;
    EnsureTabCtrlState(pThis).tabs[iTab].backgroundColor = color;
    pThis->SyncTabInfo();
    if (pThis->m_hWnd) ::InvalidateRect(pThis->m_hWnd, nullptr, FALSE);
    return TRUE;
}
// Symbol: ?SetTabHicon@CMFCBaseTabCtrl@@UEAAHHPEAUHICON__@@@Z
extern "C" int MS_ABI impl__SetTabHicon_CMFCBaseTabCtrl__UEAAHHPEAUHICON_____Z(
    CMFCBaseTabCtrl* pThis, int index, HICON icon)
{
    return pThis && pThis->CMFCBaseTabCtrl::SetTabHicon(index, icon);
}
CMFCBaseTabCtrl::CMFCBaseTabCtrl() {
    m_nTabBorderSize = 2;
}

CMFCBaseTabCtrl::~CMFCBaseTabCtrl() {
    DestroyTabWindow();
    RemoveTabCtrlState(this);
}

namespace {
const wchar_t* TabWindowClass() {
    static const std::wstring name = [] {
        wchar_t text[96];
        const HCURSOR cursor = ::LoadCursorW(nullptr, IDC_ARROW);
        const HBRUSH brush = reinterpret_cast<HBRUSH>(static_cast<INT_PTR>(COLOR_BTNFACE + 1));
        const auto number = [](const void* handle) { return static_cast<UINT>(reinterpret_cast<UINT_PTR>(handle)); };
        swprintf_s(text, L"Afx:TabWnd:%x:%x:%x:%x", number(AfxGetInstanceHandle()), CS_DBLCLKS, number(cursor), number(brush));
        WNDCLASSW type{};
        type.style = CS_DBLCLKS;
        type.lpfnWndProc = ::DefWindowProcW;
        type.hInstance = AfxGetInstanceHandle();
        type.hCursor = cursor;
        type.hbrBackground = brush;
        type.lpszClassName = text;
        impl__AfxRegisterClass__YAHPEAUtagWNDCLASSW___Z(&type);
        return std::wstring(text);
    }();
    return name.c_str();
}
}

// The larger one of text and image decides.
void openmfc::detail::tabs::BaseTabAccess::FitHeight() {
    TEXTMETRICW metrics{};
    const HDC screen = ::GetDC(nullptr);
    const HGDIOBJ old = ::SelectObject(screen, Global().fontRegular.m_hObject);
    ::GetTextMetricsW(screen, &metrics);
    ::SelectObject(screen, old);
    ::ReleaseDC(nullptr, screen);
    m_nTabsHeight = metrics.tmHeight + (IsVS2005Style() ? 6 : 7);
    if (m_sizeImage.cy > 0) m_nTabsHeight = (std::max)(m_nTabsHeight, int(m_sizeImage.cy) + 7);
}

BOOL CMFCBaseTabCtrl::Create(DWORD style, const RECT& rect, CWnd* parent, UINT id) {
    if (!parent || !CWnd::Create(TabWindowClass(), L"", style | WS_CHILD | WS_CLIPCHILDREN, rect, parent, id)) return FALSE;
    InitializeTabWindow();
    return TRUE;
}

namespace openmfc { namespace detail {
class TabLabelEditor final : public CEdit {
public:
    TabLabelEditor(CMFCBaseTabCtrl& owner, int id)
        : tabId(id), previousFocus(::GetFocus()), owner_(&owner), ownerWindow_(owner.m_hWnd) {}

    int tabId;
    HWND previousFocus;
    bool selfOwned = false;
    bool committing = false;

protected:
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        const HWND window = m_hWnd;
        auto* owner = CurrentOwner();
        if (owner && owner->HandleTabEditKey(message, wParam)) return 0;
        if (message == WM_GETDLGCODE)
            return CEdit::WindowProc(message, wParam, lParam) | DLGC_WANTALLKEYS;
        const HWND ownerWindow = ownerWindow_;
        const auto result = CEdit::WindowProc(message, wParam, lParam);
        if (message == WM_KILLFOCUS || message == WM_CANCELMODE || message == WM_LBUTTONUP) {
            if (!owner || CWnd::FromHandlePermanent(ownerWindow) != owner ||
                CWnd::FromHandlePermanent(window) != this || owner->m_pInPlaceEdit != this) return result;
            if (message == WM_LBUTTONUP) {
                if (!::GetCapture()) ::SetCapture(ownerWindow);
            } else {
                owner->CloseTabEditor(false);
            }
        }
        return result;
    }

    void PostNcDestroy() override {
        if (auto* owner = CurrentOwner()) {
            owner->m_pInPlaceEdit = nullptr;
            owner->m_iEditedTab = -1;
            if (::GetCapture() == ownerWindow_) ::ReleaseCapture();
        }
        if (selfOwned) delete this;
    }

private:
    CMFCBaseTabCtrl* CurrentOwner() const {
        return CWnd::FromHandlePermanent(ownerWindow_) == owner_ && owner_->m_pInPlaceEdit == this
            ? owner_ : nullptr;
    }

    CMFCBaseTabCtrl* owner_;
    HWND ownerWindow_;
};
} }

void CMFCBaseTabCtrl::EnableInPlaceEdit(BOOL enable) {
    m_bIsInPlaceEdit = enable;
    if (!enable) CloseTabEditor(true);
}

int CMFCBaseTabCtrl::FindEditedTab() const {
    const auto* state = FindTabCtrlState(this);
    if (!m_pInPlaceEdit || !state) return -1;
    const int id = static_cast<const openmfc::detail::TabLabelEditor*>(m_pInPlaceEdit)->tabId;
    const auto entry = std::find_if(state->tabs.begin(), state->tabs.end(),
        [id](const TabEntry& tab) { return tab.id == id; });
    return entry == state->tabs.end() ? -1 : static_cast<int>(entry - state->tabs.begin());
}

BOOL CMFCBaseTabCtrl::StartRenameTab(int index) {
    if (!m_hWnd) AfxThrowInvalidArgException();
    const auto* tab = TabAt(this, index);
    if (!m_bIsInPlaceEdit || !tab || !tab->visible || tab->temporary || tab->rect.IsRectEmpty()) return FALSE;
    if (m_pInPlaceEdit) AfxThrowInvalidArgException();
    const HWND control = m_hWnd;
    const RECT rect = *static_cast<const RECT*>(tab->rect);
    const std::wstring label = tab->label;
    auto editor = std::make_unique<openmfc::detail::TabLabelEditor>(*this, tab->id);
    if (!editor->Create(WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL, rect, this, 1)) return FALSE;
    if (CWnd::FromHandlePermanent(control) != this || m_pInPlaceEdit || !m_bIsInPlaceEdit) return FALSE;

    const HWND window = editor->m_hWnd;
    m_iEditedTab = index;
    m_pInPlaceEdit = editor.get();
    editor->selfOwned = true;
    editor.release();
    PositionTabEditor();
    if (CWnd::FromHandlePermanent(control) != this || !m_pInPlaceEdit || m_pInPlaceEdit->m_hWnd != window)
        return FALSE;

    ::SetWindowTextW(window, label.c_str());
    if (::IsWindow(window)) ::SendMessageW(window, WM_SETFONT,
        reinterpret_cast<WPARAM>(::GetStockObject(DEFAULT_GUI_FONT)), TRUE);
    if (::IsWindow(window)) ::SendMessageW(window, EM_SETSEL, 0, -1);
    if (::IsWindow(window)) ::SetFocus(window);
    if (CWnd::FromHandlePermanent(control) != this || !m_pInPlaceEdit || m_pInPlaceEdit->m_hWnd != window)
        return FALSE;
    ::SetCapture(control);
    return TRUE;
}

void CMFCBaseTabCtrl::CloseTabEditor(bool restoreFocus) {
    if (!m_pInPlaceEdit) return;
    auto* editor = static_cast<openmfc::detail::TabLabelEditor*>(m_pInPlaceEdit);
    const HWND window = editor->m_hWnd;
    const HWND priorFocus = editor->previousFocus;
    const HWND control = m_hWnd;
    const bool restore = restoreFocus && ::GetFocus() == window;
    m_pInPlaceEdit = nullptr;
    m_iEditedTab = -1;
    if (::GetCapture() == control || ::GetCapture() == window) ::ReleaseCapture();
    if (::IsWindow(window)) ::DestroyWindow(window);
    if (restore && CWnd::FromHandlePermanent(control) == this) {
        if (::IsWindow(priorFocus)) ::SetFocus(priorFocus);
        else ::SetFocus(control);
    }
}

void CMFCBaseTabCtrl::PositionTabEditor() {
    if (!m_pInPlaceEdit) return;
    const int index = FindEditedTab();
    const auto* tab = TabAt(this, index);
    if (!tab || !tab->visible || tab->rect.IsRectEmpty()) {
        CloseTabEditor(false);
        return;
    }
    m_iEditedTab = index;
    ::SetWindowPos(m_pInPlaceEdit->m_hWnd, HWND_TOP, tab->rect.left, tab->rect.top,
        tab->rect.Width(), tab->rect.Height(), SWP_NOACTIVATE);
}

BOOL CMFCBaseTabCtrl::OnRenameTab(int, CString&) {
    return TRUE;
}

BOOL CMFCBaseTabCtrl::RenameTab() {
    int index = FindEditedTab();
    if (index < 0) return FALSE;
    auto* editor = static_cast<openmfc::detail::TabLabelEditor*>(m_pInPlaceEdit);
    const HWND control = m_hWnd;
    const HWND window = editor->m_hWnd;
    if (!window || editor->committing) return FALSE;

    std::wstring text(static_cast<size_t>(::GetWindowTextLengthW(window)) + 1, L'\0');
    const int length = ::GetWindowTextW(window, text.data(), static_cast<int>(text.size()));
    if (!length) return FALSE;
    CString label(text.data(), length);
    editor->committing = true;
    struct ResetCommit {
        HWND window;
        openmfc::detail::TabLabelEditor* editor;
        ~ResetCommit() {
            if (CWnd::FromHandlePermanent(window) == editor) editor->committing = false;
        }
    } reset{window, editor};
    auto currentIndex = [&] {
        return CWnd::FromHandlePermanent(control) == this && CWnd::FromHandlePermanent(window) == editor &&
            m_pInPlaceEdit == editor ? FindEditedTab() : -1;
    };
    if (!OnRenameTab(index, label) || label.IsEmpty()) return FALSE;
    index = currentIndex();
    if (index < 0) return FALSE;
    const HWND parent = ::GetParent(control);
    if (parent && ::SendMessageW(parent, impl__AFX_WM_ON_RENAME_TAB__3IA,
            static_cast<WPARAM>(index), reinterpret_cast<LPARAM>(label.GetString()))) return FALSE;
    index = currentIndex();
    return index >= 0 && SetTabLabel(index, label);
}

BOOL CMFCBaseTabCtrl::SetTabLabel(int index, const CString& label) {
    if (!TabAt(this, index) || label.IsEmpty()) return FALSE;
    auto& tab = EnsureTabCtrlState(this).tabs[index];
    tab.label = label.GetString();
    const HWND control = m_hWnd;
    const HWND window = tab.window ? tab.window->m_hWnd : nullptr;
    if (window) ::SetWindowTextW(window, label.GetString());
    if (!control || CWnd::FromHandlePermanent(control) == this) RefreshTabs();
    return TRUE;
}

bool CMFCBaseTabCtrl::HandleTabEditKey(UINT message, WPARAM key) {
    if (!m_pInPlaceEdit || (key != VK_ESCAPE && key != VK_RETURN)) return false;
    if (message == WM_CHAR || message == WM_KEYUP) return true;
    if (message != WM_KEYDOWN) return false;
    const HWND control = m_hWnd;
    const HWND editor = m_pInPlaceEdit->m_hWnd;
    const bool close = key == VK_ESCAPE || RenameTab();
    if (CWnd::FromHandlePermanent(control) == this && m_pInPlaceEdit && m_pInPlaceEdit->m_hWnd == editor) {
        if (close) CloseTabEditor(true);
        else ::MessageBeep(UINT(-1));
    }
    return true;
}

BOOL CMFCBaseTabCtrl::PreTranslateMessage(MSG* message) {
    if (!message) return FALSE;
    if (HandleTabEditKey(message->message, message->wParam)) return TRUE;
    return m_pInPlaceEdit ? FALSE : CWnd::PreTranslateMessage(message);
}

// Passes the messages without an entry in the message map to their handlers.
// Only the controls that the library creates get here.
LRESULT CMFCBaseTabCtrl::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) {
    const HWND control = m_hWnd;
    const auto handle = [&] {
        HandleTabMouse(message, static_cast<UINT>(wParam), CPoint(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)));
        return CWnd::FromHandlePermanent(control) == this;
    };
    switch (message) {
    case WM_DESTROY:
    case WM_RBUTTONDOWN:
    case WM_LBUTTONUP:
    case WM_MOUSEMOVE:
    case WM_CANCELMODE:
        if (openmfc::detail::tabs::MapHandles(GetMessageMap(), message)) break;
        if (message == WM_DESTROY) {
            DestroyTabWindow();
            if (CWnd::FromHandlePermanent(control) != this) return 0;
        } else if (message == WM_CANCELMODE) {
            CMFCBaseTabCtrl::OnCancelMode();
            return 0;
        } else if (!handle()) {
            return 0;
        }
        break;
    }
    return CWnd::WindowProc(message, wParam, lParam);
}

void CMFCBaseTabCtrl::OnCancelMode() {
    const HWND control = m_hWnd;
    m_iPressed = m_iHighlighted = -1;
    m_bReadyToDetach = FALSE;
    CloseTabEditor(false);
    if (CWnd::FromHandlePermanent(control) != this) return;
    openmfc::detail::tabs::RepaintNow(control);
    if (CWnd::FromHandlePermanent(control) != this) return;
    Default();
    if (::GetCapture() == control) ::ReleaseCapture();
}

void CMFCBaseTabCtrl::OnLButtonDblClk(UINT, CPoint point) {
    const HWND control = m_hWnd;
    Default();
    if (CWnd::FromHandlePermanent(control) != this || !m_bIsInPlaceEdit) return;
    const int active = GetActiveTab();
    const auto* tab = TabAt(this, active);
    if (tab && ::PtInRect(tab->rect, point)) StartRenameTab(active);
}

namespace {
// Images change the height of the tabs. The program lays the tabs out again.
void UpdateTabHeight(CMFCBaseTabCtrl& tabs) {
    tabs.SyncTabInfo();
    const auto* state = FindTabCtrlState(&tabs);
    if (state && state->liveLayout) tabs.SetTabsHeight();
    else tabs.RefreshTabs();
}
}

BOOL CMFCBaseTabCtrl::SetImageList(UINT resource, int width, COLORREF transparent) {
    if (!resource || width <= 0) return FALSE;
    CImageList loaded;
    if (!loaded.Create(resource, width, 0, transparent)) return FALSE;
    int cx = 0;
    int cy = 0;
    if (!::ImageList_GetIconSize(loaded.GetSafeHandle(), &cx, &cy)) return FALSE;
    m_Images.DeleteImageList();
    m_Images.Attach(loaded.Detach());
    m_sizeImage = CSize(cx, cy);
    UpdateTabHeight(*this);
    return TRUE;
}

BOOL CMFCBaseTabCtrl::SetImageList(HIMAGELIST images) {
    if (!images) AfxThrowInvalidArgException();
    int cx = 0;
    int cy = 0;
    if (!::ImageList_GetIconSize(images, &cx, &cy)) return FALSE;
    if (images != m_Images.GetSafeHandle()) {
        m_Images.DeleteImageList();
        m_hImageList = images;
    }
    m_sizeImage = CSize(cx, cy);
    UpdateTabHeight(*this);
    return TRUE;
}

void CMFCBaseTabCtrl::ClearImageList() {
    m_Images.DeleteImageList();
    m_sizeImage = CSize(0, 0);
    UpdateTabHeight(*this);
}

void CMFCBaseTabCtrl::ResetImageList() {
    m_hImageList = nullptr;
    ClearImageList();
}

HIMAGELIST CMFCBaseTabCtrl::GetImageListHandle() const {
    return m_Images.GetSafeHandle() ? m_Images.GetSafeHandle() : m_hImageList;
}

const CImageList* CMFCBaseTabCtrl::GetImageList() const {
    if (m_Images.GetSafeHandle()) return &m_Images;
    return m_hImageList ? CImageList::FromHandle(m_hImageList) : nullptr;
}

BOOL CMFCBaseTabCtrl::SetTabIcon(int index, UINT image) {
    if (!TabAt(this, index)) return FALSE;
    auto& tab = EnsureTabCtrlState(this).tabs[index];
    tab.image = image;
    tab.customIcon.reset();
    UpdateTabHeight(*this);
    return TRUE;
}

BOOL CMFCBaseTabCtrl::SetTabHicon(int index, HICON icon) {
    if (!TabAt(this, index)) return FALSE;
    auto& tab = EnsureTabCtrlState(this).tabs[index];
    std::shared_ptr<std::remove_pointer_t<HICON>> copy;
    if (icon) {
        HICON handle = ::CopyIcon(icon);
        if (!handle) return FALSE;
        copy = {handle, ::DestroyIcon};
        m_sizeImage.cx = (std::max)(m_sizeImage.cx, ::GetSystemMetrics(SM_CXSMICON));
        m_sizeImage.cy = (std::max)(m_sizeImage.cy, ::GetSystemMetrics(SM_CYSMICON));
    }
    tab.customIcon = std::move(copy);
    tab.image = UINT(-1);
    UpdateTabHeight(*this);
    return TRUE;
}

HICON CMFCBaseTabCtrl::GetTabHicon(int index) const {
    const auto* tab = TabAt(this, index);
    return tab ? tab->customIcon.get() : nullptr;
}

BOOL CMFCBaseTabCtrl::HasImage(int index) const {
    const auto* tab = TabAt(this, index);
    return tab && (tab->customIcon || tab->windowIcon ||
        (tab->image != UINT(-1) && GetImageListHandle()));
}

BOOL CMFCBaseTabCtrl::SetTabIconOnly(int index, BOOL iconOnly, BOOL tooltipAlways) {
    if (!TabAt(this, index)) return FALSE;
    auto& tab = EnsureTabCtrlState(this).tabs[index];
    tab.iconOnly = iconOnly;
    tab.tooltipAlways = tooltipAlways;
    RefreshTabs();
    return TRUE;
}

BOOL CMFCBaseTabCtrl::IsTabIconOnly(int index) const {
    const auto* tab = TabAt(this, index);
    return tab && tab->iconOnly;
}

void CMFCBaseTabCtrl::SetActiveTabColor(COLORREF color) {
    m_activeTabColor = color;
    if (m_hWnd) ::InvalidateRect(m_hWnd, nullptr, FALSE);
}

void CMFCBaseTabCtrl::SetActiveTabTextColor(COLORREF color) {
    m_activeTabTextColor = color;
    if (m_hWnd) ::InvalidateRect(m_hWnd, nullptr, FALSE);
}

COLORREF CMFCBaseTabCtrl::GetActiveTabColor() const {
    return m_activeTabColor != COLORREF(-1) ? m_activeTabColor : ::GetSysColor(COLOR_WINDOW);
}

COLORREF CMFCBaseTabCtrl::GetActiveTabTextColor() const {
    return m_activeTabTextColor != COLORREF(-1) ? m_activeTabTextColor : ::GetSysColor(COLOR_WINDOWTEXT);
}

int CMFCBaseTabCtrl::GetTabsCount() const {
    const TabCtrlState* state = FindTabCtrlState(this);
    return state ? static_cast<int>(state->tabs.size()) : 0;
}

void OpenMfcRefreshOutlookTabs(CMFCBaseTabCtrl* tabs, bool changed);

void CMFCBaseTabCtrl::RefreshTabs() {
    const bool changed = m_arTabs.GetSize() != m_iTabsNum;
    SyncTabInfo();
    if (!m_hWnd) return;
    const auto* state = FindTabCtrlState(this);
    if (state && state->liveLayout) RecalcLayout();
    else OpenMfcRefreshOutlookTabs(this, changed);
}

extern "C" UINT impl__AFX_WM_ON_GET_TAB_TOOLTIP__3IA;
extern "C" void* impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA;

void CMFCBaseTabCtrl::DestroyTabTooltips() {
    if (FindTabCtrlState(this)) {
        auto& state = EnsureTabCtrlState(this);
        state.labelTooltips = nullptr;
        state.labelTooltipIds.clear();
    }
    auto* label = std::exchange(m_labelTooltip, nullptr);
    auto* close = std::exchange(m_closeTooltip, nullptr);
    CTooltipManager::DeleteToolTip(label);
    CTooltipManager::DeleteToolTip(close);
}

BOOL CMFCBaseTabCtrl::EnableCustomToolTips(BOOL enable) {
    if (m_customToolTips == enable) return TRUE;
    m_customToolTips = enable;
    const HWND control = m_hWnd;
    if (const auto* state = FindTabCtrlState(this); state && state->labelTooltips)
        ::SendMessageW(state->labelTooltips, TTM_POP, 0, 0);
    if (control && CWnd::FromHandlePermanent(control) == this) RefreshTabs();
    return TRUE;
}

BOOL CMFCBaseTabCtrl::OnNeedTipText(UINT, NMHDR* header, LRESULT* result) {
    if (!header || header->code != static_cast<UINT>(TTN_GETDISPINFOW)) return FALSE;
    if (m_closeTooltip && header->hwndFrom == m_closeTooltip->GetSafeHwnd()) {
        constexpr UINT closeResource = 16032;   // IDS_AFXBARRES_CLOSEBAR
        CString label;
        auto& text = EnsureTabCtrlState(this).tooltipText;
        text = label.LoadString(closeResource) ? label.GetString() : L"Close";
        reinterpret_cast<NMTTDISPINFOW*>(header)->lpszText = text.data();
        if (result) *result = 0;
        return TRUE;
    }
    const auto* state = FindTabCtrlState(this);
    if (!state || !state->labelTooltips || header->hwndFrom != state->labelTooltips) return FALSE;

    const auto entry = std::find_if(state->tabs.begin(), state->tabs.end(), [header](const auto& tab) {
        return static_cast<UINT_PTR>(tab.id) + 1 == header->idFrom;
    });
    std::wstring text;
    if (entry != state->tabs.end() && m_customToolTips) {
        const HWND control = m_hWnd;
        const HWND parent = ::GetParent(control);
        auto* frame = static_cast<CFrameWnd*>(impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA);
        if (!frame) frame = GetTopLevelFrame();
        const HWND top = frame ? frame->GetSafeHwnd() : nullptr;
        const UINT message = impl__AFX_WM_ON_GET_TAB_TOOLTIP__3IA;
        CMFCTabToolTipInfo info{CString(), this, static_cast<int>(entry - state->tabs.begin())};
        if (parent) ::SendMessageW(parent, message, 0, reinterpret_cast<LPARAM>(&info));
        if (CWnd::FromHandlePermanent(control) != this) return TRUE;
        if (top && top != parent) ::SendMessageW(top, message, 0, reinterpret_cast<LPARAM>(&info));
        if (CWnd::FromHandlePermanent(control) != this) return TRUE;
        text.assign(info.m_strText.GetString(), info.m_strText.GetLength());
    } else if (entry != state->tabs.end()) {
        text = entry->label;
    }
    auto& tooltipText = EnsureTabCtrlState(this).tooltipText;
    tooltipText = std::move(text);
    reinterpret_cast<NMTTDISPINFOW*>(header)->lpszText = tooltipText.data();
    if (result) *result = 0;
    return TRUE;
}

void CMFCBaseTabCtrl::HideSingleTab(BOOL hide) {
    if (m_bHideSingleTab == hide) return;
    m_bHideSingleTab = hide;
    EnsureTabCtrlState(this).hideSingleTab = hide;
    RefreshTabs();
}

void CMFCBaseTabCtrl::SetLocation(int location) {
    m_location = location == LOCATION_TOP ? LOCATION_TOP : LOCATION_BOTTOM;
    EnsureTabCtrlState(this).location = m_location;
    RefreshTabs();
}

void CMFCBaseTabCtrl::AddTab(CWnd* window, const wchar_t* label, UINT image, BOOL detachable) {
    if (!window) AfxThrowInvalidArgException();
    InsertTab(window, label, -1, image, detachable);
}

namespace {
void SetActiveIndex(CMFCBaseTabCtrl& tabs, int& active, int index) {
    active = EnsureTabCtrlState(&tabs).activeTab = index;
}

HWND PageOf(const CMFCBaseTabCtrl& tabs, int index) {
    const auto* page = tabs.GetTabWnd(index);
    const HWND window = page ? page->GetSafeHwnd() : nullptr;
    return window && ::GetParent(window) == tabs.m_hWnd ? window : nullptr;
}
}

BOOL CMFCBaseTabCtrl::InsertTab(CWnd* window, const wchar_t* label, int index, UINT image, BOOL detachable) {
    if (!window || window == this) return FALSE;
    TabCtrlState& state = EnsureTabCtrlState(this);
    if (std::any_of(state.tabs.begin(), state.tabs.end(), [window](const TabEntry& tab) { return tab.window == window; }))
        return FALSE;

    const int count = static_cast<int>(state.tabs.size());
    if (index < 0 || index > count) index = count;
    window = CreateWrapper(window, label, detachable);
    if (!window) return FALSE;
    TabEntry entry;
    entry.window = window;
    entry.image = image;
    entry.detachable = detachable && window->IsKindOf(RUNTIME_CLASS(CDockablePane));
    if (label) {
        entry.label = label;
    } else if (HWND hwnd = window->GetSafeHwnd()) {
        entry.label.resize(::GetWindowTextLengthW(hwnd) + 1);
        entry.label.resize(::GetWindowTextW(hwnd, entry.label.data(), static_cast<int>(entry.label.size())));
    }
    entry.id = m_nNextTabID++;
    state.nextTabId = m_nNextTabID;
    if (!state.displayTabIds.empty()) state.displayTabIds.reserve(count + 1);
    state.tabs.insert(state.tabs.begin() + index, std::move(entry));
    if (!state.displayTabIds.empty())
        state.displayTabIds.insert(state.displayTabIds.begin() + index, state.tabs[index].id);
    m_iTabsNum = count + 1;
    SyncTabInfo();

    // The active position stays, so a tab in front of the active one takes its
    // place when it is inserted right there.
    m_iLastActiveTab = m_iActiveTab;
    const HWND control = m_hWnd;
    if (control && count > 0) {
        const HWND page = PageOf(*this, index);
        if (index == m_iActiveTab) {
            ++m_iLastActiveTab;
            if (const HWND old = PageOf(*this, m_iLastActiveTab); old && m_bHideInactiveWnd) ::ShowWindow(old, SW_HIDE);
            if (page) ::ShowWindow(page, SW_SHOW);
        } else if (page && m_bHideInactiveWnd) {
            ::ShowWindow(page, SW_HIDE);
        }
        if (CWnd::FromHandlePermanent(control) != this) return TRUE;
    }
    OnChangeTabs();
    if (control && CWnd::FromHandlePermanent(control) != this) return TRUE;
    RefreshTabs();
    if (count == 0 && (!control || CWnd::FromHandlePermanent(control) == this)) SetActiveTab(0);
    return TRUE;
}

int CMFCBaseTabCtrl::RemoveTab(int index, BOOL recalcLayout) {
    TabCtrlState& state = EnsureTabCtrlState(this);
    if (index < 0 || index >= static_cast<int>(state.tabs.size())) return FALSE;
    const HWND control = m_hWnd;
    CWnd* page = state.tabs[index].window;
    const HWND window = page ? page->GetSafeHwnd() : nullptr;
    if (m_pInPlaceEdit) CloseTabEditor(false);
    if (!state.displayTabIds.empty()) {
        const auto ordered = std::find(state.displayTabIds.begin(), state.displayTabIds.end(), state.tabs[index].id);
        if (ordered != state.displayTabIds.end()) state.displayTabIds.erase(ordered);
    }
    state.tabs.erase(state.tabs.begin() + index);
    const int count = m_iTabsNum = static_cast<int>(state.tabs.size());
    SyncTabInfo();
    if (m_bAutoDestroyWindow && ::IsWindow(window)) {
        ::DestroyWindow(window);
        if (control && CWnd::FromHandlePermanent(control) != this) return TRUE;
    }
    OnChangeTabs();
    if (control && CWnd::FromHandlePermanent(control) != this) return TRUE;

    const int active = m_iActiveTab;
    if (!recalcLayout) {
        if (index <= active) SetActiveIndex(*this, m_iActiveTab, -1);
        return TRUE;
    }
    if (index == active || active >= count) SetActiveIndex(*this, m_iActiveTab, -1);
    RefreshTabs();
    if (control && CWnd::FromHandlePermanent(control) != this) return TRUE;
    if (active < 0) return TRUE;
    if (index <= active) SetActiveIndex(*this, m_iActiveTab, -1);
    if (count == 0) {
        FireChangeActiveTab(-1);
        return TRUE;
    }

    int next = (std::min)(index, active);
    const int last = index < m_iLastActiveTab ? m_iLastActiveTab - 1 : m_iLastActiveTab;
    if (m_bActivateLastActiveTab && last >= 0) {
        next = last < count ? last : 0;
    } else if (m_bActivateLastVisibleTab && index <= active) {
        impl__GetLastVisibleTab_CMFCBaseTabCtrl__UEAAPEAVCWnd__AEAH_Z(this, next);
    }
    next = (std::clamp)(next, 0, count - 1);
    int visible = -1;
    GetFirstVisibleTab(next, visible);
    if (visible < 0) GetFirstVisibleTab(0, visible);
    SetActiveTab(visible);
    if (visible < 0) SetActiveIndex(*this, m_iActiveTab, -1);
    if (!control || CWnd::FromHandlePermanent(control) == this) FireChangeActiveTab(m_iActiveTab);
    return TRUE;
}

BOOL CMFCBaseTabCtrl::ShowTab(int index, BOOL show, BOOL recalcLayout, BOOL activate) {
    TabCtrlState& state = EnsureTabCtrlState(this);
    if (index < 0 || index >= static_cast<int>(state.tabs.size())) return FALSE;
    if (!state.tabs[index].visible == !show) return TRUE;
    state.tabs[index].visible = show;
    SyncTabInfo();
    const HWND control = m_hWnd;
    if (const HWND page = PageOf(*this, index); page && !show) ::ShowWindow(page, SW_HIDE);
    if (recalcLayout) {
        RefreshTabs();
        if (control && CWnd::FromHandlePermanent(control) != this) return TRUE;
    }

    int next = show ? m_iActiveTab : -1;
    const bool hidesActive = !show && index == m_iActiveTab;
    if (hidesActive) {
        GetFirstVisibleTab(index, next);
        if (next < 0) GetLastVisibleTab(next);
        if (next < 0) SetActiveIndex(*this, m_iActiveTab, -1);
    }
    if (hidesActive || activate) {
        SetActiveTab(next);
        if (!control || CWnd::FromHandlePermanent(control) == this) FireChangeActiveTab(m_iActiveTab);
    }
    return TRUE;
}

// Derived controls with a layout of their own select the tab here.
BOOL CMFCBaseTabCtrl::SetActiveTab(int index) {
    const auto* tab = TabAt(this, index);
    const int next = tab && tab->visible ? index : -1;
    SetActiveIndex(*this, m_iActiveTab, next);
    RefreshTabs();
    return next == index;
}

namespace {
template <class Item>
void MoveTabEntry(std::vector<Item>& entries, int from, int to) {
    const auto first = entries.begin();
    if (from < to) std::rotate(first + from, first + from + 1, first + to + 1);
    else if (from > to) std::rotate(first + to, first + from, first + from + 1);
}
}

std::vector<int> openmfc::detail::mfccore::DisplayedTabIndices(const TabCtrlState& state) {
    std::vector<int> result;
    result.reserve(state.tabs.size());
    if (state.displayTabIds.empty()) {
        for (int i = 0; i < static_cast<int>(state.tabs.size()); ++i) result.push_back(i);
        return result;
    }
    std::unordered_map<int, int> indices;
    indices.reserve(state.tabs.size());
    for (int i = 0; i < static_cast<int>(state.tabs.size()); ++i) indices.emplace(state.tabs[i].id, i);
    for (int id : state.displayTabIds) {
        const auto index = indices.find(id);
        if (index != indices.end()) result.push_back(index->second);
    }
    return result;
}

void CMFCBaseTabCtrl::SetMDITab(BOOL mdi) {
    m_bIsMDITab = mdi;
    if (!mdi) EnsureTabCtrlState(this).displayTabIds.clear();
}

void CMFCBaseTabCtrl::ReorderTabRecords(int from, int to) {
    auto& state = EnsureTabCtrlState(this);
    const int active = m_iActiveTab;
    const int activeId = active >= 0 && active < m_iTabsNum ? state.tabs[active].id : -1;
    MoveTabEntry(state.tabs, from, to);
    SyncTabInfo();
    const auto position = std::find_if(state.tabs.begin(), state.tabs.end(),
        [activeId](const TabEntry& tab) { return tab.id == activeId; });
    const int next = position == state.tabs.end() ? active : static_cast<int>(position - state.tabs.begin());
    if (next == active) return;
    const HWND control = m_hWnd;
    // The page of the active tab stays; only its position is new.
    SetActiveTab(next);
    if (!control || CWnd::FromHandlePermanent(control) == this) FireChangeActiveTab(m_iActiveTab);
}

void CMFCBaseTabCtrl::MoveTab(int from, int to) {
    auto& state = EnsureTabCtrlState(this);
    const int count = static_cast<int>(state.tabs.size());
    if (to == -1) to = count - 1;
    if (from < 0 || from >= count || to < 0 || to >= count) AfxThrowInvalidArgException();
    const HWND control = m_hWnd;
    if (!m_bIsMDITab) {
        if (from == to) return;
        if (m_iActiveTab < 0) AfxThrowInvalidArgException();
        ReorderTabRecords(from, to);
        if (!control || CWnd::FromHandlePermanent(control) == this) RefreshTabs();
        return;
    }
    const auto position = std::find(state.displayTabIds.begin(), state.displayTabIds.end(), state.tabs[from].id);
    if (position != state.displayTabIds.end())
        MoveTabEntry(state.displayTabIds, static_cast<int>(position - state.displayTabIds.begin()), to);
    RefreshTabs();
}

void CMFCBaseTabCtrl::SwapTabs(int first, int second) {
    auto& state = EnsureTabCtrlState(this);
    const int count = static_cast<int>(state.tabs.size());
    if (first >= count || second >= count) return;
    if (first < 0 || second < 0) AfxThrowInvalidArgException();
    if (first == second) return;
    const int firstId = state.tabs[first].id;
    const int secondId = state.tabs[second].id;
    for (int& id : state.displayTabIds) {
        if (id == firstId) id = secondId;
        else if (id == secondId) id = firstId;
    }
    std::swap(state.tabs[first], state.tabs[second]);
    SyncTabInfo();
}

BOOL CMFCBaseTabCtrl::SetTabsOrder(const CArray<int, int>& order) {
    auto& state = EnsureTabCtrlState(this);
    const int count = static_cast<int>(state.tabs.size());
    if (order.GetSize() != count) return FALSE;
    std::vector<bool> used(count);
    std::vector<TabEntry> reordered;
    reordered.reserve(count);
    int active = -1;
    for (int i = 0; i < count; ++i) {
        const int index = order[i];
        if (index < 0 || index >= count) AfxThrowInvalidArgException();
        if (used[index]) return FALSE;
        used[index] = true;
        if (index == state.activeTab) active = i;
        reordered.push_back(state.tabs[index]);
    }
    state.tabs = std::move(reordered);
    state.displayTabIds.clear();
    state.activeTab = m_iActiveTab = active;
    SyncTabInfo();
    return TRUE;
}

int CMFCBaseTabCtrl::GetActiveTab() const {
    const TabCtrlState* state = FindTabCtrlState(this);
    return state ? state->activeTab : -1;
}
CWnd* CMFCBaseTabCtrl::GetTabWnd(int nIndex) const {
    const TabCtrlState* state = FindTabCtrlState(this);
    if (!state) {
        return nullptr;
    }
    if (nIndex < 0 || nIndex >= static_cast<int>(state->tabs.size())) {
        return nullptr;
    }
    return state->tabs[nIndex].window;
}
BOOL CMFCBaseTabCtrl::IsTabDetachable(int nIndex) const {
    const TabCtrlState* state = FindTabCtrlState(this);
    if (!state) {
        return FALSE;
    }
    if (nIndex < 0 || nIndex >= static_cast<int>(state->tabs.size())) {
        return FALSE;
    }
    return state->tabs[nIndex].detachable;
}

CMFCTabInfo* CMFCBaseTabCtrl::GetTabInfo(int index) const {
    return index >= 0 && index < m_arTabs.GetSize() ? static_cast<CMFCTabInfo*>(m_arTabs[index]) : nullptr;
}

// Keep record addresses stable across reorders. Clients can hold a CMFCTabInfo*
// from FindTabInfo while the layout or the active tab changes.
void CMFCBaseTabCtrl::SyncTabInfo() {
    const auto* state = FindTabCtrlState(this);
    if (!state) return;
    const auto count = static_cast<int>(state->tabs.size());
    m_bIsAutoColor = state->autoColor;
    m_arAutoColors.SetSize(state->autoColors.size());
    for (int i = 0; i < m_arAutoColors.GetSize(); ++i) m_arAutoColors[i] = state->autoColors[i];
    if (state->displayTabIds.empty()) {
        m_arTabIndices.RemoveAll();
    } else {
        const auto order = DisplayedTabIndices(*state);
        m_arTabIndices.SetSize(order.size());
        for (int i = 0; i < m_arTabIndices.GetSize(); ++i) m_arTabIndices[i] = order[i];
    }

    for (int i = 0; i < count; ++i) {
        const auto& entry = state->tabs[i];
        auto* info = GetTabInfo(i);
        if (!info || info->m_iTabID != entry.id) {
            int found = i + 1;
            while (found < m_arTabs.GetSize() && GetTabInfo(found)->m_iTabID != entry.id) ++found;
            if (found < m_arTabs.GetSize()) {
                std::swap(m_arTabs[i], m_arTabs[found]);
                info = GetTabInfo(i);
            } else {
                auto fresh = std::make_unique<CMFCTabInfo>(entry.id);
                wchar_t name[64]{};
                if (entry.window && ::GetClassNameW(entry.window->m_hWnd, name, 64))
                    fresh->m_bIsListView = !::lstrcmpiW(name, WC_LISTVIEWW);
                m_arTabs.InsertAt(i, fresh.get());
                info = fresh.release();
            }
        }
        info->m_strText = entry.label.c_str();
        info->m_uiIcon = entry.image;
        info->m_hIcon = entry.customIcon ? entry.customIcon.get() : entry.windowIcon;
        info->m_rect = entry.rect;
        info->m_pWnd = entry.window;
        info->m_nFullWidth = i < static_cast<int>(state->tabNaturalWidths.size())
            ? state->tabNaturalWidths[i] : entry.rect.Width();
        info->m_clrText = entry.textColor;
        info->m_clrBack = entry.backgroundColor;
        info->m_bVisible = entry.visible;
        info->m_bIconOnly = entry.iconOnly;
        info->m_bAlwaysShowToolTip = entry.tooltipAlways;
        info->m_bIsDetachable = entry.detachable;
    }
    while (m_arTabs.GetSize() > count) {
        delete GetTabInfo(count);
        m_arTabs.RemoveAt(count);
    }
}

BOOL CMFCBaseTabCtrl::OnSetAccData(long child) {
    m_AccData = CAccessibilityData{};
    if (child <= 0) return FALSE;
    const auto* entry = TabAt(this, child - 1);
    if (!entry || !AccessibleTab(*entry)) return FALSE;
    return openmfc::detail::Virtual<183>(impl__SetACCData_CMFCBaseTabCtrl__MEAAHPEAVCMFCTabInfo__AEAVCAccessibilityData__H_Z)(
        this, GetTabInfo(child - 1), m_AccData, child - 1 == GetActiveTab());
}

namespace {
BOOL SendTabChange(CMFCBaseTabCtrl* tabs, UINT message, int index, BOOL vetoable) {
    const HWND control = tabs->GetSafeHwnd();
    const HWND parent = control ? ::GetParent(control) : nullptr;
    if (!parent || !message) return FALSE;
    const auto* frame = tabs->GetParentFrame();
    const HWND target = frame ? frame->GetSafeHwnd() : nullptr;
    const LPARAM data = reinterpret_cast<LPARAM>(tabs);
    if (::SendMessageW(parent, message, index, data) && vetoable) return TRUE;
    if (CWnd::FromHandlePermanent(control) != tabs) return TRUE;
    return target && parent != target && ::SendMessageW(target, message, index, data);
}
}

BOOL CMFCBaseTabCtrl::FireChangingActiveTab(int index) {
    return SendTabChange(this, impl__AFX_WM_CHANGING_ACTIVE_TAB__3IA, index, TRUE);
}

void CMFCBaseTabCtrl::FireChangeActiveTab(int index) {
    const HWND control = m_hWnd;
    SendTabChange(this, impl__AFX_WM_CHANGE_ACTIVE_TAB__3IA, index, FALSE);
    if (control && CWnd::FromHandlePermanent(control) != this) return;
    m_bSetActiveTabFired = TRUE;
    if (index >= 0 && index < GetTabsCount() && OnSetAccData(index + 1) && control)
        ::NotifyWinEvent(EVENT_OBJECT_SELECTION, control, OBJID_CLIENT, index + 1);
}

void CMFCBaseTabCtrl::InitializeTabWindow() {
    auto* parent = m_hWnd ? static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(m_hWnd))) : nullptr;
    m_bEnableWrapping = parent && parent->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane));
    if (m_hWnd && !m_pDropTarget) m_DropTarget.Register(this);
}

void CMFCBaseTabCtrl::DestroyTabWindow() {
    m_DropTarget.Revoke();
    DestroyTabRecords(FALSE);
}

void CMFCBaseTabCtrl::DestroyTabRecords(BOOL refresh) {
    const HWND control = m_hWnd;
    CloseTabEditor(false);
    DestroyTabTooltips();
    std::vector<HWND> pages;
    if (m_bAutoDestroyWindow && control) {
        for (int i = GetTabsCount() - 1; i >= 0; --i) {
            auto* page = GetTabWnd(i);
            const HWND child = page ? page->GetSafeHwnd() : nullptr;
            if (child && ::GetParent(child) == control) pages.push_back(child);
        }
    }
    m_iActiveTab = m_iHighlighted = m_iPressed = -1;
    m_iTabsNum = 0;
    if (FindTabCtrlState(this)) {
        auto& state = EnsureTabCtrlState(this);
        state.activeTab = state.revealTabId = state.closePressedTabId = -1;
        state.tabs.clear();
        state.tabNaturalWidths.clear();
        state.displayTabIds.clear();
        if (!refresh) state.liveLayout = false;
    }
    for (int i = 0; i < m_arTabs.GetSize(); ++i) delete GetTabInfo(i);
    m_arTabs.RemoveAll();
    m_arTabIndices.RemoveAll();
    for (auto child : pages)
        if (::IsWindow(child) && ::GetParent(child) == control) ::DestroyWindow(child);
    if (refresh && (!control || CWnd::FromHandlePermanent(control) == this)) {
        m_nNextTabID = 1;
        OnChangeTabs();
        if (control && CWnd::FromHandlePermanent(control) != this) return;
        RefreshTabs();
        FireChangeActiveTab(-1);
    }
}

CWnd* CMFCBaseTabCtrl::CreateWrapper(CWnd* window, const wchar_t* text, BOOL detachable) {
    if (!window || !detachable || !m_bEnableWrapping || window->IsKindOf(RUNTIME_CLASS(CDockablePane)))
        return window;
    std::unique_ptr<CObject> object(m_pDockingBarWrapperRTC ? m_pDockingBarWrapperRTC->CreateObject() :
        static_cast<CObject*>(impl__CreateObject_CDockablePaneAdapter__SAPEAVCObject__XZ()));
    if (!object || !object->IsKindOf(impl__GetThisClass_CDockablePaneAdapter__SAPEAUCRuntimeClass__XZ()))
        return nullptr;
    auto* pane = static_cast<CDockablePane*>(object.get());
    const RECT initial{30, 30, 180, 180};
    const DWORD style = WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
    if (!openmfc::detail::Virtual<203>(impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__AEBUtagRECT__HIKKKPEAUCCreateContext___Z)(
            pane, text ? text : L"", this, initial, TRUE, ::GetDlgCtrlID(window->m_hWnd),
            style, CBRS_FLOAT_MULTI, 0xf, nullptr) ||
        !openmfc::detail::Virtual<234>(impl__SetWrappedWnd_CDockablePaneAdapter__UEAAHPEAVCWnd___Z)(pane, window)) return nullptr;
    object.release();
    return pane;
}

BOOL CMFCBaseTabCtrl::DetachTab(int method, int index, BOOL hide) {
    if (index == -1) index = GetActiveTab();
    if (!IsTabDetachable(index)) return FALSE;
    auto* page = GetTabWnd(index);
    if (!page || !page->IsKindOf(RUNTIME_CLASS(CDockablePane))) return FALSE;
    auto* parent = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(m_hWnd)));
    if (parent && parent->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) {
        m_bReadyToDetach = FALSE;
        return openmfc::detail::mfccore::DetachGroupTab(static_cast<CBaseTabbedPane&>(*parent), index, method, hide);
    }
    auto* pane = static_cast<CDockablePane*>(page);
    CRect bounds;
    if (!::GetWindowRect(pane->m_hWnd, bounds)) return FALSE;
    if (m_bReadyToDetach) {
        POINT cursor{};
        if (::GetCursorPos(&cursor)) bounds.OffsetRect(cursor.x - bounds.left - m_nOffsetFromTabLeft,
                                                      cursor.y - bounds.top);
    }
    const HWND control = m_hWnd;
    const HWND child = page->m_hWnd;
    if (!pane->FloatPaneWindow(*static_cast<const RECT*>(bounds), method, !hide)) return FALSE;
    if (CWnd::FromHandlePermanent(control) == this) {
        if (GetTabWnd(index) == page) RemoveTab(index);
        m_bReadyToDetach = FALSE;
    }
    if (hide && ::IsWindow(child)) ::ShowWindow(child, SW_HIDE);
    return TRUE;
}

void CMFCBaseTabCtrl::EnterDragMode() {
    m_bReadyToDetach = TRUE;
    m_iTabBeforeDrag = GetActiveTab();
    const auto* tab = TabAt(this, m_iTabBeforeDrag);
    if (!tab) return;
    m_ptHot = tab->rect.CenterPoint();
    POINT pt{};
    if (m_hWnd && ::GetCursorPos(&pt) && ::ScreenToClient(m_hWnd, &pt) && ::PtInRect(tab->rect, pt))
        m_ptHot = CPoint(pt.x, pt.y);
    m_nOffsetFromTabLeft = m_ptHot.x - tab->rect.left;
}

void CMFCBaseTabCtrl::HandleTabMouse(UINT message, UINT flags, CPoint point) {
    const auto* state = FindTabCtrlState(this);
    if (!state) return;
    const HWND control = m_hWnd;
    const auto alive = [&] { return CWnd::FromHandlePermanent(control) == this; };
    if (m_pInPlaceEdit) {
        // The control has the capture while a label is edited: clicks in the
        // edit box belong to it, others end the editing.
        const HWND editor = m_pInPlaceEdit->m_hWnd;
        POINT inside{point.x, point.y};
        ::MapWindowPoints(control, editor, &inside, 1);
        RECT bounds{};
        if (::GetClientRect(editor, &bounds) && ::PtInRect(&bounds, inside)) {
            ::SendMessageW(editor, message, flags, MAKELPARAM(inside.x, inside.y));
            return;
        }
        if (message == WM_MOUSEMOVE) return;
        CloseTabEditor(true);
        return;
    }
    const auto hitTest = [&] {
        CPoint position = point;
        return openmfc::detail::Virtual<136>(impl__GetTabFromPoint_CMFCBaseTabCtrl__UEBAHAEAVCPoint___Z)(this, position);
    };
    const int hit = hitTest();
    if (message == WM_MOUSEMOVE) {
        if (hit != m_iHighlighted) {
            m_iHighlighted = hit;
            if (m_bHighLightTabs) ::InvalidateRect(control, nullptr, FALSE);
        }
        if (!m_bReadyToDetach || !(flags & MK_LBUTTON) || ::GetCapture() != control) return;
        const int active = m_iActiveTab;
        if (hit >= 0 && hit != active && m_bEnableTabSwap) {
            SwapTabs(hit, active);
            RefreshTabs();
            if (alive()) SetActiveTab(hit);
        } else if (hit < 0 && IsTabDetachable(active) && !::PtInRect(state->strip, point)) {
            m_iPressed = -1;
            DetachTab(1 /* DM_MOUSE */, active, FALSE);
        }
        return;
    }
    if (message == WM_LBUTTONUP) {
        const int pressed = std::exchange(m_iPressed, -1);
        const bool dragging = std::exchange(m_bReadyToDetach, FALSE) && pressed < 0;
        if (dragging) m_iHighlighted = -1;
        if (::GetCapture() == control) ::ReleaseCapture();
        if (!alive()) return;
        if (pressed >= 0) {
            if (pressed != hit || pressed == m_iActiveTab) {
                openmfc::detail::tabs::RepaintNow(control);
                return;
            }
            m_iHighlighted = -1;
            m_iLastActiveTab = m_iActiveTab;
            m_bSetActiveTabByMouseClick = TRUE;
            SetActiveTab(pressed);
            if (!alive()) return;
            FireChangeActiveTab(m_iActiveTab);
            if (!alive()) return;
            m_bSetActiveTabByMouseClick = FALSE;
            openmfc::detail::tabs::RepaintNow(control);
        } else if (m_iTabBeforeDrag != m_iActiveTab) {
            if (const HWND parent = ::GetParent(control))
                ::SendMessageW(parent, impl__AFX_WM_ON_MOVE_TAB__3IA, m_iTabBeforeDrag, m_iActiveTab);
        }
        return;
    }
    if (message == WM_LBUTTONDOWN) {
        if (hit < 0) {
            m_iHighlighted = -1;
            return;
        }
        const bool release = ActivateOnBtnUp();
        m_bWindowPosChanged = FALSE;
        if (release) {
            m_iPressed = m_iHighlighted = hit;
            if (hit != m_iActiveTab) openmfc::detail::tabs::RepaintNow(control);
            if (!alive()) return;
        } else if (hit != m_iActiveTab) {
            m_iLastActiveTab = m_iActiveTab;
            m_bSetActiveTabByMouseClick = TRUE;
            m_bWindowPosChanged = FALSE;
            const BOOL activated = SetActiveTab(hit);
            if (!alive()) return;
            m_bSetActiveTabByMouseClick = FALSE;
            m_iHighlighted = -1;
            if (!activated) return;
        }
        // The layout can move the tab away from the cursor.
        if (hitTest() != hit || (!release && m_bWindowPosChanged)) return;
        ::SetCapture(control);
        EnterDragMode();
        m_ptHot = point;
        return;
    }
    if (message == WM_RBUTTONDOWN && m_bActivateTabOnRightClick && hit >= 0) SetActiveTab(hit);
}
