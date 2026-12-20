// CMFCRibbonButton — OpenMFC implementation.
// Sources: cbarcore.cpp, global_mfc-feature-22_impl.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/CMFCRibbonBaseElementSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/RibbonElementSideState.h"

namespace rs = openmfc::ribbon_side;

extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement*, CWnd*, CAccessibilityData&);
extern "C" void MS_ABI impl__OnDrawImage_CMFCRibbonButtonsGroup__UEAAXPEAVCDC__VCRect__PEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonButtonsGroup*, CDC*, const RECT*, CMFCRibbonBaseElement*, int);


extern "C" void MS_ABI impl__GetToolTipText_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    void* pResult, const CMFCRibbonBaseElement* pThis);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonBaseElement__UEAAPEAV1_I_Z(
    CMFCRibbonBaseElement* pThis, unsigned int nID);
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonBaseElement__UEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonBaseElement* pThis, unsigned int nID,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& elements);

// Symbol: ??0CMFCRibbonButton@@QEAA@IPEB_WPEAUHICON__@@H1HH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonButton__QEAA_IPEB_WPEAUHICON____H1HH_Z(
    void* pThis, UINT nID, const wchar_t* lpszText, HICON hIcon, int bAlwaysShowDescription,
    HICON hIconSmall, int bAutoDestroyIcon, int bAlphaBlendIcon) {
    if (!pThis) return nullptr;
    return new(pThis) CMFCRibbonButton(nID, lpszText, hIcon, bAlwaysShowDescription, hIconSmall, bAutoDestroyIcon, bAlphaBlendIcon);
}
// Symbol: ?SetText@CMFCRibbonButton@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetText_CMFCRibbonButton__UEAAXPEB_W_Z(CMFCRibbonButton* pThis, const wchar_t* lpszText) {
    if (!pThis) return;
    pThis->CMFCRibbonBaseElement::SetText(lpszText);
}
// Symbol: ?CanBeStretched@CMFCRibbonButton@@UEAAHXZ
extern "C" int MS_ABI impl__CanBeStretched_CMFCRibbonButton__UEAAHXZ(CMFCRibbonButton* pThis) {
    return pThis ? TRUE : FALSE;
}
// Symbol: ?GetRegularSize@CMFCRibbonButton@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(
    const CMFCRibbonButton* pThis, CSize* pRet, CDC* /*pDC*/)
{
    if (pRet) *pRet = CSize(32 + RibbonTextPixels(pThis), 22);
    return pRet;
}
// Symbol: ?GetCompactSize@CMFCRibbonButton@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetCompactSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(
    const CMFCRibbonButton* pThis, CSize* pRet, CDC* /*pDC*/)
{
    if (pRet) *pRet = CSize(22 + RibbonTextPixels(pThis), 22);
    return pRet;
}
// Symbol: ?GetIntermediateSize@CMFCRibbonButton@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetIntermediateSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(
    const CMFCRibbonButton* pThis, CSize* pRet, CDC* /*pDC*/)
{
    if (pRet) *pRet = CSize(26 + RibbonTextPixels(pThis), 22);
    return pRet;
}
// Symbol: ?OnCalcTextSize@CMFCRibbonButton@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnCalcTextSize_CMFCRibbonButton__UEAAXPEAVCDC___Z(CMFCRibbonButton* pThis, CDC* pDC) {
    if (!pThis) return;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    g_ribbonTextSizeById[pThis] = MeasureRibbonText(pThis, pDC);
}
// Symbol: ?OnDraw@CMFCRibbonButton@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonButton__UEAAXPEAVCDC___Z(CMFCRibbonButton* pThis, CDC* pDC) {
    if (pThis == nullptr || pDC == nullptr) {
        return;
    }
    if (CMFCVisualManager* manager = CMFCVisualManager::GetInstance(); manager != nullptr) {
        manager->OnDrawRibbonDefaultPaneButton(pDC, pThis);
    }
}
// Symbol: ?OnDrawBorder@CMFCRibbonButton@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDrawBorder_CMFCRibbonButton__UEAAXPEAVCDC___Z(CMFCRibbonButton* pThis, CDC* pDC) {
    if (pThis == nullptr || pDC == nullptr) {
        return;
    }
    if (CMFCVisualManager* manager = CMFCVisualManager::GetInstance(); manager != nullptr) {
        manager->OnDrawRibbonButtonBorder(pDC, pThis);
    }
}
// Symbol: ?OnFillBackground@CMFCRibbonButton@@UEAAKPEAVCDC@@@Z
extern "C" unsigned long MS_ABI impl__OnFillBackground_CMFCRibbonButton__UEAAKPEAVCDC___Z(CMFCRibbonButton* /*pThis*/, CDC* /*pDC*/) {
    const COLORREF color = FeaturePackBackgroundColor();
    return color;
}
// CMFCRibbonButton::OnLButtonDown(CPoint) -- retail hit-tests the menu-area
// rects (+0x198/+0x1a8), reads flags at +0x148/+0x1ec, and dispatches to the
// base OnLButtonDown / virtual IsDisabled (vtable+0x280) and OnShowPopupMenu
// (vtable+0x288). None of these members or slots exist in the declaration.
// TODO(clean-room): transcribed partially -- button geometry/menu state is
// not modeled.
// Symbol: ?OnLButtonDown@CMFCRibbonButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonButton__MEAAXVCPoint___Z(
    CMFCRibbonButton* pThis, long long /*point*/)
{
    if (!pThis) return;
}
// CMFCRibbonButton::OnLButtonUp(CPoint) -- retail reads the flag words
// (+0x144/+0x148/+0x13c/+0x154), the rect at +0x1a8, and dispatches through
// vtable+0x4d8.  None of these exist in the clean-room declaration.
// TODO(clean-room): transcribed partially -- button interaction state is not
// modeled.
// Symbol: ?OnLButtonUp@CMFCRibbonButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonButton__MEAAXVCPoint___Z(
    CMFCRibbonButton* pThis, long long /*point*/)
{
    if (!pThis) return;
}
// CMFCRibbonButton::OnMouseMove(CPoint) -- retail checks virtual IsDisabled
// (vtable+0x280), the ID range (+0x118), the rects at +0x198/+0x1a8 and the
// flags at +0x1f8/+0x1fc.  The ID is modeled but nothing else is, and the
// body largely drives mouse-over highlight state, which is not modeled.
// TODO(clean-room): transcribed partially -- button hover state is not
// modeled.
// Symbol: ?OnMouseMove@CMFCRibbonButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonButton__MEAAXVCPoint___Z(
    CMFCRibbonButton* pThis, long long /*point*/)
{
    if (!pThis) return;
}
// CMFCRibbonButton::OnShowPopupMenu() -- retail (RVA 0xe7550 (mfc140u),
// about 0x490 bytes)
// builds the whole popup menu from the button's sub-items, sizes the menu
// window, tracks it, and unwinds the drop-down state.  The sub-item array
// (+0x248/+0x250/+0x258), menu state and geometry are not modeled.
// TODO(clean-room): transcribed partially -- popup-menu construction is not
// modeled.
// Symbol: ?OnShowPopupMenu@CMFCRibbonButton@@MEAAXXZ
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonButton__MEAAXXZ(
    CMFCRibbonButton* pThis)
{
    if (!pThis) return;
}
// Symbol: ?RemoveAllSubItems@CMFCRibbonButton@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAllSubItems_CMFCRibbonButton__QEAAXXZ(
    CMFCRibbonButton* pThis)
{
    if (!pThis || !rs::Find(pThis)) return;
    std::vector<CMFCRibbonBaseElement*> items;
    items.swap(rs::State(pThis).items);
    for (auto* item : items) delete item;
}
// Symbol: ?RemoveSubItem@CMFCRibbonButton@@QEAAHH@Z
extern "C" int MS_ABI impl__RemoveSubItem_CMFCRibbonButton__QEAAHH_Z(
    CMFCRibbonButton* pThis, int nIndex)
{
    if (!pThis || nIndex < 0) return FALSE;
    auto& items = rs::State(pThis).items;
    if (static_cast<size_t>(nIndex) >= items.size()) return FALSE;
    auto* item = items[nIndex];
    items.erase(items.begin() + nIndex);
    delete item;
    return TRUE;
}
// Symbol: ?SetACCData@CMFCRibbonButton@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonButton* pThis, CWnd* pWndParent, CAccessibilityData& data)
{
    if (!impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(pThis, pWndParent, data))
        return FALSE;
    if (!rs::State(pThis).items.empty()) {
        data.m_nAccRole = 0x38; // ROLE_SYSTEM_BUTTONDROPDOWN
        data.m_bAccState |= STATE_SYSTEM_HASPOPUP;
        data.m_strAccDefAction = L"Open";
    }
    return TRUE;
}
// CMFCRibbonButton::SetDescription(const wchar_t*) -- retail forwards to
// CMFCRibbonBaseElement::SetDescription and, when the flag at +0x210 is set,
// zeroes the +0x180/+0x188 pointers.  The base forwarding is implemented
// (ribbon_state side table); the flag/pointer members are not modeled.
// TODO(clean-room): transcribed partially -- the +0x180/+0x188 pointer reset
// behind the +0x210 flag is not modeled.
// Symbol: ?SetDescription@CMFCRibbonButton@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetDescription_CMFCRibbonButton__UEAAXPEB_W_Z(
    CMFCRibbonButton* pThis, const wchar_t* lpszText)
{
    if (!pThis) return;
    impl__SetDescription_CMFCRibbonBaseElement__UEAAXPEB_W_Z(pThis, lpszText);
}
// CMFCRibbonButton::SetMenu(UINT, int, int) -- retail loads the menu resource
// through the app resource handle, delegates to the HMENU overload
// (RVA 0xe52c0 (mfc140u)) and sets the resource-menu flag (+0x1f0).
// Menu/resource state is not modeled.
// TODO(clean-room): transcribed partially -- menu resource state is not
// modeled.
// Symbol: ?SetMenu@CMFCRibbonButton@@QEAAXIHH@Z
extern "C" void MS_ABI impl__SetMenu_CMFCRibbonButton__QEAAXIHH_Z(
    CMFCRibbonButton* pThis, unsigned int /*uiMenuResID*/, int /*x*/, int /*y*/)
{
    if (!pThis) return;
}
// CMFCRibbonButton::SetMenu(HMENU, int, int) -- retail (RVA 0xe52c0 (mfc140u),
// about 0x2c0 bytes) resets +0x21c/+0x1c4, releases a non-null owned menu
// (+0x1d0 when +0x1f0 is set), and clears +0x1f0. A global branch gate then
// either stores the supplied HMENU at +0x1d0 and returns, or parses its items
// into the sub-item CArray (+0x248/+0x250/+0x258) and updates ghost-menu state
// as applicable. None of this state is modeled.
// TODO(clean-room): transcribed partially -- menu/sub-item state is not
// modeled.
// Symbol: ?SetMenu@CMFCRibbonButton@@QEAAXPEAUHMENU__@@HH@Z
extern "C" void MS_ABI impl__SetMenu_CMFCRibbonButton__QEAAXPEAUHMENU____HH_Z(
    CMFCRibbonButton* pThis, HMENU /*hMenu*/, int /*x*/, int /*y*/)
{
    if (!pThis) return;
}
// Symbol: ?SetOriginal@CMFCRibbonButton@@MEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__SetOriginal_CMFCRibbonButton__MEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonButton* button, CMFCRibbonBaseElement* original)
{
    if (button) button->CMFCRibbonBaseElement::SetOriginal(original);
}
// Symbol: ?SetParentCategory@CMFCRibbonButton@@UEAAXPEAVCMFCRibbonCategory@@@Z
extern "C" void MS_ABI impl__SetParentCategory_CMFCRibbonButton__UEAAXPEAVCMFCRibbonCategory___Z(
    CMFCRibbonButton* button, CMFCRibbonCategory* category)
{
    if (!button) return;
    button->CMFCRibbonBaseElement::SetParentCategory(category);
    for (auto* item : rs::State(button).items) rs::CallSetParentCategory(item, category);
}
// Symbol: ?SetParentRibbonBar@CMFCRibbonButton@@MEAAXPEAVCMFCRibbonBar@@@Z
extern "C" void MS_ABI impl__SetParentRibbonBar_CMFCRibbonButton__MEAAXPEAVCMFCRibbonBar___Z(
    CMFCRibbonButton* button, CMFCRibbonBar* bar)
{
    if (!button) return;
    button->CMFCRibbonBaseElement::SetParentRibbonBar(bar);
    for (auto* item : rs::State(button).items) rs::CallSetParentRibbonBar(item, bar);
}

