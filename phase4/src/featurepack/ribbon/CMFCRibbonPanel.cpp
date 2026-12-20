// CMFCRibbonPanel — OpenMFC implementation.
// Sources: cbarcore.cpp, global_mfc-feature-23_impl.cpp, mfccore.cpp, ole_olectors_exports.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfcFeature23ImplSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/RibbonElementSideState.h"

namespace rs = openmfc::ribbon_side;

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

#include <cstring>
#include <string>

//=============================================================================
// Shared modeling used by the panel bodies transcribed from mfc140u below.
//
// Keep geometry and mouse tracking alongside the compact panel. Member offsets
// in the retail panel exceed the size of instances allocated by this DLL.
// Child geometry and interaction flags are shared with button groups.
namespace {

struct PanelExtraState {
    RECT rect{}, caption{};
    std::unique_ptr<CMFCRibbonButton> defaultButton;
    CMFCRibbonGallery* palette = nullptr;
    int preferredWidth = 0;
    bool menu = false;
    CMFCRibbonBaseElement* pHighlighted = nullptr;   // m_pHighlighted      +0x3e8
    BOOL bIsHighlighted = FALSE;                     // m_bIsHighlighted    +0xa8
    BOOL bMouseIsDown = FALSE;                       // m_bMouseIsDown      +0xe0
    int nScrollOffset = 0;                           // m_nScrollOffset     +0xf8
    CString strDefaultButtonKeys;                    // m_btnDefault.m_strKeys     (+0x3f0 +0xa8)
    CString strDefaultButtonMenuKeys;                // m_btnDefault.m_strMenuKeys (+0x3f0 +0xb0)
    CAccessibilityData accData;                      // m_AccData           +0x40
};

std::mutex& PanelExtrasMutex() {
    static std::mutex m;
    return m;
}

std::unordered_map<const CMFCRibbonPanel*, PanelExtraState>& PanelExtras() {
    static std::unordered_map<const CMFCRibbonPanel*, PanelExtraState> states;
    return states;
}

CMFCRibbonBaseElement* PanelHighlighted(const CMFCRibbonPanel* pPanel) {
    std::lock_guard<std::mutex> lock(PanelExtrasMutex());
    auto it = PanelExtras().find(pPanel);
    return it == PanelExtras().end() ? nullptr : it->second.pHighlighted;
}

void SetPanelHighlighted(const CMFCRibbonPanel* pPanel, CMFCRibbonBaseElement* pElem) {
    std::lock_guard<std::mutex> lock(PanelExtrasMutex());
    PanelExtras()[pPanel].pHighlighted = pElem;
}

void ErasePanelExtras(const CMFCRibbonPanel* pPanel) {
    std::lock_guard<std::mutex> lock(PanelExtrasMutex());
    PanelExtras().erase(pPanel);
}

// Copy of the panel's element list (ribbon_state side table), taken under
// RibbonMutex() so that element thunks are called without holding it.
// Separators are stored as null entries there and are dropped.
std::vector<CMFCRibbonBaseElement*> PanelElements(const CMFCRibbonPanel* pPanel) {
    std::vector<CMFCRibbonBaseElement*> out;
    std::lock_guard<std::mutex> lock(openmfc::ribbon_state::RibbonMutex());
    auto it = openmfc::ribbon_state::RibbonPanelStates().find(pPanel);
    if (it == openmfc::ribbon_state::RibbonPanelStates().end()) return out;
    for (CMFCRibbonBaseElement* p : it->second.elements) {
        if (p != nullptr) out.push_back(p);
    }
    return out;
}

RECT ElementRect(const CMFCRibbonBaseElement* element) {
    return rs::Rect(element);
}

RECT PanelRect(const CMFCRibbonPanel* panel) {
    std::lock_guard<std::mutex> lock(PanelExtrasMutex());
    const auto it = PanelExtras().find(panel);
    return it != PanelExtras().end() ? it->second.rect : RECT{};
}

CMFCRibbonButton* DefaultButton(const CMFCRibbonPanel* panel, bool create = false) {
    std::lock_guard<std::mutex> lock(PanelExtrasMutex());
    auto& button = PanelExtras()[panel].defaultButton;
    if (create && !button) button = std::make_unique<CMFCRibbonButton>(0, panel->GetName(), -1, -1);
    return button.get();
}

void CollectVisible(const CMFCRibbonPanel* panel, RibbonElementArray& output) {
    if (!panel) return;
    for (auto* element : PanelElements(panel)) rs::CallGetVisibleElements(element, output);
    if (auto* button = DefaultButton(panel)) rs::CallGetVisibleElements(button, output);
}

CSize CaptionSize(const CMFCRibbonPanel* panel, CDC* dc) {
    const auto name = panel->GetName();
    SIZE text{name.GetLength() * 7, 16};
    if (dc && dc->GetSafeHdc() && !name.IsEmpty())
        ::GetTextExtentPoint32W(dc->GetSafeHdc(), name.GetString(), name.GetLength(), &text);
    return CSize(text.cx + 8, text.cy + 4);
}

struct PanelLayout {
    struct Placement {
        CMFCRibbonBaseElement* element;
        RECT rect;
    };
    std::vector<Placement> placements;
    int width;
};

// A separator starts a new column. Each column holds up to three rows and
// uses the widest row as its width. Use the same pass for measuring and
// placing children, so probing the available width never moves live controls.
PanelLayout LayoutColumns(CMFCRibbonPanel* panel, CDC* dc, const CRect& bounds) {
    PanelLayout layout{};
    int x = bounds.left + 2, y = bounds.top + 2, width = 0;
    size_t first = 0;
    const auto finishColumn = [&] {
        for (size_t i = first; i < layout.placements.size(); ++i)
            layout.placements[i].rect.right = x + width;
        first = layout.placements.size();
        x += width + 2;
        y = bounds.top + 2;
        width = 0;
    };
    const int count = panel->GetCount();
    for (int i = 0; i < count; ++i) {
        auto* item = panel->GetElement(i);
        if (!item) {
            finishColumn();
            x += 2;
            continue;
        }
        const auto size = rs::MeasureElement(item, dc);
        if (width && (y + size.cy > bounds.bottom || layout.placements.size() - first == 3))
            finishColumn();
        width = std::max(width, size.cx);
        layout.placements.push_back({item, {x, y, x + size.cx, std::min(y + size.cy, bounds.bottom)}});
        y += size.cy;
    }
    finishColumn();
    layout.width = x - bounds.left;
    return layout;
}

POINT UnpackPoint(long long packed) {
    POINT pt;
    std::memcpy(&pt, &packed, sizeof pt);
    return pt;
}

bool PanelRuntimeClassIs(const CObject* pObject, const char* szName) {
    if (pObject == nullptr) return false;
    const CRuntimeClass* pClass = pObject->GetRuntimeClass();
    while (pClass != nullptr) {
        if (pClass->m_lpszClassName != nullptr && std::strcmp(pClass->m_lpszClassName, szName) == 0)
            return true;
        pClass = pClass->m_pfnGetBaseClass ? pClass->m_pfnGetBaseClass() : nullptr;
    }
    return false;
}

} // namespace

// Exported element / bar thunks the bodies below reach (definitions in
// CMFCRibbonBaseElement.cpp, CMFCRibbonButtonsGroup.cpp, CMFCRibbonEdit.cpp,
// CMFCRibbonGallery.cpp, CMFCRibbonBar.cpp).
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonBaseElement__UEAAPEAV1_XZ(
    CMFCRibbonBaseElement* pThis);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetPressed_CMFCRibbonBaseElement__UEAAPEAV1_XZ(
    CMFCRibbonBaseElement* pThis);
extern "C" void MS_ABI impl__GetVisibleElements_CMFCRibbonBaseElement__UEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonBaseElement* pThis, CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonBaseElement__UEAAPEAV1_VCPoint___Z(
    CMFCRibbonBaseElement* pThis, long long point);
extern "C" void MS_ABI impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement* pThis);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(
    CMFCRibbonBaseElement* pThis, long long point);
extern "C" int MS_ABI impl__NotifyControlCommand_CMFCRibbonBaseElement__MEAAHHH_K_J_Z(
    CMFCRibbonBaseElement* pThis, int bAccelerator, int nNotifyCode, WPARAM wParam, LPARAM lParam);
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonBaseElement__UEAAXPEAVCDC___Z(
    CMFCRibbonBaseElement* pThis, CDC* pDC);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement* pThis, CWnd* pParent, CAccessibilityData& data);
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonButtonsGroup__MEAAXH_Z(CMFCRibbonButtonsGroup* pThis, int bIsRTL);
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonEdit__UEAAXH_Z(void* pThis, int bIsRTL);
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonGallery__UEAAXH_Z(CMFCRibbonGallery* pThis, int bIsRTL);
extern "C" void MS_ABI impl__OnShow_CMFCRibbonButtonsGroup__MEAAXH_Z(CMFCRibbonButtonsGroup* pThis, int bShow);
extern "C" void MS_ABI impl__OnShow_CMFCRibbonEdit__UEAAXH_Z(void* pThis, int bShow);
extern "C" void MS_ABI impl__PopTooltip_CMFCRibbonBar__QEAAXXZ(CMFCRibbonBar* pThis);
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonBaseElement__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
    CMFCRibbonBaseElement* pThis, class CMFCRibbonCmdUI* pCmdUI, CFrameWnd* pTarget, int bDisableIfNoHandler);
// This file's own thunks, used before their definitions.
extern "C" CWnd* MS_ABI impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ(const CMFCRibbonPanel* pThis);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonPanel__UEAAPEAVCMFCRibbonBaseElement__VCPoint__H_Z(
    CMFCRibbonPanel* pThis, long long point, int bCheckPanelCaption);
extern "C" void MS_ABI impl__RedrawElement_CMFCRibbonPanel__MEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonPanel* pThis, CMFCRibbonBaseElement* pElem);
extern "C" void MS_ABI impl__ScrollPalette_CMFCRibbonPanel__IEAAXHH_Z(
    CMFCRibbonPanel* pThis, int nScrollOffset, int bIsDelta);

namespace {

// Element OnShow (vftable +0x260): the base slot is the inline no-op at
// mfc140u 0x27d0; the exported overrides are CMFCRibbonButtonsGroup (0xea950)
// and CMFCRibbonEdit (0xfc3e0, inherited by CMFCRibbonComboBox).
void ElementOnShow(CMFCRibbonBaseElement* pElem, BOOL bShow) {
    if (PanelRuntimeClassIs(pElem, "CMFCRibbonButtonsGroup"))
        impl__OnShow_CMFCRibbonButtonsGroup__MEAAXH_Z(static_cast<CMFCRibbonButtonsGroup*>(pElem), bShow);
    else if (PanelRuntimeClassIs(pElem, "CMFCRibbonEdit"))
        impl__OnShow_CMFCRibbonEdit__UEAAXH_Z(pElem, bShow);
}

// Element OnRTLChanged (vftable +0x3f8): base is the same inline no-op; the
// exported overrides are CMFCRibbonButtonsGroup (0xeb760), CMFCRibbonEdit
// (0xfc860) and CMFCRibbonGallery (0x114c80).
void ElementOnRTLChanged(CMFCRibbonBaseElement* pElem, BOOL bIsRTL) {
    if (PanelRuntimeClassIs(pElem, "CMFCRibbonButtonsGroup"))
        impl__OnRTLChanged_CMFCRibbonButtonsGroup__MEAAXH_Z(static_cast<CMFCRibbonButtonsGroup*>(pElem), bIsRTL);
    else if (PanelRuntimeClassIs(pElem, "CMFCRibbonEdit"))
        impl__OnRTLChanged_CMFCRibbonEdit__UEAAXH_Z(pElem, bIsRTL);
    else if (PanelRuntimeClassIs(pElem, "CMFCRibbonGallery"))
        impl__OnRTLChanged_CMFCRibbonGallery__UEAAXH_Z(reinterpret_cast<CMFCRibbonGallery*>(pElem), bIsRTL);
}

} // namespace


























