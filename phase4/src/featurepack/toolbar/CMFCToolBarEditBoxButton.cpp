// CMFCToolBarEditBoxButton: an edit box in a toolbar.

#define OPENMFC_APPCORE_IMPL

#include "detail/ToolBarControlArchive.h"
#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"
#include "ToolBarControlMembers.h"
#include "ToolBarControlSupport.h"

#include <algorithm>
#include <cstdint>
#include <new>
#include <utility>

extern "C" std::int32_t impl__m_bFlat_CMFCToolBarEditBoxButton__1HA;

// The inherited functions.
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarButton__UEAAXAEBV1__Z(void* button, const CMFCToolBarButton* source);
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCToolBarButton__UEAAXPEAVCWnd___Z(CMFCToolBarButton* button, CWnd* parent);
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    CMFCToolBarButton* button, CDC* dc, const RECT* bounds, CMFCToolBarImages* images,
    int horizontal, int customizing, int hot, int drawBorder, int grayDisabled);
extern "C" int MS_ABI impl__SetACCData_CMFCToolBarButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCToolBarButton* button, CWnd* parent, CAccessibilityData* data);

extern "C" void MS_ABI impl__Initialize_CMFCToolBarEditBoxButton__IEAAXXZ(CMFCToolBarEditBoxButton* pThis);
extern "C" void MS_ABI impl__OnMove_CMFCToolBarEditBoxButton__UEAAXXZ(CMFCToolBarEditBoxButton* pThis);
extern "C" void MS_ABI impl__OnSize_CMFCToolBarEditBoxButton__UEAAXH_Z(CMFCToolBarEditBoxButton* pThis, int iSize);
extern "C" void MS_ABI impl__SetContents_CMFCToolBarEditBoxButton__UEAAXAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CMFCToolBarEditBoxButton* pThis, const CString* pContents);

namespace {

namespace tabs = openmfc::detail::tabs;
using namespace openmfc::detail::toolbar;

constexpr DWORD windowStyle = WS_CHILD | WS_VISIBLE;
constexpr int defaultWidth = 150;
// Free space between the button and the edit box, for the border.
constexpr int marginX = 3;
constexpr int marginTop = 1;

// While the text is set, notifications do not mean that the user changed it.
class ChangingText {
public:
    explicit ChangingText(EditBoxButtonMembers& members) : members_(members) { members_.m_bChangingText = TRUE; }
    ~ChangingText() { members_.m_bChangingText = FALSE; }
    ChangingText(const ChangingText&) = delete;
    ChangingText& operator=(const ChangingText&) = delete;

private:
    EditBoxButtonMembers& members_;
};

void Construct(CMFCToolBarEditBoxButton& button, DWORD style, int width) {
    auto& members = MembersOf(button);
    ::new (&members.m_strContents) CString;
    members.m_dwStyle = style | windowStyle;
    members.m_iWidth = width;
    impl__Initialize_CMFCToolBarEditBoxButton__IEAAXXZ(&button);
}

void DestroyEdit(EditBoxButtonMembers& members) {
    CEdit* edit = std::exchange(members.m_pWndEdit, nullptr);
    if (!edit) return;
    if (edit->m_hWnd) edit->DestroyWindow();
    delete edit;
}

CString TextOf(HWND window) {
    CString text;
    const int length = ::GetWindowTextLengthW(window);
    if (length > 0) {
        ::GetWindowTextW(window, text.GetBuffer(length), length + 1);
        text.ReleaseBuffer();
    }
    return text;
}

}  // namespace

// ===========================================================================
// Construction / destruction
// ===========================================================================

IMPLEMENT_SERIAL(CMFCToolBarEditBoxButton, CMFCToolBarButton, 1)

CMFCToolBarEditBoxButton::CMFCToolBarEditBoxButton() {
    Construct(*this, ES_AUTOHSCROLL, defaultWidth);
}

CMFCToolBarEditBoxButton::CMFCToolBarEditBoxButton(UINT id, int image, ULONG style, int width)
    : CMFCToolBarButton(id, image) {
    Construct(*this, style, width ? width : defaultWidth);
}

CMFCToolBarEditBoxButton::~CMFCToolBarEditBoxButton() {
    DestroyEdit(MembersOf(*this));
    MembersOf(*this).m_strContents.~CString();
}

