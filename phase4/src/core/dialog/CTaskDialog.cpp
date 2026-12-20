#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxole.h"
#include <memory>

extern CRuntimeClass classCTaskDialog;

namespace {
using TaskDialogProc = HRESULT (WINAPI*)(const TASKDIALOGCONFIG*, int*, int*, BOOL*);

TaskDialogProc TaskDialogIndirectProc() {
    HMODULE controls = ::GetModuleHandleW(L"comctl32.dll");
    return controls ? reinterpret_cast<TaskDialogProc>(::GetProcAddress(controls, "TaskDialogIndirect")) : nullptr;
}

const wchar_t* OptionalText(const CString& value) {
    return value.IsEmpty() ? nullptr : value.GetString();
}

struct CommonButton { int flag, id; };
constexpr CommonButton commonButtons[] = {
    {TDCBF_OK_BUTTON, IDOK}, {TDCBF_YES_BUTTON, IDYES}, {TDCBF_NO_BUTTON, IDNO},
    {TDCBF_CANCEL_BUTTON, IDCANCEL}, {TDCBF_RETRY_BUTTON, IDRETRY}, {TDCBF_CLOSE_BUTTON, IDCLOSE}
};
}

CTaskDialog::CTaskDialog(const wchar_t* content, const wchar_t* instruction,
                         const wchar_t* title, int buttons, int options)
    : CTaskDialog(CString(content), CString(instruction), CString(title), buttons, options) {}

// Symbol: ??0CTaskDialog@@QEAA@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@00HH0@Z
CTaskDialog::CTaskDialog(const CString& content, const CString& instruction,
                         const CString& title, int buttons, int options, const CString& footer)
    : m_nCommonButtons(buttons), m_nTaskDialogOptions(options), m_strContent(content),
      m_strMainInstruction(instruction), m_strWindowTitle(title), m_strFooterText(footer) {
    static_assert(offsetof(CTaskDialog, m_hWnd) == 0x08);
    static_assert(offsetof(CTaskDialog, m_nTaskDialogOptions) == 0x1c);
    static_assert(offsetof(CTaskDialog, m_buttons) == 0x40);
    static_assert(offsetof(CTaskDialog, m_radios) == 0x68);
    static_assert(offsetof(CTaskDialog, m_nProgressMin) == 0xd0);
    static_assert(offsetof(CTaskDialog, m_nSelectedCommandID) == 0xe8);
    static_assert(sizeof(_CTaskDialogButton) == 24);
}

// Symbol: ??0CTaskDialog@@QEAA@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@00HHHH0@Z
CTaskDialog::CTaskDialog(const CString& content, const CString& instruction,
                         const CString& title, int first, int last, int buttons, int options,
                         const CString& footer)
    : CTaskDialog(content, instruction, title, buttons, options, footer) {
    LoadCommandControls(first, last);
}

CTaskDialog::~CTaskDialog() = default;
CRuntimeClass* CTaskDialog::GetRuntimeClass() const { return &classCTaskDialog; }

// Symbol: ?GetButtonIndex@CTaskDialog@@AEBA_JHAEBV?$CArray@U_CTaskDialogButton@CTaskDialog@@AEBU12@@@@Z
INT_PTR CTaskDialog::GetButtonIndex(int id, const ButtonArray& buttons) const {
    for (INT_PTR i = 0; i < buttons.GetSize(); ++i)
        if (buttons[i].id == id) return i;
    return -1;
}

// Symbol: ?GetButtonData@CTaskDialog@@AEBAPEAU_TASKDIALOG_BUTTON@@AEBV?$CArray@U_CTaskDialogButton@CTaskDialog@@AEBU12@@@@Z
TASKDIALOG_BUTTON* CTaskDialog::GetButtonData(const ButtonArray& buttons) const {
    if (buttons.IsEmpty()) return nullptr;
    auto* data = new TASKDIALOG_BUTTON[buttons.GetSize()];
    for (INT_PTR i = 0; i < buttons.GetSize(); ++i)
        data[i] = {buttons[i].id, buttons[i].caption.GetString()};
    return data;
}

