// CMFCRibbonRichEditCtrl — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RibbonContainerSupport.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd*);
extern "C" int MS_ABI impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(CWnd*, MSG*);
extern "C" void MS_ABI impl__SetSel_CRichEditCtrl__QEAAXJJ_Z(CRichEditCtrl*, long, long);
extern "C" void MS_ABI impl__SetWindowTextW_CWnd__QEAAXPEB_W_Z(CWnd*, const wchar_t*);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
extern "C" CWnd* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd*);
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
extern "C" CFrameWnd* MS_ABI impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(const CWnd*);
extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(CMFCRibbonBaseElement*, int);
extern "C" void MS_ABI impl__SetEditText_CMFCRibbonEdit__QEAAXV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void*, const CString*);
extern "C" int MS_ABI impl__ProcessClipboardAccelerators_CMFCRibbonRichEditCtrl__IEAAHI_Z(void*, unsigned int);
extern "C" void MS_ABI impl__FillAlpha_CDrawingManager__QEAAXAEBVCRect__E_Z(void*, const CRect*, unsigned char);
extern "C" void* MS_ABI impl___0CDrawingManager__QEAA_AEAVCDC___Z(void*, void*);

namespace {
// SetEditText consumes the hidden pointer to its by-value CString (RVA 0xfb280).
void SetOwnerText(CMFCRibbonEdit* edit, const CString& text) {
    alignas(CString) unsigned char storage[sizeof(CString)];
    auto* value = new (storage) CString(text);
    impl__SetEditText_CMFCRibbonEdit__QEAAXV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(edit, value);
}
static_assert(offsetof(CMFCRibbonEdit, m_strEdit) == 0x298);
static_assert(offsetof(CMFCRibbonEdit, m_bIsEditFocused) == 0x290);
static_assert(offsetof(CMFCRibbonEdit, m_bNotifyCommand) == 0x294);
static_assert(offsetof(CMFCRibbonEdit, m_bHasDropDownList) == 0x288);
static_assert(offsetof(CMFCRibbonBaseElement, m_bIsFocused) == 0x140);
static_assert(offsetof(CMFCRibbonPanel, m_bIsHighlighted) == 0xa8);
static_assert(offsetof(CMFCRibbonBar, m_bQuickAccessToolbarOnTop) == 0x434);
static_assert(offsetof(CMFCRibbonBar, m_bIsTransparentCaption) == 0x448);
static_assert(offsetof(CMFCRibbonBar, m_bReplaceFrameCaption) == 0x468);
}

extern "C" void* MS_ABI impl___0CWnd__QEAA_XZ(void* pThis);
extern "C" void* MS_ABI impl___0__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CRichEditCtrl__UEAA_XZ(void* pThis);

class CMFCRibbonRichEditCtrl;
extern "C" void MS_ABI impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(CWnd* pThis, void* pOldWnd);
extern "C" void MS_ABI impl__OnSetFocus_CMFCRibbonEdit__UEAAXH_Z(void* pThis, int bSet);
extern "C" void MS_ABI impl__Redraw_CMFCRibbonEdit__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CWnd* pThis, CString* rString);
extern "C" CWnd* MS_ABI impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(const CMFCRibbonBaseElement* pThis);
extern "C" CMFCRibbonBar* MS_ABI impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(
    const CMFCRibbonBaseElement* pThis);
extern "C" void MS_ABI impl__OnEditContextMenu_CMFCRibbonBar__UEAAXPEAVCMFCRibbonRichEditCtrl__VCPoint___Z(
    CMFCRibbonBar* pThis, CMFCRibbonRichEditCtrl* pEdit, CPoint point);
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;

// Symbol: ??0CMFCRibbonRichEditCtrl@@QEAA@AEAVCMFCRibbonEdit@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonRichEditCtrl__QEAA_AEAVCMFCRibbonEdit___Z(void* pThis, void* pEdit) {
    // Retail mfc140u RVA 0xfca40.
    impl___0CWnd__QEAA_XZ(pThis);
    auto* layout = reinterpret_cast<CMFCRibbonRichEditCtrl*>(pThis);
    layout->m_edit = static_cast<CMFCRibbonEdit*>(pEdit);
    layout->m_bTracked = FALSE;
    layout->m_bIsHighlighted = FALSE;
    layout->m_bIsContextMenu = FALSE;
    impl___0__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAA_XZ(
        &layout->m_strOldText);
    *static_cast<void* const**>(pThis)=g_retailVft_CMFCRibbonRichEditCtrl;
    return pThis;
}