// Symbol: ?Initialize@CMFCToolBarEditBoxButton@@IEAAXXZ
extern "C" void MS_ABI impl__Initialize_CMFCToolBarEditBoxButton__IEAAXXZ(CMFCToolBarEditBoxButton* pThis) {
    auto& members = MembersOf(*pThis);
    members.m_pWndEdit = nullptr;
    members.m_bHorz = TRUE;
    members.m_bChangingText = FALSE;
    members.m_bIsHotEdit = FALSE;
    members.m_uiMenuResID = 0;
}

// ===========================================================================
// Contents
// ===========================================================================

// Symbol: ?SetContents@CMFCToolBarEditBoxButton@@UEAAXAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__SetContents_CMFCToolBarEditBoxButton__UEAAXAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CMFCToolBarEditBoxButton* pThis, const CString* pContents)
{
    auto& members = MembersOf(*pThis);
    if (members.m_strContents == *pContents) return;
    members.m_strContents = *pContents;
    if (const HWND edit = HandleOf(members.m_pWndEdit)) {
        const ChangingText changing(members);
        ::SetWindowTextW(edit, members.m_strContents);
    }
}
void CMFCToolBarEditBoxButton::SetContents(const CString& sContents) {
    impl__SetContents_CMFCToolBarEditBoxButton__UEAAXAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(this, &sContents);
}

// Symbol: ?GetByCmd@CMFCToolBarEditBoxButton@@SAPEAV1@I@Z
extern "C" CMFCToolBarEditBoxButton* MS_ABI impl__GetByCmd_CMFCToolBarEditBoxButton__SAPEAV1_I_Z(unsigned int uiCmd) {
    return FirstButtonOf<CMFCToolBarEditBoxButton>(uiCmd);
}
CMFCToolBarEditBoxButton* CMFCToolBarEditBoxButton::GetByCmd(UINT uiCmd) {
    return impl__GetByCmd_CMFCToolBarEditBoxButton__SAPEAV1_I_Z(uiCmd);
}

// Symbol: ?GetContentsAll@CMFCToolBarEditBoxButton@@SA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@I@Z
extern "C" CString* MS_ABI impl__GetContentsAll_CMFCToolBarEditBoxButton__SA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__I_Z(CString* pRet, unsigned int uiCmd) {
    return ::new (pRet) CString(CMFCToolBarEditBoxButton::GetContentsAll(uiCmd));
}
CString CMFCToolBarEditBoxButton::GetContentsAll(UINT uiCmd) {
    const CMFCToolBarEditBoxButton* button = GetByCmd(uiCmd);
    if (!button) return CString();
    const HWND edit = HandleOf(MembersOf(*button).m_pWndEdit);
    return edit ? TextOf(edit) : MembersOf(*button).m_strContents;
}

// Symbol: ?SetContentsAll@CMFCToolBarEditBoxButton@@SAHIAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__SetContentsAll_CMFCToolBarEditBoxButton__SAHIAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(unsigned int uiCmd, const CString* pContents) {
    CMFCToolBarEditBoxButton* button = CMFCToolBarEditBoxButton::GetByCmd(uiCmd);
    if (!button) return FALSE;
    // The other buttons of the command follow in NotifyCommand.
    button->SetContents(*pContents);
    return TRUE;
}
BOOL CMFCToolBarEditBoxButton::SetContentsAll(UINT uiCmd, const CString& sContents) {
    return impl__SetContentsAll_CMFCToolBarEditBoxButton__SAHIAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(uiCmd, &sContents);
}

// ===========================================================================
// Copy / serialization / customization
// ===========================================================================

// Symbol: ?CopyFrom@CMFCToolBarEditBoxButton@@UEAAXAEBVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarEditBoxButton__UEAAXAEBVCMFCToolBarButton___Z(
    CMFCToolBarEditBoxButton* pThis, const CMFCToolBarButton* pSrc)
{
    impl__CopyFrom_CMFCToolBarButton__UEAAXAEBV1__Z(pThis, pSrc);
    if (!pSrc->IsKindOf(RUNTIME_CLASS(CMFCToolBarEditBoxButton))) return;
    auto& members = MembersOf(*pThis);
    const auto& source = MembersOf(static_cast<const CMFCToolBarEditBoxButton&>(*pSrc));
    members.m_strContents = source.m_strContents;
    members.m_dwStyle = source.m_dwStyle;
    members.m_iWidth = source.m_iWidth;
    members.m_uiMenuResID = source.m_uiMenuResID;
}

