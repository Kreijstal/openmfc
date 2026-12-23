// Command routing for feature-pack toolbars.
#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCToolBarCmdUI.h"
#include "detail/MfccoreSupport.h"
#include "detail/VirtualCall.h"

extern "C" void MS_ABI impl__SetButtonStyle_CMFCToolBar__UEAAXHI_Z(CMFCToolBar*, int, UINT);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();

namespace {
constexpr UINT Disabled = 0x40000, Checked = 0x10000, Indeterminate = 0x100000;
CString CommandLabel(const CString& label) {
    const int tab = label.Find(L'\t');
    return tab < 0 ? label : label.Left(tab);
}
}

CMFCToolBarCmdUI::CMFCToolBarCmdUI(CMFCToolBar& toolbar) {
    m_pOther = &toolbar;
    m_nIndexMax = static_cast<UINT>(toolbar.GetCount());
}

CMFCToolBar& CMFCToolBarCmdUI::Toolbar() const {
    if (!m_pOther) impl__AfxThrowInvalidArgException__YAXXZ();
    return *static_cast<CMFCToolBar*>(m_pOther);
}

void CMFCToolBarCmdUI::Update(UINT index, CWnd* target, BOOL disableIfUnhandled) {
    auto* button = Toolbar().GetButton(index);
    if (!button || (button->m_nStyle & TBSTYLE_SEP)) return;
    m_nIndex = index;
    m_nID = button->m_nID;
    if (!m_nID || m_nID - 0xf000 <= 0x1ef || m_nID >= 0xff00) return;
    if (!target) impl__AfxThrowInvalidArgException__YAXXZ();
    DoUpdate(target, disableIfUnhandled);
}

void CMFCToolBarCmdUI::Enable(BOOL enabled) {
    m_bEnableChanged = TRUE;
    auto& toolbar = Toolbar();
    if (auto* button = toolbar.GetButton(m_nIndex)) {
        const UINT style = enabled ? button->m_nStyle & ~Disabled : button->m_nStyle | Disabled;
        openmfc::detail::Virtual<223>(impl__SetButtonStyle_CMFCToolBar__UEAAXHI_Z)(&toolbar, m_nIndex, style);
    }
}

void CMFCToolBarCmdUI::SetCheck(int check) {
    auto& toolbar = Toolbar();
    if (auto* button = toolbar.GetButton(m_nIndex)) {
        UINT style = (button->m_nStyle & ~(Checked | Indeterminate)) | TBSTYLE_CHECK;
        if (check == 1 || check > 2) style |= Checked;
        if (check == 2) style |= Indeterminate;
        openmfc::detail::Virtual<223>(impl__SetButtonStyle_CMFCToolBar__UEAAXHI_Z)(&toolbar, m_nIndex, style);
    }
}

void CMFCToolBarCmdUI::SetRadio(BOOL checked) {
    SetCheck(checked != FALSE);
    if (auto* button = Toolbar().GetButton(m_nIndex)) button->SetRadio();
}

void CMFCToolBarCmdUI::SetText(const wchar_t* text) {
    if (!text) impl__AfxThrowInvalidArgException__YAXXZ();
    auto& toolbar = Toolbar();
    auto* button = toolbar.GetButton(m_nIndex);
    if (!button || toolbar.m_bIgnoreSetText) return;
    CString caption = CommandLabel(text);
    if (CommandLabel(button->m_strText) == caption) return;
    button->m_strText = caption;
    toolbar.CMFCToolBar::AdjustLayout();
}

// Symbol: ?Enable@CMFCToolBarCmdUI@@UEAAXH@Z
extern "C" void MS_ABI impl__Enable_CMFCToolBarCmdUI__UEAAXH_Z(CMFCToolBarCmdUI* self, BOOL enable) {
    self->CMFCToolBarCmdUI::Enable(enable);
}
// Symbol: ?SetCheck@CMFCToolBarCmdUI@@UEAAXH@Z
extern "C" void MS_ABI impl__SetCheck_CMFCToolBarCmdUI__UEAAXH_Z(CMFCToolBarCmdUI* self, int check) {
    self->CMFCToolBarCmdUI::SetCheck(check);
}
// Symbol: ?SetRadio@CMFCToolBarCmdUI@@UEAAXH@Z
extern "C" void MS_ABI impl__SetRadio_CMFCToolBarCmdUI__UEAAXH_Z(CMFCToolBarCmdUI* self, BOOL check) {
    self->CMFCToolBarCmdUI::SetRadio(check);
}
// Symbol: ?SetText@CMFCToolBarCmdUI@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetText_CMFCToolBarCmdUI__UEAAXPEB_W_Z(CMFCToolBarCmdUI* self, const wchar_t* text) {
    self->CMFCToolBarCmdUI::SetText(text);
}
