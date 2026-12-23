// CMFCRibbonRichEditCtrl — edit text and focus handling for ribbon edits.
#define OPENMFC_APPCORE_IMPL
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RibbonElementSideState.h"
#include "detail/VirtualCall.h"

namespace rs = openmfc::ribbon_side;
class CMFCRibbonRichEditCtrl;
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonRichEditCtrl__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__OnSetFocus_CMFCRibbonEdit__UEAAXH_Z(void*, int);
extern "C" void MS_ABI impl__Redraw_CMFCRibbonEdit__UEAAXXZ(void*);
extern "C" CWnd* MS_ABI impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(const CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__OnEditContextMenu_CMFCRibbonBar__UEAAXPEAVCMFCRibbonRichEditCtrl__VCPoint___Z(
    CMFCRibbonBar*, CMFCRibbonRichEditCtrl*, CPoint);
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern "C" int MS_ABI impl__ProcessClipboardAccelerators_CMFCRibbonRichEditCtrl__IEAAHI_Z(void*, unsigned int);
void OpenMfcRibbonEditChanged(CMFCRibbonEdit*, const CString&);
void OpenMfcRibbonEditNotify(CMFCRibbonEdit*, bool);

class CMFCRibbonRichEditCtrl final : public CRichEditCtrl {
public:
    CMFCRibbonEdit* owner;
    BOOL tracked = FALSE;
    BOOL highlighted = FALSE;
    BOOL contextMenu = FALSE;
    CString oldText;

    explicit CMFCRibbonRichEditCtrl(CMFCRibbonEdit* edit) : owner(edit) {}
    ~CMFCRibbonRichEditCtrl() override {
        // The native child was created directly. Neither CRichEditCtrl nor
        // CWnd should try to destroy the same HWND again during teardown.
        if (m_hWnd) {
            ::RemoveWindowSubclass(m_hWnd, Subclass, reinterpret_cast<UINT_PTR>(this));
            ::DestroyWindow(m_hWnd);
            m_hWnd = nullptr;
        }
    }
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonRichEditCtrl__SAPEAUCRuntimeClass__XZ();
    }

    CString ReadText() const {
        CString text;
        if (m_hWnd) {
            const int length = ::GetWindowTextLengthW(m_hWnd);
            auto* buffer = text.GetBuffer(length + 1);
            text.ReleaseBuffer(::GetWindowTextW(m_hWnd, buffer, length + 1));
        }
        return text;
    }

    BOOL PreTranslateMessage(MSG* message) override {
        if (!message || !owner || !m_hWnd || contextMenu) return FALSE;
        auto& state = rs::State(owner);
        if (message->message == WM_MOUSEMOVE && !tracked) {
            TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, m_hWnd, 0};
            tracked = ::TrackMouseEvent(&track);
            highlighted = TRUE;
            ::InvalidateRect(m_hWnd, nullptr, TRUE);
        }
        if (message->message == WM_LBUTTONDOWN && !state.bIsDisabled) ::SetFocus(m_hWnd);
        if (message->message != WM_KEYDOWN || state.bIsDisabled) return FALSE;
        const auto key = static_cast<UINT>(message->wParam);
        if (impl__ProcessClipboardAccelerators_CMFCRibbonRichEditCtrl__IEAAHI_Z(this, key)) return TRUE;
        if (key == VK_ESCAPE || key == VK_RETURN) {
            if (key == VK_ESCAPE) ::SetWindowTextW(m_hWnd, oldText);
            OpenMfcRibbonEditChanged(owner, ReadText());
            const bool focused = ::GetFocus() == m_hWnd;
            if (focused) {
                // Commit/cancel before changing focus. WM_KILLFOCUS sees the
                // cleared flag and does not send the command twice.
                state.bIsFocused = FALSE;
                ::SetFocus(::GetParent(m_hWnd));
            }
            OpenMfcRibbonEditNotify(owner, key == VK_RETURN);
            return TRUE;
        }
        return FALSE;
    }

    void Paint() {
        if (!m_hWnd || !owner) return;
        const auto& state = rs::State(owner);
        const bool hot = highlighted || state.bIsFocused || state.bIsHighlighted || state.bIsDroppedDown;
        PAINTSTRUCT ps{};
        auto dc = ::BeginPaint(m_hWnd, &ps);
        if (dc) {
            ::SendMessageW(m_hWnd, EM_SETBKGNDCOLOR, 0, ::GetSysColor(state.bIsDisabled ? COLOR_BTNFACE : COLOR_WINDOW));
            ::SendMessageW(m_hWnd, WM_PRINTCLIENT, reinterpret_cast<WPARAM>(dc), PRF_CLIENT | PRF_ERASEBKGND);
            RECT rect{};
            ::GetClientRect(m_hWnd, &rect);
            ::FrameRect(dc, &rect, ::GetSysColorBrush(hot ? COLOR_HIGHLIGHT : COLOR_BTNSHADOW));
        }
        ::EndPaint(m_hWnd, &ps);
    }

    static LRESULT CALLBACK Subclass(HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);