// Symbol: ??1CMFCRibbonPanel@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonPanel__UEAA_XZ(void* pThis) {
    auto* panel = reinterpret_cast<CMFCRibbonPanel*>(pThis);
    if (!panel) return;

    {
        std::lock_guard<std::mutex> lock(g_ribbonMutex);
        auto panelIt = g_ribbonPanels.find(panel);
        if (panelIt != g_ribbonPanels.end()) {
            std::vector<CMFCRibbonBaseElement*> ownedElements(panelIt->second.ownedElements.begin(), panelIt->second.ownedElements.end());
            g_ribbonPanels.erase(panelIt);
            for (CMFCRibbonBaseElement* element : ownedElements) {
                delete element;
            }
        }
        for (auto& [_, categoryState] : g_ribbonCategories) {
            categoryState.ownedPanels.erase(panel);
            auto& panels = categoryState.panels;
            panels.erase(std::remove(panels.begin(), panels.end(), panel), panels.end());
        }
    }

    panel->CMFCRibbonPanel::~CMFCRibbonPanel();
}
// Symbol: ?Add@CMFCRibbonPanel@@UEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__Add_CMFCRibbonPanel__UEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonPanel* pThis, CMFCRibbonBaseElement* pElement) {
    if (!pThis || !pElement) return;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    auto& state = g_ribbonPanels[pThis];
    state.elements.push_back(pElement);
    state.ownedElements.insert(pElement);
}
// Symbol: ?AddSeparator@CMFCRibbonPanel@@UEAAXXZ
extern "C" void MS_ABI impl__AddSeparator_CMFCRibbonPanel__UEAAXXZ(CMFCRibbonPanel* pThis) {
    if (!pThis) return;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    g_ribbonPanels[pThis].elements.push_back(nullptr);
}
// Symbol: ?GetCount@CMFCRibbonPanel@@QEBAHXZ
extern "C" int MS_ABI impl__GetCount_CMFCRibbonPanel__QEBAHXZ(const CMFCRibbonPanel* pThis) {
    if (!pThis) return 0;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    auto it = g_ribbonPanels.find(const_cast<CMFCRibbonPanel*>(pThis));
    return (it == g_ribbonPanels.end()) ? 0 : static_cast<int>(it->second.elements.size());
}
// Symbol: ?GetElement@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@H@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetElement_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__H_Z(
    const CMFCRibbonPanel* pThis, int nIndex) {
    if (!pThis || nIndex < 0) return nullptr;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    auto it = g_ribbonPanels.find(const_cast<CMFCRibbonPanel*>(pThis));
    if (it == g_ribbonPanels.end()) return nullptr;
    const auto& elements = it->second.elements;
    if (nIndex >= static_cast<int>(elements.size())) return nullptr;
    return elements[static_cast<size_t>(nIndex)];
}
// Symbol: ?CreateObject@CMFCRibbonPanel@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonPanel__SAPEAVCObject__XZ() {
    return new CMFCRibbonPanel();
}
// Symbol: ?GetRuntimeClass@CMFCRibbonPanel@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCRibbonPanel__UEBAPEAUCRuntimeClass__XZ(
    const CMFCRibbonPanel* pThis) {
    return CMFCRibbonPanel::GetThisClass();
}
// Symbol: ?GetThisClass@CMFCRibbonPanel@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonPanel__SAPEAUCRuntimeClass__XZ() {
    return CMFCRibbonPanel::GetThisClass();
}
// CMFCRibbonPanel::AddToolBar(UINT, UINT, UINT, UINT) -- retail (RVA
// 0x116810, ~0x290 bytes) loads the toolbar resource, builds a
// CMFCRibbonButtonsGroup (small/large image lists + element array) and
// appends it to the buttons-groups array.  CMFCRibbonButtonsGroup is only
// forward-declared and the panel's group storage is not modeled.
// TODO(clean-room): transcribed partially -- toolbar-group construction is
// not modeled.
// Symbol: ?AddToolBar@CMFCRibbonPanel@@QEAAPEAVCMFCRibbonButtonsGroup@@IIII@Z
extern "C" CMFCRibbonButtonsGroup* MS_ABI impl__AddToolBar_CMFCRibbonPanel__QEAAPEAVCMFCRibbonButtonsGroup__IIII_Z(
    CMFCRibbonPanel* pThis, unsigned int /*uiToolbarResID*/, unsigned int /*uiSmallImageResID*/,
    unsigned int /*uiLargeImageResID*/, unsigned int /*nImageCount*/)
{
    if (!pThis) return nullptr;
    return nullptr;
}
// Symbol: ?CalcTotalWidth@CMFCRibbonPanel@@IEAAHXZ
extern "C" int MS_ABI impl__CalcTotalWidth_CMFCRibbonPanel__IEAAHXZ(
    CMFCRibbonPanel* pThis)
{
    if (!pThis) return 0;
    const auto& state = PanelExtras()[pThis];
    LONG right = state.rect.left;
    for (auto* element : PanelElements(pThis)) {
        auto rect = ElementRect(element);
        if (!::IsRectEmpty(&rect)) right = std::max(right, rect.right);
    }
    if (right != state.rect.left) return right - state.rect.left + (state.menu ? 0 : 2);
    const auto collapsed = rs::Rect(state.defaultButton.get());
    return rs::RectIsEmpty(collapsed) ? state.preferredWidth : collapsed.right - collapsed.left;
}
// CMFCRibbonPanel::CancelMode() -- retail resets the pressed state (+0x3e8,
// +0xe0), calls the pressed element's CancelMode virtuals (vtable+0x450/
// +0x458), forwards to the parent bar's CancelMode (vtable+0x220) and clears
// the captured flag at +0xa8.  None of that state is modeled.
// TODO(clean-room): transcribed partially -- pressed/capture state is not
// modeled.
// Symbol: ?CancelMode@CMFCRibbonPanel@@IEAAXXZ
extern "C" void MS_ABI impl__CancelMode_CMFCRibbonPanel__IEAAXXZ(
    CMFCRibbonPanel* pThis)
{
    if (!pThis) return;
}
// CMFCRibbonPanel::CenterElementsInColumn(int, int, int) -- retail centers
// the element rects (+0xc8) of [nFirst..nLast] around a computed center using
// the panel margins (+0xd4/+0xf4/+0x118) and the element's bottom edge.  The
// element geometry is not modeled.
// TODO(clean-room): transcribed partially -- element/panel layout geometry is
// not modeled.
// Symbol: ?CenterElementsInColumn@CMFCRibbonPanel@@IEAAXHHH@Z
extern "C" void MS_ABI impl__CenterElementsInColumn_CMFCRibbonPanel__IEAAXHHH_Z(
    CMFCRibbonPanel* pThis, int /*nFirst*/, int /*nLast*/, int /*nCenter*/)
{
    if (!pThis) return;
}
// Symbol: ?CleanUpSizes@CMFCRibbonPanel@@IEAAXXZ
extern "C" void MS_ABI impl__CleanUpSizes_CMFCRibbonPanel__IEAAXXZ(
    CMFCRibbonPanel* pThis)
{
    if (!pThis) return;
    PanelExtras()[pThis].preferredWidth = 0;
    for (auto* item : PanelElements(pThis)) rs::CallCleanUpSizes(item);
}
// CMFCRibbonPanel::CommonInit(const wchar_t*, HICON) -- retail (RVA 0x116260)
// stores the name CString (+0x140), constructs the default-button array
// (+0x3f0) and the element CArray (+0x6d8).  The clean-room CMFCRibbonPanel
// ctor already initializes the object and m_strName is not reachable from a
// free function (it is protected), so the body keeps the type-correct no-op.
// TODO(clean-room): transcribed partially -- panel init state beyond the
// declared members is not modeled.
// Symbol: ?CommonInit@CMFCRibbonPanel@@IEAAXPEB_WPEAUHICON__@@@Z
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonPanel__IEAAXPEB_WPEAUHICON_____Z(
    CMFCRibbonPanel* pThis, const wchar_t* /*lpszName*/, HICON /*hIcon*/)
{
    if (!pThis) return;
}
// CMFCRibbonPanel::CopyFrom(CMFCRibbonPanel&) -- retail copies ~10 scalar
// members, the CString at +0x140, the groups array (+0x6a8), the elements
// array (+0x6d8, cloning each element through CopyFrom) and the launch
// button.  Only m_strName (protected) plus padding are declared and the side
// table has no clone support, so nothing can be copied safely.
// TODO(clean-room): transcribed partially -- panel member/array cloning is
// not modeled.
// Symbol: ?CopyFrom@CMFCRibbonPanel@@MEAAXAEAV1@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonPanel__MEAAXAEAV1__Z(
    CMFCRibbonPanel* pThis, CMFCRibbonPanel& /*src*/)
{
    if (!pThis) return;
}
// CMFCRibbonPanel::DoPaint(CDC*) -- retail (RVA 0x116ca0) paints the panel
// background, caption, launch button and every element through the visual
// manager.  None of the panel drawing state is modeled.
// TODO(clean-room): transcribed partially -- panel drawing is not modeled.
// Symbol: ?DoPaint@CMFCRibbonPanel@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DoPaint_CMFCRibbonPanel__MEAAXPEAVCDC___Z(
    CMFCRibbonPanel* pThis, CDC* /*pDC*/)
{
    if (!pThis) return;
}
// CMFCRibbonPanel::EnableLaunchButton(UINT, int, const wchar_t*) -- retail
// stores the command ID at +0x328 and forwards text/visibility to the embedded
// launch button at +0x170 (vtable+0x170/+0x180).  Its state is not modeled.
// TODO(clean-room): transcribed partially -- launch-button state is not
// modeled.
// Symbol: ?EnableLaunchButton@CMFCRibbonPanel@@QEAAXIHPEB_W@Z
extern "C" void MS_ABI impl__EnableLaunchButton_CMFCRibbonPanel__QEAAXIHPEB_W_Z(
    CMFCRibbonPanel* pThis, unsigned int /*uiCmdID*/, int /*bEnable*/, const wchar_t* /*lpszText*/)
{
    if (!pThis) return;
}
// CMFCRibbonPanel::FindByData(unsigned __int64) const -- retail scans the
// elements calling their virtual FindByData, then tests the launch button
// (+0x3f0).  OpenMFC's CMFCRibbonBaseElement has no data member/accessor, so
// no element can ever match (same caveat as the CMFCRibbonBaseElement::FindByData
// implementation in global_mfc-feature-22_impl.cpp).
// TODO(clean-room): transcribed partially -- element data members are not
// modeled.
// Symbol: ?FindByData@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@_K@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement___K_Z(
    const CMFCRibbonPanel* pThis, unsigned long long /*dwData*/)
{
    if (!pThis) return nullptr;
    return nullptr;
}
// Symbol: ?FindByID@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@I@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__I_Z(
    const CMFCRibbonPanel* pThis, unsigned int nID)
{
    for (auto* item : PanelElements(pThis))
        if (auto* match = rs::CallFindByID(item, nID)) return match;
    return nullptr;
}
// Symbol: ?GetCaptionSize@CMFCRibbonPanel@@IEBA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetCaptionSize_CMFCRibbonPanel__IEBA_AVCSize__PEAVCDC___Z(
    const CMFCRibbonPanel* pThis, CSize* pRet, CDC* pDC)
{
    if (pRet) *pRet = pThis ? CaptionSize(pThis, pDC) : CSize();
    return pRet;
}
// Symbol: ?GetDroppedDown@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel* pThis)
{
    if (!pThis) return nullptr;
    if (auto* button = DefaultButton(pThis))
        if (auto* match = rs::CallGetDroppedDown(button)) return match;
    for (auto* item : PanelElements(pThis))
        if (auto* match = rs::CallGetDroppedDown(item)) return match;
    return nullptr;
}
CMFCRibbonPanel::CMFCRibbonPanel(const wchar_t* lpszName, HICON hIcon)
    : m_hIcon(hIcon) {
    if (lpszName) m_strName = lpszName;
    memset(_ribbonpanel_padding, 0, sizeof(_ribbonpanel_padding));
    g_ribbonPanelStates[this];
}
CMFCRibbonPanel::~CMFCRibbonPanel() {
    ClearRibbonPanelState(this);
    ErasePanelExtras(this);
}
void CMFCRibbonPanel::Add(CMFCRibbonBaseElement* pElem) {
    if (!pElem) return;
    RibbonPanelState& state = g_ribbonPanelStates[this];
    state.elements.push_back(pElem);
    state.ownedElements.insert(pElem);
}
void CMFCRibbonPanel::AddSeparator() {
    g_ribbonPanelStates[this].elements.push_back(nullptr);
}
int CMFCRibbonPanel::GetCount() const {
    auto it = g_ribbonPanelStates.find(this);
    return it == g_ribbonPanelStates.end() ? 0 : static_cast<int>(it->second.elements.size());
}
CMFCRibbonBaseElement* CMFCRibbonPanel::GetElement(int nIndex) const {
    auto it = g_ribbonPanelStates.find(this);
    if (it == g_ribbonPanelStates.end()) return nullptr;
    if (nIndex < 0 || nIndex >= static_cast<int>(it->second.elements.size())) return nullptr;
    return it->second.elements[static_cast<size_t>(nIndex)];
}
CString CMFCRibbonPanel::GetName() const { return m_strName; }
// Symbol: ??0CMFCRibbonPanel@@IEAA@PEAVCMFCRibbonGallery@@@Z
// CMFCRibbonPanel::CMFCRibbonPanel()
extern "C" void* MS_ABI impl___0CMFCRibbonPanel__IEAA_PEAVCMFCRibbonGallery___Z(
    void* storage, CMFCRibbonGallery* palette) {
    if (!storage) return nullptr;
    auto* panel = new (storage) CMFCRibbonPanel();
    PanelExtras()[panel].palette = palette;
    return panel;
}
// Symbol: ??0CMFCRibbonPanel@@IEAA@PEB_WPEAUHICON__@@@Z
// CMFCRibbonPanel::CMFCRibbonPanel(const wchar_t* lpszName, HICON hIcon)
extern "C" void* MS_ABI impl___0CMFCRibbonPanel__IEAA_PEB_WPEAUHICON_____Z(
    void* storage, const wchar_t* pName, HICON hIcon) {
    return storage ? new (storage) CMFCRibbonPanel(pName, hIcon) : nullptr;
}
//=============================================================================
// CMFCRibbonPanel -- element-collection and list-mutation exports.
//
// The retail panel keeps its elements in a CArray at +0x6d8 (data) / +0x6e0
// (count) and dispatches to the element virtuals for the per-element work.
// OpenMFC's clean-room CMFCRibbonPanel declares none of those members and
// CMFCRibbonBaseElement declares none of those virtuals, so the element list
// lives in the ribbon_state side table (see CMFCRibbonPanel::Add above) and
// the bodies below call the exported base-element implementations directly
// instead of dispatching through a vtable.  A separator is a null entry in
// that list (see CMFCRibbonPanel::AddSeparator above), so null entries are
// skipped by every scan.
//=============================================================================

// Base-element implementations the retail panel reaches through the element
// vtable; definitions live in featurepack/ribbon/CMFCRibbonBaseElement.cpp.
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonBaseElement__UEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonBaseElement* pThis, unsigned int uiCmd,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements);
extern "C" void MS_ABI impl__GetItemIDsList_CMFCRibbonBaseElement__MEBAXAEAV__CList_II___Z(
    const CMFCRibbonBaseElement* pThis, CList<unsigned int, unsigned int>& lstIDs);
// CMFCRibbonCmdUI is not declared by the clean-room headers; only a pointer
// to it crosses the OnUpdateCmdUI signature below.
class CMFCRibbonCmdUI;
class CMFCRibbonPanelMenu;
class CMFCRibbonDefaultPanelButton;
// CMFCRibbonBaseElement::CopyFrom (element vtable +0x2e0); the definition in
// featurepack/ribbon/CMFCRibbonBaseElement.cpp copies the modeled command ID.
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(
    CMFCRibbonBaseElement* pThis, const CMFCRibbonBaseElement& src);
// CMFCRibbonButton::SetMenu overloads -- defined in
// featurepack/ribbon/CMFCRibbonButton.cpp (typed, currently no-op bodies).
extern "C" void MS_ABI impl__SetMenu_CMFCRibbonButton__QEAAXIHH_Z(
    CMFCRibbonButton* pThis, unsigned int uiMenuResID, int bRightAlign, int bTopAlign);
extern "C" void MS_ABI impl__SetMenu_CMFCRibbonButton__QEAAXPEAUHMENU____HH_Z(
    CMFCRibbonButton* pThis, HMENU hMenu, int bRightAlign, int bTopAlign);

namespace {

// Retail links a panel to its category through m_pParent (+0x158, stored by
// CMFCRibbonCategory::AddPanel at 0x1800ee4db in mfc140) and a category to
// its bar through m_pParentRibbonBar (+0x760, stored by
// CMFCRibbonCategory::CommonInit).  The clean-room objects declare neither
// pointer; OpenMFC records the same two relationships in the ribbon_state
// side tables (RibbonCategoryStates()[category].panels and
// RibbonBarStates()[bar].categories), so the links are recovered by a reverse
// lookup.  Both helpers must be called with RibbonMutex() held.
const CMFCRibbonCategory* PanelParentCategory(const CMFCRibbonPanel* pPanel)
{
    for (const auto& entry : openmfc::ribbon_state::RibbonCategoryStates()) {
        const auto& panels = entry.second.panels;
        if (std::find(panels.begin(), panels.end(), pPanel) != panels.end()) {
            return entry.first;
        }
    }
    return nullptr;
}

const CMFCRibbonBar* CategoryParentBar(const CMFCRibbonCategory* pCategory)
{
    if (pCategory == nullptr) return nullptr;
    for (const auto& entry : openmfc::ribbon_state::RibbonBarStates()) {
        const auto& categories = entry.second.categories;
        if (std::find(categories.begin(), categories.end(), pCategory) != categories.end()) {
            return entry.first;
        }
    }
    return nullptr;
}

// OpenMFC currently carries TWO CRuntimeClass descriptors for every ribbon
// class: the file-scope globals in featurepack/ribbon/RuntimeClasses.cpp
// (what the exported GetThisClass thunks return, and therefore what an MSVC
// client's RUNTIME_CLASS() chain reaches) and the static members defined by
// IMPLEMENT_DYNAMIC in detail/MfccoreSupport.cpp (what the vtable of an
// object constructed inside this DLL returns from GetRuntimeClass).  Checked
// with nm on build-phase4/obj: `D classCMFCRibbonButton` in RuntimeClasses.o
// versus `D _ZN16CMFCRibbonButton21classCMFCRibbonButtonE` in
// MfccoreSupport.o.  Retail's IsKindOf / IsDerivedFrom compare descriptor
// pointers; across those two worlds a pointer compare never matches, so the
// class tests in this file walk the m_pfnGetBaseClass chain and compare
// m_lpszClassName instead.  Class names are unique, so the answer is the one
// retail's pointer compare gives.  This is a deviation forced by the duplicate
// descriptors; drop it once a single descriptor per class exists.
bool RuntimeClassDerivesFrom(const CRuntimeClass* pClass, const char* szName)
{
    while (pClass != nullptr) {
        if (pClass->m_lpszClassName != nullptr &&
            std::strcmp(pClass->m_lpszClassName, szName) == 0) {
            return true;
        }
        pClass = pClass->m_pfnGetBaseClass ? pClass->m_pfnGetBaseClass() : nullptr;
    }
    return false;
}

// vtable slot 0 is GetRuntimeClass for MSVC-built and OpenMFC-built objects
// alike (see the header comment of core/runtime/CObject.cpp).
bool ObjectIsKindOf(const CObject* pObject, const char* szName)
{
    if (pObject == nullptr) return false;
    return RuntimeClassDerivesFrom(pObject->GetRuntimeClass(), szName);
}

} // namespace