// Symbol: ??1CMFCRibbonRichEditCtrl@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonRichEditCtrl__UEAA_XZ(void* pThis) {
    *static_cast<void* const**>(pThis)=g_retailVft_CMFCRibbonRichEditCtrl;
    // Retail mfc140u RVA 0xfcb00.
    auto* layout = reinterpret_cast<CMFCRibbonRichEditCtrl*>(pThis);
    impl___1__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAA_XZ(
        &layout->m_strOldText);
    impl___1CRichEditCtrl__UEAA_XZ(pThis);
}

// Retail mfc140u RVA 0xfd150.
// Symbol: ?OnChange@CMFCRibbonRichEditCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnChange_CMFCRibbonRichEditCtrl__IEAAXXZ(void* pThis) {
    auto* ctrl = static_cast<CMFCRibbonRichEditCtrl*>(pThis);
    CString text;
    impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(ctrl, &text);
    ctrl->m_edit->m_strEdit = text;
    SetOwnerText(ctrl->m_edit, text);
}

// Retail RVA 0xfd5a0 (mfc140u):
//     if (CMFCPopupMenu::m_pActivePopupMenu != NULL) return;     // 0x1803be288
//     CMFCRibbonBar* pRibbonBar = m_edit.GetTopLevelRibbonBar(); // 0x10140
//     if (pRibbonBar == NULL) return;
//     m_bIsContextMenu = TRUE;                                   // +0xf8
//     pRibbonBar->OnEditContextMenu(this, point);                // bar vtable +0x6a0
//     m_bIsContextMenu = FALSE;
// Slot +0x6a0 of the CMFCRibbonBar vftable (0x2fee78) is
// ?OnEditContextMenu@CMFCRibbonBar@@UEAAXPEAVCMFCRibbonRichEditCtrl@@VCPoint@@@Z;
// OpenMFC's CMFCRibbonBar does not declare that virtual, so the exported thunk
// is called directly (an override in a CMFCRibbonBar subclass is not reached).
// Symbol: ?OnContextMenu@CMFCRibbonRichEditCtrl@@IEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnContextMenu_CMFCRibbonRichEditCtrl__IEAAXPEAVCWnd__VCPoint___Z(
    void* pThis, void* /*pWnd*/, long long point) {
    if (impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA != nullptr) return;
    auto* layout = reinterpret_cast<CMFCRibbonRichEditCtrl*>(pThis);
    CMFCRibbonBar* pRibbonBar = impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(
        static_cast<const CMFCRibbonBaseElement*>(layout->m_edit));
    if (pRibbonBar == nullptr) return;
    layout->m_bIsContextMenu = TRUE;
    CPoint pt(static_cast<int>(static_cast<unsigned int>(static_cast<unsigned long long>(point) & 0xffffffffu)),
              static_cast<int>(static_cast<unsigned int>(static_cast<unsigned long long>(point) >> 32)));
    openmfc::ribbon::Slot<decltype(&impl__OnEditContextMenu_CMFCRibbonBar__UEAAXPEAVCMFCRibbonRichEditCtrl__VCPoint___Z)>(pRibbonBar,0x6a0)(pRibbonBar, reinterpret_cast<CMFCRibbonRichEditCtrl*>(pThis), pt);
    layout->m_bIsContextMenu = FALSE;
}

// Retail mfc140u RVA 0xfd270.
// Symbol: ?OnKillFocus@CMFCRibbonRichEditCtrl@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnKillFocus_CMFCRibbonRichEditCtrl__IEAAXPEAVCWnd___Z(
    void* pThis, void* pNewWnd) {
    (void)pNewWnd;
    auto* ctrl = static_cast<CMFCRibbonRichEditCtrl*>(pThis);
    impl__Default_CWnd__IEAA_JXZ(ctrl);
    ctrl->m_edit->m_bIsEditFocused = FALSE;
    openmfc::ribbon::Call<void>(ctrl->m_edit, 0x380);
    impl__SetSel_CRichEditCtrl__QEAAXJJ_Z(ctrl, 0, 0);
    ::RedrawWindow(ctrl->m_hWnd, nullptr, nullptr, 0x105);
    impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(ctrl, &ctrl->m_strOldText);
    ctrl->m_edit->m_strEdit = ctrl->m_strOldText;
    if (ctrl->m_edit->m_bNotifyCommand) {
        impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(ctrl->m_edit, TRUE);
        ctrl->m_edit->m_bNotifyCommand = TRUE;
    }
    openmfc::ribbon::Call<void>(ctrl->m_edit, 0x458, FALSE);
}