// Symbol: ?Notify@CTaskDialog@@AEBAXI_K_J@Z
void CTaskDialog::Notify(UINT message, WPARAM wParam, LPARAM lParam) const {
    if (m_hWnd) ::SendMessageW(m_hWnd, message, wParam, lParam);
}

// Symbol: ?ClickCommandControl@CTaskDialog@@IEBAXH@Z
void CTaskDialog::ClickCommandControl(int id) const { Notify(TDM_CLICK_BUTTON, id); }
// Symbol: ?ClickRadioButton@CTaskDialog@@IEBAXH@Z
void CTaskDialog::ClickRadioButton(int id) const { Notify(TDM_CLICK_RADIO_BUTTON, id); }

// Symbol: ?NavigateTo@CTaskDialog@@IEBAXAEAV1@@Z
void CTaskDialog::NavigateTo(CTaskDialog& page) const {
    if (!m_hWnd) return;
    TASKDIALOGCONFIG config;
    page.FillStruct(config);
    config.hwndParent = ::GetParent(m_hWnd);
    Notify(TDM_NAVIGATE_PAGE, 0, reinterpret_cast<LPARAM>(&config));
    page.FreeStruct(config);
}

void CTaskDialog::ApplyControlOptions() const {
    for (const auto& button : commonButtons) {
        if (!(button.flag & m_nCommonButtons)) continue;
        const int id = GetCommonButtonId(button.flag);
        if (button.flag & m_nButtonDisabled) Notify(TDM_ENABLE_BUTTON, id, FALSE);
        if (button.flag & m_nButtonElevation) Notify(TDM_SET_BUTTON_ELEVATION_REQUIRED_STATE, id, TRUE);
    }
    for (INT_PTR i = 0; i < m_buttons.GetSize(); ++i) {
        const auto& button = m_buttons[i];
        if (!(button.state & Enabled)) Notify(TDM_ENABLE_BUTTON, button.id, FALSE);
        if (button.state & Elevation) Notify(TDM_SET_BUTTON_ELEVATION_REQUIRED_STATE, button.id, TRUE);
    }
    for (INT_PTR i = 0; i < m_radios.GetSize(); ++i)
        if (!(m_radios[i].state & Enabled)) Notify(TDM_ENABLE_RADIO_BUTTON, m_radios[i].id, FALSE);
    if (m_nTaskDialogOptions & TDF_SHOW_MARQUEE_PROGRESS_BAR) {
        Notify(TDM_SET_PROGRESS_BAR_MARQUEE, m_nProgressState, m_nProgressPos);
    } else if (m_nTaskDialogOptions & TDF_SHOW_PROGRESS_BAR) {
        Notify(TDM_SET_PROGRESS_BAR_RANGE, 0, MAKELPARAM(m_nProgressMin, m_nProgressMax));
        Notify(TDM_SET_PROGRESS_BAR_STATE, m_nProgressState);
        Notify(TDM_SET_PROGRESS_BAR_POS, m_nProgressPos);
    }
}

// Symbol: ?TaskDialogCallback@@YAJPEAUHWND__@@I_K_J2@Z
HRESULT CALLBACK TaskDialogCallback(HWND window, UINT notification, WPARAM wParam,
                                    LPARAM lParam, LONG_PTR context) {
    auto* dialog = reinterpret_cast<CTaskDialog*>(context);
    if (!dialog) return E_POINTER;
    switch (notification) {
    case TDN_DIALOG_CONSTRUCTED:
        dialog->m_hWnd = window;
        return dialog->OnCreate();
    case TDN_CREATED:
        dialog->m_hWnd = window;
        dialog->ApplyControlOptions();
        return dialog->OnInit();
    case TDN_NAVIGATED:
        dialog->m_hWnd = window;
        dialog->ApplyControlOptions();
        return dialog->OnNavigatePage();
    case TDN_BUTTON_CLICKED:
        dialog->m_nSelectedCommandID = static_cast<int>(wParam);
        return dialog->OnCommandControlClick(dialog->m_nSelectedCommandID);
    case TDN_RADIO_BUTTON_CLICKED:
        dialog->m_nSelectedRadioButtonID = static_cast<int>(wParam);
        return dialog->OnRadioButtonClick(dialog->m_nSelectedRadioButtonID);
    case TDN_VERIFICATION_CLICKED:
        dialog->m_bVerificationChecked = wParam != 0;
        return dialog->OnVerificationCheckboxClick(dialog->m_bVerificationChecked);
    case TDN_EXPANDO_BUTTON_CLICKED:
        return dialog->OnExpandButtonClick(wParam != 0);
    case TDN_HYPERLINK_CLICKED:
        return dialog->OnHyperlinkClick(CString(reinterpret_cast<const wchar_t*>(lParam)));
    case TDN_TIMER: return dialog->OnTimer(static_cast<long>(wParam));
    case TDN_HELP: return dialog->OnHelp();
    case TDN_DESTROYED: {
        const HRESULT result = dialog->OnDestroy();
        dialog->m_hWnd = nullptr;
        return result;
    }
    default: return S_OK;
    }
}

