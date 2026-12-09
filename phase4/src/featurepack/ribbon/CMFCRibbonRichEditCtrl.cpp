// CMFCRibbonRichEditCtrl — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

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

namespace {
// This class is not fully declared in include/openmfc. The retail header declares
// CMFCRibbonEdit& followed by three BOOLs and CString; the Unicode constructor
// (RVA 0xfca40 (mfc140u)) stores those members at the offsets asserted below.
// CMFCRibbonEdit::CreateEdit allocates exactly 0x108 bytes (RVA 0xfc1d0 (mfc140u)),
// pinning this shadow's total size.
struct S_CMFCRibbonRichEditCtrl {
    unsigned char m_richEditCtrlBase[0xe8];
    void* m_edit;
    BOOL m_bTracked;
    BOOL m_bIsHighlighted;
    BOOL m_bIsContextMenu;
    alignas(8) unsigned char m_strOldText[sizeof(CString)];
};

static_assert(sizeof(CWnd) == 0xe8, "CWnd base ends at the retail rich-edit owner reference");
static_assert(sizeof(CRichEditCtrl) == 0xe8, "CRichEditCtrl adds no data beyond CWnd");
static_assert(offsetof(S_CMFCRibbonRichEditCtrl, m_edit) == 0xe8, "m_edit +0xe8");
static_assert(offsetof(S_CMFCRibbonRichEditCtrl, m_bTracked) == 0xf0, "m_bTracked +0xf0");
static_assert(offsetof(S_CMFCRibbonRichEditCtrl, m_bIsHighlighted) == 0xf4, "m_bIsHighlighted +0xf4");
static_assert(offsetof(S_CMFCRibbonRichEditCtrl, m_bIsContextMenu) == 0xf8, "m_bIsContextMenu +0xf8");
static_assert(offsetof(S_CMFCRibbonRichEditCtrl, m_strOldText) == 0x100, "m_strOldText +0x100");
static_assert(sizeof(CString) == 0x8, "CString is one data pointer on x64");
static_assert(sizeof(S_CMFCRibbonRichEditCtrl) == 0x108, "retail CMFCRibbonRichEditCtrl size");
} // namespace

// OpenMFC has no complete class definition or usable derived vtable for
// CMFCRibbonRichEditCtrl, so this initializes the CWnd base and fields but cannot
// install the retail derived vtable; the object retains CWnd's vptr and virtual
// rich-edit dispatch therefore differs.
// Retail's constructor is RVA 0xfca40 (mfc140u).
// Symbol: ??0CMFCRibbonRichEditCtrl@@QEAA@AEAVCMFCRibbonEdit@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonRichEditCtrl__QEAA_AEAVCMFCRibbonEdit___Z(void* pThis, void* pEdit) {
    impl___0CWnd__QEAA_XZ(pThis);
    auto* layout = reinterpret_cast<S_CMFCRibbonRichEditCtrl*>(pThis);
    layout->m_edit = pEdit;
    layout->m_bTracked = FALSE;
    layout->m_bIsHighlighted = FALSE;
    layout->m_bIsContextMenu = FALSE;
    impl___0__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAA_XZ(
        layout->m_strOldText);
    return pThis;
}

// Retail destructor entry RVA 0xfcb00 (mfc140u) releases the CString at +0x100
// before tail-calling CRichEditCtrl::~CRichEditCtrl at RVA 0x296b00 (mfc140u).
// Pair the cleanup with the base/member initialization above; the derived-vtable
// limitation noted there remains because this class is not declared in OpenMFC.
// Symbol: ??1CMFCRibbonRichEditCtrl@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonRichEditCtrl__UEAA_XZ(void* pThis) {
    auto* layout = reinterpret_cast<S_CMFCRibbonRichEditCtrl*>(pThis);
    impl___1__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAA_XZ(
        layout->m_strOldText);
    impl___1CRichEditCtrl__UEAA_XZ(pThis);
}

// Retail RVA 0xfd150 (mfc140u):
//     CString str; GetWindowText(str);
//     m_edit.m_strEdit = str;                 // owner +0x298
//     m_edit.SetEditText(str);                // 0xfb280
// STUB: the owner's m_strEdit (+0x298) is a retail CStringT that OpenMFC's
// clean-room CMFCRibbonEdit constructor never builds, so it cannot be assigned.
// Symbol: ?OnChange@CMFCRibbonRichEditCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnChange_CMFCRibbonRichEditCtrl__IEAAXXZ(void* pThis) {
    (void)pThis;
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
    auto* layout = reinterpret_cast<S_CMFCRibbonRichEditCtrl*>(pThis);
    CMFCRibbonBar* pRibbonBar = impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(
        static_cast<const CMFCRibbonBaseElement*>(layout->m_edit));
    if (pRibbonBar == nullptr) return;
    layout->m_bIsContextMenu = TRUE;
    CPoint pt(static_cast<int>(static_cast<unsigned int>(static_cast<unsigned long long>(point) & 0xffffffffu)),
              static_cast<int>(static_cast<unsigned int>(static_cast<unsigned long long>(point) >> 32)));
    impl__OnEditContextMenu_CMFCRibbonBar__UEAAXPEAVCMFCRibbonRichEditCtrl__VCPoint___Z(
        pRibbonBar, reinterpret_cast<CMFCRibbonRichEditCtrl*>(pThis), pt);
    layout->m_bIsContextMenu = FALSE;
}

