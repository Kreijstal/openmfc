#include "detail/RibbonContainerSupport.h"
extern "C" void impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(CMFCVisualManager*,CDC*,CMFCRibbonBaseElement*,CRect,const CString&);

extern "C" CFrameWnd* impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(const CWnd*);
extern "C" int impl__FindDefaultAccelerator_CKeyboardManager__SAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd__H_Z(unsigned,CString*,CFrameWnd*,int);
extern "C" CMFCRibbonBar* impl__GetTopLevelRibbonBar_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBar__XZ(const void*);
extern "C" void* impl___0CMFCRibbonKeyTip__QEAA_PEAVCMFCRibbonBaseElement__H_Z(void*,void*,int);

extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern "C" CWnd* impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
#include "detail/RibbonElementSideState.h"
extern "C" void impl__CloseMenu_CMFCPopupMenu__QEAAXH_Z(CMFCPopupMenu*,int);

#include "detail/RibbonElementSideState.h"
namespace rs = openmfc::ribbon_side;
#include "detail/RibbonRetailVtables.h"
// CMFCRibbonBaseElement — OpenMFC implementation.
// Sources: cbarcore.cpp, global_mfc-feature-22_impl.cpp, global_mfc-feature-23_impl.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/CMFCRibbonBaseElementSupport.h"
#include "detail/MfcFeature23ImplSupport.h"
#include "detail/MfccoreSupport.h"

extern "C" void MS_ABI impl__CloseMenu_CMFCPopupMenu__QEAAXH_Z(CMFCPopupMenu*, int);
class CMFCRibbonQuickAccessToolBar;
class CMFCRibbonCmdUI;

extern "C" void MS_ABI impl__Add_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonQuickAccessToolBar* pThis, CMFCRibbonBaseElement* pElement);

extern "C" CMFCRibbonBar* MS_ABI impl__GetTopLevelRibbonBar_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBar__XZ(const void*);
extern "C" CWnd* MS_ABI impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(const CMFCRibbonBaseElement*);
extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(CMFCRibbonBaseElement*,int);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
extern "C" CFrameWnd* MS_ABI impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(const CWnd*);
extern "C" int MS_ABI impl__FindDefaultAccelerator_CKeyboardManager__SAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd__H_Z(UINT,CString*,CFrameWnd*,int);
extern "C" int MS_ABI impl__DoUpdate_CCmdUI__QEAAHPEAVCCmdTarget__H_Z(CCmdUI*,CCmdTarget*,int);
extern "C" void* impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA;
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern "C" UINT impl__AFX_WM_ON_HIGHLIGHT_RIBBON_LIST_ITEM__3IA;
extern "C" UINT impl__AFX_WM_ON_BEFORE_SHOW_RIBBON_ITEM_MENU__3IA;
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(const CMFCRibbonPanel*);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(CMFCRibbonCategory*);
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize*);
namespace {
template<class T> T& RibbonField(void* p,size_t offset) { return *reinterpret_cast<T*>(static_cast<char*>(p)+offset); }
bool RibbonMenuMode(const CMFCRibbonBaseElement* p) {
    if (!p->m_pParentMenu) return false;
    void* panel=RibbonField<void*>(p->m_pParentMenu,0x1560);
    return panel && RibbonField<BOOL>(panel,0xb8);
}
CString RibbonMenuKeys(const CMFCRibbonBaseElement* p) {
    CString keys=p->m_strKeys;
    if (!p->m_bQuickAccessMode && p->m_pParentMenu && keys.GetLength()<2 && !p->m_strText.IsEmpty()) {
        int amp=p->m_strText.Find(L'&');
        if (amp>=0 && amp+1<p->m_strText.GetLength() && p->m_strText[amp+1]!=L'&') keys=p->m_strText.Mid(amp+1,1);
    }
    return keys;
}
HWND RibbonOwnerWindow(const CMFCRibbonBaseElement* p) {
    auto* bar=p->GetTopLevelRibbonBar();
    return bar ? ::GetParent(bar->m_hWnd) : nullptr;
}
}
// Retail mfc140u RVA 0x10850.
// Symbol: ?SetToolTipText@CMFCRibbonBaseElement@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetToolTipText_CMFCRibbonBaseElement__UEAAXPEB_W_Z(CMFCRibbonBaseElement* pThis, const wchar_t* lpszText) {
    pThis->m_strToolTip = lpszText ? lpszText : L"";
}

// Retail mfc140u RVA 0x105d0.
// Symbol: ?GetToolTipText@CMFCRibbonBaseElement@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void* MS_ABI impl__GetToolTipText_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonBaseElement* pThis, void* pRet) {
    // Retail 0x105d0.
    CString result;
    if (!rs::VSlot<BOOL (MS_ABI*)(const void*)>(pThis,0x1d8)(pThis)) {
        result=pThis->m_strToolTip;
        if (pThis->m_bQuickAccessMode && result.IsEmpty()) {
            result=pThis->m_strText; result.Replace(L"&&",L"\1\1"); result.Remove(L'&'); result.Replace(L"\1\1",L"&");
        }
        if (pThis->m_bEnableTooltipInfoShortcut) {
            CWnd* parent=impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(pThis);
            auto* frame=parent ? impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(parent) : nullptr;
            if (frame) {
                frame=impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA ? static_cast<CFrameWnd*>(impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA) : impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(frame);
                CString shortcut;
                if (frame && (impl__FindDefaultAccelerator_CKeyboardManager__SAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd__H_Z(pThis->m_nID,&shortcut,frame,TRUE) ||
                    impl__FindDefaultAccelerator_CKeyboardManager__SAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd__H_Z(pThis->m_nID,&shortcut,rs::VSlot<CFrameWnd* (MS_ABI*)(void*)>(frame,0x2f0)(frame),FALSE))) {
                    result+=L" ("; result+=shortcut; result+=L")";
                }
            }
        }
    }
    return new(pRet) CString(result);
}

// Retail mfc140u RVA 0x108a0.
// Symbol: ?SetDescription@CMFCRibbonBaseElement@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetDescription_CMFCRibbonBaseElement__UEAAXPEB_W_Z(CMFCRibbonBaseElement* pThis, const wchar_t* lpszText) {
    pThis->m_strDescription = lpszText ? lpszText : L"";
}