// Symbol: ?FillStruct@CTaskDialog@@AEAAXAEAU_TASKDIALOGCONFIG@@@Z
void CTaskDialog::FillStruct(TASKDIALOGCONFIG& config) {
    config = {};
    config.cbSize = sizeof(config);
    config.hInstance = AfxGetResourceHandle();
    config.dwFlags = m_nTaskDialogOptions;
    config.dwCommonButtons = m_nCommonButtons;
    config.pszWindowTitle = OptionalText(m_strWindowTitle);
    config.pszMainInstruction = OptionalText(m_strMainInstruction);
    config.pszContent = OptionalText(m_strContent);
    config.pszFooter = OptionalText(m_strFooterText);
    config.pszVerificationText = OptionalText(m_strVerificationText);
    config.pszExpandedInformation = OptionalText(m_strExpandedInfo);
    config.pszExpandedControlText = OptionalText(m_strExpandedControlText);
    config.pszCollapsedControlText = OptionalText(m_strCollapsedControlText);
    if (config.dwFlags & TDF_USE_HICON_MAIN) config.hMainIcon = m_hMainIcon;
    else config.pszMainIcon = m_pszMainIcon;
    if (config.dwFlags & TDF_USE_HICON_FOOTER) config.hFooterIcon = m_hFooterIcon;
    else config.pszFooterIcon = m_pszFooterIcon;
    if (m_nDialogWidth > 0) config.cxWidth = m_nDialogWidth;
    std::unique_ptr<TASKDIALOG_BUTTON[]> buttons(GetButtonData(m_buttons));
    config.pRadioButtons = GetButtonData(m_radios);
    config.pButtons = buttons.release();
    config.cButtons = static_cast<UINT>(m_buttons.GetSize());
    config.cRadioButtons = static_cast<UINT>(m_radios.GetSize());
    config.nDefaultButton = m_nDefaultCommandControl;
    config.nDefaultRadioButton = m_nDefaultRadioButton;
    config.pfCallback = TaskDialogCallback;
    config.lpCallbackData = reinterpret_cast<LONG_PTR>(this);
}

// Symbol: ?FreeStruct@CTaskDialog@@AEAAXAEAU_TASKDIALOGCONFIG@@@Z
void CTaskDialog::FreeStruct(TASKDIALOGCONFIG& config) {
    delete[] config.pButtons;
    delete[] config.pRadioButtons;
    config = {};
}

INT_PTR CTaskDialog::DoModal(HWND parent) {
    auto indirect = TaskDialogIndirectProc();
    if (indirect) {
        TASKDIALOGCONFIG config;
        FillStruct(config);
        config.hwndParent = parent;
        const HRESULT result = indirect(&config, &m_nSelectedCommandID, &m_nSelectedRadioButtonID,
                                        &m_bVerificationChecked);
        FreeStruct(config);
        m_hWnd = nullptr;
        return SUCCEEDED(result) ? m_nSelectedCommandID : -1;
    }

    // Older common controls only support standard MessageBox button sets.
    UINT type = MB_OK;
    if (m_nCommonButtons & TDCBF_YES_BUTTON)
        type = (m_nCommonButtons & TDCBF_CANCEL_BUTTON) ? MB_YESNOCANCEL : MB_YESNO;
    else if (m_nCommonButtons & TDCBF_RETRY_BUTTON) type = MB_RETRYCANCEL;
    else if (m_nCommonButtons & TDCBF_CANCEL_BUTTON) type = MB_OKCANCEL;
    m_nSelectedCommandID = ::MessageBoxW(parent, m_strContent, m_strWindowTitle, type);
    return m_nSelectedCommandID;
}