CMFCRibbonButton::CMFCRibbonButton() = default;

CMFCRibbonButton::CMFCRibbonButton(UINT id, const wchar_t* text, int smallImage, int large, BOOL)
    : m_smallImageIndex(smallImage), m_largeImageIndex(large) {
    SetID(id);
    SetText(text);
}

CMFCRibbonButton::CMFCRibbonButton(UINT id, const wchar_t* text, HICON large, BOOL, HICON smallImage,
                                   BOOL autoDestroy, BOOL)
    : m_largeIcon(large), m_smallIcon(smallImage), m_ownsRibbonIcons(autoDestroy) {
    SetID(id);
    SetText(text);
}

CMFCRibbonButton::~CMFCRibbonButton() {
    impl__RemoveAllSubItems_CMFCRibbonButton__QEAAXXZ(this);
    if (!m_ownsRibbonIcons) return;
    if (m_largeIcon) ::DestroyIcon(m_largeIcon);
    if (m_smallIcon && m_smallIcon != m_largeIcon) ::DestroyIcon(m_smallIcon);
}

void CMFCRibbonButton::SetImageIndex(int index, BOOL large) {
    (large ? m_largeImageIndex : m_smallImageIndex) = index;
}

BOOL CMFCRibbonButton::IsLargeImage() const {
    return m_alwaysLargeImage || (m_smallImageIndex < 0 && m_largeImageIndex >= 0);
}

