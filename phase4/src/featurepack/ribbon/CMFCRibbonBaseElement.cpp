// CMFCRibbonBaseElement — OpenMFC implementation.
// Sources: cbarcore.cpp, global_mfc-feature-22_impl.cpp, global_mfc-feature-23_impl.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/CMFCRibbonBaseElementSupport.h"
#include "detail/MfcFeature23ImplSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/RibbonDrawSupport.h"
#include "detail/RibbonAccessible.h"
#include "detail/RibbonCategoryLayout.h"
#include "detail/CRibbonCategoryScrollSupport.h"
#include "detail/RibbonInput.h"
#include "detail/RibbonGallery.h"
#include "detail/RibbonMainPanel.h"
#include "detail/CMFCRibbonCmdUISupport.h"
#include "detail/VirtualCall.h"

namespace rs = openmfc::ribbon_side;

extern "C" UINT impl__AFX_WM_ON_HIGHLIGHT_RIBBON_LIST_ITEM__3IA;
extern "C" UINT impl__AFX_WM_ON_BEFORE_SHOW_RIBBON_ITEM_MENU__3IA;
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize*);
extern "C" int MS_ABI impl__DoUpdate_CCmdUI__QEAAHPEAVCCmdTarget__H_Z(CCmdUI*, CCmdTarget*, int);
extern "C" void* MS_ABI impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(CMFCRibbonBar*);
extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(CMFCRibbonBaseElement*, int);
extern "C" void MS_ABI impl__UpdateTooltipInfo_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
extern "C" CMFCRibbonPanel* MS_ABI impl__GetParentPanel_CMFCRibbonBaseElement__UEBAPEAVCMFCRibbonPanel__XZ(
    const CMFCRibbonBaseElement*);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonBar*);
extern "C" int MS_ABI impl__IsCollapsed_CMFCRibbonPanel__QEBAHXZ(const CMFCRibbonPanel*);
extern "C" void MS_ABI impl__OnAccDefaultAction_CMFCRibbonButton__UEAAXXZ(CMFCRibbonButton*);
extern "C" void MS_ABI impl__OnAccDefaultAction_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__OnAccDefaultAction_CMFCRibbonTab__UEAAXXZ(CMFCRibbonTab*);
extern "C" void MS_ABI impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
bool OpenMfcRibbonMenuMode(CMFCRibbonPanelMenuBar*);

namespace {
HWND RibbonOwner(CMFCRibbonBaseElement* element) {
    auto* bar = element ? element->GetTopLevelRibbonBar() : nullptr;
    return bar && bar->GetSafeHwnd() ? ::GetParent(bar->GetSafeHwnd()) : nullptr;
}
}


class CMFCRibbonQuickAccessToolBar;
class CMFCRibbonCmdUI;

extern "C" void MS_ABI impl__Add_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonQuickAccessToolBar* pThis, CMFCRibbonBaseElement* pElement);

// Symbol: ?SetToolTipText@CMFCRibbonBaseElement@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetToolTipText_CMFCRibbonBaseElement__UEAAXPEB_W_Z(CMFCRibbonBaseElement* pThis, const wchar_t* lpszText) {
    if (pThis) pThis->CMFCRibbonBaseElement::SetToolTipText(lpszText);
}
extern "C" int MS_ABI impl__FindDefaultAccelerator_CKeyboardManager__SAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd__H_Z(
    UINT, CString*, CFrameWnd*, int);

// Symbol: ?GetToolTipText@CMFCRibbonBaseElement@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetToolTipText_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonBaseElement* element, CString* result) {
    if (!result) return nullptr;
    if (!element || rs::ElementFlag(element, rs::kSlotIsDroppedDown, &rs::ElementState::bIsDroppedDown))
        return new (result) CString();
    const auto& flags = rs::State(element);
    CString title(element->ToolTip());
    if (title.IsEmpty() && flags.bQuickAccessMode) {
        const auto text = element->GetText();
        for (int i = 0; i < text.GetLength(); ++i) {
            if (text.GetAt(i) == L'&') {
                if (i + 1 == text.GetLength() || text.GetAt(i + 1) != L'&') continue;
                ++i;
            }
            title += text.GetAt(i);
        }
    }
    auto* bar = flags.bEnableTooltipInfoShortcut ? element->GetTopLevelRibbonBar() : nullptr;
    if (bar && bar->GetSafeHwnd() && element->GetID() && !title.IsEmpty()) {
        auto shortcut = [&](CFrameWnd* frame, BOOL primary, CString& text) {
            return frame && impl__FindDefaultAccelerator_CKeyboardManager__SAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd__H_Z(
                element->GetID(), &text, frame, primary);
        };
        CString text;
        auto* frame = bar->GetTopLevelFrame();
        if (frame && (shortcut(frame, TRUE, text) || shortcut(frame->GetActiveFrame(), FALSE, text))) {
            title += L" (";
            title += text;
            title += L")";
        }
    }
    return new (result) CString(title);
}
// Symbol: ?SetDescription@CMFCRibbonBaseElement@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetDescription_CMFCRibbonBaseElement__UEAAXPEB_W_Z(CMFCRibbonBaseElement* pThis, const wchar_t* lpszText) {
    if (pThis) pThis->CMFCRibbonBaseElement::SetDescription(lpszText);
}
// Symbol: ?GetDescription@CMFCRibbonBaseElement@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetDescription_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonBaseElement* element, CString* result) {
    if (!result) return nullptr;
    return element ? new (result) CString(element->Description()) : new (result) CString();
}
namespace openmfc::ribbon_side {
CMFCRibbonKeyTip* NewKeyTip(CMFCRibbonBaseElement* element, BOOL menu);
}
// Symbol: ?AddToKeyList@CMFCRibbonBaseElement@@UEAAXAEAV?$CArray@PEAVCMFCRibbonKeyTip@@PEAV1@@@@Z
extern "C" void MS_ABI impl__AddToKeyList_CMFCRibbonBaseElement__UEAAXAEAV__CArray_PEAVCMFCRibbonKeyTip__PEAV1____Z(
    CMFCRibbonBaseElement* pThis, CArray<CMFCRibbonKeyTip*, CMFCRibbonKeyTip*>& lstKeyTips)
{
    if (!pThis) return;
    const bool menu = !pThis->m_strMenuKeys.IsEmpty() &&
        (rs::IsOwnObject(pThis) ? !rs::Items(pThis).empty() : rs::VSlot<BOOL (*)(void*)>(pThis, 0x280)(pThis));
    for (int i = 0; i <= static_cast<int>(menu); ++i) {
        auto* tip = openmfc::ribbon_side::NewKeyTip(pThis, i);
        try {
            lstKeyTips.Add(tip);
        } catch (...) {
            delete reinterpret_cast<CWnd*>(tip);
            throw;
        }
    }
}
// Symbol: ?AddToListBox@CMFCRibbonBaseElement@@UEAAHPEAVCMFCRibbonCommandsListBox@@H@Z
extern "C" int MS_ABI impl__AddToListBox_CMFCRibbonBaseElement__UEAAHPEAVCMFCRibbonCommandsListBox__H_Z(
    CMFCRibbonBaseElement* pThis, CMFCRibbonCommandsListBox* pListBox, int /*deep*/) {
    return OpenMfcAddRibbonCommand(pListBox, pThis);
}
extern "C" void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;