namespace {

// The IAccessible entry points below take/return a VARIANT.  On x64 a VARIANT
// is 16 bytes, so MSVC passes it by pointer to a caller-owned copy -- which is
// exactly what the retail bodies do (`cmpw $0x3,(%rdx)`, `mov %eax,0x8(%rdi)`).
// Only the two fields those bodies touch are needed here: the discriminant at
// +0 and the long at +8.
struct RibbonAccVariant {
    unsigned short vt;
    unsigned short wReserved1;
    unsigned short wReserved2;
    unsigned short wReserved3;
    long           lVal;
};
static_assert(sizeof(RibbonAccVariant) >= 12, "VARIANT prefix");

constexpr unsigned short kVarTypeEmpty = 0;   // VT_EMPTY
constexpr unsigned short kVarTypeI4 = 3;      // VT_I4
constexpr long kHrOk = 0L;                    // S_OK
constexpr long kHrFalse = 1L;                 // S_FALSE
constexpr long kHrInvalidArg = (long)0x80070057L; // E_INVALIDARG

// NAVDIR_* constants from oleacc.h, as retail's accNavigate dispatches on
// them (the `sub $3 / sub $1 ...` chain starting at the instruction
// 0x18011d6ab inside accNavigate, entry RVA 0x11d650 in mfc140u).
constexpr long kNavDirLeft = 3;
constexpr long kNavDirRight = 4;
constexpr long kNavDirNext = 5;
constexpr long kNavDirPrevious = 6;
constexpr long kNavDirFirstChild = 7;
constexpr long kNavDirLastChild = 8;

} // namespace

// This file's own exported GetParentWnd (defined further down); retail's
// accessibility bodies reach it through the panel vtable slot +0x158.
extern "C" CWnd* MS_ABI impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ(
    const CMFCRibbonPanel* pThis);
// CWnd::ClientToScreen(LPRECT) -- defined in core/window/Thunks.cpp.
extern "C" void MS_ABI impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(
    const CWnd* pThis, RECT* pRect);

// CMFCRibbonPanel::accDoDefaultAction(VARIANT) -- retail (RVA 0x11e710),
// transcribed:
//     if (varChild.vt != VT_I4)  return E_INVALIDARG;   // cmpw $0x3,(%rdx)
//     if (varChild.lVal == 0)    return S_FALSE;        // 0x18011e7bc, eax = 1
//     CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
//     GetVisibleElements(ar);                           // 0x18011dd10
//     if (varChild.lVal - 1 < 0 || varChild.lVal - 1 >= ar.GetSize())
//         return E_INVALIDARG;                          // 0x18011e7cc
//     ar[varChild.lVal - 1]->OnAccDefaultAction();       // element vtable +0x2c8
//     return S_OK;
// The visible-element set is decided by the element rect at +0xc8 (base
// GetVisibleElements, RVA 0x11b90), which OpenMFC does not model, so the local
// array is always empty here and every varChild.lVal != 0 lands on retail's
// own out-of-range E_INVALIDARG.  That makes the whole return contract exactly
// determined for the modeled state, so it is transcribed rather than stubbed.
// Deviation: the null-pointer guard.  Retail dereferences the VARIANT copy
// unconditionally (MSVC passes the 16-byte VARIANT by pointer); a null
// pointer there is a caller bug, and E_INVALIDARG beats an access violation.
// TODO(clean-room): partially transcribed -- element rects are not modeled,
// so the "perform the child's default action" path is unreachable.
// Symbol: ?accDoDefaultAction@CMFCRibbonPanel@@MEAAJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accDoDefaultAction_CMFCRibbonPanel__MEAAJUtagVARIANT___Z(
    CMFCRibbonPanel* /*pThis*/, const RibbonAccVariant* pvarChild)
{
    if (pvarChild == nullptr) return kHrInvalidArg;
    if (pvarChild->vt != kVarTypeI4) return kHrInvalidArg;
    if (pvarChild->lVal == 0) return kHrFalse;
    return kHrInvalidArg; // no visible child can be resolved
}

// Symbol: ?accHitTest@CMFCRibbonPanel@@MEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CMFCRibbonPanel__MEAAJJJPEAUtagVARIANT___Z(
    CMFCRibbonPanel* pThis, long xLeft, long yTop, RibbonAccVariant* pvarChild)
{
    if (!pvarChild) return kHrInvalidArg;
    pvarChild->vt = kVarTypeI4;
    pvarChild->lVal = 0;
    auto* parent = impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ(pThis);
    if (!parent || !parent->GetSafeHwnd()) return kHrFalse;
    POINT pt{xLeft, yTop};
    ::ScreenToClient(parent->GetSafeHwnd(), &pt);
    RibbonElementArray visible;
    CollectVisible(pThis, visible);
    for (INT_PTR i = 0; i < visible.GetCount(); ++i) {
        const RECT rect = ElementRect(visible[i]);
        if (::PtInRect(&rect, pt)) {
            pvarChild->lVal = static_cast<long>(i + 1);
            break;
        }
    }
    return kHrOk;
}

// Symbol: ?accLocation@CMFCRibbonPanel@@MEAAJPEAJ000UtagVARIANT@@@Z
extern "C" long MS_ABI impl__accLocation_CMFCRibbonPanel__MEAAJPEAJ000UtagVARIANT___Z(
    CMFCRibbonPanel* pThis, long* pxLeft, long* pyTop, long* pcxWidth,
    long* pcyHeight, const RibbonAccVariant* pvarChild)
{
    if (!pxLeft || !pyTop || !pcxWidth || !pcyHeight) return kHrInvalidArg;
    if (!pvarChild || pvarChild->vt != kVarTypeI4 || pvarChild->lVal < 0) return kHrOk;
    auto* parent = impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ(pThis);
    if (!parent || !parent->GetSafeHwnd()) return kHrFalse;
    RECT rect = PanelRect(pThis);
    if (pvarChild->lVal > 0) {
        RibbonElementArray visible;
        CollectVisible(pThis, visible);
        if (pvarChild->lVal > visible.GetCount()) return kHrFalse;
        rect = ElementRect(visible[pvarChild->lVal - 1]);
    }
    impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(parent, &rect);
    *pxLeft = rect.left;
    *pyTop = rect.top;
    *pcxWidth = rect.right - rect.left;
    *pcyHeight = rect.bottom - rect.top;
    return kHrOk;
}

// CMFCRibbonPanel::accNavigate(long, VARIANT, VARIANT*) -- retail (RVA
// 0x11e3c0; mfc140u RVA 0x11d650), transcribed:
//     if (pvarEndUpAt == NULL) return E_INVALIDARG;
//     pvarEndUpAt->vt = VT_EMPTY;                       // `mov %ax,(%r9)`, eax 0
//     if (varStart.vt != VT_I4) return E_INVALIDARG;
//     CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
//     GetVisibleElements(ar);                           // 0x18011cfa0 (mfc140u)
//     switch (navDir) {                                 // `sub $3 / sub $1 ...` chain
//     case NAVDIR_FIRSTCHILD:                           // 7
//         if (varStart.lVal != 0) return S_FALSE;
//         pvarEndUpAt->vt = VT_I4; pvarEndUpAt->lVal = 1; return S_OK;
//     case NAVDIR_LASTCHILD:                            // 8
//         if (varStart.lVal != 0) return S_FALSE;
//         pvarEndUpAt->vt = VT_I4; pvarEndUpAt->lVal = ar.GetSize(); return S_OK;
//     case NAVDIR_RIGHT: case NAVDIR_NEXT:              // 4, 5
//         if (varStart.lVal != 0) {
//             pvarEndUpAt->vt = VT_I4; pvarEndUpAt->lVal = varStart.lVal + 1;
//             if (pvarEndUpAt->lVal <= ar.GetSize()) return S_OK;
//             pvarEndUpAt->vt = VT_EMPTY; return S_FALSE;
//         }
//         <sibling panel: m_pParent (+0x158) -> GetPanelIndex(this) + 1 <
//          m_pParent->panel count (+0x7b0) ? GetPanel(i) : S_FALSE>
//     case NAVDIR_LEFT: case NAVDIR_PREVIOUS:           // 3, 6
//         if (varStart.lVal != 0) {
//             pvarEndUpAt->vt = VT_I4; pvarEndUpAt->lVal = varStart.lVal - 1;
//             if (pvarEndUpAt->lVal > 0) return S_OK;
//             pvarEndUpAt->vt = VT_EMPTY; return S_FALSE;
//         }
//         <sibling panel: GetPanelIndex(this) - 1 >= 0 ? GetPanel(i) : S_FALSE>
//     default: return S_FALSE;                          // UP, DOWN, anything else
//     }
//     // sibling panel found: pvarEndUpAt->vt = VT_DISPATCH (9);
//     // pPanel->ExternalAddRef();                       // 0x18026cd80 (mfc140u)
//     // pvarEndUpAt->pdispVal = pPanel->GetInterface(&IID_IDispatch); // 0x18026ce40,
//     // return S_OK;                                   // IID {00020400-...-46} at 0x1802d9b48
// Note that FIRSTCHILD does not test ar.GetSize(): retail answers child 1
// even for a panel with no visible element, and LASTCHILD answers 0 then.
// The validation, the VT_EMPTY pre-write, the navDir dispatch and the index
// stepping are reproduced exactly against the modeled visible-child count,
// which is 0 for every OpenMFC panel (element rects are not modeled -- the
// same count get_accChildCount below reports).
// Deviation: the lVal == 0 sibling-panel branch returns S_FALSE with
// VT_EMPTY even when a neighbouring panel exists.  Retail hands back that
// panel's IDispatch, which needs a CCmdTarget-derived panel; the clean-room
// CMFCRibbonPanel derives from CObject and has no IDispatch to return.
// Signature: `this` in RCX, navDir in EDX, varStart by pointer in R8,
// pvarEndUpAt in R9.
// TODO(clean-room): partially transcribed -- element rects (the visible
// set) and the panel's IDispatch are not modeled.
// Symbol: ?accNavigate@CMFCRibbonPanel@@MEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonPanel__MEAAJJUtagVARIANT__PEAU2__Z(
    CMFCRibbonPanel* pThis, long navDir, const RibbonAccVariant* pvarStart,
    RibbonAccVariant* pvarEndUpAt)
{
    if (pvarEndUpAt == nullptr) return kHrInvalidArg;
    pvarEndUpAt->vt = kVarTypeEmpty;
    if (pvarStart == nullptr || pvarStart->vt != kVarTypeI4) return kHrInvalidArg;

    RibbonElementArray visible;
    CollectVisible(pThis, visible);
    const long nVisible = static_cast<long>(visible.GetCount());
    const long lStart = pvarStart->lVal;

    switch (navDir) {
    case kNavDirFirstChild:
        if (lStart != 0) return kHrFalse;
        pvarEndUpAt->vt = kVarTypeI4;
        pvarEndUpAt->lVal = 1;
        return kHrOk;
    case kNavDirLastChild:
        if (lStart != 0) return kHrFalse;
        pvarEndUpAt->vt = kVarTypeI4;
        pvarEndUpAt->lVal = nVisible;
        return kHrOk;
    case kNavDirRight:
    case kNavDirNext:
        if (lStart != 0) {
            pvarEndUpAt->vt = kVarTypeI4;
            pvarEndUpAt->lVal = lStart + 1;
            if (pvarEndUpAt->lVal <= nVisible) return kHrOk;
            pvarEndUpAt->vt = kVarTypeEmpty;
            return kHrFalse;
        }
        return kHrFalse;    // sibling panel: no IDispatch to hand back (see above)
    case kNavDirLeft:
    case kNavDirPrevious:
        if (lStart != 0) {
            pvarEndUpAt->vt = kVarTypeI4;
            pvarEndUpAt->lVal = lStart - 1;
            if (pvarEndUpAt->lVal > 0) return kHrOk;
            pvarEndUpAt->vt = kVarTypeEmpty;
            return kHrFalse;
        }
        return kHrFalse;    // sibling panel: no IDispatch to hand back (see above)
    default:
        return kHrFalse;
    }
}

// Symbol: ?get_accChildCount@CMFCRibbonPanel@@MEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CMFCRibbonPanel__MEAAJPEAJ_Z(
    CMFCRibbonPanel* pThis, long* pcountChildren)
{
    if (!pcountChildren) return kHrInvalidArg;
    RibbonElementArray visible;
    CollectVisible(pThis, visible);
    *pcountChildren = static_cast<long>(visible.GetCount());
    return kHrOk;
}

// CMFCRibbonPanel::get_accParent(IDispatch**) -- retail (RVA 0x11e1a0),
// transcribed:
//     if (ppdispParent == NULL) return E_INVALIDARG;
//     CCmdTarget* pParent = <pointer at +0x158>;        // parent category
//     pParent->ExternalAddRef();                        // 0x18026bb40
//     *ppdispParent = pParent->GetInterface(&IID_IDispatch); // 0x18026bc00
//     return *ppdispParent != NULL ? S_OK : E_INVALIDARG;
// (the trailing `neg/sbb/not/and 0x80070057` sequence is exactly that
// conditional).  Note that retail does NOT test the +0x158 pointer: with no
// parent category it calls ExternalAddRef on NULL and faults.  There is
// therefore no "retail no-parent path" to copy; E_INVALIDARG is retail's
// answer for the neighbouring case -- a parent that exposes no IDispatch --
// and it is the honest one here, since the +0x158 parent pointer is not
// declared by the clean-room CMFCRibbonPanel and no parent IDispatch can be
// produced.  *ppdispParent is cleared first so the caller never reads an
// uninitialised interface pointer.
// TODO(clean-room): partially transcribed -- the +0x158 parent link is not
// modeled, so the parent IDispatch is never available.
// Symbol: ?get_accParent@CMFCRibbonPanel@@MEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCRibbonPanel__MEAAJPEAPEAUIDispatch___Z(
    CMFCRibbonPanel* /*pThis*/, void** ppdispParent)
{
    if (ppdispParent == nullptr) return kHrInvalidArg;
    *ppdispParent = nullptr;
    return kHrInvalidArg;
}