// Retail mfc140u RVA 0x10820.
// Symbol: ?GetDescription@CMFCRibbonBaseElement@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void* MS_ABI impl__GetDescription_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonBaseElement* pThis, void* pRet) {
    new(pRet) CString(pThis->m_strDescription);

    return pRet;
}
// CMFCRibbonBaseElement::AddToKeyList(CArray<CMFCRibbonKeyTip*,
// CMFCRibbonKeyTip*>&) -- retail RVA 0x119b0 (mfc140u) attempts to allocate
// 0x108 bytes, constructs a CMFCRibbonKeyTip (constructor RVA 0x10e010,
// mfc140u) on success, and appends the resulting pointer. If the key-tip string
// at +0xb0 is nonempty and the virtual at vtable+0x280 returns true, it also
// attempts to allocate, construct, and append a second key tip.
// Symbol: ?AddToKeyList@CMFCRibbonBaseElement@@UEAAXAEAV?$CArray@PEAVCMFCRibbonKeyTip@@PEAV1@@@@Z
extern "C" void MS_ABI impl__AddToKeyList_CMFCRibbonBaseElement__UEAAXAEAV__CArray_PEAVCMFCRibbonKeyTip__PEAV1____Z(CMFCRibbonBaseElement* pThis,CArray<CMFCRibbonKeyTip*,CMFCRibbonKeyTip*>& lstKeyTips) {
    // Retail 0x119b0.
    // Compact elements do not carry the separate menu-key string; native
    // elements support both the ordinary and conditional menu key tip.
    auto append=[&](BOOL menu) {void* memory=::operator new(0x108);impl___0CMFCRibbonKeyTip__QEAA_PEAVCMFCRibbonBaseElement__H_Z(memory,pThis,menu);lstKeyTips.Add(static_cast<CMFCRibbonKeyTip*>(memory));};
    append(FALSE);
    if(!openmfc::ribbon::IsCompactElement(pThis)&&!openmfc::ribbon::Field<CString>(pThis,0xb0).IsEmpty()&&openmfc::ribbon::Call<BOOL>(pThis,0x280)) append(TRUE);
}
// CMFCRibbonBaseElement::AddToListBox(CMFCRibbonCommandsListBox_MfcFeature22Impl*, int) --
// retail checks the ID range (+0x118), iterates the list-box entries and
// calls virtuals on the box.  CMFCRibbonCommandsListBox_MfcFeature22Impl is not declared and
// the box state is not modeled.
// TODO(clean-room): transcribed partially -- commands list-box state is not
// modeled.
// Symbol: ?AddToListBox@CMFCRibbonBaseElement@@UEAAHPEAVCMFCRibbonCommandsListBox@@H@Z
extern "C" int MS_ABI impl__AddToListBox_CMFCRibbonBaseElement__UEAAHPEAVCMFCRibbonCommandsListBox__H_Z(
    CMFCRibbonBaseElement* pThis, CMFCRibbonCommandsListBox* /*pListBox*/, int /*nIndex*/)
{
    if (!pThis) return FALSE;
    return FALSE;
}
// CMFCRibbonBaseElement::CanBeAddedToQuickAccessToolBar() const -- retail
// RVA 0x11120 (mfc140u) admits IDs in [1..0xe10f], [0xe120..0xefff], and
// [0xf1f0..0xffffffff] through its first range gate, then rejects signed IDs
// >= 0xff00 and [0xe210..0xe21f]. Thus 0, [0xe110..0xe11f], and
// [0xf000..0xf1ef] fail the range gate. Retail also rejects an ID matching
// the +0x40 field of the global pointer at RVA 0x3be3b0 (mfc140u). The range
// logic below matches the compare/branch sequence; that global comparison is
// omitted because its object is not modeled.
// TODO(clean-room): transcribed partially -- the global-object ID comparison
// at RVA 0x3be3b0 (mfc140u) is not modeled.
// Symbol: ?CanBeAddedToQuickAccessToolBar@CMFCRibbonBaseElement@@UEBAHXZ
extern "C" int MS_ABI impl__CanBeAddedToQuickAccessToolBar_CMFCRibbonBaseElement__UEBAHXZ(
    const CMFCRibbonBaseElement* pThis)
{
    if (!pThis) return FALSE;

    const UINT id = pThis->GetID();

    // First stage admits [0xe120..0xefff], [1..0xe10f], and
    // [0xf1f0..0xffffffff]. Other IDs (including 0 and [0xe110..0xe11f]) fail.
    const UINT a0 = id - 0xe120u;
    if (a0 > 0xedfu) {
        const UINT a1 = id - 1u;
        if (a1 > 0xe10eu) {
            const UINT a2 = id - 0xf1f0u;
            if (a2 > 0xffff0e0eu) {
                return FALSE;
            }
        }
    }

    // Second stage: >= 0xff00 (signed) and [0xe210..0xe21f] are internal
    // command IDs and are excluded.
    if (static_cast<int>(id) >= 0xff00) {
        return FALSE;
    }
    const UINT a3 = id - 0xe210u;
    if (a3 <= 0xfu) {
        return FALSE;
    }

    return TRUE;
}

// Retail mfc140u RVA 0x110a0.
// Symbol: ?ClosePopupMenu@CMFCRibbonBaseElement@@UEAAXXZ
extern "C" void MS_ABI impl__ClosePopupMenu_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement* pThis)
{
    if (pThis->m_pPopupMenu && IsWindow(pThis->m_pPopupMenu->GetSafeHwnd())) {
        auto* menu = pThis->m_pPopupMenu;
        if (rs::VSlot<BOOL (MS_ABI*)(void*)>(menu,0x3a8)(menu)) return;
        *reinterpret_cast<BOOL*>(reinterpret_cast<char*>(menu)+0x1f0) = FALSE;
        impl__CloseMenu_CMFCPopupMenu__QEAAXH_Z(menu,FALSE);
    }
    pThis->m_pPopupMenu = nullptr; pThis->m_bOnBeforeShowItemMenuIsSent = FALSE;
}

