// CTaskDialog — OpenMFC implementation.
// Sources: cbarcore.cpp, dlgcommon.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/DlgcommonSupport.h"
#include "detail/OleDialogAbi.h"

namespace {
using openmfc::ole_dialog_abi::Call;
INT_PTR RequireTaskButton(const CTaskDialog::CTaskDialogButtonArray& buttons,int id) {
    INT_PTR index=FindTaskDialogButtonIndex(buttons,id);
    if(index<0)AfxThrowInvalidArgException();
    return index;
}
void TaskElement(CTaskDialog* dialog,int element,const CString& text) {
    if(dialog->m_hWnd)::SendMessageW(dialog->m_hWnd,TDM_SET_ELEMENT_TEXT,element,reinterpret_cast<LPARAM>(text.GetString()));
}
}

// Symbol: ?ClickCommandControl@CTaskDialog@@IEBAXH@Z
extern "C" void MS_ABI impl__ClickCommandControl_CTaskDialog__IEBAXH_Z(CTaskDialog* pThis, int id) {
    if(FindTaskDialogButtonIndex(pThis->m_aButtons,id)<0 &&
       !(Call<17,int>(pThis,id)&pThis->m_nCommonButton))AfxThrowInvalidArgException();
    if(pThis->m_hWnd)::SendMessageW(pThis->m_hWnd,TDM_CLICK_BUTTON,id,0);
}
// Symbol: ?ClickRadioButton@CTaskDialog@@IEBAXH@Z
extern "C" void MS_ABI impl__ClickRadioButton_CTaskDialog__IEBAXH_Z(CTaskDialog* pThis, int id) {
    RequireTaskButton(pThis->m_aRadioButtons,id);
    if(pThis->m_hWnd)::SendMessageW(pThis->m_hWnd,TDM_CLICK_RADIO_BUTTON,id,0);
}
// Symbol: ?FillStruct@CTaskDialog@@AEAAXAEAU_TASKDIALOGCONFIG@@@Z
extern "C" void MS_ABI impl__FillStruct_CTaskDialog__AEAAXAEAU_TASKDIALOGCONFIG___Z(CTaskDialog* pThis, TASKDIALOGCONFIG* config) {
    if (config) FillTaskDialogConfig(pThis, *config);
}
// Symbol: ?FreeStruct@CTaskDialog@@AEAAXAEAU_TASKDIALOGCONFIG@@@Z
extern "C" void MS_ABI impl__FreeStruct_CTaskDialog__AEAAXAEAU_TASKDIALOGCONFIG___Z(
    CTaskDialog* pThis, TASKDIALOGCONFIG* config) {
    (void)pThis;
    if (!config) return;
    delete[] config->pButtons;
    delete[] config->pRadioButtons;
    config->pButtons = config->pRadioButtons = nullptr;
}
// Symbol: ?GetButtonData@CTaskDialog@@AEBAPEAU_TASKDIALOG_BUTTON@@AEBV?$CArray@U_CTaskDialogButton@CTaskDialog@@AEBU12@@@@Z
extern "C" TASKDIALOG_BUTTON* MS_ABI impl__GetButtonData_CTaskDialog__AEBAPEAU_TASKDIALOG_BUTTON__AEBV__CArray_U_CTaskDialogButton_CTaskDialog__AEBU12____Z(
    CTaskDialog* pThis, const CTaskDialog::CTaskDialogButtonArray* array) {
    return FirstTaskDialogButton(*array);
}
// Symbol: ?GetButtonIndex@CTaskDialog@@AEBA_JHAEBV?$CArray@U_CTaskDialogButton@CTaskDialog@@AEBU12@@@@Z
extern "C" intptr_t MS_ABI impl__GetButtonIndex_CTaskDialog__AEBA_JHAEBV__CArray_U_CTaskDialogButton_CTaskDialog__AEBU12____Z(
    CTaskDialog* pThis, int id, const CTaskDialog::CTaskDialogButtonArray* array) {
    return FindTaskDialogButtonIndex(*array, id);
}
// Symbol: ?GetCommonButtonCount@CTaskDialog@@MEBAHXZ
extern "C" int MS_ABI impl__GetCommonButtonCount_CTaskDialog__MEBAHXZ(const CTaskDialog* pThis) {
    // NOT-A-STUB: retail RVA 0x142720 returns the six common-button definitions.
    (void)pThis;return 6;
}
// Symbol: ?GetCommonButtonFlag@CTaskDialog@@MEBAHH@Z
extern "C" int MS_ABI impl__GetCommonButtonFlag_CTaskDialog__MEBAHH_Z(const CTaskDialog* pThis, int index) {
    switch (index) {
    case IDOK: return TDCBF_OK_BUTTON;
    case IDCANCEL: return TDCBF_CANCEL_BUTTON;
    case IDRETRY: return TDCBF_RETRY_BUTTON;
    case IDYES: return TDCBF_YES_BUTTON;
    case IDNO: return TDCBF_NO_BUTTON;
    case IDCLOSE: return TDCBF_CLOSE_BUTTON;
    default: return 0;
    }
}
// Symbol: ?GetCommonButtonId@CTaskDialog@@MEBAHH@Z
extern "C" int MS_ABI impl__GetCommonButtonId_CTaskDialog__MEBAHH_Z(const CTaskDialog* pThis, int index) {
    return CommonButtonId(index);
}
// GetRuntimeClass/GetThisClass for CTaskDialog live in core/dialog/RuntimeClasses.cpp
// (classCTaskDialog: size 240, schema 0xFFFF, base CObject), matching the retail
// descriptor at 0x1803131a0 in mfc140u.dll. (CTaskDialog is exported only from the
// Unicode build, so it has no mfc140.dll counterpart.) The copies that used to be here
// returned g_classCTaskDialog, sized sizeof(the repo CTaskDialog) = 200.
// Symbol: ?IsCommandControlEnabled@CTaskDialog@@QEBAHH@Z
extern "C" int MS_ABI impl__IsCommandControlEnabled_CTaskDialog__QEBAHH_Z(const CTaskDialog* pThis, int id) {
    INT_PTR index=FindTaskDialogButtonIndex(pThis->m_aButtons,id);
    int flag=Call<17,int>(pThis,id);
    if(index>=0)return (pThis->m_aButtons[index].cState&1)!=0;
    if(!(flag&pThis->m_nCommonButton))AfxThrowInvalidArgException();
    return !(flag&pThis->m_nButtonDisabled);
}
// Symbol: ?IsRadioButtonEnabled@CTaskDialog@@QEBAHH@Z
extern "C" int MS_ABI impl__IsRadioButtonEnabled_CTaskDialog__QEBAHH_Z(const CTaskDialog* pThis, int id) {
    auto index=RequireTaskButton(pThis->m_aRadioButtons,id);
    return (pThis->m_aRadioButtons[index].cState&1)!=0;
}
// Retail 0x141470 / 0x141560: replace the array with resources in the
// inclusive range, skipping resource ids with no string.
static void LoadTaskButtons(CTaskDialog* dialog,CTaskDialog::CTaskDialogButtonArray& buttons,int first,int last) {
    if(first<0 || last<0 || first>last || dialog->m_hWnd)AfxThrowInvalidArgException();
    buttons.RemoveAll();
    for(int id=first;id<=last;++id) {
        CString text;
        if(text.LoadString(id)) AddTaskDialogButton(buttons,id,text,TRUE);
    }
}
// Symbol: ?LoadCommandControls@CTaskDialog@@QEAAXHH@Z
extern "C" void MS_ABI impl__LoadCommandControls_CTaskDialog__QEAAXHH_Z(CTaskDialog* pThis,int first,int last) {
    LoadTaskButtons(pThis,pThis->m_aButtons,first,last);
}
// Symbol: ?LoadRadioButtons@CTaskDialog@@QEAAXHH@Z
extern "C" void MS_ABI impl__LoadRadioButtons_CTaskDialog__QEAAXHH_Z(CTaskDialog* pThis,int first,int last) {
    LoadTaskButtons(pThis,pThis->m_aRadioButtons,first,last);
}
// Symbol: ?NavigateTo@CTaskDialog@@IEBAXAEAV1@@Z
extern "C" void MS_ABI impl__NavigateTo_CTaskDialog__IEBAXAEAV1__Z(CTaskDialog* pThis, CTaskDialog* other) {
    TASKDIALOGCONFIG config{};
    FillTaskDialogConfig(other,config);
    if(pThis->m_hWnd)::SendMessageW(pThis->m_hWnd,TDM_NAVIGATE_PAGE,0,reinterpret_cast<LPARAM>(&config));
    impl__FreeStruct_CTaskDialog__AEAAXAEAU_TASKDIALOGCONFIG___Z(other,&config);
}
// Retail CTaskDialog vftable: 0x180313108 in mfc140u.dll (RVA 0x313108 (mfc140u); slot 0 is
// CTaskDialog::GetRuntimeClass, slots 16-18 are GetCommonButtonId/Flag/Count). Slots 0-4 are the
// CObject virtuals (2-4 = Serialize/AssertValid/Dump, all folded to a bare `ret`), so the eleven
// HRESULT handlers of afxtaskdialog.h occupy slots 5..15 in declaration order (corroborated by
// ?TaskDialogCallback@@YAJPEAUHWND__@@I_K_J2@Z, RVA 0x140a60 (mfc140u), which dispatches
// TDN_HYPERLINK_CLICKED through vtable +0x60, TDN_TIMER through +0x70 and TDN_NAVIGATED through
// +0x78). Every handler is a named mfc140u export, and the mfc140u export table resolves each one
// to the same RVA its vftable slot holds; mfc140u_rva_symbols.json (one name per RVA) just lists
// the folded ones under another symbol, and omits the unfolded OnHyperlinkClick entirely.
//
// Notify uses the HWND learned by TaskDialogCallback (retail 0x1427e0).
// Symbol: ?Notify@CTaskDialog@@AEBAXI_K_J@Z
// Retail, RVA 0x1427e0 (mfc140u): `if (m_hWnd /* +0x8 */) ::SendMessageW(m_hWnd, uMsg, wParam,
// lParam);` (USER32!SendMessageW).
extern "C" void MS_ABI impl__Notify_CTaskDialog__AEBAXI_K_J_Z(const CTaskDialog* p, UINT msg, uintptr_t w, intptr_t l) {
    if (p->m_hWnd) ::SendMessageW(p->m_hWnd, msg, w, l);
}
// Symbol: ?OnCommandControlClick@CTaskDialog@@MEAAJH@Z
extern "C" intptr_t MS_ABI impl__OnCommandControlClick_CTaskDialog__MEAAJH_Z(CTaskDialog* pThis, int id) {
    (void)pThis; (void)id;
    return S_OK;
}
// Symbol: ?OnCreate@CTaskDialog@@MEAAJXZ
extern "C" intptr_t MS_ABI impl__OnCreate_CTaskDialog__MEAAJXZ(CTaskDialog* pThis) {
    if (!pThis) return E_POINTER;
    return S_OK;
}
// Symbol: ?OnDestroy@CTaskDialog@@MEAAJXZ
extern "C" intptr_t MS_ABI impl__OnDestroy_CTaskDialog__MEAAJXZ(CTaskDialog* pThis) {
    return S_OK;
}
// Symbol: ?OnExpandButtonClick@CTaskDialog@@MEAAJH@Z
extern "C" intptr_t MS_ABI impl__OnExpandButtonClick_CTaskDialog__MEAAJH_Z(CTaskDialog* pThis, int expanded) {
    (void)pThis; (void)expanded;
    return S_OK;
}
// Symbol: ?OnHelp@CTaskDialog@@MEAAJXZ
// Retail: vftable slot 13 -> RVA 0x3a60 (mfc140u), `mov $0x1,%eax; ret` (a COMDAT-folded body
// shared with other exports), i.e. the base handler returns S_FALSE, not S_OK.
extern "C" intptr_t MS_ABI impl__OnHelp_CTaskDialog__MEAAJXZ(CTaskDialog*) {
    return S_FALSE;
}
// Symbol: ?OnHyperlinkClick@CTaskDialog@@MEAAJAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
// Retail: vftable slot 12 -> RVA 0x142910 (mfc140u), which is this export's own entry (not folded):
//     ::ShellExecuteW(m_hWnd /* +0x8 */, NULL, strHref /* CString data ptr */, NULL, NULL, 5 /* SW_SHOW */);
//     return S_OK;
// (the call goes through delay-load slot 0x1803e91b8 in mfc140u = SHELL32!ShellExecuteW; the
// ShellExecuteW result is discarded and S_OK returned unconditionally.)
extern "C" intptr_t MS_ABI impl__OnHyperlinkClick_CTaskDialog__MEAAJAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CTaskDialog* pThis, const CString* strHref) {
    (void)pThis;
    // Retail dereferences strHref unconditionally (`mov (%rdx),%r8`); a const CString& is never NULL.
    ::ShellExecuteW(pThis->m_hWnd, nullptr, (LPCWSTR)*strHref, nullptr, nullptr, SW_SHOW);
    return S_OK;
}
// Symbol: ?OnInit@CTaskDialog@@MEAAJXZ
// Retail: vftable slot 6 -> RVA 0x71e0 (mfc140u), `xor %eax,%eax; ret` (COMDAT-folded; the map
// names that address ?AddRef@COleUILinkInfo@@UEAAKXZ). The base handler does nothing and returns S_OK.
extern "C" intptr_t MS_ABI impl__OnInit_CTaskDialog__MEAAJXZ(CTaskDialog*) {
    return S_OK;
}
// Symbol: ?OnNavigatePage@CTaskDialog@@MEAAJXZ
// Retail: vftable slot 15 -> RVA 0x71e0 (mfc140u), `xor %eax,%eax; ret`: does nothing, returns S_OK.
extern "C" intptr_t MS_ABI impl__OnNavigatePage_CTaskDialog__MEAAJXZ(CTaskDialog*) {
    return S_OK;
}
// Symbol: ?OnRadioButtonClick@CTaskDialog@@MEAAJH@Z
extern "C" intptr_t MS_ABI impl__OnRadioButtonClick_CTaskDialog__MEAAJH_Z(CTaskDialog* pThis, int id) {
    (void)pThis; (void)id;
    return S_OK;
}
// Symbol: ?OnTimer@CTaskDialog@@MEAAJJ@Z
// Retail: vftable slot 14 -> RVA 0x71e0 (mfc140u), `xor %eax,%eax; ret`: ignores lTime, returns S_OK.
// (Parameter is `long` per the mangled `J`; it was previously declared intptr_t.)
extern "C" intptr_t MS_ABI impl__OnTimer_CTaskDialog__MEAAJJ_Z(CTaskDialog*, long) {
    return S_OK;
}
// Symbol: ?OnVerificationCheckboxClick@CTaskDialog@@MEAAJH@Z
extern "C" intptr_t MS_ABI impl__OnVerificationCheckboxClick_CTaskDialog__MEAAJH_Z(CTaskDialog* pThis, int checked) {
    (void)pThis; (void)checked;
    return S_OK;
}
// Symbol: ?RemoveAllCommandControls@CTaskDialog@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAllCommandControls_CTaskDialog__QEAAXXZ(CTaskDialog* pThis) {
    if(pThis->m_hWnd)AfxThrowInvalidArgException();
    pThis->m_aButtons.RemoveAll();
}
// Symbol: ?RemoveAllRadioButtons@CTaskDialog@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAllRadioButtons_CTaskDialog__QEAAXXZ(CTaskDialog* pThis) {
    if(pThis->m_hWnd)AfxThrowInvalidArgException();
    pThis->m_aRadioButtons.RemoveAll();
}
// Symbol: ?SetCommandControlOptions@CTaskDialog@@QEAAXHHH@Z
extern "C" void MS_ABI impl__SetCommandControlOptions_CTaskDialog__QEAAXHHH_Z(CTaskDialog* pThis, int id, int enabled, int elevation) {
    auto index=RequireTaskButton(pThis->m_aButtons,id);
    auto& button=pThis->m_aButtons[index];
    button.cState=BYTE((button.cState&~3)|(enabled?1:0)|(elevation?2:0));
    int flag=Call<17,int>(pThis,id);
    if(flag) {
        if(enabled)pThis->m_nButtonDisabled&=~flag;else pThis->m_nButtonDisabled|=flag;
        // Retail 0x141fdf uses the literal bit 2 for this elevation-mask update.
        if(elevation)pThis->m_nButtonElevation|=2;else pThis->m_nButtonElevation&=~2;
    }
    if(pThis->m_hWnd) {
        ::SendMessageW(pThis->m_hWnd,TDM_ENABLE_BUTTON,id,enabled);
        ::SendMessageW(pThis->m_hWnd,TDM_SET_BUTTON_ELEVATION_REQUIRED_STATE,id,elevation);
    }
}
// Symbol: ?SetCommonButtonOptions@CTaskDialog@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetCommonButtonOptions_CTaskDialog__QEAAXHH_Z(
    CTaskDialog* pThis, int commonButton, int bEnable) {
    // Retail RVA 0x1419d0 validates/mutates each definition before storing masks.
    int flag=1;
    for(int i=0;i<Call<18,int>(pThis);++i,flag<<=1) {
        if(pThis->m_nCommonButton&flag) {
            int id=Call<16,int>(pThis,flag);
            auto index=FindTaskDialogButtonIndex(pThis->m_aButtons,id);
            if(index>=0) {
                auto& state=pThis->m_aButtons[index].cState;
                state=BYTE((state&~3)|((commonButton&flag)?0:1)|((bEnable&flag)?2:0));
            }
            if(pThis->m_hWnd) {
                ::SendMessageW(pThis->m_hWnd,TDM_ENABLE_BUTTON,id,(commonButton&flag)==0);
                ::SendMessageW(pThis->m_hWnd,TDM_SET_BUTTON_ELEVATION_REQUIRED_STATE,id,(bEnable&flag)!=0);
            }
        } else if((commonButton&flag)||(bEnable&flag))AfxThrowInvalidArgException();
    }
    pThis->m_nButtonDisabled=commonButton;
    pThis->m_nButtonElevation=bEnable;
}
// Symbol: ?SetCommonButtons@CTaskDialog@@QEAAXHHH@Z
extern "C" void MS_ABI impl__SetCommonButtons_CTaskDialog__QEAAXHHH_Z(CTaskDialog* pThis, int buttons, int disabled, int elevation) {
    if(pThis->m_hWnd)AfxThrowInvalidArgException();
    pThis->m_nCommonButton=buttons;
    if(disabled && !(disabled&buttons))AfxThrowInvalidArgException();
    pThis->m_nButtonDisabled=disabled;
    if(elevation && !(elevation&buttons))AfxThrowInvalidArgException();
    pThis->m_nButtonElevation=elevation;
}
// Symbol: ?SetDefaultCommandControl@CTaskDialog@@QEAAXH@Z
extern "C" void MS_ABI impl__SetDefaultCommandControl_CTaskDialog__QEAAXH_Z(CTaskDialog* pThis, int id) {
    if(pThis->m_hWnd)AfxThrowInvalidArgException();
    if(FindTaskDialogButtonIndex(pThis->m_aButtons,id)<0 &&
       !(Call<17,int>(pThis,id)&pThis->m_nCommonButton))AfxThrowInvalidArgException();
    pThis->m_nDefaultCommandControl=id;
}
// Symbol: ?SetDefaultRadioButton@CTaskDialog@@QEAAXH@Z
extern "C" void MS_ABI impl__SetDefaultRadioButton_CTaskDialog__QEAAXH_Z(CTaskDialog* pThis, int id) {
    if(pThis->m_hWnd)AfxThrowInvalidArgException();
    RequireTaskButton(pThis->m_aRadioButtons,id);
    pThis->m_nDefaultRadioButton=id;
}
// Symbol: ?SetExpansionArea@CTaskDialog@@QEAAXAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@00@Z
extern "C" void MS_ABI impl__SetExpansionArea_CTaskDialog__QEAAXAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__00_Z(
    CTaskDialog* pThis, const CString* expanded, const CString* expandedControl, const CString* collapsedControl) {
    pThis->m_strCollapse=*expandedControl; // collapsed label at +0xc8
    pThis->m_strExpand=*collapsedControl; // expanded label at +0xc0
    pThis->m_strInformation=*expanded;
    TaskElement(pThis,TDE_EXPANDED_INFORMATION,pThis->m_strInformation);
}
// Symbol: ?SetProgressBarState@CTaskDialog@@QEAAXH@Z
extern "C" void MS_ABI impl__SetProgressBarState_CTaskDialog__QEAAXH_Z(CTaskDialog* pThis, int state) {
    if (!pThis) return;
    // Retail 0x141e00.
    if(pThis->m_hWnd && (pThis->m_nFlags&0x600)!=0x200)AfxThrowInvalidArgException();
    pThis->m_nFlags=(pThis->m_nFlags&~0x400)|0x200;
    pThis->m_nProgressState = state;
    if(pThis->m_hWnd)::SendMessageW(pThis->m_hWnd,TDM_SET_PROGRESS_BAR_STATE,state,0);
}
// Symbol: ?SetRadioButtonOptions@CTaskDialog@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetRadioButtonOptions_CTaskDialog__QEAAXHH_Z(CTaskDialog* pThis, int id, int enabled) {
    auto index=RequireTaskButton(pThis->m_aRadioButtons,id);
    auto& button=pThis->m_aRadioButtons[index];
    button.cState=BYTE((button.cState&~1)|(enabled?1:0));
    if(pThis->m_hWnd)::SendMessageW(pThis->m_hWnd,TDM_ENABLE_RADIO_BUTTON,id,enabled);
}
// Symbol: ?SetVerificationCheckbox@CTaskDialog@@QEAAXH@Z
extern "C" void MS_ABI impl__SetVerificationCheckbox_CTaskDialog__QEAAXH_Z(CTaskDialog* pThis, int checked) {
    if(pThis->m_strVerification.IsEmpty())AfxThrowInvalidArgException();
    pThis->m_bVerified=checked;
    if(checked)pThis->m_nFlags|=TDF_VERIFICATION_FLAG_CHECKED;
    else pThis->m_nFlags&=~TDF_VERIFICATION_FLAG_CHECKED;
    if(pThis->m_hWnd)::SendMessageW(pThis->m_hWnd,TDM_CLICK_VERIFICATION,checked,0);
}
CTaskDialog::CTaskDialog(const wchar_t* pszContent, const wchar_t* pszMainInstruction,
                          const wchar_t* pszWindowTitle, int nCommonButtons, int nTaskDialogOptions)
    : m_hWnd(nullptr), m_nCommonButton(nCommonButtons), m_nButtonDisabled(0), m_nButtonElevation(0),
      m_nFlags(nTaskDialogOptions), m_nWidth(0), m_nDefaultCommandControl(0), m_nDefaultRadioButton(0),
      m_mainIcon{}, m_footerIcon{}, m_nProgressRangeMin(0), m_nProgressRangeMax(100),
      m_nProgressState(PBST_NORMAL), m_nProgressPos(0), m_bVerified((nTaskDialogOptions & TDF_VERIFICATION_FLAG_CHECKED)!=0),
      m_nRadioId(0), m_nButtonId(0) {
    // Retail constructor 0x140e20.
    if (pszContent) m_strContent = pszContent;
    if (pszMainInstruction) m_strMainInstruction = pszMainInstruction;
    if (pszWindowTitle) m_strTitle = pszWindowTitle;
    openmfc::ole_dialog_abi::Install(this, g_retailVft_CTaskDialog);
}
CTaskDialog::~CTaskDialog() {
    openmfc::ole_dialog_abi::Install(this, g_retailVft_CTaskDialog);
}
void CTaskDialog::SetDialogWidth(int nWidth) {
    if(nWidth<0 || m_hWnd)AfxThrowInvalidArgException();
    m_nWidth=nWidth;
}
void CTaskDialog::SetMainIcon(HICON hMainIcon) {
    if(!hMainIcon || (m_hWnd && !(m_nFlags&TDF_USE_HICON_MAIN)))AfxThrowInvalidArgException();
    m_nFlags|=TDF_USE_HICON_MAIN;m_mainIcon.hIcon=hMainIcon;
    if(m_hWnd)::SendMessageW(m_hWnd,TDM_UPDATE_ICON,TDIE_ICON_MAIN,reinterpret_cast<LPARAM>(hMainIcon));
}
void CTaskDialog::SetMainIcon(UINT nMainIconID) {
    SetMainIcon(MAKEINTRESOURCEW(nMainIconID));
}
void CTaskDialog::SetFooterIcon(HICON hFooterIcon) {
    if(!hFooterIcon || (m_hWnd && !(m_nFlags&TDF_USE_HICON_FOOTER)))AfxThrowInvalidArgException();
    m_nFlags|=TDF_USE_HICON_FOOTER;m_footerIcon.hIcon=hFooterIcon;
    if(m_hWnd)::SendMessageW(m_hWnd,TDM_UPDATE_ICON,TDIE_ICON_FOOTER,reinterpret_cast<LPARAM>(hFooterIcon));
}
void CTaskDialog::SetFooterText(const wchar_t* pszFooterText) {
    m_strFooter=pszFooterText;
    TaskElement(this,TDE_FOOTER,m_strFooter);
}
void CTaskDialog::SetVerificationCheckboxText(const wchar_t* pszText) {
    if(m_hWnd)AfxThrowInvalidArgException();
    m_strVerification=pszText;
}
void CTaskDialog::SetExpandedInformation(const wchar_t* pszText) {
    m_strInformation=pszText;
    TaskElement(this,TDE_EXPANDED_INFORMATION,m_strInformation);
}
void CTaskDialog::SetExpandedControlText(const wchar_t* pszText) {
    if (pszText) m_strExpand = pszText;
}
void CTaskDialog::SetCollapsedControlText(const wchar_t* pszText) {
    if (pszText) m_strCollapse = pszText;
}
void CTaskDialog::SetProgressBarRange(int nMin, int nMax) {
    // Retail 0x141d20.
    if(nMin>=nMax || (m_hWnd && (m_nFlags&0x600)!=0x200))AfxThrowInvalidArgException();
    m_nFlags=(m_nFlags&~0x400)|0x200;
    m_nProgressRangeMin = nMin;
    m_nProgressRangeMax = nMax;
    if(m_hWnd)::SendMessageW(m_hWnd,TDM_SET_PROGRESS_BAR_RANGE,0,MAKELPARAM(nMin,nMax));
}
void CTaskDialog::SetProgressBarPosition(int nPos) {
    // Retail 0x141d90.
    if(nPos<m_nProgressRangeMin || nPos>m_nProgressRangeMax || (m_hWnd && (m_nFlags&0x600)!=0x200))AfxThrowInvalidArgException();
    m_nFlags=(m_nFlags&~0x400)|0x200;
    m_nProgressPos = nPos;
    if(m_hWnd)::SendMessageW(m_hWnd,TDM_SET_PROGRESS_BAR_POS,nPos,0);
}
void CTaskDialog::SetProgressBarMarquee(BOOL bMarquee, int nSpeed) {
    if(nSpeed<0 || (m_hWnd && (m_nFlags&0x600)!=0x600))AfxThrowInvalidArgException();
    m_nFlags|=0x600;m_nProgressState=bMarquee;m_nProgressPos=nSpeed;
    if(m_hWnd)::SendMessageW(m_hWnd,TDM_SET_PROGRESS_BAR_MARQUEE,bMarquee,nSpeed);
}
HRESULT CTaskDialog::AddCommandControl(int nCommandID, const wchar_t* pszLabel) {
    if(m_hWnd)AfxThrowInvalidArgException();
    AddTaskDialogButton(m_aButtons,nCommandID,pszLabel,TRUE);
    return S_OK;
}
HRESULT CTaskDialog::AddRadioButton(int nRadioButtonID, const wchar_t* pszLabel) {
    if(m_hWnd)AfxThrowInvalidArgException();
    AddTaskDialogButton(m_aRadioButtons,nRadioButtonID,pszLabel,TRUE);
    return S_OK;
}
HRESULT CTaskDialog::AddPushButton(int nButtonID, const wchar_t* pszLabel) {
    if(m_hWnd)AfxThrowInvalidArgException();
    AddTaskDialogButton(m_aButtons,nButtonID,pszLabel,TRUE);
    return S_OK;
}
int CTaskDialog::DoModal(HWND hWndParent) {
    // Retail RVA 0x142800 keeps callback-visible outputs in the object.
    if(m_hWnd)AfxThrowInvalidArgException();
    TASKDIALOGCONFIG config{};config.hwndParent=hWndParent;
    FillTaskDialogConfig(this,config);
    using Function=HRESULT(WINAPI*)(const TASKDIALOGCONFIG*,int*,int*,BOOL*);
    HMODULE module=::GetModuleHandleW(L"comctl32.dll");
    auto invoke=module?reinterpret_cast<Function>(::GetProcAddress(module,"TaskDialogIndirect")):nullptr;
    HRESULT result=invoke?invoke(&config,&m_nButtonId,&m_nRadioId,&m_bVerified):E_FAIL;
    impl__FreeStruct_CTaskDialog__AEAAXAEAU_TASKDIALOGCONFIG___Z(this,&config);
    return result==S_OK?m_nButtonId:-1;
}
// Symbol: ??0CTaskDialog@@QEAA@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@00HH0@Z
extern "C" void MS_ABI impl___0CTaskDialog__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__00HH0_Z(
    CTaskDialog* pThis, const CString* p0, const CString* p1, const CString* p2, int p3, int p4, const CString* p5) {
    new(pThis) CTaskDialog(*p0, *p1, *p2, p3, p4, p5 ? *p5 : CString());
}
// Symbol: ??0CTaskDialog@@QEAA@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@00HHHH0@Z
extern "C" void MS_ABI impl___0CTaskDialog__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__00HHHH0_Z(
    CTaskDialog* pThis, const CString* p0, const CString* p1, const CString* p2, int p3, int p4, int p5, int p6, const CString* p7) {
    new(pThis) CTaskDialog(*p0, *p1, *p2, p3, p4, p5, p6, p7 ? *p7 : CString());
}
// Symbol: ?SetContent@CTaskDialog@@QEAAXAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__SetContent_CTaskDialog__QEAAXAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CTaskDialog* pThis, const CString* p0) {
    pThis->m_strContent=*p0;
    TaskElement(pThis,TDE_CONTENT,pThis->m_strContent);
}
// Symbol: ?SetMainInstruction@CTaskDialog@@QEAAXAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__SetMainInstruction_CTaskDialog__QEAAXAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CTaskDialog* pThis, const CString* p0) {
    pThis->m_strMainInstruction=*p0;
    TaskElement(pThis,TDE_MAIN_INSTRUCTION,pThis->m_strMainInstruction);
}
// Symbol: ?SetWindowTitle@CTaskDialog@@QEAAXAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__SetWindowTitle_CTaskDialog__QEAAXAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CTaskDialog* pThis, const CString* p0) {
    pThis->m_strTitle=*p0;
    if(pThis->m_hWnd)::SetWindowTextW(pThis->m_hWnd,pThis->m_strTitle);
}
// Symbol: ?SetOptions@CTaskDialog@@QEAAXH@Z
extern "C" void MS_ABI impl__SetOptions_CTaskDialog__QEAAXH_Z(CTaskDialog* pThis, int p0) {
    if (pThis) pThis->SetOptions(p0);
}
// Symbol: ?GetOptions@CTaskDialog@@QEBAHXZ
extern "C" int MS_ABI impl__GetOptions_CTaskDialog__QEBAHXZ(const CTaskDialog* pThis) {
    return pThis ? pThis->GetOptions() : 0;
}
// Symbol: ?GetVerificationCheckboxState@CTaskDialog@@QEBAHXZ
extern "C" int MS_ABI impl__GetVerificationCheckboxState_CTaskDialog__QEBAHXZ(const CTaskDialog* pThis) {
    return pThis ? pThis->GetVerificationCheckboxState() : FALSE;
}
// Symbol: ?GetSelectedCommandControlID@CTaskDialog@@QEBAHXZ
extern "C" int MS_ABI impl__GetSelectedCommandControlID_CTaskDialog__QEBAHXZ(const CTaskDialog* pThis) {
    return pThis ? pThis->GetSelectedCommandControlID() : 0;
}
// Symbol: ?GetSelectedRadioButtonID@CTaskDialog@@QEBAHXZ
extern "C" int MS_ABI impl__GetSelectedRadioButtonID_CTaskDialog__QEBAHXZ(const CTaskDialog* pThis) {
    return pThis ? pThis->GetSelectedRadioButtonID() : 0;
}
// Symbol: ?SetFooterText@CTaskDialog@@QEAAXAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__SetFooterText_CTaskDialog__QEAAXAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CTaskDialog* pThis, const CString* p0) {
    if (pThis && p0) pThis->SetFooterText(*p0);
}
// Symbol: ?SetVerificationCheckboxText@CTaskDialog@@QEAAXAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__SetVerificationCheckboxText_CTaskDialog__QEAAXAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CTaskDialog* pThis, const CString* p0) {
    if (pThis && p0) pThis->SetVerificationCheckboxText(*p0);
}
// Symbol: ?SetMainIcon@CTaskDialog@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetMainIcon_CTaskDialog__QEAAXPEB_W_Z(CTaskDialog* pThis, const wchar_t* p0) {
    if (pThis) pThis->SetMainIcon(p0);
}
// Symbol: ?SetFooterIcon@CTaskDialog@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetFooterIcon_CTaskDialog__QEAAXPEB_W_Z(CTaskDialog* pThis, const wchar_t* p0) {
    if (pThis) pThis->SetFooterIcon(p0);
}
// Symbol: ?AddCommandControl@CTaskDialog@@QEAAXHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HH@Z
extern "C" void MS_ABI impl__AddCommandControl_CTaskDialog__QEAAXHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HH_Z(
    CTaskDialog* pThis, int p0, const CString* p1, int p2, int p3) {
    if (pThis && p1) pThis->AddCommandControl(p0, *p1, p2, p3);
}
// Symbol: ?AddRadioButton@CTaskDialog@@QEAAXHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" void MS_ABI impl__AddRadioButton_CTaskDialog__QEAAXHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    CTaskDialog* pThis, int p0, const CString* p1, int p2) {
    if (pThis && p1) pThis->AddRadioButton(p0, *p1, p2);
}
// Symbol: ?IsSupported@CTaskDialog@@SAHXZ
extern "C" int MS_ABI impl__IsSupported_CTaskDialog__SAHXZ() {
    return CTaskDialog::IsSupported();
}
// Symbol: ?ShowDialog@CTaskDialog@@SA_JAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@00HHHH0@Z
extern "C" __int64 MS_ABI impl__ShowDialog_CTaskDialog__SA_JAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__00HHHH0_Z(
    const CString* p0, const CString* p1, const CString* p2, int p3, int p4, int p5, int p6, const CString* p7) {
    CTaskDialog td(*p0, *p1, *p2, p3, p4, p5, p6, p7 ? *p7 : CString());
    return td.DoModal(nullptr);
}
CTaskDialog::CTaskDialog(const CString& strContent, const CString& strMainInstruction,
                         const CString& strWindowTitle, int nCommonButtons,
                         int nTaskDialogOptions, const CString& strFooter)
    : CTaskDialog((const wchar_t*)strContent, (const wchar_t*)strMainInstruction,
                  (const wchar_t*)strWindowTitle, nCommonButtons, nTaskDialogOptions) {
    if (!strFooter.IsEmpty()) {
        m_strFooter = strFooter;
    }
}
CTaskDialog::CTaskDialog(const CString& strContent, const CString& strMainInstruction,
                         const CString& strWindowTitle, int nCommonButtons,
                         int last, int common, int options, const CString& strFooter)
    : CTaskDialog(strContent, strMainInstruction, strWindowTitle, common, options, strFooter) {
    impl__LoadCommandControls_CTaskDialog__QEAAXHH_Z(this, nCommonButtons, last);
}
void CTaskDialog::SetMainIcon(const wchar_t* pszMainIcon) {
    if(!pszMainIcon || (m_hWnd && (m_nFlags&TDF_USE_HICON_MAIN)))AfxThrowInvalidArgException();
    m_nFlags&=~TDF_USE_HICON_MAIN;m_mainIcon.pszIcon=pszMainIcon;
    if(m_hWnd)::SendMessageW(m_hWnd,TDM_UPDATE_ICON,TDIE_ICON_MAIN,reinterpret_cast<LPARAM>(pszMainIcon));
}
void CTaskDialog::SetFooterIcon(const wchar_t* pszFooterIcon) {
    if(!pszFooterIcon || (m_hWnd && (m_nFlags&TDF_USE_HICON_FOOTER)))AfxThrowInvalidArgException();
    m_nFlags&=~TDF_USE_HICON_FOOTER;m_footerIcon.pszIcon=pszFooterIcon;
    if(m_hWnd)::SendMessageW(m_hWnd,TDM_UPDATE_ICON,TDIE_ICON_FOOTER,reinterpret_cast<LPARAM>(pszFooterIcon));
}
void CTaskDialog::SetFooterText(const CString& strFooterText) {
    m_strFooter=strFooterText;
    TaskElement(this,TDE_FOOTER,m_strFooter);
}
void CTaskDialog::SetVerificationCheckboxText(const CString& strText) {
    if(m_hWnd)AfxThrowInvalidArgException();
    m_strVerification=strText;
}
void CTaskDialog::AddCommandControl(int nCommandID, const CString& strLabel, int enabled, int elevation) {
    if(m_hWnd)AfxThrowInvalidArgException();
    AddTaskDialogButton(m_aButtons,nCommandID,strLabel,enabled,elevation);
}
void CTaskDialog::AddRadioButton(int nRadioButtonID, const CString& strLabel, int enabled) {
    if(m_hWnd)AfxThrowInvalidArgException();
    AddTaskDialogButton(m_aRadioButtons,nRadioButtonID,strLabel,enabled,0);
}
void CTaskDialog::SetOptions(int nTaskDialogOptions) {
    if (m_hWnd) AfxThrowInvalidArgException();
    m_nFlags = nTaskDialogOptions;
    if (m_nFlags & TDF_VERIFICATION_FLAG_CHECKED) m_bVerified=TRUE;
}
int CTaskDialog::GetOptions() const {
    return m_nFlags;
}
BOOL CTaskDialog::IsSupported() {
    HMODULE hComctl = ::GetModuleHandleW(L"comctl32.dll");
    if (!hComctl) {
        hComctl = ::LoadLibraryW(L"comctl32.dll");
    }
    return hComctl && (::GetProcAddress(hComctl, "TaskDialogIndirect") != nullptr);
}