// CMFCRibbonPanel::GetElements(CArray<CMFCRibbonBaseElement*,
// CMFCRibbonBaseElement*>&) -- retail (mfc140 RVA 0x11c450), transcribed:
//     for (i = 0; i < m_arElements.GetSize(); i++)
//         m_arElements[i]->GetElements(arElements);        // vtable +0x3e8
//     if (m_btnLaunch.m_nID at panel +0x288 is nonzero)
//         arElements.Add(&m_btnLaunch at +0x170);
//     if (!<vtable +0x178 predicate>())
//         arElements.Add(&<default button at +0x3f0>);
// The array is NOT cleared on entry.  The base element's GetElements (the
// vtable +0x3e8 slot, mfc140u RVA 0xe1f0) is exactly `arElements.Add(this)`, which is
// what the loop below reproduces for the modeled element list.
// The vtable +0x178 predicate is class-specific: the regular panel's target
// (mfc140u RVA 0x71e0) returns FALSE, while CMFCRibbonMainPanel's target
// (mfc140u RVA 0x3a60) returns TRUE. Thus a regular panel appends the default
// button, while MainPanel suppresses it.  Neither embedded object --
// the launch button at +0x170 nor the default panel button at +0x3f0 -- is
// declared by the clean-room CMFCRibbonPanel, so neither can be appended;
// that is the deviation, not the predicate.
// TODO(clean-room): partially transcribed -- the embedded launch button and
// default panel button are not modeled.
// Symbol: ?GetElements@CMFCRibbonPanel@@QEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonPanel* pThis,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements)
{
    if (!pThis) return;

    std::lock_guard<std::mutex> lock(RibbonMutex());
    auto it = RibbonPanelStates().find(pThis);
    if (it == RibbonPanelStates().end()) return;

    for (CMFCRibbonBaseElement* pElem : it->second.elements) {
        if (pElem) {
            arElements.Add(pElem);
        }
    }
}

// Symbol: ?GetElementsByID@CMFCRibbonPanel@@QEAAXIAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonPanel__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonPanel* pThis, unsigned int uiCmd,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements)
{
    for (auto* item : PanelElements(pThis)) rs::CallGetElementsByID(item, uiCmd, arElements);
}

// Symbol: ?GetFirstTabStop@CMFCRibbonPanel@@IEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFirstTabStop_CMFCRibbonPanel__IEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel* pThis)
{
    for (auto* item : PanelElements(pThis))
        if (auto* stop = rs::CallTabStop(item, true)) return stop;
    return nullptr;
}

// Symbol: ?GetFocused@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel* pThis)
{
    if (!pThis) return nullptr;
    if (auto* button = DefaultButton(pThis))
        if (auto* match = rs::CallGetFocused(button)) return match;
    for (auto* item : PanelElements(pThis))
        if (auto* match = rs::CallGetFocused(item)) return match;
    return nullptr;
}

// Symbol: ?GetGalleryRect@CMFCRibbonPanel@@QEAA?AVCRect@@XZ
extern "C" CRect* MS_ABI impl__GetGalleryRect_CMFCRibbonPanel__QEAA_AVCRect__XZ(
    CMFCRibbonPanel* pThis, CRect* pRet)
{
    if (pRet) *pRet = CRect(PanelRect(pThis));
    return pRet;
}

// Symbol: ?GetHeight@CMFCRibbonPanel@@MEBAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__GetHeight_CMFCRibbonPanel__MEBAHPEAVCDC___Z(
    const CMFCRibbonPanel* pThis, CDC* pDC)
{
    if (!pThis) return 0;
    int rowHeight = 22;
    for (auto* item : PanelElements(pThis))
        rowHeight = std::max(rowHeight, rs::MeasureElement(item, pDC).cy);
    return 3 * rowHeight + CaptionSize(pThis, pDC).cy + 4;
}

// CMFCRibbonPanel::GetHighlighted() const -- retail (mfc140u RVA 0x11ba00) is
// `return m_pHighlighted;` (+0x3e8), kept in the PanelExtras() side table and
// maintained by Highlight / SetFocused below.
// Symbol: ?GetHighlighted@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetHighlighted_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel* pThis)
{
    if (!pThis) return nullptr;
    return PanelHighlighted(pThis);
}

// CMFCRibbonPanel::GetIndex(CMFCRibbonBaseElement*) const -- retail (RVA
// 0x11b760), transcribed in full:
//     for (i = 0; i < m_arElements.GetSize(); i++)
//         if (m_arElements[i] == pElem) return i;
//     return -1;
// The element list is the ribbon_state side-table vector, so this is exact
// apart from the separator representation (retail stores CMFCRibbonSeparator
// objects where OpenMFC stores null entries; both occupy one index).
// Symbol: ?GetIndex@CMFCRibbonPanel@@UEBAHPEAVCMFCRibbonBaseElement@@@Z
extern "C" int MS_ABI impl__GetIndex_CMFCRibbonPanel__UEBAHPEAVCMFCRibbonBaseElement___Z(
    const CMFCRibbonPanel* pThis, CMFCRibbonBaseElement* pElem)
{
    if (!pThis) return -1;

    std::lock_guard<std::mutex> lock(RibbonMutex());
    auto it = RibbonPanelStates().find(pThis);
    if (it == RibbonPanelStates().end()) return -1;

    const auto& elements = it->second.elements;
    for (size_t i = 0; i < elements.size(); ++i) {
        if (elements[i] == pElem) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// CMFCRibbonPanel::GetItemIDsList(CList<UINT, UINT>&) const -- retail (RVA
// 0x11c530), transcribed:
//     for (i = 0; i < m_arElements.GetSize(); i++)
//         m_arElements[i]->GetItemIDsList(lstIDs);        // vtable +0x478
//     <default button at +0x3f0>->GetItemIDsList(lstIDs); // tail call
// The list is NOT cleared on entry.  The loop forwards to the exported base
// implementation (append the command ID unless it is 0 or 0xffffffff, and
// only when not already present).  The embedded default panel button (+0x3f0)
// is not declared by the clean-room CMFCRibbonPanel.
// TODO(clean-room): partially transcribed -- the embedded default panel
// button is not modeled.
// Symbol: ?GetItemIDsList@CMFCRibbonPanel@@QEBAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__GetItemIDsList_CMFCRibbonPanel__QEBAXAEAV__CList_II___Z(
    const CMFCRibbonPanel* pThis, CList<unsigned int, unsigned int>& lstIDs)
{
    if (!pThis) return;

    std::lock_guard<std::mutex> lock(RibbonMutex());
    auto it = RibbonPanelStates().find(pThis);
    if (it == RibbonPanelStates().end()) return;

    for (CMFCRibbonBaseElement* pElem : it->second.elements) {
        if (pElem) {
            impl__GetItemIDsList_CMFCRibbonBaseElement__MEBAXAEAV__CList_II___Z(pElem, lstIDs);
        }
    }
}

// Symbol: ?GetLastTabStop@CMFCRibbonPanel@@IEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetLastTabStop_CMFCRibbonPanel__IEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel* pThis)
{
    const auto items = PanelElements(pThis);
    for (auto it = items.rbegin(); it != items.rend(); ++it)
        if (auto* stop = rs::CallTabStop(*it, false)) return stop;
    return nullptr;
}

// Symbol: ?GetMinWidth@CMFCRibbonPanel@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__GetMinWidth_CMFCRibbonPanel__IEAAHPEAVCDC___Z(
    CMFCRibbonPanel* pThis, CDC* pDC)
{
    if (!pThis) return 0;
    return std::max(32, rs::MeasureElement(DefaultButton(pThis, true), pDC).cx);
}

// Symbol: ?GetPaltteMinSize@CMFCRibbonPanel@@IEBA?AVCSize@@XZ
extern "C" CSize* MS_ABI impl__GetPaltteMinSize_CMFCRibbonPanel__IEBA_AVCSize__XZ(
    const CMFCRibbonPanel* pThis, CSize* pRet)
{
    if (!pRet) return nullptr;
    *pRet = CSize(-1, -1);
    if (!pThis || !PanelExtras()[pThis].palette) return pRet;
    for (auto* item : PanelElements(pThis)) {
        const auto size = rs::MeasureElement(item, nullptr);
        pRet->cx = std::max(pRet->cx, size.cx);
        pRet->cy = std::max(pRet->cy, size.cy);
    }
    return pRet;
}

// CMFCRibbonPanel::GetParentButton() const -- retail (RVA 0x11d660) returns
// NULL when the parent window pointer at +0x160 is NULL; otherwise it reads
// that window's m_hWnd (+0x40), passes it through an imported USER32 call,
// hands the result to the helper at 0x180289180 and returns the pointer that
// object holds at +0x19b8.  Neither the +0x160 parent window nor that owner
// object is modeled.
// (mfc140u RVA 0x11c8f0, re-read there: the USER32 import is ::GetParent on
// the +0x160 window's m_hWnd, the helper -- 0x18028ad70 in mfc140u -- is
// CWnd::FromHandle, and the result is the pointer at +0x19b8 of whatever CWnd
// that returns; which class that window is was not verified here.  The RVA
// above is the ANSI twin's.)  The +0x160 pointer is the hosting
// CMFCRibbonPanelMenuBar, a class OpenMFC does not declare, so retail's
// no-menu-bar early-out (NULL) is the only reachable path.
// TODO(clean-room): transcribed partially -- the +0x160 parent menu-bar link
// is not modeled.
// STUB: needs m_pParentMenuBar (+0x160), which no OpenMFC CMFCRibbonPanelMenuBar ever attaches to a panel.
// Symbol: ?GetParentButton@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetParentButton_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel* /*pThis*/)
{
    return nullptr;
}

// CMFCRibbonPanel::GetParentWnd() const -- retail (RVA 0x11c310; mfc140u RVA
// 0x11b590), in full:
//     if (m_pParentMenuBar != NULL) return m_pParentMenuBar;   // +0x160
//     if (m_pParent == NULL) return NULL;                      // +0x158
//     return m_pParent->m_pParentRibbonBar;                    // category +0x760
// The +0x160 menu bar is a CMFCRibbonPanelMenuBar, which OpenMFC does not
// declare and never attaches to a panel, so that branch has no modeled
// counterpart and is skipped.  The category and bar links are recovered from
// the ribbon_state side tables (see PanelParentCategory / CategoryParentBar
// above), which is where OpenMFC keeps the relationships retail stores in the
// +0x158 / +0x760 pointers.  CMFCRibbonBar derives from CWnd through CPane /
// CBasePane by single non-virtual inheritance, so the bar pointer converts to
// CWnd* without adjustment.
// Deviation: only in the storage of the two links (side table instead of
// members); the result for a panel that sits in a category of a bar is the
// bar, and NULL otherwise, exactly as retail.
// Symbol: ?GetParentWnd@CMFCRibbonPanel@@MEBAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ(
    const CMFCRibbonPanel* pThis)
{
    if (!pThis) return nullptr;

    std::lock_guard<std::mutex> lock(RibbonMutex());
    const CMFCRibbonCategory* pCategory = PanelParentCategory(pThis);
    if (pCategory == nullptr) return nullptr;
    const CMFCRibbonBar* pBar = CategoryParentBar(pCategory);
    return const_cast<CMFCRibbonBar*>(pBar);
}

// Symbol: ?GetPressed@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetPressed_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel* pThis)
{
    if (!pThis) return nullptr;
    if (auto* button = DefaultButton(pThis))
        if (auto* match = rs::CallGetPressed(button)) return match;
    for (auto* item : PanelElements(pThis))
        if (auto* match = rs::CallGetPressed(item)) return match;
    return nullptr;
}

// Symbol: ?GetVisibleElements@CMFCRibbonPanel@@QEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetVisibleElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonPanel* pThis,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements)
{
    CollectVisible(pThis, arElements);
}

// CMFCRibbonPanel::HasElement(const CMFCRibbonBaseElement*) const -- retail
// (RVA 0x11c3c0), transcribed:
//     for (i = 0; i < m_arElements.GetSize(); i++)
//         if (m_arElements[i]->Find(pElement) != NULL) return TRUE;   // vtable +0x348
//     return FALSE;
// The base element's Find (RVA 0x102a0) is `return this == pElement ? this
// : NULL`, so for plain elements this is a membership test over the element
// list, which is what the loop below does.  Container elements (e.g.
// CMFCRibbonButton with sub-items) override Find to search their children;
// OpenMFC models no such children, so a nested element is not found.
// TODO(clean-room): partially transcribed -- element sub-item lists are not
// modeled, so only direct members of the panel are found.
// Symbol: ?HasElement@CMFCRibbonPanel@@QEBAHPEBVCMFCRibbonBaseElement@@@Z
extern "C" int MS_ABI impl__HasElement_CMFCRibbonPanel__QEBAHPEBVCMFCRibbonBaseElement___Z(
    const CMFCRibbonPanel* pThis, const CMFCRibbonBaseElement* pElement)
{
    if (!pThis) return 0;

    std::lock_guard<std::mutex> lock(RibbonMutex());
    auto it = RibbonPanelStates().find(pThis);
    if (it == RibbonPanelStates().end()) return 0;

    for (CMFCRibbonBaseElement* pElem : it->second.elements) {
        if (pElem && pElem == pElement) {
            return 1;
        }
    }
    return 0;
}

// CMFCRibbonPanel::Highlight(BOOL bHighlight, CPoint point) -- retail (mfc140u
// RVA 0x11a570), transcribed:
//     BOOL bWasHighlighted = m_bIsHighlighted;
//     if (!bHighlight) m_bMouseIsDown = FALSE;
//     BOOL bMouseIsDown = m_bMouseIsDown;
//     m_bIsHighlighted = bHighlight;
//     CMFCRibbonBaseElement* pHot = NULL;
//     if (bHighlight && (pHot = HitTest(point)) != NULL                 // own vftable +0x180
//         && (!bMouseIsDown || pHot->IsPressed()))                      // element +0x1c0 (+0x144)
//         pHot->OnMouseMove(point);                                     // element +0x440
//     BOOL bChanged = FALSE, bFocused = FALSE;
//     if (pHot != m_pHighlighted) {
//         if (m_pParent && m_pParent->m_pParentRibbonBar && pHot)
//             m_pParent->m_pParentRibbonBar->PopTooltip();             // 0xde8b0
//         if (m_pParentMenuBar) m_pParentMenuBar->PopTooltip();        // 0x120190
//         if (m_pHighlighted) {
//             m_pHighlighted->m_bIsHighlighted = FALSE; m_pHighlighted->OnHighlight(FALSE);
//             if (m_bMenuMode && m_pHighlighted->m_bIsFocused) {
//                 m_pHighlighted->m_bIsFocused = FALSE; bFocused = TRUE;
//                 m_pHighlighted->OnSetFocus(FALSE);
//             }
//             RedrawElement(m_pHighlighted);                           // own vftable +0x220
//             m_pHighlighted = NULL;
//         }
//         bChanged = TRUE;
//     }
//     if (pHot && (m_bMenuMode || !bMouseIsDown || pHot->IsPressed())) {
//         m_pHighlighted = pHot;
//         if (!pHot->m_bIsHighlighted) {
//             pHot->OnHighlight(TRUE); pHot->m_bIsHighlighted = TRUE;
//             if (bFocused) { pHot->m_bIsFocused = TRUE; pHot->OnSetFocus(TRUE); }
//             RedrawElement(pHot);
//         }
//     }
//     if (bWasHighlighted != bHighlight && m_pParent && GetParentWnd())
//         ::RedrawWindow(GetParentWnd()->m_hWnd, &m_rect, NULL, RDW_INVALIDATE|RDW_ERASE|RDW_FRAME);
//     if (m_bFloatyMode && bWasHighlighted != bHighlight) m_pParentMenuBar->SetActive(m_bIsHighlighted);
//     if (bChanged && m_pParentMenuBar) m_pParentMenuBar->OnChangeHighlighted(m_pHighlighted);
// Modeled as described at the top of this file: m_bMenuMode, m_bFloatyMode
// and m_pParentMenuBar are 0, so their branches are not taken; the element
// flags read as clear and retail's writes to them are skipped; OnMouseMove,
// OnHighlight and OnSetFocus are base inline no-ops.  m_pParent is the
// side-table category link, and HitTest / RedrawElement / GetParentWnd are
// this file's thunks.  CPoint arrives packed in R8.
// Symbol: ?Highlight@CMFCRibbonPanel@@MEAAXHVCPoint@@@Z
extern "C" void MS_ABI impl__Highlight_CMFCRibbonPanel__MEAAXHVCPoint___Z(
    CMFCRibbonPanel* pThis, int bHighlight, long long point)
{
    if (!pThis) return;

    BOOL bWasHighlighted;
    BOOL bMouseIsDown;
    CMFCRibbonBaseElement* pOld;
    {
        std::lock_guard<std::mutex> lock(PanelExtrasMutex());
        PanelExtraState& st = PanelExtras()[pThis];
        bWasHighlighted = st.bIsHighlighted;
        if (!bHighlight) st.bMouseIsDown = FALSE;
        bMouseIsDown = st.bMouseIsDown;
        st.bIsHighlighted = bHighlight;
        pOld = st.pHighlighted;
    }

    CMFCRibbonBaseElement* pHot = nullptr;
    if (bHighlight) {
        pHot = impl__HitTest_CMFCRibbonPanel__UEAAPEAVCMFCRibbonBaseElement__VCPoint__H_Z(pThis, point, FALSE);
        // pHot->OnMouseMove(point): base inline no-op.
    }

    const CMFCRibbonCategory* pCategory;
    const CMFCRibbonBar* pBar;
    {
        std::lock_guard<std::mutex> lock(RibbonMutex());
        pCategory = PanelParentCategory(pThis);
        pBar = CategoryParentBar(pCategory);
    }

    if (pHot != pOld) {
        if (pBar != nullptr && pHot != nullptr)
            impl__PopTooltip_CMFCRibbonBar__QEAAXXZ(const_cast<CMFCRibbonBar*>(pBar));
        if (pOld != nullptr) {
            rs::State(pOld).bIsHighlighted = FALSE;
            impl__RedrawElement_CMFCRibbonPanel__MEAAXPEAVCMFCRibbonBaseElement___Z(pThis, pOld);
            SetPanelHighlighted(pThis, nullptr);
        }
    }
    if (pHot != nullptr && (!bMouseIsDown || rs::State(pHot).bIsPressed)) {
        SetPanelHighlighted(pThis, pHot);
        rs::State(pHot).bIsHighlighted = TRUE;
        impl__RedrawElement_CMFCRibbonPanel__MEAAXPEAVCMFCRibbonBaseElement___Z(pThis, pHot);
    }

    if (bWasHighlighted != bHighlight && pCategory != nullptr) {
        if (CWnd* pWnd = impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ(pThis)) {
            RECT rect = PanelRect(pThis);
            ::RedrawWindow(pWnd->m_hWnd, &rect, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME);
        }
    }
}

extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    CMFCRibbonButtonsGroup*, long long);

// Symbol: ?HitTest@CMFCRibbonPanel@@UEAAPEAVCMFCRibbonBaseElement@@VCPoint@@H@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonPanel__UEAAPEAVCMFCRibbonBaseElement__VCPoint__H_Z(
    CMFCRibbonPanel* pThis, long long point, int bCheckPanelCaption)
{
    if (!pThis) return nullptr;
    const POINT pt = UnpackPoint(point);
    auto& state = PanelExtras()[pThis];
    const auto button = rs::Rect(state.defaultButton.get());
    if (::PtInRect(&button, pt)) return state.defaultButton.get();
    for (auto* item : PanelElements(pThis)) {
        const auto bounds = ElementRect(item);
        if (!::PtInRect(&bounds, pt)) continue;
        if (!rs::IsOwnObject(item))
            return rs::VSlot<CMFCRibbonBaseElement* (*)(void*, long long)>(item, 0x268)(item, point);
        if (rs::KindOf(item) == rs::OwnKind::Group)
            return impl__HitTest_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
                static_cast<CMFCRibbonButtonsGroup*>(item), point);
        return item;
    }
    return bCheckPanelCaption && ::PtInRect(&state.caption, pt) ? DefaultButton(pThis, true) : nullptr;
}

// CMFCRibbonPanel::HitTestEx(CPoint) const -- retail (mfc140u RVA 0x11a960):
//     for (i = 0; i < m_arElements.GetSize(); i++)
//         if (!m_arElements[i]->m_rect.IsRectEmpty() && m_arElements[i]->m_rect.PtInRect(pt))
//             return i;
//     return -1;
// The index is the position in the side-table element list (separators are
// stored there as null entries and keep their index, as retail's separator
// objects do; a separator has no element rect to hit).
// Symbol: ?HitTestEx@CMFCRibbonPanel@@UEBAHVCPoint@@@Z
extern "C" int MS_ABI impl__HitTestEx_CMFCRibbonPanel__UEBAHVCPoint___Z(
    const CMFCRibbonPanel* pThis, long long point)
{
    if (!pThis) return -1;
    const POINT pt = UnpackPoint(point);
    std::vector<CMFCRibbonBaseElement*> elements;
    {
        std::lock_guard<std::mutex> lock(RibbonMutex());
        auto it = RibbonPanelStates().find(pThis);
        if (it == RibbonPanelStates().end()) return -1;
        elements = it->second.elements;
    }
    for (size_t i = 0; i < elements.size(); ++i) {
        if (elements[i] == nullptr) continue;
        RECT rc = ElementRect(elements[i]);
        if (!::IsRectEmpty(&rc) && ::PtInRect(&rc, pt)) return static_cast<int>(i);
    }
    return -1;
}

// CMFCRibbonPanel::Insert(CMFCRibbonBaseElement*, int) -- retail (RVA
// 0x1173d0), transcribed:
//     if (nIndex == -1) nIndex = m_arElements.GetSize();
//     if (nIndex < 0 || nIndex > m_arElements.GetSize()) return FALSE;
//     pElem->SetParentCategory(<pointer at +0x158>);        // vtable +0x2d8
//     if (!pElem-><vtable +0x338>() && <flag at +0xb0>)     // cached panel flag
//         for (i ...) if (!m_arElements[i]-><vtable +0x338>()) { <+0xb0> = 0; break; }
//     if (nIndex == m_arElements.GetSize()) m_arElements.Add(pElem);
//     else                                  m_arElements.InsertAt(nIndex, pElem);
//     return TRUE;
// The bounds contract (including nIndex == -1 meaning "append") and the
// insertion are transcribed exactly.  The parent-category link (+0x158) and
// the cached +0xb0 flag are not declared by the clean-room CMFCRibbonPanel,
// so neither is updated.
// Ownership: the element joins the panel's owned set, exactly as
// CMFCRibbonPanel::Add above -- retail's panel destructor likewise deletes
// every element held in m_arElements.
// TODO(clean-room): partially transcribed -- the parent-category link and the
// cached +0xb0 flag are not modeled.
// Symbol: ?Insert@CMFCRibbonPanel@@UEAAHPEAVCMFCRibbonBaseElement@@H@Z
extern "C" int MS_ABI impl__Insert_CMFCRibbonPanel__UEAAHPEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonPanel* pThis, CMFCRibbonBaseElement* pElem, int nIndex)
{
    if (!pThis) return 0;

    std::lock_guard<std::mutex> lock(RibbonMutex());
    auto& state = RibbonPanelStates()[pThis];
    const int nCount = static_cast<int>(state.elements.size());

    if (nIndex == -1) nIndex = nCount;
    if (nIndex < 0 || nIndex > nCount) return 0;

    state.elements.insert(state.elements.begin() + nIndex, pElem);
    if (pElem) state.ownedElements.insert(pElem);
    return 1;
}

// CMFCRibbonPanel::InsertSeparator(int) -- retail (RVA 0x1174f0),
// transcribed:
//     if (nIndex < 0 || nIndex > m_arElements.GetSize()) return FALSE;
//     pSep = new CMFCRibbonSeparator(FALSE);           // 0x188 bytes, ctor 0x18000f710
//     pSep-><+0xe0> = <pointer at +0x158>;             // parent category link
//     if (nIndex == m_arElements.GetSize()) m_arElements.Add(pSep);
//     else                                  m_arElements.InsertAt(nIndex, pSep);
//     return TRUE;
// Note that, unlike Insert above, nIndex == -1 is NOT special-cased here: it
// fails the `nIndex < 0` guard and returns FALSE.  That is transcribed as-is.
// Deviation: OpenMFC declares no CMFCRibbonSeparator, and the ribbon_state
// side table represents a separator as a null entry (see
// CMFCRibbonPanel::AddSeparator above), so a null entry is inserted instead
// of a separator object and the parent-category link is not set.
// TODO(clean-room): partially transcribed -- CMFCRibbonSeparator and the
// parent-category link are not modeled.
// Symbol: ?InsertSeparator@CMFCRibbonPanel@@UEAAHH@Z
extern "C" int MS_ABI impl__InsertSeparator_CMFCRibbonPanel__UEAAHH_Z(
    CMFCRibbonPanel* pThis, int nIndex)
{
    if (!pThis) return 0;

    std::lock_guard<std::mutex> lock(RibbonMutex());
    auto& state = RibbonPanelStates()[pThis];
    const int nCount = static_cast<int>(state.elements.size());

    if (nIndex < 0 || nIndex > nCount) return 0;

    state.elements.insert(state.elements.begin() + nIndex, nullptr);
    return 1;
}

// Symbol: ?IsCollapsed@CMFCRibbonPanel@@QEBAHXZ
extern "C" int MS_ABI impl__IsCollapsed_CMFCRibbonPanel__QEBAHXZ(
    const CMFCRibbonPanel* pThis)
{
    return pThis && !rs::RectIsEmpty(rs::Rect(DefaultButton(pThis)));
}

// CMFCRibbonPanel::IsWindows7Look() const -- retail (RVA 0x11dc20; mfc140u
// RVA 0x11ceb0), in full:
//     if (m_pParent == NULL) return FALSE;                       // +0x158
//     if (m_pParent->m_pParentRibbonBar == NULL) return FALSE;   // category +0x760
//     return m_pParent->m_pParentRibbonBar->m_bWindows7Look;     // bar +0x20c8
// The bar member is declared by the clean-room CMFCRibbonBar (afxmfc.h,
// byte 8392 == 0x20c8, zeroed by its constructor; the only writer,
// CMFCRibbonBar::SetWindows7Look in featurepack/ribbon/CMFCRibbonBar.cpp,
// is still a generated stub, so the flag currently reads 0 for every bar).
// The two parent links are recovered from the ribbon_state side tables
// exactly as in GetParentWnd above; that is the only deviation from retail.
// Symbol: ?IsWindows7Look@CMFCRibbonPanel@@QEBAHXZ
extern "C" int MS_ABI impl__IsWindows7Look_CMFCRibbonPanel__QEBAHXZ(
    const CMFCRibbonPanel* pThis)
{
    if (!pThis) return 0;

    std::lock_guard<std::mutex> lock(RibbonMutex());
    const CMFCRibbonCategory* pCategory = PanelParentCategory(pThis);
    if (pCategory == nullptr) return 0;
    const CMFCRibbonBar* pBar = CategoryParentBar(pCategory);
    if (pBar == nullptr) return 0;
    return pBar->m_bWindows7Look;
}

// Symbol: ?JustifyElementsInColumn@CMFCRibbonPanel@@IEAAXHH@Z
extern "C" void MS_ABI impl__JustifyElementsInColumn_CMFCRibbonPanel__IEAAXHH_Z(
    CMFCRibbonPanel* pThis, int nFirst, int nLast)
{
    if (!pThis || nFirst < 0 || nFirst > nLast || nLast >= pThis->GetCount()) return;
    LONG widest = 0;
    for (int i = nFirst; i <= nLast; ++i) {
        const RECT rect = ElementRect(pThis->GetElement(i));
        widest = std::max(widest, rect.right - rect.left);
    }
    for (int i = nFirst; i <= nLast; ++i) {
        auto* item = pThis->GetElement(i);
        if (!item) continue;
        auto rect = ElementRect(item);
        rect.right = rect.left + widest;
        rs::PlaceElement(item, nullptr, rect);
    }
}

// CMFCRibbonPanel::MakeGalleryItemVisible(CMFCRibbonBaseElement* pItem) --
// retail (mfc140u RVA 0x11d160), transcribed:
//     if (!pItem->IsKindOf(RUNTIME_CLASS(CMFCRibbonGalleryIcon))) return;   // 0x3092c8
//     int nTop = pItem->m_rect.top, nBottom = pItem->m_rect.bottom;          // +0xcc / +0xd4
//     CRect rectGallery = GetGalleryRect();                                  // 0x11d270
//     int nDelta;
//     if (nTop < rectGallery.top)            nDelta = rectGallery.top - nTop;
//     else if (nBottom > rectGallery.bottom) nDelta = rectGallery.bottom - nBottom;
//     else return;
//     if (nDelta == 0) return;
//     ScrollPalette(nDelta, TRUE);                                           // 0x11c830
//     if (GetParentWnd() != NULL)
//         ::RedrawWindow(GetParentWnd()->m_hWnd, rectGallery, NULL, RDW_INVALIDATE|RDW_ERASE|RDW_FRAME);
//     if (m_pScrollBar != NULL && m_pScrollBar->m_hWnd != NULL)              // +0x150
//         ::SetScrollPos(m_pScrollBar->m_hWnd, SB_CTL, m_nScrollOffset, TRUE);
// The item rect comes from ElementRect() and m_pScrollBar is 0 (see the top
// of this file); the class test walks the runtime-class chain by name.
// Symbol: ?MakeGalleryItemVisible@CMFCRibbonPanel@@QEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__MakeGalleryItemVisible_CMFCRibbonPanel__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonPanel* pThis, CMFCRibbonBaseElement* pItem)
{
    if (!pThis || !pItem) return;
    if (!PanelRuntimeClassIs(pItem, "CMFCRibbonGalleryIcon")) return;
    const RECT rcItem = ElementRect(pItem);
    CRect rectGallery;
    impl__GetGalleryRect_CMFCRibbonPanel__QEAA_AVCRect__XZ(pThis, &rectGallery);
    int nDelta;
    if (rcItem.top < rectGallery.top) nDelta = rectGallery.top - rcItem.top;
    else if (rcItem.bottom > rectGallery.bottom) nDelta = rectGallery.bottom - rcItem.bottom;
    else return;
    if (nDelta == 0) return;
    impl__ScrollPalette_CMFCRibbonPanel__IEAAXHH_Z(pThis, nDelta, TRUE);
    if (CWnd* pWnd = impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ(pThis)) {
        RECT rc = {rectGallery.left, rectGallery.top, rectGallery.right, rectGallery.bottom};
        ::RedrawWindow(pWnd->m_hWnd, &rc, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME);
    }
    // m_pScrollBar is 0: no SetScrollPos.
}

