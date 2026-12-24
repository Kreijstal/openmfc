// Makes a docking pane of any window.
#define OPENMFC_APPCORE_IMPL
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/ClassTables.h"
#include "detail/SettingsStore.h"

#include <new>

extern "C" void MS_ABI impl__OnSize_CBasePane__IEAAXIHH_Z(CBasePane* pThis, unsigned int nType, int cx, int cy);
extern "C" CString* MS_ABI impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
    CString* pRet, const wchar_t* lpszPostFix, const wchar_t* lpszProfileName);
extern "C" CSettingsStore& MS_ABI impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(
    void* pThis, int bAdmin, int bReadOnly);
extern "C" int MS_ABI impl__GetDlgCtrlID_CWnd__QEBAHXZ(const CWnd* pThis);
extern "C" void MS_ABI impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CWnd* pThis, CString* pString);
extern "C" int MS_ABI impl__LoadState_CDockablePane__UEAAHPEB_WHI_Z(
    CDockablePane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID);
extern "C" int MS_ABI impl__SaveState_CDockablePane__UEAAHPEB_WHI_Z(
    CDockablePane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDockablePaneAdapter__SAPEAUCRuntimeClass__XZ();
extern "C" void* MS_ABI impl___0CDockablePaneAdapter__QEAA_XZ(void* pThis);

namespace {
constexpr size_t publicPaneSize = 1248;   // CDockablePane of afxdockablepane.h
constexpr wchar_t titleValue[] = L"BarName";
constexpr UINT noId = static_cast<UINT>(-1);

class DockablePaneAdapter : public CDockablePane {
public:
    BYTE m_restOfPane[publicPaneSize - sizeof(CDockablePane)]{};
    CRect m_rectInitial{30, 30, 180, 180};
    DWORD m_dwEnabledAlignmentInitial = CBRS_ALIGN_ANY;
    CWnd* m_pWnd = nullptr;
};
static_assert(sizeof(DockablePaneAdapter) == 1280);

DockablePaneAdapter& Adapter(void* pane) { return *static_cast<DockablePaneAdapter*>(pane); }

// Has the layout of CSettingsStoreSP.
struct StoreOwner {
    CSettingsStore* store = nullptr;
    DWORD_PTR userData = 0;

    ~StoreOwner() { delete store; }
    CSettingsStore& Create(BOOL readOnly) {
        return impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(this, FALSE, readOnly);
    }
};

CString StateSection(const CWnd& pane, const wchar_t* profile, int index, UINT id) {
    CString section;
    impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
        &section, L"Panes", profile);
    if (index == -1) index = impl__GetDlgCtrlID_CWnd__QEBAHXZ(&pane);
    CString name;
    if (id == noId) name.Format(L"DockablePaneAdapter-%d", index);
    else name.Format(L"DockablePaneAdapter-%d%x", index, id);
    section += name;
    return section;
}
}

namespace openmfc { namespace detail {
CWnd* UnwrapTabWindow(CWnd* window) {
    if (window && window->IsKindOf(impl__GetThisClass_CDockablePaneAdapter__SAPEAUCRuntimeClass__XZ()))
        return static_cast<DockablePaneAdapter*>(window)->m_pWnd;
    return window;
}
} }

// Symbol: ??0CDockablePaneAdapter@@QEAA@XZ
extern "C" void* MS_ABI impl___0CDockablePaneAdapter__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CDockablePaneAdapter);
    return ::new (pThis) DockablePaneAdapter;
}
// Symbol: ??1CDockablePaneAdapter@@UEAA@XZ
extern "C" void MS_ABI impl___1CDockablePaneAdapter__UEAA_XZ(void* pThis) {
    Adapter(pThis).DockablePaneAdapter::~DockablePaneAdapter();
}
// Symbol: ?CreateObject@CDockablePaneAdapter@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CDockablePaneAdapter__SAPEAVCObject__XZ() {
    return impl___0CDockablePaneAdapter__QEAA_XZ(::operator new(sizeof(DockablePaneAdapter)));
}

// Symbol: ?LoadState@CDockablePaneAdapter@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__LoadState_CDockablePaneAdapter__UEAAHPEB_WHI_Z(
    void* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID) {
    auto& pane = Adapter(pThis);
    {
        StoreOwner owner;
        auto& store = owner.Create(TRUE);
        if (!store.Open(StateSection(pane, lpszProfileName, nIndex, uiID))) return FALSE;
        CString title;
        if (store.Read(titleValue, title) && !title.IsEmpty()) pane.SetWindowText(title);
    }
    return impl__LoadState_CDockablePane__UEAAHPEB_WHI_Z(&pane, lpszProfileName, nIndex, uiID);
}

// Symbol: ?OnSize@CDockablePaneAdapter@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CDockablePaneAdapter__IEAAXIHH_Z(
    void* pThis, unsigned int nType, int cx, int cy) {
    auto& pane = Adapter(pThis);
    impl__OnSize_CBasePane__IEAAXIHH_Z(&pane, nType, cx, cy);
    if (pane.m_pWnd && pane.m_pWnd->m_hWnd)
        ::SetWindowPos(pane.m_pWnd->m_hWnd, nullptr, 0, 0, cx, cy, SWP_NOZORDER | SWP_NOACTIVATE);
}

// Symbol: ?SaveState@CDockablePaneAdapter@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__SaveState_CDockablePaneAdapter__UEAAHPEB_WHI_Z(
    void* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID) {
    auto& pane = Adapter(pThis);
    if (!pane.m_hWnd) AfxThrowInvalidArgException();   // it has neither a number nor a title
    {
        StoreOwner owner;
        auto& store = owner.Create(FALSE);
        if (!store.CreateKey(StateSection(pane, lpszProfileName, nIndex, uiID))) return FALSE;
        CString title;
        impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(&pane, &title);
        store.Write(titleValue, title.GetString());
    }
    return impl__SaveState_CDockablePane__UEAAHPEB_WHI_Z(&pane, lpszProfileName, nIndex, uiID);
}

// Symbol: ?SetWrappedWnd@CDockablePaneAdapter@@UEAAHPEAVCWnd@@@Z
extern "C" int MS_ABI impl__SetWrappedWnd_CDockablePaneAdapter__UEAAHPEAVCWnd___Z(
    void* pThis, void* pWnd) {
    auto* window = static_cast<CWnd*>(pWnd);
    if (!window) return FALSE;
    auto& pane = Adapter(pThis);
    pane.m_pWnd = window;
    if (window->m_hWnd) ::SetParent(window->m_hWnd, pane.m_hWnd);
    return TRUE;
}