void CMFCToolBarEditBoxButton::Serialize(CArchive& archive) {
    CMFCToolBarButton::Serialize(archive);
    auto& members = MembersOf(*this);
    if (archive.IsLoading()) {
        archive >> members.m_iWidth;
        m_rect.right = m_rect.left + members.m_iWidth;
        archive >> members.m_dwStyle;
        CString contents;   // a damaged archive does not change the old text
        openmfc::detail::ReadToolBarControlText(archive, contents);
        members.m_strContents = contents;
        archive >> members.m_uiMenuResID;
    } else {
        members.m_strContents = TextOf(HandleOf(members.m_pWndEdit));
        archive << members.m_iWidth << members.m_dwStyle << members.m_strContents << members.m_uiMenuResID;
    }
}

// Symbol: ?Serialize@CMFCToolBarEditBoxButton@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMFCToolBarEditBoxButton__UEAAXAEAVCArchive___Z(CMFCToolBarEditBoxButton* button, CArchive* archive) {
    if (button && archive) button->CMFCToolBarEditBoxButton::Serialize(*archive);
}

// Symbol: ?OnAddToCustomizePage@CMFCToolBarEditBoxButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnAddToCustomizePage_CMFCToolBarEditBoxButton__UEAAXXZ(CMFCToolBarEditBoxButton* pThis) {
    CMFCToolBarEditBoxButton* first = nullptr;
    ForButtonsOf<CMFCToolBarEditBoxButton>(pThis->m_nID, [&](CMFCToolBarEditBoxButton& button) {
        if (!first) first = &button;
    });
    if (first) pThis->CopyFrom(*first);
}

// ===========================================================================
// Layout
// ===========================================================================

// Symbol: ?OnCalculateSize@CMFCToolBarEditBoxButton@@UEAA?AUtagSIZE@@PEAVCDC@@AEBVCSize@@H@Z
extern "C" SIZE* MS_ABI impl__OnCalculateSize_CMFCToolBarEditBoxButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
    CMFCToolBarEditBoxButton* pThis, SIZE* pRet, CDC* pDC, const SIZE* pSizeDefault, int bHorz)
{
    auto& members = MembersOf(*pThis);
    const bool hasWindow = HandleOf(members.m_pWndEdit) != nullptr;
    const auto show = [&](BOOL visible) {
        if (!hasWindow) return;
        ::ShowWindow(members.m_pWndEdit->m_hWnd, visible ? SW_SHOWNOACTIVATE : SW_HIDE);
        pThis->OnShowEditbox(visible);
    };
    if (!pThis->IsVisible()) {
        show(FALSE);
        *pRet = CSize(0, 0);
        return pRet;
    }
    members.m_bHorz = bHorz;
    pThis->m_sizeText = CSize(0, 0);
    if (bHorz) {
        if (!pThis->IsHidden()) show(TRUE);
        if (HasLabelBelow(*pThis, bHorz)) pThis->m_sizeText = MeasureLabel(*pDC, pThis->m_strText, members.m_iWidth);
        *pRet = CSize(members.m_iWidth, pSizeDefault->cy + pThis->m_sizeText.cy);
    } else {
        show(FALSE);
        impl__OnCalculateSize_CMFCToolBarButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(pThis, pRet, pDC, pSizeDefault, bHorz);
    }
    return pRet;
}

// Symbol: ?OnMove@CMFCToolBarEditBoxButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnMove_CMFCToolBarEditBoxButton__UEAAXXZ(CMFCToolBarEditBoxButton* pThis) {
    CEdit* edit = MembersOf(*pThis).m_pWndEdit;
    if (!IsShown(edit)) return;
    const CRect& bounds = pThis->m_rect;
    const int height = TextHeight();
    const int free = std::max(0, (bounds.Height() - static_cast<int>(pThis->m_sizeText.cy) - height) / 2);
    ::SetWindowPos(edit->m_hWnd, nullptr, bounds.left + marginX, bounds.top + free, bounds.Width() - 2 * marginX, height,
                   SWP_NOZORDER | SWP_NOACTIVATE);
}