// Symbol: ?GetCommonButtonCount@CTaskDialog@@MEBAHXZ
int CTaskDialog::GetCommonButtonCount() const {
    int count = 0;
    for (const auto& button : commonButtons)
        if (button.flag & m_nCommonButtons) ++count;
    return count;
}

// Symbol: ?GetCommonButtonFlag@CTaskDialog@@MEBAHH@Z
int CTaskDialog::GetCommonButtonFlag(int id) const {
    for (const auto& button : commonButtons)
        if (button.id == id) return button.flag;
    return 0;
}

// Symbol: ?GetCommonButtonId@CTaskDialog@@MEBAHH@Z
int CTaskDialog::GetCommonButtonId(int flag) const {
    for (const auto& button : commonButtons)
        if (button.flag == flag) return button.id;
    return 0;
}

// Symbol: ?OnCreate@CTaskDialog@@MEAAJXZ
HRESULT CTaskDialog::OnCreate() { return S_OK; }
// Symbol: ?OnInit@CTaskDialog@@MEAAJXZ
HRESULT CTaskDialog::OnInit() { return S_OK; }
// Symbol: ?OnDestroy@CTaskDialog@@MEAAJXZ
HRESULT CTaskDialog::OnDestroy() { return S_OK; }
// Symbol: ?OnCommandControlClick@CTaskDialog@@MEAAJH@Z
HRESULT CTaskDialog::OnCommandControlClick(int) { return S_OK; }
// Symbol: ?OnRadioButtonClick@CTaskDialog@@MEAAJH@Z
HRESULT CTaskDialog::OnRadioButtonClick(int) { return S_OK; }
// Symbol: ?OnVerificationCheckboxClick@CTaskDialog@@MEAAJH@Z
HRESULT CTaskDialog::OnVerificationCheckboxClick(BOOL) { return S_OK; }
// Symbol: ?OnExpandButtonClick@CTaskDialog@@MEAAJH@Z
HRESULT CTaskDialog::OnExpandButtonClick(BOOL) { return S_OK; }
// Symbol: ?OnHelp@CTaskDialog@@MEAAJXZ
HRESULT CTaskDialog::OnHelp() { return S_FALSE; }
// Symbol: ?OnTimer@CTaskDialog@@MEAAJJ@Z
HRESULT CTaskDialog::OnTimer(long) { return S_OK; }
// Symbol: ?OnNavigatePage@CTaskDialog@@MEAAJXZ
HRESULT CTaskDialog::OnNavigatePage() { return S_OK; }

// Symbol: ?OnHyperlinkClick@CTaskDialog@@MEAAJAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
HRESULT CTaskDialog::OnHyperlinkClick(const CString& href) {
    ::ShellExecuteW(m_hWnd, nullptr, href.GetString(), nullptr, nullptr, SW_SHOW);
    return S_OK;
}

// Symbol: ?LoadCommandControls@CTaskDialog@@QEAAXHH@Z
void CTaskDialog::LoadCommandControls(int first, int last) {
    for (INT_PTR id = first; id <= last; ++id) {
        CString label;
        if (label.LoadString(static_cast<UINT>(id))) AddCommandControl(static_cast<int>(id), label);
    }
}

// Symbol: ?LoadRadioButtons@CTaskDialog@@QEAAXHH@Z
void CTaskDialog::LoadRadioButtons(int first, int last) {
    for (INT_PTR id = first; id <= last; ++id) {
        CString label;
        if (label.LoadString(static_cast<UINT>(id))) AddRadioButton(static_cast<int>(id), label);
    }
}

// Symbol: ?AddCommandControl@CTaskDialog@@QEAAXHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HH@Z
void CTaskDialog::AddCommandControl(int id, const CString& caption, BOOL enabled, BOOL elevation) {
    const INT_PTR index = GetButtonIndex(id, m_buttons);
    const BYTE state = static_cast<BYTE>((enabled ? Enabled : 0) | (elevation ? Elevation : 0));
    if (index < 0) m_buttons.Add({id, caption, state});
    else m_buttons[index] = {id, caption, state};
}