public:
    const AFX_MSGMAP *GetMessageMap() const override;
};
static_assert(offsetof(CMFCRibbonRichEditCtrl, owner) == 0xe8);
static_assert(offsetof(CMFCRibbonRichEditCtrl, oldText) == 0x100);
static_assert(sizeof(CMFCRibbonRichEditCtrl) == 0x108);

CRichEditCtrl* OpenMfcCreateRibbonEditControl(CMFCRibbonEdit* owner, CWnd* parent, DWORD style) {
    static HMODULE richEdit = ::LoadLibraryW(L"riched20.dll");
    auto edit = std::make_unique<CMFCRibbonRichEditCtrl>(owner);
    if (!richEdit || !edit->Create(style, RECT{}, parent, owner->GetID())) return nullptr;
    if (!::SetWindowSubclass(edit->m_hWnd, CMFCRibbonRichEditCtrl::Subclass,
                             reinterpret_cast<UINT_PTR>(edit.get()), reinterpret_cast<DWORD_PTR>(edit.get())))
        return nullptr;
    return edit.release();
}

// Symbol: ??0CMFCRibbonRichEditCtrl@@QEAA@AEAVCMFCRibbonEdit@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonRichEditCtrl__QEAA_AEAVCMFCRibbonEdit___Z(
    void* pThis, CMFCRibbonEdit* owner) {
    return pThis ? new (pThis) CMFCRibbonRichEditCtrl(owner) : nullptr;
}

// Symbol: ??1CMFCRibbonRichEditCtrl@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonRichEditCtrl__UEAA_XZ(CMFCRibbonRichEditCtrl* edit) {
    if (edit) edit->CMFCRibbonRichEditCtrl::~CMFCRibbonRichEditCtrl();
}

// Symbol: ?OnChange@CMFCRibbonRichEditCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnChange_CMFCRibbonRichEditCtrl__IEAAXXZ(CMFCRibbonRichEditCtrl* edit) {
    if (edit && edit->owner && edit->m_hWnd) OpenMfcRibbonEditChanged(edit->owner, edit->ReadText());
}

// Symbol: ?OnContextMenu@CMFCRibbonRichEditCtrl@@IEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnContextMenu_CMFCRibbonRichEditCtrl__IEAAXPEAVCWnd__VCPoint___Z(
    CMFCRibbonRichEditCtrl* edit, CWnd*, CPoint point) {
    if (!edit || !edit->owner || impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA) return;
    auto* bar = edit->owner->GetTopLevelRibbonBar();
    if (!bar) return;
    edit->contextMenu = TRUE;
    openmfc::detail::Virtual<212>(impl__OnEditContextMenu_CMFCRibbonBar__UEAAXPEAVCMFCRibbonRichEditCtrl__VCPoint___Z)(bar, edit, point);
    edit->contextMenu = FALSE;
}