// Symbol: ?CanBeAddedToQuickAccessToolBar@CMFCRibbonBaseElement@@UEBAHXZ
extern "C" int MS_ABI impl__CanBeAddedToQuickAccessToolBar_CMFCRibbonBaseElement__UEBAHXZ(
    const CMFCRibbonBaseElement* pThis) {
    if (!pThis) return FALSE;
    const UINT id = pThis->GetID();
    // Exclude MRU entries, system commands and internal MFC ranges.
    if (!id || id == UINT_MAX || (id >= 0xe110 && id < 0xe120) ||
        (id >= 0xe210 && id < 0xe220) || (id >= 0xf000 && id < 0xf1f0) ||
        static_cast<int>(id) >= 0xff00) return FALSE;
    const auto* tools = static_cast<CUserToolsManager*>(impl__afxUserToolsManager__3PEAVCUserToolsManager__EA);
    return !tools || id != tools->GetToolsEntryCmd();
}
// Symbol: ?ClosePopupMenu@CMFCRibbonBaseElement@@UEAAXXZ
extern "C" void MS_ABI impl__ClosePopupMenu_CMFCRibbonBaseElement__UEAAXXZ(
    CMFCRibbonBaseElement* pThis)
{
    if (!pThis) return;
    auto& state = rs::State(pThis);
    auto* popup = state.pPopupMenu;
    state.pPopupMenu = nullptr;
    state.bOnBeforeShowItemMenuIsSent = FALSE;
    state.bIsDroppedDown = FALSE;
    if (popup && popup->GetSafeHwnd()) ::SendMessageW(popup->GetSafeHwnd(), WM_CLOSE, 0, 0);
}
// Copy element configuration only. Geometry, interaction flags and owned children stay local.
// Symbol: ?CopyFrom@CMFCRibbonBaseElement@@UEAAXAEBV1@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(
    CMFCRibbonBaseElement* pThis, const CMFCRibbonBaseElement& src)
{
    if (!pThis || pThis == &src) return;
    pThis->SetID(src.GetID());
    pThis->SetText(src.GetText());
    pThis->SetDescription(src.Description());
    pThis->SetToolTipText(src.ToolTip());
    auto& dst = rs::State(pThis);
    const auto& from = rs::State(&src);
    pThis->CMFCRibbonBaseElement::SetParentCategory(from.pParent);
    dst.pParentGroup = from.pParentGroup;
    dst.dwData = from.dwData;
    dst.bTextAlwaysOnRight = from.bTextAlwaysOnRight;
    dst.bQuickAccessMode = from.bQuickAccessMode;
    dst.bIsVisible = from.bIsVisible;
    dst.bIsDefaultMenuLook = from.bIsDefaultMenuLook;
    dst.bIsRadio = from.bIsRadio;
    dst.bIsAlwaysLarge = from.bIsAlwaysLarge;
    dst.bIsOnPaletteTop = from.bIsOnPaletteTop;
    dst.bEnableUpdateTooltipInfo = from.bEnableUpdateTooltipInfo;
    dst.bEnableTooltipInfoShortcut = from.bEnableTooltipInfoShortcut;
    pThis->m_strKeys = src.m_strKeys;
    pThis->m_strMenuKeys = src.m_strMenuKeys;
}
// Symbol: ?EnableTooltipInfoShortcut@CMFCRibbonBaseElement@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableTooltipInfoShortcut_CMFCRibbonBaseElement__QEAAXH_Z(
    CMFCRibbonBaseElement* pThis, int bEnable)
{
    if (pThis) rs::State(pThis).bEnableTooltipInfoShortcut = bEnable;
}
// Symbol: ?EnableUpdateTooltipInfo@CMFCRibbonBaseElement@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableUpdateTooltipInfo_CMFCRibbonBaseElement__QEAAXH_Z(
    CMFCRibbonBaseElement* pThis, int bEnable)
{
    if (!pThis) return;
    auto& state = rs::State(pThis);
    if (state.bEnableUpdateTooltipInfo == bEnable) return;
    state.bEnableUpdateTooltipInfo = bEnable;
    if (!bEnable) return;
    if (rs::IsOwnObject(pThis)) openmfc::detail::Virtual<109>(impl__UpdateTooltipInfo_CMFCRibbonBaseElement__UEAAXXZ)(pThis);
    else rs::VSlot<void (*)(void*)>(pThis, 0x368)(pThis);
}
// CMFCRibbonBaseElement::Find(const CMFCRibbonBaseElement*) -- retail:
// return this if the argument equals `this`, else nullptr.
// Symbol: ?Find@CMFCRibbonBaseElement@@UEAAPEAV1@PEBV1@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__Find_CMFCRibbonBaseElement__UEAAPEAV1_PEBV1__Z(
    CMFCRibbonBaseElement* pThis, const CMFCRibbonBaseElement* pElement)
{
    if (!pThis) return nullptr;
    return (pThis == pElement) ? pThis : nullptr;
}
// Symbol: ?FindByData@CMFCRibbonBaseElement@@UEAAPEAV1@_K@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonBaseElement__UEAAPEAV1__K_Z(
    CMFCRibbonBaseElement* pThis, unsigned long long dwData) {
    return pThis && rs::State(pThis).dwData == dwData ? pThis : nullptr;
}
// CMFCRibbonBaseElement::FindByID(unsigned int) -- retail compares the
// argument with m_nID (+0x118) and returns this on equality.  m_nID is the
// modeled command ID, so this is transcribed faithfully.
// Symbol: ?FindByID@CMFCRibbonBaseElement@@UEAAPEAV1@I@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonBaseElement__UEAAPEAV1_I_Z(
    CMFCRibbonBaseElement* pThis, unsigned int nID)
{
    if (!pThis) return nullptr;
    return (pThis->GetID() == nID) ? pThis : nullptr;
}
// Symbol: ?FindByOriginal@CMFCRibbonBaseElement@@UEAAPEAV1@PEAV1@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByOriginal_CMFCRibbonBaseElement__UEAAPEAV1_PEAV1__Z(
    CMFCRibbonBaseElement* element, CMFCRibbonBaseElement* original)
{
    return element && element->GetOriginal() == original ? element : nullptr;
}
// Symbol: ?GetDropDownImageWidth@CMFCRibbonBaseElement@@MEBAHXZ
extern "C" int MS_ABI impl__GetDropDownImageWidth_CMFCRibbonBaseElement__MEBAHXZ(
    const CMFCRibbonBaseElement*) {
    CSize size;
    impl__Size_CMenuImages__SA_AVCSize__XZ(&size);
    return size.cx;
}
// Symbol: ?GetDroppedDown@CMFCRibbonBaseElement@@UEAAPEAV1@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonBaseElement__UEAAPEAV1_XZ(
    CMFCRibbonBaseElement* pThis)
{
    return pThis && rs::ElementFlag(pThis, rs::kSlotIsDroppedDown, &rs::ElementState::bIsDroppedDown)
        ? pThis : nullptr;
}
// CMFCRibbonBaseElement::GetElementsByID(unsigned int,
// CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>&) -- retail appends
// `this` to the array when m_nID (+0x118) equals uiCmd (CArray::SetSize(size+1)
// then store at pData[size], which is exactly CArray::Add).  Transcribed
// faithfully against the modeled command ID.
// Symbol: ?GetElementsByID@CMFCRibbonBaseElement@@UEAAXIAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonBaseElement__UEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonBaseElement* pThis, unsigned int uiCmd,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements)
{
    if (!pThis) return;
    if (pThis->GetID() == uiCmd) {
        arElements.Add(pThis);
    }
}
// Symbol: ?GetFocused@CMFCRibbonBaseElement@@UEAAPEAV1@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonBaseElement__UEAAPEAV1_XZ(
    CMFCRibbonBaseElement* pThis)
{
    return pThis && rs::ElementFlag(pThis, rs::kSlotIsFocused, &rs::ElementState::bIsFocused)
        ? pThis : nullptr;
}
// Symbol: ?GetHighlighted@CMFCRibbonBaseElement@@UEAAPEAV1@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetHighlighted_CMFCRibbonBaseElement__UEAAPEAV1_XZ(
    CMFCRibbonBaseElement* pThis)
{
    return pThis && rs::ElementFlag(pThis, rs::kSlotIsHighlighted, &rs::ElementState::bIsHighlighted)
        ? pThis : nullptr;
}
// CMFCRibbonBaseElement::GetItemIDsList(CList<UINT, UINT>&) const -- retail
// adds m_nID (+0x118) to the list when it passes the range guard (skip only
// id == 0 and id == 0xffffffff) and is not already present (CList::Find, then
// AddTail).  Transcribed faithfully against the modeled command ID.
// Symbol: ?GetItemIDsList@CMFCRibbonBaseElement@@MEBAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__GetItemIDsList_CMFCRibbonBaseElement__MEBAXAEAV__CList_II___Z(
    const CMFCRibbonBaseElement* pThis, CList<unsigned int, unsigned int>& lstIDs)
{
    if (!pThis) return;

    const UINT id = pThis->GetID();

    // Retail guard: skip when (id - 1) unsigned > 0xfffffffd, i.e. only for
    // id == 0 and id == 0xffffffff.
    const UINT guard = id - 1u;
    if (guard > 0xfffffffd) {
        return;
    }

    CList<unsigned int, unsigned int>::POSITION pos = lstIDs.Find(id);
    if (pos.pNode == nullptr) {
        lstIDs.AddTail(id);
    }
}
// Symbol: ?SetKeys@CMFCRibbonBaseElement@@UEAAXPEB_W0@Z
extern "C" void MS_ABI impl__SetKeys_CMFCRibbonBaseElement__UEAAXPEB_W0_Z(
    CMFCRibbonBaseElement* pThis, const wchar_t* lpszKeys, const wchar_t* lpszKeysExt)
{
    if (!pThis) return;
    pThis->m_strKeys = lpszKeys ? lpszKeys : L"";
    pThis->m_strMenuKeys = lpszKeysExt ? lpszKeysExt : L"";
}
// Symbol: ?SetOriginal@CMFCRibbonBaseElement@@UEAAXPEAV1@@Z
extern "C" void MS_ABI impl__SetOriginal_CMFCRibbonBaseElement__UEAAXPEAV1__Z(
    CMFCRibbonBaseElement* element, CMFCRibbonBaseElement* original)
{
    if (element) element->CMFCRibbonBaseElement::SetOriginal(original);
}
// Symbol: ?SetParentCategory@CMFCRibbonBaseElement@@UEAAXPEAVCMFCRibbonCategory@@@Z
extern "C" void MS_ABI impl__SetParentCategory_CMFCRibbonBaseElement__UEAAXPEAVCMFCRibbonCategory___Z(
    CMFCRibbonBaseElement* element, CMFCRibbonCategory* category)
{
    if (element) element->CMFCRibbonBaseElement::SetParentCategory(category);
}
// Symbol: ?SetParentMenu@CMFCRibbonBaseElement@@UEAAXPEAVCMFCRibbonPanelMenuBar@@@Z
extern "C" void MS_ABI impl__SetParentMenu_CMFCRibbonBaseElement__UEAAXPEAVCMFCRibbonPanelMenuBar___Z(
    CMFCRibbonBaseElement* pThis, CMFCRibbonPanelMenuBar* pParentMenu)
{
    if (pThis) rs::State(pThis).pParentMenu = pParentMenu;
}
// Symbol: ?SetTextAlwaysOnRight@CMFCRibbonBaseElement@@UEAAXH@Z
extern "C" void MS_ABI impl__SetTextAlwaysOnRight_CMFCRibbonBaseElement__UEAAXH_Z(
    CMFCRibbonBaseElement* pThis, int bSet)
{
    if (pThis) rs::State(pThis).bTextAlwaysOnRight = bSet;
}
// Symbol: ?StretchToWholeRow@CMFCRibbonBaseElement@@UEAAHPEAVCDC@@H@Z
extern "C" int MS_ABI impl__StretchToWholeRow_CMFCRibbonBaseElement__UEAAHPEAVCDC__H_Z(
    CMFCRibbonBaseElement* pThis, CDC*, int height) {
    if (!pThis) return FALSE;
    auto& flags = rs::State(pThis);
    if (flags.bCompactMode || flags.bIntermediateMode) return FALSE;
    const bool stretch = rs::IsOwnObject(pThis)
        ? rs::IsKindOf(pThis, "CMFCRibbonSeparator") || rs::IsKindOf(pThis, "CMFCRibbonGallery")
        : rs::VSlot<BOOL (*)(void*)>(pThis, 0x320)(pThis) != FALSE;
    if (stretch) flags.rect.bottom = flags.rect.top + height;
    return stretch;
}
// Symbol: ?UpdateTooltipInfo@CMFCRibbonBaseElement@@UEAAXXZ
extern "C" void MS_ABI impl__UpdateTooltipInfo_CMFCRibbonBaseElement__UEAAXXZ(
    CMFCRibbonBaseElement* pThis) {
    if (!pThis || !rs::State(pThis).bEnableUpdateTooltipInfo) return;
    const auto id = pThis->GetID();
    if (!id || id == UINT(-1)) return;
    const wchar_t* resource = nullptr;
    const int length = ::LoadStringW(AfxGetResourceHandle(), id, reinterpret_cast<LPWSTR>(&resource), 0);
    if (length <= 0 || !resource) return;
    const std::wstring text(resource, length);
    const auto split = text.find(L'\n');
    const auto description = text.substr(0, split);
    const auto tooltip = split == std::wstring::npos ? std::wstring() : text.substr(split + 1);
    std::wstring title;
    for (size_t i = 0; i < tooltip.size(); ++i) {
        if (tooltip[i] == L'&') {
            if (i + 1 >= tooltip.size() || tooltip[i + 1] != L'&') continue;
            ++i;
        }
        title += tooltip[i];
    }
    pThis->SetDescription(description.c_str());
    pThis->SetToolTipText(title.c_str());
    if (rs::KindOf(pThis) == rs::OwnKind::Button)
        static_cast<CMFCRibbonButton*>(pThis)->CleanUpSizes();
}
// Symbol: ?accDoDefaultAction@CMFCRibbonBaseElement@@UEAAJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accDoDefaultAction_CMFCRibbonBaseElement__UEAAJUtagVARIANT___Z(
    CMFCRibbonBaseElement* pThis, VARIANT /*child*/) {
    if (!pThis) return E_INVALIDARG;
    if (!rs::IsOwnObject(pThis)) rs::VSlot<void (*)(void*)>(pThis, 0x2c8)(pThis);
    else if (rs::IsKindOf(pThis, "CMFCRibbonTab"))
        openmfc::detail::Virtual<89>(impl__OnAccDefaultAction_CMFCRibbonTab__UEAAXXZ)(static_cast<CMFCRibbonTab*>(pThis));
    else if (rs::KindOf(pThis) == rs::OwnKind::Button)
        openmfc::detail::Virtual<89>(impl__OnAccDefaultAction_CMFCRibbonButton__UEAAXXZ)(static_cast<CMFCRibbonButton*>(pThis));
    else openmfc::detail::Virtual<89>(impl__OnAccDefaultAction_CMFCRibbonBaseElement__UEAAXXZ)(pThis);
    return S_OK;
}
// Symbol: ?accHitTest@CMFCRibbonBaseElement@@UEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CMFCRibbonBaseElement__UEAAJJJPEAUtagVARIANT___Z(
    CMFCRibbonBaseElement* pThis, long, long, VARIANT* pVarOut) {
    if (!pVarOut) return E_INVALIDARG;
    auto* bar = pThis ? pThis->GetTopLevelRibbonBar() : nullptr;
    if (bar && bar->GetSafeHwnd()) {
        pVarOut->vt = VT_I4;
        pVarOut->lVal = CHILDID_SELF;
    }
    return S_OK;
}
// Symbol: ?accLocation@CMFCRibbonBaseElement@@UEAAJPEAJ000UtagVARIANT@@@Z
extern "C" long MS_ABI impl__accLocation_CMFCRibbonBaseElement__UEAAJPEAJ000UtagVARIANT___Z(
    CMFCRibbonBaseElement* pThis, long* pxLeft, long* pyTop, long* pcxWidth,
    long* pcyHeight, VARIANT varChild)
{
    if (!pThis || !pxLeft || !pyTop || !pcxWidth || !pcyHeight) return E_INVALIDARG;
    if (varChild.vt != VT_I4 || varChild.lVal != CHILDID_SELF) return S_FALSE;
    RECT bounds = rs::Rect(pThis);
    if (auto* bar = pThis->GetTopLevelRibbonBar(); bar && bar->GetSafeHwnd())
        ::MapWindowPoints(bar->GetSafeHwnd(), nullptr, reinterpret_cast<POINT*>(&bounds), 2);
    *pxLeft = bounds.left;
    *pyTop = bounds.top;
    *pcxWidth = bounds.right - bounds.left;
    *pcyHeight = bounds.bottom - bounds.top;
    return S_OK;
}
// Symbol: ?accNavigate@CMFCRibbonBaseElement@@UEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonBaseElement__UEAAJJUtagVARIANT__PEAU2__Z(
    CMFCRibbonBaseElement* pThis, long navDir, VARIANT varStart, VARIANT* pvarEnd) {
    if (!pThis || !pvarEnd || varStart.vt != VT_I4) return E_INVALIDARG;
    pvarEnd->vt = VT_EMPTY;
    auto* bar = pThis->GetTopLevelRibbonBar();
    if (!bar || varStart.lVal != CHILDID_SELF || !rs::State(pThis).bIsTabElement) return S_FALSE;
    const int step = navDir == NAVDIR_NEXT || navDir == NAVDIR_RIGHT ? 1 :
                     navDir == NAVDIR_PREVIOUS || navDir == NAVDIR_LEFT ? -1 : 0;
    if (!step) return S_FALSE;
    auto& tabs = openmfc::ribbon_state::RibbonBarStates()[bar].tabs;
    auto pos = std::find(tabs.begin(), tabs.end(), pThis);
    if (pos == tabs.end()) return S_FALSE;
    const int next = static_cast<int>(pos - tabs.begin()) + step;
    if (next < 0) pvarEnd->pdispVal = OpenMfcTabsAccessible(bar);
    else if (next >= static_cast<int>(tabs.size())) {
        if (!bar->m_pActiveCategory) return S_FALSE;
        pvarEnd->pdispVal = OpenMfcCategoryAccessible(bar->m_pActiveCategory);
    } else {
        pvarEnd->vt = VT_I4;
        pvarEnd->lVal = next + 1;
        return S_OK;
    }
    if (!pvarEnd->pdispVal) return E_OUTOFMEMORY;
    pvarEnd->vt = VT_DISPATCH;
    return S_OK;
}
// Symbol: ?get_accParent@CMFCRibbonBaseElement@@UEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCRibbonBaseElement__UEAAJPEAPEAUIDispatch___Z(
    CMFCRibbonBaseElement* pThis, IDispatch** ppdispParent) {
    if (!pThis || !ppdispParent) return E_INVALIDARG;
    auto* bar = pThis->GetTopLevelRibbonBar();
    auto* panel = openmfc::detail::Virtual<78>(impl__GetParentPanel_CMFCRibbonBaseElement__UEBAPEAVCMFCRibbonPanel__XZ)(pThis);
    auto* category = pThis->GetParentCategory();
    *ppdispParent = panel && category ? OpenMfcCategoryAccessible(category, panel)
        : static_cast<IDispatch*>(impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(bar));
    return *ppdispParent ? S_OK : S_FALSE;
}
CMFCRibbonBaseElement::CMFCRibbonBaseElement() = default;
namespace {
auto& RibbonOriginals() {
    static std::unordered_map<const CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> originals;
    return originals;
}
}

