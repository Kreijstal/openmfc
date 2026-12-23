// CMFCRibbonCmdUI — OpenMFC implementation.
// Sources: global_cmfcribboncmdui.cpp

#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCRibbonCmdUISupport.h"
#include "detail/RibbonElementSideState.h"
#include "detail/ClassTables.h"

namespace rs = openmfc::ribbon_side;

// Retail x64 element fields and virtual slots are shared by mfc140/mfc140u.
// Use the native object passed by the client: the provisional public ribbon
// declarations do not yet model the full CMFCRibbonBaseElement ABI.
#include <cstring>
namespace {
template<class T> T Read(const void* object, size_t offset) {
    T value; std::memcpy(&value, static_cast<const char*>(object)+offset, sizeof(value)); return value;
}
template<class T> void Write(void* object, size_t offset, T value) {
    std::memcpy(static_cast<char*>(object)+offset, &value, sizeof(value));
}
template<class T> T Virtual(void* object, size_t slot) {
    return reinterpret_cast<T>(Read<void* const*>(object,0)[slot]);
}
void Redraw(S_Cmfcribboncmdui* ui) {
    auto* item = static_cast<CMFCRibbonBaseElement*>(ui->m_pUpdated);
    auto* window = static_cast<CWnd*>(ui->m_pOther);
    if (!window || !window->GetSafeHwnd()) {
        rs::CallRedraw(item);
        return;
    }
    const auto rect = rs::IsOwnObject(item) ? rs::Rect(item) : Read<RECT>(item, 0xc8);
    if (!::IsRectEmpty(&rect))
        ::RedrawWindow(window->GetSafeHwnd(), &rect, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE);
}
using Query=BOOL (MS_ABI*)(const void*);
using Notify=void (MS_ABI*)(void*,BOOL);
}
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();

// Symbol: ?Enable@CMFCRibbonCmdUI@@UEAAXH@Z
extern "C" void MS_ABI impl__Enable_CMFCRibbonCmdUI__UEAAXH_Z(void* pThis, int bOn) {
    auto* ui = static_cast<S_Cmfcribboncmdui*>(pThis);
    if (!ui || !ui->m_pUpdated) return;
    ui->m_bEnableChanged = TRUE;
    const BOOL disabled = !bOn;
    auto* item = static_cast<CMFCRibbonBaseElement*>(ui->m_pUpdated);
    if (rs::IsOwnObject(item)) {
        auto& flags = rs::State(item);
        if (flags.bIsDisabled == disabled) return;
        flags.bIsDisabled = disabled;
        if (disabled) flags.bIsPressed = FALSE;
    } else {
        if (Virtual<Query>(item, 57)(item) == disabled) return;
        Write<BOOL>(item, 0x148, disabled);
        Virtual<Notify>(item, 144)(item, !!bOn);
    }
    Redraw(ui);
}
// Symbol: ?SetCheck@CMFCRibbonCmdUI@@UEAAXH@Z
extern "C" void MS_ABI impl__SetCheck_CMFCRibbonCmdUI__UEAAXH_Z(void* pThis, int nCheck) {
    auto* ui = static_cast<S_Cmfcribboncmdui*>(pThis);
    if (!ui || !ui->m_pUpdated) return;
    auto* item = static_cast<CMFCRibbonBaseElement*>(ui->m_pUpdated);
    if (rs::IsOwnObject(item)) {
        auto& flags = rs::State(item);
        if (flags.bIsChecked == nCheck) return;
        flags.bIsChecked = nCheck;
    } else {
        if (Virtual<Query>(item, 58)(item) == nCheck) return;
        Write<BOOL>(item, 0x14c, nCheck);
        Virtual<Notify>(item, 145)(item, nCheck);
    }
    Redraw(ui);
}
// Symbol: ?SetRadio@CMFCRibbonCmdUI@@UEAAXH@Z
extern "C" void MS_ABI impl__SetRadio_CMFCRibbonCmdUI__UEAAXH_Z(void* pThis, int bOn) {
    auto* ui = static_cast<S_Cmfcribboncmdui*>(pThis);
    if (!ui || !ui->m_pUpdated) return;
    if (rs::IsOwnObject(ui->m_pUpdated)) rs::State(rs::Element(ui->m_pUpdated)).bIsRadio = !!bOn;
    else Write<BOOL>(ui->m_pUpdated, 0x150, bOn);
    Virtual<Notify>(ui, 1)(ui, !!bOn);
}
// Symbol: ?SetText@CMFCRibbonCmdUI@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetText_CMFCRibbonCmdUI__UEAAXPEB_W_Z(void* pThis, const wchar_t* lpszText) {
    if (!lpszText) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    auto* ui = static_cast<S_Cmfcribboncmdui*>(pThis);
    if (!ui || !ui->m_pUpdated) return;
    auto* item = static_cast<CMFCRibbonBaseElement*>(ui->m_pUpdated);
    if (rs::IsOwnObject(item)) {
        if (item->GetText() == lpszText) return;
        item->SetText(lpszText);
    } else {
        if (!::lstrcmpW(Read<const wchar_t*>(item, 0xa0), lpszText)) return;
        using SetText = void (MS_ABI*)(void*, const wchar_t*);
        Virtual<SetText>(item, 47)(item, lpszText);
    }
    Redraw(ui);
}
// Symbol: ??0CMFCRibbonCmdUI@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonCmdUI__QEAA_XZ(void* pThis)
{
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonCmdUI);
    S_Cmfcribboncmdui* p = static_cast<S_Cmfcribboncmdui*>(pThis);
    p->vfptr             = reinterpret_cast<void*>(const_cast<void**>(&g_CMFCRibbonCmdUI_vtbl[0]));
    p->m_nID             = 0;
    p->m_nIndex          = 0;
    p->m_pMenu           = nullptr;
    p->m_pSubMenu        = nullptr;
    p->m_pParentMenu     = nullptr;
    p->m_nIndexMax       = 0;
    p->m_bEnableChanged  = FALSE;
    p->m_bContinueRouting= FALSE;
    p->m_pOther          = nullptr;
    p->m_pUpdated        = nullptr;   // CMFCRibbonCmdUI() { m_pUpdated = NULL; }
    return pThis;
}

// CMFCRibbonCmdUI's MSVC-layout vtable: defined here, next to the
// implementations it points at.
extern void* const g_CMFCRibbonCmdUI_vtbl[4] = {
    reinterpret_cast<void*>(&vt_Enable_Cmfcribboncmdui),
    reinterpret_cast<void*>(&vt_SetCheck_Cmfcribboncmdui),
    reinterpret_cast<void*>(&vt_SetRadio_Cmfcribboncmdui),
    reinterpret_cast<void*>(&vt_SetText_Cmfcribboncmdui),
};