CSize CMFCRibbonButton::GetImageSize(RibbonImageType type) const {
    if (auto* original = GetOriginal(); original && original->IsKindOf(RUNTIME_CLASS(CMFCRibbonButton)))
        return original->GetImageSize(type);
    const BOOL large = type == RibbonImageLarge;
    if (m_largeIcon || (!large && m_smallIcon)) {
        const int size = large ? 32 : 16;
        return CSize(size, size);
    }
    const int index = GetImageIndex(large);
    if (!large && index >= 0) {
        const auto* state = rs::Find(this);
        const auto* group = state ? rs::Find(state->pParentGroup) : nullptr;
        if (group && group->images && index < group->images->normal.GetCount())
            return group->images->normal.GetImageSize();
    }
    const auto* category = GetParentCategory();
    return category && index >= 0 && index < category->GetImageCount(large)
        ? category->GetImageSize(large) : CSize(0, 0);
}

void CMFCRibbonButton::DrawImage(CDC* dc, RibbonImageType type, CRect bounds) {
    const HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || bounds.IsRectEmpty()) return;
    if (auto* original = GetOriginal(); original && original->IsKindOf(RUNTIME_CLASS(CMFCRibbonButton))) {
        original->DrawImage(dc, type, bounds);
        return;
    }
    const BOOL large = type == RibbonImageLarge;
    const HICON icon = !large && m_smallIcon ? m_smallIcon : m_largeIcon;
    if (icon) {
        const CSize size = GetImageSize(type);
        ::DrawIconEx(hdc, bounds.left, bounds.top, icon,
            (std::min)(size.cx, bounds.Width()), (std::min)(size.cy, bounds.Height()),
            0, nullptr, DI_NORMAL);
        return;
    }
    if (!large && m_smallImageIndex >= 0) {
        const auto* state = rs::Find(this);
        const auto* group = state ? rs::Find(state->pParentGroup) : nullptr;
        if (group && group->images && m_smallImageIndex < group->images->normal.GetCount()) {
            const RECT rect{bounds.left, bounds.top, bounds.right, bounds.bottom};
            impl__OnDrawImage_CMFCRibbonButtonsGroup__UEAAXPEAVCDC__VCRect__PEAVCMFCRibbonBaseElement__H_Z(
                state->pParentGroup, dc, &rect, this, m_smallImageIndex);
            return;
        }
    }
    if (auto* category = GetParentCategory())
        category->OnDrawImage(dc, bounds, this, large, GetImageIndex(large), FALSE);
}