// Symbol: ?AddRadioButton@CTaskDialog@@QEAAXHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
void CTaskDialog::AddRadioButton(int id, const CString& caption, BOOL enabled) {
    const INT_PTR index = GetButtonIndex(id, m_radios);
    const BYTE state = enabled ? Enabled : 0;
    if (index < 0) m_radios.Add({id, caption, state});
    else m_radios[index] = {id, caption, state};
}

HRESULT CTaskDialog::AddCommandControl(int id, const wchar_t* caption) {
    if (id <= 0 || !caption) return E_INVALIDARG;
    AddCommandControl(id, CString(caption));
    return S_OK;
}

HRESULT CTaskDialog::AddRadioButton(int id, const wchar_t* caption) {
    if (id <= 0 || !caption) return E_INVALIDARG;
    AddRadioButton(id, CString(caption));
    return S_OK;
}

HRESULT CTaskDialog::AddPushButton(int id, const wchar_t* caption) {
    return AddCommandControl(id, caption);
}

// Symbol: ?RemoveAllCommandControls@CTaskDialog@@QEAAXXZ
void CTaskDialog::RemoveAllCommandControls() {
    m_buttons.RemoveAll();
    m_nDefaultCommandControl = 0;
}

// Symbol: ?RemoveAllRadioButtons@CTaskDialog@@QEAAXXZ
void CTaskDialog::RemoveAllRadioButtons() {
    m_radios.RemoveAll();
    m_nDefaultRadioButton = 0;
}

// Symbol: ?SetCommandControlOptions@CTaskDialog@@QEAAXHHH@Z
void CTaskDialog::SetCommandControlOptions(int id, BOOL enabled, BOOL elevation) {
    const INT_PTR index = GetButtonIndex(id, m_buttons);
    if (index < 0) return;
    m_buttons[index].state = (enabled ? Enabled : 0) | (elevation ? Elevation : 0);
    Notify(TDM_ENABLE_BUTTON, id, enabled);
    Notify(TDM_SET_BUTTON_ELEVATION_REQUIRED_STATE, id, elevation);
}

// Symbol: ?SetRadioButtonOptions@CTaskDialog@@QEAAXHH@Z
void CTaskDialog::SetRadioButtonOptions(int id, BOOL enabled) {
    const INT_PTR index = GetButtonIndex(id, m_radios);
    if (index < 0) return;
    m_radios[index].state = enabled ? Enabled : 0;
    Notify(TDM_ENABLE_RADIO_BUTTON, id, enabled);
}

// Symbol: ?IsCommandControlEnabled@CTaskDialog@@QEBAHH@Z
BOOL CTaskDialog::IsCommandControlEnabled(int id) const {
    const INT_PTR index = GetButtonIndex(id, m_buttons);
    if (index >= 0) return (m_buttons[index].state & Enabled) != 0;
    const int flag = GetCommonButtonFlag(id);
    return (m_nCommonButtons & flag) != 0 && !(m_nButtonDisabled & flag);
}

// Symbol: ?IsRadioButtonEnabled@CTaskDialog@@QEBAHH@Z
BOOL CTaskDialog::IsRadioButtonEnabled(int id) const {
    const INT_PTR index = GetButtonIndex(id, m_radios);
    return index >= 0 && (m_radios[index].state & Enabled) != 0;
}

// Symbol: ?SetCommonButtonOptions@CTaskDialog@@QEAAXHH@Z
void CTaskDialog::SetCommonButtonOptions(int disabled, int elevation) {
    m_nButtonDisabled = disabled;
    m_nButtonElevation = elevation;
    if (!m_hWnd) return;
    for (const auto& button : commonButtons) {
        if (!(button.flag & m_nCommonButtons)) continue;
        const int id = GetCommonButtonId(button.flag);
        Notify(TDM_ENABLE_BUTTON, id, !(disabled & button.flag));
        Notify(TDM_SET_BUTTON_ELEVATION_REQUIRED_STATE, id, (elevation & button.flag) != 0);
    }
}