// Retail RVA 0xfd510 (mfc140u):
//     if (m_edit.GetParentWnd() != NULL)                          // owner vtable +0x158
//         ::SendMessage(m_edit.GetParentWnd()->GetSafeHwnd(), WM_MOUSELEAVE, 0, 0);
//     if (m_bIsHighlighted) {                                     // +0xf4
//         m_bIsHighlighted = FALSE;
//         ::RedrawWindow(m_hWnd, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME);
//     }
//     m_bTracked = FALSE;                                         // +0xf0
// Slot +0x158 of the CMFCRibbonEdit vftable (0x3051a8) is
// ?GetParentWnd@CMFCRibbonBaseElement@@UEBAPEAVCWnd@@XZ; the owner carries an
// OpenMFC vtable, so the thunk is called directly (twice, as retail does).
// Symbol: ?OnMouseLeave@CMFCRibbonRichEditCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnMouseLeave_CMFCRibbonRichEditCtrl__IEAAXXZ(void* pThis) {
    auto* layout = reinterpret_cast<CMFCRibbonRichEditCtrl*>(pThis);
    const auto* pEdit = static_cast<const CMFCRibbonBaseElement*>(layout->m_edit);
    if ((openmfc::ribbon::IsCompactElement(pEdit)?impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(pEdit):openmfc::ribbon::Slot<decltype(&impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ)>(pEdit,0x158)(pEdit)) != nullptr) {
        CWnd* pParent = (openmfc::ribbon::IsCompactElement(pEdit)?impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(pEdit):openmfc::ribbon::Slot<decltype(&impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ)>(pEdit,0x158)(pEdit));
        ::SendMessageW(pParent->m_hWnd, WM_MOUSELEAVE, 0, 0);
    }
    if (layout->m_bIsHighlighted) {
        layout->m_bIsHighlighted = FALSE;
        ::RedrawWindow(reinterpret_cast<CWnd*>(pThis)->m_hWnd, nullptr, nullptr,
                       RDW_INVALIDATE | RDW_ERASE | RDW_FRAME);
    }
    layout->m_bTracked = FALSE;
}

// Retail mfc140u RVA 0xfd350.
// Symbol: ?OnPaint@CMFCRibbonRichEditCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCRibbonRichEditCtrl__IEAAXXZ(void* pThis) {
    using openmfc::ribbon::Call;
    auto* ctrl = static_cast<CMFCRibbonRichEditCtrl*>(pThis);
    CRect rect;
    ::GetClientRect(ctrl->m_hWnd, reinterpret_cast<RECT*>(&rect));
    auto* panel = Call<CMFCRibbonPanel*>(ctrl->m_edit, 0x270);
    auto* manager = CMFCVisualManager::GetInstance();
    using Background = COLORREF (MS_ABI*)(void*, CMFCRibbonRichEditCtrl*, BOOL, BOOL, BOOL);
    auto background = openmfc::ribbon::Slot<Background>(manager, 0x598);
    BOOL disabled = Call<BOOL>(ctrl->m_edit, 0x1c8);
    BOOL panelHighlighted = panel && panel->m_bIsHighlighted;
    BOOL highlighted = Call<BOOL>(ctrl->m_edit, 0x1b0) ||
                       Call<BOOL>(ctrl->m_edit, 0x1d8) ||
                       Call<BOOL>(ctrl->m_edit, 0x1b8) || ctrl->m_bIsHighlighted;
    COLORREF color = background(manager, ctrl, highlighted, panelHighlighted, disabled);
    ::SendMessageW(ctrl->m_hWnd, EM_SETBKGNDCOLOR, 0, static_cast<LPARAM>(color));
    impl__Default_CWnd__IEAA_JXZ(ctrl);
    auto* edit = ctrl->m_edit;
    auto* bar = edit->m_pRibbonBar;
    if (edit->m_bQuickAccessMode && bar && bar->m_bQuickAccessToolbarOnTop &&
        bar->m_bReplaceFrameCaption && bar->m_bIsTransparentCaption) {
        CClientDC dc(ctrl);
        // CDrawingManager's sole data member is CDC& at +8 (ctor RVA 0x56890).
        struct DrawingManager { void* vptr; CDC* dc; } drawing;
        static_assert(offsetof(DrawingManager, dc) == 8);
        impl___0CDrawingManager__QEAA_AEAVCDC___Z(&drawing, &dc);
        impl__FillAlpha_CDrawingManager__QEAAXAEBVCRect__E_Z(&drawing, &rect, 255);
    }
}