// Symbol: ?AddSubItem@CMFCRibbonButton@@QEAAXPEAVCMFCRibbonBaseElement@@H@Z
extern "C" void MS_ABI impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonButton* pThis, CMFCRibbonBaseElement* pSubItem, int nIndex)
{
    if (!pThis || !pSubItem || pSubItem == pThis) return;
    auto& state = rs::State(pThis);
    auto& items = state.items;
    if (std::find(items.begin(), items.end(), pSubItem) != items.end()) return;
    rs::CallSetParentCategory(pSubItem, state.pParent);
    rs::CallSetParentRibbonBar(pSubItem, state.pRibbonBar);
    const auto at = nIndex < 0 || static_cast<size_t>(nIndex) >= items.size() ? items.end() : items.begin() + nIndex;
    items.insert(at, pSubItem);
}

// Symbol: ?AddToListBox@CMFCRibbonButton@@MEAAHPEAVCMFCRibbonCommandsListBox@@H@Z
extern "C" int MS_ABI impl__AddToListBox_CMFCRibbonButton__MEAAHPEAVCMFCRibbonCommandsListBox__H_Z(
    CMFCRibbonButton* pThis, CMFCRibbonCommandsListBox* pWndListBox, int bDeep)
{
    if (!pThis || !pWndListBox) return -1;
    int index = impl__AddToListBox_CMFCRibbonBaseElement__UEAAHPEAVCMFCRibbonCommandsListBox__H_Z(
        pThis, pWndListBox, bDeep);
    if (bDeep) for (auto* item : rs::State(pThis).items)
        index = rs::CallAddToListBox(item, pWndListBox, bDeep);
    return index;
}