// Symbol: ?SetCommonButtons@CTaskDialog@@QEAAXHHH@Z
void CTaskDialog::SetCommonButtons(int buttons, int disabled, int elevation) {
    m_nCommonButtons = buttons;
    SetCommonButtonOptions(disabled, elevation);
}

// Symbol: ?SetDefaultCommandControl@CTaskDialog@@QEAAXH@Z
void CTaskDialog::SetDefaultCommandControl(int id) { m_nDefaultCommandControl = id; }
// Symbol: ?SetDefaultRadioButton@CTaskDialog@@QEAAXH@Z
void CTaskDialog::SetDefaultRadioButton(int id) { m_nDefaultRadioButton = id; }
// Symbol: ?SetOptions@CTaskDialog@@QEAAXH@Z
void CTaskDialog::SetOptions(int options) { m_nTaskDialogOptions = options; }
// Symbol: ?GetOptions@CTaskDialog@@QEBAHXZ
int CTaskDialog::GetOptions() const { return m_nTaskDialogOptions; }
// Symbol: ?GetSelectedCommandControlID@CTaskDialog@@QEBAHXZ
int CTaskDialog::GetSelectedCommandControlID() const { return m_nSelectedCommandID; }
// Symbol: ?GetSelectedRadioButtonID@CTaskDialog@@QEBAHXZ
int CTaskDialog::GetSelectedRadioButtonID() const { return m_nSelectedRadioButtonID; }
// Symbol: ?GetVerificationCheckboxState@CTaskDialog@@QEBAHXZ
BOOL CTaskDialog::GetVerificationCheckboxState() const { return m_bVerificationChecked; }

// Symbol: ?SetVerificationCheckbox@CTaskDialog@@QEAAXH@Z
void CTaskDialog::SetVerificationCheckbox(BOOL checked) {
    m_bVerificationChecked = checked;
    if (checked) m_nTaskDialogOptions |= TDF_VERIFICATION_FLAG_CHECKED;
    else m_nTaskDialogOptions &= ~TDF_VERIFICATION_FLAG_CHECKED;
    Notify(TDM_CLICK_VERIFICATION, checked, FALSE);
}

// Symbol: ?SetProgressBarState@CTaskDialog@@QEAAXH@Z
void CTaskDialog::SetProgressBarState(int state) {
    m_nProgressState = state;
    Notify(TDM_SET_PROGRESS_BAR_STATE, state);
}

void CTaskDialog::SetProgressBarPosition(int pos) {
    m_nProgressPos = pos;
    Notify(TDM_SET_PROGRESS_BAR_POS, pos);
}

void CTaskDialog::SetProgressBarRange(int minimum, int maximum) {
    m_nProgressMin = minimum;
    m_nProgressMax = maximum;
    Notify(TDM_SET_PROGRESS_BAR_RANGE, 0, MAKELPARAM(minimum, maximum));
}

void CTaskDialog::SetProgressBarMarquee(BOOL enabled, int speed) {
    m_nProgressState = enabled;
    m_nProgressPos = speed;
    Notify(TDM_SET_PROGRESS_BAR_MARQUEE, enabled, speed);
}

void CTaskDialog::SetDialogWidth(int width) { m_nDialogWidth = width; }

void CTaskDialog::SetMainIcon(HICON icon) {
    m_hMainIcon = icon;
    m_nTaskDialogOptions |= TDF_USE_HICON_MAIN;
    Notify(TDM_UPDATE_ICON, TDIE_ICON_MAIN, reinterpret_cast<LPARAM>(icon));
}

// Symbol: ?SetMainIcon@CTaskDialog@@QEAAXPEB_W@Z
void CTaskDialog::SetMainIcon(const wchar_t* icon) {
    m_pszMainIcon = icon;
    m_nTaskDialogOptions &= ~TDF_USE_HICON_MAIN;
    Notify(TDM_UPDATE_ICON, TDIE_ICON_MAIN, reinterpret_cast<LPARAM>(icon));
}

void CTaskDialog::SetMainIcon(UINT id) { SetMainIcon(MAKEINTRESOURCEW(id)); }