// Retail mfc140u RVA 0x10350.
// Symbol: ?CopyFrom@CMFCRibbonBaseElement@@UEAAXAEBV1@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(CMFCRibbonBaseElement* pThis,const CMFCRibbonBaseElement& src)
{
    // Retail RVA 0x10350 copies these members and preserves transient interaction state.
    pThis->m_nID = src.m_nID;
    pThis->m_dwData = src.m_dwData;
    pThis->m_bTextAlwaysOnRight = src.m_bTextAlwaysOnRight;
    pThis->m_strText = src.m_strText;
    pThis->m_strKeys = src.m_strKeys;
    pThis->m_strMenuKeys = src.m_strMenuKeys;
    pThis->m_pParent = src.m_pParent;
    pThis->m_pParentGroup = src.m_pParentGroup;
    pThis->m_strToolTip = src.m_strToolTip;
    pThis->m_strDescription = src.m_strDescription;
    pThis->m_bQuickAccessMode = src.m_bQuickAccessMode;
    pThis->m_bIsVisible = src.m_bIsVisible;
    pThis->m_bIsDefaultMenuLook = src.m_bIsDefaultMenuLook;
    pThis->m_bIsRadio = src.m_bIsRadio;
    pThis->m_bIsAlwaysLarge = src.m_bIsAlwaysLarge;
    pThis->m_bIsOnPaletteTop = src.m_bIsOnPaletteTop;
    pThis->m_bEnableUpdateTooltipInfo = src.m_bEnableUpdateTooltipInfo;
    pThis->m_bEnableTooltipInfoShortcut = src.m_bEnableTooltipInfoShortcut;
}

// Retail mfc140u RVA 0x10920.
// Symbol: ?EnableTooltipInfoShortcut@CMFCRibbonBaseElement@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableTooltipInfoShortcut_CMFCRibbonBaseElement__QEAAXH_Z(
    CMFCRibbonBaseElement* pThis, int bEnable)
{
    pThis->m_bEnableTooltipInfoShortcut = bEnable;
}

// Retail mfc140u RVA 0x108f0.
// Symbol: ?EnableUpdateTooltipInfo@CMFCRibbonBaseElement@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableUpdateTooltipInfo_CMFCRibbonBaseElement__QEAAXH_Z(
    CMFCRibbonBaseElement* pThis, int bEnable)
{
    if (pThis->m_bEnableUpdateTooltipInfo == bEnable) return;
    pThis->m_bEnableUpdateTooltipInfo = bEnable;
    if (bEnable) rs::VSlot<void (MS_ABI*)(void*)>(pThis,0x368)(pThis);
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

// Retail mfc140u RVA 0x10260.
// Symbol: ?FindByData@CMFCRibbonBaseElement@@UEAAPEAV1@_K@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonBaseElement__UEAAPEAV1__K_Z(
    CMFCRibbonBaseElement* pThis, unsigned long long dwData)
{
    return pThis->m_dwData == dwData ? pThis : nullptr;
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

// Retail mfc140u RVA 0x10270.
// Symbol: ?FindByOriginal@CMFCRibbonBaseElement@@UEAAPEAV1@PEAV1@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByOriginal_CMFCRibbonBaseElement__UEAAPEAV1_PEAV1__Z(
    CMFCRibbonBaseElement* pThis, CMFCRibbonBaseElement* pOriginal)
{
    return pThis->m_pOriginal == pOriginal ? pThis : nullptr;
}
// Retail mfc140u RVA 0x11a90.
// Symbol: ?GetDropDownImageWidth@CMFCRibbonBaseElement@@MEBAHXZ
extern "C" int MS_ABI impl__GetDropDownImageWidth_CMFCRibbonBaseElement__MEBAHXZ(
    const CMFCRibbonBaseElement* pThis)
{
    CSize glyph; impl__Size_CMenuImages__SA_AVCSize__XZ(&glyph); return glyph.cx;
}

// Retail mfc140u RVA 0x102b0.
// Symbol: ?GetDroppedDown@CMFCRibbonBaseElement@@UEAAPEAV1@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonBaseElement__UEAAPEAV1_XZ(CMFCRibbonBaseElement* pThis)
{
    return rs::VSlot<BOOL (MS_ABI*)(void*)>(pThis,0x1d8)(pThis) ? pThis : nullptr;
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
    if ((openmfc::ribbon_side::IsOwnObject(pThis)?pThis->GetID():openmfc::ribbon::Field<UINT>(pThis,0x118)) == uiCmd) {
        arElements.Add(pThis);
    }
}

// Retail mfc140u RVA 0x10310.
// Symbol: ?GetFocused@CMFCRibbonBaseElement@@UEAAPEAV1@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonBaseElement__UEAAPEAV1_XZ(
    CMFCRibbonBaseElement* pThis)
{
    return rs::VSlot<BOOL (MS_ABI*)(void*)>(pThis,0x1b8)(pThis) ? pThis : nullptr;
}