// Symbol: ?ClosePopupMenu@CMFCRibbonButton@@UEAAXXZ
extern "C" void MS_ABI impl__ClosePopupMenu_CMFCRibbonButton__UEAAXXZ(CMFCRibbonButton* pThis)
{
    if (!pThis) return;
    for (auto* item : rs::State(pThis).items) rs::CallClosePopupMenu(item);
    impl__ClosePopupMenu_CMFCRibbonBaseElement__UEAAXXZ(pThis);
}

// Stub: mfc140u RVA 0xe5080 writes button state fields in +0x180..+0x218
// and calls the same indirect helper with addresses at +0x198 and +0x1a8.
// These retail fields are absent from the declared button layout.
// Symbol: ?CommonInit@CMFCRibbonButton@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonButton__IEAAXXZ(CMFCRibbonButton* pThis) {
    (void)pThis;
}

// Symbol: ?CopyFrom@CMFCRibbonButton@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonButton* pThis, const CMFCRibbonBaseElement& src)
{
    if (!pThis || &src == pThis) return;
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(pThis, src);
    if (rs::KindOf(&src) != rs::OwnKind::Button) return;
    const auto& button = static_cast<const CMFCRibbonButton&>(src);
    pThis->SetImageIndex(button.GetImageIndex(TRUE), TRUE);
    pThis->SetImageIndex(button.GetImageIndex(FALSE), FALSE);
    impl__RemoveAllSubItems_CMFCRibbonButton__QEAAXXZ(pThis);
    auto& items = rs::State(pThis).items;
    const auto& source = rs::State(&src).items;
    items.reserve(source.size());
    for (auto* child : source) {
        auto copy = rs::CloneElement(child);
        if (copy) items.push_back(copy.release());
    }
}

// Partial: mfc140u RVA 0xe97e0 measures/draws text using button and parent state
// that OpenMFC does not model. Initialize the MS ABI CSize result buffer safely.
// Symbol: ?DrawBottomText@CMFCRibbonButton@@QEAA?AVCSize@@PEAVCDC@@H@Z
extern "C" CSize* MS_ABI impl__DrawBottomText_CMFCRibbonButton__QEAA_AVCSize__PEAVCDC__H_Z(
    CMFCRibbonButton* /*pThis*/, CSize* pResult, CDC* /*pDC*/, int /*bCalcOnly*/) {
    BuildCSizeResult(pResult, 0, 0);
    return pResult;
}

// Symbol: ?DrawImage@CMFCRibbonButton@@UEAAXPEAVCDC@@W4RibbonImageType@CMFCRibbonBaseElement@@VCRect@@@Z
extern "C" void MS_ABI impl__DrawImage_CMFCRibbonButton__UEAAXPEAVCDC__W4RibbonImageType_CMFCRibbonBaseElement__VCRect___Z(
    CMFCRibbonButton* button, CDC* dc, int type, const CRect* bounds) {
    if (button && bounds)
        button->CMFCRibbonButton::DrawImage(dc, static_cast<CMFCRibbonBaseElement::RibbonImageType>(type), *bounds);
}