// Retail RVA 0xfd200 (mfc140u):
//     CWnd::OnSetFocus(pOldWnd);                                  // 0x28f2a0
//     m_edit.m_bIsEditFocused = TRUE;                             // owner +0x290
//     m_edit.m_bNotifyCommand = TRUE;                             // owner +0x294
//     m_edit.OnSetFocus(TRUE);                                    // owner vtable +0x458
//     m_edit.Redraw();                                            // owner vtable +0x380
//     GetWindowText(m_strOldText);                                // +0x100, tail call
// CMFCRibbonEdit vftable (0x3051a8) +0x458 is ?OnSetFocus@CMFCRibbonEdit@@UEAAXH@Z
// and +0x380 is ?Redraw@CMFCRibbonEdit@@UEAAXXZ; the owner carries an OpenMFC
// vtable, so those thunks are called directly.  The two owner BOOLs lie in
// the owner's retail-sized storage (a rich-edit control is only constructed
// with a client-allocated CMFCRibbonEdit).
// Symbol: ?OnSetFocus@CMFCRibbonRichEditCtrl@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CMFCRibbonRichEditCtrl__IEAAXPEAVCWnd___Z(
    void* pThis, void* pOldWnd) {
    impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(reinterpret_cast<CWnd*>(pThis), pOldWnd);
    auto* layout = reinterpret_cast<CMFCRibbonRichEditCtrl*>(pThis);
    unsigned char* pEdit = reinterpret_cast<unsigned char*>(layout->m_edit);
    const BOOL one = TRUE;
    std::memcpy(pEdit + 0x290, &one, sizeof one);
    std::memcpy(pEdit + 0x294, &one, sizeof one);
    if(openmfc::ribbon::IsCompactElement(layout->m_edit)) {
        impl__OnSetFocus_CMFCRibbonEdit__UEAAXH_Z(layout->m_edit,TRUE);
        impl__Redraw_CMFCRibbonEdit__UEAAXXZ(layout->m_edit);
    } else {
        openmfc::ribbon::Call<void>(layout->m_edit,0x458,TRUE);
        openmfc::ribbon::Call<void>(layout->m_edit,0x380);
    }
    impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        reinterpret_cast<const CWnd*>(pThis), &layout->m_strOldText);
}