// Retail mfc140u RVA 0x102e0.
// Symbol: ?GetHighlighted@CMFCRibbonBaseElement@@UEAAPEAV1@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetHighlighted_CMFCRibbonBaseElement__UEAAPEAV1_XZ(
    CMFCRibbonBaseElement* pThis)
{
    return rs::VSlot<BOOL (MS_ABI*)(void*)>(pThis,0x1b0)(pThis) ? pThis : nullptr;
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

// Retail mfc140u RVA 0xff80.
// Symbol: ?SetKeys@CMFCRibbonBaseElement@@UEAAXPEB_W0@Z
extern "C" void MS_ABI impl__SetKeys_CMFCRibbonBaseElement__UEAAXPEB_W0_Z(
    CMFCRibbonBaseElement* pThis, const wchar_t* lpszKeys, const wchar_t* lpszKeysExt)
{
    pThis->m_strKeys = lpszKeys ? lpszKeys : L""; pThis->m_strMenuKeys = lpszKeysExt ? lpszKeysExt : L"";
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

// Retail mfc140u RVA 0x10470.
// Symbol: ?SetParentMenu@CMFCRibbonBaseElement@@UEAAXPEAVCMFCRibbonPanelMenuBar@@@Z
extern "C" void MS_ABI impl__SetParentMenu_CMFCRibbonBaseElement__UEAAXPEAVCMFCRibbonPanelMenuBar___Z(
    CMFCRibbonBaseElement* pThis, CMFCRibbonPanelMenuBar* pParentMenu)
{
    pThis->m_pParentMenu = pParentMenu;
}

// Retail mfc140u RVA 0xfff0.
// Symbol: ?SetTextAlwaysOnRight@CMFCRibbonBaseElement@@UEAAXH@Z
extern "C" void MS_ABI impl__SetTextAlwaysOnRight_CMFCRibbonBaseElement__UEAAXH_Z(
    CMFCRibbonBaseElement* pThis, int bSet)
{
    pThis->m_bTextAlwaysOnRight = bSet;
}
// CMFCRibbonBaseElement::StretchToWholeRow(CDC*, int) -- retail calls the
// virtual IsStretchToWholeRow (vtable+0x320), rejects when the flags at
// +0x12c/+0x130 are set, and on success adds the argument to the rect edge at
// +0xcc and stores the result into +0xd4, returning TRUE.  None of that state
// or the virtual slot is modeled.
// TODO(clean-room): transcribed partially -- element geometry and stretch
// state are not modeled.
// Symbol: ?StretchToWholeRow@CMFCRibbonBaseElement@@UEAAHPEAVCDC@@H@Z
extern "C" int MS_ABI impl__StretchToWholeRow_CMFCRibbonBaseElement__UEAAHPEAVCDC__H_Z(
    CMFCRibbonBaseElement* pThis, CDC* /*pDC*/, int /*nHighlighted*/)
{
    if (!pThis) return FALSE;
    return FALSE;
}
// CMFCRibbonBaseElement::UpdateTooltipInfo() -- retail, when the flag at
// +0x174 is set and the ID at +0x118 passes the command range guard, looks
// the tooltip up in the global tooltip-manager and rewrites the description
// CStrings at +0xb8/+0xc0.  The flag, the manager and the strings are not
// modeled.
// TODO(clean-room): transcribed partially -- tooltip state is not modeled.
// Symbol: ?UpdateTooltipInfo@CMFCRibbonBaseElement@@UEAAXXZ
extern "C" void MS_ABI impl__UpdateTooltipInfo_CMFCRibbonBaseElement__UEAAXXZ(
    CMFCRibbonBaseElement* pThis)
{
    if (!pThis) return;
}
// CMFCRibbonBaseElement::accDoDefaultAction(VARIANT) -- retail invokes the
// virtual at vtable+0x2c8 (result discarded) and always returns S_OK.  The
// virtual is not modeled; S_OK is the retail return value on every path.
// Symbol: ?accDoDefaultAction@CMFCRibbonBaseElement@@UEAAJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accDoDefaultAction_CMFCRibbonBaseElement__UEAAJUtagVARIANT___Z(
    CMFCRibbonBaseElement* pThis, VARIANT /*varChild*/)
{
    if (!pThis) return S_OK;
    return S_OK;
}
// CMFCRibbonBaseElement::accHitTest(long, long, VARIANT*) -- retail rejects a
// NULL output with E_INVALIDARG, then hit-tests through the parent bar at
// +0xd8 and its accessibility object (+0x40); without a parent it leaves the
// output VARIANT untouched and returns S_OK.  The parent state is not
// modeled, so the no-parent path is taken.
// TODO(clean-room): transcribed partially -- the parent-bar accessibility
// object is not modeled.
// Symbol: ?accHitTest@CMFCRibbonBaseElement@@UEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CMFCRibbonBaseElement__UEAAJJJPEAUtagVARIANT___Z(
    CMFCRibbonBaseElement* pThis, long /*x*/, long /*y*/, VARIANT* pVarOut)
{
    if (!pThis) return S_OK;
    if (!pVarOut) return E_INVALIDARG;
    return S_OK;
}
// CMFCRibbonBaseElement::accLocation(long*, long*, long*, long*, VARIANT) --
// retail rejects NULL output pointers with E_INVALIDARG and returns S_FALSE
// for non-VT_I4 children and negative child IDs. CHILDID_SELF uses the rect
// at +0xc8 and may transform it through the parent accessibility object;
// positive child IDs use a virtual child-rect path (vtable+0x160). This
// placeholder returns S_FALSE for every non-self child and zeroes the self
// outputs because neither geometry nor accessibility state is modeled.
// TODO(clean-room): child IDs and the element/parent accessibility geometry
// paths are not modeled; the child-ID behavior above is intentionally absent.
// Symbol: ?accLocation@CMFCRibbonBaseElement@@UEAAJPEAJ000UtagVARIANT@@@Z
extern "C" long MS_ABI impl__accLocation_CMFCRibbonBaseElement__UEAAJPEAJ000UtagVARIANT___Z(
    CMFCRibbonBaseElement* pThis, long* pxLeft, long* pyTop, long* pcxWidth,
    long* pcyHeight, VARIANT varChild)
{
    if (!pThis) return E_INVALIDARG;
    if (!pxLeft || !pyTop || !pcxWidth || !pcyHeight) return E_INVALIDARG;
    if (varChild.vt != 3 /*VT_I4*/) return S_FALSE;
    if (varChild.lVal != 0 /*CHILDID_SELF*/) return S_FALSE;
    *pxLeft = 0;
    *pyTop = 0;
    *pcxWidth = 0;
    *pcyHeight = 0;
    return S_OK;
}
// CMFCRibbonBaseElement::accNavigate(long, VARIANT, VARIANT*) -- retail
// returns S_FALSE when the accessibility-mode flag at +0x17c is clear;
// otherwise it validates the start VARIANT and walks parent panel-menu-bar
// navigation (+0xf0). The local placeholder always returns S_FALSE after its
// own pointer checks; the unmodeled flag is not known to be clear.
// TODO(clean-room): the enabled accessibility-navigation path is not modeled.
// Symbol: ?accNavigate@CMFCRibbonBaseElement@@UEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonBaseElement__UEAAJJUtagVARIANT__PEAU2__Z(
    CMFCRibbonBaseElement* pThis, long /*navDir*/, VARIANT /*varStart*/, VARIANT* pvarEnd)
{
    if (!pThis) return S_FALSE;
    if (!pvarEnd) return E_INVALIDARG;
    return S_FALSE;
}
// CMFCRibbonBaseElement::get_accParent(IDispatch**) -- retail rejects a NULL
// output with E_INVALIDARG, clears the output, and returns S_FALSE when the
// accessibility-mode flag at +0x17c is clear. When set it resolves the parent
// bar's (+0xd8) accessibility object. The placeholder always takes the
// disabled-mode fallback; the unmodeled flag is not known to be clear.
// TODO(clean-room): the enabled parent-bar accessibility path is not modeled.
// Symbol: ?get_accParent@CMFCRibbonBaseElement@@UEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCRibbonBaseElement__UEAAJPEAPEAUIDispatch___Z(
    CMFCRibbonBaseElement* pThis, IDispatch** ppdispParent)
{
    if (!pThis) return E_INVALIDARG;
    if (!ppdispParent) return E_INVALIDARG;
    *ppdispParent = nullptr;
    return S_FALSE;
}
// Retail base constructor/destructor: RVAs 0xfb30 / 0xfd10.
extern "C" void* MS_ABI impl___0CMFCBaseAccessibleObject__QEAA_XZ(void*);
extern "C" void MS_ABI impl___1CMFCBaseAccessibleObject__UEAA_XZ(void*);
CMFCRibbonBaseElement::CMFCRibbonBaseElement() {
    m_nRow = -1;
    m_bIsVisible = m_bDrawDefaultIcon = m_bEnableUpdateTooltipInfo = m_bEnableTooltipInfoShortcut = TRUE;
    OpenMfcInstallRetailVft_CMFCRibbonBaseElement(this);
}
CMFCRibbonBaseElement::~CMFCRibbonBaseElement() {
    OpenMfcInstallRetailVft_CMFCRibbonBaseElement(this);
    if (m_pPopupMenu) {
        auto*& owner = *reinterpret_cast<CMFCRibbonBaseElement**>(reinterpret_cast<char*>(m_pPopupMenu) + 0x19b8);
        if (owner != this) AfxThrowInvalidArgException();
        owner = nullptr;
        impl__ClosePopupMenu_CMFCRibbonBaseElement__UEAAXXZ(this);
    }
}
void CMFCRibbonBaseElement::SetOriginal(CMFCRibbonBaseElement* original) {
    while (original && original->m_pOriginal) original = original->m_pOriginal;
    m_pOriginal = original;
}
CMFCRibbonBaseElement* CMFCRibbonBaseElement::GetOriginal() const { return m_pOriginal; }
void CMFCRibbonBaseElement::SetParentCategory(CMFCRibbonCategory* category) { m_pParent = category; }
void CMFCRibbonBaseElement::SetParentRibbonBar(CMFCRibbonBar* bar) { m_pRibbonBar = bar; }
CMFCRibbonCategory* CMFCRibbonBaseElement::GetParentCategory() const { return m_pParent; }
CMFCRibbonBar* CMFCRibbonBaseElement::GetTopLevelRibbonBar() const {
    if (m_pRibbonBar) return m_pRibbonBar;
    if (m_pParent) { auto* bar=m_pParent->GetParentRibbonBar(); if (bar) return bar; }
    return m_pParentMenu ? impl__GetTopLevelRibbonBar_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBar__XZ(m_pParentMenu) : nullptr;
}