// Stub: mfc140u RVA 0xe8a30 checks text-rendering context and performs text
// drawing; the required object/layout and CDC behavior are not modeled.
// Symbol: ?DrawRibbonText@CMFCRibbonButton@@UEAAHPEAVCDC@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@VCRect@@IK@Z
extern "C" int MS_ABI impl__DrawRibbonText_CMFCRibbonButton__UEAAHPEAVCDC__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__IK_Z(
    CMFCRibbonButton* pThis, CDC* pDC, const CString* strText,
    const CRect* rectText, unsigned int uiDTFlags, unsigned long clrText) {
    (void)pThis; (void)pDC; (void)strText; (void)rectText; (void)uiDTFlags; (void)clrText;
    return 0;
}

// Stub: mfc140u RVA 0xe9430 clears/rebuilds window-list sub-items, traversing
// the array at +0x248/+0x250/+0x258 and using button/window state. That array
// and the required retail button fields are absent from the declared layout.
// Symbol: ?FillWindowList@CMFCRibbonButton@@IEAAXXZ
extern "C" void MS_ABI impl__FillWindowList_CMFCRibbonButton__IEAAXXZ(CMFCRibbonButton* pThis) {
    (void)pThis;
}

// Symbol: ?FindByData@CMFCRibbonButton@@MEAAPEAVCMFCRibbonBaseElement@@_K@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonButton__MEAAPEAVCMFCRibbonBaseElement___K_Z(
    CMFCRibbonButton* pThis, unsigned __int64 dwData)
{
    if (!pThis) return nullptr;
    auto& state = rs::State(pThis);
    if (state.dwData == dwData) return pThis;
    for (auto* item : state.items)
        if (auto* match = rs::CallFindByData(item, dwData)) return match;
    return nullptr;
}

// Symbol: ?FindByID@CMFCRibbonButton@@MEAAPEAVCMFCRibbonBaseElement@@I@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonButton__MEAAPEAVCMFCRibbonBaseElement__I_Z(
    CMFCRibbonButton* pThis, unsigned int uiCmdID)
{
    if (!pThis || pThis->GetID() == uiCmdID) return pThis;
    for (auto* item : rs::State(pThis).items)
        if (auto* match = rs::CallFindByID(item, uiCmdID)) return match;
    return nullptr;
}

// Symbol: ?FindSubItemIndexByID@CMFCRibbonButton@@QEBAHI@Z
extern "C" int MS_ABI impl__FindSubItemIndexByID_CMFCRibbonButton__QEBAHI_Z(
    const CMFCRibbonButton* pThis, unsigned int uiID)
{
    const auto* state = rs::Find(pThis);
    if (!state) return -1;
    for (size_t i = 0; i < state->items.size(); ++i)
        if (state->items[i]->GetID() == uiID) return static_cast<int>(i);
    return -1;
}

// Symbol: ?GetElements@CMFCRibbonButton@@MEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElements_CMFCRibbonButton__MEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonButton* pThis,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& elements)
{
    if (!pThis) return;
    elements.Add(pThis);
    for (auto* item : rs::State(pThis).items) {
        if (rs::KindOf(item) == rs::OwnKind::Button)
            impl__GetElements_CMFCRibbonButton__MEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
                static_cast<CMFCRibbonButton*>(item), elements);
        else elements.Add(item);
    }
}

// Symbol: ?GetElementsByID@CMFCRibbonButton@@MEAAXIAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonButton__MEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonButton* pThis, unsigned int uiCmdID,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& elements)
{
    if (!pThis) return;
    if (pThis->GetID() == uiCmdID) elements.Add(pThis);
    for (auto* item : rs::State(pThis).items) rs::CallGetElementsByID(item, uiCmdID, elements);
}

// Stub: mfc140u RVA 0xe9790 reads this+0xf0, the referenced object's +0x190,
// and conditionally this+0x100 to compute 0, 1, or 2. Those base/button/group
// fields are not represented at the retail offsets in the declared layout.
// Symbol: ?GetGroupButtonExtraWidth@CMFCRibbonButton@@IEAAHXZ
extern "C" int MS_ABI impl__GetGroupButtonExtraWidth_CMFCRibbonButton__IEAAHXZ(CMFCRibbonButton* pThis) {
    (void)pThis;
    return 0;
}