// CMFCRibbonPanel::MouseButtonDown(CPoint point) -- retail (mfc140u RVA
// 0x11aa30), transcribed:
//     m_bMouseIsDown = TRUE;
//     if (m_pHighlighted == NULL) return NULL;
//     if (!m_pHighlighted->HasMenu()                                     // element +0x280
//         || !m_pHighlighted->IsKindOf(RUNTIME_CLASS(CMFCRibbonButton))  // 0x300a80
//         || ((CMFCRibbonButton*)m_pHighlighted)->m_rectMenu.IsRectEmpty() // +0x1a8
//         || !m_rectMenu.PtInRect(point)) {
//         m_pHighlighted->m_bIsPressed = TRUE;                           // +0x144
//         RedrawElement(m_pHighlighted);                                 // own +0x220
//     }
//     HWND hWndParentMenu = m_pParentMenuBar ? m_pParentMenuBar->m_hWnd : NULL;
//     m_pHighlighted->OnLButtonDown(point);                              // element +0x430
//     if (hWndParentMenu != NULL && !::IsWindow(hWndParentMenu)) return NULL;
//     return m_pHighlighted;
// The base HasMenu slot target is mfc140u 0x71e0 (`return FALSE`), so the
// pressed branch is the one taken; the m_bIsPressed write is skipped (element
// members are unmodeled, see the top of this file).  m_pParentMenuBar is 0.
// OnLButtonDown is the exported base thunk.  Retail re-reads m_pHighlighted
// after OnLButtonDown; it is re-read from the side table here as well.
// Symbol: ?MouseButtonDown@CMFCRibbonPanel@@MEAAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__MouseButtonDown_CMFCRibbonPanel__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    CMFCRibbonPanel* pThis, long long point)
{
    if (!pThis) return nullptr;
    CMFCRibbonBaseElement* pHot;
    {
        std::lock_guard<std::mutex> lock(PanelExtrasMutex());
        PanelExtraState& st = PanelExtras()[pThis];
        st.bMouseIsDown = TRUE;
        pHot = st.pHighlighted;
    }
    if (!pHot || rs::State(pHot).bIsDisabled) return nullptr;
    rs::State(pHot).bIsPressed = TRUE;
    impl__RedrawElement_CMFCRibbonPanel__MEAAXPEAVCMFCRibbonBaseElement___Z(pThis, pHot);
    impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(PanelHighlighted(pThis), point);
    return PanelHighlighted(pThis);
}

// CMFCRibbonPanel::MouseButtonUp(CPoint point) -- retail (mfc140u RVA
// 0x11ab60), transcribed:
//     m_bMouseIsDown = FALSE;
//     if (m_pHighlighted == NULL) return;
//     CWnd* pWnd = GetParentWnd(); HWND hWnd = pWnd ? pWnd->m_hWnd : NULL;  // own +0x158
//     CMFCRibbonBaseElement* pHot = m_pHighlighted;
//     pHot->OnLButtonUp(point);                                          // element +0x438
//     if (!::IsWindow(hWnd)) return;
//     if (pHot->m_bIsPressed) {                                          // +0x144
//         pHot->m_bIsPressed = FALSE;
//         RedrawElement(pHot);
//         if (m_pHighlighted != NULL && m_pHighlighted != pHot) RedrawElement(m_pHighlighted);
//     }
// The base OnLButtonUp slot is the inline no-op at mfc140u 0x27d0, and the
// element's m_bIsPressed reads clear (see the top of this file), so after
// the IsWindow test nothing further runs.
// Symbol: ?MouseButtonUp@CMFCRibbonPanel@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__MouseButtonUp_CMFCRibbonPanel__MEAAXVCPoint___Z(
    CMFCRibbonPanel* pThis, long long point)
{
    (void)point;
    if (!pThis) return;
    CMFCRibbonBaseElement* pHot;
    {
        std::lock_guard<std::mutex> lock(PanelExtrasMutex());
        PanelExtraState& st = PanelExtras()[pThis];
        st.bMouseIsDown = FALSE;
        pHot = st.pHighlighted;
    }
    if (pHot == nullptr) return;
    CWnd* pWnd = impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ(pThis);
    HWND hWnd = pWnd != nullptr ? pWnd->m_hWnd : nullptr;
    rs::State(pHot).bIsPressed = FALSE;
    if (::IsWindow(hWnd)) impl__RedrawElement_CMFCRibbonPanel__MEAAXPEAVCMFCRibbonBaseElement___Z(pThis, pHot);
}

// CMFCRibbonPanel::NotifyControlCommand(BOOL, int, WPARAM, LPARAM) -- retail
// (mfc140u RVA 0x11ade0):
//     for (i = 0; i < m_arElements.GetSize(); i++)
//         if (m_arElements[i]->NotifyControlCommand(bAccelerator, nNotifyCode, wParam, lParam))
//             return TRUE;                                              // element +0x468
//     return FALSE;
// Called through the exported base NotifyControlCommand (slot target 0x71e0).
// Symbol: ?NotifyControlCommand@CMFCRibbonPanel@@MEAAHHH_K_J@Z
extern "C" int MS_ABI impl__NotifyControlCommand_CMFCRibbonPanel__MEAAHHH_K_J_Z(
    CMFCRibbonPanel* pThis, int bAccelerator, int nNotifyCode, WPARAM wParam, LPARAM lParam)
{
    if (!pThis) return FALSE;
    for (CMFCRibbonBaseElement* pElem : PanelElements(pThis)) {
        if (impl__NotifyControlCommand_CMFCRibbonBaseElement__MEAAHHH_K_J_Z(
                pElem, bAccelerator, nNotifyCode, wParam, lParam))
            return TRUE;
    }
    return FALSE;
}

// CMFCRibbonPanel::OnAfterChangeRect(CDC*) -- retail (mfc140u RVA 0x11ae80):
//     for (i = 0; i < m_arElements.GetSize(); i++) {
//         CMFCRibbonBaseElement* p = m_arElements[i];
//         p->OnShow(!p->m_rect.IsRectEmpty());                           // element +0x260
//         p->OnAfterChangeRect(pDC);                                     // element +0x258
//     }
//     m_btnDefault.OnShow(!m_btnDefault.m_rect.IsRectEmpty());
//     m_btnDefault.OnAfterChangeRect(pDC);
//     m_btnLaunch.OnAfterChangeRect(pDC);
// OnShow goes through ElementOnShow, OnAfterChangeRect through the exported
// base thunk (see the top of this file); the two embedded buttons are not
// modeled.
// Symbol: ?OnAfterChangeRect@CMFCRibbonPanel@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonPanel__MEAAXPEAVCDC___Z(
    CMFCRibbonPanel* pThis, CDC* pDC)
{
    if (!pThis) return;
    for (CMFCRibbonBaseElement* pElem : PanelElements(pThis)) {
        RECT rc = ElementRect(pElem);
        ElementOnShow(pElem, !::IsRectEmpty(&rc));
        impl__OnAfterChangeRect_CMFCRibbonBaseElement__UEAAXPEAVCDC___Z(pElem, pDC);
    }
}

// Symbol: ?OnDrawPaletteMenu@CMFCRibbonPanel@@IEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDrawPaletteMenu_CMFCRibbonPanel__IEAAXPEAVCDC___Z(
    CMFCRibbonPanel* pThis, CDC* pDC)
{
    if (!pThis || !pDC || !pDC->GetSafeHdc()) return;
    const RECT bounds = PanelRect(pThis);
    if (rs::RectIsEmpty(bounds)) return;
    const HDC dc = pDC->GetSafeHdc();
    const int saved = ::SaveDC(dc);
    if (!saved) return;
    ::IntersectClipRect(dc, bounds.left, bounds.top, bounds.right, bounds.bottom);
    ::FillRect(dc, &bounds, ::GetSysColorBrush(COLOR_MENU));
    for (auto* item : PanelElements(pThis)) rs::DrawElement(item, pDC);
    ::RestoreDC(dc, saved);
}

extern "C" void MS_ABI impl__SetFocused_CMFCRibbonPanel__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonPanel*, CMFCRibbonBaseElement*);

// Symbol: ?OnKey@CMFCRibbonPanel@@UEAAHI@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonPanel__UEAAHI_Z(
    CMFCRibbonPanel* pThis, unsigned int nChar)
{
    if (!pThis) return FALSE;
    RibbonElementArray visible;
    CollectVisible(pThis, visible);
    std::vector<CMFCRibbonBaseElement*> stops;
    for (INT_PTR i = 0; i < visible.GetCount(); ++i)
        if (auto* stop = rs::CallTabStop(visible[i], true)) stops.push_back(stop);
    if (stops.empty()) return FALSE;
    auto* current = PanelHighlighted(pThis);
    const auto it = std::find(stops.begin(), stops.end(), current);
    const bool backward = nChar == VK_LEFT || nChar == VK_UP ||
        (nChar == VK_TAB && (::GetKeyState(VK_SHIFT) & 0x8000));
    CMFCRibbonBaseElement* target = nullptr;
    switch (nChar) {
    case VK_HOME: target = stops.front(); break;
    case VK_END: target = stops.back(); break;
    case VK_TAB:
    case VK_LEFT: case VK_RIGHT: case VK_UP: case VK_DOWN: {
        if (it == stops.end()) {
            target = backward ? stops.back() : stops.front();
            break;
        }
        if (nChar == VK_TAB) {
            if (backward && it != stops.begin()) target = *(it - 1);
            if (!backward && it + 1 != stops.end()) target = *(it + 1);
            break;
        }
        const bool horizontal = nChar == VK_LEFT || nChar == VK_RIGHT;
        const CRect from(ElementRect(current));
        long long best = LLONG_MAX;
        for (auto* stop : stops) {
            const CRect to(ElementRect(stop));
            const auto dx = to.CenterPoint().x - from.CenterPoint().x;
            const auto dy = to.CenterPoint().y - from.CenterPoint().y;
            const int forward = (horizontal ? dx : dy) * (backward ? -1 : 1);
            if (forward <= 0) continue;
            const auto distance = static_cast<long long>(forward) + 2LL * std::abs(horizontal ? dy : dx);
            if (distance < best) {
                target = stop;
                best = distance;
            }
        }
        break;
    }
    default: return FALSE;
    }
    if (!target) return FALSE;
    impl__SetFocused_CMFCRibbonPanel__QEAAXPEAVCMFCRibbonBaseElement___Z(pThis, target);
    return TRUE;
}

// CMFCRibbonPanel::OnRTLChanged(BOOL bIsRTL) -- retail (mfc140u RVA 0x11cc10):
//     for (i = 0; i < m_arElements.GetSize(); i++)
//         m_arElements[i]->OnRTLChanged(bIsRTL);                         // element +0x3f8
//     m_btnDefault.OnRTLChanged(bIsRTL);
//     m_btnLaunch.OnRTLChanged(bIsRTL);                                  // tail call
// Elements go through ElementOnRTLChanged (see the top of this file); the
// embedded buttons are not modeled, and both are plain buttons whose slot is
// the base inline no-op anyway.
// Symbol: ?OnRTLChanged@CMFCRibbonPanel@@MEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonPanel__MEAAXH_Z(
    CMFCRibbonPanel* pThis, int bIsRTL)
{
    if (!pThis) return;
    for (CMFCRibbonBaseElement* pElem : PanelElements(pThis)) {
        ElementOnRTLChanged(pElem, bIsRTL);
    }
}

// CMFCRibbonPanel::OnSetAccData(long lVal) -- retail (mfc140u RVA 0x11d2d0):
//     m_AccData.Clear();                                     // +0x40, inline Clear()
//     CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
//     GetVisibleElements(ar);                                // 0x11cfa0
//     int nIndex = lVal - 1;
//     if (nIndex < 0 || nIndex >= ar.GetSize()) return FALSE;
//     CWnd* pWnd = GetParentWnd();                           // own +0x158
//     if (pWnd == NULL || pWnd->m_hWnd == NULL) return FALSE;
//     return ar[nIndex]->SetACCData(GetParentWnd(), m_AccData);   // element +0x168
// m_AccData lives in the PanelExtras() side table; SetACCData is the
// exported base thunk.
// Symbol: ?OnSetAccData@CMFCRibbonPanel@@MEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CMFCRibbonPanel__MEAAHJ_Z(
    CMFCRibbonPanel* pThis, long lVal)
{
    if (!pThis) return FALSE;
    CAccessibilityData* pData;
    {
        std::lock_guard<std::mutex> lock(PanelExtrasMutex());
        pData = &PanelExtras()[pThis].accData;   // node-based map: stable address
    }
    pData->m_nAccRole = 0;
    pData->m_bAccState = 0;
    pData->m_nAccHit = 0;
    pData->m_rectAccLocation = CRect(0, 0, 0, 0);
    pData->m_ptAccHit = CPoint(0, 0);
    pData->m_strAccName.Empty();
    pData->m_strAccValue.Empty();
    pData->m_strDescription.Empty();
    pData->m_strAccKeys.Empty();
    pData->m_strAccHelp.Empty();
    pData->m_strAccDefAction.Empty();

    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
    impl__GetVisibleElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(pThis, ar);
    const long nIndex = lVal - 1;
    if (nIndex < 0 || nIndex >= static_cast<long>(ar.GetSize())) return FALSE;
    CWnd* pWnd = impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ(pThis);
    if (pWnd == nullptr || pWnd->m_hWnd == nullptr) return FALSE;
    return impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
        ar[nIndex], impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ(pThis), *pData);
}

// CMFCRibbonPanel::OnShow(BOOL bShow) -- retail (mfc140u RVA 0x11afd0):
//     for (i = 0; i < m_arElements.GetSize(); i++) {
//         CMFCRibbonBaseElement* p = m_arElements[i];
//         p->OnShow(bShow && !p->m_rect.IsRectEmpty());                  // element +0x260
//     }
// OnShow goes through ElementOnShow (see the top of this file).
// Symbol: ?OnShow@CMFCRibbonPanel@@MEAAXH@Z
extern "C" void MS_ABI impl__OnShow_CMFCRibbonPanel__MEAAXH_Z(
    CMFCRibbonPanel* pThis, int bShow)
{
    if (!pThis) return;
    for (CMFCRibbonBaseElement* pElem : PanelElements(pThis)) {
        RECT rc = ElementRect(pElem);
        ElementOnShow(pElem, bShow && !::IsRectEmpty(&rc));
    }
}

// CMFCRibbonPanel::OnUpdateCmdUI(CMFCRibbonCmdUI*, CFrameWnd*, BOOL) -- retail
// (mfc140u RVA 0x11ad40):
//     for (i = 0; i < m_arElements.GetSize(); i++)
//         m_arElements[i]->OnUpdateCmdUI(pCmdUI, pTarget, bDisableIfNoHndler);   // +0x460
//     m_btnLaunch.OnUpdateCmdUI(pCmdUI, pTarget, bDisableIfNoHndler);
// The element calls go to the exported base OnUpdateCmdUI; the embedded
// launch button is not modeled.
// Symbol: ?OnUpdateCmdUI@CMFCRibbonPanel@@MEAAXPEAVCMFCRibbonCmdUI@@PEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonPanel__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
    CMFCRibbonPanel* pThis, CMFCRibbonCmdUI* pCmdUI, CFrameWnd* pTarget, int bDisableIfNoHndler)
{
    if (!pThis) return;
    for (CMFCRibbonBaseElement* pElem : PanelElements(pThis)) {
        impl__OnUpdateCmdUI_CMFCRibbonBaseElement__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
            pElem, pCmdUI, pTarget, bDisableIfNoHndler);
    }
}

// Symbol: ?RecalcWidths@CMFCRibbonPanel@@UEAAXPEAVCDC@@H@Z
extern "C" void MS_ABI impl__RecalcWidths_CMFCRibbonPanel__UEAAXPEAVCDC__H_Z(
    CMFCRibbonPanel* pThis, CDC* pDC, int nHeight)
{
    if (!pThis) return;
    const auto caption = CaptionSize(pThis, pDC);
    const auto layout = LayoutColumns(pThis, pDC, CRect(0, 0, 0, nHeight - caption.cy - 2));
    PanelExtras()[pThis].preferredWidth = std::max(caption.cx, layout.width);
}