// Symbol: ?OnKillFocus@CMFCRibbonRichEditCtrl@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnKillFocus_CMFCRibbonRichEditCtrl__IEAAXPEAVCWnd___Z(
    CMFCRibbonRichEditCtrl* edit, CWnd*) {
    if (!edit || !edit->owner) return;
    const bool notify = rs::State(edit->owner).bIsFocused;
    openmfc::detail::Virtual<139>(impl__OnSetFocus_CMFCRibbonEdit__UEAAXH_Z)(edit->owner, FALSE);
    if (edit->m_hWnd) {
        ::SendMessageW(edit->m_hWnd, EM_SETSEL, 0, 0);
        edit->oldText = edit->ReadText();
        OpenMfcRibbonEditChanged(edit->owner, edit->oldText);
    }
    openmfc::detail::Virtual<112>(impl__Redraw_CMFCRibbonEdit__UEAAXXZ)(edit->owner);
    if (notify) OpenMfcRibbonEditNotify(edit->owner, true);
}

// Symbol: ?OnMouseLeave@CMFCRibbonRichEditCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnMouseLeave_CMFCRibbonRichEditCtrl__IEAAXXZ(CMFCRibbonRichEditCtrl* edit) {
    if (!edit) return;
    edit->tracked = edit->highlighted = FALSE;
    if (edit->m_hWnd) ::InvalidateRect(edit->m_hWnd, nullptr, TRUE);
    if (auto* parent = openmfc::detail::Virtual<43>(impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ)(edit->owner))
        ::SendMessageW(parent->GetSafeHwnd(), WM_MOUSELEAVE, 0, 0);
}

// Symbol: ?OnPaint@CMFCRibbonRichEditCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCRibbonRichEditCtrl__IEAAXXZ(CMFCRibbonRichEditCtrl* edit) {
    if (edit) edit->Paint();
}

// Symbol: ?OnSetFocus@CMFCRibbonRichEditCtrl@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CMFCRibbonRichEditCtrl__IEAAXPEAVCWnd___Z(
    CMFCRibbonRichEditCtrl* edit, CWnd*) {
    if (!edit || !edit->owner) return;
    openmfc::detail::Virtual<139>(impl__OnSetFocus_CMFCRibbonEdit__UEAAXH_Z)(edit->owner, TRUE);
    openmfc::detail::Virtual<112>(impl__Redraw_CMFCRibbonEdit__UEAAXXZ)(edit->owner);
    edit->oldText = edit->ReadText();
}

// Symbol: ?PreTranslateMessage@CMFCRibbonRichEditCtrl@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCRibbonRichEditCtrl__UEAAHPEAUtagMSG___Z(
    CMFCRibbonRichEditCtrl* edit, MSG* message) {
    return edit && edit->CMFCRibbonRichEditCtrl::PreTranslateMessage(message);
}

LRESULT CALLBACK CMFCRibbonRichEditCtrl::Subclass(
    HWND window, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR data) {
    auto* edit = reinterpret_cast<CMFCRibbonRichEditCtrl*>(data);
    if (msg == WM_NCDESTROY) {
        ::RemoveWindowSubclass(window, Subclass, id);
        edit->m_hWnd = nullptr;
    } else if (msg == WM_MOUSEMOVE || msg == WM_KEYDOWN) {
        MSG message{window, msg, wp, lp};
        if (edit->PreTranslateMessage(&message)) return 0;
    } else if (msg == WM_SETFOCUS) {
        impl__OnSetFocus_CMFCRibbonRichEditCtrl__IEAAXPEAVCWnd___Z(edit, nullptr);
    } else if (msg == WM_KILLFOCUS) {
        impl__OnKillFocus_CMFCRibbonRichEditCtrl__IEAAXPEAVCWnd___Z(edit, nullptr);
    } else if (msg == WM_MOUSELEAVE) {
        impl__OnMouseLeave_CMFCRibbonRichEditCtrl__IEAAXXZ(edit);
    }
    const auto result = ::DefSubclassProc(window, msg, wp, lp);
    if (msg == WM_SETTEXT || msg == WM_CHAR || msg == WM_CUT || msg == WM_PASTE || msg == WM_CLEAR || msg == WM_UNDO)
        impl__OnChange_CMFCRibbonRichEditCtrl__IEAAXXZ(edit);
    return result;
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