CSize CMFCRibbonBaseElement::GetImageSize(RibbonImageType) const { return CSize(0, 0); }
void CMFCRibbonBaseElement::DrawImage(CDC*, RibbonImageType, CRect) {}

UINT CMFCRibbonBaseElement::GetID() const { return m_nID; }
void CMFCRibbonBaseElement::SetID(UINT nID) { m_nID = nID; }
CString CMFCRibbonBaseElement::GetText() const { return m_strText; }
void CMFCRibbonBaseElement::SetText(const wchar_t* text) {
    m_strText = text ? text : L"";
    int newline = m_strText.Find(L'\n');
    if (newline >= 0) { m_strKeys = m_strText.Mid(newline+1); m_strText = m_strText.Left(newline); }
    m_strText.TrimLeft(); m_strText.TrimRight();
}
// Retail mfc140u RVA 0x11690.
// Symbol: ?GetKeyTipSize@CMFCRibbonBaseElement@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetKeyTipSize_CMFCRibbonBaseElement__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonBaseElement* pThis, CSize* pRet, CDC* pDC)
{
    // Retail 0x11690; menu mnemonic derivation updates the stored keys.
    pThis->m_strKeys=RibbonMenuKeys(pThis);
    *pRet=CSize(0,0);
    if (!pThis->m_strKeys.IsEmpty()) {
        SIZE minimum{},text{};
        ::GetTextExtentPoint32W(pDC->m_hAttribDC,L"O",1,&minimum);
        ::GetTextExtentPoint32W(pDC->m_hAttribDC,pThis->m_strKeys,pThis->m_strKeys.GetLength(),&text);
        *pRet=CSize((std::max)(minimum.cx,text.cx)+10,(std::max)(minimum.cy,text.cy)+2);
    }
    return pRet;
}

// Retail RVA 0x104d0 (mfc140u) follows +0xf8 / +0xe0 parent links and reads
// nested panel fields at +0x1560/+0x1580; those fields are not modeled here.
// Symbol: ?GetParentPanel@CMFCRibbonBaseElement@@UEBAPEAVCMFCRibbonPanel@@XZ
extern "C" CMFCRibbonPanel* MS_ABI impl__GetParentPanel_CMFCRibbonBaseElement__UEBAPEAVCMFCRibbonPanel__XZ(
    const CMFCRibbonBaseElement* pThis)
{
    return nullptr;
}

// Retail mfc140u RVA 0x104a0.
// Symbol: ?GetParentWnd@CMFCRibbonBaseElement@@UEBAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(
    const CMFCRibbonBaseElement* pThis)
{
    if (pThis->m_pRibbonBar) return pThis->m_pRibbonBar;
    if (pThis->m_pParentMenu) return reinterpret_cast<CWnd*>(pThis->m_pParentMenu);
    return pThis->m_pParent ? pThis->m_pParent->GetParentRibbonBar() : nullptr;
}