CMFCRibbonBaseElement::~CMFCRibbonBaseElement() {

    auto& originals = RibbonOriginals();
    originals.erase(this);
    for (auto it = originals.begin(); it != originals.end();) {
        if (it->second == this) it = originals.erase(it);
        else ++it;
    }
}

void CMFCRibbonBaseElement::SetOriginal(CMFCRibbonBaseElement* original) {
    while (original && original != this) {
        auto* source = original->GetOriginal();
        if (!source) break;
        original = source;
    }
    if (original && original != this) RibbonOriginals()[this] = original;
    else RibbonOriginals().erase(this);
}

CMFCRibbonBaseElement* CMFCRibbonBaseElement::GetOriginal() const {
    const auto it = RibbonOriginals().find(this);
    return it != RibbonOriginals().end() ? it->second : nullptr;
}

void CMFCRibbonBaseElement::SetParentCategory(CMFCRibbonCategory* category) {
    pParent = category;
    rs::State(this).pParent = category;
}

void CMFCRibbonBaseElement::SetParentRibbonBar(CMFCRibbonBar* bar) {
    pRibbonBar = bar;
}

CMFCRibbonCategory* CMFCRibbonBaseElement::GetParentCategory() const {
    using namespace openmfc::ribbon_state;
    std::lock_guard<std::mutex> guard(RibbonMutex());
    if (pParent && RibbonCategoryStates().find(pParent) != RibbonCategoryStates().end())
        return pParent;

    // Panel membership is kept in the ribbon state. Looking it up also
    // covers elements reached through Insert and Replace.
    for (const auto& [category, state] : RibbonCategoryStates()) {
        for (const auto* panel : state.panels) {
            if (!panel) continue;
            for (int i = 0; i < panel->GetCount(); ++i)
                if (panel->GetElement(i) == this) return const_cast<CMFCRibbonCategory*>(category);
        }
    }
    return nullptr;
}