// Retail RVA 0xfd270 (mfc140u): Default(); m_edit.m_bIsEditFocused(+0x290) =
// FALSE; m_edit.Redraw(); SetSel(0, 0); ::RedrawWindow(m_hWnd, 0, 0, 0x105);
// GetWindowText(m_strOldText); m_edit.m_strEdit(+0x298) = m_strOldText; if
// (m_edit.+0x294) { m_edit.NotifyCommand(TRUE); m_edit.+0x294 = TRUE; }
// m_edit.OnSetFocus(FALSE) (owner vtable +0x458).
// STUB: assigns the owner's m_strEdit (+0x298), a retail CStringT that
// OpenMFC's clean-room CMFCRibbonEdit constructor never builds.
// Symbol: ?OnKillFocus@CMFCRibbonRichEditCtrl@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnKillFocus_CMFCRibbonRichEditCtrl__IEAAXPEAVCWnd___Z(
    void* pThis, void* pNewWnd) {
    (void)pThis;
    (void)pNewWnd;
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
    auto* layout = reinterpret_cast<S_CMFCRibbonRichEditCtrl*>(pThis);
    const auto* pEdit = static_cast<const CMFCRibbonBaseElement*>(layout->m_edit);
    if (impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(pEdit) != nullptr) {
        CWnd* pParent = impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(pEdit);
        ::SendMessageW(pParent->m_hWnd, WM_MOUSELEAVE, 0, 0);
    }
    if (layout->m_bIsHighlighted) {
        layout->m_bIsHighlighted = FALSE;
        ::RedrawWindow(reinterpret_cast<CWnd*>(pThis)->m_hWnd, nullptr, nullptr,
                       RDW_INVALIDATE | RDW_ERASE | RDW_FRAME);
    }
    layout->m_bTracked = FALSE;
}

// Retail RVA 0xfd350 (mfc140u, reached through the message map) fills the
// client rect via the visual manager (vtable +0x598) using the owner's
// GetParentWnd/IsDisabled/IsHighlighted/IsFocused/IsDroppedDown virtuals and
// m_bIsHighlighted, sends EM_SETBKGNDCOLOR, then Default() and repaints the
// owner's border using further owner state (+0x138, +0xd8 ...).
// STUB: needs the owner CMFCRibbonEdit's retail state (+0x138/+0xd8 and the
// focus flags), which OpenMFC's clean-room CMFCRibbonEdit never initialises.
// Symbol: ?OnPaint@CMFCRibbonRichEditCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCRibbonRichEditCtrl__IEAAXXZ(void* pThis) {
    (void)pThis;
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
    auto* layout = reinterpret_cast<S_CMFCRibbonRichEditCtrl*>(pThis);
    unsigned char* pEdit = static_cast<unsigned char*>(layout->m_edit);
    const BOOL one = TRUE;
    std::memcpy(pEdit + 0x290, &one, sizeof one);
    std::memcpy(pEdit + 0x294, &one, sizeof one);
    impl__OnSetFocus_CMFCRibbonEdit__UEAAXH_Z(layout->m_edit, TRUE);
    impl__Redraw_CMFCRibbonEdit__UEAAXXZ(layout->m_edit);
    impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        reinterpret_cast<const CWnd*>(pThis), reinterpret_cast<CString*>(layout->m_strOldText));
}

// Retail RVA 0xfcb60 (mfc140u) routes WM_ERASEBKGND, the context-menu
// (+0xf8) case, WM_LBUTTONDOWN/WM_MOUSEMOVE/key messages through the owner's
// m_bIsEditFocused (+0x290), m_bIsFocused (+0x140), IsDisabled and
// OnSetFocus/notify virtuals, the clipboard accelerators and CWnd's
// PreTranslateMessage.
// STUB: every branch reads owner CMFCRibbonEdit retail state that OpenMFC's
// clean-room CMFCRibbonEdit constructor never initialises.
// Symbol: ?PreTranslateMessage@CMFCRibbonRichEditCtrl@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCRibbonRichEditCtrl__UEAAHPEAUtagMSG___Z(
    void* pThis, MSG* pMsg) {
    (void)pThis;
    (void)pMsg;
    return 0;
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