IMPLEMENT_DYNAMIC(CTaskDialog, CObject)

// Retail callback 0x140a60: update the retail members before invoking each
// override, and apply options when Windows supplies the dialog's HWND.
extern "C" long __cdecl OpenMfcTaskDialogCallback(HWND hwnd,UINT message,WPARAM w,LPARAM l,LONG_PTR data) {
    auto* p = reinterpret_cast<CTaskDialog*>(data);
    if (!p) AfxThrowInvalidArgException();
    using namespace openmfc::ole_dialog_abi;
    switch (message) {
    case TDN_CREATED: return Call<5,HRESULT>(p);
    case TDN_NAVIGATED: return Call<15,HRESULT>(p);
    case TDN_BUTTON_CLICKED: p->m_nButtonId=int(w); return Call<8,HRESULT>(p,int(w));
    case TDN_HYPERLINK_CLICKED: { CString href(reinterpret_cast<LPCWSTR>(l)); return Call<12,HRESULT>(p,&href); }
    case TDN_TIMER: return Call<14,HRESULT>(p,LONG(w));
    case TDN_DESTROYED: { HRESULT hr=Call<7,HRESULT>(p);p->m_hWnd=nullptr;return hr; }
    case TDN_RADIO_BUTTON_CLICKED: p->m_nRadioId=int(w);return Call<9,HRESULT>(p,int(w));
    case TDN_VERIFICATION_CLICKED: p->m_bVerified=int(w);return Call<10,HRESULT>(p,int(w));
    case TDN_HELP: return Call<13,HRESULT>(p);
    case TDN_EXPANDO_BUTTON_CLICKED: return Call<11,HRESULT>(p,BOOL(w!=0));
    case TDN_DIALOG_CONSTRUCTED:
        p->m_hWnd=hwnd;
        if (p->m_nFlags&TDF_SHOW_PROGRESS_BAR) {
            if (p->m_nFlags&TDF_SHOW_MARQUEE_PROGRESS_BAR)
                ::SendMessageW(hwnd,TDM_SET_PROGRESS_BAR_MARQUEE,p->m_nProgressState,p->m_nProgressPos);
            else {
                ::SendMessageW(hwnd,TDM_SET_PROGRESS_BAR_RANGE,0,MAKELPARAM(p->m_nProgressRangeMin,p->m_nProgressRangeMax));
                ::SendMessageW(hwnd,TDM_SET_PROGRESS_BAR_POS,p->m_nProgressPos,0);
                ::SendMessageW(hwnd,TDM_SET_PROGRESS_BAR_STATE,p->m_nProgressState,0);
            }
        }
        for (INT_PTR i=0;i<p->m_aRadioButtons.GetSize();++i) {
            const auto& b=p->m_aRadioButtons[i];
            if (!(b.cState&1)) ::SendMessageW(hwnd,TDM_ENABLE_RADIO_BUTTON,b.nId,FALSE);
        }
        for (INT_PTR i=0;i<p->m_aButtons.GetSize();++i) {
            const auto& b=p->m_aButtons[i];
            if (!(b.cState&1)) ::SendMessageW(hwnd,TDM_ENABLE_BUTTON,b.nId,FALSE);
            if (b.cState&2) ::SendMessageW(hwnd,TDM_SET_BUTTON_ELEVATION_REQUIRED_STATE,b.nId,TRUE);
        }
        if (p->m_nButtonDisabled || p->m_nButtonElevation) {
            int flag=1;
            for (int i=0;i<Call<18,int>(p);++i,flag*=2) {
                if (p->m_nButtonDisabled&flag) {
                    int id=Call<16,int>(p,flag);if(!id)AfxThrowInvalidArgException();
                    ::SendMessageW(hwnd,TDM_ENABLE_BUTTON,Call<16,int>(p,flag),FALSE);
                }
                if (p->m_nButtonElevation&flag) {
                    int id=Call<16,int>(p,flag);if(!id)AfxThrowInvalidArgException();
                    ::SendMessageW(hwnd,TDM_SET_BUTTON_ELEVATION_REQUIRED_STATE,Call<16,int>(p,flag),TRUE);
                }
            }
        }
        return Call<6,HRESULT>(p);
    default: return S_OK;
    }
}