CMFCRibbonBar* CMFCRibbonBaseElement::GetTopLevelRibbonBar() const {
    if (pRibbonBar) return pRibbonBar;
    const auto* category = GetParentCategory();
    return category ? category->GetParentRibbonBar() : nullptr;
}

CSize CMFCRibbonBaseElement::GetImageSize(RibbonImageType) const { return CSize(0, 0); }
void CMFCRibbonBaseElement::DrawImage(CDC*, RibbonImageType, CRect) {}

UINT CMFCRibbonBaseElement::GetID() const { return m_nID; }
void CMFCRibbonBaseElement::SetID(UINT nID) { m_nID = nID; }
CString CMFCRibbonBaseElement::GetText() const { return m_strText; }
void CMFCRibbonBaseElement::SetText(const wchar_t* lpszText) {
    m_strText = lpszText ? lpszText : L"";
    if (rs::IsOwnObject(this) && rs::KindOf(this) == rs::OwnKind::Button)
        static_cast<CMFCRibbonButton*>(this)->CleanUpSizes();
}
// Symbol: ?GetKeyTipSize@CMFCRibbonBaseElement@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetKeyTipSize_CMFCRibbonBaseElement__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonBaseElement* pThis, CSize* pRet, CDC* pDC)
{
    if (pRet) *pRet = rs::MeasureKeys(pThis, pDC, FALSE);
    return pRet;
}