// CMFCRibbonPanel::RedrawElement(CMFCRibbonBaseElement* pElem) -- retail
// (mfc140u RVA 0x11b5b0), in full:
//     CRect rect = pElem->m_rect;                                        // +0xc8
//     if (rect.IsRectEmpty()) return;
//     CWnd* pWnd = GetParentWnd();                                       // own +0x158
//     if (pWnd == NULL || pWnd->m_hWnd == NULL) return;
//     ::InvalidateRect(pWnd->m_hWnd, rect, TRUE);
//     ::UpdateWindow(pWnd->m_hWnd);
// The element rect comes from ElementRect() (see the top of this file).
// Symbol: ?RedrawElement@CMFCRibbonPanel@@MEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__RedrawElement_CMFCRibbonPanel__MEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonPanel* pThis, CMFCRibbonBaseElement* pElem)
{
    if (!pThis || !pElem) return;
    RECT rect = ElementRect(pElem);
    if (::IsRectEmpty(&rect)) return;
    CWnd* pWnd = impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ(pThis);
    if (pWnd == nullptr || pWnd->m_hWnd == nullptr) return;
    ::InvalidateRect(pWnd->m_hWnd, &rect, TRUE);
    ::UpdateWindow(pWnd->m_hWnd);
}

// CMFCRibbonPanel::Remove(int, BOOL) -- retail (RVA 0x117890), transcribed:
//     if (nIndex < 0 || nIndex >= m_arElements.GetSize()) return FALSE;
//     pElem = m_arElements[nIndex];
//     if (pElem == <m_pHighlighted at +0x3e8>) <+0x3e8> = NULL;
//     m_arElements.RemoveAt(nIndex);
//     if (bDelete && pElem != NULL) delete pElem;      // vtable +0x8, flag 1
//     if (<flag at +0xb0> == 0) { ...recount via element vtable +0x338...; }
//     return TRUE;
// The bounds contract, the removal and the conditional delete are transcribed
// exactly.  The highlighted-element pointer (+0x3e8) and the cached +0xb0
// flag are not declared by the clean-room CMFCRibbonPanel.
// Ownership: the element is dropped from the panel's owned set in both cases,
// which matches retail -- after RemoveAt the element is no longer in the
// array the panel destructor deletes, so a bDelete == FALSE removal hands
// ownership back to the caller.
// TODO(clean-room): partially transcribed -- the +0x3e8 highlighted element
// and the cached +0xb0 flag are not modeled.
// Symbol: ?Remove@CMFCRibbonPanel@@QEAAHHH@Z
extern "C" int MS_ABI impl__Remove_CMFCRibbonPanel__QEAAHHH_Z(
    CMFCRibbonPanel* pThis, int nIndex, int bDelete)
{
    if (!pThis) return 0;

    CMFCRibbonBaseElement* pElem = nullptr;
    {
        std::lock_guard<std::mutex> lock(RibbonMutex());
        auto it = RibbonPanelStates().find(pThis);
        if (it == RibbonPanelStates().end()) return 0;

        auto& elements = it->second.elements;
        if (nIndex < 0 || nIndex >= static_cast<int>(elements.size())) return 0;

        pElem = elements[static_cast<size_t>(nIndex)];
        elements.erase(elements.begin() + nIndex);
        if (pElem) it->second.ownedElements.erase(pElem);
    }

    SetPanelHighlighted(pThis, nullptr);
    if (bDelete && pElem) {
        delete pElem;
    }
    return 1;
}

// CMFCRibbonPanel::RemoveAll() -- retail (mfc140u RVA 0x116c10; ANSI twin
// 0x1179a0, whose export map names it), transcribed:
//     for (i = 0; i < m_arElements.GetSize(); i++)
//         if (m_arElements[i] != NULL) delete m_arElements[i];  // vtable +0x8, flag 1
//     m_arElements.RemoveAll();          // the two-argument CArray SetSize helper at
//                                        // 0x180011f68 (mfc140; 0x180011f48 in mfc140u)
//                                        // called with nNewSize = 0; it takes no
//                                        // grow-by argument (R8 is not read) and uses
//                                        // m_nGrowBy (+0x20) when it has to grow
//     <flag at +0xb0> = 1;               // the cached flag Insert/Remove maintain
//     m_pHighlighted = NULL;             // +0x3e8
// Every non-null element is deleted and the list emptied, which is what the
// side-table body does; the null test is retail's own (`test %rcx,%rcx` at
// 0x180116c42 inside RemoveAll, mfc140u), and a null entry here is OpenMFC's
// separator (see AddSeparator above; retail's AddSeparator stores a
// CMFCRibbonSeparator object instead).  The +0xb0 flag and the +0x3e8
// highlighted pointer are not declared by the clean-room CMFCRibbonPanel.
// The elements are collected under the lock and destroyed after it is
// released, as Remove above does, so a derived-class destructor that touches
// ribbon state cannot deadlock on the non-recursive RibbonMutex().
// TODO(clean-room): partially transcribed -- the +0xb0 flag and the +0x3e8
// highlighted pointer are not modeled.
// Symbol: ?RemoveAll@CMFCRibbonPanel@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CMFCRibbonPanel__QEAAXXZ(CMFCRibbonPanel* pThis)
{
    if (!pThis) return;

    std::vector<CMFCRibbonBaseElement*> doomed;
    {
        std::lock_guard<std::mutex> lock(RibbonMutex());
        auto it = RibbonPanelStates().find(pThis);
        if (it == RibbonPanelStates().end()) return;

        doomed.swap(it->second.elements);
        it->second.ownedElements.clear();
    }

    SetPanelHighlighted(pThis, nullptr);
    for (CMFCRibbonBaseElement* pElem : doomed) {
        if (pElem) {
            delete pElem;
        }
    }
}

// CMFCRibbonPanel::Replace(int, CMFCRibbonBaseElement*) -- retail (mfc140u
// RVA 0x11b320; ANSI twin 0x11c0a0), transcribed:
//     if (nIndex < 0 || nIndex >= m_arElements.GetSize()) return FALSE;
//     CMFCRibbonBaseElement* pOld = m_arElements[nIndex];
//     pElem->CopyFrom(*pOld);                 // element vtable +0x2e0
//     m_arElements[nIndex] = pElem;
//     if (pOld != NULL) delete pOld;          // vtable +0x8, flag 1
//     return TRUE;
// The bounds contract, the copy, the slot store and the delete are
// reproduced against the side-table list.  CopyFrom is reached through the
// exported base implementation rather than the element vtable (OpenMFC's
// elements dispatch nothing), so only the command ID is copied.
// Deviation: retail dereferences pElem unconditionally (`mov (%r8),%rax`),
// so a null pElem faults there; this body returns FALSE instead of storing a
// null -- which the side table would read as a separator -- and faulting.
// Deviation: a null slot (OpenMFC's separator representation; retail's
// array holds a CMFCRibbonSeparator object there) is replaced without the
// CopyFrom step, since there is no source element to copy.
// Ownership: the new element joins the owned set and the old one leaves it
// before being destroyed, as in Remove above.
// Symbol: ?Replace@CMFCRibbonPanel@@QEAAHHPEAVCMFCRibbonBaseElement@@@Z
extern "C" int MS_ABI impl__Replace_CMFCRibbonPanel__QEAAHHPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonPanel* pThis, int nIndex, CMFCRibbonBaseElement* pElem)
{
    if (!pThis || !pElem) return 0;

    CMFCRibbonBaseElement* pOld = nullptr;
    {
        std::lock_guard<std::mutex> lock(RibbonMutex());
        auto it = RibbonPanelStates().find(pThis);
        if (it == RibbonPanelStates().end()) return 0;

        auto& elements = it->second.elements;
        if (nIndex < 0 || nIndex >= static_cast<int>(elements.size())) return 0;

        pOld = elements[static_cast<size_t>(nIndex)];
        if (pOld == pElem) return TRUE;
        if (pOld) {
            impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(pElem, *pOld);
            it->second.ownedElements.erase(pOld);
        }
        elements[static_cast<size_t>(nIndex)] = pElem;
        it->second.ownedElements.insert(pElem);
    }

    if (pOld) {
        SetPanelHighlighted(pThis, nullptr);
        delete pOld;
    }
    return 1;
}

// CMFCRibbonPanel::ReplaceByID(UINT, CMFCRibbonBaseElement*) -- retail
// (mfc140u RVA 0x11b3b0; ANSI twin 0x11c130), transcribed:
//     if (uiCmdID == 0 || uiCmdID == (UINT)-1) return FALSE;   // (id-1) > 0xfffffffd
//     for (i = 0; i < m_arElements.GetSize(); i++) {
//         CMFCRibbonBaseElement* pE = m_arElements[i];
//         if (pE->m_nID == uiCmdID) return Replace(i, pElem);   // +0x118, then 0x11c0a0
//         if (pE->ReplaceByID(uiCmdID, pElem)) return TRUE;     // element vtable +0x470
//     }
//     return FALSE;
// (The +0x470 slot is ReplaceByID: CMFCRibbonButtonsGroup's vtable carries
// ?ReplaceByID@CMFCRibbonButtonsGroup@@ there; the base body is
// `xor eax,eax; ret`.)  The ID compare is the exported base
// CMFCRibbonBaseElement::FindByID (`m_nID == id ? this : NULL`).  The
// nested ReplaceByID dispatch is not made: OpenMFC's element thunk for it is
// a generated stub with a placeholder signature, and the base answer is FALSE
// anyway, so only direct members of the panel are matched -- the same
// limitation as HasElement above.
// TODO(clean-room): partially transcribed -- container elements' nested
// ReplaceByID is not modeled.
// Symbol: ?ReplaceByID@CMFCRibbonPanel@@QEAAHIPEAVCMFCRibbonBaseElement@@@Z
extern "C" int MS_ABI impl__ReplaceByID_CMFCRibbonPanel__QEAAHIPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonPanel* pThis, unsigned int uiCmdID, CMFCRibbonBaseElement* pElem)
{
    if (!pThis) return 0;
    if (uiCmdID - 1u > 0xfffffffdu) return 0;

    int nIndex = -1;
    {
        std::lock_guard<std::mutex> lock(RibbonMutex());
        auto it = RibbonPanelStates().find(pThis);
        if (it == RibbonPanelStates().end()) return 0;

        const auto& elements = it->second.elements;
        for (size_t i = 0; i < elements.size(); ++i) {
            if (elements[i] &&
                impl__FindByID_CMFCRibbonBaseElement__UEAAPEAV1_I_Z(elements[i], uiCmdID) != nullptr) {
                nIndex = static_cast<int>(i);
                break;
            }
        }
    }
    if (nIndex < 0) return 0;

    return impl__Replace_CMFCRibbonPanel__QEAAHHPEAVCMFCRibbonBaseElement___Z(pThis, nIndex, pElem);
}

extern "C" void MS_ABI impl__ShowDefaultButton_CMFCRibbonPanel__IEAAXPEAVCDC___Z(CMFCRibbonPanel*, CDC*);
extern "C" void MS_ABI impl__ReposPalette_CMFCRibbonPanel__MEAAXPEAVCDC__AEBVCRect___Z(
    CMFCRibbonPanel*, CDC*, const CRect&);

// Symbol: ?Reposition@CMFCRibbonPanel@@MEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__Reposition_CMFCRibbonPanel__MEAAXPEAVCDC__AEBVCRect___Z(
    CMFCRibbonPanel* pThis, CDC* pDC, const CRect& rect)
{
    if (!pThis) return;
    auto& state = PanelExtras()[pThis];
    state.rect = {rect.left, rect.top, rect.right, rect.bottom};
    state.caption = {};
    state.pHighlighted = nullptr;
    state.menu = false;
    state.nScrollOffset = 0;
    if (state.defaultButton) rs::PlaceElement(state.defaultButton.get(), pDC, {});
    if (rect.IsRectEmpty()) {
        for (auto* item : PanelElements(pThis)) rs::PlaceElement(item, pDC, {});
        return;
    }
    if (state.palette) {
        impl__ReposPalette_CMFCRibbonPanel__MEAAXPEAVCDC__AEBVCRect___Z(pThis, pDC, rect);
        return;
    }
    const auto caption = CaptionSize(pThis, pDC);
    CRect content(rect);
    content.bottom -= caption.cy + 2;
    auto layout = LayoutColumns(pThis, pDC, content);
    state.preferredWidth = std::max(caption.cx, layout.width);
    if (layout.width > rect.Width() || content.Height() <= 2) {
        impl__ShowDefaultButton_CMFCRibbonPanel__IEAAXPEAVCDC___Z(pThis, pDC);
        return;
    }
    state.caption = {rect.left, rect.bottom - caption.cy, rect.right, rect.bottom};
    for (const auto& placement : layout.placements)
        rs::PlaceElement(placement.element, pDC, placement.rect);
}

// Symbol: ?RepositionMenu@CMFCRibbonPanel@@MEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__RepositionMenu_CMFCRibbonPanel__MEAAXPEAVCDC__AEBVCRect___Z(
    CMFCRibbonPanel* pThis, CDC* pDC, const CRect& rect)
{
    if (!pThis) return;
    auto& state = PanelExtras()[pThis];
    state.rect = {rect.left, rect.top, rect.right, rect.bottom};
    state.caption = {};
    state.pHighlighted = nullptr;
    state.menu = true;
    if (state.defaultButton) rs::PlaceElement(state.defaultButton.get(), pDC, {});
    int y = rect.top;
    for (int i = 0; i < pThis->GetCount(); ++i) {
        auto* item = pThis->GetElement(i);
        if (i < state.nScrollOffset) {
            if (item) rs::PlaceElement(item, pDC, {});
            continue;
        }
        if (!item) {
            y += 4;
            continue;
        }
        int height = rs::MeasureElement(item, pDC).cy;
        RECT row{};
        if (!rect.IsRectEmpty() && y < rect.bottom)
            row = {rect.left, y, rect.right, std::min(y + height, rect.bottom)};
        rs::PlaceElement(item, pDC, row);
        y += height;
    }
}

// Symbol: ?ReposPalette@CMFCRibbonPanel@@MEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__ReposPalette_CMFCRibbonPanel__MEAAXPEAVCDC__AEBVCRect___Z(
    CMFCRibbonPanel* pThis, CDC* pDC, const CRect& rect)
{
    if (!pThis || rect.IsRectEmpty()) return;
    auto& state = PanelExtras()[pThis];
    state.rect = {rect.left, rect.top, rect.right, rect.bottom};
    state.caption = {};
    state.nScrollOffset = 0;
    state.pHighlighted = nullptr;
    if (state.defaultButton) rs::PlaceElement(state.defaultButton.get(), pDC, {});
    int x = rect.left, y = rect.top, rowHeight = 0;
    for (auto* item : PanelElements(pThis)) {
        const bool label = rs::IsKindOf(item, "CMFCRibbonLabel");
        const auto size = rs::MeasureElement(item, pDC);
        if (x != rect.left && (label || size.cx > rect.right - x)) {
            x = rect.left;
            y += rowHeight;
            rowHeight = 0;
        }
        const int right = label ? rect.right : std::min(rect.right, x + size.cx);
        rs::PlaceElement(item, pDC, {x, y, right, y + size.cy});
        x = right;
        rowHeight = std::max(rowHeight, size.cy);
    }
}

// Symbol: ?ScrollPalette@CMFCRibbonPanel@@IEAAXHH@Z
extern "C" void MS_ABI impl__ScrollPalette_CMFCRibbonPanel__IEAAXHH_Z(
    CMFCRibbonPanel* pThis, int nScrollOffset, int bIsDelta)
{
    if (!pThis) return;
    auto& state = PanelExtras()[pThis];
    const int delta = bIsDelta ? nScrollOffset : state.nScrollOffset - nScrollOffset;
    if (!delta) return;
    state.nScrollOffset -= delta;
    for (auto* item : PanelElements(pThis))
        if (rs::IsKindOf(item, "CMFCRibbonLabel") || rs::IsKindOf(item, "CMFCRibbonGalleryIcon"))
            ::OffsetRect(&rs::State(item).rect, 0, delta);
}