// Retail mfc140u RVA 0x10280.
// Symbol: ?GetPressed@CMFCRibbonBaseElement@@UEAAPEAV1@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetPressed_CMFCRibbonBaseElement__UEAAPEAV1_XZ(
    CMFCRibbonBaseElement* pThis)
{
    return rs::VSlot<BOOL (MS_ABI*)(void*)>(pThis,0x1c0)(pThis) ? pThis : nullptr;
}

// Retail mfc140u RVA 0x10140.
// Symbol: ?GetTopLevelRibbonBar@CMFCRibbonBaseElement@@QEBAPEAVCMFCRibbonBar@@XZ
extern "C" CMFCRibbonBar* MS_ABI impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(
    const CMFCRibbonBaseElement* element)
{
    return element ? element->GetTopLevelRibbonBar() : nullptr;
}

// Retail mfc140u RVA 0x11b70.
// Symbol: ?GetVisibleElements@CMFCRibbonBaseElement@@UEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetVisibleElements_CMFCRibbonBaseElement__UEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonBaseElement* pThis,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements)
{
    if (!pThis->m_rect.IsRectEmpty()) arElements.Add(pThis);
}

// The ANSI twin's body at RVA 0x10190 (mfc140) is `mov rcx, rax; ret`;
// the retail implementation simply returns this, independent of the CPoint.
// Symbol: ?HitTest@CMFCRibbonBaseElement@@UEAAPEAV1@VCPoint@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonBaseElement__UEAAPEAV1_VCPoint___Z(
    CMFCRibbonBaseElement* pThis, long long /*point*/)
{
    return pThis;
}

// Retail RVA 0x10520 (mfc140u) follows +0xf8 to +0x1560 and returns that
// object's +0xb8 mode value; this parent-menu state is not modeled.
// Symbol: ?IsMenuMode@CMFCRibbonBaseElement@@QEBAHXZ
extern "C" int MS_ABI impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(
    const CMFCRibbonBaseElement* pThis)
{
    return RibbonMenuMode(pThis);
}

// Retail mfc140u RVA 0x10ab0.
// Symbol: ?NotifyCommand@CMFCRibbonBaseElement@@QEAAHH@Z
extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(
    CMFCRibbonBaseElement* pThis, int bWithDelay)
{
    // Retail 0x10ab0. Clear each QAT clone before following the original chain.
    auto* element=pThis;
    while (element->m_pOriginal) {
        if (element->m_bQuickAccessMode && (element->m_bIsHighlighted || element->m_bIsPressed || element->m_bIsFocused)) {
            element->m_bIsFocused=element->m_bIsPressed=element->m_bIsHighlighted=FALSE; rs::CallRedraw(element);
        }
        element=element->m_pOriginal;
    }
    UINT id=rs::VSlot<UINT (MS_ABI*)(void*)>(element,0x2a0)(element);
    if (id==0 || id==UINT(-1)) return FALSE;
    HWND owner=RibbonOwnerWindow(element); if (!owner) return FALSE;
    element->m_bIsFocused=element->m_bIsPressed=element->m_bIsHighlighted=FALSE; rs::CallRedraw(element);
    HWND target=owner; UINT message=WM_COMMAND; WPARAM command=id;
    if (id==0xff00 && ::IsWindow(reinterpret_cast<HWND>(element->m_dwData))) {
        auto* bar=element->GetTopLevelRibbonBar();
        auto* frame=bar ? impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(bar) : nullptr;
        if (frame && frame->IsKindOf(impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
            WINDOWPLACEMENT place{}; place.length=sizeof(place); HWND child=reinterpret_cast<HWND>(element->m_dwData);
            ::GetWindowPlacement(child,&place); if (place.showCmd==SW_SHOWMINIMIZED) ::ShowWindow(child,SW_RESTORE);
            target=RibbonField<HWND>(frame,0x1d8); message=WM_MDIACTIVATE; command=WPARAM(child);
        }
    }
    if (bWithDelay) ::PostMessageW(target,message,command,0); else ::SendMessageW(target,message,command,0);
    return TRUE;
}

// The exact decorated symbol was not resolved in either the mfc140u or ANSI
// symbol map, so its body could not be verified and this remains a stub.
// Symbol: ?NotifyControlCommand@CMFCRibbonBaseElement@@MEAAHHH_K_J@Z
extern "C" int MS_ABI impl__NotifyControlCommand_CMFCRibbonBaseElement__MEAAHHH_K_J_Z(
    CMFCRibbonBaseElement* pThis, int /*bAccelerator*/, int /*nNotifyCode*/,
    WPARAM /*wParam*/, LPARAM /*lParam*/)
{
    return 0;
}

// Retail mfc140u RVA 0x11ab0.
// Symbol: ?NotifyHighlightListItem@CMFCRibbonBaseElement@@UEAAXH@Z
extern "C" void MS_ABI impl__NotifyHighlightListItem_CMFCRibbonBaseElement__UEAAXH_Z(
    CMFCRibbonBaseElement* pThis, int nIndex)
{
    if (HWND owner=RibbonOwnerWindow(pThis)) ::SendMessageW(owner,impl__AFX_WM_ON_HIGHLIGHT_RIBBON_LIST_ITEM__3IA,WPARAM(INT_PTR(nIndex)),LPARAM(pThis));
}

// Retail mfc140u RVA 0x115e0.
// Symbol: ?OnAccDefaultAction@CMFCRibbonBaseElement@@UEAAXXZ
extern "C" void MS_ABI impl__OnAccDefaultAction_CMFCRibbonBaseElement__UEAAXXZ(
    CMFCRibbonBaseElement* pThis)
{
    impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(pThis,TRUE);
}

// Retail RVA 0x11180 (mfc140u) calls CMFCRibbonQuickAccessToolBar::Add at
// RVA 0x122fe0 (mfc140u), then returns TRUE. OpenMFC's Add thunk accepts both
// pointer arguments but is itself a no-op placeholder, so the call is retained
// while the actual QAT insertion remains unavailable.
// Symbol: ?OnAddToQAToolbar@CMFCRibbonBaseElement@@UEAAHAEAVCMFCRibbonQuickAccessToolBar@@@Z
extern "C" int MS_ABI impl__OnAddToQAToolbar_CMFCRibbonBaseElement__UEAAHAEAVCMFCRibbonQuickAccessToolBar___Z(
    CMFCRibbonBaseElement* pThis, CMFCRibbonQuickAccessToolBar& qat)
{
    impl__Add_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(&qat, pThis);
    return TRUE;
}

// Retail mfc140u RVA 0x10a80.
// Symbol: ?OnAfterChangeRect@CMFCRibbonBaseElement@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonBaseElement__UEAAXPEAVCDC___Z(
    CMFCRibbonBaseElement* pThis, CDC* /*pDC*/)
{
    if (pThis->m_strToolTip.IsEmpty()) rs::VSlot<void (MS_ABI*)(void*)>(pThis,0x368)(pThis);
}