// Symbol: ?GetParentPanel@CMFCRibbonBaseElement@@UEBAPEAVCMFCRibbonPanel@@XZ
extern "C" CMFCRibbonPanel* MS_ABI impl__GetParentPanel_CMFCRibbonBaseElement__UEBAPEAVCMFCRibbonPanel__XZ(
    const CMFCRibbonBaseElement* pThis)
{
    if (!pThis) return nullptr;
    std::lock_guard<std::mutex> guard(g_ribbonMutex);
    auto* element = pThis;
    while (auto* st = rs::Find(element)) {
        if (!st->pParentGroup) break;
        element = st->pParentGroup;
    }
    for (const auto& entry : g_ribbonPanels) {
        const auto* panel = entry.first;
        for (int i = 0; i < panel->GetCount(); ++i)
            if (panel->GetElement(i) == element) return const_cast<CMFCRibbonPanel*>(panel);
    }
    return nullptr;
}

// Symbol: ?GetParentWnd@CMFCRibbonBaseElement@@UEBAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(
    const CMFCRibbonBaseElement* pThis)
{
    if (!pThis) return nullptr;
    const auto* state = rs::Find(pThis);
    if (state && state->pParentMenu) return reinterpret_cast<CWnd*>(state->pParentMenu);
    return pThis->GetTopLevelRibbonBar();
}

// Symbol: ?GetPressed@CMFCRibbonBaseElement@@UEAAPEAV1@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetPressed_CMFCRibbonBaseElement__UEAAPEAV1_XZ(
    CMFCRibbonBaseElement* pThis)
{
    return pThis && rs::ElementFlag(pThis, rs::kSlotIsPressed, &rs::ElementState::bIsPressed)
        ? pThis : nullptr;
}

// Symbol: ?GetTopLevelRibbonBar@CMFCRibbonBaseElement@@QEBAPEAVCMFCRibbonBar@@XZ
extern "C" CMFCRibbonBar* MS_ABI impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(
    const CMFCRibbonBaseElement* element)
{
    return element ? element->GetTopLevelRibbonBar() : nullptr;
}

// Symbol: ?GetVisibleElements@CMFCRibbonBaseElement@@UEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetVisibleElements_CMFCRibbonBaseElement__UEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonBaseElement* pThis,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements)
{
    if (pThis && !rs::RectIsEmpty(rs::Rect(pThis))) arElements.Add(pThis);
}

// The ANSI twin's body at RVA 0x10190 (mfc140) is `mov rcx, rax; ret`;
// the retail implementation simply returns this, independent of the CPoint.
// Symbol: ?HitTest@CMFCRibbonBaseElement@@UEAAPEAV1@VCPoint@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonBaseElement__UEAAPEAV1_VCPoint___Z(
    CMFCRibbonBaseElement* pThis, long long /*point*/)
{
    return pThis;
}

// Symbol: ?IsMenuMode@CMFCRibbonBaseElement@@QEBAHXZ
extern "C" int MS_ABI impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(
    const CMFCRibbonBaseElement* pThis) {
    const auto* flags = rs::Find(pThis);
    return flags && flags->pParentMenu && OpenMfcRibbonMenuMode(flags->pParentMenu);
}

// Copies in popups and button groups dispatch the original command. Use the
// owner of the ribbon window so the frame's regular WM_COMMAND routing runs.
// Symbol: ?NotifyCommand@CMFCRibbonBaseElement@@QEAAHH@Z
extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(
    CMFCRibbonBaseElement* element, int delayed)
{
    if (!element) return FALSE;
    const auto* local = rs::Find(element);
    if (local && (local->bDontNotify || local->bIsDisabled)) return FALSE;
    auto* source = element->GetOriginal();
    if (!source) source = element;
    const auto* state = rs::Find(source);
    if (state && (state->bDontNotify || state->bIsDisabled)) return FALSE;
    const UINT id = rs::IsOwnObject(source) ? source->GetID() :
        rs::VSlot<UINT (*)(void*)>(source, rs::kSlotGetNotifyID)(source);
    if (!id || id == static_cast<UINT>(-1)) return FALSE;

    auto* bar = source->GetTopLevelRibbonBar();
    if (!bar && local && local->pParentGroup) bar = local->pParentGroup->GetTopLevelRibbonBar();
    if (!bar && source != element) bar = element->GetTopLevelRibbonBar();
    HWND owner = bar && bar->GetSafeHwnd() ? ::GetParent(bar->GetSafeHwnd()) : nullptr;
    if (!owner) {
        CWnd* main = AfxGetMainWnd();
        owner = main ? main->GetSafeHwnd() : nullptr;
    }
    if (!owner) return FALSE;
    if (delayed) return ::PostMessageW(owner, WM_COMMAND, id, 0);
    ::SendMessageW(owner, WM_COMMAND, id, 0);
    return TRUE;
}

// The native base implementation at mfc140u RVA 0x71e0 returns FALSE.
// Derived controls and composite elements handle their own overrides.
// Symbol: ?NotifyControlCommand@CMFCRibbonBaseElement@@MEAAHHH_K_J@Z
extern "C" int MS_ABI impl__NotifyControlCommand_CMFCRibbonBaseElement__MEAAHHH_K_J_Z(
    CMFCRibbonBaseElement* /*pThis*/, int /*bAccelerator*/, int /*nNotifyCode*/,
    WPARAM /*wParam*/, LPARAM /*lParam*/)
{
    return 0;
}