// CMFCRibbonPanel::SetACCData(CWnd*, CAccessibilityData&) -- retail (mfc140u
// RVA 0x11da80, from the mfc140u panel vftable slot +0x168; ANSI twin
// 0x11e7f0), transcribed (offsets are the CAccessibilityData layout declared
// in afxmfc.h):
//     data.m_strAccDefAction.Empty(); data.m_strAccValue.Empty();
//     data.m_strDescription.Empty();  data.m_strAccKeys.Empty();   // +0x28/+0x8/+0x10/+0x18
//     data.m_strAccName = m_strName;                                // +0x0 <- +0x140
//     data.m_nAccRole = 0x16;                                       // ROLE_SYSTEM_TOOLBAR
//     data.m_strAccValue = L"Group";                                // SetString(p, wcslen(p))
//     data.m_rectAccLocation = m_rect;                              // +0x3c <- +0x10c
//     if (m_pParent && m_pParent->m_pParentRibbonBar && bar->m_hWnd)
//         bar->ClientToScreen(&data.m_rectAccLocation);             // 0x1802a3310
//     data.m_bAccState = 0;                                         // +0x34
//     return TRUE;
// The pParent argument (RDX) is never read.  The four Empty() calls, the
// name (through the public GetName accessor, m_strName being protected),
// the role, the L"Group" value and the state are reproduced exactly -- the
// same shape as CMFCRibbonCategory::SetACCData in
// featurepack/ribbon/CMFCRibbonCategory.cpp.  The panel rect m_rect is not
// declared by the clean-room CMFCRibbonPanel; the rect mapped is the empty
// one retail's CommonInit leaves in +0x10c for a panel Reposition has never
// laid out (every OpenMFC panel, Reposition below being a stub), so the
// location reported is the bar's client origin with width and height 0 --
// what retail reports for the modeled state -- exactly as accLocation above
// does.  The category -> bar walk is this file's exported GetParentWnd,
// whose only modeled branch is that same m_pParent->m_pParentRibbonBar
// lookup (its +0x160 menu-bar branch is unmodeled).
// TODO(clean-room): partially transcribed -- the panel rect is not modeled.
// Symbol: ?SetACCData@CMFCRibbonPanel@@MEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonPanel__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonPanel* pThis, CWnd* /*pParent*/, CAccessibilityData& data)
{
    if (!pThis) return 0;

    data.m_strAccDefAction.Empty();
    data.m_strAccValue.Empty();
    data.m_strDescription.Empty();
    data.m_strAccKeys.Empty();
    data.m_strAccName = pThis->GetName();
    data.m_nAccRole = 0x16;              // ROLE_SYSTEM_TOOLBAR
    data.m_strAccValue = L"Group";

    RECT rect = PanelRect(pThis);
    CWnd* pBar = impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ(pThis);
    if (pBar != nullptr && pBar->m_hWnd != nullptr) {
        impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(pBar, &rect);
    }
    data.m_rectAccLocation = CRect(rect.left, rect.top, rect.right, rect.bottom);
    data.m_bAccState = 0;
    return 1;
}

// CMFCRibbonPanel::SetElementMenu(UINT, UINT, BOOL, BOOL) -- retail (mfc140u
// RVA 0x11b2c0; ANSI twin 0x11c040), transcribed:
//     CMFCRibbonBaseElement* pElem = FindByID(uiCmdID);         // 0x18011b0f0 (mfc140u)
//     if (pElem == NULL) return FALSE;
//     if (!pElem->IsKindOf(RUNTIME_CLASS(CMFCRibbonButton))) return FALSE;  // 0x180300a80
//     ((CMFCRibbonButton*)pElem)->SetMenu(uiMenuResID, bRightAlign, bTopAlign); // 0x1800e5580
//     return TRUE;
// FindByID is this file's own exported panel implementation, the class test
// is the name-walk ObjectIsKindOf above (see its comment for why a pointer
// compare cannot be used yet), and the menu is handed to the exported
// CMFCRibbonButton::SetMenu(UINT, int, int), which is still a no-op in
// featurepack/ribbon/CMFCRibbonButton.cpp -- so the return contract is exact
// and the menu itself is dropped there, not here.
// Symbol: ?SetElementMenu@CMFCRibbonPanel@@QEAAHIIHH@Z
extern "C" int MS_ABI impl__SetElementMenu_CMFCRibbonPanel__QEAAHIIHH_Z(
    CMFCRibbonPanel* pThis, unsigned int uiCmdID, unsigned int uiMenuResID,
    int bRightAlign, int bTopAlign)
{
    if (!pThis) return 0;

    CMFCRibbonBaseElement* pElem =
        impl__FindByID_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__I_Z(pThis, uiCmdID);
    if (pElem == nullptr) return 0;
    if (!ObjectIsKindOf(pElem, "CMFCRibbonButton")) return 0;

    impl__SetMenu_CMFCRibbonButton__QEAAXIHH_Z(
        static_cast<CMFCRibbonButton*>(pElem), uiMenuResID, bRightAlign, bTopAlign);
    return 1;
}

// CMFCRibbonPanel::SetElementMenu(UINT, HMENU, BOOL, BOOL) -- retail (mfc140u
// RVA 0x11b250; ANSI twin 0x11bfd0) is the HMENU twin of the overload above:
// the same FindByID / IsKindOf(CMFCRibbonButton) gate, then
// CMFCRibbonButton::SetMenu(HMENU, int, int) (0x1800e52c0 in mfc140u) and
// TRUE.  Same wiring and the same caveat about the no-op SetMenu body.
// Symbol: ?SetElementMenu@CMFCRibbonPanel@@QEAAHIPEAUHMENU__@@HH@Z
extern "C" int MS_ABI impl__SetElementMenu_CMFCRibbonPanel__QEAAHIPEAUHMENU____HH_Z(
    CMFCRibbonPanel* pThis, unsigned int uiCmdID, HMENU hMenu, int bRightAlign, int bTopAlign)
{
    if (!pThis) return 0;

    CMFCRibbonBaseElement* pElem =
        impl__FindByID_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__I_Z(pThis, uiCmdID);
    if (pElem == nullptr) return 0;
    if (!ObjectIsKindOf(pElem, "CMFCRibbonButton")) return 0;

    impl__SetMenu_CMFCRibbonButton__QEAAXPEAUHMENU____HH_Z(
        static_cast<CMFCRibbonButton*>(pElem), hMenu, bRightAlign, bTopAlign);
    return 1;
}

// CMFCRibbonPanel::SetElementRTC(int, CRuntimeClass*) -- retail (mfc140u RVA
// 0x11b450; ANSI twin 0x11c1d0), transcribed:
//     if (pRTC == NULL) AfxThrowInvalidArgException();          // ENSURE
//     if (!pRTC->IsDerivedFrom(RUNTIME_CLASS(CMFCRibbonBaseElement))) return NULL;
//     CMFCRibbonBaseElement* pElem = (CMFCRibbonBaseElement*)pRTC->CreateObject();
//     if (pElem != NULL && !pElem->IsKindOf(RUNTIME_CLASS(CMFCRibbonBaseElement)))
//         pElem = NULL;                                          // DYNAMIC_DOWNCAST
//     if (!Replace(nIndex, pElem)) { if (pElem) delete pElem; }
//     return pElem;
// CreateObject is the inline CRuntimeClass helper in afx.h (the retail call
// lands on the exported one at 0x180234d60 in mfc140u); the IsDerivedFrom
// (0x180234e20) and IsKindOf (0x180234cf0) tests are the name-walk helpers
// above, for the duplicate-descriptor reason given there.  A created object
// that fails the downcast is leaked exactly as retail leaks it (retail never
// deletes the non-element object either).  A descriptor without a creator
// yields NULL from CreateObject; retail then passes that NULL to Replace,
// which faults on it when nIndex is in range and returns FALSE (so NULL
// comes back) when it is not.  Here Replace refuses the null and NULL is
// returned either way.  Caveat: retail's ribbon element descriptors DO carry
// creators (mfc140u 0x180300a80 = CMFCRibbonButton has
// ?CreateObject@CMFCRibbonButton@@ at +0x10), so
// SetElementRTC(i, RUNTIME_CLASS(CMFCRibbonButton)) creates a button there;
// the descriptors OpenMFC hands an MSVC client from
// featurepack/ribbon/RuntimeClasses.cpp leave m_pfnCreateObject NULL even
// though the factories exist in featurepack/ribbon/DynCreateFactories.cpp,
// so the same call currently returns NULL from this body.
// Deviation: after a failed Replace retail deletes pElem and still returns
// the dead pointer (`mov %rbx,%rax` is reached on both arms); this body
// returns NULL on that path, since handing back freed memory can only crash
// the caller.
// Deviation: a null pRTC returns NULL instead of throwing -- OpenMFC's
// AfxThrowInvalidArgException is reached through the C++ exception machinery
// the impl__ thunks do not use.
// Symbol: ?SetElementRTC@CMFCRibbonPanel@@QEAAPEAVCMFCRibbonBaseElement@@HPEAUCRuntimeClass@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__SetElementRTC_CMFCRibbonPanel__QEAAPEAVCMFCRibbonBaseElement__HPEAUCRuntimeClass___Z(
    CMFCRibbonPanel* pThis, int nIndex, CRuntimeClass* pRTC)
{
    if (!pThis || !pRTC) return nullptr;
    if (!RuntimeClassDerivesFrom(pRTC, "CMFCRibbonBaseElement")) return nullptr;

    CObject* pObject = pRTC->CreateObject();
    CMFCRibbonBaseElement* pElem = nullptr;
    if (ObjectIsKindOf(pObject, "CMFCRibbonBaseElement")) {
        pElem = static_cast<CMFCRibbonBaseElement*>(pObject);
    }

    if (!impl__Replace_CMFCRibbonPanel__QEAAHHPEAVCMFCRibbonBaseElement___Z(pThis, nIndex, pElem)) {
        if (pElem) {
            delete pElem;
        }
        return nullptr;
    }
    return pElem;
}

// CMFCRibbonPanel::SetElementRTCByID(UINT, CRuntimeClass*) -- retail (mfc140u
// RVA 0x11b4f0; ANSI twin 0x11c270) is SetElementRTC with ReplaceByID
// (0x18011b3b0 in mfc140u) in place of Replace: the same ENSURE, the same
// IsDerivedFrom gate, CreateObject + downcast, then
//     if (!ReplaceByID(uiCmdID, pElem)) { if (pElem) delete pElem; }
//     return pElem;
// Same wiring and the same two deviations as SetElementRTC above (NULL
// instead of a freed pointer after a failed replace; NULL instead of a throw
// for a null pRTC).
// Symbol: ?SetElementRTCByID@CMFCRibbonPanel@@QEAAPEAVCMFCRibbonBaseElement@@IPEAUCRuntimeClass@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__SetElementRTCByID_CMFCRibbonPanel__QEAAPEAVCMFCRibbonBaseElement__IPEAUCRuntimeClass___Z(
    CMFCRibbonPanel* pThis, unsigned int uiCmdID, CRuntimeClass* pRTC)
{
    if (!pThis || !pRTC) return nullptr;
    if (!RuntimeClassDerivesFrom(pRTC, "CMFCRibbonBaseElement")) return nullptr;

    CObject* pObject = pRTC->CreateObject();
    CMFCRibbonBaseElement* pElem = nullptr;
    if (ObjectIsKindOf(pObject, "CMFCRibbonBaseElement")) {
        pElem = static_cast<CMFCRibbonBaseElement*>(pObject);
    }

    if (!impl__ReplaceByID_CMFCRibbonPanel__QEAAHIPEAVCMFCRibbonBaseElement___Z(pThis, uiCmdID, pElem)) {
        if (pElem) {
            delete pElem;
        }
        return nullptr;
    }
    return pElem;
}

// Symbol: ?SetFocused@CMFCRibbonPanel@@QEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__SetFocused_CMFCRibbonPanel__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonPanel* pThis, CMFCRibbonBaseElement* pNewFocus)
{
    if (!pThis) return;
    auto* previous = impl__GetFocused_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(pThis);
    if (previous == pNewFocus) return;
    if (previous) {
        auto& state = rs::State(previous);
        state.bIsFocused = state.bIsHighlighted = FALSE;
        if (PanelHighlighted(pThis) == previous) SetPanelHighlighted(pThis, nullptr);
        rs::CallRedraw(previous);
    }
    if (pNewFocus) {
        auto& state = rs::State(pNewFocus);
        state.bIsFocused = state.bIsHighlighted = TRUE;
        SetPanelHighlighted(pThis, pNewFocus);
        rs::CallRedraw(pNewFocus);
    }
}

// CMFCRibbonPanel::SetKeys(LPCTSTR lpszKeys) -- retail (mfc140u RVA 0x11cbf0),
// in full:  m_btnDefault.SetKeys(lpszKeys, NULL);   // +0x3f0, element vftable +0x180
// The base SetKeys (mfc140u 0xff80) stores m_strKeys = lpszKeys (or L"" for
// NULL) and m_strMenuKeys = lpszMenuKeys (or L"").  The embedded default
// button is not an object here, so its two key strings are kept in the
// PanelExtras() side table.
// Symbol: ?SetKeys@CMFCRibbonPanel@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetKeys_CMFCRibbonPanel__QEAAXPEB_W_Z(
    CMFCRibbonPanel* pThis, const wchar_t* lpszKeys)
{
    if (!pThis) return;
    std::lock_guard<std::mutex> lock(PanelExtrasMutex());
    PanelExtraState& st = PanelExtras()[pThis];
    st.strDefaultButtonKeys = lpszKeys != nullptr ? lpszKeys : L"";
    st.strDefaultButtonMenuKeys = L"";
}

// Symbol: ?ShowDefaultButton@CMFCRibbonPanel@@IEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__ShowDefaultButton_CMFCRibbonPanel__IEAAXPEAVCDC___Z(
    CMFCRibbonPanel* pThis, CDC* pDC)
{
    if (!pThis) return;
    auto& state = PanelExtras()[pThis];
    auto* button = DefaultButton(pThis, true);
    auto& base = rs::State(button);
    base.keys = state.strDefaultButtonKeys;
    base.menuKeys = state.strDefaultButtonMenuKeys;
    state.pHighlighted = nullptr;
    state.caption = {};
    for (auto* item : PanelElements(pThis)) rs::PlaceElement(item, pDC, {});
    RECT bounds = state.rect;
    const int width = impl__GetMinWidth_CMFCRibbonPanel__IEAAHPEAVCDC___Z(pThis, pDC);
    if (rs::RectIsEmpty(bounds)) {
        bounds = {0, 0, width, impl__GetHeight_CMFCRibbonPanel__MEBAHPEAVCDC___Z(pThis, pDC)};
        state.rect = bounds;
    }
    bounds.right = std::min(bounds.right, bounds.left + width);
    rs::PlaceElement(button, pDC, bounds);
}

// STUB: needs the embedded m_btnDefault and a constructed CMFCRibbonPanelMenu (its ctor thunks do not construct), neither modeled.
// Symbol: ?ShowPopup@CMFCRibbonPanel@@QEAAPEAVCMFCRibbonPanelMenu@@PEAVCMFCRibbonDefaultPanelButton@@@Z
extern "C" CMFCRibbonPanelMenu* MS_ABI impl__ShowPopup_CMFCRibbonPanel__QEAAPEAVCMFCRibbonPanelMenu__PEAVCMFCRibbonDefaultPanelButton___Z(
    CMFCRibbonPanel* pThis, CMFCRibbonDefaultPanelButton* pButton) {
    (void)pThis;
    (void)pButton;
    return nullptr;
}