// Symbol: ?GetImageSize@CMFCRibbonButton@@UEBA?AVCSize@@W4RibbonImageType@CMFCRibbonBaseElement@@@Z
extern "C" CSize* MS_ABI impl__GetImageSize_CMFCRibbonButton__UEBA_AVCSize__W4RibbonImageType_CMFCRibbonBaseElement___Z(
    const CMFCRibbonButton* button, CSize* result, int type) {
    if (result) *result = button ? button->CMFCRibbonButton::GetImageSize(
        static_cast<CMFCRibbonBaseElement::RibbonImageType>(type)) : CSize(0, 0);
    return result;
}

// Symbol: ?GetKeyTipRect@CMFCRibbonButton@@MEAA?AVCRect@@PEAVCDC@@H@Z
extern "C" CRect* MS_ABI impl__GetKeyTipRect_CMFCRibbonButton__MEAA_AVCRect__PEAVCDC__H_Z(
    CMFCRibbonButton* pThis, CRect* pResult, CDC* pDC, int bIsMenu)
{
    if (pResult) *pResult = rs::KeyTipRect(pThis, pDC, bIsMenu);
    return pResult;
}

// Partial: mfc140u RVA 0xe89e0 can substitute a button-specific tooltip
// string based on unmodeled flags. Use the base implementation's safe fallback.
// Symbol: ?GetToolTipText@CMFCRibbonButton@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetToolTipText_CMFCRibbonButton__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonButton* pThis, CString* pResult) {
    if (!pResult) return nullptr;
    impl__GetToolTipText_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
        pResult, pThis);
    return pResult;
}

extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(CMFCRibbonBaseElement*, int);

// Symbol: ?OnAccDefaultAction@CMFCRibbonButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnAccDefaultAction_CMFCRibbonButton__UEAAXXZ(CMFCRibbonButton* button) {
    if (!button || impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(button, TRUE)) return;
    if (!rs::IsOwnObject(button) && rs::VSlot<BOOL (*)(void*)>(button, 0x280)(button))
        rs::VSlot<void (*)(void*)>(button, 0x288)(button);
}

// Stub: mfc140u RVA 0xe91b0 reads base strings and calls virtual slots +0x368,
// +0x4b0 and +0x238, then updates button state including +0x214; unmodeled here.
// Symbol: ?OnAfterChangeRect@CMFCRibbonButton@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonButton__MEAAXPEAVCDC___Z(
    CMFCRibbonButton* pThis, CDC* pDC) {
    (void)pThis; (void)pDC;
}

// Symbol: ?OnClick@CMFCRibbonButton@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnClick_CMFCRibbonButton__UEAAXVCPoint___Z(
    CMFCRibbonButton* button, POINT point) {
    if (!button) return;
    const auto* state = rs::Find(button);
    if (state && !rs::RectIsEmpty(state->rect) && !::PtInRect(&state->rect, point)) return;
    impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(button, TRUE);
}

// Stub: mfc140u RVA 0xe6750 reads button flags/geometry and invokes virtual
// sizing/drawing methods; the button and text-rendering state are not modeled.
// Symbol: ?OnDrawOnList@CMFCRibbonButton@@MEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonButton__MEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    CMFCRibbonButton* pThis, CDC* pDC, CString* strText, int nTextOffset,
    const CRect* rect, int bIsSelected, int bHighlighted) {
    (void)pThis; (void)pDC; (void)strText; (void)nTextOffset;
    (void)rect; (void)bIsSelected; (void)bHighlighted;
}

// Stub: the ANSI twin's body at RVA 0xe9b40 (mfc140) dispatches through
// several virtual slots and reads button/menu state; the mfc140u symbol is
// unresolved by the supplied map, and that state/slot layout is not modeled.
// Symbol: ?OnKey@CMFCRibbonButton@@MEAAHH@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonButton__MEAAHH_Z(
    CMFCRibbonButton* pThis, int bIsMenuKey) {
    (void)pThis; (void)bIsMenuKey;
    return 0;
}