// Symbol: ?NotifyHighlightListItem@CMFCRibbonBaseElement@@UEAAXH@Z
extern "C" void MS_ABI impl__NotifyHighlightListItem_CMFCRibbonBaseElement__UEAAXH_Z(
    CMFCRibbonBaseElement* pThis, int nIndex) {
    if (auto owner = RibbonOwner(pThis))
        ::SendMessageW(owner, impl__AFX_WM_ON_HIGHLIGHT_RIBBON_LIST_ITEM__3IA,
                       static_cast<WPARAM>(nIndex), reinterpret_cast<LPARAM>(pThis));
}

// Symbol: ?OnAccDefaultAction@CMFCRibbonBaseElement@@UEAAXXZ
extern "C" void MS_ABI impl__OnAccDefaultAction_CMFCRibbonBaseElement__UEAAXXZ(
    CMFCRibbonBaseElement* pThis) {
    impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(pThis, TRUE);
}

// Symbol: ?OnAddToQAToolbar@CMFCRibbonBaseElement@@UEAAHAEAVCMFCRibbonQuickAccessToolBar@@@Z
extern "C" int MS_ABI impl__OnAddToQAToolbar_CMFCRibbonBaseElement__UEAAHAEAVCMFCRibbonQuickAccessToolBar___Z(
    CMFCRibbonBaseElement* pThis, CMFCRibbonQuickAccessToolBar& qat) {
    impl__Add_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(&qat, pThis);
    return TRUE;
}

// Symbol: ?OnAfterChangeRect@CMFCRibbonBaseElement@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonBaseElement__UEAAXPEAVCDC___Z(
    CMFCRibbonBaseElement* pThis, CDC*) {
    if (!pThis) return;
    if (!pThis->ToolTip().IsEmpty()) return;
    if (rs::IsOwnObject(pThis)) openmfc::detail::Virtual<109>(impl__UpdateTooltipInfo_CMFCRibbonBaseElement__UEAAXXZ)(pThis);
    else rs::VSlot<void (*)(void*)>(pThis, 0x368)(pThis);
}

// Symbol: ?OnDrawKeyTip@CMFCRibbonBaseElement@@UEAAXPEAVCDC@@AEBVCRect@@H@Z
extern "C" void MS_ABI impl__OnDrawKeyTip_CMFCRibbonBaseElement__UEAAXPEAVCDC__AEBVCRect__H_Z(
    CMFCRibbonBaseElement* pThis, CDC* pDC, const CRect& rect,
    int bIsMenu)
{
    HDC hdc = pDC ? pDC->GetSafeHdc() : nullptr;
    const auto* state = rs::Find(pThis);
    if (!hdc || !state || rect.IsRectEmpty()) return;
    const CString& keys = bIsMenu ? pThis->m_strMenuKeys : pThis->m_strKeys;
    if (keys.IsEmpty()) return;
    RECT bounds{rect.left, rect.top, rect.right, rect.bottom};
    ::FillRect(hdc, &bounds, ::GetSysColorBrush(COLOR_INFOBK));
    ::FrameRect(hdc, &bounds, ::GetSysColorBrush(COLOR_3DSHADOW));
    const auto oldColor = ::SetTextColor(hdc, ::GetSysColor(state->bIsDisabled ? COLOR_GRAYTEXT : COLOR_INFOTEXT));
    const auto oldMode = ::SetBkMode(hdc, TRANSPARENT);
    ::DrawTextW(hdc, keys.GetString(), keys.GetLength(), &bounds,
                DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    ::SetBkMode(hdc, oldMode);
    ::SetTextColor(hdc, oldColor);
}

// Symbol: ?OnDrawOnList@CMFCRibbonBaseElement@@UEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonBaseElement__UEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    CMFCRibbonBaseElement* pThis, CDC* pDC, CString strText,
    int nTextOffset, CRect rect, int bIsSelected,
    int bHighlighted) {
    rs::DrawListItem(pThis, pDC, &strText, nTextOffset, &rect, bIsSelected, bHighlighted);
}

// Symbol: ?OnKey@CMFCRibbonBaseElement@@UEAAHH@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonBaseElement__UEAAHH_Z(
    CMFCRibbonBaseElement* pThis, int /*bIsMenuKey*/) {
    if (!pThis || rs::State(pThis).bIsDisabled) return FALSE;
    if (rs::RectIsEmpty(rs::Rect(pThis))) {
        auto* panel = openmfc::detail::Virtual<78>(impl__GetParentPanel_CMFCRibbonBaseElement__UEBAPEAVCMFCRibbonPanel__XZ)(pThis);
        if (!panel || !impl__IsCollapsed_CMFCRibbonPanel__QEBAHXZ(panel)) return FALSE;
        if (!rs::Items(pThis).empty()) {
            impl__ShowPopup_CMFCRibbonPanel__QEAAPEAVCMFCRibbonPanelMenu__PEAVCMFCRibbonDefaultPanelButton___Z(
                panel, nullptr);
            return FALSE;
        }
    }
    return impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(pThis, TRUE);
}

// Symbol: ?OnLButtonDown@CMFCRibbonBaseElement@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(
    CMFCRibbonBaseElement* pThis, long long /*point*/) {
    if (!pThis) return;
    auto& flags = rs::State(pThis);
    if (flags.bIsDisabled) return;
    if (auto* bar = pThis->GetTopLevelRibbonBar()) {
        auto* open = openmfc::detail::Virtual<207>(impl__GetDroppedDown_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__XZ)(bar);
        if (open && open != pThis && !flags.pParentMenu) rs::CallClosePopupMenu(open);
    }
    flags.bIsPressed = TRUE;
}

// Symbol: ?OnShowPopupMenu@CMFCRibbonBaseElement@@UEAAXXZ
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonBaseElement__UEAAXXZ(
    CMFCRibbonBaseElement* pThis) {
    if (!pThis) return;
    auto& state = rs::State(pThis);
    auto owner = RibbonOwner(pThis);
    if (!owner || state.bOnBeforeShowItemMenuIsSent) return;
    state.bOnBeforeShowItemMenuIsSent = TRUE;
    ::SendMessageW(owner, impl__AFX_WM_ON_BEFORE_SHOW_RIBBON_ITEM_MENU__3IA, 0, reinterpret_cast<LPARAM>(pThis));
}

// Symbol: ?OnUpdateCmdUI@CMFCRibbonBaseElement@@MEAAXPEAVCMFCRibbonCmdUI@@PEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonBaseElement__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
    CMFCRibbonBaseElement* pThis, CMFCRibbonCmdUI* pCmdUI,
    CFrameWnd* pTarget, int bDisableIfNoHandler) {
    if (!pThis || !pCmdUI || !pTarget) return;
    const auto id = pThis->GetID();
    if (!id || (id >= 0xf000 && id < 0xf1f0) || id >= 0xff00) return;
    auto& ui = *reinterpret_cast<S_Cmfcribboncmdui*>(pCmdUI);
    ui.m_pUpdated = pThis;
    ui.m_nID = id;
    struct ResetUpdated {
        S_Cmfcribboncmdui& ui;
        ~ResetUpdated() { ui.m_pUpdated = nullptr; }
    } reset{ui};
    impl__DoUpdate_CCmdUI__QEAAHPEAVCCmdTarget__H_Z(reinterpret_cast<CCmdUI*>(pCmdUI), pTarget, bDisableIfNoHandler);
}