void CTaskDialog::SetFooterIcon(HICON icon) {
    m_hFooterIcon = icon;
    m_nTaskDialogOptions |= TDF_USE_HICON_FOOTER;
    Notify(TDM_UPDATE_ICON, TDIE_ICON_FOOTER, reinterpret_cast<LPARAM>(icon));
}

// Symbol: ?SetFooterIcon@CTaskDialog@@QEAAXPEB_W@Z
void CTaskDialog::SetFooterIcon(const wchar_t* icon) {
    m_pszFooterIcon = icon;
    m_nTaskDialogOptions &= ~TDF_USE_HICON_FOOTER;
    Notify(TDM_UPDATE_ICON, TDIE_ICON_FOOTER, reinterpret_cast<LPARAM>(icon));
}

// Symbol: ?SetContent@CTaskDialog@@QEAAXAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
void CTaskDialog::SetContent(const CString& value) {
    m_strContent = value;
    Notify(TDM_SET_ELEMENT_TEXT, TDE_CONTENT, reinterpret_cast<LPARAM>(m_strContent.GetString()));
}

// Symbol: ?SetMainInstruction@CTaskDialog@@QEAAXAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
void CTaskDialog::SetMainInstruction(const CString& value) {
    m_strMainInstruction = value;
    Notify(TDM_SET_ELEMENT_TEXT, TDE_MAIN_INSTRUCTION, reinterpret_cast<LPARAM>(m_strMainInstruction.GetString()));
}

// Symbol: ?SetWindowTitle@CTaskDialog@@QEAAXAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
void CTaskDialog::SetWindowTitle(const CString& value) {
    m_strWindowTitle = value;
    if (m_hWnd) ::SetWindowTextW(m_hWnd, m_strWindowTitle);
}

// Symbol: ?SetVerificationCheckboxText@CTaskDialog@@QEAAXAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
void CTaskDialog::SetVerificationCheckboxText(const CString& value) { m_strVerificationText = value; }
void CTaskDialog::SetVerificationCheckboxText(const wchar_t* value) { m_strVerificationText = value; }
// Symbol: ?SetFooterText@CTaskDialog@@QEAAXAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
void CTaskDialog::SetFooterText(const wchar_t* value) { SetFooterText(CString(value)); }

void CTaskDialog::SetFooterText(const CString& value) {
    m_strFooterText = value;
    Notify(TDM_SET_ELEMENT_TEXT, TDE_FOOTER, reinterpret_cast<LPARAM>(m_strFooterText.GetString()));
}

// Symbol: ?SetExpansionArea@CTaskDialog@@QEAAXAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@00@Z
void CTaskDialog::SetExpansionArea(const CString& info, const CString& collapsed, const CString& expanded) {
    m_strCollapsedControlText = collapsed;
    m_strExpandedControlText = expanded;
    SetExpandedInformation(info.GetString());
}

void CTaskDialog::SetExpandedInformation(const wchar_t* value) {
    m_strExpandedInfo = value;
    Notify(TDM_SET_ELEMENT_TEXT, TDE_EXPANDED_INFORMATION, reinterpret_cast<LPARAM>(m_strExpandedInfo.GetString()));
}

void CTaskDialog::SetExpandedControlText(const wchar_t* text) { m_strExpandedControlText = text; }
void CTaskDialog::SetCollapsedControlText(const wchar_t* text) { m_strCollapsedControlText = text; }

BOOL CTaskDialog::IsSupported() { return TaskDialogIndirectProc() != nullptr; }

// Symbol: ?IsSupported@CTaskDialog@@SAHXZ
extern "C" BOOL AFXAPI impl__IsSupported_CTaskDialog__SAHXZ() {
    return CTaskDialog::IsSupported();
}

// Symbol: ?ShowDialog@CTaskDialog@@SA_JAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@00HHHH0@Z
extern "C" INT_PTR AFXAPI impl__ShowDialog_CTaskDialog__SA_JAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__00HHHH0_Z(
        const CString* content, const CString* instruction, const CString* title,
        int first, int last, int buttons, int options, const CString* footer) {
    CTaskDialog dialog(*content, *instruction, *title, first, last, buttons, options, *footer);
    return dialog.DoModal();
}