// Retail mfc140u RVA 0xfcb60..0xfd0a7.
// Symbol: ?PreTranslateMessage@CMFCRibbonRichEditCtrl@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCRibbonRichEditCtrl__UEAAHPEAUtagMSG___Z(
    void* pThis, MSG* pMsg) {
    using openmfc::ribbon::Call;
    auto* ctrl = static_cast<CMFCRibbonRichEditCtrl*>(pThis);
    auto base = [&] { return impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(ctrl, pMsg); };
    if (pMsg->message == WM_ERASEBKGND) return TRUE;
    if (ctrl->m_bIsContextMenu) return base();
    if (pMsg->message == WM_LBUTTONDOWN && ctrl->m_edit->m_bIsEditFocused &&
        !ctrl->m_edit->m_bIsFocused && pMsg->hwnd != ctrl->m_hWnd)
        Call<void>(ctrl->m_edit, 0x458, FALSE);
    if (pMsg->message == WM_MOUSEMOVE && !Call<BOOL>(ctrl->m_edit, 0x1c8)) {
        int button = ::GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;
        if (::GetAsyncKeyState(button) < 0 &&
            impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetFocus()) != ctrl) return TRUE;
        if (!ctrl->m_bTracked) {
            ctrl->m_bTracked = TRUE;
            TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, ctrl->m_hWnd, 0};
            ::TrackMouseEvent(&track);
            ::RedrawWindow(ctrl->m_hWnd, nullptr, nullptr, 0x105);
        }
        if (!ctrl->m_bIsHighlighted && Call<CWnd*>(ctrl->m_edit, 0x158)) {
            POINT point{};
            ::GetCursorPos(&point);
            ctrl->m_bIsHighlighted = TRUE;
            ::RedrawWindow(ctrl->m_hWnd, nullptr, nullptr, 0x105);
            ::ScreenToClient(Call<CWnd*>(ctrl->m_edit, 0x158)->m_hWnd, &point);
            ::SendMessageW(Call<CWnd*>(ctrl->m_edit, 0x158)->m_hWnd, WM_MOUSEMOVE, 0,
                           MAKELPARAM(point.x, point.y));
        }
    }
    if (pMsg->message != WM_KEYDOWN || Call<BOOL>(ctrl->m_edit, 0x1c8)) return base();
    if (impl__ProcessClipboardAccelerators_CMFCRibbonRichEditCtrl__IEAAHI_Z(ctrl, static_cast<UINT>(pMsg->wParam))) return TRUE;
    auto popupHwnd = [] {
        auto* popup = static_cast<CWnd*>(impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA);
        return popup ? popup->m_hWnd : nullptr;
    };
    switch (pMsg->wParam) {
    case VK_DOWN:
        if (ctrl->m_edit->m_bHasDropDownList && !Call<BOOL>(ctrl->m_edit, 0x1d8)) {
            Call<void>(ctrl->m_edit, 0x540);
            return TRUE;
        }
        [[fallthrough]];
    case VK_PRIOR: case VK_NEXT: case VK_UP:
        if (!Call<BOOL>(ctrl->m_edit, 0x1d8)) return base();
        ::SendMessageW(popupHwnd(), WM_KEYDOWN, pMsg->wParam, pMsg->lParam);
        return TRUE;
    case VK_ESCAPE:
        if (Call<BOOL>(ctrl->m_edit, 0x1d8) && impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA) {
            ::SendMessageW(popupHwnd(), WM_CLOSE, 0, 0);
            return TRUE;
        }
        if (!Call<BOOL>(ctrl->m_edit, 0x1d8)) {
            impl__SetWindowTextW_CWnd__QEAAXPEB_W_Z(ctrl, ctrl->m_strOldText.GetString());
            SetOwnerText(ctrl->m_edit, ctrl->m_strOldText);
        }
        if (!impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(ctrl) ||
            Call<BOOL>(ctrl->m_edit, 0x1d8)) return base();
        impl__SetFocus_CWnd__QEAAPEAV1_XZ(impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(ctrl));
        return TRUE;
    case VK_RETURN: {
        if (Call<BOOL>(ctrl->m_edit, 0x1d8)) return base();
        CString text;
        impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(ctrl, &text);
        SetOwnerText(ctrl->m_edit, text);
        impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(ctrl->m_edit, TRUE);
        if (auto* menu = ctrl->m_edit->m_pParentMenu) {
            CWnd* parent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(menu->m_hWnd));
            if ((parent ? parent->m_hWnd : nullptr) == popupHwnd()) {
                auto* frame = impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(ctrl->m_edit->m_pParentMenu);
                Call<void>(frame, 0xd0);
                return TRUE;
            }
        }
        if (!impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(ctrl)) return base();
        ctrl->m_edit->m_bNotifyCommand = FALSE;
        impl__SetFocus_CWnd__QEAAPEAV1_XZ(impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(ctrl));
        return TRUE;
    }
    case VK_TAB:
        return Call<BOOL>(ctrl->m_edit, 0x1b8) ? base() : TRUE;
    default:
        return base();
    }
}

// Inspected the ANSI twin at RVA 0xfdc60 (mfc140.dll); --u has no resolved
// symbol entry. The body checks Ctrl/Shift with GetAsyncKeyState, maps the
// standard accelerators to WM_COPY/WM_PASTE/WM_CUT, sends that message to this
// CWnd, and returns whether it handled the key. Its IAT slots resolve to
// GetAsyncKeyState and SendMessageA in mfc140.dll; the Unicode build uses
// ::SendMessage through the UNICODE mapping. The two DLLs' function bodies are
// byte-identical according to the wf2 image comparison.
// Symbol: ?ProcessClipboardAccelerators@CMFCRibbonRichEditCtrl@@IEAAHI@Z
extern "C" int MS_ABI impl__ProcessClipboardAccelerators_CMFCRibbonRichEditCtrl__IEAAHI_Z(
    void* pThis, unsigned int nChar) {
    const bool controlDown = (::GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
    const bool shiftDown = (::GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;

    UINT message = 0;
    if (controlDown && (nChar == 'C' || nChar == VK_INSERT)) {
        message = WM_COPY;
    } else if (controlDown && nChar == 'V') {
        message = WM_PASTE;
    } else if (shiftDown && nChar == VK_INSERT) {
        message = WM_PASTE;
    } else if (controlDown && nChar == 'X') {
        message = WM_CUT;
    } else if (shiftDown && nChar == VK_DELETE) {
        message = WM_CUT;
    }

    if (message == 0) {
        return FALSE;
    }
    ::SendMessage(reinterpret_cast<CWnd*>(pThis)->m_hWnd, message, 0, 0);
    return TRUE;
}