// Symbol: ?PostMenuCommand@CMFCRibbonBaseElement@@QEAAXI@Z
extern "C" void MS_ABI impl__PostMenuCommand_CMFCRibbonBaseElement__QEAAXI_Z(
    CMFCRibbonBaseElement* pThis, UINT /*uiCmdId*/) {
    if (!pThis) return;
    auto& flags = rs::State(pThis);
    flags.bIsDroppedDown = FALSE;
    openmfc::detail::Virtual<112>(impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ)(pThis);
    if (!flags.pParentMenu) return;
    auto* parent = reinterpret_cast<CWnd*>(flags.pParentMenu);
    if (auto window = parent->GetSafeHwnd())
        if (auto popup = ::GetParent(window)) ::SendMessageW(popup, WM_CLOSE, 0, 0);
}

// Symbol: ?Redraw@CMFCRibbonBaseElement@@UEAAXXZ
extern "C" void MS_ABI impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(
    CMFCRibbonBaseElement* pThis)
{
    RECT bounds = rs::Rect(pThis);
    if (rs::RectIsEmpty(bounds)) return;
    auto* parent = openmfc::detail::Virtual<43>(impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ)(pThis);
    if (parent && parent->GetSafeHwnd())
        ::RedrawWindow(parent->GetSafeHwnd(), &bounds, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME);
}

// The native base implementation at mfc140u RVA 0x71e0 returns FALSE.
// Derived controls and composite elements handle their own overrides.
// Symbol: ?ReplaceByID@CMFCRibbonBaseElement@@MEAAHIPEAV1@@Z
extern "C" int MS_ABI impl__ReplaceByID_CMFCRibbonBaseElement__MEAAHIPEAV1__Z(
    CMFCRibbonBaseElement* /*pThis*/, unsigned int /*uiCmdID*/,
    CMFCRibbonBaseElement* /*pElem*/)
{
    return 0;
}

// Symbol: ?SetACCData@CMFCRibbonBaseElement@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement* pThis, CWnd* pParent,
    CAccessibilityData& data)
{
    if (!pThis) return FALSE;
    auto& state = rs::State(pThis);
    data = CAccessibilityData();
    data.m_strAccName = pThis->GetText();
    data.m_strAccKeys = pThis->m_strKeys;
    data.m_strAccDefAction = L"Press";
    data.m_nAccRole = 0x2b; // ROLE_SYSTEM_PUSHBUTTON
    data.m_bAccState = STATE_SYSTEM_FOCUSABLE;
    if (state.bIsDisabled) data.m_bAccState |= STATE_SYSTEM_UNAVAILABLE;
    if (state.bIsFocused) data.m_bAccState |= STATE_SYSTEM_FOCUSED;
    if (state.bIsChecked) data.m_bAccState |= STATE_SYSTEM_CHECKED;
    if (state.bIsPressed) data.m_bAccState |= STATE_SYSTEM_PRESSED;
    RECT bounds = state.rect;
    if (pParent && pParent->GetSafeHwnd())
        ::MapWindowPoints(pParent->GetSafeHwnd(), nullptr, reinterpret_cast<POINT*>(&bounds), 2);
    data.m_rectAccLocation = CRect(bounds);
    return TRUE;
}

// Symbol: ?SetDroppedDown@CMFCRibbonBaseElement@@IEAAXPEAVCMFCPopupMenu@@@Z
extern "C" void MS_ABI impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(
    CMFCRibbonBaseElement* pThis, CMFCPopupMenu* pPopupMenu)
{
    if (!pThis) return;
    auto& state = rs::State(pThis);
    state.pPopupMenu = pPopupMenu;
    state.bIsDroppedDown = pPopupMenu != nullptr;
    state.bIsPressed = state.bIsHighlighted = state.bIsDroppedDown;
    openmfc::detail::Virtual<112>(impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ)(pThis);
}

extern "C" {
void MS_ABI impl__OnHighlight_CMFCRibbonEdit__UEAAXH_Z(void*, int);
void MS_ABI impl__OnSetFocus_CMFCRibbonEdit__UEAAXH_Z(void*, int);
void MS_ABI impl__OnHighlight_CMFCRibbonGalleryIcon__MEAAXH_Z(CMFCRibbonGalleryIcon*, int);
void MS_ABI impl__OnSetFocus_CMFCRibbonGallery__UEAAXH_Z(CMFCRibbonGallery*, int);
int MS_ABI impl__IsAutoRepeatMode_CMFCRibbonGalleryIcon__MEBAHAEAH_Z(const CMFCRibbonGalleryIcon*, int*);
int MS_ABI impl__OnAutoRepeat_CMFCRibbonGalleryIcon__MEAAHXZ(CMFCRibbonGalleryIcon*);
int MS_ABI impl__IsAutoRepeatMode_CMFCRibbonSlider__MEBAHAEAH_Z(const CMFCRibbonSlider*, int*);
int MS_ABI impl__OnAutoRepeat_CMFCRibbonSlider__MEAAHXZ(CMFCRibbonSlider*);
void MS_ABI impl__OnLButtonDblClk_CMFCRibbonTab__UEAAXVCPoint___Z(CMFCRibbonTab*, CPoint);
void MS_ABI impl__OnShowPopupMenu_CMFCRibbonButton__MEAAXXZ(CMFCRibbonButton*);
}