// Symbol: ?OnSize@CMFCToolBarEditBoxButton@@UEAAXH@Z
extern "C" void MS_ABI impl__OnSize_CMFCToolBarEditBoxButton__UEAAXH_Z(CMFCToolBarEditBoxButton* pThis, int iSize) {
    MembersOf(*pThis).m_iWidth = iSize;
    pThis->m_rect.right = pThis->m_rect.left + iSize;
    pThis->OnMove();
}

void CMFCToolBarEditBoxButton::OnMove() {
    impl__OnMove_CMFCToolBarEditBoxButton__UEAAXXZ(this);
}

void CMFCToolBarEditBoxButton::OnSize(int width) {
    impl__OnSize_CMFCToolBarEditBoxButton__UEAAXH_Z(this, width);
}

HWND CMFCToolBarEditBoxButton::GetHwnd() {
    return HandleOf(MembersOf(*this).m_pWndEdit);
}

// Symbol: ?OnShow@CMFCToolBarEditBoxButton@@UEAAXH@Z
extern "C" void MS_ABI impl__OnShow_CMFCToolBarEditBoxButton__UEAAXH_Z(CMFCToolBarEditBoxButton* pThis, int bShow) {
    const HWND edit = HandleOf(MembersOf(*pThis).m_pWndEdit);
    if (!edit) return;
    ::ShowWindow(edit, bShow ? SW_SHOWNOACTIVATE : SW_HIDE);
    if (bShow) pThis->OnMove();
    pThis->OnShowEditbox(bShow);
}

// Symbol: ?GetInvalidateRect@CMFCToolBarEditBoxButton@@UEBA?BVCRect@@XZ
extern "C" RECT* MS_ABI impl__GetInvalidateRect_CMFCToolBarEditBoxButton__UEBA_BVCRect__XZ(const CMFCToolBarEditBoxButton* pThis, RECT* pRet) {
    CRect bounds = pThis->m_rect;
    if (HasLabelBelow(*pThis, MembersOf(*pThis).m_bHorz)) {
        const int sum = bounds.left + bounds.right;
        bounds.left = (sum - pThis->m_sizeText.cx) / 2;
        bounds.right = (sum + pThis->m_sizeText.cx) / 2;
        // This includes the label of buttons with any top margin.
        bounds.bottom += bounds.top + pThis->m_sizeText.cy;
    }
    *pRet = *static_cast<const RECT*>(bounds);
    return pRet;
}

// Symbol: ?GetEditBorder@CMFCToolBarEditBoxButton@@UEAAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__GetEditBorder_CMFCToolBarEditBoxButton__UEAAXAEAVCRect___Z(
    CMFCToolBarEditBoxButton* pThis, RECT* pRectBorder)
{
    if (const HWND edit = HandleOf(MembersOf(*pThis).m_pWndEdit)) {
        CRect border = BoundsInParent(edit);
        border.InflateRect(1, 1);
        *pRectBorder = *static_cast<const RECT*>(border);
    }
}

// ===========================================================================
// Window creation / parent changes
// ===========================================================================

// Symbol: ?CreateEdit@CMFCToolBarEditBoxButton@@UEAAPEAVCEdit@@PEAVCWnd@@AEBVCRect@@@Z
extern "C" CEdit* MS_ABI impl__CreateEdit_CMFCToolBarEditBoxButton__UEAAPEAVCEdit__PEAVCWnd__AEBVCRect___Z(
    CMFCToolBarEditBoxButton* pThis, CWnd* pWndParent, const RECT* pRect)
{
    CEdit* edit = NewToolBarEditCtrl(*pThis);
    if (!edit->Create(MembersOf(*pThis).m_dwStyle, *pRect, pWndParent, pThis->m_nID)) {
        delete edit;
        return nullptr;
    }
    return edit;
}