// Retail RVA 0x115f0 (mfc140u) reads the key-tip CString at +0xa8 and builds
// drawing state from it before invoking the visual manager.
// Symbol: ?OnDrawKeyTip@CMFCRibbonBaseElement@@UEAAXPEAVCDC@@AEBVCRect@@H@Z
extern "C" void MS_ABI impl__OnDrawKeyTip_CMFCRibbonBaseElement__UEAAXPEAVCDC__AEBVCRect__H_Z(CMFCRibbonBaseElement* pThis,CDC* pDC,const CRect& rect,int bIsMenu) {
    // Retail 0x115f0.
    using namespace openmfc::ribbon;
    if(IsCompactElement(pThis)||Field<CString>(pThis,0xa8).IsEmpty()) return;
    const auto& text=Field<CString>(pThis,bIsMenu?0xb0:0xa8);auto* manager=CMFCVisualManager::GetInstance();
    if(IsCompactElement(manager)) impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(manager,pDC,pThis,rect,text);
    else {
      // Retail passes an owned CString temporary by hidden pointer; the
      // visual-manager callee destroys that by-value argument.
      alignas(CString) unsigned char argument[sizeof(CString)];new(argument) CString(text);
      Call<void>(manager,0x578,pDC,pThis,rect,reinterpret_cast<CString*>(argument));
    }
}

// Retail mfc140u RVA 0x10f60.
// Symbol: ?OnDrawOnList@CMFCRibbonBaseElement@@UEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonBaseElement__UEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    CMFCRibbonBaseElement* pThis, CDC* pDC, CString strText,
    int nTextOffset, CRect rect, int bIsSelected,
    int bHighlighted)
{
    // Retail 0x10f60. CString is an ABI-transferred value, destroyed by this signature.
    (void)bIsSelected; (void)bHighlighted;
    BOOL disabled=pThis->m_bIsDisabled; pThis->m_bIsDisabled=FALSE;
    if (pThis->m_bDrawDefaultIcon) {
        CRect image=rect; image.right=image.left+nTextOffset;
        auto* vm=CMFCVisualManager::GetInstance();
        if (vm) rs::VSlot<void (MS_ABI*)(void*,CDC*,const CRect*,BOOL,BOOL,BOOL)>(vm,0x4e0)(vm,pDC,&image,FALSE,FALSE,FALSE);
    }
    rect.left+=nTextOffset; rect.InflateRect(-3,0);
    rs::VSlot<int (MS_ABI*)(void*,const wchar_t*,int,CRect*,UINT)>(pDC,0xe0)(pDC,strText,strText.GetLength(),&rect,0x824);
    pThis->m_bIsDisabled=disabled;
}

// The ANSI twin's body at RVA 0x11870 (mfc140) tests the rect at +0xc8,
// state at +0x148, and then follows ribbon/menu virtual callback paths. That
// state is not modeled, so this remains a stub.
// Symbol: ?OnKey@CMFCRibbonBaseElement@@UEAAHH@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonBaseElement__UEAAHH_Z(
    CMFCRibbonBaseElement* pThis, int /*bIsMenuKey*/)
{
    return 0;
}

// Retail mfc140u RVA 0x10000.
// Symbol: ?OnLButtonDown@CMFCRibbonBaseElement@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(
    CMFCRibbonBaseElement* pThis, long long /*point*/)
{
    auto* panel=rs::VSlot<CMFCRibbonPanel* (MS_ABI*)(void*)>(pThis,0x270)(pThis);
    if(panel) if(auto* dropped=impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(panel)) rs::CallClosePopupMenu(dropped);
    if(!pThis->m_pParentMenu) {
        if(pThis->m_pRibbonBar) if(auto* dropped=rs::VSlot<CMFCRibbonBaseElement* (MS_ABI*)(void*)>(pThis->m_pRibbonBar,0x678)(pThis->m_pRibbonBar)) rs::CallClosePopupMenu(dropped);
        if(pThis->m_pParent) if(auto* dropped=impl__GetDroppedDown_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(pThis->m_pParent)) rs::CallClosePopupMenu(dropped);
    }

}

// Retail mfc140u RVA 0x11b10.
// Symbol: ?OnShowPopupMenu@CMFCRibbonBaseElement@@UEAAXXZ
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonBaseElement__UEAAXXZ(
    CMFCRibbonBaseElement* pThis)
{
    if (HWND owner=RibbonOwnerWindow(pThis); owner && !pThis->m_bOnBeforeShowItemMenuIsSent) {
        pThis->m_bOnBeforeShowItemMenuIsSent=TRUE;
        ::SendMessageW(owner,impl__AFX_WM_ON_BEFORE_SHOW_RIBBON_ITEM_MENU__3IA,0,LPARAM(pThis));
    }
}

// Retail mfc140u RVA 0x100c0.
// Symbol: ?OnUpdateCmdUI@CMFCRibbonBaseElement@@MEAAXPEAVCMFCRibbonCmdUI@@PEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonBaseElement__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
    CMFCRibbonBaseElement* pThis, CMFCRibbonCmdUI* pCmdUI,
    CFrameWnd* pTarget, int bDisableIfNoHandler)
{
    if (!pCmdUI) AfxThrowInvalidArgException();
    UINT id=pThis->m_nID;
    if (!id || (id>=0xf000 && id<=0xf1ef) || id>=0xff00) return;
    RibbonField<CMFCRibbonBaseElement*>(pCmdUI,0x40)=pThis;
    reinterpret_cast<CCmdUI*>(pCmdUI)->m_nID=id;
    impl__DoUpdate_CCmdUI__QEAAHPEAVCCmdTarget__H_Z(reinterpret_cast<CCmdUI*>(pCmdUI),pTarget,bDisableIfNoHandler);
    RibbonField<CMFCRibbonBaseElement*>(pCmdUI,0x40)=nullptr;
}