namespace openmfc::ribbon_side {
void Highlight(CMFCRibbonBaseElement* element, BOOL highlighted) {
    if (!element) return;
    State(element).bIsHighlighted = highlighted;
    if (!IsOwnObject(element))
        VSlot<void (*)(void*, BOOL)>(element, 0x450)(element, highlighted);
    else if (IsKindOf(element, "CMFCRibbonGalleryIcon"))
        openmfc::detail::Virtual<138>(impl__OnHighlight_CMFCRibbonGalleryIcon__MEAAXH_Z)(static_cast<CMFCRibbonGalleryIcon*>(element), highlighted);
    else if (IsKindOf(element, "CMFCRibbonEdit"))
        openmfc::detail::Virtual<138>(impl__OnHighlight_CMFCRibbonEdit__UEAAXH_Z)(element, highlighted);
}

void Focus(CMFCRibbonBaseElement* element, BOOL focused) {
    if (!element) return;
    State(element).bIsFocused = focused;
    if (!IsOwnObject(element))
        VSlot<void (*)(void*, BOOL)>(element, 0x458)(element, focused);
    else if (IsKindOf(element, "CMFCRibbonGallery"))
        openmfc::detail::Virtual<139>(impl__OnSetFocus_CMFCRibbonGallery__UEAAXH_Z)(static_cast<CMFCRibbonGallery*>(element), focused);
    else if (IsKindOf(element, "CMFCRibbonEdit"))
        openmfc::detail::Virtual<139>(impl__OnSetFocus_CMFCRibbonEdit__UEAAXH_Z)(element, focused);
}

bool HasMenu(CMFCRibbonBaseElement* element) {
    if (!element) return false;
    if (!IsOwnObject(element)) return VSlot<BOOL (*)(void*)>(element, 0x280)(element) != FALSE;
    return !Items(element).empty() || IsKindOf(element, "CMFCRibbonGallery") ||
           IsKindOf(element, "CMFCRibbonComboBox") || IsKindOf(element, "CMFCRibbonApplicationButton");
}

void ShowMenu(CMFCRibbonBaseElement* element) {
    if (!element || State(element).bIsDisabled) return;
    if (!IsOwnObject(element)) VSlot<void (*)(void*)>(element, 0x288)(element);
    else if (IsKindOf(element, "CMFCRibbonColorButton"))
        openmfc::detail::Virtual<81>(impl__OnShowPopupMenu_CMFCRibbonColorButton__MEAAXXZ)(element);
    else if (IsKindOf(element, "CMFCRibbonUndoButton"))
        openmfc::detail::Virtual<81>(impl__OnShowPopupMenu_CMFCRibbonUndoButton__MEAAXXZ)(element);
    else if (IsKindOf(element, "CMFCRibbonGallery")) static_cast<CMFCRibbonGallery*>(element)->ShowPalette();
    else if (IsKindOf(element, "CMFCRibbonComboBox")) static_cast<CMFCRibbonComboBox*>(element)->DropDownList();
    else if (IsKindOf(element, "CMFCRibbonApplicationButton"))
        static_cast<ribbon_bar::ApplicationButton*>(element)->ShowMenu();
    else if (KindOf(element) == OwnKind::Button)
        openmfc::detail::Virtual<81>(impl__OnShowPopupMenu_CMFCRibbonButton__MEAAXXZ)(static_cast<CMFCRibbonButton*>(element));
}

void DoubleClick(CMFCRibbonBaseElement* element, CPoint point) {
    if (!element || State(element).bIsDisabled) return;
    if (!IsOwnObject(element)) VSlot<void (*)(void*, CPoint)>(element, 0x448)(element, point);
    else if (IsKindOf(element, "CMFCRibbonTab"))
        openmfc::detail::Virtual<137>(impl__OnLButtonDblClk_CMFCRibbonTab__UEAAXVCPoint___Z)(static_cast<CMFCRibbonTab*>(element), point);
    else if (IsKindOf(element, "CMFCRibbonApplicationButton")) {
        long long packed;
        std::memcpy(&packed, &point, sizeof point);
        openmfc::detail::Virtual<137>(impl__OnLButtonDblClk_CMFCRibbonApplicationButton__MEAAXVCPoint___Z)(element, packed);
    }
}

bool RepeatDelay(CMFCRibbonBaseElement* element, int& delay) {
    if (!element) return false;
    if (!IsOwnObject(element)) return VSlot<BOOL (*)(void*, int*)>(element, 0x2a8)(element, &delay) != FALSE;
    if (IsKindOf(element, "CMFCRibbonCategoryScroll"))
        return true;
    if (IsKindOf(element, "CMFCRibbonSlider"))
        return openmfc::detail::Virtual<85>(impl__IsAutoRepeatMode_CMFCRibbonSlider__MEBAHAEAH_Z)(static_cast<CMFCRibbonSlider*>(element), &delay) != FALSE;
    if (IsKindOf(element, "CMFCRibbonGalleryIcon"))
        return openmfc::detail::Virtual<85>(impl__IsAutoRepeatMode_CMFCRibbonGalleryIcon__MEBAHAEAH_Z)(
            static_cast<CMFCRibbonGalleryIcon*>(element), &delay) != FALSE;
    return false;
}

bool Repeat(CMFCRibbonBaseElement* element) {
    if (!element || State(element).bIsDisabled) return false;
    if (!IsOwnObject(element)) return VSlot<BOOL (*)(void*)>(element, 0x2b0)(element) != FALSE;
    if (IsKindOf(element, "CMFCRibbonCategoryScroll"))
        return openmfc::detail::Virtual<86>(impl__OnAutoRepeat_CRibbonCategoryScroll__EEAAHXZ)(static_cast<CMFCRibbonCategoryScroll*>(element)) != FALSE;
    if (IsKindOf(element, "CMFCRibbonSlider"))
        return openmfc::detail::Virtual<86>(impl__OnAutoRepeat_CMFCRibbonSlider__MEAAHXZ)(static_cast<CMFCRibbonSlider*>(element)) != FALSE;
    if (IsKindOf(element, "CMFCRibbonGalleryIcon"))
        return openmfc::detail::Virtual<86>(impl__OnAutoRepeat_CMFCRibbonGalleryIcon__MEAAHXZ)(static_cast<CMFCRibbonGalleryIcon*>(element)) != FALSE;
    return false;
}

bool ToolTipText(CMFCRibbonBaseElement* element, CMFCRibbonBar* bar, CToolTipCtrl* tip, HWND owner,
                 NMHDR* header, LRESULT* result, bool position) {
    if (!element || !header) return false;
    // The tooltip reads the text after this notification has returned.
    thread_local CString text;
    alignas(CString) BYTE storage[sizeof(CString)];
    auto* value = openmfc::detail::Virtual<50>(impl__GetToolTipText_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ)(
        element, reinterpret_cast<CString*>(storage));
    text = *value;
    value->~CString();
    if (text.IsEmpty()) return false;
    if (auto* extended = dynamic_cast<CMFCToolTipCtrl*>(tip)) {
        if (bar) extended->SetFixedWidth(bar->m_nTooltipWidthRegular, bar->m_nTooltipWidthLargeImage);
        CString description;
        if (!bar || bar->m_bToolTipDescr) {
            value = openmfc::detail::Virtual<51>(impl__GetDescription_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ)(
                element, reinterpret_cast<CString*>(storage));
            description = *value;
            value->~CString();
        }
        extended->SetDescription(description);
        extended->SetHotRibbonButton(dynamic_cast<CMFCRibbonButton*>(element));
        if (position) {
            auto rect = Rect(element);
            POINT pt{rect.left, rect.bottom};
            ::ClientToScreen(owner, &pt);
            extended->SetLocation(CPoint(pt.x, pt.y));
        }
    }
    if (header->code == TTN_GETDISPINFOA) {
        thread_local std::vector<char> ansi;
        const int length = ::WideCharToMultiByte(CP_ACP, 0, text, -1, nullptr, 0, nullptr, nullptr);
        if (!length) return false;
        ansi.resize(length);
        ::WideCharToMultiByte(CP_ACP, 0, text, -1, ansi.data(), length, nullptr, nullptr);
        reinterpret_cast<NMTTDISPINFOA*>(header)->lpszText = ansi.data();
    } else {
        reinterpret_cast<NMTTDISPINFOW*>(header)->lpszText = const_cast<LPWSTR>(text.GetString());
    }
    if (result) *result = 0;
    return true;
}
} // namespace openmfc::ribbon_side

// Pure virtual in the public headers. A plain element is only a placeholder
// here, for example when an unknown element is copied.
CSize CMFCRibbonBaseElement::GetRegularSize(CDC* dc) { return rs::MeasureContent(this, dc); }
void CMFCRibbonBaseElement::OnDraw(CDC* dc) { rs::DrawContent(this, dc); }