// Symbol: ?OnChangeParentWnd@CMFCToolBarEditBoxButton@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCToolBarEditBoxButton__UEAAXPEAVCWnd___Z(CMFCToolBarEditBoxButton* pThis, CWnd* pWndParent) {
    impl__OnChangeParentWnd_CMFCToolBarButton__UEAAXPEAVCWnd___Z(pThis, pWndParent);
    auto& members = MembersOf(*pThis);
    const HWND parent = HandleOf(pWndParent);
    const HWND previous = HandleOf(members.m_pWndEdit);
    if (previous && parent && ::GetParent(previous) == parent) return;
    DestroyEdit(members);
    if (!parent) return;

    CRect bounds = pThis->m_rect;
    bounds.left += marginX;
    bounds.right -= marginX;
    bounds.top += marginTop;
    bounds.bottom = bounds.top + TextHeight();
    members.m_pWndEdit = pThis->CreateEdit(pWndParent, bounds);
    if (!HandleOf(members.m_pWndEdit)) return;
    pThis->OnMove();
    UseRegularFont(members.m_pWndEdit->m_hWnd);
    const ChangingText changing(members);
    ::SetWindowTextW(members.m_pWndEdit->m_hWnd, members.m_strContents);
}

// Symbol: ?OnGlobalFontsChanged@CMFCToolBarEditBoxButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnGlobalFontsChanged_CMFCToolBarEditBoxButton__UEAAXXZ(CMFCToolBarEditBoxButton* pThis) {
    if (const HWND edit = HandleOf(MembersOf(*pThis).m_pWndEdit)) UseRegularFont(edit);
}

// Symbol: ?SetStyle@CMFCToolBarEditBoxButton@@UEAAXI@Z
extern "C" void MS_ABI impl__SetStyle_CMFCToolBarEditBoxButton__UEAAXI_Z(CMFCToolBarEditBoxButton* pThis, unsigned int nStyle) {
    pThis->m_nStyle = nStyle;
    if (const HWND edit = HandleOf(MembersOf(*pThis).m_pWndEdit))
        ::EnableWindow(edit, !LooksDisabled(*pThis, IsCustomizing()));
}

// Symbol: ?SetHotEdit@CMFCToolBarEditBoxButton@@IEAAXH@Z
extern "C" void MS_ABI impl__SetHotEdit_CMFCToolBarEditBoxButton__IEAAXH_Z(CMFCToolBarEditBoxButton* pThis, int bHot) {
    auto& members = MembersOf(*pThis);
    if (members.m_bIsHotEdit == bHot) return;
    members.m_bIsHotEdit = bHot;
    if (const HWND parent = HandleOf(pThis->m_pWndParent)) {
        ::InvalidateRect(parent, pThis->m_rect, TRUE);
        ::UpdateWindow(parent);
    }
}

// ===========================================================================
// Painting
// ===========================================================================

// Symbol: ?OnCtlColor@CMFCToolBarEditBoxButton@@UEAAPEAUHBRUSH__@@PEAVCDC@@I@Z
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CMFCToolBarEditBoxButton__UEAAPEAUHBRUSH____PEAVCDC__I_Z(
    CMFCToolBarEditBoxButton* pThis, CDC* pDC, unsigned int nCtlColor)
{
    const auto& global = tabs::Global();
    pDC->SetTextColor(global.clrWindowText);
    pDC->SetBkColor(global.clrWindow);
    return static_cast<HBRUSH>(global.brWindow.m_hObject);
}

// Symbol: ?OnDraw@CMFCToolBarEditBoxButton@@UEAAXPEAVCDC@@AEBVCRect@@PEAVCMFCToolBarImages@@HHHHH@Z
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarEditBoxButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    CMFCToolBarEditBoxButton* pThis, CDC* pDC, const RECT* pRect, CMFCToolBarImages* pImages,
    int bHorz, int bCustomizeMode, int bHighlight, int bDrawBorder, int bGrayDisabledButtons)
{
    auto& members = MembersOf(*pThis);
    if (!IsShown(members.m_pWndEdit)) {
        impl__OnDraw_CMFCToolBarButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
            pThis, pDC, pRect, pImages, bHorz, bCustomizeMode, bHighlight, bDrawBorder, bGrayDisabledButtons);
        return;
    }
    const bool disabled = LooksDisabled(*pThis, bCustomizeMode != FALSE);
    const bool hot = !impl__m_bFlat_CMFCToolBarEditBoxButton__1HA || members.m_bIsHotEdit;
    CRect border(0, 0, 0, 0);
    pThis->GetEditBorder(border);
    CMFCVisualManager::GetInstance()->OnDrawEditBorder(pDC, border, disabled, hot, pThis);
    if (!HasLabelBelow(*pThis, bHorz)) return;
    CRect label = *pRect;
    label.top = (border.bottom + label.bottom - pThis->m_sizeText.cy) / 2;
    DrawLabel(*pThis, *pDC, label, disabled, bHighlight != FALSE);
}