// Retail mfc140u RVA 0x10c90.
// Symbol: ?PostMenuCommand@CMFCRibbonBaseElement@@QEAAXI@Z
extern "C" void MS_ABI impl__PostMenuCommand_CMFCRibbonBaseElement__QEAAXI_Z(
    CMFCRibbonBaseElement* pThis, unsigned int /*uiCmdId*/)
{
    pThis->m_bIsDroppedDown=FALSE; rs::CallRedraw(pThis);
    if (pThis->m_pParentMenu) ::SendMessageW(::GetParent(reinterpret_cast<CWnd*>(pThis->m_pParentMenu)->m_hWnd),WM_CLOSE,0,0);
}

// Retail mfc140u RVA 0x10550.
// Symbol: ?Redraw@CMFCRibbonBaseElement@@UEAAXXZ
extern "C" void MS_ABI impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(
    CMFCRibbonBaseElement* pThis)
{
    if (pThis->m_rect.IsRectEmpty()) return;
    HWND hwnd=pThis->m_pParentMenu ? reinterpret_cast<CWnd*>(pThis->m_pParentMenu)->m_hWnd : nullptr;
    if (!hwnd) {
        auto* wnd=rs::VSlot<CWnd* (MS_ABI*)(void*)>(pThis,0x158)(pThis); hwnd=wnd ? wnd->m_hWnd : nullptr;
    }
    if (hwnd) ::RedrawWindow(hwnd,pThis->m_rect,nullptr,0x105);
}

// The exact decorated symbol was not resolved in either the mfc140u or ANSI
// symbol map, so its body could not be verified and this remains a stub.
// Symbol: ?ReplaceByID@CMFCRibbonBaseElement@@MEAAHIPEAV1@@Z
extern "C" int MS_ABI impl__ReplaceByID_CMFCRibbonBaseElement__MEAAHIPEAV1__Z(
    CMFCRibbonBaseElement* pThis, unsigned int /*uiCmdID*/,
    CMFCRibbonBaseElement* /*pElem*/)
{
    return 0;
}

// Retail mfc140u RVA 0x11200.
// Symbol: ?SetACCData@CMFCRibbonBaseElement@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement* pThis, CWnd* pParent,
    CAccessibilityData& data)
{
    // Retail 0x11200.
    data=CAccessibilityData();
    data.m_strAccName=pThis->m_strText.IsEmpty() ? pThis->m_strToolTip : pThis->m_strText;
    data.m_strAccName.Remove(L'&'); data.m_strAccName.TrimLeft(); data.m_strAccName.TrimRight();
    BOOL menu=RibbonMenuMode(pThis);
    data.m_nAccRole=menu ? ROLE_SYSTEM_MENUITEM : ROLE_SYSTEM_PUSHBUTTON;
    data.m_strDescription=pThis->m_strDescription; data.m_nAccHit=1;
    data.m_strAccDefAction=menu ? L"Execute" : L"Press"; data.m_bAccState=STATE_SYSTEM_FOCUSABLE;
    if (rs::VSlot<BOOL (MS_ABI*)(void*)>(pThis,0x1d0)(pThis)) data.m_bAccState|=STATE_SYSTEM_CHECKED;
    if (rs::VSlot<BOOL (MS_ABI*)(void*)>(pThis,0x1c8)(pThis)) data.m_bAccState|=STATE_SYSTEM_UNAVAILABLE;
    if (rs::VSlot<BOOL (MS_ABI*)(void*)>(pThis,0x1c0)(pThis) || (menu && rs::VSlot<BOOL (MS_ABI*)(void*)>(pThis,0x1b0)(pThis))) data.m_bAccState|=STATE_SYSTEM_PRESSED;
    data.m_rectAccLocation=pThis->m_rect;
    if (pParent && pParent->m_hWnd) ::MapWindowPoints(pParent->m_hWnd,nullptr,reinterpret_cast<POINT*>(&data.m_rectAccLocation),2);
    if (rs::VSlot<BOOL (MS_ABI*)(void*)>(pThis,0x240)(pThis)) {
        data.m_strAccName=pThis->m_strText.IsEmpty() ? L"Separator" : pThis->m_strText.GetString();
        data.m_nAccRole=ROLE_SYSTEM_SEPARATOR; data.m_bAccState=0; data.m_strAccDefAction.Empty();
    } else {
        CString keys=RibbonMenuKeys(pThis);
        if (!keys.IsEmpty()) {
            data.m_strAccKeys=L"Alt, ";
            if (pThis->m_pParent) { data.m_strAccKeys+=RibbonField<CString>(pThis->m_pParent,0x180); data.m_strAccKeys+=L", "; }
            data.m_strAccKeys+=keys;
        }
    }
    return TRUE;
}

// Retail mfc140u RVA 0x10180.
// Symbol: ?SetDroppedDown@CMFCRibbonBaseElement@@IEAAXPEAVCMFCPopupMenu@@@Z
extern "C" void MS_ABI impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(
    CMFCRibbonBaseElement* pThis, CMFCPopupMenu* pPopupMenu)
{
    pThis->m_pPopupMenu=pPopupMenu;
    if (pPopupMenu) RibbonField<CMFCRibbonBaseElement*>(pPopupMenu,0x19b8)=pThis;
    else rs::VSlot<void (MS_ABI*)(void*,int)>(pThis,0x410)(pThis,-1);
    BOOL previous=pThis->m_bIsDroppedDown;
    pThis->m_bIsDroppedDown=pPopupMenu!=nullptr;
    if (!pPopupMenu) pThis->m_bIsPressed=pThis->m_bIsHighlighted=FALSE;
    if (previous!=pThis->m_bIsDroppedDown) rs::CallRedraw(pThis);
    if (!pPopupMenu && pThis->m_pParentMenu && reinterpret_cast<CWnd*>(pThis->m_pParentMenu)->m_hWnd)
        impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(reinterpret_cast<CWnd*>(pThis->m_pParentMenu)->m_hWnd));
    pThis->m_bOnBeforeShowItemMenuIsSent=FALSE;
}