// Symbol: ?OnDrawOnCustomizeList@CMFCToolBarEditBoxButton@@UEAAHPEAVCDC@@AEBVCRect@@H@Z
extern "C" int MS_ABI impl__OnDrawOnCustomizeList_CMFCToolBarEditBoxButton__UEAAHPEAVCDC__AEBVCRect__H_Z(
    CMFCToolBarEditBoxButton* pThis, CDC* pDC, const RECT* pRect, int bSelected)
{
    const auto& global = tabs::Global();
    const int labelWidth = impl__OnDrawOnCustomizeList_CMFCToolBarButton__UEAAHPEAVCDC__AEBVCRect__H_Z(pThis, pDC, pRect, bSelected);
    // An empty edit box behind the label.
    CRect box = *pRect;
    box.left = std::min(box.left + labelWidth + 10, box.right - 8);
    box.InflateRect(-2, -2);
    ::FillRect(pDC->m_hDC, box, static_cast<HBRUSH>(global.brWindow.m_hObject));
    impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(pDC, box, global.clrBarShadow, global.clrBarShadow);
    return CRect(*pRect).Width();
}

// ===========================================================================
// Input / notifications
// ===========================================================================

// Symbol: ?OnClick@CMFCToolBarEditBoxButton@@UEAAHPEAVCWnd@@H@Z
extern "C" int MS_ABI impl__OnClick_CMFCToolBarEditBoxButton__UEAAHPEAVCWnd__H_Z(CMFCToolBarEditBoxButton* pThis, CWnd* pWnd, int bDelay) {
    return IsShown(MembersOf(*pThis).m_pWndEdit);
}

// Symbol: ?NotifyCommand@CMFCToolBarEditBoxButton@@UEAAHH@Z
extern "C" int MS_ABI impl__NotifyCommand_CMFCToolBarEditBoxButton__UEAAHH_Z(CMFCToolBarEditBoxButton* pThis, int iNotifyCode) {
    auto& members = MembersOf(*pThis);
    const HWND edit = HandleOf(members.m_pWndEdit);
    if (!edit || iNotifyCode != EN_UPDATE) return FALSE;
    members.m_strContents = TextOf(edit);
    // A copy, because the notifications of the others come back here.
    const CString contents = members.m_strContents;
    ForButtonsOf<CMFCToolBarEditBoxButton>(pThis->m_nID, [&](CMFCToolBarEditBoxButton& button) {
        if (&button != pThis) button.SetContents(contents);
    });
    return !members.m_bChangingText;
}

// Symbol: ?OnUpdateToolTip@CMFCToolBarEditBoxButton@@UEAAHPEAVCWnd@@HAEAVCToolTipCtrl@@AEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__OnUpdateToolTip_CMFCToolBarEditBoxButton__UEAAHPEAVCWnd__HAEAVCToolTipCtrl__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CMFCToolBarEditBoxButton* pThis, CWnd* pWndParent, int iButtonIndex, CToolTipCtrl* pWndToolTip, CString* pStr)
{
    CEdit* edit = MembersOf(*pThis).m_pWndEdit;
    if (!HandleOf(edit)) return FALSE;
    impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(pWndToolTip, edit, *pStr, nullptr, 0);
    return TRUE;
}

// Symbol: ?SetACCData@CMFCToolBarEditBoxButton@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCToolBarEditBoxButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCToolBarEditBoxButton* pThis, CWnd* pParent, CAccessibilityData* pData)
{
    impl__SetACCData_CMFCToolBarButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(pThis, pParent, pData);
    pData->m_nAccRole = ROLE_SYSTEM_TEXT;
    pData->m_bAccState = STATE_SYSTEM_FOCUSABLE;
    if (pThis->HasFocus()) pData->m_bAccState |= STATE_SYSTEM_FOCUSED;
    pData->m_strAccDefAction = L"Edit";
    pData->m_strAccValue = pThis->m_strText;
    return TRUE;
}

BOOL CMFCToolBarEditBoxButton::HaveHotBorder() const {
    return !IsShown(MembersOf(*this).m_pWndEdit);
}
