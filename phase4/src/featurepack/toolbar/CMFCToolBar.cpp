// CMFCToolBar — OpenMFC implementation.
// Sources: global_mfc-feature-3_impl.cpp, global_mfc-feature-4_impl.cpp, global_mfc-feature-5_impl.cpp, global_mfctoolbar_batch1.cpp, global_mfctoolbar_batch2.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/ViewMessageMap.h"
#include "detail/CMFCCustomizeButtonSupport.h"
#include "detail/CMFCToolBarButtonCustomizeSupport.h"
#include "detail/CMFCToolBarCmdUI.h"
#include "detail/FeaturePackDockSite.h"
#include "detail/CMFCCmdUsageCountSupport.h"
#include "detail/CMFCToolBarSupport.h"
#include "detail/MfcFeature5ImplSupport.h"
#include "detail/MfctoolbarBatch2Support.h"
#include "detail/MfccoreSupport.h"
#include "detail/SdkVirtual.h"
#include <oleacc.h>
#include "detail/ToolBarComboSupport.h"
#include "detail/SettingsStore.h"
#include "openmfc/afxstat_.h"

#include <algorithm>
#include <memory>

#include "openmfc/afxmfc.h"
#include "openmfc/afxstat_.h"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <new>
#include <utility>
#include <vector>
#include "detail/VirtualCall.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// Statics with storage in feature_static_data.cpp.
extern "C" std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" std::int32_t impl__m_bLargeIcons_CMFCToolBar__1HA;
extern "C" void*        impl__m_pLastHookedToolbar_CMFCToolBar__1PEAV1_EA;
extern "C" void*        impl__m_pSelToolbar_CMFCToolBar__1PEAV1_EA;

// Forward declarations of exported helpers defined in sibling shards.
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" void MS_ABI   impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(CWnd* pThis, CWnd* pOldWnd);
extern "C" void MS_ABI   impl__UpdateDialogControls_CWnd__QEAAXPEAVCCmdTarget__H_Z(
                             CWnd* pThis, CCmdTarget* pTarget, int bDisableIfNoHandler);
extern "C" int MS_ABI    impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(CWnd* pThis, MSG* pMsg);
extern "C" UINT impl__AFX_WM_UPDATETOOLTIPS__3IA;
extern "C" BOOL MS_ABI impl__OnUserToolTip_CMFCToolBar__UEBAHPEAVCMFCToolBarButton__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CMFCToolBar*, CMFCToolBarButton*, CString&);
extern "C" BOOL MS_ABI impl__FindDefaultAccelerator_CKeyboardManager__SAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd__H_Z(
    UINT, CString*, CFrameWnd*, BOOL);
extern "C" void MS_ABI impl__OnCancelMode_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis);
extern "C" void MS_ABI impl__OnChangeHot_CMFCToolBar__UEAAXH_Z(CMFCToolBar* pThis, int nHot);
extern "C" void MS_ABI impl__OnAfterButtonDelete_CMFCToolBar__MEAAXXZ(CMFCToolBar* pThis);

extern "C" void MS_ABI impl__AFXPlaySystemSound__YAXH_Z(int);
extern "C" BOOL MS_ABI impl__DropDownMenu_CMFCToolBar__IEAAHPEAVCMFCToolBarButton___Z(CMFCToolBar*, CMFCToolBarButton*);
extern "C" void* MS_ABI impl__AddRow_CDockSite__QEAAPEAVCDockingPanesRow__PEAU__POSITION__H_Z(void*, void*, int);
extern "C" void MS_ABI impl__RemovePane_CDockingPanesRow__UEAAXPEAVCPane___Z(void*, CPane*);
extern "C" void MS_ABI impl__AddPane_CDockingPanesRow__UEAAXPEAVCPane__W4AFX_DOCK_METHOD__PEBUtagRECT__H_Z(
    void*, CPane*, int, const RECT*, int);
extern "C" void MS_ABI impl__MovePane_CDockingPanesRow__QEAAXPEAVCPane__HAEAPEAX_Z(void*, CPane*, int, void**);

// Functions implemented in this file that are referenced by earlier functions.
extern "C" int MS_ABI impl__RemoveButton_CMFCToolBar__UEAAHH_Z(CMFCToolBar* pThis, int iIndex);
extern "C" void MS_ABI impl__RedrawCustomizeButton_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis);
extern "C" void MS_ABI impl__RebuildAccelerationKeys_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis);

// Exported helpers from sibling shards used by the accessibility / image /
// usage-count exports at the end of this file.
//   featurepack/toolbar/CMFCToolBarImages.cpp : Clear / CleanUp / CopyTo / GrayImages
//   featurepack/customize/CMFCCmdUsageCount.cpp : AddCmd
extern "C" void MS_ABI impl__Clear_CMFCToolBarImages__QEAAXXZ(CMFCToolBarImages* pThis);
extern "C" void MS_ABI impl__CleanUp_CMFCToolBarImages__SAXXZ();
extern "C" int  MS_ABI impl__CopyTo_CMFCToolBarImages__QEAAHAEAV1__Z(
                           CMFCToolBarImages* pThis, CMFCToolBarImages* pDst);
extern "C" int  MS_ABI impl__GrayImages_CMFCToolBarImages__QEAAHH_Z(
                           CMFCToolBarImages* pThis, int nLuminancePercentage);
extern "C" void MS_ABI impl__AddCmd_CMFCCmdUsageCount__QEAAXI_Z(void* pThis, unsigned int cmd);

// Class statics with storage in featurepack/toolbar/StaticData.cpp, written by
// AutoGrayInactiveImages (retail globals 0x1803be358 / 0x1803be34c).
extern "C" std::int32_t impl__m_bAutoGrayInactiveImages_CMFCToolBar__1HA;
extern "C" std::int32_t impl__m_nGrayImagePercentage_CMFCToolBar__1HA;

// CalcFixedLayout forwards to CalcLayout, which is defined after it.
extern "C" CSize* MS_ABI impl__CalcLayout_CMFCToolBar__MEAA_AVCSize__KH_Z(
                             CMFCToolBar* pThis, CSize* pRet, unsigned long dwMode, int nLength);

// ---------------------------------------------------------------------------
// Additional cross-reference declarations used by the exports at the end of
// this file.
//
// Class statics with storage in featurepack/toolbar/StaticData.cpp.
//   ?m_clrTextHot@CMFCToolBar@@1KA   is the retail global at 0x3aab54,
//   ?m_sizeMenuButton@ / ?m_sizeButton@ are defined further down in THIS file.
extern "C" std::uint32_t impl__m_clrTextHot_CMFCToolBar__1KA;

// ResetAll / Deactivate re-enter CMFCToolBar exports defined later in this file.
extern "C" int  MS_ABI impl__CanBeRestored_CMFCToolBar__UEBAHXZ(const CMFCToolBar* pThis);
extern "C" int  MS_ABI impl__RestoreOriginalState_CMFCToolBar__UEAAHXZ(CMFCToolBar* pThis);
extern "C" void MS_ABI impl__RestoreFocus_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis);

// CObList exports used by GetAllToolbars (definitions in
// core/collections/CObList.cpp).  The C++ methods CObList::AddTail/RemoveAll
// exist in the DLL only as those thunks from this translation unit's point of
// view, so they are called through the thunks -- see AGENTS.md §"impl__".
extern "C" void MS_ABI impl__RemoveAll_CObList__QEAAXXZ(CObList* pThis);

extern "C"
// symbols, and the callees concerned ignore their arguments anyway.
//   featurepack/toolbar/CMFCToolBarButton.cpp : OnChangeParentWnd (placeholder
//                                               list, empty stub), CreateFromOleData
//                                               (placeholder list, returns NULL)
//   featurepack/toolbar/RuntimeClasses.cpp    : GetThisClass@CMFCToolBarSystemMenuButton
//   featurepack/menu/CMFCPopupMenu.cpp        : GetParentToolBar (returns NULL today)
//   featurepack/docking/CBasePane.cpp         : IsDocked, GetParentMiniFrame
//   featurepack/docking/CPane.cpp             : OnLButtonDblClk (stub)
//   featurepack/docking/CPaneFrameWnd.cpp     : OnDockToRecentPos (no-op)
//   featurepack/visualmanager/Thunks.cpp      : OnDrawSeparator@CMFCVisualManager
//   core/frame/CFrameImpl.cpp                 : IsUserDefinedToolbar
//   core/window/Thunks.cpp                    : GetTopLevelFrame@CWnd
//   core/runtime/AFX_GLOBAL_DATA.cpp          : Initialize@AFX_GLOBAL_DATA (empty
//                                               stub with a placeholder list)
//   featurepack/CMFC_misc_stubs.cpp           : ?afxGlobalData@@ storage, a zeroed
//                                               720-byte block
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCToolBarButton__UEAAXPEAVCWnd___Z(
                           CMFCToolBarButton* pThis, CWnd* pWndParent);
extern "C" CMFCToolBarButton* MS_ABI
    impl__CreateFromOleData_CMFCToolBarButton__SAPEAV1_PEAVCOleDataObject___Z(COleDataObject* pDataObject);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarSystemMenuButton__SAPEAUCRuntimeClass__XZ();
extern "C" CMFCToolBar* MS_ABI impl__GetParentToolBar_CMFCPopupMenu__QEBAPEAVCMFCToolBar__XZ(const void* pThis);
extern "C" int  MS_ABI impl__IsDocked_CBasePane__UEBAHXZ(const CBasePane* pThis);
extern "C" void* MS_ABI impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z(
                            const CBasePane* pThis, int bNoAssert);
extern "C" void MS_ABI impl__OnLButtonDblClk_CPane__IEAAXIVCPoint___Z(
                           CPane* pThis, unsigned int nFlags, CPoint point);
extern "C" void MS_ABI impl__OnDockToRecentPos_CPaneFrameWnd__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnDrawSeparator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z(
                           CMFCVisualManager* pThis, CDC* pDC, CBasePane* pBar, CRect rect, int bHorz);
extern "C" int  MS_ABI impl__IsUserDefinedToolbar_CFrameImpl__IEBAHPEBVCMFCToolBar___Z(
                           const void* pImpl, const void* pToolBar);
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* pThis);
//   core/frame/CFrameWndEx.cpp / CMDIFrameWndEx.cpp : GetThisClass (RTTI descriptors)
//   core/runtime (CObject)                    : IsKindOf@CObject
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                          const CObject* pThis, const CRuntimeClass* pClass);
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];

// Exports defined later in this file that the bodies above them call.
extern "C" int  MS_ABI impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z(CMFCToolBar* pThis, CPoint point);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCToolBar__IEAAXIVCPoint___Z(
                           CMFCToolBar* pThis, unsigned int nFlags, CPoint point);
extern "C" DROPEFFECT MS_ABI impl__OnDragOver_CMFCToolBar__MEAAKPEAVCOleDataObject__KVCPoint___Z(
    CMFCToolBar*, COleDataObject*, DWORD, CPoint);
extern "C" int MS_ABI impl__GetRowHeight_CMFCToolBar__UEBAHXZ(const CMFCToolBar*);
extern "C" int  MS_ABI impl__FindDropIndex_CMFCToolBar__MEBAHVCPoint__AEAVCRect___Z(
                           const CMFCToolBar* pThis, CPoint point, CRect* pRect);
extern "C" int  MS_ABI impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z(
                           CMFCToolBar* pThis, CMFCToolBarButton* pButton, int iInsertAt);
extern "C" int  MS_ABI impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(
                           const CMFCToolBar* pThis, unsigned int nIDFind, int iIndexFirst);
extern "C" void MS_ABI impl__GetItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z(
                           const CMFCToolBar* pThis, int nIndex, RECT* lpRect);
extern "C" void MS_ABI impl__Deactivate_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis);
// Added for the DropDownMenu / GetDroppedDownMenu / handler bodies
// (toolbar/CMFCToolBarMenuButton.cpp, toolbar/RuntimeClasses.cpp, this file).
extern "C" int MS_ABI impl__OnClick_CMFCToolBarMenuButton__UEAAHPEAVCWnd__H_Z(
                          CMFCToolBarMenuButton* pThis, CWnd* pWnd, int bDelay);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarMenuButton__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__SetHot_CMFCToolBar__QEAAHPEAVCMFCToolBarButton___Z(
                          CMFCToolBar* pThis, CMFCToolBarButton* pButton);
namespace {
// Retail CMFCToolBarMenuButton::m_pPopupMenu (+0xc0, afxtoolbarmenubutton.h
// order; inside OpenMFC's zeroed _pad) and CWnd::m_hWnd (+0x40).
static_assert(offsetof(CWnd, m_hWnd) == 0x40, "CWnd::m_hWnd @0x40");
} // namespace

extern "C" void MS_ABI impl__OnCancelMode_CMFCToolBarMenuButton__UEAAXXZ(void* pButton);
extern "C" int  MS_ABI impl__InsertSeparator_CMFCToolBar__UEAAH_J_Z(CMFCToolBar* pThis, __int64 iInsertAt);
extern "C" int  MS_ABI impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(
                           const CMFCToolBar* pThis, const CMFCToolBarButton* pButton);
extern "C" void MS_ABI impl__AdjustLayout_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis);
namespace {
struct StaticCSize { long cx; long cy; };
}
extern "C" StaticCSize impl__m_sizeButton_CMFCToolBar__1VCSize__A;
extern "C" StaticCSize impl__m_sizeCurButton_CMFCToolBar__1VCSize__A;
extern "C" StaticCSize impl__m_sizeImage_CMFCToolBar__1VCSize__A;
extern "C" StaticCSize impl__m_sizeCurImage_CMFCToolBar__1VCSize__A;
extern "C" void MS_ABI impl__CalcInsideRect_CPane__QEBAXAEAVCRect__H_Z(const CPane*, RECT*, BOOL);
extern "C" int MS_ABI impl__OnSetDefaultButtonText_CMFCToolBar__UEAAHPEAVCMFCToolBarButton___Z(
    CMFCToolBar*, CMFCToolBarButton*);
extern "C" int MS_ABI impl__CalcMaxButtonHeight_CMFCToolBar__MEAAHXZ(CMFCToolBar*);
extern "C" void MS_ABI impl__UpdateTooltips_CMFCToolBar__IEAAXXZ(CMFCToolBar*);
namespace {
constexpr UINT kTbbsSeparator = 0x0001;   // TBBS_SEPARATOR (afxres.h: TBSTYLE_SEP)
// The live button list (mfccore.cpp side table; see InsertButton).
inline std::vector<CMFCToolBarButton*>& SideButtons(CMFCToolBar* pThis)
{
    return g_toolBarStates[pThis].buttons;
}
// Retail `delete pButton` (vslot 8, flag 1) for a button already unlinked
// from the list; the side table's ownership record is dropped with it.
void SyncToolbarButtonList(CMFCToolBar& toolbar) {
    toolbar.m_Buttons.RemoveAll();
    for (auto* button : SideButtons(&toolbar)) toolbar.m_Buttons.AddTail(button);
}

inline void DeleteSideButton(CMFCToolBar* pThis, CMFCToolBarButton* pButton)
{
    if (!pButton) return;
    auto& state = g_toolBarStates[pThis];
    if (state.customizeButton.get() == pButton) {
        state.customizeButton.reset();
        return;
    }
    if (!state.ownedButtons.erase(pButton)) return;
    if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            pButton, impl__GetThisClass_CMFCToolBarMenuButton__SAPEAUCRuntimeClass__XZ()))
        g_menuButtonStates.erase(reinterpret_cast<CMFCToolBarMenuButton*>(pButton));
    delete pButton;
}
inline void ButtonOnCancelMode(CMFCToolBarButton* pButton)
{
    if (pButton) pButton->OnCancelMode();
}
} // namespace

// Button vslot 0x40 (OnDraw) -- see ButtonOnDraw below.
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarMenuButtonsButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    void* pThis, CDC* pDC, const RECT* pRect, CMFCToolBarImages* pImages,
    int bHorz, int bCustomizeMode, int bHighlight, int bDrawBorder, int bGrayDisabledButtons);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarMenuButtonsButton__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarSystemMenuButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    void* pThis, CDC* pDC, const RECT* pRect, CMFCToolBarImages* pImages,
    int bHorz, int bCustomizeMode, int bHighlight, int bDrawBorder, int bGrayDisabledButtons);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarSystemMenuButton__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__OnDraw_CMFCShowAllButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    void* pThis, CDC* pDC, const RECT* pRect, CMFCToolBarImages* pImages,
    int bHorz, int bCustomizeMode, int bHighlight, int bDrawBorder, int bGrayDisabledButtons);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCShowAllButton__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__OnDraw_CMFCCustomizeButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    void* pThis, CDC* pDC, const RECT* pRect, CMFCToolBarImages* pImages,
    int bHorz, int bCustomizeMode, int bHighlight, int bDrawBorder, int bGrayDisabledButtons);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCCustomizeButton__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__OnDraw_CMFCDropDownToolbarButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    void* pThis, CDC* pDC, const RECT* pRect, CMFCToolBarImages* pImages,
    int bHorz, int bCustomizeMode, int bHighlight, int bDrawBorder, int bGrayDisabledButtons);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCDropDownToolbarButton__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarComboBoxButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    void* pThis, CDC* pDC, const RECT* pRect, CMFCToolBarImages* pImages,
    int bHorz, int bCustomizeMode, int bHighlight, int bDrawBorder, int bGrayDisabledButtons);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarComboBoxButton__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarEditBoxButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    void* pThis, CDC* pDC, const RECT* pRect, CMFCToolBarImages* pImages,
    int bHorz, int bCustomizeMode, int bHighlight, int bDrawBorder, int bGrayDisabledButtons);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarEditBoxButton__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__OnDraw_CMFCOutlookBarPaneButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    void* pThis, CDC* pDC, const RECT* pRect, CMFCToolBarImages* pImages,
    int bHorz, int bCustomizeMode, int bHighlight, int bDrawBorder, int bGrayDisabledButtons);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarPaneButton__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarMenuButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    void* pThis, CDC* pDC, const RECT* pRect, CMFCToolBarImages* pImages,
    int bHorz, int bCustomizeMode, int bHighlight, int bDrawBorder, int bGrayDisabledButtons);
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    void* pThis, CDC* pDC, const RECT* pRect, CMFCToolBarImages* pImages,
    int bHorz, int bCustomizeMode, int bHighlight, int bDrawBorder, int bGrayDisabledButtons);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarButton__SAPEAUCRuntimeClass__XZ();
extern "C" std::int32_t impl__m_bAltCustomizeMode_CMFCToolBar__1HA;   // 0x3be36c
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCDropDownFrame__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__Serialize_CBasePane__UEAAXAEAVCArchive___Z(CBasePane* pThis, CArchive& ar);
extern "C" void MS_ABI impl__Serialize_CObList__UEAAXAEAVCArchive___Z(CObList* pThis, CArchive& ar);
extern "C" void MS_ABI impl__SetWindowTextW_CWnd__QEAAXPEB_W_Z(CWnd* pThis, const wchar_t* lpszString);
extern "C" void MS_ABI impl__RemoveAllButtons_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis);
extern "C" void MS_ABI impl__AdjustLocations_CMFCToolBar__MEAAXXZ(CMFCToolBar* pThis);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIChildWndEx__SAPEAUCRuntimeClass__XZ();
namespace {
// Buttons defined by this DLL are painted through their exported bodies:
// retail's `pButton->OnDraw(...)` (vslot 0x40) is emulated: GetRuntimeClass
// (slot 0, safe under both ABIs) is matched, most-derived first, against the
// button classes that export an OnDraw override, and that export is called.
// A class without its own OnDraw export resolves to its nearest listed base,
// which is what the retail vtable would hold for it.
using ButtonOnDrawFn = void (MS_ABI*)(void*, CDC*, const RECT*, CMFCToolBarImages*,
                                      int, int, int, int, int);
inline void ButtonOnDraw(CMFCToolBarButton* pButton, CDC* pDC, const RECT* pRect,
                         CMFCToolBarImages* pImages, int bHorz, int bCustomizeMode,
                         int bHighlight, int bDrawBorder, int bGrayDisabledButtons)
{
    struct Entry { CRuntimeClass* (MS_ABI* cls)(); ButtonOnDrawFn fn; };
    static const Entry kTable[] = {
        { impl__GetThisClass_CMFCToolBarMenuButtonsButton__SAPEAUCRuntimeClass__XZ, impl__OnDraw_CMFCToolBarMenuButtonsButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z },
        { impl__GetThisClass_CMFCToolBarSystemMenuButton__SAPEAUCRuntimeClass__XZ, impl__OnDraw_CMFCToolBarSystemMenuButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z },
        { impl__GetThisClass_CMFCShowAllButton__SAPEAUCRuntimeClass__XZ, impl__OnDraw_CMFCShowAllButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z },
        { impl__GetThisClass_CMFCCustomizeButton__SAPEAUCRuntimeClass__XZ, impl__OnDraw_CMFCCustomizeButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z },
        { impl__GetThisClass_CMFCDropDownToolbarButton__SAPEAUCRuntimeClass__XZ, impl__OnDraw_CMFCDropDownToolbarButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z },
        { impl__GetThisClass_CMFCToolBarComboBoxButton__SAPEAUCRuntimeClass__XZ, impl__OnDraw_CMFCToolBarComboBoxButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z },
        { impl__GetThisClass_CMFCToolBarEditBoxButton__SAPEAUCRuntimeClass__XZ, impl__OnDraw_CMFCToolBarEditBoxButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z },
        { impl__GetThisClass_CMFCOutlookBarPaneButton__SAPEAUCRuntimeClass__XZ, impl__OnDraw_CMFCOutlookBarPaneButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z },
        { impl__GetThisClass_CMFCToolBarMenuButton__SAPEAUCRuntimeClass__XZ, impl__OnDraw_CMFCToolBarMenuButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z },
        { impl__GetThisClass_CMFCToolBarButton__SAPEAUCRuntimeClass__XZ, impl__OnDraw_CMFCToolBarButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z },
    };
    for (const Entry& e : kTable) {
        if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pButton, e.cls())) {
            e.fn(pButton, pDC, pRect, pImages, bHorz, bCustomizeMode, bHighlight,
                 bDrawBorder, bGrayDisabledButtons);
            return;
        }
    }
}
} // namespace

// AFX_GLOBAL_DATA is not declared in OpenMFC's headers; ?afxGlobalData@@ is a
// 720-byte block.  The four fields below are read at the byte offsets the retail
// bodies in this file use, so that they start returning real values the moment
// AFX_GLOBAL_DATA::Initialize / UpdateTextMetrics are implemented:
//   +0x000 int    : one-time init gate -- every retail reader does
//                   `if (!*(int*)&afxGlobalData) { Initialize(); *(int*) = 1; }`
//                   before touching the object (see GetMenuImageSize below)
//   +0x2a8 int    : text height for a horizontal bar; +0x2ac the vertical one.
//                   ?UpdateTextMetrics@AFX_GLOBAL_DATA@@IEAAXXZ (RVA 0x6b7a0,
//                   mfc140u) stores them at 0x6b818 / 0x6b851 as
//                   tmHeight + (tmHeight < 15 ? 2 : 5) of the fonts at +0x1a8
//                   and +0x208 respectively.
//   +0x2b8 double, +0x2c0 int : an image scale and its enable flag, read as
//                   `flag ? scale : 1.0` (GetMenuImageSize below).
namespace {
constexpr int kGlobalDataInitGate       = 0x000;
constexpr int kGlobalDataTextHeightHorz = 0x2a8;
constexpr int kGlobalDataTextHeightVert = 0x2ac;
constexpr int kGlobalDataImageScale     = 0x2b8;
constexpr int kGlobalDataImageScaleOn   = 0x2c0;

inline unsigned char* GlobalDataBytes() { return impl__afxGlobalData__3UAFX_GLOBAL_DATA__A; }
inline int GlobalDataInt(int off) { int v; std::memcpy(&v, GlobalDataBytes() + off, sizeof v); return v; }
inline double GlobalDataDouble(int off) { double v; std::memcpy(&v, GlobalDataBytes() + off, sizeof v); return v; }

// The retail one-time gate: `if (afxGlobalData.<+0> == 0) { Initialize(); <+0> = 1; }`.
inline void EnsureGlobalDataInitialized()
{
    if (GlobalDataInt(kGlobalDataInitGate) == 0) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(GlobalDataBytes());
        const int one = 1;
        std::memcpy(GlobalDataBytes() + kGlobalDataInitGate, &one, sizeof one);
    }
}
} // namespace

// Further cross-file thunks used by the message handlers and insert bodies at
// the end of this file.  Each was grepped to its definition in the file named.
//   featurepack/toolbar/RuntimeClasses.cpp : GetThisClass@CMFCToolBar /
//                                            @CMFCToolBarMenuButtonsButton
//   featurepack/menu/RuntimeClasses.cpp    : GetThisClass@CMFCPopupMenu
//   featurepack/tabs/RuntimeClasses.cpp    : GetThisClass@CMFCTabCtrl
//   featurepack/docking/CPane.cpp          : GetThisClass@CPane
//   featurepack/docking/CMFCControlBarImpl.cpp : CalcNcSize / DrawNcArea /
//                                            GetGripperRect
//   featurepack/toolbar/CMFCToolBarButton.cpp : CopyFrom (real body),
//                                            SetACCData (stub, placeholder list)
//   core/runtime/CRuntimeClass.cpp         : CreateObject@CRuntimeClass
//   core/window/CWnd.cpp                   : FromHandle@CWnd, GetWindowTextW@CWnd
//   featurepack/CMFC_misc_stubs.cpp        : AfxLoadString (wide)
//   core/collections/Globals.cpp           : AfxExtractSubString, AfxMessageBox
//   core/runtime/StaticData.cpp            : ?m_pActivePopupMenu@CMFCPopupMenu@@,
//                                            ?m_hookMouseHelp@CMFCToolBar@@
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarMenuButtonsButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCPopupMenu__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCTabCtrl__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPane__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__CalcNcSize_CMFCControlBarImpl__IEAAXPEAUtagNCCALCSIZE_PARAMS___Z(
                           void* pImpl, NCCALCSIZE_PARAMS* lpncsp);
extern "C" void MS_ABI impl__DrawNcArea_CMFCControlBarImpl__IEAAXXZ(void* pImpl);
extern "C" void MS_ABI impl__GetGripperRect_CMFCControlBarImpl__QEAAXAEAVCRect__H_Z(
                           void* pImpl, RECT* pRect, int bClientCoord);
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarButton__UEAAXAEBV1__Z(
                           void* pThis, const CMFCToolBarButton* pSrc);
extern "C" int  MS_ABI impl__SetACCData_CMFCToolBarButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
                           CMFCToolBarButton* pThis, CWnd* pParent, CAccessibilityData* pData);
extern "C" CObject* MS_ABI impl__CreateObject_CRuntimeClass__QEAAPEAVCObject__XZ(CRuntimeClass* pClass);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" void MS_ABI impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
                           const CWnd* pThis, CString* pString);
extern "C" int  MS_ABI impl__AfxLoadString__YAHIPEA_WI_Z(unsigned int nID, wchar_t* lpszBuf, unsigned int nMaxBuf);
extern "C" int  MS_ABI impl__AfxExtractSubString__YAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_WH_W_Z(
                           CString* pString, const wchar_t* lpszFullString, int iSubString, wchar_t chSep);
extern "C" int  MS_ABI impl__AfxMessageBox__YAHPEB_WII_Z(const wchar_t* lpszText, unsigned int nType, unsigned int nIDHelp);
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern "C" void* impl__m_hookMouseHelp_CMFCToolBar__1PEAUHHOOK____EA;
// CObList::InsertBefore as this DLL defines it (core/collections/CObList.cpp):
// note that definition takes the POSITION *by address* and dereferences it,
// so it is called with &pos here.

//   featurepack/toolbar/Thunks.cpp         : ??0CMFCToolBarButton@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCToolBarButton__QEAA_XZ(void* pThis);

//   core/window/Thunks.cpp                 : SetFocus@CWnd (runs the C++ CWnd::SetFocus)
//   featurepack/docking/Thunks.cpp         : RecalcLayout@CPane (virtual dispatch on
//                                            the C++ object)
extern "C" void* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd* pThis);
extern "C" void  MS_ABI impl__RecalcLayout_CPane__UEAAXXZ(CPane* pThis);

// Exports defined later in this file that the handlers below call.
extern "C" void MS_ABI impl__SetHelpMode_CMFCToolBar__SAXH_Z(int bOn);
extern "C" CMFCToolBarDropSource impl__m_DropSource_CMFCToolBar__1VCMFCToolBarDropSource__A;
extern "C" BOOL impl__m_bAltCustomization_CMFCToolBar__1HA;
extern "C" void MS_ABI impl__OnLButtonUp_CMFCToolBar__IEAAXIVCPoint___Z(CMFCToolBar*, unsigned int, CPoint);
extern "C" void MS_ABI impl__OnMouseMove_CMFCToolBar__IEAAXIVCPoint___Z(CMFCToolBar*, unsigned int, CPoint);
extern "C" void MS_ABI impl__DrawDragRect_CDC__QEAAXPEBUtagRECT__UtagSIZE__01PEAVCBrush__2_Z(
    CDC*, const RECT*, SIZE, const RECT*, SIZE, CBrush*, CBrush*);

namespace {
void RestoreNativeToolbarButtons(CMFCToolBar& toolbar);
bool IsEmbeddedToolbarControl(const CMFCToolBarButton& button);
void EnableToolbarButtonControl(CMFCToolBarButton& button, BOOL enabled);
bool TryStartToolbarButtonDrag(CMFCToolBar& toolbar, CPoint point);
bool ToolbarIsHorizontal(const CMFCToolBar& toolbar);
bool SetToolbarStretchCursor(CMFCToolBar& toolbar);
void EndToolbarStretch(CMFCToolBar& toolbar, bool restoreCapture = true);
void SetNativeToolbarButtonWidth(HWND window, int index, int width);

void SetDropSourceDeleteOnDrop(BOOL value) {
    impl__m_DropSource_CMFCToolBar__1VCMFCToolBarDropSource__A.m_bDeleteOnDrop = value;
}

// An unnamed CMFCToolBar* file-static of retail afxtoolbar.cpp (mfc140u
// .bss 0x3c3728).  Written only by OnMouseMove (0x150ce0, at 0x150f9b when it
// arms TrackMouseEvent) and compared against `this` only by OnMouseLeave
// (0x1567a0) -- those are the only two references in the whole image.  The
// name is OpenMFC's.  The hot-tracking branch of OnMouseMove is pending.
CMFCToolBar* g_pTrackedToolBar = nullptr;

// afxGlobalData slots read by the handlers below (see the block above for the
// convention): +0x158 and +0x170 (0x3c1778 / 0x3c1790 in mfc140u) are handed
// to USER32!SetCursor by OnSetCursor, +0x1b0 (0x3c17d0) is the WM_SETFONT
// wParam OnNeedTipText sends to the tooltip.  The constant names follow the
// afxglobals.h order (m_hcurStretch, m_hcurStretchVert, m_hcurHand,
// m_hcurSizeAll; fontTooltip), which is consistent with those uses but is not
// itself verified here.  AFX_GLOBAL_DATA::Initialize is an empty stub in
// OpenMFC, so all three read back NULL today; callers treat NULL as "not
// available" rather than hand it to USER32.
constexpr int kGlobalDataCursorStretch = 0x158;
constexpr int kGlobalDataCursorSizeAll = 0x170;
constexpr int kGlobalDataFontTooltip   = 0x1b0;
inline void* GlobalDataPtr(int off) { void* v; std::memcpy(&v, GlobalDataBytes() + off, sizeof v); return v; }

// The inlined AFX_GLOBAL_DATA::GetTextHeight(bHorz) that GetRowHeight and
// CalcMaxButtonHeight read: `bHorz ? +0x2a8 : +0x2ac`.
inline int GlobalDataTextHeight(bool bHorz)
{
    return GlobalDataInt(bHorz ? kGlobalDataTextHeightHorz : kGlobalDataTextHeightVert);
}

}  // namespace

class CMFCCaptionBar;
extern "C" UINT impl__AFX_WM_RESETRPROMPT__3IA;
extern "C" void MS_ABI impl__AdjustSizeImmediate_CPane__UEAAXH_Z(CPane* pThis, int bRecalcLayout);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerOffice2003__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__IsToolbarRoundShape_CMFCVisualManagerOffice2003__UEAAHPEAVCMFCToolBar___Z(void* pThis, CMFCToolBar* pToolBar);
extern "C" void* OpenMFC_g_pWndCustomize;   // the open customize dialog, or NULL
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCReBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDockSite__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCCaptionBar__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__AdjustLayout_CDockSite__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__AdjustLayout_CMFCCaptionBar__MEAAXXZ(CMFCCaptionBar* pThis);
extern "C" void MS_ABI impl__AdjustLocations_CMFCMenuBar__UEAAXXZ(CMFCMenuBar* pThis);
extern "C" void MS_ABI impl__AdjustLocations_CMFCPopupMenuBar__MEAAXXZ(CMFCPopupMenuBar* pThis);
extern "C" void MS_ABI impl__OnChangeHot_CMFCMenuBar__UEAAXH_Z(CMFCMenuBar* pThis, int iHot);
extern "C" void MS_ABI impl__OnChangeHot_CMFCPopupMenuBar__MEAAXH_Z(CMFCPopupMenuBar* pThis, int iHot);
extern "C" void MS_ABI impl__SetButtonStyle_CMFCToolBar__UEAAXHI_Z(CMFCToolBar* pThis, int nIndex, unsigned int nStyle);
extern "C" void MS_ABI impl__ShowCommandMessageString_CMFCToolBar__MEAAXI_Z(CMFCToolBar* pThis, unsigned int nID);
extern "C" int MS_ABI impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z(CMFCToolBar* pThis, CPoint point);
extern "C" void MS_ABI impl__GetInvalidateItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z(const CMFCToolBar* pThis, int nIndex, RECT* lpRect);
extern "C" CMFCToolBarButton* MS_ABI impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(CMFCToolBar* pThis, int iButton);
extern "C" CMFCToolBarMenuButton* MS_ABI impl__GetDroppedDownMenu_CMFCToolBar__QEBAPEAVCMFCToolBarMenuButton__PEAH_Z(const CMFCToolBar* toolbar, int* index);
extern "C" int MS_ABI impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(const CMFCToolBar* pThis, const CMFCToolBarButton* pButton);
extern "C" CSize* MS_ABI impl__StretchPane_CMFCToolBar__UEAA_AVCSize__HH_Z(CMFCToolBar* pThis, CSize* pRet, int length, BOOL vertical);
extern "C" void MS_ABI impl__UpdateImagesColor_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis);
extern "C" void MS_ABI impl__OnGlobalFontsChanged_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis);
extern "C" void MS_ABI impl__Deactivate_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis);
extern "C" __int64 MS_ABI impl__OnPromptReset_CMFCToolBar__IEAA_J_K_J_Z(CMFCToolBar* pThis, unsigned __int64 wParam, __int64 lParam);
extern "C" int MS_ABI impl__LoadToolBar_CMFCToolBar__UEAAHIIIHIII_Z(CMFCToolBar*, UINT, UINT, UINT, BOOL, UINT, UINT, UINT);
extern "C" void MS_ABI impl__OnAfterFloat_CPane__UEAAXXZ(CPane* pThis);
extern "C" void MS_ABI impl__OnBeforeChangeParent_CPane__UEAAXPEAVCWnd__H_Z(CPane* pThis, CWnd* pWndNewParent, int bDelay);
extern "C" void MS_ABI impl__OnCancelMode_CPane__IEAAXXZ(CPane* pThis);
extern "C" int MS_ABI impl__IsTabbed_CPane__UEBAHXZ(const CPane* pThis);
extern "C" void* MS_ABI impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z(const CBasePane* pThis, int bNoAssert);
extern "C" void MS_ABI impl__OnSettingChange_CBasePane__IEAAXIPEB_W_Z(CBasePane* pThis, unsigned int nFlags, const wchar_t* lpszSection);
extern "C" void MS_ABI impl__OnSize_CBasePane__IEAAXIHH_Z(CBasePane* pThis, unsigned int nType, int cx, int cy);
extern "C" int MS_ABI impl__PreTranslateMessage_CBasePane__UEAAHPEAUtagMSG___Z(CBasePane* pThis, MSG* pMsg);
extern "C" void MS_ABI impl__SizeToContent_CPaneFrameWnd__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__UpdateFonts_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__UpdateSysColors_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__ShowToolBar_CMFCToolBarsCustomizeDialog__IEAAXPEAVCMFCToolBar__H_Z(void* pThis, void* pToolBar, int bShow);
extern "C" void MS_ABI impl__OnUpdateSystemColors_CMFCVisualManager__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnUpdateSystemColors_CMFCVisualManagerOfficeXP__MEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnUpdateSystemColors_CMFCVisualManagerWindows__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnUpdateSystemColors_CMFCVisualManagerWindows7__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnUpdateSystemColors_CMFCVisualManagerOffice2003__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnUpdateSystemColors_CMFCVisualManagerOffice2007__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnUpdateSystemColors_CMFCVisualManagerVS2005__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnUpdateSystemColors_CMFCVisualManagerVS2008__UEAAXXZ(void* pThis);

namespace {
// Overridable toolbar members. Client classes built against the SDK carry the
// full SDK table, so the documented override is reached through Callback. The
// classes inside this DLL have shorter tables; their overrides are chosen by
// runtime class.
using openmfc::detail::sdk::Callback;

bool IsExactly(const CObject* object, const CRuntimeClass* type) { return object->GetRuntimeClass() == type; }

BOOL MS_ABI ButtonExtraSizeAvailable(const CMFCToolBar* bar) {
    // afxmenubar.h and afxpopupmenubar.h return FALSE, afxtoolbar.h TRUE.
    return !bar->IsKindOf(RUNTIME_CLASS(CMFCMenuBar)) && !bar->IsKindOf(RUNTIME_CLASS(CMFCPopupMenuBar));
}

BOOL MS_ABI ToolbarFloatingFlag(const CMFCToolBar* bar) { return bar->m_bFloating; }
BOOL MS_ABI KeepsSelection(const CMFCToolBar*) { return FALSE; }
BOOL MS_ABI AllowsSelectDisabled(const CMFCToolBar*) { return FALSE; }
CDockBar* MS_ABI ParentDockSite(const CMFCToolBar* bar) { return bar->m_pParentDockBar; }

BOOL IsFloatingToolbar(const CMFCToolBar& bar) { return Callback(&bar, 0x2f0, &ToolbarFloatingFlag)(&bar); }

void ChangeHotButton(CMFCToolBar& bar, int index) {
    auto* change = &impl__OnChangeHot_CMFCToolBar__UEAAXH_Z;
    if (bar.IsKindOf(RUNTIME_CLASS(CMFCPopupMenuBar)))
        change = reinterpret_cast<decltype(change)>(&impl__OnChangeHot_CMFCPopupMenuBar__MEAAXH_Z);
    else if (bar.IsKindOf(RUNTIME_CLASS(CMFCMenuBar)))
        change = reinterpret_cast<decltype(change)>(&impl__OnChangeHot_CMFCMenuBar__UEAAXH_Z);
    Callback(&bar, 0x770, change)(&bar, index);
}

void RelayoutToolbar(CMFCToolBar& bar) {
    using Adjust = void (MS_ABI*)(CMFCToolBar*);
    if (auto adjust = Callback<Adjust>(&bar, 0x428, nullptr)) adjust(&bar);
    else bar.AdjustLayout();
}

void AdjustToolbarLocations(CMFCToolBar& bar) {
    using Adjust = void (MS_ABI*)(CMFCToolBar*);
    Adjust adjust = nullptr;
    if (IsExactly(&bar, RUNTIME_CLASS(CMFCToolBar))) adjust = &impl__AdjustLocations_CMFCToolBar__MEAAXXZ;
    else if (IsExactly(&bar, RUNTIME_CLASS(CMFCMenuBar)))
        adjust = reinterpret_cast<Adjust>(&impl__AdjustLocations_CMFCMenuBar__UEAAXXZ);
    else if (IsExactly(&bar, RUNTIME_CLASS(CMFCPopupMenuBar)))
        adjust = reinterpret_cast<Adjust>(&impl__AdjustLocations_CMFCPopupMenuBar__MEAAXXZ);
    adjust = Callback(&bar, 0x7d8, adjust);
    if (adjust) adjust(&bar);
}

void MS_ABI IgnoreSizeAdjustment(CPane*, int) {}

void AdjustToolbarSize(CMFCToolBar& bar) {
    // afxpopupmenubar.h: a popup menu bar is sized by its popup.
    auto* adjust = bar.IsKindOf(RUNTIME_CLASS(CMFCPopupMenuBar)) ? &IgnoreSizeAdjustment
                                                                 : &impl__AdjustSizeImmediate_CPane__UEAAXH_Z;
    Callback<void (MS_ABI*)(CPane*, int)>(&bar, 0x5b8, adjust)(&bar, TRUE);
}

void DeactivateToolbar(CMFCToolBar& bar) { Callback(&bar, 0x6d0, &impl__Deactivate_CMFCToolBar__UEAAXXZ)(&bar); }
void RestoreToolbarFocus(CMFCToolBar& bar) { Callback(&bar, 0x6d8, &impl__RestoreFocus_CMFCToolBar__UEAAXXZ)(&bar); }

void SetToolbarButtonStyle(CMFCToolBar& bar, int index, UINT style) {
    Callback(&bar, 0x6f8, &impl__SetButtonStyle_CMFCToolBar__UEAAXHI_Z)(&bar, index, style);
}

void ShowToolbarPrompt(CMFCToolBar& bar, UINT command) {
    Callback(&bar, 0x840, &impl__ShowCommandMessageString_CMFCToolBar__MEAAXI_Z)(&bar, command);
}

BOOL MS_ABI ToolbarCanBeClosed(const CMFCToolBar* bar) {
    return !bar->m_bPermament && !bar->IsKindOf(RUNTIME_CLASS(CMFCMenuBar));
}

// The manager in use. A toolbar does not create one: without a manager there is
// nothing to round or refresh.
CMFCVisualManager* CurrentVisualManager() {
    return static_cast<CMFCVisualManager*>(impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA);
}

// Only the Office 2003 family has rounded toolbars.
BOOL VisualManagerRoundsToolbar(CMFCToolBar& bar) {
    auto* manager = CurrentVisualManager();
    if (!manager || !manager->IsKindOf(impl__GetThisClass_CMFCVisualManagerOffice2003__SAPEAUCRuntimeClass__XZ()))
        return FALSE;
    using Rounds = int (MS_ABI*)(void*, CMFCToolBar*);
    return Callback<Rounds>(manager, 0x188, &impl__IsToolbarRoundShape_CMFCVisualManagerOffice2003__UEAAHPEAVCMFCToolBar___Z)(
        manager, &bar);
}

void UpdateVisualManagerColors() {
    auto* manager = CurrentVisualManager();
    if (!manager) return;
    using Update = void (MS_ABI*)(void*);
    static const struct { const char* name; Update update; } table[] = {
        {"CMFCVisualManager", &impl__OnUpdateSystemColors_CMFCVisualManager__UEAAXXZ},
        {"CMFCVisualManagerOfficeXP", &impl__OnUpdateSystemColors_CMFCVisualManagerOfficeXP__MEAAXXZ},
        {"CMFCVisualManagerWindows", &impl__OnUpdateSystemColors_CMFCVisualManagerWindows__UEAAXXZ},
        {"CMFCVisualManagerWindows7", &impl__OnUpdateSystemColors_CMFCVisualManagerWindows7__UEAAXXZ},
        {"CMFCVisualManagerOffice2003", &impl__OnUpdateSystemColors_CMFCVisualManagerOffice2003__UEAAXXZ},
        {"CMFCVisualManagerOffice2007", &impl__OnUpdateSystemColors_CMFCVisualManagerOffice2007__UEAAXXZ},
        {"CMFCVisualManagerVS2005", &impl__OnUpdateSystemColors_CMFCVisualManagerVS2005__UEAAXXZ},
        {"CMFCVisualManagerVS2008", &impl__OnUpdateSystemColors_CMFCVisualManagerVS2008__UEAAXXZ},
    };
    Update update = nullptr;
    // The chain ends at CObject, whose base accessor is null.
    for (auto* type = manager->GetRuntimeClass(); type && !update;
         type = type->m_pfnGetBaseClass ? type->m_pfnGetBaseClass() : nullptr)
        for (const auto& entry : table)
            if (std::strcmp(entry.name, type->m_lpszClassName) == 0) update = entry.update;
    update = Callback<Update>(manager, 0x70, update);
    if (update) update(manager);
}

int ToolbarHitTest(CMFCToolBar& bar, CPoint point) {
    return Callback(&bar, 0x730, &impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z)(&bar, point);
}

// The window receiving WM_COMMAND and status text: SetOwner's window when one
// was set, otherwise the parent.
HWND ToolbarOwner(const CMFCToolBar& bar) { return bar.m_hWndOwner ? bar.m_hWndOwner : ::GetParent(bar.m_hWnd); }

void ShowIdleMessage(const CMFCToolBar& bar) {
    // WM_SETMESSAGESTRING with AFX_IDS_IDLEMESSAGE.
    if (HWND owner = ToolbarOwner(bar)) ::SendMessageW(owner, 0x362, 0xe001, 0);
}

bool ParentIsRebar(const CMFCToolBar& bar) {
    auto* parent = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(bar.m_hWnd)));
    return parent && parent->IsKindOf(impl__GetThisClass_CMFCReBar__SAPEAUCRuntimeClass__XZ());
}

// Selecting the first entry of a menu that was opened from the keyboard.
void SelectFirstPopupItem(CMFCToolBarMenuButton& menu) {
    if (auto* popup = menu.GetOpenPopup()) ::SendMessageW(popup->GetSafeHwnd(), WM_KEYDOWN, VK_HOME, 0);
}

// The button learns its parent through the virtual, which also creates the
// child window of an embedded control. The extra border is available only when
// the toolbar (possibly a client override) says so.
void ButtonChangeParentWnd(CMFCToolBarButton* pButton, CMFCToolBar* pParent)
{
    pButton->OnChangeParentWnd(pParent);
    if (pParent && !Callback(pParent, 0x6c8, &ButtonExtraSizeAvailable)(pParent)) pButton->m_bExtraSize = FALSE;
}
} // namespace

// ---------------------------------------------------------------------------
// Cross-file thunks and statics used by the Set* / Save* / Load* / Reset* /
// Restore* bodies at the end of this file.  Each was grepped to its definition
// in the file named; the parameter lists are derived from the mangled names.
//   featurepack/docking/CBasePane.cpp         : GetThisClass@CBasePane, GetDockSiteFrameWnd
//   featurepack/docking/CPane.cpp             : AdjustSizeImmediate (partial), UpdateVirtualRect
//   featurepack/docking/CDockingPanesRow.cpp  : ArrangePanes(CPane*) (real body)
//   featurepack/toolbar/CMFCToolBarButton.cpp : SetImage, ResetImageToDefault
//   featurepack/CMFC_misc_stubs.cpp           : AFXGetParentFrame, AFXGetRegPath
//   core/app/CSettingsStoreSP.cpp             : Create@CSettingsStoreSP
//   core/app/CSettingsStore.cpp               : Open / CreateKey / Read(int&) /
//                                               Read(CObject&) / Write(int) / Write(CObject&)
//   core/collections/CPlex.cpp                : Create@CPlex, FreeDataChain@CPlex
//   core/frame/CFrameWnd.cpp                  : GetThisClass@CFrameWnd
//   featurepack/toolbar/StaticData.cpp        : m_dblLargeImageRatio, m_bShowTooltips,
//                                               m_bShowShortcutKeys
//   featurepack/menu/StaticData.cpp           : m_AnimationType@CMFCPopupMenu,
//                                               m_bRecentlyUsedMenus / m_bMenuShadows /
//                                               m_bShowAllMenusDelay@CMFCMenuBar
//   featurepack/customize/StaticData.cpp      : m_nStartCount / m_nMinUsagePercentage
//                                               @CMFCCmdUsageCount
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CBasePane__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" void* MS_ABI impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ(const CBasePane* pThis);
extern "C" void  MS_ABI impl__AdjustSizeImmediate_CPane__UEAAXH_Z(CPane* pThis, int bRecalcLayout);
extern "C" void  MS_ABI impl__UpdateVirtualRect_CPane__QEAAXXZ(CPane* pThis);
extern "C" void  MS_ABI impl__ArrangePanes_CDockingPanesRow__UEAAXPEAVCPane___Z(void* pRow, CPane* pInitialBar);
extern "C" void  MS_ABI impl__SetImage_CMFCToolBarButton__UEAAXH_Z(void* pThis, int iImage);
extern "C" void  MS_ABI impl__ResetImageToDefault_CMFCToolBarButton__UEAAXXZ(void* pThis);
extern "C" CFrameWnd* MS_ABI impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(const CWnd* pWnd);
extern "C" CString* MS_ABI impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
    CString* pRet, const wchar_t* lpszPostFix, const wchar_t* lpszProfileName);
extern "C" void* MS_ABI impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(void* pThis, int bAdmin, int bReadOnly);
extern "C" int   MS_ABI impl__Open_CSettingsStore__UEAAHPEB_W_Z(void* pStore, const wchar_t* lpszPath);
extern "C" int   MS_ABI impl__CreateKey_CSettingsStore__UEAAHPEB_W_Z(void* pStore, const wchar_t* lpszPath);
extern "C" int   MS_ABI impl__Read_CSettingsStore__UEAAHPEB_WAEAH_Z(void* pStore, const wchar_t* lpszValueName, int* pValue);
extern "C" int   MS_ABI impl__Read_CSettingsStore__UEAAHPEB_WAEAVCObject___Z(void* pStore, const wchar_t* lpszValueName, CObject* pObj);
extern "C" int   MS_ABI impl__Write_CSettingsStore__UEAAHPEB_WH_Z(void* pStore, const wchar_t* lpszValueName, int nValue);
extern "C" int   MS_ABI impl__Write_CSettingsStore__UEAAHPEB_WAEAVCObject___Z(void* pStore, const wchar_t* lpszValueName, CObject* pObj);
extern "C" CPlex* MS_ABI impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(CPlex** ppHead, unsigned long long nMax, unsigned long long cbElement);
extern "C" void  MS_ABI impl__FreeDataChain_CPlex__QEAAXXZ(CPlex* pHead);
extern "C" double        impl__m_dblLargeImageRatio_CMFCToolBar__2NA;
extern "C" std::int32_t  impl__m_bShowTooltips_CMFCToolBar__1HA;
extern "C" std::int32_t  impl__m_bShowShortcutKeys_CMFCToolBar__1HA;
extern "C" std::uint32_t impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A;
extern "C" std::int32_t  impl__m_bRecentlyUsedMenus_CMFCMenuBar__1HA;
extern "C" std::int32_t  impl__m_bMenuShadows_CMFCMenuBar__1HA;
extern "C" std::int32_t  impl__m_bShowAllMenusDelay_CMFCMenuBar__1HA;
extern "C" std::uint32_t impl__m_nStartCount_CMFCCmdUsageCount__1IA;
extern "C" std::uint32_t impl__m_nMinUsagePercentage_CMFCCmdUsageCount__1IA;
// Defined later in this file; LoadParameters calls it the way retail does.
extern "C" void MS_ABI impl__SetLargeIcons_CMFCToolBar__SAXH_Z(int bLargeIcons);
// ?m_UsageCount@CMFCToolBar@@ storage, defined later in this file (80 bytes).
extern "C" unsigned char impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A[80];
extern "C" int MS_ABI impl__SmartUpdate_CMFCToolBar__MEAAHAEBVCObList___Z(CMFCToolBar* pThis, const CObList& lstButtons);
// core/file/CMemFile.cpp, core/app/CSettingsStore.cpp, docking/CPane.cpp, docking/CDockSite.cpp
extern "C" int MS_ABI impl__LoadState_CPane__UEAAHPEB_WHI_Z(CPane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID);
extern "C" int MS_ABI impl__ResizeRow_CDockSite__QEAAHPEAVCDockingPanesRow__HH_Z(void* pThis, void* pRow, int nNewSize, int bAdjustLayout);
extern "C" int MS_ABI impl__DeleteKey_CSettingsStore__UEAAHPEB_WH_Z(void* pStore, const wchar_t* key, int bAdmin);
// OnCreate (toolbar/CMFCToolBarDropTarget.cpp, CMFC_misc_stubs.cpp, StaticData.cpp,
// core/window, core/gdi, core/runtime, visualmanager/CMFCVisualManagerOffice2003.cpp)
extern "C" void* impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA;
extern "C" std::int32_t impl__m_bIsRTL_CMFCToolBarImages__1HA;
extern "C" unsigned long MS_ABI impl__GetExStyle_CWnd__QEBAKXZ(const CWnd* pThis);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t* lpszName, const wchar_t* lpszType);
extern "C" int MS_ABI impl__Attach_CGdiObject__QEAAHPEAX_Z(CGdiObject* pThis, void* hObject);
extern "C" _AFX_THREAD_STATE* MS_ABI impl__AfxGetThreadState__YAPEAV_AFX_THREAD_STATE__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerOffice2003__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__IsToolbarRoundShape_CMFCVisualManagerOffice2003__UEAAHPEAVCMFCToolBar___Z(void* pThis, CMFCToolBar* pToolBar);
extern "C" void MS_ABI impl__SetRoundedRgn_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis);
static_assert(offsetof(_AFX_THREAD_STATE, m_bNeedTerm) == 0x1dc, "retail OnCreate reads AfxGetThreadState()+0x1dc");
extern "C" CSize* MS_ABI impl__CalcFixedLayout_CMFCToolBar__UEAA_AVCSize__HH_Z(
    CMFCToolBar* pThis, CSize* pRet, int bStretch, int bHorz);

// ---------------------------------------------------------------------------
// Cross-file thunks and statics used by the Save*/Set*/Restore*/OnCopyImage
// bodies further down.  Each was grepped to its definition in the file named;
// the parameter lists are derived from the mangled names.
//   core/collections/CObList.cpp            : AddTail(CObList*)  (the list overload)
//   featurepack/docking/CDockingPanesRow.cpp: RemovePane (real body); AddPane is an
//                                             EMPTY STUB with an auto-generated
//                                             placeholder parameter list -- the
//                                             declaration below is the one the
//                                             mangled name describes (see the
//                                             headerRequest filed for that file)
//   core/app/CSettingsStore.cpp             : Write(LPCTSTR,LPCTSTR), Write(LPCTSTR,LPBYTE,UINT)
//   core/window/Thunks.cpp                  : GetDlgCtrlID@CWnd
extern "C" void  MS_ABI impl__AddTail_CObList__QEAAXPEAV1__Z(CObList* pThis, CObList* pNewList);
extern "C" void  MS_ABI impl__RemovePane_CDockingPanesRow__UEAAXPEAVCPane___Z(void* pRow, CPane* pPane);
extern "C" void  MS_ABI impl__AddPane_CDockingPanesRow__UEAAXPEAVCPane__W4AFX_DOCK_METHOD__PEBUtagRECT__H_Z(
                            void* pRow, CPane* pPane, int dockMethod, const RECT* lpRect, int bAddLast);
extern "C" int   MS_ABI impl__Write_CSettingsStore__UEAAHPEB_W0_Z(void* pStore, const wchar_t* lpszValueName, const wchar_t* lpszValue);
extern "C" int   MS_ABI impl__GetDlgCtrlID_CWnd__QEBAHXZ(const CWnd* pThis);
extern "C" CWinApp* MS_ABI impl__AfxGetApp__YAPEAVCWinApp__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CWinAppEx__SAPEAUCRuntimeClass__XZ();
extern "C" int   MS_ABI impl__SaveState_CPane__UEAAHPEB_WHI_Z(CPane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID);
extern "C" void  MS_ABI impl__RecalcLayout_CFrameWnd__UEAAXH_Z(CFrameWnd* pThis, int bNotify);
extern "C" void* MS_ABI impl__SetWindowPos_CBasePane__UEAAPEAXPEBVCWnd__HHHHIPEAX_Z(
                            CBasePane* pThis, const CWnd* pWndInsertAfter, int x, int y, int cx, int cy, unsigned int nFlags, void* pExtra);
extern "C" void  MS_ABI impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget* pThis);
extern "C" void  MS_ABI impl__EndWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget* pThis);
extern "C" int   MS_ABI impl__CopyImageToClipboard_CMFCToolBarImages__QEAAHH_Z(CMFCToolBarImages* pThis, int iImageIndex);
extern "C" void* impl__m_pUserImages_CMFCToolBar__1PEAVCMFCToolBarImages__EA;
extern "C" CMFCToolBarImages impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A;
//   featurepack/CMFC_misc_stubs.cpp         : ?afxUserToolsManager@@ (a NULL pointer nothing in this tree assigns)
extern "C" void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
extern "C" void  MS_ABI impl__Serialize_CMFCToolBar__UEAAXAEAVCArchive___Z(CMFCToolBar* pThis, CArchive* ar);
extern "C" void  MS_ABI impl__SaveOriginalState_CMFCToolBar__MEAAXAEAVCSettingsStore___Z(CMFCToolBar* pThis, CSettingsStore& store);
extern "C" void  MS_ABI impl__SaveResetOriginalState_CMFCToolBar__IEAAXAEAVCSettingsStore___Z(CMFCToolBar* pThis, CSettingsStore& store);

namespace {
// The SDK exposes this list by reference. Keep its positions and creation
// order stable while bars are being added and removed.
thread_local CObList liveToolbars;

void RegisterToolbar(CMFCToolBar* toolbar) {
    if (liveToolbars.Find(toolbar) == nullptr) liveToolbars.AddTail(toolbar);
}

void UnregisterToolbar(CMFCToolBar* toolbar) {
    const auto position = liveToolbars.Find(toolbar);
    if (position != nullptr) liveToolbars.RemoveAt(position);
}

// Callbacks can create or destroy toolbars. Do not retain a list position
// across user code, and recheck list membership before using a saved pointer.
std::vector<CMFCToolBar*> SnapshotToolBars() {
    std::vector<CMFCToolBar*> bars;
    bars.reserve(liveToolbars.GetCount());
    for (auto pos = liveToolbars.GetHeadPosition(); pos != nullptr;)
        bars.push_back(static_cast<CMFCToolBar*>(liveToolbars.GetNext(pos)));
    return bars;
}

bool IsLiveToolbar(CMFCToolBar* toolbar) {
    return liveToolbars.Find(toolbar) != nullptr && CWnd::FromHandlePermanent(toolbar->m_hWnd);
}

// Writer counterpart of GlobalDataInt above (RestoreFocus clears a flag).
inline void GlobalDataSetInt(int off, int v) { std::memcpy(GlobalDataBytes() + off, &v, sizeof v); }

// Two more afxGlobalData slots: +0x27c and +0x280 (0x3c189c / 0x3c18a0 in
// mfc140u).  ?OnSettingChange@AFX_GLOBAL_DATA@@QEAAXXZ (RVA 0x6b0a0, mfc140u)
// fills +0x280 with SystemParametersInfoW(SPI_GETKEYBOARDCUES /*0x100a*/) at
// 0x6b194 and then copies it into +0x27c at 0x6b1a6, i.e. the system
// keyboard-cues setting and the working "underline shortcuts" flag that
// RestoreFocus below clears -- the afxglobals.h pair
// m_bUnderlineKeyboardShortcuts (+0x27c) / m_bSysUnderlineKeyboardShortcuts
// (+0x280), declared in that order at afxglobals.h lines 171-172 of the
// 14.51 SDK on this host.
constexpr int kGlobalDataUnderlineShortcuts    = 0x27c;
constexpr int kGlobalDataSysUnderlineShortcuts = 0x280;

// The 16-byte CSettingsStoreSP owner object (m_pRegistry, m_dwUserData) that
// retail's Load*/Save* bodies build on the stack, hand-rolled the way
// featurepack/menu/CMFCPopupMenuBar.cpp::OnCreate and
// featurepack/docking/CPane.cpp::SaveState do it: Create() stores the
// CSettingsStore it allocates in slot 0, and the destructor releases it
// through CObject's virtual destructor (retail: the deleting destructor at
// vslot 0x08 with flag 1, e.g. at 0x1585f4 inside LoadLargeIconsState).
struct SettingsStoreSP {
    void* slots[2] = { nullptr, nullptr };
    void* Create(int bAdmin, int bReadOnly)
    {
        return impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(slots, bAdmin, bReadOnly);
    }
    ~SettingsStoreSP()
    {
        if (slots[0]) delete static_cast<CObject*>(slots[0]);
    }
};

// AFXGetRegPath(L"MFCToolBars", lpszProfileName) followed by
// Format(L"%TsMFCToolBarParameters", strPath) -- the key that LoadParameters,
// LoadLargeIconsState and SaveParameters all open (literals 0x342a60 /
// 0x342ad8 in mfc140u).
inline CString ToolBarParametersKey(const wchar_t* lpszProfileName)
{
    CString strPath;
    impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
        &strPath, L"MFCToolBars", lpszProfileName);
    CString strKey;
    strKey.Format(L"%sMFCToolBarParameters", strPath.GetString());
    return strKey;
}

// CMFCToolBarImages::m_sizeImage is protected (include/openmfc/afxmfc.h pins
// it at +0x68); SetMenuSizes and SetLockedSizes store straight into it the way
// the retail bodies do (`mov %rdx,0x68(<images>)`).
constexpr int kImagesSizeImage = 0x68;
inline void SetImagesSizeImage(CMFCToolBarImages* pImages, long cx, long cy)
{
    pImages->SetImageSize(SIZE{cx, cy});
}

// (int)(v * m_dblLargeImageRatio + 0.5) with cvttsd2si truncation -- the
// large-icon scaling every retail Set*Sizes / SetLargeIcons body inlines (the
// 0.5 is the .rdata double at 0x34fef0, mfc140u; the ratio is
// ?m_dblLargeImageRatio@CMFCToolBar@@2NA, 2.0 in retail .data 0x3b1b58).
inline int ScaleLarge(long v)
{
    return static_cast<int>(static_cast<double>(v) * impl__m_dblLargeImageRatio_CMFCToolBar__2NA + 0.5);
}

// ---------------------------------------------------------------------------
// CMFCToolBar::m_AccelKeys, in retail layout.
//
// afxmfc.h models the member as an opaque 56-byte block; retail's is an
// afxtempl.h CMap<UINT, UINT, CMFCToolBarButton*, CMFCToolBarButton*&>.  Its
// layout is harvested from the CMFCToolBar constructor (RVA 0x14d2b0,
// mfc140u; the seven stores at 0x14d476..0x14d4a3):
//   +0x00 vfptr (0x315220)   +0x08 m_pHashTable = NULL   +0x10 m_nHashTableSize = 17
//   +0x18 m_nCount = 0       +0x20 m_pFreeList = NULL    +0x28 m_pBlocks = NULL
//   +0x30 m_nBlockSize = 10
// and its CAssoc from the SetAt instantiation RebuildAccelerationKeys calls
// (RVA 0x15bbe8, mfc140u): key +0, value +8, pNext +0x10, nHashValue +0x18,
// sizeof 0x20 (the CPlex::Create call there passes 0x20).  The hash is the
// inlined GetAssocAt at RVA 0xbfe24 (mfc140u):
//     ldiv(key, 127773); h = 16807*rem - 2836*quot; if (h < 0) h += 0x7fffffff;
//     bucket = h % m_nHashTableSize; walk the chain comparing nHashValue, then key
// This is the same shape phase4/src/featurepack/menu/CMFCPopupMenuBar.cpp
// decoded for its OnKey accelerator lookup, which reads this block by these
// offsets -- so it is populated in exactly this layout.  The vfptr is left
// NULL (OpenMFC has no CMap vftable); nothing in this DLL dispatches through it.
struct AccelAssoc {
    UINT               key;         // +0x00
    CMFCToolBarButton* value;       // +0x08
    AccelAssoc*        pNext;       // +0x10
    UINT               nHashValue;  // +0x18 (+4 pad)
};
struct AccelMap {
    void*        vfptr;             // +0x00
    AccelAssoc** m_pHashTable;      // +0x08
    UINT         m_nHashTableSize;  // +0x10 (+4 pad)
    INT_PTR      m_nCount;          // +0x18
    AccelAssoc*  m_pFreeList;       // +0x20
    CPlex*       m_pBlocks;         // +0x28
    INT_PTR      m_nBlockSize;      // +0x30
};
static_assert(sizeof(AccelAssoc) == 0x20, "retail CAssoc is 32 bytes");
static_assert(offsetof(AccelAssoc, value) == 0x08 && offsetof(AccelAssoc, pNext) == 0x10 &&
              offsetof(AccelAssoc, nHashValue) == 0x18, "retail CAssoc layout");
static_assert(sizeof(AccelMap) == 0x38, "retail CMap is 56 bytes");
static_assert(offsetof(AccelMap, m_pHashTable) == 0x08 && offsetof(AccelMap, m_nHashTableSize) == 0x10 &&
              offsetof(AccelMap, m_nCount) == 0x18 && offsetof(AccelMap, m_pFreeList) == 0x20 &&
              offsetof(AccelMap, m_pBlocks) == 0x28 && offsetof(AccelMap, m_nBlockSize) == 0x30,
              "retail CMap layout");
static_assert(offsetof(CMFCToolBar, m_AccelKeys) == 0x1318, "m_AccelKeys at 0x1318");
static_assert(sizeof(CMFCToolBar::m_AccelKeys) == sizeof(AccelMap), "m_AccelKeys block is one CMap");
constexpr UINT    kAccelHashTableSize = 17;
constexpr INT_PTR kAccelBlockSize     = 10;

inline AccelMap* AccelKeysOf(CMFCToolBar* pThis)
{
    return reinterpret_cast<AccelMap*>(pThis->m_AccelKeys);
}

// The retail constructor state (see above); called from CMFCToolBar's ctor
// after the member block is zeroed.
inline void AccelMapConstruct(AccelMap* m)
{
    m->vfptr = nullptr;
    m->m_pHashTable = nullptr;
    m->m_nHashTableSize = kAccelHashTableSize;
    m->m_nCount = 0;
    m->m_pFreeList = nullptr;
    m->m_pBlocks = nullptr;
    m->m_nBlockSize = kAccelBlockSize;
}

// The Park-Miller hash from RVA 0xbfe24 (mfc140u), see above.
inline UINT AccelHashKey(UINT key)
{
    const std::int32_t k    = static_cast<std::int32_t>(key);
    const std::int32_t quot = k / 127773;
    const std::int32_t rem  = k % 127773;
    std::int32_t h = static_cast<std::int32_t>(16807u * static_cast<std::uint32_t>(rem)) -
                     static_cast<std::int32_t>(2836u * static_cast<std::uint32_t>(quot));
    if (h < 0) h += 0x7fffffff;
    return static_cast<UINT>(h);
}

// GetAssocAt (RVA 0xbfe24, mfc140u).  Retail divides by m_nHashTableSize
// before testing m_pHashTable; a zero size is guarded here instead.
inline AccelAssoc* AccelGetAssocAt(const AccelMap* m, UINT key, UINT& nHash, UINT& nBucket)
{
    nHash = AccelHashKey(key);
    if (m->m_nHashTableSize == 0) { nBucket = 0; return nullptr; }
    nBucket = nHash % m->m_nHashTableSize;
    if (!m->m_pHashTable) return nullptr;
    for (AccelAssoc* p = m->m_pHashTable[nBucket]; p; p = p->pNext) {
        if (p->nHashValue == nHash && p->key == key) return p;
    }
    return nullptr;
}

// CMap::RemoveAll, the ICF-shared body at RVA 0x1ba40 (mfc140u, exported
// under the name ?RemoveAll@CMapPtrToPtr@@QEAAXXZ), which the constructor's
// counterpart in ~CMFCToolBar (0x14d6b0, at 0x14d759) calls on this block:
//     if (m_pHashTable) { free(m_pHashTable); m_pHashTable = NULL; }
//     m_nCount = 0;  m_pFreeList = NULL;
//     for (p = m_pBlocks; p; p = next) free(p);       // CPlex::FreeDataChain
//     m_pBlocks = NULL;
// The blocks come from the exported CPlex::Create, so they are released with
// the matching exported FreeDataChain (this tree's CPlex pairs new[]/delete[]).
inline void AccelMapRemoveAll(AccelMap* m)
{
    if (m->m_pHashTable) {
        std::free(m->m_pHashTable);
        m->m_pHashTable = nullptr;
    }
    m->m_nCount = 0;
    m->m_pFreeList = nullptr;
    if (m->m_pBlocks) {
        impl__FreeDataChain_CPlex__QEAAXXZ(m->m_pBlocks);
        m->m_pBlocks = nullptr;
    }
}

// CMap::SetAt (RVA 0x15bbe8, mfc140u), fully transcribed:
//     if ((pAssoc = GetAssocAt(key, nHash, nBucket)) == NULL) {
//         if (m_pHashTable == NULL) {                       // InitHashTable(m_nHashTableSize)
//             m_pHashTable = new CAssoc*[m_nHashTableSize]; memset(..., 0);
//         }
//         if (m_pFreeList == NULL) {                        // NewAssoc(): refill from a CPlex block
//             CPlex* p = CPlex::Create(m_pBlocks, m_nBlockSize, sizeof(CAssoc) /*0x20*/);
//             CAssoc* a = (CAssoc*)p->data() + m_nBlockSize - 1;
//             for (i = m_nBlockSize - 1; i >= 0; i--, a--) { a->pNext = m_pFreeList; m_pFreeList = a; }
//         }
//         pAssoc = m_pFreeList;  next = pAssoc->pNext;  memset(pAssoc, 0, 0x20);  pAssoc->pNext = next;
//         m_nCount++;  m_pFreeList = m_pFreeList->pNext;
//         pAssoc->key = key;  pAssoc->nHashValue = nHash;
//         pAssoc->pNext = m_pHashTable[nBucket];  m_pHashTable[nBucket] = pAssoc;
//     }
//     pAssoc->value = value;
// (Allocation failures throw AfxThrowInvalidArgException in retail; here they
// leave the map unchanged.)
inline void AccelMapSetAt(AccelMap* m, UINT key, CMFCToolBarButton* value)
{
    UINT nHash = 0, nBucket = 0;
    AccelAssoc* pAssoc = AccelGetAssocAt(m, key, nHash, nBucket);
    if (!pAssoc) {
        if (m->m_nHashTableSize == 0) return;
        if (!m->m_pHashTable) {
            m->m_pHashTable = static_cast<AccelAssoc**>(std::calloc(m->m_nHashTableSize, sizeof(AccelAssoc*)));
            if (!m->m_pHashTable) return;
        }
        if (!m->m_pFreeList) {
            const INT_PTR nBlock = m->m_nBlockSize > 0 ? m->m_nBlockSize : kAccelBlockSize;
            CPlex* pPlex = impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(
                &m->m_pBlocks, static_cast<unsigned long long>(nBlock), sizeof(AccelAssoc));
            if (!pPlex) return;
            // CPlex::data() is this + 1, i.e. the 8-byte header (detail/CPlexSupport.h).
            AccelAssoc* a = reinterpret_cast<AccelAssoc*>(reinterpret_cast<char*>(pPlex) + 8) + (nBlock - 1);
            for (INT_PTR i = nBlock - 1; i >= 0; --i, --a) {
                a->pNext = m->m_pFreeList;
                m->m_pFreeList = a;
            }
        }
        pAssoc = m->m_pFreeList;
        AccelAssoc* pNextFree = pAssoc->pNext;
        std::memset(pAssoc, 0, sizeof(AccelAssoc));
        m->m_pFreeList = pNextFree;
        ++m->m_nCount;
        pAssoc->key = key;
        pAssoc->nHashValue = nHash;
        pAssoc->pNext = m->m_pHashTable[nBucket];
        m->m_pHashTable[nBucket] = pAssoc;
    }
    pAssoc->value = value;
}

// ---------------------------------------------------------------------------
// The two static CList<UINT,UINT> command lists, in retail layout.
//
// ?m_lstBasicCommands@ (0x3b2020, mfc140u) and ?m_lstUnpermittedCommands@
// (0x3b2058) are afxtempl.h CList<UINT,UINT> objects: the .data image bytes
// hold the CList vfptr at +0 and m_nBlockSize = 10 at +0x30, everything else
// zero -- the same {vfptr, m_pNodeHead, m_pNodeTail, m_nCount, m_pNodeFree,
// m_pBlocks, m_nBlockSize} shape include/openmfc/afx.h pins for CObList.  The
// node comes from the NewNode instantiation at RVA 0x121f8 (mfc140u), which
// passes 0x18 to CPlex::Create: pNext +0, pPrev +8, data +0x10.
// The retail writers are all in this file (SetBasicCommands /
// SetNonPermittedCommands / AddBasicCommand), but the lists are READ by
// other retail classes through inlined CList code -- a scan of mfc140u for
// references to 0x3b2020..0x3b2088 finds, besides this file's Serialize
// (0x3b2060 = the m_pNodeHead of ?m_lstUnpermittedCommands@) and
// InsertButton (0x14eadf), sites inside CKeyboardManager::LoadAcceleratorState
// (0x73993), CMFCPopupMenuBar::ImportFromMenu (0xbd497),
// CMFCToolBarsCustomizeDialog::AddButton (0x17781f), two non-exported bodies
// (entries 0x88620 and 0x17eca0; the latter reads the m_nCount at 0x3b2038
// right after CDialog::OnInitDialog, 0x208d10) and the two atexit destructor
// thunks at 0x2c5710 / 0x2c5730 (vfptr store + RemoveAll) -- and an MSVC client
// that receives the GetBasicCommands reference walks it with its own inlined
// CList code too, so the layout is load-bearing and is kept exactly.  The
// vfptr stays NULL.
struct UIntListNode {
    UIntListNode* pNext;   // +0x00
    UIntListNode* pPrev;   // +0x08
    UINT          data;    // +0x10 (+4 pad)
};
struct UIntList {
    void*         vfptr;         // +0x00
    UIntListNode* m_pNodeHead;   // +0x08
    UIntListNode* m_pNodeTail;   // +0x10
    INT_PTR       m_nCount;      // +0x18
    UIntListNode* m_pNodeFree;   // +0x20
    CPlex*        m_pBlocks;     // +0x28
    INT_PTR       m_nBlockSize;  // +0x30
};
static_assert(sizeof(UIntListNode) == 0x18, "retail CList<UINT,UINT>::CNode is 24 bytes");
static_assert(sizeof(UIntList) == 56, "retail CList<UINT,UINT> is 56 bytes");
static_assert(offsetof(UIntList, m_pNodeHead) == 0x08 && offsetof(UIntList, m_pNodeTail) == 0x10 &&
              offsetof(UIntList, m_nCount) == 0x18 && offsetof(UIntList, m_pNodeFree) == 0x20 &&
              offsetof(UIntList, m_pBlocks) == 0x28 && offsetof(UIntList, m_nBlockSize) == 0x30,
              "retail CList layout");
constexpr INT_PTR kUIntListBlockSize = 10;

// CList<UINT,UINT>::NewNode (RVA 0x121f8, mfc140u), fully transcribed:
//     if (m_pNodeFree == NULL) {
//         CPlex* p = CPlex::Create(m_pBlocks, m_nBlockSize, sizeof(CNode) /*0x18*/);
//         CNode* n = (CNode*)p->data() + m_nBlockSize - 1;
//         for (i = m_nBlockSize - 1; i >= 0; i--, n--) { n->pNext = m_pNodeFree; m_pNodeFree = n; }
//     }
//     CNode* n = m_pNodeFree;  if (!n) AfxThrowInvalidArgException();
//     m_pNodeFree = n->pNext;  n->pPrev = pPrev;  n->pNext = pNext;  m_nCount++;
//     return n;
inline UIntListNode* UIntListNewNode(UIntList* l, UIntListNode* pPrev, UIntListNode* pNext)
{
    if (!l->m_pNodeFree) {
        const INT_PTR nBlock = l->m_nBlockSize > 0 ? l->m_nBlockSize : kUIntListBlockSize;
        CPlex* pPlex = impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(
            &l->m_pBlocks, static_cast<unsigned long long>(nBlock), sizeof(UIntListNode));
        if (!pPlex) return nullptr;
        UIntListNode* n = reinterpret_cast<UIntListNode*>(reinterpret_cast<char*>(pPlex) + 8) + (nBlock - 1);
        for (INT_PTR i = nBlock - 1; i >= 0; --i, --n) {
            n->pNext = l->m_pNodeFree;
            l->m_pNodeFree = n;
        }
    }
    UIntListNode* n = l->m_pNodeFree;
    if (!n) return nullptr;
    l->m_pNodeFree = n->pNext;
    n->pPrev = pPrev;
    n->pNext = pNext;
    ++l->m_nCount;
    return n;
}

// CList<UINT,UINT>::AddTail (RVA 0x12284, mfc140u), fully transcribed:
//     CNode* n = NewNode(m_pNodeTail, NULL);  n->data = v;
//     if (m_pNodeTail) m_pNodeTail->pNext = n; else m_pNodeHead = n;
//     m_pNodeTail = n;
inline void UIntListAddTail(UIntList* l, UINT v)
{
    UIntListNode* n = UIntListNewNode(l, l->m_pNodeTail, nullptr);
    if (!n) return;
    n->data = v;
    if (l->m_pNodeTail) l->m_pNodeTail->pNext = n; else l->m_pNodeHead = n;
    l->m_pNodeTail = n;
}

// CList<UINT,UINT>::Find (RVA 0x11f1c, mfc140u): a head-to-tail scan
// comparing data (+0x10); returns the node or NULL.
inline UIntListNode* UIntListFind(const UIntList* l, UINT v)
{
    for (UIntListNode* n = l->m_pNodeHead; n; n = n->pNext) {
        if (n->data == v) return n;
    }
    return nullptr;
}

// CList::RemoveAll, the ICF-shared body at RVA 0x8350 (mfc140u, exported as
// ?RemoveAll@CObList@@QEAAXXZ):
//     m_nCount = 0;  m_pNodeFree = m_pNodeTail = m_pNodeHead = NULL;
//     for (p = m_pBlocks; p; p = next) free(p);   m_pBlocks = NULL;
// Blocks are released through the exported CPlex::FreeDataChain, which pairs
// with this tree's CPlex::Create allocation.
inline void UIntListRemoveAll(UIntList* l)
{
    l->m_nCount = 0;
    l->m_pNodeFree = nullptr;
    l->m_pNodeTail = nullptr;
    l->m_pNodeHead = nullptr;
    if (l->m_pBlocks) {
        impl__FreeDataChain_CPlex__QEAAXXZ(l->m_pBlocks);
        l->m_pBlocks = nullptr;
    }
}

// SetBasicCommands / SetNonPermittedCommands (RVA 0x156f50 / 0x156f00,
// mfc140u) share one body shape, fully transcribed:
//     lst.RemoveAll();                                          // 0x8350
//     if (&lstCommands == NULL) AfxThrowInvalidArgException();  // after the RemoveAll
//     for (node = lstCommands.m_pNodeHead; node; node = node->pNext)
//         lst.AddTail(node->data);                              // 0x12284
// The source is the caller's CList<UINT,UINT>, read by the retail node layout
// above (head at +8, data at +0x10, pNext at +0).  The NULL-reference throw
// becomes an early return, after the RemoveAll exactly as in retail.
inline void UIntListAssignFrom(UIntList* lst, const void* pSrcList)
{
    UIntListRemoveAll(lst);
    if (!pSrcList) return;
    const UIntList* src = static_cast<const UIntList*>(pSrcList);
    for (const UIntListNode* n = src->m_pNodeHead; n; n = n->pNext) {
        UIntListAddTail(lst, n->data);
    }
}
} // namespace

//=============================================================================
// CMFCToolBar::OnSetFocus
//=============================================================================

//=============================================================================
// CMFCToolBar::OnSettingChange
//=============================================================================

//=============================================================================
// CMFCToolBar::OnShowWindow
//=============================================================================

//=============================================================================
// CMFCToolBar::OnSize
//=============================================================================

//=============================================================================
// CMFCToolBar::OnSysColorChange
//=============================================================================

//=============================================================================
// CMFCToolBar::OnToolHitTest
//=============================================================================

//=============================================================================
// CMFCToolBar::OnToolbarAppearance
//=============================================================================

//=============================================================================
// CMFCToolBar::OnToolbarDelete
//=============================================================================

//=============================================================================
// CMFCToolBar::OnToolbarImage
//=============================================================================

//=============================================================================
// CMFCToolBar::OnToolbarImageAndText
//=============================================================================

//=============================================================================
// CMFCToolBar::OnToolbarNewMenu
//=============================================================================

//=============================================================================
// CMFCToolBar::OnToolbarReset
//=============================================================================

//=============================================================================
// CMFCToolBar::OnToolbarStartGroup
//=============================================================================

//=============================================================================
// CMFCToolBar::OnToolbarText
//=============================================================================

//=============================================================================
// CMFCToolBar::OnUpdateCmdUI
//=============================================================================

//=============================================================================
// CMFCToolBar::OnUpdateToolTips
//=============================================================================

//=============================================================================
// CMFCToolBar::OnUserToolTip
//=============================================================================

//=============================================================================
// CMFCToolBar::OnWindowPosChanged
//=============================================================================

//=============================================================================
// CMFCToolBar::OnWindowPosChanging
//=============================================================================

//=============================================================================
// CMFCToolBar::PreTranslateMessage
//=============================================================================

//=============================================================================
// CMFCToolBar::PrevMenu
//=============================================================================

//=============================================================================
// CMFCToolBar::ProcessCommand
//=============================================================================

//=============================================================================
// CMFCToolBar::RebuildAccelerationKeys
//=============================================================================

//=============================================================================
// CMFCToolBar::RedrawCustomizeButton
//=============================================================================

//=============================================================================
// CMFCToolBar::RedrawUnderlines (static)
//=============================================================================

//=============================================================================
// CMFCToolBar::RemoveAllButtons
//=============================================================================

//=============================================================================
// CMFCToolBar::RemoveButton
//=============================================================================

//=============================================================================
// CMFCToolBar::RemoveResetStateButton
//=============================================================================

//=============================================================================
// CMFCToolBar::RemoveStateFromRegistry
//=============================================================================

//=============================================================================
// CMFCToolBar::ResetAll (static)
//=============================================================================
// CMFCToolBar methods enabled by the corrected retail layout (see the layout
// chain rebuild: CBasePane 424 / CPane 1016 / CMFCToolBar 4944). Each function
// below was decoded from the retail mfc140u export (ordinal -> RVA -> objdump),
// and the member offsets the shipping code touches are exactly the ones
// transcribed into include/openmfc/afxmfc.h:
//
//   [rcx+0x10b8] 4280 m_bLocked          [rcx+0x1134] 4404 m_iButtonCapture
//   [rcx+0x10bc] 4284 m_bLargeIconsAreEnbaled
//   [rcx+0x10c8] 4296 m_bTextLabels      [rcx+0x1138] 4408 m_iHighlighted
//   [rcx+0x10ec] 4332 m_bMenuMode        [rcx+0x12f8] 4856 m_pBrotherToolBar
//   [rcx+0x0130]  304 m_pDockBarRow (inherited from CBasePane)
//
// Kept in a global_*.cpp file so the build's AUTO_EXCLUDES pass drops the
// generated stubs for these ordinals.

#include "openmfc/afxmfc.h"
#include "detail/MessageMapEntries.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// CMFCToolBar::m_bCustomizeMode is a protected static; it already has storage
// in feature_static_data.cpp under its exported name.
extern "C" std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;






// Implementations this unit calls that are defined with their own class.
extern "C" std::int32_t impl__m_bLargeIcons_CMFCToolBar__1HA;
extern "C" void* impl__m_pSelToolbar_CMFCToolBar__1PEAV1_EA;

namespace {
// The customize button paints outside its rectangle: the pipe style adds the
// extra size on the left and top, and the drop shadow follows on the right and
// bottom.
RECT CustomizeButtonBounds(CMFCToolBarButton& button, RECT bounds) {
    if (button.IsKindOf(impl__GetThisClass_CMFCCustomizeButton__SAPEAUCRuntimeClass__XZ())) {
        const auto& customize = static_cast<const openmfc::detail::cmfccustomizebutton::CZButton&>(button);
        if (customize.m_bIsPipeStyle) ::InflateRect(&bounds, customize.m_sizeExtra.cx, customize.m_sizeExtra.cy);
    }
    bounds.right += 10;
    bounds.bottom += 10;
    return bounds;
}
}
// The invalid area is the item's own invalidate rectangle, which an embedded
// control enlarges.
// Symbol: ?InvalidateButton@CMFCToolBar@@QEAAPEAVCMFCToolBarButton@@H@Z
extern "C" CMFCToolBarButton* MS_ABI
impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(
    CMFCToolBar* pThis, int iButton)
{
    if (!pThis) return nullptr;
    if (iButton < 0 || iButton >= pThis->GetCount()) return nullptr;

    CMFCToolBarButton* pButton = pThis->GetButton(iButton);

    RECT rect{};
    Callback(pThis, 0x6f0, &impl__GetInvalidateItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z)(pThis, iButton, &rect);
    if (pButton && pButton == pThis->m_pCustomizeBtn) rect = CustomizeButtonBounds(*pButton, rect);
    if (pThis->m_hWnd) ::InvalidateRect(pThis->m_hWnd, &rect, TRUE);
    return pButton;
}
extern "C" UIntList impl__m_lstBasicCommands_CMFCToolBar__1V__CList_II__A;
extern "C" BOOL MS_ABI impl__IsFrequentlyUsedCmd_CMFCCmdUsageCount__QEBAHI_Z(
    const openmfc::detail::CommandUsageCount*, UINT);

// Symbol: ?IsCommandRarelyUsed@CMFCToolBar@@SAHI@Z
extern "C" int MS_ABI impl__IsCommandRarelyUsed_CMFCToolBar__SAHI_Z(unsigned int nCmdID) {
    const auto& basic = impl__m_lstBasicCommands_CMFCToolBar__1V__CList_II__A;
    if (!basic.m_nCount || !openmfc::detail::CommandUsageCount::Trackable(nCmdID)) return FALSE;
    if (nCmdID == 0x427c || nCmdID == 0x427d || nCmdID == 0x4280 || UIntListFind(&basic, nCmdID))
        return FALSE;
    const auto* usage = reinterpret_cast<const openmfc::detail::CommandUsageCount*>(
        impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A);
    return !impl__IsFrequentlyUsedCmd_CMFCCmdUsageCount__QEBAHI_Z(usage, nCmdID);
}
// Symbol: ?IsLastCommandFromButton@CMFCToolBar@@SAHPEAVCMFCToolBarButton@@@Z
extern "C" int MS_ABI impl__IsLastCommandFromButton_CMFCToolBar__SAHPEAVCMFCToolBarButton___Z(
    CMFCToolBarButton* pButton) {
    const HWND child = pButton ? pButton->GetHwnd() : nullptr;
    if (!::IsWindow(child)) return FALSE;
    const auto* message = CWnd::GetCurrentMessage();
    return message && (message->hwnd == child || message->lParam == reinterpret_cast<LPARAM>(child));
}
// User toolbars are the ones whose control ID lies in the range given to
// CFrameWndEx/CMDIFrameWndEx::InitUserToolbars. The frame registered through
// AFXSetTopLevelFrame is asked first, then the toolbar's own top level frame.
// The frame's CFrameImpl is only used as the key of that range.
// Symbol: ?IsUserDefined@CMFCToolBar@@QEBAHXZ
extern "C" int MS_ABI impl__IsUserDefined_CMFCToolBar__QEBAHXZ(const CMFCToolBar* pThis)
{
    if (!pThis) return FALSE;

    auto* pFrame = static_cast<CFrameWnd*>(impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA);
    if (!pFrame) pFrame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis);
    if (!pFrame) return FALSE;

    const char* pImpl = nullptr;
    if (pFrame->IsKindOf(impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        pImpl = reinterpret_cast<const char*>(pFrame) + 0x590;   // CMDIFrameWndEx::m_Impl
    } else if (pFrame->IsKindOf(impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        pImpl = reinterpret_cast<const char*>(pFrame) + 0x1f0;   // CFrameWndEx::m_Impl
    } else {
        return FALSE;
    }
    return impl__IsUserDefinedToolbar_CFrameImpl__IEBAHPEBVCMFCToolBar___Z(pImpl, pThis);
}
extern "C" CMFCToolBarImages impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" CMFCToolBarImages impl__m_ColdImages_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" CMFCToolBarImages impl__m_DisabledImages_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" CMFCToolBarImages impl__m_LargeImages_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" CMFCToolBarImages impl__m_LargeColdImages_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" CMFCToolBarImages impl__m_LargeDisabledImages_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" CMFCToolBarImages impl__m_MenuImages_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" CMFCToolBarImages impl__m_DisabledMenuImages_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" BOOL impl__m_bAutoGrayInactiveImages_CMFCToolBar__1HA;
extern "C" int impl__m_nGrayImagePercentage_CMFCToolBar__1HA;
extern "C" UINT impl__AFX_WM_RESETTOOLBAR__3IA;
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t*, const wchar_t*);
extern "C" void MS_ABI impl__SetLockedSizes_CMFCToolBar__QEAAXUtagSIZE__0H_Z(CMFCToolBar*, SIZE, SIZE, BOOL);
extern "C" openmfc::detail::ButtonIndexMap impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A;

// Symbol: ?LoadBitmapEx@CMFCToolBar@@UEAAHAEAVCMFCToolBarInfo@@H@Z
extern "C" int MS_ABI impl__LoadBitmapEx_CMFCToolBar__UEAAHAEAVCMFCToolBarInfo__H_Z(
    CMFCToolBar* pThis, CMFCToolBarInfo& info, int bLocked) {
    if (!pThis) return FALSE;
    pThis->m_bLocked = bLocked;
    auto& hot = bLocked ? pThis->m_ImagesLocked : impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A;
    auto& cold = bLocked ? pThis->m_ColdImagesLocked : impl__m_ColdImages_CMFCToolBar__1VCMFCToolBarImages__A;
    if (!hot.Load(info.m_uiHotResID, nullptr, TRUE)) return FALSE;
    if (!bLocked) pThis->m_iImagesOffset = hot.GetResourceOffset(info.m_uiHotResID);
    if (info.m_uiColdResID) {
        if (!cold.Load(info.m_uiColdResID, nullptr, TRUE)) return FALSE;
    } else if (impl__m_bAutoGrayInactiveImages_CMFCToolBar__1HA && hot.CopyTo(cold)) {
        cold.GrayImages(impl__m_nGrayImagePercentage_CMFCToolBar__1HA);
    }
    const auto load = [&](UINT id, CMFCToolBarImages& local, CMFCToolBarImages& shared) {
        return !id || (bLocked ? local : shared).Load(id, nullptr, TRUE);
    };
    if (!load(info.m_uiDisabledResID, pThis->m_DisabledImagesLocked, impl__m_DisabledImages_CMFCToolBar__1VCMFCToolBarImages__A) ||
        !load(info.m_uiLargeHotResID, pThis->m_LargeImagesLocked, impl__m_LargeImages_CMFCToolBar__1VCMFCToolBarImages__A) ||
        !load(info.m_uiLargeColdResID, pThis->m_LargeColdImagesLocked, impl__m_LargeColdImages_CMFCToolBar__1VCMFCToolBarImages__A) ||
        !load(info.m_uiLargeDisabledResID, pThis->m_LargeDisabledImagesLocked, impl__m_LargeDisabledImages_CMFCToolBar__1VCMFCToolBarImages__A) ||
        !load(info.m_uiMenuResID, pThis->m_MenuImagesLocked, impl__m_MenuImages_CMFCToolBar__1VCMFCToolBarImages__A))
        return FALSE;
    // The locked menu-disabled branch in mfc140u reuses the ordinary menu
    // image strip and ID. Shared toolbars have a separate disabled strip.
    if (bLocked && info.m_uiMenuDisabledResID)
        return pThis->m_MenuImagesLocked.Load(info.m_uiMenuResID, nullptr, TRUE);
    return load(info.m_uiMenuDisabledResID, pThis->m_DisabledMenuImagesLocked,
                impl__m_DisabledMenuImages_CMFCToolBar__1VCMFCToolBarImages__A);
}
// Retail (0x18014e2b0): packs the six arguments into a stack CMFCToolBarInfo
//     cold = p1  hot = p0  disabled = p4  large* = 0  menu = p2  menuDisabled = p5
// and tail-calls virtual LoadBitmapEx(this, &info, bLocked = p3).
// Symbol: ?LoadBitmapW@CMFCToolBar@@UEAAHIIIHII@Z
extern "C" int MS_ABI impl__LoadBitmapW_CMFCToolBar__UEAAHIIIHII_Z(
    CMFCToolBar* pThis, unsigned int p0, unsigned int p1, unsigned int p2,
    int p3, unsigned int p4, unsigned int p5)
{
    if (!pThis) return 0;
    CMFCToolBarInfo info = {};
    info.m_uiColdResID          = p1;
    info.m_uiHotResID           = p0;
    info.m_uiDisabledResID      = p4;
    info.m_uiMenuResID          = p2;
    info.m_uiMenuDisabledResID  = p5;
    return openmfc::detail::Virtual<207>(impl__LoadBitmapEx_CMFCToolBar__UEAAHAEAVCMFCToolBarInfo__H_Z)(pThis, info, p3);
}
// Retail (0x180158520), transcribed:
//     strPath = AFXGetRegPath(L"MFCToolBars", lpszProfileName);   // 0x1800d2070
//     strKey.Format(L"%TsMFCToolBarParameters", strPath);         // 0x18000da00
//     CSettingsStoreSP sp; CSettingsStore& reg = sp.Create(FALSE, TRUE); // 0x18012a550
//     if (!reg.Open(strKey)) return FALSE;                        // vslot 0x30
//     return reg.Read(L"LargeIcons", CMFCToolBar::m_bLargeIcons); // vslot 0xb8
// (The three wide literals are the ones at 0x180342a60 / 0x180342ad8 /
// 0x180342b40; the destination is ?m_bLargeIcons@CMFCToolBar@@1HA at
// 0x1803be368.)
// (Re-read on mfc140u at RVA 0x158520: same shape; Create is 0x12a550, the
// CSettingsStoreSP owner is the two QWORDs at rsp+0x20/0x28 and its store is
// released through the deleting destructor at vslot 0x08 on the way out.
// Slots 0x30 / 0xb8 of the CSettingsStore vftable at 0x30e610 (mfc140u) are
// ?Open@ and ?Read@CSettingsStore@@UEAAHPEB_WAEAH@Z.)
// Implemented through the exported CSettingsStore / CSettingsStoreSP thunks
// with the hand-rolled owner object (SettingsStoreSP near the top of this
// file; the same pattern as featurepack/menu/CMFCPopupMenuBar.cpp).
// Deviation: OpenMFC's CSettingsStore is an in-memory map, so the value is
// only found if SaveParameters ran earlier in this process.
// Symbol: ?LoadLargeIconsState@CMFCToolBar@@SAHPEB_W@Z
extern "C" int MS_ABI impl__LoadLargeIconsState_CMFCToolBar__SAHPEB_W_Z(
    const wchar_t* lpszProfileName)
{
    const CString strKey = ToolBarParametersKey(lpszProfileName);

    SettingsStoreSP sp;
    void* pStore = sp.Create(FALSE, TRUE);
    if (!pStore) return FALSE;
    if (!openmfc::detail::Virtual<6>(impl__Open_CSettingsStore__UEAAHPEB_W_Z)(pStore, strKey.GetString())) return FALSE;

    // Read(LPCTSTR, int&) straight into the static, as retail does.
    return openmfc::detail::Virtual<23>(impl__Read_CSettingsStore__UEAAHPEB_WAEAH_Z)(
        pStore, L"LargeIcons", &impl__m_bLargeIcons_CMFCToolBar__1HA);
}
// Symbol: ?LoadLastOriginalState@CMFCToolBar@@MEAAHAEAVCSettingsStore@@@Z
extern "C" int MS_ABI impl__LoadLastOriginalState_CMFCToolBar__MEAAHAEAVCSettingsStore___Z(
    CMFCToolBar* pThis, CSettingsStore& store) {
    CObList previous;
    const bool loaded = store.Read(L"OriginalItems", previous);
    const BOOL changed = loaded && openmfc::detail::Virtual<270>(impl__SmartUpdate_CMFCToolBar__MEAAHAEBVCObList___Z)(pThis, previous);
    while (!previous.IsEmpty()) delete previous.RemoveHead();
    return changed;
}
// Retail (RVA 0x1582b0, mfc140u), fully transcribed:
//     CString strPath = AFXGetRegPath(L"MFCToolBars", lpszProfileName);        // 0xd2070
//     CString strKey;  strKey.Format(L"%TsMFCToolBarParameters", strPath);     // 0xda00
//     CSettingsStoreSP sp;  CSettingsStore& reg = sp.Create(FALSE, TRUE);      // 0x12a550
//     if (!reg.Open(strKey)) return FALSE;                                     // vslot 0x30
//     int nAnim = 0;
//     BOOL bRet = reg.Read(L"Tooltips",               m_bShowTooltips)        // vslot 0xb8, 0x3b1b64
//              && reg.Read(L"ShortcutKeys",           m_bShowShortcutKeys)    // 0x3b1b60
//              && reg.Read(L"LargeIcons",             m_bLargeIcons)          // 0x3be368
//              && reg.Read(L"MenuAnimation",          nAnim)
//              && reg.Read(L"RecentlyUsedMenus",      CMFCMenuBar::m_bRecentlyUsedMenus)   // 0x3b1b08
//              && reg.Read(L"MenuShadows",            CMFCMenuBar::m_bMenuShadows)         // 0x3b1b00
//              && reg.Read(L"ShowAllMenusAfterDelay", CMFCMenuBar::m_bShowAllMenusDelay)   // 0x3b1b04
//              && reg.Read(L"CommandsUsage",          m_UsageCount);          // vslot 0x90 (CObject&), 0x3b1fd0
//     CMFCPopupMenu::m_AnimationType = nAnim;   // 0x3be290 -- unconditional once Open succeeded
//     SetLargeIcons(m_bLargeIcons);             // 0x158990 -- likewise unconditional
//     return bRet;                              // then the owner's deleting-dtor release
// (Slots 0x30 / 0xb8 / 0x90 of the CSettingsStore vftable at 0x30e610 are Open,
// Read(LPCTSTR,int&) and Read(LPCTSTR,CObject&); the reads write the statics
// in place, so a failure part-way leaves the earlier ones updated.)
// Deviations: the CSettingsStoreSP owner is hand-rolled (SettingsStoreSP near
// the top of this file); OpenMFC's CSettingsStore is an in-memory map, so the
// values exist only if SaveParameters ran in this process, and its
// Read(CObject&) overload only reports whether a value is stored -- it
// deserialises nothing into m_UsageCount.
// Symbol: ?LoadParameters@CMFCToolBar@@SAHPEB_W@Z
extern "C" int MS_ABI impl__LoadParameters_CMFCToolBar__SAHPEB_W_Z(
    const wchar_t* lpszProfileName)
{
    const CString strKey = ToolBarParametersKey(lpszProfileName);

    SettingsStoreSP sp;
    void* pStore = sp.Create(FALSE, TRUE);
    if (!pStore) return FALSE;
    if (!openmfc::detail::Virtual<6>(impl__Open_CSettingsStore__UEAAHPEB_W_Z)(pStore, strKey.GetString())) return FALSE;

    // Each Read(LPCTSTR, int&) writes its target only on success, exactly as
    // retail's by-reference reads do, so the statics are passed directly.
    int nAnim = 0;
    const int bRet =
        openmfc::detail::Virtual<23>(impl__Read_CSettingsStore__UEAAHPEB_WAEAH_Z)(pStore, L"Tooltips", &impl__m_bShowTooltips_CMFCToolBar__1HA) &&
        openmfc::detail::Virtual<23>(impl__Read_CSettingsStore__UEAAHPEB_WAEAH_Z)(pStore, L"ShortcutKeys", &impl__m_bShowShortcutKeys_CMFCToolBar__1HA) &&
        openmfc::detail::Virtual<23>(impl__Read_CSettingsStore__UEAAHPEB_WAEAH_Z)(pStore, L"LargeIcons", &impl__m_bLargeIcons_CMFCToolBar__1HA) &&
        openmfc::detail::Virtual<23>(impl__Read_CSettingsStore__UEAAHPEB_WAEAH_Z)(pStore, L"MenuAnimation", &nAnim) &&
        openmfc::detail::Virtual<23>(impl__Read_CSettingsStore__UEAAHPEB_WAEAH_Z)(pStore, L"RecentlyUsedMenus", &impl__m_bRecentlyUsedMenus_CMFCMenuBar__1HA) &&
        openmfc::detail::Virtual<23>(impl__Read_CSettingsStore__UEAAHPEB_WAEAH_Z)(pStore, L"MenuShadows", &impl__m_bMenuShadows_CMFCMenuBar__1HA) &&
        openmfc::detail::Virtual<23>(impl__Read_CSettingsStore__UEAAHPEB_WAEAH_Z)(pStore, L"ShowAllMenusAfterDelay", &impl__m_bShowAllMenusDelay_CMFCMenuBar__1HA) &&
        openmfc::detail::Virtual<18>(impl__Read_CSettingsStore__UEAAHPEB_WAEAVCObject___Z)(
            pStore, L"CommandsUsage",
            reinterpret_cast<CObject*>(impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A));
    impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A = static_cast<std::uint32_t>(nAnim);
    impl__SetLargeIcons_CMFCToolBar__SAXH_Z(impl__m_bLargeIcons_CMFCToolBar__1HA);
    return bRet ? TRUE : FALSE;
}
// Symbol: ?LoadResetOriginalState@CMFCToolBar@@IEAAHAEAVCSettingsStore@@@Z
extern "C" int MS_ABI impl__LoadResetOriginalState_CMFCToolBar__IEAAHAEAVCSettingsStore___Z(
    CMFCToolBar* pThis, CSettingsStore& store) {
    CObList saved;
    if (store.Read(L"OrigResetItems", saved) && !saved.IsEmpty()) {
        auto& originals = pThis->m_OrigResetButtons;
        while (!originals.IsEmpty()) delete originals.RemoveHead();
        while (!saved.IsEmpty()) {
            std::unique_ptr<CObject> item(saved.RemoveHead());
            if (item && item->IsKindOf(RUNTIME_CLASS(CMFCToolBarButton))) {
                originals.AddTail(item.get());
                item.release();
            }
        }
    }
    while (!saved.IsEmpty()) delete saved.RemoveHead();
    return TRUE;
}
namespace {
bool ResourceSmartUpdateEnabled() {
    auto* app = AfxGetApp();
    return app && app->IsKindOf(RUNTIME_CLASS(CWinAppEx)) &&
           static_cast<CWinAppEx*>(app)->IsResourceSmartUpdate();
}

CString ToolbarSettingsKey(const wchar_t* profile, int index, UINT uiID) {
    const CString path = SettingsPath(L"MFCToolBars", profile);
    CString key;
    if (uiID == UINT(-1)) key.Format(L"%sMFCToolBar-%d", path.GetString(), index);
    else key.Format(L"%sMFCToolBar-%d%x", path.GetString(), index, uiID);
    return key;
}
}

// Symbol: ?LoadState@CMFCToolBar@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__LoadState_CMFCToolBar__UEAAHPEB_WHI_Z(
    CMFCToolBar* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID)
{
    if (!pThis) return FALSE;
    if (nIndex == -1) nIndex = impl__GetDlgCtrlID_CWnd__QEBAHXZ(pThis);
    SettingsStoreSP sp;
    auto* store = static_cast<CSettingsStore*>(sp.Create(FALSE, TRUE));
    if (!store || !store->Open(ToolbarSettingsKey(lpszProfileName, nIndex, uiID))) return FALSE;

    BYTE* data = nullptr;
    UINT size = 0;
    if (!store->Read(L"Buttons", &data, &size)) return FALSE;
    std::unique_ptr<BYTE[]> buffer(data);
    bool loaded = false;
    try {
        CMemFile file(data, size);
        CArchive archive(&file, CArchive::load);
        pThis->Serialize(archive);
        archive.Close();
        loaded = true;
    } catch (CException* error) {
        error->Delete();
    }
    impl__LoadResetOriginalState_CMFCToolBar__IEAAHAEAVCSettingsStore___Z(pThis, *store);
    if (loaded && ResourceSmartUpdateEnabled())
        openmfc::detail::Virtual<269>(impl__LoadLastOriginalState_CMFCToolBar__MEAAHAEAVCSettingsStore___Z)(pThis, *store);

    const int bResult = impl__LoadState_CPane__UEAAHPEB_WHI_Z(pThis, lpszProfileName, nIndex, uiID);
    openmfc::detail::Virtual<133>(impl__AdjustLayout_CMFCToolBar__UEAAXXZ)(pThis);
    if (pThis->m_pParentDockBar != nullptr && pThis->m_pDockBarRow != nullptr) {
        const int bHorz = (pThis->m_dwStyle & 0xa000u) != 0;
        CSize size(0, 0);
        openmfc::detail::Virtual<154>(impl__CalcFixedLayout_CMFCToolBar__UEAA_AVCSize__HH_Z)(pThis, &size, TRUE, bHorz);
        impl__ResizeRow_CDockSite__QEAAHPEAVCDockingPanesRow__HH_Z(
            pThis->m_pParentDockBar, pThis->m_pDockBarRow, bHorz ? size.cy : size.cx, TRUE);
    }
    return bResult;
}
// Symbol: ?LoadToolBarEx@CMFCToolBar@@UEAAHIAEAVCMFCToolBarInfo@@H@Z
extern "C" int MS_ABI impl__LoadToolBarEx_CMFCToolBar__UEAAHIAEAVCMFCToolBarInfo__H_Z(
    CMFCToolBar* pThis, unsigned int uiResID, CMFCToolBarInfo& info, int bLocked) {
    if (!pThis || !uiResID || uiResID > 0xffff) return FALSE;
    const auto type = MAKEINTRESOURCEW(241);
    const auto name = MAKEINTRESOURCEW(uiResID);
    HINSTANCE module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, type);
    HRSRC resource = ::FindResourceW(module, name, type);
    if (!resource) return FALSE;
    const size_t words = ::SizeofResource(module, resource) / sizeof(WORD);
    HGLOBAL data = ::LoadResource(module, resource);
    const auto* header = data ? static_cast<const WORD*>(::LockResource(data)) : nullptr;
    if (!header || words < 4 || header[0] != 1 || !header[1] || !header[2] || header[3] > words - 4)
        return FALSE;

    const SIZE image{header[1], header[2]};
    const SIZE button{image.cx + 6, image.cy + 6};
    if (bLocked) impl__SetLockedSizes_CMFCToolBar__QEAAXUtagSIZE__0H_Z(pThis, button, image, FALSE);
    else CMFCToolBar::SetSizes(button, image);
    if (!info.m_uiHotResID) info.m_uiHotResID = uiResID;
    if (!pThis->m_uiOriginalResID && !openmfc::detail::Virtual<207>(impl__LoadBitmapEx_CMFCToolBar__UEAAHAEAVCMFCToolBarInfo__H_Z)(
            pThis, info, bLocked)) {
        // A valid RT_TOOLBAR whose image load failed succeeds without
        // replacing the current buttons or their resource ID (mfc140u).
        return TRUE;
    }
    if (!bLocked) {
        int index = pThis->m_iImagesOffset;
        for (size_t i = 0; i < header[3]; ++i) {
            if (header[i + 4]) impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A.Add(header[i + 4], index++);
        }
    }
    std::vector<UINT> commands(header + 4, header + 4 + header[3]);
    pThis->m_uiOriginalResID = uiResID;
    if (!pThis->CMFCToolBar::SetButtons(commands.data(), header[3], TRUE)) {
        pThis->m_uiOriginalResID = 0;
        return FALSE;
    }
    return TRUE;
}
namespace {
BOOL OpenNeighbourMenu(CMFCToolBar* bar, int step) {
    if (!bar) return FALSE;
    int dropped = -1;
    auto* open = impl__GetDroppedDownMenu_CMFCToolBar__QEBAPEAVCMFCToolBarMenuButton__PEAH_Z(bar, &dropped);
    if (!open || open->IsExclusive()) return FALSE;

    const int count = bar->GetCount();
    for (int i = (dropped + step + count) % count; i != dropped; i = (i + step + count) % count) {
        auto* button = bar->GetButton(i);
        if (!button || !button->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton)) || (button->m_nStyle & 0x40000))
            continue;
        ChangeHotButton(*bar, i);   // closes the open menu and drops this one
        if (bar->GetButton(i) == button) SelectFirstPopupItem(static_cast<CMFCToolBarMenuButton&>(*button));
        break;
    }
    return TRUE;
}
}
// Moves from the dropped down menu to the next one that is enabled, wrapping at
// the end. FALSE when no menu is dropped down or the open one is exclusive.
// Symbol: ?NextMenu@CMFCToolBar@@UEAAHXZ
extern "C" int MS_ABI impl__NextMenu_CMFCToolBar__UEAAHXZ(CMFCToolBar* pThis)
{
    return OpenNeighbourMenu(pThis, 1);
}
// Symbol: ?NotifyControlCommand@CMFCToolBar@@MEAAHPEAVCMFCToolBarButton@@HH_K_J@Z
extern "C" int MS_ABI impl__NotifyControlCommand_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__HH_K_J_Z(
    CMFCToolBar* pThis, CMFCToolBarButton* pButton, int nNotifyCmd, int nCommand,
    unsigned long long wParam, long long lParam) {
    (void)wParam;
    if (!pThis || !pButton || (!nNotifyCmd && !pButton->NotifyCommand(nCommand))) return FALSE;
    HWND owner = pThis->m_hWndOwner ? pThis->m_hWndOwner : ::GetParent(pThis->m_hWnd);
    return owner && ::PostMessageW(owner, WM_COMMAND, MAKEWPARAM(pButton->m_nID, nCommand), lParam);
}
// A floating toolbar is laid out again, a docked one adjusts its size.
// Symbol: ?OnAfterButtonDelete@CMFCToolBar@@MEAAXXZ
extern "C" void MS_ABI impl__OnAfterButtonDelete_CMFCToolBar__MEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;
    if (IsFloatingToolbar(*pThis)) RelayoutToolbar(*pThis);
    else AdjustToolbarSize(*pThis);
}
// Retail (0x18015a0a0):
//     m_bFloating = FALSE;
//     hwndParent = GetParent(m_hWnd);
//     pParentWnd = CWnd::FromHandlePermanent(hwndParent);
//     if (pParentWnd) {
//         GetWindowRect(m_hWnd, &rc);
//         pParentWnd->ScreenToClient(&rc);
//         RedrawWindow(pParentWnd->m_hWnd, &rc, NULL, RDW_INVALIDATE|RDW_UPDATENOW);
//     }
// Symbol: ?OnAfterDock@CMFCToolBar@@MEAAXPEAVCBasePane@@PEBUtagRECT@@W4AFX_DOCK_METHOD@@@Z
extern "C" void MS_ABI impl__OnAfterDock_CMFCToolBar__MEAAXPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
    CMFCToolBar* pThis, CBasePane* /*pDockBar*/, const RECT* /*lpRect*/, int /*dockMethod*/)
{
    if (!pThis) return;
    pThis->m_bFloating = FALSE;

    CWnd* pParent = pThis->GetParent();
    if (!pParent) return;

    RECT rc;
    ::GetWindowRect(pThis->GetSafeHwnd(), &rc);
    pParent->ScreenToClient(&rc);
    pParent->RedrawWindow(&rc, nullptr, 0x105);
}
// A toolbar that starts floating is stretched to a single row and its mini-frame
// takes that size.
// Symbol: ?OnAfterFloat@CMFCToolBar@@MEAAXXZ
extern "C" void MS_ABI impl__OnAfterFloat_CMFCToolBar__MEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;
    impl__OnAfterFloat_CPane__UEAAXXZ(pThis);
    auto* frame = static_cast<CPaneFrameWnd*>(
        Callback(pThis, 0x460, &impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z)(pThis, FALSE));
    CSize size;
    Callback(pThis, 0x420, &impl__StretchPane_CMFCToolBar__UEAA_AVCSize__HH_Z)(pThis, &size, 32767, FALSE);
    if (frame) Callback(frame, 0x378, &impl__SizeToContent_CPaneFrameWnd__UEAAXXZ)(frame);
    pThis->m_bFloating = TRUE;
}
// CPane detaches the toolbar from its dock site. The toolbar is floating exactly
// when the new parent is a mini-frame.
// Symbol: ?OnBeforeChangeParent@CMFCToolBar@@MEAAXPEAVCWnd@@H@Z
extern "C" void MS_ABI impl__OnBeforeChangeParent_CMFCToolBar__MEAAXPEAVCWnd__H_Z(
    CMFCToolBar* pThis, CWnd* pWndNewParent, int bDelay)
{
    if (!pThis) return;
    impl__OnBeforeChangeParent_CPane__UEAAXPEAVCWnd__H_Z(pThis, pWndNewParent, bDelay);
    pThis->m_bFloating =
        (pWndNewParent != nullptr && pWndNewParent->IsKindOf(RUNTIME_CLASS(CPaneFrameWnd)))
            ? TRUE : FALSE;
}
// Retail (0x18015ac70):
//     GetClientRect(m_hWnd, &rcClient);
//     *pRect = button->m_rect;
//     if (button->m_bWrap && bHorz) {
//         pRect->left   = rcClient.left;
//         pRect->right  = rcClient.right;
//         pRect->top    = button->m_rect.bottom;
//         pRect->bottom = button->m_rect.bottom + 5;
//     }
// (The member reads are m_bWrap@0x14 and m_rect@0x68 in CMFCToolBarButton.)
// Symbol: ?OnCalcSeparatorRect@CMFCToolBar@@MEAAXPEAVCMFCToolBarButton@@AEAVCRect@@H@Z
extern "C" void MS_ABI impl__OnCalcSeparatorRect_CMFCToolBar__MEAAXPEAVCMFCToolBarButton__AEAVCRect__H_Z(
    CMFCToolBar* pThis, CMFCToolBarButton* pButton, CRect& rect, int bHorz)
{
    if (!pThis || !pButton) return;

    CRect rcClient;
    pThis->GetClientRect((struct tagRECT*)&rcClient);

    rect = pButton->m_rect;

    if (pButton->m_bWrap && bHorz) {
        rect.left   = rcClient.left;
        rect.right  = rcClient.right;
        rect.top    = pButton->m_rect.bottom;
        rect.bottom = pButton->m_rect.bottom + 5;
    }
}
// Drops every transient state: a stretch in progress, the pressed button and its
// capture, the hot button, and the mode of each button (menus close here).
// Symbol: ?OnCancelMode@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;
    impl__OnCancelMode_CPane__IEAAXXZ(pThis);

    if (pThis->m_bStretchButton) EndToolbarStretch(*pThis);

    if (pThis->m_iButtonCapture >= 0) {
        if (CMFCToolBarButton* pButton = pThis->GetButton(pThis->m_iButtonCapture)) {
            const UINT released = pButton->m_nStyle & ~(UINT(TBSTATE_PRESSED) << 16);
            if (::GetCapture() == pThis->GetSafeHwnd()) {
                ::ReleaseCapture();
                if (CWnd* previous = std::exchange(pThis->m_pWndLastCapture, nullptr)) ::SetCapture(previous->GetSafeHwnd());
            }
            SetToolbarButtonStyle(*pThis, pThis->m_iButtonCapture, released);
        }
    }

    pThis->m_iButtonCapture = -1;
    pThis->m_iHighlighted = -1;
    ChangeHotButton(*pThis, -1);

    for (int i = 0; i < pThis->GetCount(); ++i) ButtonOnCancelMode(pThis->GetButton(i));
    pThis->RedrawWindow(nullptr, nullptr, 0x505);
}
// Setting the hot button again clears it. While a menu is dropped down the
// highlight follows the hot button: the open menu closes and, when the new hot
// button is a menu, that one drops down instead. An exclusive menu stays open.
// A menu bar holding the focus reports its hot item to accessibility clients.
// Symbol: ?OnChangeHot@CMFCToolBar@@UEAAXH@Z
extern "C" void MS_ABI impl__OnChangeHot_CMFCToolBar__UEAAXH_Z(CMFCToolBar* pThis, int nHot)
{
    if (!pThis) return;
    pThis->m_iHot = pThis->m_iHot == nHot ? -1 : nHot;
    const int hot = pThis->m_iHot;
    auto* button = hot >= 0 ? pThis->GetButton(hot) : nullptr;

    if (button && pThis->IsKindOf(RUNTIME_CLASS(CMFCMenuBar)) && ::GetFocus() == pThis->GetSafeHwnd())
        ::NotifyWinEvent(EVENT_OBJECT_FOCUS, pThis->GetSafeHwnd(), OBJID_CLIENT, hot + 1);

    int dropped = -1;
    auto* open = impl__GetDroppedDownMenu_CMFCToolBar__QEBAPEAVCMFCToolBarMenuButton__PEAH_Z(pThis, &dropped);
    if (!open || open->IsExclusive()) return;
    if (!button) {
        pThis->m_iHot = -1;
        return;
    }

    const int previous = pThis->m_iHighlighted;
    pThis->m_iHighlighted = hot;
    if (dropped != hot) {
        open->OnCancelMode();
        if (button->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton))) button->OnClick(pThis, TRUE);
    }
    if (previous != hot) impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pThis, previous);
    impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pThis, hot);
    if (pThis->GetSafeHwnd()) ::UpdateWindow(pThis->GetSafeHwnd());
}
// The new manager decides whether toolbars are rounded. The toolbar then adjusts
// its size and refreshes its images. A locked or tabbed toolbar keeps its size.
// Symbol: ?OnChangeVisualManager@CMFCToolBar@@UEAAXXZ
extern "C" void MS_ABI impl__OnChangeVisualManager_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;

    pThis->m_bRoundShape = VisualManagerRoundsToolbar(*pThis);
    impl__SetRoundedRgn_CMFCToolBar__IEAAXXZ(pThis);

    if (!pThis->m_bLocked && !Callback(pThis, 0x2e8, &impl__IsTabbed_CPane__UEBAHXZ)(pThis)) {
        AdjustToolbarSize(*pThis);
        // The native control does not take part in the pane sizing above.
        if (IsExactly(pThis, RUNTIME_CLASS(CMFCToolBar))) pThis->AdjustLayout();
    }

    impl__UpdateImagesColor_CMFCToolBar__IEAAXXZ(pThis);
    pThis->RedrawWindow(nullptr, nullptr, 0x505);
}
namespace {
CMFCToolBarComboBoxButton* AsComboButton(CMFCToolBarButton* button) {
    return button && button->IsKindOf(RUNTIME_CLASS(CMFCToolBarComboBoxButton))
        ? static_cast<CMFCToolBarComboBoxButton*>(button) : nullptr;
}
CMFCToolBarDateTimeCtrl* AsDateTimeButton(CMFCToolBarButton* button) {
    return button && button->IsKindOf(RUNTIME_CLASS(CMFCToolBarDateTimeCtrl))
        ? static_cast<CMFCToolBarDateTimeCtrl*>(button) : nullptr;
}

}

extern "C" BOOL MS_ABI impl__EnableContextMenuItems_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__PEAVCMenu___Z(
    CMFCToolBar*, CMFCToolBarButton*, CMenu*);
extern "C" void MS_ABI impl__OnContextMenu_CPane__IEAAXPEAVCWnd__VCPoint___Z(CPane*, CWnd*, CPoint);
extern "C" BOOL MS_ABI impl__IsPureMenuButton_CMFCMenuBar__MEBAHPEAVCMFCToolBarButton___Z(
    const CMFCMenuBar*, CMFCToolBarButton*);
extern "C" void* MS_ABI impl__GetCmdMgr__YAPEAVCCommandManager__XZ();
extern "C" void MS_ABI impl__ClearCmdImage_CCommandManager__QEAAXI_Z(void*, UINT);

namespace {
enum ToolbarCommand : UINT {
    ResetCommand = 16910, CopyImageCommand, DeleteCommand, AppearanceCommand, ImageCommand,
    TextCommand, ImageTextCommand, StartGroupCommand, NewMenuCommand
};

CMFCToolBarImages* ToolbarUserImages() {
    return static_cast<CMFCToolBarImages*>(impl__m_pUserImages_CMFCToolBar__1PEAVCMFCToolBarImages__EA);
}

CUserTool* ToolbarUserTool(UINT command) {
    auto* tools = static_cast<CUserToolsManager*>(impl__afxUserToolsManager__3PEAVCUserToolsManager__EA);
    return tools ? tools->FindTool(command) : nullptr;
}

BOOL ToolbarMenuMode(CMFCToolBar& toolbar, CMFCToolBarButton* button) {
    if (toolbar.IsKindOf(RUNTIME_CLASS(CMFCMenuBar)))
        return openmfc::detail::Virtual<261>(impl__IsPureMenuButton_CMFCMenuBar__MEBAHPEAVCMFCToolBarButton___Z)(
            static_cast<CMFCMenuBar*>(&toolbar), button);
    return toolbar.IsPureMenuButton(button);
}

bool EditToolbarButton(CMFCToolBar& toolbar, CMFCToolBarButton* button) {
    CMFCToolBarButtonCustomizeDialog dlg(button, ToolbarUserImages(), &toolbar, 0,
                                         ToolbarMenuMode(toolbar, button));
    return dlg.DoModal() == IDOK;
}

void SetToolbarImageMode(CMFCToolBar& toolbar, BOOL text) {
    auto* button = toolbar.GetButton(toolbar.m_iSelected);
    if (!button) return;
    const BOOL oldText = button->m_bText, oldImage = button->m_bImage;
    button->m_bText = text;
    button->m_bImage = TRUE;
    if (button->GetImage() < 0 && !EditToolbarButton(toolbar, button)) {
        button->m_bText = oldText;
        button->m_bImage = oldImage;
        return;
    }
    if (text && button->m_strText.IsEmpty()) {
        openmfc::detail::Virtual<234>(impl__OnSetDefaultButtonText_CMFCToolBar__UEAAHPEAVCMFCToolBarButton___Z)(&toolbar, button);
        if (button->m_strText.IsEmpty()) {
            ::MessageBeep(UINT_MAX);
            button->m_bText = FALSE;
            button->m_bImage = TRUE;
        }
    }
    toolbar.CMFCToolBar::AdjustLayout();
    if (!text) openmfc::detail::Virtual<183>(impl__AdjustSizeImmediate_CPane__UEAAXH_Z)(&toolbar, TRUE);
}

void PopulateToolbarContextMenu(HMENU popup) {
    const struct { UINT id; const wchar_t* text; } commands[] = {
        {ResetCommand, L"&Reset"}, {CopyImageCommand, L"&Copy button image"},
        {DeleteCommand, L"&Delete"}, {AppearanceCommand, L"&Button appearance..."},
        {0, nullptr}, {ImageCommand, L"&Image only"}, {TextCommand, L"&Text only"},
        {ImageTextCommand, L"Image and te&xt"}, {0, nullptr},
        {StartGroupCommand, L"Be&gin a group"}, {NewMenuCommand, L"&New menu..."}
    };
    for (const auto& command : commands)
        ::AppendMenuW(popup, command.id ? MF_STRING : MF_SEPARATOR, command.id, command.text);
}
} // namespace

// A toolbar draws its buttons and handles the mouse itself. Only the internal bars
// of popup menus, Outlook bars, task panes and the image editor are still common
// controls. Those route their own mouse, size and paint messages.
namespace {
std::unordered_set<const CMFCToolBar*>& SelfDrawnBars() {
    static auto& bars = *new std::unordered_set<const CMFCToolBar*>;
    return bars;
}

std::unordered_set<const CMFCToolBar*>& CommonControlBars() {
    static auto& bars = *new std::unordered_set<const CMFCToolBar*>;
    return bars;
}

void PaintToolbarDragFeedback(const CMFCToolBar& toolbar, HDC hdc);
extern "C" void MS_ABI impl__OnLButtonDown_CPane__IEAAXIVCPoint___Z(CPane*, UINT, CPoint);
extern "C" void MS_ABI impl__OnLButtonUp_CPane__IEAAXIVCPoint___Z(CPane*, UINT, CPoint);
extern "C" void MS_ABI impl__OnMouseMove_CPane__IEAAXIVCPoint___Z(CPane*, UINT, CPoint);

bool DrawsItself(const CMFCToolBar* bar) { return SelfDrawnBars().count(bar) != 0; }

bool NeedsCommonControl(const CMFCToolBar& bar) {
    if (CommonControlBars().count(&bar)) return true;
    for (auto* type = bar.GetRuntimeClass(); type; type = type->m_pfnGetBaseClass ? type->m_pfnGetBaseClass() : nullptr)
        for (const char* name : {"CMFCPopupMenuBar", "CMFCOutlookBarPane", "CMFCOutlookBarToolBar",
                                 "CMFCTasksPaneToolBar", "CMFCImageEditorPaletteBar"})
            if (!std::strcmp(type->m_lpszClassName, name)) return true;
    return false;
}

void MS_ABI PaintBar(CMFCToolBar* bar) {
    if (!DrawsItself(bar)) {
        impl__Default_CWnd__IEAA_JXZ(bar);
        return;
    }
    PAINTSTRUCT paint{};
    const HDC window = ::BeginPaint(bar->m_hWnd, &paint);
    RECT client{};
    ::GetClientRect(bar->m_hWnd, &client);
    const HDC memory = window ? ::CreateCompatibleDC(window) : nullptr;
    const HBITMAP bitmap = memory ? ::CreateCompatibleBitmap(window, (std::max)(1L, client.right), (std::max)(1L, client.bottom)) : nullptr;
    const HDC target = bitmap ? memory : window;
    const HGDIOBJ previous = bitmap ? ::SelectObject(memory, bitmap) : nullptr;
    const RECT& update = paint.rcPaint;
    if (bitmap) ::IntersectClipRect(memory, update.left, update.top, update.right, update.bottom);
    if (target && !::IsRectEmpty(&update)) {
        CDC dc;
        dc.m_hDC = dc.m_hAttribDC = target;
        bar->DoPaint(&dc);
        dc.m_hDC = dc.m_hAttribDC = nullptr;
        PaintToolbarDragFeedback(*bar, target);
        if (bitmap) ::BitBlt(window, update.left, update.top, update.right - update.left, update.bottom - update.top,
                             memory, update.left, update.top, SRCCOPY);
    }
    if (bitmap) {
        ::SelectObject(memory, previous);
        ::DeleteObject(bitmap);
    }
    if (memory) ::DeleteDC(memory);
    ::EndPaint(bar->m_hWnd, &paint);
}

BOOL MS_ABI EraseBar(CMFCToolBar* bar, CDC*) {
    return DrawsItself(bar) || impl__Default_CWnd__IEAA_JXZ(bar) != 0;
}

// The borders and the gripper belong to the frame of the window.
void MS_ABI MeasureBarFrame(CMFCToolBar* bar, BOOL, NCCALCSIZE_PARAMS* sizes) {
    if (DrawsItself(bar))
        impl__CalcInsideRect_CPane__QEBAXAEAVCRect__H_Z(bar, &sizes->rgrc[0], ToolbarIsHorizontal(*bar));
    else impl__Default_CWnd__IEAA_JXZ(bar);
}

void MS_ABI PaintBarFrame(CMFCToolBar* bar) {
    auto* manager = DrawsItself(bar) ? CMFCVisualManager::GetInstance() : nullptr;
    if (!manager) {
        impl__Default_CWnd__IEAA_JXZ(bar);
        return;
    }
    const HDC window = ::GetWindowDC(bar->m_hWnd);
    if (!window) return;
    CRect frame, client;
    bar->GetWindowRect(frame);
    bar->GetClientRect(client);
    ::MapWindowPoints(bar->m_hWnd, nullptr, reinterpret_cast<POINT*>(static_cast<RECT*>(client)), 2);
    client.OffsetRect(-frame.left, -frame.top);
    frame.OffsetRect(-frame.left, -frame.top);
    ::ExcludeClipRect(window, client.left, client.top, client.right, client.bottom);
    CDC dc;
    dc.m_hDC = dc.m_hAttribDC = window;
    CRect border = frame;
    manager->OnDrawPaneBorder(&dc, bar, border);
    manager->OnFillBarBackground(&dc, bar, frame, CRect(0, 0, 0, 0), TRUE);
    if ((bar->m_dwStyle & CBRS_GRIPPER) && !IsFloatingToolbar(*bar)) {
        CRect inside = frame;
        const bool horizontal = ToolbarIsHorizontal(*bar);
        impl__CalcInsideRect_CPane__QEBAXAEAVCRect__H_Z(bar, inside, horizontal);
        CRect gripper = frame;
        if (horizontal) gripper.right = inside.left - bar->m_cxLeftBorder;
        else gripper.bottom = inside.top - bar->m_cxLeftBorder;
        manager->OnDrawBarGripper(&dc, gripper, horizontal, bar);
    }
    dc.m_hDC = dc.m_hAttribDC = nullptr;
    ::ReleaseDC(bar->m_hWnd, window);
}

// The gripper takes the mouse like the rest of the bar.
LRESULT MS_ABI HitBar(CMFCToolBar* bar, CPoint) {
    return DrawsItself(bar) ? HTCLIENT : impl__Default_CWnd__IEAA_JXZ(bar);
}

template<class... Args, class Handler>
void OwnOrDefault(CMFCToolBar* bar, Handler handler, Args... args) {
    if (DrawsItself(bar)) handler(bar, args...);
    else impl__Default_CWnd__IEAA_JXZ(bar);
}
void MS_ABI BarMouseMove(CMFCToolBar* bar, UINT flags, CPoint point);
void MS_ABI BarMouseLeave(CMFCToolBar* bar);
extern "C" void MS_ABI impl__OnMouseLeave_CMFCToolBar__IEAAXXZ(CMFCToolBar*);
void MS_ABI BarButtonDown(CMFCToolBar* bar, UINT flags, CPoint point);
void PressBarButton(CMFCToolBar& bar, UINT flags, CPoint point);
void ReleaseBarButton(CMFCToolBar& bar, UINT flags, CPoint point);
void MS_ABI BarButtonUp(CMFCToolBar* bar, UINT flags, CPoint point);
void MS_ABI BarDoubleClick(CMFCToolBar* bar, UINT flags, CPoint point);
void MS_ABI BarCancelMode(CMFCToolBar* bar);
void MS_ABI BarSize(CMFCToolBar* bar, UINT type, int cx, int cy);
}

void openmfc::detail::mfccore::UseCommonControl(CMFCToolBar& bar) { CommonControlBars().insert(&bar); }

#define TOOLBAR_HANDLER(message, signature, handler) \
    {message, 0, 0, 0, signature, openmfc::detail::docview::ViewHandler(&handler)},
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CMFCToolBar__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z(CMFCToolBar*, CDC*, CWnd*, unsigned int);
extern "C" void MS_ABI impl__OnSetFocus_CMFCToolBar__IEAAXPEAVCWnd___Z(CMFCToolBar*, CWnd*);
extern "C" void MS_ABI impl__OnSettingChange_CMFCToolBar__IEAAXIPEB_W_Z(CMFCToolBar*, unsigned int, const wchar_t*);
extern "C" void MS_ABI impl__OnShowWindow_CMFCToolBar__IEAAXHI_Z(CMFCToolBar*, int, unsigned int);

OPENMFC_BEGIN_MESSAGE_MAP(CMFCToolBar, CMFCBaseToolBar)
    TOOLBAR_HANDLER(0x19 /* any WM_CTLCOLOR message */, AfxSig_CTLCOLOR, impl__OnCtlColor_CMFCToolBar__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z)
    TOOLBAR_HANDLER(WM_SETFOCUS, AfxSig_v_W_v, impl__OnSetFocus_CMFCToolBar__IEAAXPEAVCWnd___Z)
    TOOLBAR_HANDLER(WM_SETTINGCHANGE, AfxSig_v_u_cs, impl__OnSettingChange_CMFCToolBar__IEAAXIPEB_W_Z)
    TOOLBAR_HANDLER(WM_SHOWWINDOW, AfxSig_v_u_u, impl__OnShowWindow_CMFCToolBar__IEAAXHI_Z)
    TOOLBAR_HANDLER(WM_PAINT, AfxSig_v_v_v, PaintBar)
    TOOLBAR_HANDLER(WM_ERASEBKGND, AfxSig_b_D_v, EraseBar)
    TOOLBAR_HANDLER(WM_NCCALCSIZE, AfxSig_v_b_NCCALCSIZEPARAMS, MeasureBarFrame)
    TOOLBAR_HANDLER(WM_NCPAINT, AfxSig_v_v_v, PaintBarFrame)
    TOOLBAR_HANDLER(WM_NCHITTEST, AfxSig_l_p, HitBar)
    TOOLBAR_HANDLER(WM_SIZE, AfxSig_v_u_ii, BarSize)
    TOOLBAR_HANDLER(WM_MOUSEMOVE, AfxSig_v_u_p, BarMouseMove)
    TOOLBAR_HANDLER(WM_MOUSELEAVE, AfxSig_v_v_v, BarMouseLeave)
    TOOLBAR_HANDLER(WM_LBUTTONDOWN, AfxSig_v_u_p, BarButtonDown)
    TOOLBAR_HANDLER(WM_LBUTTONUP, AfxSig_v_u_p, BarButtonUp)
    TOOLBAR_HANDLER(WM_LBUTTONDBLCLK, AfxSig_v_u_p, BarDoubleClick)
    TOOLBAR_HANDLER(WM_CANCELMODE, AfxSig_v_v_v, BarCancelMode)
    ON_NOTIFY_EX_RANGE(TTN_NEEDTEXTW, 0, 0xffff, &CMFCToolBar::OnNeedTipText)
    ON_REGISTERED_MESSAGE(impl__AFX_WM_UPDATETOOLTIPS__3IA, &CMFCToolBar::OnUpdateToolTips)
    ON_COMMAND_RANGE(ResetCommand, NewMenuCommand, &CMFCToolBar::OnToolbarCommand)
    ON_WM_CONTEXTMENU()
END_MESSAGE_MAP()
#undef TOOLBAR_HANDLER

BOOL CMFCToolBar::OnCommand(WPARAM wp, LPARAM lp) {
    if (impl__m_bCustomizeMode_CMFCToolBar__1HA && !m_bLocked) return CWnd::OnCommand(wp, lp);
    if (!lp && wp == IDCANCEL) {
        openmfc::detail::Virtual<219>(impl__RestoreFocus_CMFCToolBar__UEAAXXZ)(this);
        return TRUE;
    }
    const BOOL accelerator = !lp && wp == IDOK;
    HWND source = accelerator ? ::GetFocus() : reinterpret_cast<HWND>(lp);
    if (!source) return FALSE;
    for (int i = 0; i < GetCount(); ++i) {
        auto* button = GetButton(i);
        if (!button) continue;
        if (auto* combo = AsComboButton(button); combo && LOWORD(wp) == LOWORD(combo->m_nID) &&
            openmfc::detail::HandleToolBarComboCommand(*combo, source, HIWORD(wp))) return TRUE;
        const HWND control = button->GetHwnd();
        if (control && (control == source || ::IsChild(control, source)))
            return openmfc::detail::Virtual<249>(impl__NotifyControlCommand_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__HH_K_J_Z)(
                this, button, accelerator, accelerator ? 0 : HIWORD(wp), wp, lp);
    }
    return FALSE;
}

void CMFCToolBar::OnContextMenu(CWnd* source, CPoint point) {
    const BOOL customizing = impl__m_bCustomizeMode_CMFCToolBar__1HA;
    if (m_bLocked && customizing) {
        ::MessageBeep(UINT_MAX);
        return;
    }
    if (m_bStretchButton) return;
    openmfc::detail::Virtual<238>(impl__OnChangeHot_CMFCToolBar__UEAAXH_Z)(this, -1);
    if (!customizing) {
        impl__OnContextMenu_CPane__IEAAXPEAVCWnd__VCPoint___Z(this, source, point);
        return;
    }
    ::SetFocus(m_hWnd);
    CPoint local = point;
    ::ScreenToClient(m_hWnd, reinterpret_cast<POINT*>(&local));
    int hit = -1;
    for (int i = 0; i < GetCount(); ++i) {
        auto* item = GetButton(i);
        if (item && item->m_rect.PtInRect(local)) { hit = i; break; }
    }
    if (point.x == -1 && point.y == -1) {
        hit = m_iSelected;
        if (auto* item = GetButton(hit)) {
            point = item->m_rect.CenterPoint();
            ::ClientToScreen(m_hWnd, reinterpret_cast<POINT*>(&point));
        }
    }
    auto select = [](CMFCToolBar* toolbar, int index) {
        const int old = toolbar->m_iSelected;
        toolbar->m_iSelected = index;
        if (old >= 0) impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(toolbar, old);
        if (index >= 0) impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(toolbar, index);
    };
    if (auto* old = static_cast<CMFCToolBar*>(impl__m_pSelToolbar_CMFCToolBar__1PEAV1_EA); old && old != this)
        select(old, -1);
    impl__m_pSelToolbar_CMFCToolBar__1PEAV1_EA = this;
    select(this, hit);
    ::UpdateWindow(m_hWnd);
    auto* button = GetButton(hit);
    if (!button) return;
    if (!button->IsEditable()) {
        select(this, -1);
        ::UpdateWindow(m_hWnd);
        return;
    }
    if (!button->CanBeStored()) return;
    CMenu menu;
    constexpr UINT contextResource = 0x3ee6;
    if (!menu.LoadMenu(contextResource)) {
        if (!menu.CreatePopupMenu()) return;
        PopulateToolbarContextMenu(menu.GetSafeHmenu());
    }
    HMENU popup = ::GetSubMenu(menu.GetSafeHmenu(), 0);
    if (!popup) popup = menu.GetSafeHmenu();
    if (button->m_bLocked) ::EnableMenuItem(popup, ResetCommand, MF_GRAYED);
    if (!openmfc::detail::Virtual<260>(impl__EnableContextMenuItems_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__PEAVCMenu___Z)(
            this, button, CMenu::FromHandle(popup))) return;
    if (auto* preceding = GetButton(hit - 1); preceding && !preceding->IsVisible())
        ::EnableMenuItem(popup, StartGroupCommand, MF_GRAYED);
    ::TrackPopupMenu(popup, TPM_RIGHTBUTTON, point.x, point.y, 0, m_hWnd, nullptr);
}

// Symbol: ?OnCommand@CMFCToolBar@@MEAAH_K_J@Z
extern "C" int MS_ABI impl__OnCommand_CMFCToolBar__MEAAH_K_J_Z(
    CMFCToolBar* pThis, unsigned long long wParam, long long lParam) {
    return pThis && pThis->CMFCToolBar::OnCommand(wParam, lParam);
}
// Symbol: ?OnContextMenu@CMFCToolBar@@IEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnContextMenu_CMFCToolBar__IEAAXPEAVCWnd__VCPoint___Z(
    CMFCToolBar* pThis, CWnd* pWnd, CPoint point) {
    if (pThis) pThis->CMFCToolBar::OnContextMenu(pWnd, point);
}
// Symbol: ?OnCopyImage@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnCopyImage_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis) {
    if (!pThis) return;
    auto* button = pThis->GetButton(pThis->m_iSelected);
    if (!button) impl__AfxThrowInvalidArgException__YAXXZ();
    if (!button->m_bUserButton) {
        if (auto* tool = ToolbarUserTool(button->m_nID)) {
            tool->CopyIconToClipboard();
            return;
        }
    }
    auto* images = button->m_bUserButton ? ToolbarUserImages() : &impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A;
    if (!images) impl__AfxThrowInvalidArgException__YAXXZ();
    CWinApp* app = impl__AfxGetApp__YAPEAVCWinApp__XZ();
    if (app) impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(app);
    images->CopyImageToClipboard(button->GetImage());
    if (app) impl__EndWaitCursor_CCmdTarget__QEAAXXZ(app);
}
namespace {
void RegisterToolbarDropTarget(CMFCToolBar& toolbar) {
    if (!toolbar.m_bNoDropTarget && impl__AfxGetThreadState__YAPEAV_AFX_THREAD_STATE__XZ()->m_bNeedTerm)
        toolbar.m_DropTarget.Register(&toolbar);
}
}

// Retail (0x180151ff0).  The first call is CWnd::Default (0x18028ac80), not a
// base-class OnCreate -- an earlier revision of this comment said otherwise.
//     if (CWnd::Default() == -1) return -1;
//     afxGlobalData.Initialize() if not yet initialised;         // 0x18006a790
//     lazily LoadCursorW's 0x7904, 0x7905 and 0x7f86 into three afxGlobalData
//         cursor slots (0x1803c1778 / 0x1803c1780 / 0x1803c1790);
//     if (AFXGetParentFrame(this) != NULL)                       // 0x18006bd00
//         cache (frame->GetStyle() & 0x400000) in the global at 0x1803be390;
//     if (!m_bNoDropTarget && <module flag>) m_DropTarget.Register(this); // 0x1230
//     create the drag pen into m_penDrag (0x12c0) and the tooltip control into
//         m_pToolTip (0x12e8) with nType 2;
//     m_bRoundShape = GetVisualManager()->IsToolBarRoundShape(this); // 0x1118
//     if (m_bRoundShape) SetRoundedRgn(); else ::SetWindowRgn(m_hWnd, NULL, 0);
//     add this toolbar to the global toolbar list at 0x1803b2090;
//     return 0;
// Re-read on mfc140u (RVA 0x151ff0) for the details:
//   * the cursors are LoadCursorW(AfxFindResourceHandle(MAKEINTRESOURCE(id),
//     RT_GROUP_CURSOR /*0xc*/), id) for 0x7904 -> afxGlobalData+0x158 and
//     0x7905 -> +0x160, and LoadCursorW(NULL, IDC_SIZEALL) -> +0x170, each only
//     while its slot is NULL; every access re-runs the init gate (0x6a790);
//   * the RTL probe is `pFrame = g_pTopLevelFrame (0x3be1b8) ?: AFXGetParentFrame(this)
//     ->GetTopLevelFrame() (0x28e490)`, and CMFCToolBarImages::m_bIsRTL
//     (0x3be390) = pFrame->GetExStyle() (0x2a96c0) & WS_EX_LAYOUTRTL;
//   * the drop-target gate is `!m_bNoDropTarget && AfxGetThreadState()->
//     m_bNeedTerm` (0x1332a0, +0x1dc -- OLE initialised), then
//     m_DropTarget.Register(this) (m_pOwner store at +0x68, COleDropTarget::Register);
//   * the pen is ::CreatePen(PS_SOLID, 1, afxGlobalData+0x34) attached to
//     m_penDrag (CGdiObject::Attach 0x2a3ed0);
//   * the round-shape query is visual-manager vslot 0x188, IsToolbarRoundShape.
// Symbol: ?OnCreate@CMFCToolBar@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCToolBar__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMFCToolBar* pThis, LPCREATESTRUCTW lpCreateStruct)
{
    (void)lpCreateStruct;
    if (impl__Default_CWnd__IEAA_JXZ(pThis) == -1) return -1;

    struct CursorSlot { int off; UINT id; bool bResource; };
    static const CursorSlot kCursors[] = {
        { 0x158, 0x7904, true }, { 0x160, 0x7905, true }, { 0x170, 0x7f86 /*IDC_SIZEALL*/, false },
    };
    for (const CursorSlot& c : kCursors) {
        EnsureGlobalDataInitialized();
        if (GlobalDataPtr(c.off) != nullptr) continue;
        HINSTANCE hInst = c.bResource
            ? impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(MAKEINTRESOURCEW(c.id), MAKEINTRESOURCEW(12))
            : nullptr;
        HCURSOR hCur = ::LoadCursorW(hInst, MAKEINTRESOURCEW(c.id));
        EnsureGlobalDataInitialized();
        std::memcpy(GlobalDataBytes() + c.off, &hCur, sizeof hCur);
    }

    if (impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(pThis) != nullptr) {
        CFrameWnd* pFrame = static_cast<CFrameWnd*>(impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA);
        if (pFrame == nullptr)
            pFrame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(
                impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(pThis));
        if (pFrame != nullptr)
            impl__m_bIsRTL_CMFCToolBarImages__1HA =
                static_cast<std::int32_t>(impl__GetExStyle_CWnd__QEBAKXZ(pFrame) & WS_EX_LAYOUTRTL);
    }

    RegisterToolbarDropTarget(*pThis);

    EnsureGlobalDataInitialized();
    impl__Attach_CGdiObject__QEAAHPEAX_Z(
        &pThis->m_penDrag,
        ::CreatePen(PS_SOLID, 1, static_cast<COLORREF>(GlobalDataInt(0x34))));
    CTooltipManager::CreateToolTip(pThis->m_pToolTip, pThis, 2);

    pThis->m_bRoundShape = VisualManagerRoundsToolbar(*pThis);
    impl__SetRoundedRgn_CMFCToolBar__IEAAXXZ(pThis);

    (void)g_toolBarStates[pThis];
    RegisterToolbar(pThis);
    return 0;
}
// While customizing, an embedded control is painted with the brush its toolbar
// button supplies.
// Symbol: ?OnCtlColor@CMFCToolBar@@IEAAPEAUHBRUSH__@@PEAVCDC@@PEAVCWnd@@I@Z
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CMFCToolBar__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z(
    CMFCToolBar* pThis, CDC* pDC, CWnd* pWnd, unsigned int nCtlColor)
{
    if (!pThis) return nullptr;
    const HBRUSH standard = pThis->CWnd::OnCtlColor(pDC, pWnd, nCtlColor);
    const HWND control = pWnd ? pWnd->GetSafeHwnd() : nullptr;
    if (!control || !impl__m_bCustomizeMode_CMFCToolBar__1HA || pThis->m_bLocked) return standard;
    for (int i = 0; i < pThis->GetCount(); ++i) {
        auto* button = pThis->GetButton(i);
        if (!button || !button->IsOwnerOf(control)) continue;
        const HBRUSH brush = button->OnCtlColor(pDC, nCtlColor);
        return brush ? brush : standard;
    }
    return standard;
}
// Retail (0x180156490):
//     m_iButtonCapture = m_iHighlighted = m_iSelected = -1;
//     for (pButton : m_Buttons) {
//         pButton->vslot0xc0 (pButton);                // OnCancelMode()
//         if ((pButton->m_nStyle & 0x40000) == 0)
//             pButton->vslot0x140 (pButton, bCustomize == 0);
//     }
// Symbol: ?OnCustomizeMode@CMFCToolBar@@MEAAXH@Z
extern "C" void MS_ABI impl__OnCustomizeMode_CMFCToolBar__MEAAXH_Z(CMFCToolBar* pThis, int bCustomize)
{
    if (!pThis) return;

    if (!bCustomize && pThis->m_bStretchButton) EndToolbarStretch(*pThis);
    pThis->m_iButtonCapture = -1;
    pThis->m_iHighlighted = -1;
    pThis->m_iSelected = -1;

    const int nCount = pThis->GetCount();
    for (int i = 0; i < nCount; ++i) {
        CMFCToolBarButton* pButton = pThis->GetButton(i);
        if (!pButton) continue;
        pButton->OnCancelMode();
        if ((pButton->m_nStyle & 0x40000) == 0) EnableToolbarButtonControl(*pButton, !bCustomize);
    }
}
// Symbol: ?OnDestroy@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;
    UnregisterToolbar(pThis);
    pThis->m_DropTarget.Revoke();
    // The global toolbar-list unlink and base OnDestroy still need wiring.
    CTooltipManager::DeleteToolTip(pThis->m_pToolTip);
    if (impl__m_pLastHookedToolbar_CMFCToolBar__1PEAV1_EA == pThis) {
        impl__m_pLastHookedToolbar_CMFCToolBar__1PEAV1_EA = nullptr;
    }
}
// Retail (0x180152250):
//     if (m_bDisableCustomize) return 0;
//     m_iDragIndex = -1;
//     global drag flag (0x1803c2578) = 0;
//     return vslot0x7c0 (this, pDataObject, dwKeyState, point);   // OnDragOver
// Symbol: ?OnDragEnter@CMFCToolBar@@MEAAKPEAVCOleDataObject@@KVCPoint@@@Z
extern "C" unsigned long MS_ABI impl__OnDragEnter_CMFCToolBar__MEAAKPEAVCOleDataObject__KVCPoint___Z(
    CMFCToolBar* pThis, COleDataObject* pDataObject, unsigned long dwKeyState, CPoint point)
{
    if (!pThis || pThis->m_bDisableCustomize) return DROPEFFECT_NONE;
    pThis->m_iDragIndex = -1;
    SetDropSourceDeleteOnDrop(FALSE);
    return openmfc::detail::Virtual<248>(impl__OnDragOver_CMFCToolBar__MEAAKPEAVCOleDataObject__KVCPoint___Z)(
        pThis, pDataObject, dwKeyState, point);
}
// Retail (0x180158660):
//     CWnd::OnSetFocus(pOldWnd);
//     if (m_bLeaveFocus && pOldWnd && IsWindow(pOldWnd->m_hWnd) &&
//         !pOldWnd->IsKindOf(CMFCToolBar) &&
//         pOldWnd's parent is not a CMFCToolBar &&
//         this's parent is not a CMFCBaseTabCtrl)
//         m_hwndLastFocus = pOldWnd->m_hWnd;
// Symbol: ?OnSetFocus@CMFCToolBar@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CMFCToolBar__IEAAXPEAVCWnd___Z(
    CMFCToolBar* pThis, CWnd* pOldWnd)
{
    if (!pThis) return;

    impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(pThis, pOldWnd);

    if (!pThis->m_bLeaveFocus) return;
    if (!pOldWnd || !::IsWindow(pOldWnd->GetSafeHwnd())) return;
    if (pOldWnd->IsKindOf(RUNTIME_CLASS(CMFCToolBar))) return;

    CWnd* pParentOld = CWnd::FromHandle(::GetParent(pOldWnd->GetSafeHwnd()));
    if (pParentOld && pParentOld->IsKindOf(RUNTIME_CLASS(CMFCToolBar))) return;

    CWnd* pParentThis = CWnd::FromHandle(::GetParent(pThis->GetSafeHwnd()));
    if (pParentThis && pParentThis->IsKindOf(RUNTIME_CLASS(CMFCBaseTabCtrl))) return;

    pThis->m_hwndLastFocus = pOldWnd->GetSafeHwnd();
}
// A change of the non-client metrics, icon title font or work area rebuilds the
// shared fonts. Every toolbar hears about the fonts and this one is laid out.
// Symbol: ?OnSettingChange@CMFCToolBar@@IEAAXIPEB_W@Z
extern "C" void MS_ABI impl__OnSettingChange_CMFCToolBar__IEAAXIPEB_W_Z(
    CMFCToolBar* pThis, unsigned int wParam, const wchar_t* lpszSection)
{
    if (!pThis) return;
    impl__OnSettingChange_CBasePane__IEAAXIPEB_W_Z(pThis, wParam, lpszSection);
    if (wParam != SPI_SETICONTITLELOGFONT && wParam != SPI_SETNONCLIENTMETRICS && wParam != SPI_SETWORKAREA) return;

    impl__UpdateFonts_AFX_GLOBAL_DATA__QEAAXXZ(GlobalDataBytes());
    for (auto* bar : SnapshotToolBars()) {
        if (IsLiveToolbar(bar)) Callback(bar, 0x760, &impl__OnGlobalFontsChanged_CMFCToolBar__UEAAXXZ)(bar);
    }
    RelayoutToolbar(*pThis);
}
// While the customize dialog is open its toolbar list follows the visibility, and
// a toolbar holding the selected button gives the selection up.
// Symbol: ?OnShowWindow@CMFCToolBar@@IEAAXHI@Z
extern "C" void MS_ABI impl__OnShowWindow_CMFCToolBar__IEAAXHI_Z(
    CMFCToolBar* pThis, int bShow, unsigned int nStatus)
{
    (void)nStatus;
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);

    if (!impl__m_bCustomizeMode_CMFCToolBar__1HA || pThis->m_bLocked || !OpenMFC_g_pWndCustomize) return;
    impl__ShowToolBar_CMFCToolBarsCustomizeDialog__IEAAXPEAVCMFCToolBar__H_Z(OpenMFC_g_pWndCustomize, pThis, bShow);
    if (impl__m_pSelToolbar_CMFCToolBar__1PEAV1_EA == pThis) {
        impl__m_pSelToolbar_CMFCToolBar__1PEAV1_EA = nullptr;
        pThis->m_iSelected = -1;
    }
}
// Refreshes the rounded outline and the button positions. A floating toolbar also
// trims the system menu of its mini-frame: it cannot be minimized, maximized or
// restored, and Close is grayed when the toolbar may not be closed.
// Symbol: ?OnSize@CMFCToolBar@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCToolBar__IEAAXIHH_Z(
    CMFCToolBar* pThis, unsigned int nType, int cx, int cy)
{
    if (!pThis) return;

    impl__SetRoundedRgn_CMFCToolBar__IEAAXXZ(pThis);
    impl__OnSize_CBasePane__IEAAXIHH_Z(pThis, nType, cx, cy);
    if (impl__m_bCustomizeMode_CMFCToolBar__1HA != 0 && !pThis->m_bLocked)
        impl__OnCancelMode_CMFCToolBar__IEAAXXZ(pThis);
    if (!pThis->m_bInUpdateShadow) AdjustToolbarLocations(*pThis);

    if (!IsFloatingToolbar(*pThis)) return;
    auto* frame = impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(pThis);
    if (!frame || !frame->IsKindOf(RUNTIME_CLASS(CMiniFrameWnd))) return;
    const HMENU menu = ::GetSystemMenu(frame->GetSafeHwnd(), FALSE);
    if (!menu) return;
    for (UINT command : {SC_RESTORE, SC_MINIMIZE, SC_MAXIMIZE}) ::DeleteMenu(menu, command, MF_BYCOMMAND);
    if (!Callback(pThis, 0x3a0, &ToolbarCanBeClosed)(pThis))
        ::EnableMenuItem(menu, SC_CLOSE, MF_BYCOMMAND | MF_GRAYED);
}
// Refreshes the shared colors, the visual manager and the toolbar images.
// Symbol: ?OnSysColorChange@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;
    impl__UpdateSysColors_AFX_GLOBAL_DATA__QEAAXXZ(GlobalDataBytes());
    UpdateVisualManagerColors();
    impl__UpdateImagesColor_CMFCToolBar__IEAAXXZ(pThis);
    pThis->RedrawWindow(nullptr, nullptr, 0x505);
}
namespace {
bool LoadToolbarLabel(UINT command, CString& text) {
    wchar_t buffer[256]{};
    return impl__AfxLoadString__YAHIPEA_WI_Z(command, buffer, 256) &&
        impl__AfxExtractSubString__YAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_WH_W_Z(
            &text, buffer, 1, L'\n');
}

void AppendToolbarShortcut(const CMFCToolBar& toolbar, UINT command, CString& text) {
    if (!impl__m_bShowShortcutKeys_CMFCToolBar__1HA || !command || command == UINT(-1)) return;
    auto* frame = impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(&toolbar);
    if (!frame) return;
    auto* top = static_cast<CFrameWnd*>(impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA);
    if (!top) top = frame->GetTopLevelFrame();
    if (!top) return;
    CString keys;
    auto find = &impl__FindDefaultAccelerator_CKeyboardManager__SAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd__H_Z;
    if (find(command, &keys, top, TRUE) || find(command, &keys, top->GetActiveFrame(), FALSE)) {
        text += L" (";
        text += keys;
        text += L")";
    }
}
}

INT_PTR CMFCToolBar::OnToolHitTest(CPoint point, TOOLINFOW* info) const {
    if (!impl__m_bShowTooltips_CMFCToolBar__1HA) return -1;
    const auto child = CWnd::OnToolHitTest(point, info);
    if (child != -1) return child;

    using openmfc::detail::sdk::Callback;
    const int index = Callback(this, 0x730, &impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z)(
        const_cast<CMFCToolBar*>(this), point);
    auto* button = GetButton(index);
    if (!button) return -1;
    const UINT command = button->m_nID;
    const UINT id = command == UINT(-1) ? 0 : command;
    if (!info) return id;

    CString text;
    auto userTooltip = Callback(this, 0x768, &impl__OnUserToolTip_CMFCToolBar__UEBAHPEAVCMFCToolBarButton__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z);
    if (!userTooltip(this, button, text)) {
        auto* tools = static_cast<CUserToolsManager*>(impl__afxUserToolsManager__3PEAVCUserToolsManager__EA);
        if ((!id || button->m_bUserButton) && !button->m_strText.IsEmpty()) {
            text = button->m_strText;
            text.Remove(L'&');
        } else if (tools && tools->IsUserToolCmd(command)) {
            text = button->m_strText;
        } else {
            LoadToolbarLabel(command, text);
        }
    }
    if (text.IsEmpty()) return -1;
    AppendToolbarShortcut(*this, command, text);
    CString description;
    if (auto* frame = GetParentFrame(); frame && frame->GetSafeHwnd())
        frame->GetMessageString(command, description);
    CTooltipManager::SetTooltipText(info, m_pToolTip, 2, text, description.GetString());
    Callback(this, 0x6e8, &impl__GetItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z)(this, index, &info->rect);
    info->uId = id;
    info->hwnd = m_hWnd;
    return id;
}

// Symbol: ?OnToolHitTest@CMFCToolBar@@MEBA_JVCPoint@@PEAUtagTOOLINFOW@@@Z
extern "C" __int64 MS_ABI impl__OnToolHitTest_CMFCToolBar__MEBA_JVCPoint__PEAUtagTOOLINFOW___Z(
    const CMFCToolBar* pThis, CPoint point, TOOLINFOW* pTI) {
    return pThis ? pThis->CMFCToolBar::OnToolHitTest(point, pTI) : -1;
}
// Symbol: ?OnToolbarAppearance@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolbarAppearance_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis) {
    if (!pThis) return;
    auto* button = pThis->GetButton(pThis->m_iSelected);
    if (!button) return;
    if (button->m_strText.IsEmpty())
        openmfc::detail::Virtual<234>(impl__OnSetDefaultButtonText_CMFCToolBar__UEAAHPEAVCMFCToolBarButton___Z)(pThis, button);
    if (!EditToolbarButton(*pThis, button)) return;
    pThis->CMFCToolBar::AdjustLayout();
    openmfc::detail::Virtual<183>(impl__AdjustSizeImmediate_CPane__UEAAXH_Z)(pThis, TRUE);
    pThis->RedrawWindow(nullptr, nullptr, 0x505);
}
// Retail (0x180154210):
//     vslot0x6a8 (RemoveButton) with m_iSelected;
//     m_iSelected = -1;
//     tail-call vslot0x858 (OnAfterButtonDelete).
// Symbol: ?OnToolbarDelete@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolbarDelete_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;
    openmfc::detail::Virtual<213>(impl__RemoveButton_CMFCToolBar__UEAAHH_Z)(pThis, pThis->m_iSelected);
    pThis->m_iSelected = -1;
    openmfc::detail::Virtual<267>(impl__OnAfterButtonDelete_CMFCToolBar__MEAAXXZ)(pThis);
}
// Symbol: ?OnToolbarImage@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolbarImage_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis) {
    if (pThis) SetToolbarImageMode(*pThis, FALSE);
}
// Symbol: ?OnToolbarImageAndText@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolbarImageAndText_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis) {
    if (pThis) SetToolbarImageMode(*pThis, TRUE);
}
// Symbol: ?OnToolbarNewMenu@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolbarNewMenu_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis) {
    if (!pThis) return;
    auto button = std::make_unique<CMFCToolBarMenuButton>();
    button->m_bText = TRUE;
    button->m_bImage = FALSE;
    if (!EditToolbarButton(*pThis, button.get())) return;
    pThis->m_iSelected = openmfc::detail::Virtual<210>(impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z)(
        pThis, button.get(), pThis->m_iSelected);
    if (pThis->m_iSelected < 0) return;
    auto* inserted = button.release();
    pThis->CMFCToolBar::AdjustLayout();
    pThis->RedrawWindow(nullptr, nullptr, 0x505);
    inserted->OnClick(pThis, FALSE);
}
// Symbol: ?OnToolbarReset@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolbarReset_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis) {
    if (!pThis) return;
    auto* button = pThis->GetButton(pThis->m_iSelected);
    if (!button) return;
    const UINT id = button->m_nID;
    if (!ToolbarUserTool(id)) {
        const int image = impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A.Lookup(id);
        if (image >= 0) {
            button->m_bUserButton = FALSE;
            button->SetImage(image);
        }
        button->m_bImage = image >= 0;
    }
    button->m_bText = pThis->m_bMenuMode || !button->m_bImage;
    openmfc::detail::Virtual<234>(impl__OnSetDefaultButtonText_CMFCToolBar__UEAAHPEAVCMFCToolBarButton___Z)(pThis, button);
    pThis->CMFCToolBar::AdjustLayout();
    impl__ClearCmdImage_CCommandManager__QEAAXI_Z(impl__GetCmdMgr__YAPEAVCCommandManager__XZ(), id);
    pThis->RedrawWindow(nullptr, nullptr, 0x505);
}
// Symbol: ?OnToolbarStartGroup@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolbarStartGroup_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis) {
    if (!pThis) return;
    const int index = pThis->m_iSelected;
    if (index == 0) impl__AfxThrowInvalidArgException__YAXXZ();
    if (index > 0 && index < pThis->GetCount()) {
        auto* previous = pThis->GetButton(index - 1);
        if (previous && (previous->m_nStyle & kTbbsSeparator)) {
            if (previous->IsVisible()) openmfc::detail::Virtual<213>(impl__RemoveButton_CMFCToolBar__UEAAHH_Z)(pThis, index - 1);
        } else {
            ++pThis->m_iSelected;
            openmfc::detail::Virtual<212>(impl__InsertSeparator_CMFCToolBar__UEAAH_J_Z)(pThis, index);
        }
    }
    pThis->CMFCToolBar::AdjustLayout();
}
// Symbol: ?OnToolbarText@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolbarText_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis) {
    if (!pThis) return;
    auto* button = pThis->GetButton(pThis->m_iSelected);
    if (!button) return;
    button->m_bText = TRUE;
    button->m_bImage = FALSE;
    if (button->m_strText.IsEmpty())
        openmfc::detail::Virtual<234>(impl__OnSetDefaultButtonText_CMFCToolBar__UEAAHPEAVCMFCToolBarButton___Z)(pThis, button);
    if (button->m_strText.IsEmpty()) {
        ::MessageBeep(UINT_MAX);
        button->m_bText = FALSE;
        button->m_bImage = TRUE;
    }
    pThis->CMFCToolBar::AdjustLayout();
    openmfc::detail::Virtual<183>(impl__AdjustSizeImmediate_CPane__UEAAXH_Z)(pThis, TRUE);
}

void CMFCToolBar::OnToolbarCommand(UINT command) {
    switch (command) {
        case ResetCommand: impl__OnToolbarReset_CMFCToolBar__IEAAXXZ(this); break;
        case CopyImageCommand: impl__OnCopyImage_CMFCToolBar__IEAAXXZ(this); break;
        case DeleteCommand: impl__OnToolbarDelete_CMFCToolBar__IEAAXXZ(this); break;
        case AppearanceCommand: impl__OnToolbarAppearance_CMFCToolBar__IEAAXXZ(this); break;
        case ImageCommand: impl__OnToolbarImage_CMFCToolBar__IEAAXXZ(this); break;
        case TextCommand: impl__OnToolbarText_CMFCToolBar__IEAAXXZ(this); break;
        case ImageTextCommand: impl__OnToolbarImageAndText_CMFCToolBar__IEAAXXZ(this); break;
        case StartGroupCommand: impl__OnToolbarStartGroup_CMFCToolBar__IEAAXXZ(this); break;
        case NewMenuCommand: impl__OnToolbarNewMenu_CMFCToolBar__IEAAXXZ(this); break;
    }
}

// Symbol: ?OnUpdateCmdUI@CMFCToolBar@@UEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCToolBar__UEAAXPEAVCFrameWnd__H_Z(
    CMFCToolBar* pThis, CFrameWnd* pTarget, int bDisableIfNoHandler) {
    if (!pThis) return;
    auto* tools = static_cast<CUserToolsManager*>(impl__afxUserToolsManager__3PEAVCUserToolsManager__EA);
    CMFCToolBarCmdUI update(*pThis);
    for (UINT i = 0; i < update.m_nIndexMax; ++i) {
        auto* button = pThis->GetButton(i);
        if (!button) return;
        if (tools && tools->IsUserToolCmd(button->m_nID)) bDisableIfNoHandler = FALSE;
        update.Update(i, pTarget, bDisableIfNoHandler);
    }
    if (pTarget) impl__UpdateDialogControls_CWnd__QEAAXPEAVCCmdTarget__H_Z(
        pThis, pTarget, bDisableIfNoHandler && pThis->m_bDisableControlsIfNoHandler);
}
LRESULT CMFCToolBar::OnUpdateToolTips(WPARAM types, LPARAM) {
    if ((types & 2) && CTooltipManager::CreateToolTip(m_pToolTip, this, 2)) UpdateTooltips();
    return 0;
}

// Symbol: ?OnUpdateToolTips@CMFCToolBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnUpdateToolTips_CMFCToolBar__IEAA_J_K_J_Z(
    CMFCToolBar* pThis, unsigned long long wParam, long long lParam) {
    return pThis ? pThis->OnUpdateToolTips(wParam, lParam) : 0;
}
// Symbol: ?OnUserToolTip@CMFCToolBar@@UEBAHPEAVCMFCToolBarButton@@AEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__OnUserToolTip_CMFCToolBar__UEBAHPEAVCMFCToolBarButton__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CMFCToolBar* pThis, CMFCToolBarButton* pButton, CString& strText) {
    if (!pThis || !pButton) return FALSE;
    auto* frame = impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(pThis);
    if (frame && frame->IsKindOf(impl__GetThisClass_CMFCDropDownFrame__SAPEAUCRuntimeClass__XZ()))
        frame = impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(frame);
    if (!frame) return FALSE;
    unsigned slot;
    if (frame->IsKindOf(impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ()))
        slot = 0x400;
    else if (frame->IsKindOf(impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ()))
        slot = 0x3d8;
    else if (frame->IsKindOf(impl__GetThisClass_CMDIChildWndEx__SAPEAUCRuntimeClass__XZ()))
        slot = 0x3b8;
    else
        return FALSE;
    // The frame's inline default declines the request. SDK subclasses can supply the text.
    using Tooltip = BOOL (MS_ABI *)(CFrameWnd*, CMFCToolBarButton*, CString&);
    auto callback = openmfc::detail::sdk::Callback<Tooltip>(frame, slot, nullptr);
    return callback && callback(frame, pButton, strText);
}
// A toolbar that grew, or one hosted by a rebar band, is painted completely.
// Symbol: ?OnWindowPosChanged@CMFCToolBar@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanged_CMFCToolBar__IEAAXPEAUtagWINDOWPOS___Z(
    CMFCToolBar* pThis, WINDOWPOS* lpwndpos)
{
    if (!pThis || !lpwndpos) return;

    const CSize previous = pThis->m_sizeLast;
    pThis->m_sizeLast = CSize(lpwndpos->cx, lpwndpos->cy);
    impl__Default_CWnd__IEAA_JXZ(pThis);
    if (previous.cx < lpwndpos->cx || previous.cy < lpwndpos->cy || ParentIsRebar(*pThis))
        ::RedrawWindow(pThis->GetSafeHwnd(), nullptr, nullptr, 0x585);
    impl__RedrawCustomizeButton_CMFCToolBar__IEAAXXZ(pThis);
}
// A rebar resizes its bands without docking notifications, so the toolbar lays
// itself out for each new position.
// Symbol: ?OnWindowPosChanging@CMFCToolBar@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanging_CMFCToolBar__IEAAXPEAUtagWINDOWPOS___Z(
    CMFCToolBar* pThis, WINDOWPOS* lpwndpos)
{
    (void)lpwndpos;
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    if (ParentIsRebar(*pThis)) RelayoutToolbar(*pThis);
}
// Escape ends a stretch, or leaves the toolbar. With a menu dropped down only the
// focus goes back and the menu handles the key. AFX_WM_RESETRPROMPT asks whether
// to reset the toolbar. Mouse messages are relayed to the tooltip.
// Symbol: ?PreTranslateMessage@CMFCToolBar@@MEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCToolBar__MEAAHPEAUtagMSG___Z(
    CMFCToolBar* pThis, MSG* pMsg)
{
    if (!pThis || !pMsg) return 0;

    const UINT nMsg = pMsg->message;
    if (nMsg == WM_KEYDOWN && pMsg->wParam == VK_ESCAPE) {
        if (pThis->m_bStretchButton) {
            impl__OnCancelMode_CMFCToolBar__IEAAXXZ(pThis);
            return 1;
        }
        if (!impl__GetDroppedDownMenu_CMFCToolBar__QEBAPEAVCMFCToolBarMenuButton__PEAH_Z(pThis, nullptr))
            DeactivateToolbar(*pThis);
        RestoreToolbarFocus(*pThis);
        return 1;
    }
    if (nMsg == impl__AFX_WM_RESETRPROMPT__3IA) {
        impl__OnPromptReset_CMFCToolBar__IEAA_J_K_J_Z(pThis, pMsg->wParam, pMsg->lParam);
        return 1;
    }

    switch (nMsg) {
    case WM_NCLBUTTONDOWN: case WM_NCLBUTTONUP: case WM_NCRBUTTONDOWN: case WM_NCRBUTTONUP:
    case WM_NCMBUTTONDOWN: case WM_NCMBUTTONUP: case WM_SYSKEYDOWN: case WM_MOUSEMOVE:
    case WM_LBUTTONDOWN: case WM_LBUTTONUP: case WM_RBUTTONDOWN: case WM_RBUTTONUP: case WM_MBUTTONDOWN:
        if (HWND tip = pThis->m_pToolTip ? pThis->m_pToolTip->GetSafeHwnd() : nullptr)
            ::SendMessageW(tip, TTM_RELAYEVENT, 0, reinterpret_cast<LPARAM>(pMsg));
        break;
    }
    return impl__PreTranslateMessage_CBasePane__UEAAHPEAUtagMSG___Z(pThis, pMsg);
}
// The mirror of NextMenu, wrapping at the start.
// Symbol: ?PrevMenu@CMFCToolBar@@UEAAHXZ
extern "C" int MS_ABI impl__PrevMenu_CMFCToolBar__UEAAHXZ(CMFCToolBar* pThis)
{
    return OpenNeighbourMenu(pThis, -1);
}
// Symbol: ?ProcessCommand@CMFCToolBar@@QEAAHPEAVCMFCToolBarButton@@@Z
extern "C" int MS_ABI impl__ProcessCommand_CMFCToolBar__QEAAHPEAVCMFCToolBarButton___Z(
    CMFCToolBar* pThis, CMFCToolBarButton* pButton) {
    if (!pThis || !pButton || pButton->m_nID == 0 || pButton->m_nID == UINT_MAX) return FALSE;
    impl__AFXPlaySystemSound__YAXH_Z(1);
    impl__AddCmd_CMFCCmdUsageCount__QEAAXI_Z(impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A,
                                            pButton->m_nID);
    HWND owner = pThis->m_hWndOwner ? pThis->m_hWndOwner : ::GetParent(pThis->m_hWnd);
    if (owner) ::PostMessageW(owner, WM_COMMAND, pButton->m_nID, 0);
    return TRUE;
}
// Retail (0x1801563b0), transcribed:
//     m_AccelKeys.RemoveAll();                       // 0x1318, CMap::RemoveAll
//     for (pButton in m_Buttons) {
//         if (pButton->m_nStyle & kTbbsSeparator)  continue;
//         if (!pButton->m_bText)                   continue;
//         if (pButton->m_strText.GetLength() <= 0) continue;
//         p = ::wcschr(pButton->m_strText, L'&');  if (!p) continue;
//         i = p - pButton->m_strText;
//         if (i < 0 || i >= GetLength() - 1) continue;   // no char after the '&'
//         wch = pButton->m_strText[i + 1];
//         ::CharUpperW(&wch);
//         m_AccelKeys.SetAt(wch, pButton);
//     }
// (Re-read on mfc140u at RVA 0x1563b0: RemoveAll is the ICF-shared 0x1ba40,
// wcschr / CharUpperW are the IAT slots 0x2c7400 / 0x2c6d88, SetAt is the
// instantiation at 0x15bbe8; the `i + 1` bounds check before the character
// read is CSimpleStringT::operator[]'s and can only pass, so it is folded.)
// m_AccelKeys is populated in retail layout through the AccelMap helpers near
// the top of this file, so the CMFCPopupMenuBar::OnKey reader that walks the
// block by those offsets now finds the entries.  Deviation: the buttons come
// from the mfccore.cpp side table (GetCount / GetButton) rather than the
// m_Buttons CObList, which OpenMFC keeps empty.
// Symbol: ?RebuildAccelerationKeys@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__RebuildAccelerationKeys_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;
    AccelMap* pMap = AccelKeysOf(pThis);
    AccelMapRemoveAll(pMap);

    const int nCount = pThis->GetCount();
    for (int i = 0; i < nCount; ++i) {
        CMFCToolBarButton* pButton = pThis->GetButton(i);
        if (!pButton) break;                            // retail leaves the loop (0x1563e2 -> the ret at 0x156478) on a NULL element
        if (pButton->m_nStyle & 1u) continue;           // kTbbsSeparator
        if (!pButton->m_bText) continue;
        const int nLen = pButton->m_strText.GetLength();
        if (nLen <= 0) continue;
        const wchar_t* pszText = pButton->m_strText.GetString();
        const wchar_t* pAmp = ::wcschr(pszText, L'&');
        if (!pAmp) continue;
        const int iAmp = static_cast<int>(pAmp - pszText);
        if (iAmp < 0 || iAmp >= nLen - 1) continue;     // no character after the '&'
        wchar_t wch[2] = { pszText[iAmp + 1], L'\0' };
        ::CharUpperW(wch);
        AccelMapSetAt(pMap, static_cast<UINT>(wch[0]), pButton);
    }
}
// Repaints the customize button with the area it draws outside its rectangle.
// Symbol: ?RedrawCustomizeButton@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__RedrawCustomizeButton_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis || !pThis->GetSafeHwnd() || !pThis->m_pCustomizeBtn) return;
    const CRect bounds = pThis->m_pCustomizeBtn->GetInvalidateRect();
    const RECT rect = CustomizeButtonBounds(*pThis->m_pCustomizeBtn, *static_cast<const RECT*>(bounds));
    ::RedrawWindow(pThis->GetSafeHwnd(), &rect, nullptr, 0x505);
}
// Retail (0x18015b970), transcribed:
//     for (pPane in the global pane list at 0x1803b2098) {
//         if (pPane == NULL) break;
//         if (!pPane->IsKindOf(RUNTIME_CLASS(CMFCToolBar))) continue;   // 0x1803b15f8
//         if (CWnd::FromHandlePermanent(pPane->m_hWnd) == NULL) continue;
//         bAny = FALSE;
//         for (node = pBar->m_Buttons.head; node; node = node->next) {
//             pButton = node->data;  if (pButton == NULL) break;
//             if (pButton->m_nStyle & kTbbsSeparator)  continue;  // 0x28
//             if (!pButton->m_bText)                   continue;  // 0x0c
//             if (pButton->m_strText.GetLength() <= 0) continue;  // 0x38, len at -0x10
//             if (::wcschr(pButton->m_strText, L'&') == NULL) continue;
//             ::InvalidateRect(pBar->m_hWnd, &pButton->m_rect, TRUE);  // 0x68
//             bAny = TRUE;
//         }
//         if (bAny) ::UpdateWindow(pBar->m_hWnd);
//     }
// The three IAT slots resolve to USER32!InvalidateRect (0x1802c7128),
// USER32!UpdateWindow (0x1802c7300) and VCRUNTIME140!wcschr (0x1802c7400);
// 0x26 is L'&'.  Retail also computes the '&' offset in wchar units and skips
// a negative one, which is unreachable, so it is not reproduced.
//
// Symbol: ?RedrawUnderlines@CMFCToolBar@@SAXXZ
extern "C" void MS_ABI impl__RedrawUnderlines_CMFCToolBar__SAXXZ()
{
    for (auto* pBar : SnapshotToolBars()) {
        if (!IsLiveToolbar(pBar)) continue;
        const HWND hwnd = pBar->GetSafeHwnd();

        BOOL bAny = FALSE;
        const int nCount = pBar->GetCount();
        for (int i = 0; i < nCount; ++i) {
            CMFCToolBarButton* pButton = pBar->GetButton(i);
            if (!pButton) break;                       // retail breaks on a NULL element
            if (pButton->m_nStyle & 1u) continue;      // kTbbsSeparator
            if (!pButton->m_bText) continue;
            if (pButton->m_strText.IsEmpty()) continue;
            if (::wcschr(pButton->m_strText.GetString(), L'&') == nullptr) continue;

            ::InvalidateRect(hwnd, reinterpret_cast<const RECT*>(&pButton->m_rect), TRUE);
            bAny = TRUE;
        }

        if (bAny) {
            ::UpdateWindow(hwnd);
        }
    }
}
// Retail (0x18014ec50):
//     m_iButtonCapture = m_iHighlighted = m_iSelected = -1;
//     while (m_Buttons not empty) {
//         pButton = m_Buttons.RemoveHead();
//         pButton->vslot0xc0();            // OnCancelMode
//         delete pButton;                  // vslot 0x8
//     }
//     m_pCustomizeBtn = NULL;
// Re-read on mfc140u (RVA 0x14ec50): same.  OpenMFC keeps the live buttons in
// the mfccore.cpp side table that InsertButton / GetCount / GetButton use, so
// the loop runs over that list (an earlier revision drained only the always
// empty m_Buttons CObList and so left every button in place).  OnCancelMode is
// ButtonOnCancelMode (menu buttons reach their exported override).
// Symbol: ?RemoveAllButtons@CMFCToolBar@@UEAAXXZ
extern "C" void MS_ABI impl__RemoveAllButtons_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis)
{
    pThis->m_iButtonCapture = -1;
    pThis->m_iHighlighted = -1;
    pThis->m_iSelected = -1;
    std::vector<CMFCToolBarButton*>& buttons = SideButtons(pThis);
    while (!buttons.empty()) {
        CMFCToolBarButton* pButton = buttons.front();
        buttons.erase(buttons.begin());
        if (pButton) {
            ButtonOnCancelMode(pButton);
            DeleteSideButton(pThis, pButton);
        }
    }
    pThis->m_pCustomizeBtn = nullptr;
    pThis->m_Buttons.RemoveAll();
    HWND wnd = pThis->m_hWnd;
    if (wnd) {
        int count = static_cast<int>(::SendMessageW(wnd, TB_BUTTONCOUNT, 0, 0));
        while (count-- > 0) ::SendMessageW(wnd, TB_DELETEBUTTON, 0, 0);
    }
}

namespace {
bool RemoveLiveToolbarButton(CMFCToolBar& toolbar, ToolBarState& state, int index) {
    const int count = static_cast<int>(state.buttons.size());
    if (index < 0 || index >= count || (toolbar.m_pCustomizeBtn && index == count - 1)) return false;

    const auto eraseAt = [&](int position) {
        auto* button = state.buttons[position];
        if (toolbar.m_bStretchButton && toolbar.m_pDragButton == button) EndToolbarStretch(toolbar);
        state.buttons.erase(state.buttons.begin() + position);
        if (toolbar.m_pDragButton == button) toolbar.m_pDragButton = nullptr;
        for (int* current : {&toolbar.m_iSelected, &toolbar.m_iButtonCapture, &toolbar.m_iHighlighted}) {
            if (*current == position) *current = -1;
            else if (*current > position) --*current;
        }
        if (button && state.ownedButtons.erase(button)) {
            std::unique_ptr<CMFCToolBarButton> removed(button);
            removed->OnCancelMode();
        }
    };
    eraseAt(index);
    const auto isSeparator = [&](int position) {
        const auto* button = state.buttons[position];
        return button && (button->m_nStyle & TBSTYLE_SEP) != 0;
    };
    int tail = static_cast<int>(state.buttons.size()) - 1;
    if (tail >= 0 && toolbar.m_pCustomizeBtn && state.buttons[tail] == toolbar.m_pCustomizeBtn) --tail;
    while (tail > 0 && isSeparator(tail)) eraseAt(tail--);
    if (index > 0 && index < static_cast<int>(state.buttons.size()) &&
        isSeparator(index - 1) && isSeparator(index))
        eraseAt(index);
    SyncToolbarButtonList(toolbar);
    return true;
}
}
// Retail (RVA 0x14ecf0, mfc140u), transcribed:
//     if (iIndex >= m_Buttons.GetCount() || iIndex < 0) return FALSE;    // +0x11a0
//     pos = FindIndex(iIndex); if (!pos) return FALSE;
//     if (iIndex == count - 1 && m_pCustomizeBtn /*+0x1300*/) return FALSE;
//     pButton = GetAt(pos); m_Buttons.RemoveAt(pos);                     // 0x2320d0
//     pButton->OnCancelMode();                                           // button vslot 0xc0
//     delete pButton;                                                    // vslot 8, flag 1
//     for each of m_iSelected(+0x113c), m_iButtonCapture(+0x1134), m_iHighlighted(+0x1138):
//         == iIndex -> -1;  > iIndex (and >= 0) -> decrement
//     if (m_iHighlighted changed) OnChangeHot(m_iHighlighted);           // vslot 0x770
//     node = m_Buttons tail (skipping m_pCustomizeBtn);
//     while (node && node->prev && (node->data->m_nStyle & kTbbsSeparator))
//         { RemoveAt(node); delete data; node = prev; }                  // trailing separators
//     if (iIndex > 0 && iIndex < count && GetButton(iIndex-1) and GetButton(iIndex)
//         are both separators) RemoveButton(iIndex);                     // vslot 0x6a8
//     RebuildAccelerationKeys();                                         // 0x1563b0
//     return TRUE;
// OpenMFC keeps the live buttons in the mfccore.cpp side table that
// InsertButton / GetCount / GetButton use, so this removes from there (the
// m_Buttons CObList stays empty; an earlier revision removed from it and so
// never found anything).  Deviations: OnCancelMode is reached for menu buttons
// through the exported CMFCToolBarMenuButton body and is the empty base inline
// otherwise; OnChangeHot / RemoveButton are this file's exports, not dispatched.
// Symbol: ?RemoveButton@CMFCToolBar@@UEAAHH@Z
extern "C" int MS_ABI impl__RemoveButton_CMFCToolBar__UEAAHH_Z(CMFCToolBar* pThis, int iIndex)
{
    std::vector<CMFCToolBarButton*>& buttons = SideButtons(pThis);
    const int nCount = static_cast<int>(buttons.size());
    if (iIndex >= nCount || iIndex < 0) return FALSE;
    if (iIndex == nCount - 1 && pThis->m_pCustomizeBtn != nullptr) return FALSE;

    CMFCToolBarButton* pButton = buttons[iIndex];
    buttons.erase(buttons.begin() + iIndex);
    if (pThis->m_pDragButton == pButton) pThis->m_pDragButton = nullptr;
    ButtonOnCancelMode(pButton);
    DeleteSideButton(pThis, pButton);

    if (pThis->m_iSelected == iIndex) pThis->m_iSelected = -1;
    else if (iIndex < pThis->m_iSelected && pThis->m_iSelected >= 0) pThis->m_iSelected--;
    if (pThis->m_iButtonCapture == iIndex) pThis->m_iButtonCapture = -1;
    else if (iIndex < pThis->m_iButtonCapture && pThis->m_iButtonCapture >= 0) pThis->m_iButtonCapture--;
    bool bHotChanged = false;
    if (pThis->m_iHighlighted == iIndex) { pThis->m_iHighlighted = -1; bHotChanged = true; }
    else if (iIndex < pThis->m_iHighlighted && pThis->m_iHighlighted >= 0) {
        pThis->m_iHighlighted--; bHotChanged = true;
    }
    if (bHotChanged) openmfc::detail::Virtual<238>(impl__OnChangeHot_CMFCToolBar__UEAAXH_Z)(pThis, pThis->m_iHighlighted);

    // Trailing separators (never the first button, never the customize button).
    {
        std::vector<CMFCToolBarButton*>& v = SideButtons(pThis);
        int iNode = static_cast<int>(v.size()) - 1;
        if (iNode >= 0 && v[iNode] == pThis->m_pCustomizeBtn) --iNode;
        while (iNode > 0) {
            CMFCToolBarButton* p = v[iNode];
            if ((p->m_nStyle & kTbbsSeparator) == 0) break;
            v.erase(v.begin() + iNode);
            DeleteSideButton(pThis, p);
            --iNode;
        }
    }

    if (iIndex > 0 && iIndex < pThis->GetCount()) {
        CMFCToolBarButton* pPrev = pThis->GetButton(iIndex - 1);
        CMFCToolBarButton* pCur  = pThis->GetButton(iIndex);
        if ((pPrev->m_nStyle & kTbbsSeparator) && (pCur->m_nStyle & kTbbsSeparator))
            impl__RemoveButton_CMFCToolBar__UEAAHH_Z(pThis, iIndex);
    }

    RestoreNativeToolbarButtons(*pThis);
    impl__RebuildAccelerationKeys_CMFCToolBar__IEAAXXZ(pThis);
    return TRUE;
}
// Symbol: ?RemoveResetStateButton@CMFCToolBar@@IEAAHI@Z
extern "C" int MS_ABI impl__RemoveResetStateButton_CMFCToolBar__IEAAHI_Z(
    CMFCToolBar* pThis, unsigned int uiID) {
    if (!pThis) return FALSE;
    auto& originals = pThis->m_OrigResetButtons;
    for (auto pos = originals.GetHeadPosition(); pos != nullptr;) {
        const auto current = pos;
        auto* button = static_cast<CMFCToolBarButton*>(originals.GetNext(pos));
        if (button && button->m_nID == uiID) {
            originals.RemoveAt(current);
            delete button;
            return TRUE;
        }
    }
    return FALSE;
}
// Retail (0x180153880), transcribed:
//     strPath = AFXGetRegPath(L"MFCToolBars", lpszProfileName);   // 0x1800d2070
//     if (nIndex == -1) nIndex = GetDlgCtrlID();                  // 0x1802a99a0
//     strKey.Format(uiID == -1 ? L"%TsMFCToolBar-%d"              // 0x18000da00
//                              : L"%TsMFCToolBar-%d%x", strPath, nIndex, uiID);
//     CSettingsStoreSP sp; CSettingsStore& reg = sp.Create(FALSE, FALSE); // 0x18012a550
//     return reg.DeleteKey(strKey, FALSE);                        // vslot 0x48
// SaveState (below) now writes the MFCToolBar-* key into the store, and the
// CSettingsStoreSP owner is the hand-rolled SettingsStoreSP used by the other
// registry bodies in this file.
// Symbol: ?RemoveStateFromRegistry@CMFCToolBar@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__RemoveStateFromRegistry_CMFCToolBar__UEAAHPEB_WHI_Z(
    CMFCToolBar* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID)
{
    // Re-read on mfc140u (RVA 0x153880): after the key, the whole body is
    //     CSettingsStoreSP sp; return sp.Create(FALSE, FALSE).DeleteKey(strKey, FALSE);  // store vslot 0x48
    // ("%Ts" written as "%s", as in SaveState / LoadState.)
    CString strPath;
    impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
        &strPath, L"MFCToolBars", lpszProfileName);
    if (nIndex == -1) nIndex = impl__GetDlgCtrlID_CWnd__QEBAHXZ(pThis);
    CString strKey;
    if (uiID == static_cast<unsigned int>(-1))
        strKey.Format(L"%sMFCToolBar-%d", strPath.GetString(), nIndex);
    else
        strKey.Format(L"%sMFCToolBar-%d%x", strPath.GetString(), nIndex, uiID);

    SettingsStoreSP sp;
    void* pStore = sp.Create(FALSE, FALSE);
    if (!pStore) return FALSE;
    return openmfc::detail::Virtual<9>(impl__DeleteKey_CSettingsStore__UEAAHPEB_WH_Z)(pStore, strKey.GetString(), FALSE);
}
// Retail (0x1801594b0), transcribed:
//     CCommandManager::ClearAllCmdImages(&g_CmdManager);          // 0x18002f010
//     for (each entry of the CMap at 0x1803b1fa8)
//         CCommandManager::SetCmdImage(&g_CmdManager, uiCmd, iImage, FALSE); // 0x18002ef30
//     for (pBar in the global toolbar list at 0x1803b2098)
//         if (pBar->CanBeRestored())        // vslot 0x718
//             pBar->RestoreOriginalState(); // vslot 0x720
//
// Re-checked against mfc140.dll (the ANSI twin the disassembler reads), where
// ResetAll is at RVA 0x157b10.  Instruction for instruction it is:
//     CCommandManager::ClearAllCmdImages(&afxCommandManager);   // 0x2f0d0
//     for ((uiCmd, iImage) in CMFCToolBar::m_DefaultImages)     // CMap 0x3aaf90
//         afxCommandManager.SetCmdImage(uiCmd, iImage, FALSE);  // 0x2eff0
//     for (node = <all-toolbars CObList>.m_pNodeHead; node; node = node->pNext) {
//         CMFCToolBar* pBar = node->data;                       // node + 0x10
//         if (pBar == NULL) AfxThrowInvalidArgException();      // 0x225b80
//         if (pBar->CanBeRestored())        pBar->RestoreOriginalState();
//     }
// The two vtable byte offsets are 0x718 and 0x720; in mfc140.dll the
// CMFCToolBar vftable is at 0x180313618 (its slot 0 is
// ?GetThisClass@CMFCToolBar@@SAPEAUCRuntimeClass@@XZ), where 0x718 ->
// ?CanBeRestored@CMFCToolBar@@UEBAHXZ and 0x720 ->
// ?RestoreOriginalState@CMFCToolBar@@UEAAHXZ.
//
// Read the two vtable addresses used in this file carefully: they name the
// SAME class in two different binaries, and an earlier revision of this comment
// wrongly "corrected" one into the other.  0x1803157c8, quoted by the older
// comments here, is the CMFCToolBar vftable in mfc140u.dll (the Unicode DLL
// OpenMFC reimplements, and the one those comments take their 0x180xxxxxx RVAs
// from): its +0x710/+0x718/+0x720 hold 0x180153880/0x180156950/0x180156520,
// which are exactly the mfc140u RemoveStateFromRegistry / CanBeRestored /
// RestoreOriginalState RVAs cited elsewhere in this file.  0x180313618 is the
// same vftable in mfc140.dll, the ANSI twin that scratchpad/wf2/disas.py reads,
// and it is the right one to pair with an "mfc140.dll RVA" citation.  Neither
// address is wrong; they simply belong to different images.
//
extern "C" void MS_ABI impl__ClearAllCmdImages_CCommandManager__QEAAXXZ(void*);
extern "C" void MS_ABI impl__SetCmdImage_CCommandManager__QEAAXIHH_Z(void*, UINT, int, int);

// Symbol: ?m_DefaultImages@CMFCToolBar@@1V?$CMap@IIHH@@A
extern "C" openmfc::detail::ButtonIndexMap impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A{};

// Symbol: ?ResetAll@CMFCToolBar@@SAXXZ
extern "C" void MS_ABI impl__ResetAll_CMFCToolBar__SAXXZ()
{
    auto* manager = impl__GetCmdMgr__YAPEAVCCommandManager__XZ();
    impl__ClearAllCmdImages_CCommandManager__QEAAXXZ(manager);
    impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A.ForEach([&](UINT command, int image) {
        impl__SetCmdImage_CCommandManager__QEAAXIHH_Z(manager, command, image, FALSE);
    });
    using openmfc::detail::sdk::Callback;
    for (auto* bar : SnapshotToolBars()) {
        if (IsLiveToolbar(bar) && Callback(bar, 0x718, &impl__CanBeRestored_CMFCToolBar__UEBAHXZ)(bar))
            Callback(bar, 0x720, &impl__RestoreOriginalState_CMFCToolBar__UEAAHXZ)(bar);
    }
}
// The eight CMFCToolBarImages statics below are shared with other CMFCToolBar
// code through their exported symbols, so they keep plain (non-static)
// linkage; `extern "C"` plus an initializer in one declaration matches the
// house pattern in feature_static_data.cpp and keeps the object at the
// modeled 408-byte retail size.
// Symbol: ?m_Images@CMFCToolBar@@1VCMFCToolBarImages@@A
extern "C" CMFCToolBarImages impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A = CMFCToolBarImages();
// Symbol: ?m_ColdImages@CMFCToolBar@@1VCMFCToolBarImages@@A
extern "C" CMFCToolBarImages impl__m_ColdImages_CMFCToolBar__1VCMFCToolBarImages__A = CMFCToolBarImages();
// Symbol: ?m_DisabledImages@CMFCToolBar@@1VCMFCToolBarImages@@A
extern "C" CMFCToolBarImages impl__m_DisabledImages_CMFCToolBar__1VCMFCToolBarImages__A = CMFCToolBarImages();
// Symbol: ?m_DisabledMenuImages@CMFCToolBar@@1VCMFCToolBarImages@@A
extern "C" CMFCToolBarImages impl__m_DisabledMenuImages_CMFCToolBar__1VCMFCToolBarImages__A = CMFCToolBarImages();
// Symbol: ?m_LargeImages@CMFCToolBar@@1VCMFCToolBarImages@@A
extern "C" CMFCToolBarImages impl__m_LargeImages_CMFCToolBar__1VCMFCToolBarImages__A = CMFCToolBarImages();
// Symbol: ?m_LargeColdImages@CMFCToolBar@@1VCMFCToolBarImages@@A
extern "C" CMFCToolBarImages impl__m_LargeColdImages_CMFCToolBar__1VCMFCToolBarImages__A = CMFCToolBarImages();
// Symbol: ?m_LargeDisabledImages@CMFCToolBar@@1VCMFCToolBarImages@@A
extern "C" CMFCToolBarImages impl__m_LargeDisabledImages_CMFCToolBar__1VCMFCToolBarImages__A = CMFCToolBarImages();
// Symbol: ?m_MenuImages@CMFCToolBar@@1VCMFCToolBarImages@@A
extern "C" CMFCToolBarImages impl__m_MenuImages_CMFCToolBar__1VCMFCToolBarImages__A = CMFCToolBarImages();
// Only a toolbar docked at a dock site is rounded. Any other one has no region.
// Symbol: ?SetRoundedRgn@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__SetRoundedRgn_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;
    const HWND hwnd = pThis->GetSafeHwnd();
    if (!hwnd) return;

    HRGN region = nullptr;
    if (pThis->m_bRoundShape && Callback(pThis, 0x350, &ParentDockSite)(pThis)) {
        RECT rc{};
        ::GetWindowRect(hwnd, &rc);
        region = ::CreateRoundRectRgn(0, 0, rc.right - rc.left + 1, rc.bottom - rc.top + 1, 4, 4);
    }
    ::SetWindowRgn(hwnd, region, FALSE);   // the window owns the region
}
// Retail (0x18015b010) is exactly six stores; fully transcribed.
// Symbol: ?SetSiblingToolBar@CMFCToolBar@@QEAAXPEAV1@@Z
extern "C" void MS_ABI impl__SetSiblingToolBar_CMFCToolBar__QEAAXPEAV1__Z(
    CMFCToolBar* pThis, CMFCToolBar* pSibling)
{
    if (!pThis || !pSibling) return;

    pThis->m_pBrotherToolBar = pSibling;   // 0x12F8
    pThis->m_bHasBrother = 1;              // 0x110C
    pSibling->m_bHasBrother = 1;
    pSibling->m_pBrotherToolBar = pThis;
    pThis->m_bElderBrother = 1;            // 0x1110
    pSibling->m_bElderBrother = 0;
}
// Symbol: ?SetToolBarBtnText@CMFCToolBar@@QEAAXIPEB_WHH@Z
extern "C" void MS_ABI impl__SetToolBarBtnText_CMFCToolBar__QEAAXIPEB_WHH_Z(
    CMFCToolBar* pThis, unsigned int nIndex, const wchar_t* szText, int bShowText, int bShowImage) {
    if (!pThis) return;
    auto* button = pThis->GetButton(static_cast<int>(nIndex));
    if (!button) return;
    if (bShowText) {
        if (szText) button->m_strText = szText;
        else openmfc::detail::Virtual<234>(impl__OnSetDefaultButtonText_CMFCToolBar__UEAAHPEAVCMFCToolBarButton___Z)(pThis, button);
    }
    button->m_bImage = bShowImage;
    button->m_bText = bShowText;
}
// Symbol: ?SetTwoRowsWithSibling@CMFCToolBar@@QEAAXXZ
extern "C" void MS_ABI impl__SetTwoRowsWithSibling_CMFCToolBar__QEAAXXZ(CMFCToolBar* pThis) {
    if (!pThis || !pThis->m_bHasBrother || !pThis->m_pBrotherToolBar || !pThis->m_pDockBarRow) return;
    auto* sibling = pThis->m_pBrotherToolBar;
    if (pThis->m_pDockBarRow != sibling->m_pDockBarRow) return;
    auto* upper = pThis->m_bElderBrother ? pThis : sibling;
    auto* lower = pThis->m_bElderBrother ? sibling : pThis;
    auto* site = reinterpret_cast<CDockSite*>(lower->m_pParentDockBar);
    if (!site || !site->m_lstDockBarRows.Find(reinterpret_cast<CObject*>(lower->m_pDockBarRow)).pNode) return;
    auto* existing = lower->m_pDockBarRow;
    openmfc::detail::Virtual<11>(impl__RemovePane_CDockingPanesRow__UEAAXPEAVCPane___Z)(existing, upper);
    const CSize size = upper->CMFCToolBar::CalcFixedLayout(FALSE, TRUE);
    auto pos = site->m_lstDockBarRows.Find(reinterpret_cast<CObject*>(existing));
    if (!pos.pNode) return;
    void* row = impl__AddRow_CDockSite__QEAAPEAVCDockingPanesRow__PEAU__POSITION__H_Z(
        site, pos.pNode, size.cy);
    if (!row) {
        openmfc::detail::Virtual<9>(impl__AddPane_CDockingPanesRow__UEAAXPEAVCPane__W4AFX_DOCK_METHOD__PEBUtagRECT__H_Z)(
            existing, upper, 5, nullptr, FALSE);
        return;
    }
    openmfc::detail::Virtual<9>(impl__AddPane_CDockingPanesRow__UEAAXPEAVCPane__W4AFX_DOCK_METHOD__PEBUtagRECT__H_Z)(
        row, upper, 5, nullptr, FALSE);
    void* deferred = ::BeginDeferWindowPos(10);
    impl__MovePane_CDockingPanesRow__QEAAXPEAVCPane__HAEAPEAX_Z(
        pThis->m_pDockBarRow, pThis, 0, &deferred);
    if (deferred) ::EndDeferWindowPos(static_cast<HDWP>(deferred));
}
// Symbol: ?SetUserImages@CMFCToolBar@@SAHPEAVCMFCToolBarImages@@@Z
extern "C" int MS_ABI impl__SetUserImages_CMFCToolBar__SAHPEAVCMFCToolBarImages___Z(
    CMFCToolBarImages* pImages) {
    if (!pImages) impl__AfxThrowInvalidArgException__YAXXZ();
    const auto size = pImages->GetImageSize();
    const auto expected = impl__m_sizeImage_CMFCToolBar__1VCSize__A;
    if (!pImages->GetImageWell() || size.cx != expected.cx || size.cy != expected.cy) return FALSE;
    impl__m_pUserImages_CMFCToolBar__1PEAVCMFCToolBarImages__EA = pImages;
    return TRUE;
}
// Symbol: ?ShowCommandMessageString@CMFCToolBar@@MEAAXI@Z
extern "C" void MS_ABI impl__ShowCommandMessageString_CMFCToolBar__MEAAXI_Z(
    CMFCToolBar* pThis, unsigned int nID) {
    if (!pThis || impl__m_hookMouseHelp_CMFCToolBar__1PEAUHHOOK____EA) return;
    HWND owner = pThis->m_hWndOwner ? pThis->m_hWndOwner : ::GetParent(pThis->m_hWnd);
    if (!owner) return;
    UINT prompt = nID;
    if (nID == UINT_MAX || nID == UINT(-20)) prompt = 0xe001; // AFX_IDS_IDLEMESSAGE
    else if (nID - 0xf000 <= 0x1ef) prompt = 0xef00 + ((nID - 0xf000) >> 4);
    else if (nID >= 0xff00) prompt = 0xef1f; // AFX_IDS_MDICHILD
    ::SendMessageW(owner, 0x0362 /* WM_SETMESSAGESTRING */, prompt, 0);
}
namespace {
struct ToolbarDC {
    std::unique_ptr<CClientDC> local;
    CDC* dc;
    HGDIOBJ font = nullptr;
    ToolbarDC(CMFCToolBar& bar, CDC* supplied) : dc(supplied) {
        if (supplied) return;
        local = std::make_unique<CClientDC>(bar.m_hWnd ? static_cast<CWnd*>(&bar) : nullptr);
        dc = local.get();
        HFONT selected = bar.m_hWnd ? reinterpret_cast<HFONT>(::SendMessageW(bar.m_hWnd, WM_GETFONT, 0, 0)) : nullptr;
        font = ::SelectObject(dc->GetSafeHdc(), selected ? selected : ::GetStockObject(DEFAULT_GUI_FONT));
    }
    ~ToolbarDC() {
        if (font) ::SelectObject(dc->GetSafeHdc(), font);
    }
};

constexpr int toolbarRowGap = 5;

// A wrapped separator is the break itself. It has no additional width at the
// end of a row. A vertically docked toolbar uses a single column.
CSize MeasureToolbar(CMFCToolBar& bar, bool vertical, bool arrange) {
    if (!bar.GetCount()) return DrawsItself(&bar) ? bar.GetButtonSize() : CSize(0, 0);
    ToolbarDC draw(bar, nullptr);
    const CSize size = DrawsItself(&bar) ? CSize(bar.GetColumnWidth(), bar.GetRowHeight()) : bar.GetButtonSize();
    int x = vertical ? 0 : 1, y = vertical ? 1 : 0;
    int row = 0, right = 0, bottom = 0;
    for (int i = 0; i < bar.GetCount(); ++i) {
        auto* button = bar.GetButton(i);
        if (!button) continue;
        if (!button->m_bVisible || button->m_bIsHidden) {
            if (arrange) button->m_rect.SetRectEmpty();
            continue;
        }
        SIZE measured = button->OnCalculateSize(draw.dc, size, !vertical);
        const bool separator = (button->m_nStyle & TBSTYLE_SEP) != 0;
        if (!vertical && separator && (button->m_bWrap || x == 1)) measured.cx = 0;
        if (!vertical && bar.m_bDrawTextLabels) measured.cy = (std::max)(measured.cy, LONG(bar.m_nMaxBtnHeight));
        CRect bounds(x, y, x + measured.cx, y + measured.cy);
        if (arrange) {
            button->m_bHorz = !vertical;
            button->m_rect = bounds;
            button->OnMove();
        }
        right = (std::max)(right, int(bounds.right));
        bottom = (std::max)(bottom, int(bounds.bottom));
        row = (std::max)(row, int(measured.cy));
        if (vertical) y = bounds.bottom;
        else if (button->m_bWrap) {
            y += row + toolbarRowGap;
            x = 1;
            row = 0;
        } else x = bounds.right;
    }
    return CSize(right, bottom);
}

int WrapToolbar(CMFCToolBar& bar, int width, int height, CDC* supplied, int column, int row) {
    ToolbarDC draw(bar, supplied);
    CSize size = bar.GetButtonSize();
    if (column > 0) size.cx = column;
    if (row > 0) size.cy = row;
    const bool horizontal = ToolbarIsHorizontal(bar);
    int x = 0, y = 0, lines = 1;
    CMFCToolBarButton* previous = nullptr;
    for (int i = 0; i < bar.GetCount(); ++i) {
        auto* button = bar.GetButton(i);
        if (!button) continue;
        button->m_bWrap = FALSE;
        if (!button->m_bVisible || button == bar.m_pCustomizeBtn) continue;
        SIZE measured = button->OnCalculateSize(draw.dc, size, horizontal);
        const bool separator = (button->m_nStyle & TBSTYLE_SEP) != 0;
        if (!x && separator) measured = {};
        if (x + measured.cx > width && y + measured.cy < height && !separator && previous) {
            previous->m_bWrap = TRUE;
            x = 0;
            y += measured.cy + toolbarRowGap;
            ++lines;
        }
        previous = button;
        x += measured.cx;
    }
    return lines;
}

void SizeToolbar(CMFCToolBar& bar, int length, BOOL vertical) {
    if (!bar.GetCount()) return;
    ToolbarDC draw(bar, nullptr);
    const auto wrap = [&](int width) { return WrapToolbar(bar, width, 32767, draw.dc, -1, -1); };
    // Pick the narrowest arrangement that fits the height or preserves the
    // number of rows obtained at the requested width.
    const int lines = wrap(vertical ? 32767 : length);
    int first = 0;
    int last = vertical ? bar.CalcSize(FALSE).cx : length;
    while (first < last) {
        int middle = first + (last - first) / 2;
        int rows = wrap(middle);
        if (vertical ? bar.CalcSize(FALSE).cy > length : rows > lines)
            first = middle + 1;
        else last = middle;
    }
    wrap(first);
    if (!vertical) wrap(bar.CalcSize(FALSE).cx);
}
}

// Symbol: ?SizeToolBar@CMFCToolBar@@IEAAXHH@Z
extern "C" void MS_ABI impl__SizeToolBar_CMFCToolBar__IEAAXHH_Z(
    CMFCToolBar* pThis, int length, BOOL vertical) {
    if (pThis) SizeToolbar(*pThis, length, vertical);
}
extern "C" int MS_ABI impl__InsertResetStateButton_CMFCToolBar__IEAAHAEBVCMFCToolBarButton__H_Z(
    CMFCToolBar*, const CMFCToolBarButton*, int);
extern "C" int MS_ABI impl__InsertButton_CMFCToolBar__UEAAHAEBVCMFCToolBarButton___J_Z(
    CMFCToolBar*, const CMFCToolBarButton*, INT_PTR);

namespace {
std::vector<const CMFCToolBarButton*> ButtonSnapshot(const CObList& list) {
    std::vector<const CMFCToolBarButton*> result;
    result.reserve(static_cast<size_t>(list.GetCount()));
    for (auto pos = list.GetHeadPosition(); pos != nullptr;) {
        auto* item = list.GetNext(pos);
        if (item && item->IsKindOf(RUNTIME_CLASS(CMFCToolBarButton)))
            result.push_back(static_cast<const CMFCToolBarButton*>(item));
    }
    return result;
}
}

// Symbol: ?SmartUpdate@CMFCToolBar@@MEAAHAEBVCObList@@@Z
extern "C" int MS_ABI impl__SmartUpdate_CMFCToolBar__MEAAHAEBVCObList___Z(
    CMFCToolBar* toolbar, const CObList& previous) {
    if (!toolbar) return FALSE;
    const auto oldItems = ButtonSnapshot(previous);
    const auto current = ButtonSnapshot(toolbar->m_OrigButtons);
    const auto contains = [](const auto& items, const CMFCToolBarButton* wanted) {
        return std::any_of(items.begin(), items.end(),
                           [wanted](const auto* item) { return wanted->CompareWith(*item); });
    };

    // Preserve user customization. Only commands that disappeared from the
    // resource or were introduced since the last version affect the live bar.
    toolbar->m_bResourceWasChanged = FALSE;
    for (const auto* old : oldItems) {
        if (contains(current, old)) continue;
        toolbar->m_bResourceWasChanged = TRUE;
        int index = impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(toolbar, old->m_nID, 0);
        if (index < 0) continue;
        openmfc::detail::Virtual<213>(impl__RemoveButton_CMFCToolBar__UEAAHH_Z)(toolbar, index);
        if (toolbar->m_bQuickCustomize)
            impl__RemoveResetStateButton_CMFCToolBar__IEAAHI_Z(toolbar, old->m_nID);
    }
    for (size_t i = 0; i < current.size(); ++i) {
        if (contains(oldItems, current[i])) continue;
        toolbar->m_bResourceWasChanged = TRUE;
        const int index = (std::min)(static_cast<int>(i), toolbar->GetCount());
        const UINT id = current[i]->m_nID;
        if (!id) {
            openmfc::detail::Virtual<212>(impl__InsertSeparator_CMFCToolBar__UEAAH_J_Z)(toolbar, index);
        } else {
            const int image = impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A.Lookup(id);
            CMFCToolBarButton added(id, image, nullptr, FALSE, toolbar->m_bLocked);
            openmfc::detail::Virtual<211>(impl__InsertButton_CMFCToolBar__UEAAHAEBVCMFCToolBarButton___J_Z)(toolbar, &added, index);
            if (toolbar->m_bQuickCustomize)
                impl__InsertResetStateButton_CMFCToolBar__IEAAHAEBVCMFCToolBarButton__H_Z(toolbar, &added, index);
        }
    }
    if (toolbar->m_bResourceWasChanged) {
        RestoreNativeToolbarButtons(*toolbar);
        impl__RebuildAccelerationKeys_CMFCToolBar__IEAAXXZ(toolbar);
    } else {
        // A reordering alone is reported as a change without reordering
        // the user's buttons.
        toolbar->m_bResourceWasChanged = current.size() != oldItems.size() ||
            !std::equal(current.begin(), current.end(), oldItems.begin(),
                        [](const auto* a, const auto* b) { return a->CompareWith(*b); });
    }
    return toolbar->m_bResourceWasChanged;
}
// Symbol: ?StretchPane@CMFCToolBar@@UEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__StretchPane_CMFCToolBar__UEAA_AVCSize__HH_Z(
    CMFCToolBar* pThis, CSize* pRet, int length, BOOL vertical) {
    if (!pThis || !pRet) return pRet;
    pThis->m_nMaxBtnHeight = openmfc::detail::Virtual<265>(impl__CalcMaxButtonHeight_CMFCToolBar__MEAAHXZ)(pThis);
    SizeToolbar(*pThis, length, vertical);
    const bool horizontal = ToolbarIsHorizontal(*pThis);
    *pRet = pThis->CalcSize(!horizontal);
    pThis->m_nMRUWidth = horizontal ? pRet->cx : pRet->cy;
    return pRet;
}
// The WH_MOUSE hook of the help mode. The toolbar below the pointer tracks its
// buttons although it does not receive mouse messages, and the one the pointer
// left drops its highlight.
// Symbol: ?ToolBarMouseHookProc@CMFCToolBar@@KA_JH_K_J@Z
extern "C" __int64 MS_ABI impl__ToolBarMouseHookProc_CMFCToolBar__KA_JH_K_J_Z(
    int nCode, unsigned __int64 wParam, __int64 lParam)
{
    if (nCode != HC_ACTION) {
        return ::CallNextHookEx(static_cast<HHOOK>(impl__m_hookMouseHelp_CMFCToolBar__1PEAUHHOOK____EA),
                                nCode, static_cast<WPARAM>(wParam), static_cast<LPARAM>(lParam));
    }
    if (wParam != WM_MOUSEMOVE || !lParam) return 0;

    CPoint point(reinterpret_cast<const MOUSEHOOKSTRUCT*>(lParam)->pt);
    auto* target = static_cast<CWnd*>(CWnd::FromHandlePermanent(::WindowFromPoint(point)));
    auto* bar = target && target->IsKindOf(RUNTIME_CLASS(CMFCToolBar)) ? static_cast<CMFCToolBar*>(target) : nullptr;
    if (bar) {
        ::ScreenToClient(bar->GetSafeHwnd(), reinterpret_cast<POINT*>(&point));
        impl__OnMouseMove_CMFCToolBar__IEAAXIVCPoint___Z(bar, 0, point);
    }

    auto* previous = static_cast<CMFCToolBar*>(impl__m_pLastHookedToolbar_CMFCToolBar__1PEAV1_EA);
    impl__m_pLastHookedToolbar_CMFCToolBar__1PEAV1_EA = bar;
    if (!previous || previous == bar || !IsLiveToolbar(previous)) return 0;
    previous->m_bTracked = FALSE;
    previous->m_ptLastMouse = CPoint(-1, -1);
    if (previous->m_iHighlighted < 0) return 0;

    const int highlighted = std::exchange(previous->m_iHighlighted, -1);
    // A menu opened by the toolbar keeps its button highlighted.
    auto* parent = bar ? static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(bar->GetSafeHwnd()))) : nullptr;
    if (parent && parent->IsKindOf(RUNTIME_CLASS(CMFCPopupMenu)) &&
        impl__GetParentToolBar_CMFCPopupMenu__QEBAPEAVCMFCToolBar__XZ(parent) == previous) return 0;
    ChangeHotButton(*previous, -1);
    impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(previous, highlighted);
    ::UpdateWindow(previous->GetSafeHwnd());
    return 0;
}
// Symbol: ?TranslateChar@CMFCToolBar@@UEAAHI@Z
extern "C" int MS_ABI impl__TranslateChar_CMFCToolBar__UEAAHI_Z(
    CMFCToolBar* pThis, unsigned int nChar) {
    if (!pThis || !CKeyboardManager::IsKeyPrintable(nChar)) return FALSE;
    UINT hash, bucket;
    auto* item = AccelGetAssocAt(AccelKeysOf(pThis), CKeyboardManager::TranslateCharToUpper(nChar), hash, bucket);
    if (!item || !item->value) return FALSE;
    auto* button = item->value;
    auto& animation = impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A;
    auto previous = animation;
    animation = 0;
    const BOOL opened = impl__DropDownMenu_CMFCToolBar__IEAAHPEAVCMFCToolBarButton___Z(pThis, button);
    animation = previous;
    // A menu that opens by a key starts with its first item.
    if (opened) {
        if (const auto* popup = CMFCPopupMenu::GetSafeActivePopupMenu()) ::SendMessageW(popup->GetSafeHwnd(), WM_KEYDOWN, VK_HOME, 0);
    }
    return opened || impl__ProcessCommand_CMFCToolBar__QEAAHPEAVCMFCToolBarButton___Z(pThis, button);
}
// Symbol: ?UpdateButton@CMFCToolBar@@QEAAXH@Z
extern "C" void MS_ABI impl__UpdateButton_CMFCToolBar__QEAAXH_Z(
    CMFCToolBar* pThis, int iIndex) {
    if (!pThis) return;
    CWnd* target = pThis->GetCommandTarget();
    auto* button = pThis->GetButton(iIndex);
    if (!target || !button) return;
    auto* tools = static_cast<CUserToolsManager*>(impl__afxUserToolsManager__3PEAVCUserToolsManager__EA);
    const BOOL disable = target->IsFrameWnd() &&
        static_cast<CFrameWnd*>(target)->m_retailPrefix.m_bAutoMenuEnable &&
        (!tools || !tools->IsUserToolCmd(button->m_nID));
    CMFCToolBarCmdUI(*pThis).Update(iIndex, target, disable);
}
// Retail (0x180151890) calls CMFCToolBarImages::OnSysColorChange for seven
// static image lists (m_DisabledImages is skipped) and the eight embedded
// *_Locked lists, in this exact order.  Transcribed 1:1 against the static
// data exports defined at the top of this file.
// Symbol: ?UpdateImagesColor@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateImagesColor_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;

    // Static image lists (retail .data 0x3c25a0..0x3c3100).
    impl__OnSysColorChange_CMFCToolBarImages__QEAAXXZ(&impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__OnSysColorChange_CMFCToolBarImages__QEAAXXZ(&impl__m_ColdImages_CMFCToolBar__1VCMFCToolBarImages__A);

    // Embedded locked lists.
    impl__OnSysColorChange_CMFCToolBarImages__QEAAXXZ(&pThis->m_ImagesLocked);              // 0x3F8
    impl__OnSysColorChange_CMFCToolBarImages__QEAAXXZ(&pThis->m_ColdImagesLocked);          // 0x590

    impl__OnSysColorChange_CMFCToolBarImages__QEAAXXZ(&impl__m_MenuImages_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__OnSysColorChange_CMFCToolBarImages__QEAAXXZ(&impl__m_DisabledMenuImages_CMFCToolBar__1VCMFCToolBarImages__A);

    impl__OnSysColorChange_CMFCToolBarImages__QEAAXXZ(&pThis->m_MenuImagesLocked);          // 0xD88
    impl__OnSysColorChange_CMFCToolBarImages__QEAAXXZ(&pThis->m_DisabledImagesLocked);      // 0x728
    impl__OnSysColorChange_CMFCToolBarImages__QEAAXXZ(&pThis->m_DisabledMenuImagesLocked);  // 0xF20

    impl__OnSysColorChange_CMFCToolBarImages__QEAAXXZ(&impl__m_LargeImages_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__OnSysColorChange_CMFCToolBarImages__QEAAXXZ(&impl__m_LargeColdImages_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__OnSysColorChange_CMFCToolBarImages__QEAAXXZ(&impl__m_LargeDisabledImages_CMFCToolBar__1VCMFCToolBarImages__A);

    impl__OnSysColorChange_CMFCToolBarImages__QEAAXXZ(&pThis->m_LargeImagesLocked);         // 0x8C0
    impl__OnSysColorChange_CMFCToolBarImages__QEAAXXZ(&pThis->m_LargeColdImagesLocked);     // 0xA58
    impl__OnSysColorChange_CMFCToolBarImages__QEAAXXZ(&pThis->m_LargeDisabledImagesLocked); // 0xBF0
    // NB: retail does NOT touch m_DisabledImages here -- 7 static lists + 8
    // locked lists = 15 calls at 0x180151890.
}
void CMFCToolBar::UpdateTooltips() {
    HWND window = m_pToolTip ? m_pToolTip->GetSafeHwnd() : nullptr;
    if (!window) return;
    auto count = ::SendMessageW(window, TTM_GETTOOLCOUNT, 0, 0);
    while (count > 0) {
        TOOLINFOW info{};
        info.cbSize = offsetof(TOOLINFOW, lpReserved);
        if (::SendMessageW(window, TTM_ENUMTOOLSW, --count, reinterpret_cast<LPARAM>(&info)))
            ::SendMessageW(window, TTM_DELTOOLW, 0, reinterpret_cast<LPARAM>(&info));
    }
    m_nTooltipsCount = 0;
    for (int i = 0; i < GetCount(); ++i) {
        auto* button = GetButton(i);
        if (!button || button->m_nStyle == TBSTYLE_SEP) continue;
        CString text;
        LoadToolbarLabel(button->m_nID, text);
        if (!button->OnUpdateToolTip(this, i, *m_pToolTip, text))
            m_pToolTip->AddTool(this, LPSTR_TEXTCALLBACKW, button->m_rect, i + 1);
        ++m_nTooltipsCount;
    }
}

// Symbol: ?UpdateTooltips@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateTooltips_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis) {
    if (pThis) pThis->UpdateTooltips();
}
// Symbol: ?WrapToolBar@CMFCToolBar@@QEAAHHHPEAVCDC@@HH@Z
extern "C" int MS_ABI impl__WrapToolBar_CMFCToolBar__QEAAHHHPEAVCDC__HH_Z(
    CMFCToolBar* pThis, int cx, int cy, CDC* pDC, int columnWidth, int rowHeight) {
    return pThis ? WrapToolbar(*pThis, cx, cy, pDC, columnWidth, rowHeight) : 0;
}

extern "C" CMFCToolBarButton* MS_ABI impl__AccGetButtonByChildId_CMFCToolBar__IEAAPEAVCMFCToolBarButton__J_Z(
    CMFCToolBar*, long);
extern "C" int MS_ABI impl__AccGetButtonsCount_CMFCToolBar__MEAAHXZ(CMFCToolBar*);

namespace {
int AccessibleButtonCount(CMFCToolBar* bar) {
    return bar ? openmfc::detail::sdk::Callback(bar, 0x7a0,
        impl__AccGetButtonsCount_CMFCToolBar__MEAAHXZ)(bar) : 0;
}
}

// Native 0x15a4a0 dispatches OnClickUp for command buttons and OnClick for menus.
// Symbol: ?accDoDefaultAction@CMFCToolBar@@MEAAJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accDoDefaultAction_CMFCToolBar__MEAAJUtagVARIANT___Z(
    CMFCToolBar* pThis, VARIANT varChild)
{
    if (varChild.vt != VT_I4) return E_INVALIDARG;
    auto* button = impl__AccGetButtonByChildId_CMFCToolBar__IEAAPEAVCMFCToolBarButton__J_Z(pThis, varChild.lVal);
    if (!button) return S_OK;
    if (!button->m_nID || button->m_nID == UINT(-1)) {
        button->OnClick(pThis, FALSE);
    } else if (!button->OnClickUp()) {
        const HWND owner = pThis->m_hWndOwner ? pThis->m_hWndOwner : ::GetParent(pThis->GetSafeHwnd());
        if (owner) ::SendMessageW(owner, WM_COMMAND, button->m_nID, 0);
    }
    return S_OK;
}
// Symbol: ?accHitTest@CMFCToolBar@@MEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CMFCToolBar__MEAAJJJPEAUtagVARIANT___Z(
    CMFCToolBar* pThis, long x, long y, VARIANT* pVarOut)
{
    if (!pThis || !pVarOut) return E_INVALIDARG;
    pVarOut->vt = VT_I4;
    pVarOut->lVal = CHILDID_SELF;
    POINT point{x, y};
    ::ScreenToClient(pThis->GetSafeHwnd(), &point);
    LONG child = 1;
    for (auto pos = pThis->m_Buttons.GetHeadPosition(); pos != nullptr;) {
        auto* button = static_cast<CMFCToolBarButton*>(pThis->m_Buttons.GetNext(pos));
        if (!button) AfxThrowInvalidArgException();
        if (button->GetAccCount() <= 0) continue;
        if (button->m_rect.PtInRect(point)) {
            pVarOut->lVal = child;
            button->SetACCData(pThis, pThis->m_AccData);
            break;
        }
        ++child;
    }
    return S_OK;
}
// Symbol: ?accNavigate@CMFCToolBar@@MEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCToolBar__MEAAJJUtagVARIANT__PEAU2__Z(
    CMFCToolBar* pThis, long navDir, VARIANT varStart, VARIANT* pvarEnd)
{
    if (!pvarEnd) return E_INVALIDARG;
    pvarEnd->vt = VT_EMPTY;
    if (varStart.vt != VT_I4) return E_INVALIDARG;
    const long count = AccessibleButtonCount(pThis);
    const long start = varStart.lVal;
    switch (navDir) {
    case NAVDIR_LEFT:
    case NAVDIR_PREVIOUS:
        if (start <= 1) return S_FALSE;
        pvarEnd->lVal = start - 1;
        break;
    case NAVDIR_RIGHT:
    case NAVDIR_NEXT:
        if (!start || start >= count) return S_FALSE;
        pvarEnd->lVal = start + 1;
        break;
    case NAVDIR_FIRSTCHILD:
    case NAVDIR_LASTCHILD:
        if (start) return S_FALSE;
        pvarEnd->lVal = navDir == NAVDIR_FIRSTCHILD ? 1 : count;
        break;
    default:
        return S_FALSE;
    }
    pvarEnd->vt = VT_I4;
    return S_OK;
}
// Symbol: ?get_accChild@CMFCToolBar@@MEAAJUtagVARIANT@@PEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accChild_CMFCToolBar__MEAAJUtagVARIANT__PEAPEAUIDispatch___Z(
    CMFCToolBar* pThis, VARIANT varChild, IDispatch** ppDispChild)
{
    if (!ppDispChild) return E_INVALIDARG;
    *ppDispChild = nullptr;
    if (varChild.vt != VT_I4 || !varChild.lVal) return S_FALSE;
    auto* button = impl__AccGetButtonByChildId_CMFCToolBar__IEAAPEAVCMFCToolBarButton__J_Z(pThis, varChild.lVal);
    if (!button || !button->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton))) return S_FALSE;
    auto* popup = static_cast<CMFCToolBarMenuButton*>(button)->GetPopupMenu();
    if (!popup || !popup->GetSafeHwnd()) return S_FALSE;
    return ::AccessibleObjectFromWindow(popup->GetSafeHwnd(), OBJID_CLIENT, IID_IAccessible,
                                          reinterpret_cast<void**>(ppDispChild));
}
// Symbol: ?get_accChildCount@CMFCToolBar@@MEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CMFCToolBar__MEAAJPEAJ_Z(
    CMFCToolBar* pThis, long* pCountChildren)
{
    if (!pCountChildren) return E_INVALIDARG;
    *pCountChildren = AccessibleButtonCount(pThis);
    return S_OK;
}
// CMFCToolBar::EnableLargeIcons(BOOL) — retail is a single store:
//     mov [rcx+0x10bc],edx ; ret
// It deliberately does not relayout; callers follow up with AdjustLayout.
// Symbol: ?EnableLargeIcons@CMFCToolBar@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableLargeIcons_CMFCToolBar__QEAAXH_Z(
    CMFCToolBar* pThis, int bEnable)
{
    if (!pThis) return;
    pThis->m_bLargeIconsAreEnbaled = bEnable;
}
// CMFCToolBar::EnableTextLabels(BOOL) — retail:
//     if (m_bMenuMode) return;        // cmp [rcx+0x10ec],0 ; jne done
//     m_bTextLabels = bEnable;        // mov [rcx+0x10c8],edx
//     AdjustLayout();                 // virtual, vtable slot +0x428
// The early-out matters: a menu bar silently ignores the request rather than
// relaying out.
// Symbol: ?EnableTextLabels@CMFCToolBar@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableTextLabels_CMFCToolBar__QEAAXH_Z(
    CMFCToolBar* pThis, int bEnable)
{
    if (!pThis) return;
    if (pThis->m_bMenuMode) return;
    pThis->m_bTextLabels = bEnable;
    pThis->AdjustLayout();
}
// CMFCToolBar::GetHighlightedButton() — retail:
//     mov edx,[rcx+0x1138]      ; m_iHighlighted
//     test edx,edx ; jns take   ; negative -> no highlight
//     xor eax,eax ; ret
//     jmp GetButton             ; tail call with the index still in edx
// Symbol: ?GetHighlightedButton@CMFCToolBar@@QEBAPEAVCMFCToolBarButton@@XZ
extern "C" CMFCToolBarButton* MS_ABI
impl__GetHighlightedButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__XZ(const CMFCToolBar* pThis)
{
    if (!pThis) return nullptr;
    const int iHighlighted = pThis->m_iHighlighted;
    if (iHighlighted < 0) return nullptr;
    return pThis->GetButton(iHighlighted);
}
// CMFCToolBar::IsButtonHighlighted(int) — retail, in order:
//     if (m_bCustomizeMode && !m_bLocked) return FALSE;
//     if (m_bMenuMode) return iButton == m_iHighlighted;
//     if (iButton != m_iHighlighted && iButton != m_iButtonCapture) return FALSE;
//     if (m_iButtonCapture == -1) return TRUE;
//     return iButton == m_iButtonCapture;
// The customize-mode gate reads the class static, not an instance member.
// Symbol: ?IsButtonHighlighted@CMFCToolBar@@QEBAHH@Z
extern "C" int MS_ABI impl__IsButtonHighlighted_CMFCToolBar__QEBAHH_Z(
    const CMFCToolBar* pThis, int iButton)
{
    if (!pThis) return FALSE;

    if (impl__m_bCustomizeMode_CMFCToolBar__1HA != 0 && pThis->m_bLocked == 0)
        return FALSE;

    const int iHighlighted   = pThis->m_iHighlighted;
    const int iButtonCapture = pThis->m_iButtonCapture;

    if (pThis->m_bMenuMode != 0)
        return iButton == iHighlighted ? TRUE : FALSE;

    if (iButton != iHighlighted && iButton != iButtonCapture)
        return FALSE;
    if (iButtonCapture == -1)
        return TRUE;
    return iButton == iButtonCapture ? TRUE : FALSE;
}
// CMFCToolBar::IsOneRowWithSibling() — retail:
//     mov rdx,[rcx+0x12f8]      ; m_pBrotherToolBar
//     mov rdx,[rdx+0x130]       ; brother->m_pDockBarRow
//     cmp [rcx+0x130],rdx       ; this->m_pDockBarRow
//     sete al
// Retail dereferences m_pBrotherToolBar without a null check (the method is
// only reached when a sibling exists). OpenMFC guards instead of faulting:
// a null-deref is not behaviour worth reproducing bit-for-bit, and FALSE is
// the answer consistent with "not sharing a row with a sibling".
// Symbol: ?IsOneRowWithSibling@CMFCToolBar@@QEAAHXZ
extern "C" int MS_ABI impl__IsOneRowWithSibling_CMFCToolBar__QEAAHXZ(CMFCToolBar* pThis)
{
    if (!pThis) return FALSE;
    const CMFCToolBar* pBrother = pThis->m_pBrotherToolBar;
    if (!pBrother) return FALSE;
    return pThis->m_pDockBarRow == pBrother->m_pDockBarRow ? TRUE : FALSE;
}
// CMFCToolBar::CanBeRestored() const — retail:
//     xor eax,eax ; cmp DWORD PTR [rcx+0x1308],eax ; setne al ; ret
// A toolbar can be restored precisely when it remembers the resource id it was
// originally loaded from. Note the result is normalized to 0/1 by setne, so it
// is a genuine BOOL rather than the raw id.
// Symbol: ?CanBeRestored@CMFCToolBar@@UEBAHXZ
extern "C" int MS_ABI impl__CanBeRestored_CMFCToolBar__UEBAHXZ(const CMFCToolBar* pThis)
{
    if (!pThis) return FALSE;
    return pThis->m_uiOriginalResID != 0 ? TRUE : FALSE;
}
// Symbol: ?LoadToolBar@CMFCToolBar@@UEAAHIIIHIII@Z
extern "C" int MS_ABI impl__LoadToolBar_CMFCToolBar__UEAAHIIIHIII_Z(
    CMFCToolBar* pThis, unsigned int p0, unsigned int p1, unsigned int p2,
    int p3, unsigned int p4, unsigned int p5, unsigned int p6) {
    return (int)pThis->CMFCToolBar::LoadToolBar(p0, p1, p2, p3, p4, p5, p6);
}
// Symbol: ?SetButtons@CMFCToolBar@@UEAAHPEBIHH@Z
extern "C" int MS_ABI impl__SetButtons_CMFCToolBar__UEAAHPEBIHH_Z(
    CMFCToolBar* pThis, const unsigned int* p0, int p1, int p2) {
    return (int)pThis->CMFCToolBar::SetButtons(p0, p1, p2);
}
// Symbol: ?SetSizes@CMFCToolBar@@SAXUtagSIZE@@0@Z
extern "C" void MS_ABI impl__SetSizes_CMFCToolBar__SAXUtagSIZE__0_Z(SIZE p0, SIZE p1) {
    CMFCToolBar::SetSizes(p0, p1);
}
// Symbol: ?EnableDocking@CMFCToolBar@@UEAAXK@Z
extern "C" void MS_ABI impl__EnableDocking_CMFCToolBar__UEAAXK_Z(CMFCToolBar* pThis, unsigned long p0) {
    pThis->CMFCToolBar::EnableDocking(p0);
}
// Symbol: ?AdjustLayout@CMFCToolBar@@UEAAXXZ
extern "C" void MS_ABI impl__AdjustLayout_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis) {
    pThis->CMFCToolBar::AdjustLayout();
}
// Symbol: ?AdjustSize@CMFCToolBar@@QEAAXXZ
extern "C" void MS_ABI impl__AdjustSize_CMFCToolBar__QEAAXXZ(CMFCToolBar* pThis) {
    pThis->AdjustSize();
}
// Symbol: ?GetButtonText@CMFCToolBar@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" CString* MS_ABI impl__GetButtonText_CMFCToolBar__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    const CMFCToolBar* pThis, CString* pRet, int nIndex) {
    return new (pRet) CString(pThis->GetButtonText(nIndex));
}
// Symbol: ?GetButtonText@CMFCToolBar@@QEBAXHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__GetButtonText_CMFCToolBar__QEBAXHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CMFCToolBar* pThis, int nIndex, CString* pStr) {
    pThis->GetButtonText(nIndex, *pStr);
}
extern "C" std::int32_t impl__m_bAltCustomizeMode_CMFCToolBar__1HA;

extern "C" int MS_ABI impl__OnClick_CMFCToolBarComboBoxButton__UEAAHPEAVCWnd__H_Z(CMFCToolBarComboBoxButton*, CWnd*, int);

namespace {
constexpr UINT kToolbarPaintDisabled = UINT(TBSTATE_ENABLED) << 16;
void RestoreNativeToolbarButtons(CMFCToolBar& toolbar);

bool ToolbarIsHorizontal(const CMFCToolBar& toolbar) {
    constexpr DWORD alignmentMask = 0xf000;
    constexpr DWORD horizontalAlignment = 0xa000;
    const DWORD alignment = toolbar.GetCurrentAlignment() & alignmentMask;
    return !alignment || (alignment & horizontalAlignment) != 0;
}

struct ToolbarImageChoice {
    CMFCToolBarImages* images = nullptr;
    BOOL dedicatedDisabled = FALSE;
};

ToolbarImageChoice ToolbarImagesForButton(CMFCToolBar& toolbar, const CMFCToolBarButton& button, bool hot) {
    const int index = button.GetImage();
    if (!button.m_bImage || index < 0) return {};
    const auto hasImage = [index](const CMFCToolBarImages* images) {
        return images && index < images->GetCount() && images->IsValid();
    };

    if (button.m_bUserButton) {
        auto* user = static_cast<CMFCToolBarImages*>(impl__m_pUserImages_CMFCToolBar__1PEAVCMFCToolBarImages__EA);
        if (hasImage(user)) return {user, FALSE};
    }
    const bool locked = toolbar.m_bLocked != 0;
    const bool menu = toolbar.m_bMenuMode != 0;
    const bool large = !menu && impl__m_bLargeIcons_CMFCToolBar__1HA != 0;
    auto* regular = locked ? &toolbar.m_ImagesLocked : &impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A;
    auto* cold = locked ? &toolbar.m_ColdImagesLocked : &impl__m_ColdImages_CMFCToolBar__1VCMFCToolBarImages__A;
    auto* disabled = locked ? &toolbar.m_DisabledImagesLocked : &impl__m_DisabledImages_CMFCToolBar__1VCMFCToolBarImages__A;

    if (menu) {
        auto* menuImages = locked ? &toolbar.m_MenuImagesLocked : &impl__m_MenuImages_CMFCToolBar__1VCMFCToolBarImages__A;
        auto* menuDisabled = locked ? &toolbar.m_DisabledMenuImagesLocked : &impl__m_DisabledMenuImages_CMFCToolBar__1VCMFCToolBarImages__A;
        if ((button.m_nStyle & kToolbarPaintDisabled) && hasImage(menuDisabled)) return {menuDisabled, TRUE};
        if (hasImage(menuImages)) return {menuImages, FALSE};
    } else if (large) {
        const auto selectLarge = [&](CMFCToolBarImages* big, CMFCToolBarImages*& normal) {
            if (hasImage(big)) normal = big;
        };
        selectLarge(locked ? &toolbar.m_LargeImagesLocked : &impl__m_LargeImages_CMFCToolBar__1VCMFCToolBarImages__A, regular);
        selectLarge(locked ? &toolbar.m_LargeColdImagesLocked : &impl__m_LargeColdImages_CMFCToolBar__1VCMFCToolBarImages__A, cold);
        selectLarge(locked ? &toolbar.m_LargeDisabledImagesLocked : &impl__m_LargeDisabledImages_CMFCToolBar__1VCMFCToolBarImages__A,
                    disabled);
    }
    if ((button.m_nStyle & kToolbarPaintDisabled) && hasImage(disabled)) return {disabled, TRUE};
    if (!hot && hasImage(cold)) return {cold, FALSE};
    if (hasImage(regular)) return {regular, FALSE};
    return {};
}

bool HasToolbarPaintContent(CMFCToolBar& toolbar) {
    const int count = toolbar.GetCount();
    for (int index = 0; index < count; ++index) {
        auto* button = toolbar.GetButton(index);
        if (!button) continue;
        if (const auto* combo = AsComboButton(button); combo && openmfc::detail::IsFlatToolBarCombo(*combo)) return true;
        if (((button->m_bText || button->m_bTextBelow) && !button->m_strText.IsEmpty()) ||
            ToolbarImagesForButton(toolbar, *button, index == toolbar.m_iHighlighted).images)
            return true;
    }
    return false;
}

void PaintToolbarDragMarker(const CMFCToolBar& toolbar, HDC dc) {
    const CRect& marker = toolbar.m_rectDrag;
    if (!dc || marker.IsRectEmpty()) return;

    HGDIOBJ pen = toolbar.m_penDrag.GetSafeHandle();
    const HGDIOBJ previous = ::SelectObject(dc, pen ? pen : ::GetStockObject(BLACK_PEN));
    if (!previous || previous == HGDI_ERROR) return;
    POINT position{};
    if (!::GetCurrentPositionEx(dc, &position)) position = {};

    // The vertical toolbar draws the same two-stroke caret with the axes exchanged.
    const bool horizontal = ToolbarIsHorizontal(toolbar);
    const CRect rect = horizontal ? marker : CRect(marker.top, marker.left, marker.bottom, marker.right);
    const int center = rect.CenterPoint().x;
    const auto line = [dc, horizontal](POINT start, POINT end) {
        if (!horizontal) {
            std::swap(start.x, start.y);
            std::swap(end.x, end.y);
        }
        ::MoveToEx(dc, start.x, start.y, nullptr);
        ::LineTo(dc, end.x, end.y);
    };
    for (int stroke = 0; stroke < 2; ++stroke) {
        const int centerStroke = center - 1 + stroke;
        line({centerStroke, rect.top}, {centerStroke, rect.bottom});
        line({rect.left + stroke, rect.top + stroke}, {rect.right - stroke, rect.top + stroke});
        line({rect.left + stroke, rect.bottom - 1 - stroke}, {rect.right - stroke, rect.bottom - 1 - stroke});
    }
    ::MoveToEx(dc, position.x, position.y, nullptr);
    ::SelectObject(dc, previous);
}

void PaintToolbarDragFeedback(const CMFCToolBar& toolbar, HDC hdc) {
    PaintToolbarDragMarker(toolbar, hdc);
    if (!toolbar.m_bStretchButton || toolbar.m_rectTrack.IsRectEmpty()) return;

    CDC dc;
    dc.m_hDC = hdc;
    impl__DrawDragRect_CDC__QEAAXPEBUtagRECT__UtagSIZE__01PEAVCBrush__2_Z(
        &dc, toolbar.m_rectTrack, {2, 2}, nullptr, {}, nullptr, nullptr);
    dc.m_hDC = nullptr;
}

void PaintToolbarClient(CMFCToolBar& toolbar, HDC hdc, const RECT& update) {
    if (!hdc) return;
    if (!DrawsItself(&toolbar)) ::FillRect(hdc, &update, ::GetSysColorBrush(COLOR_BTNFACE));
    const LRESULT windowFont = ::SendMessageW(toolbar.GetSafeHwnd(), WM_GETFONT, 0, 0);
    const auto font = windowFont ? reinterpret_cast<HFONT>(windowFont) : static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
    const auto previous = font ? ::SelectObject(hdc, font) : nullptr;
    CDC dc;
    dc.m_hDC = hdc;
    toolbar.DoPaint(&dc);
    PaintToolbarDragFeedback(toolbar, hdc);
    dc.m_hDC = nullptr;
    if (previous) ::SelectObject(hdc, previous);
}

CMFCToolBarMenuButton* AsMenuButton(CMFCToolBarButton* button) {
    return button && button->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton))
        ? static_cast<CMFCToolBarMenuButton*>(button) : nullptr;
}

void CloseToolbarMenus(CMFCToolBar& toolbar) {
    for (int i = 0; i < toolbar.GetCount(); ++i) {
        if (auto* menu = AsMenuButton(toolbar.GetButton(i))) {
            if (auto* popup = menu->GetOpenPopup()) popup->CloseMenu();
        }
    }
}

extern "C" int MS_ABI impl__NotifyCommand_CMFCToolBarDateTimeCtrl__UEAAHH_Z(void*, int);

bool HandleToolbarDateTimeChange(CMFCToolBar& toolbar, const NMHDR& notify) {
    if (notify.code != static_cast<UINT>(DTN_DATETIMECHANGE)) return false;
    for (int i = 0; i < toolbar.GetCount(); ++i) {
        auto* dateTime = AsDateTimeButton(toolbar.GetButton(i));
        if (dateTime && dateTime->GetDateTimeCtrl() && dateTime->GetDateTimeCtrl()->GetSafeHwnd() == notify.hwndFrom)
            return openmfc::detail::Virtual<18>(impl__NotifyCommand_CMFCToolBarDateTimeCtrl__UEAAHH_Z)(dateTime, DTN_DATETIMECHANGE) != FALSE;
    }
    return false;
}

bool DrawToolbarFontItem(CMFCToolBar& toolbar, DRAWITEMSTRUCT& item) {
    if (item.CtlType != ODT_COMBOBOX || !item.hwndItem) return false;
    for (int i = 0; i < toolbar.GetCount(); ++i) {
        auto* font = AsComboButton(toolbar.GetButton(i));
        if (font && font->IsKindOf(RUNTIME_CLASS(CMFCToolBarFontComboBox)) &&
            openmfc::detail::DrawToolBarFontComboItem(*font, item)) return true;
    }
    return false;
}

LRESULT CALLBACK FeatureToolbarPaintSubclass(HWND window, UINT message, WPARAM wp, LPARAM lp,
                                           UINT_PTR id, DWORD_PTR data) {
    auto* toolbar = reinterpret_cast<CMFCToolBar*>(data);
    if (g_toolBarStates.find(toolbar) == g_toolBarStates.end() || toolbar->GetSafeHwnd() != window) {
        ::RemoveWindowSubclass(window, FeatureToolbarPaintSubclass, id);
    } else if (message == WM_DESTROY) {
        UnregisterToolbar(toolbar);
        if (toolbar->m_bStretchButton) EndToolbarStretch(*toolbar, false);
        CTooltipManager::DeleteToolTip(toolbar->m_pToolTip);
        toolbar->m_DropTarget.Revoke();
    } else if (message == WM_NCDESTROY) {
        CloseToolbarMenus(*toolbar);
        ::RemoveWindowSubclass(window, FeatureToolbarPaintSubclass, id);
    } else if (message == WM_COMMAND && toolbar->OnCommand(wp, lp)) {
        return 0;
    } else if (message == WM_NOTIFY && lp &&
               HandleToolbarDateTimeChange(*toolbar, *reinterpret_cast<const NMHDR*>(lp))) {
        return 0;
    } else if (message == WM_DRAWITEM && lp &&
               DrawToolbarFontItem(*toolbar, *reinterpret_cast<DRAWITEMSTRUCT*>(lp))) {
        return TRUE;
    } else if (message == WM_SETCURSOR && LOWORD(lp) == HTCLIENT && SetToolbarStretchCursor(*toolbar)) {
        return TRUE;
    } else if (DrawsItself(toolbar) && message != WM_PRINTCLIENT &&
               (message == WM_PAINT || message == WM_LBUTTONDOWN || message == WM_CANCELMODE)) {
        // These have handlers in the message map.
    } else if (message == WM_MOUSEMOVE && toolbar->m_bStretchButton) {
        const CPoint point(static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp)));
        impl__OnMouseMove_CMFCToolBar__IEAAXIVCPoint___Z(toolbar, static_cast<UINT>(wp), point);
        return 0;
    } else if (message == WM_LBUTTONUP && toolbar->m_bStretchButton) {
        const CPoint point(static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp)));
        impl__OnLButtonUp_CMFCToolBar__IEAAXIVCPoint___Z(toolbar, static_cast<UINT>(wp), point);
        return 0;
    } else if (message == WM_KEYDOWN && wp == VK_ESCAPE && toolbar->m_bStretchButton) {
        EndToolbarStretch(*toolbar);
        return 0;
    } else if (message == WM_CAPTURECHANGED && toolbar->m_bStretchButton) {
        EndToolbarStretch(*toolbar, false);
    } else if (message == WM_LBUTTONDOWN) {
        const POINT point{static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp))};
        if (TryStartToolbarButtonDrag(*toolbar, CPoint(point))) return 0;
        for (int i = 0; i < toolbar->GetCount(); ++i) {
            auto* button = toolbar->GetButton(i);
            if (!button || !button->m_rect.PtInRect(point)) continue;
            if (auto* menu = AsMenuButton(button); menu && menu->ClickMenu(toolbar, &point)) return 0;
            if (auto* combo = AsComboButton(button); combo && openmfc::detail::HitToolBarComboArrow(*combo, point) &&
                openmfc::detail::Virtual<10>(impl__OnClick_CMFCToolBarComboBoxButton__UEAAHPEAVCWnd__H_Z)(combo, toolbar, FALSE)) return 0;
            break;
        }
    } else if (message == WM_CANCELMODE) {
        if (toolbar->m_bStretchButton) EndToolbarStretch(*toolbar);
        CloseToolbarMenus(*toolbar);
    } else if ((message == WM_PAINT || message == WM_PRINTCLIENT) &&
               (DrawsItself(toolbar) || HasToolbarPaintContent(*toolbar))) {
        if (message == WM_PRINTCLIENT) {
            RECT client{};
            if (::GetClientRect(window, &client)) PaintToolbarClient(*toolbar, reinterpret_cast<HDC>(wp), client);
        } else {
            PAINTSTRUCT paint{};
            const HDC hdc = ::BeginPaint(window, &paint);
            PaintToolbarClient(*toolbar, hdc, paint.rcPaint);
            ::EndPaint(window, &paint);
        }
        return 0;
    } else if ((message == WM_PAINT || message == WM_PRINTCLIENT) &&
               (!toolbar->m_rectDrag.IsRectEmpty() || toolbar->m_bStretchButton)) {
        const LRESULT result = ::DefSubclassProc(window, message, wp, lp);
        if (message == WM_PRINTCLIENT) {
            PaintToolbarDragFeedback(*toolbar, reinterpret_cast<HDC>(wp));
        } else if (HDC dc = ::GetDC(window)) {
            PaintToolbarDragFeedback(*toolbar, dc);
            ::ReleaseDC(window, dc);
        }
        return result;
    }
    return ::DefSubclassProc(window, message, wp, lp);
}
} // namespace

CMFCToolBar::CMFCToolBar() {
    // Clear the value fields without overwriting the constructed lists, target or pen.
    char* const base = reinterpret_cast<char*>(this);
    constexpr auto flags = offsetof(CMFCToolBar, m_bLocked);
    constexpr auto buttons = offsetof(CMFCToolBar, m_Buttons);
    constexpr auto dragRect = offsetof(CMFCToolBar, m_rectDrag);
    constexpr auto dragPen = offsetof(CMFCToolBar, m_penDrag);
    constexpr auto startDrag = offsetof(CMFCToolBar, m_ptStartDrag);
    std::memset(base + flags, 0, buttons - flags);
    std::memset(base + dragRect, 0, dragPen - dragRect);
    std::memset(base + startDrag, 0, sizeof(CMFCToolBar) - startDrag);
    // m_AccelKeys: the retail CMap constructor state (hash table size 17,
    // block size 10; see the AccelMap notes near the top of this file, taken
    // from the retail ctor at RVA 0x14d2b0, mfc140u).  Without this the
    // zeroed block has a zero hash-table size and RebuildAccelerationKeys
    // could never populate it.
    AccelMapConstruct(AccelKeysOf(this));
    m_iButtonCapture = -1;
    m_iHighlighted   = -1;
    m_iSelected      = -1;
    m_iHot           = -1;
    m_iDragIndex     = -1;
    m_iAccHotItem    = -1;
    m_cxLeftBorder = m_cxRightBorder = m_cyTopBorder = m_cyBottomBorder = 1;
    m_bLeaveFocus = TRUE;
    m_bLargeIconsAreEnbaled = TRUE;
    m_bDisableControlsIfNoHandler = TRUE;
    m_sizeButtonLocked = m_sizeCurButtonLocked = CSize(23, 22);
    m_sizeImageLocked = m_sizeCurImageLocked = CSize(16, 15);
    m_ptLastMouse = CPoint(-1, -1);
    m_bGrayDisabledButtons = TRUE;
    m_bRouteCommandsViaFrame = TRUE;
    m_bShowHotBorder = TRUE;
}
namespace {
void DeleteToolbarCopies(CObList& list) {
    while (list.GetCount()) delete list.RemoveHead();
}
}

CMFCToolBar::~CMFCToolBar() {
    SelfDrawnBars().erase(this);
    CommonControlBars().erase(this);
    if (m_hWnd) UnregisterToolbar(this);
    CTooltipManager::DeleteToolTip(m_pToolTip);
    DeleteToolbarCopies(m_OrigButtons);
    DeleteToolbarCopies(m_OrigResetButtons);
    if (m_bStretchButton) EndToolbarStretch(*this, false);
    if (impl__m_pSelToolbar_CMFCToolBar__1PEAV1_EA == this) impl__m_pSelToolbar_CMFCToolBar__1PEAV1_EA = nullptr;
    m_DropTarget.Revoke();
    if (m_hWnd) CloseToolbarMenus(*this);
    if (m_hWnd) ::RemoveWindowSubclass(m_hWnd, FeatureToolbarPaintSubclass, reinterpret_cast<UINT_PTR>(this));
    AccelMapRemoveAll(AccelKeysOf(this));
    ClearToolBarState(this);
}
BOOL CMFCToolBar::Create(CWnd* pParentWnd, DWORD dwStyle, UINT nID) {
    return CMFCToolBar::CreateEx(pParentWnd, TBSTYLE_FLAT, dwStyle, CRect(1, 1, 1, 1), nID);
}
BOOL CMFCToolBar::CreateEx(CWnd* pParentWnd, DWORD controlStyle, DWORD dwStyle, CRect borders, UINT nID) {
    if (!pParentWnd || m_hWnd) return FALSE;
    const bool selfDrawn = !NeedsCommonControl(*this);
    const DWORD frameStyle = m_dwStyle;
    if (selfDrawn) SelfDrawnBars().insert(this);
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_BAR_CLASSES};
    ::InitCommonControlsEx(&controls);
    const RECT bounds{};
    const DWORD common = WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CCS_NORESIZE | CCS_NOPARENTALIGN |
                         CCS_NODIVIDER | controlStyle;
    const CString className = selfDrawn ? RegisterWindowClass(L"Afx:ToolBar") : CString(TOOLBARCLASSNAMEW);
    const DWORD windowStyle = (dwStyle & 0xffff0000u) & ~(selfDrawn ? CBRS_GRIPPER : 0);
    // The size of the frame depends on the style of the pane.
    m_dwStyle = dwStyle | common | 0x00400000u;
    m_cxLeftBorder = borders.left;
    m_cxRightBorder = borders.right;
    m_cyTopBorder = borders.top;
    m_cyBottomBorder = borders.bottom;
    if (!CWnd::Create(className, nullptr, windowStyle | common, bounds, pParentWnd, nID)) {
        m_dwStyle = frameStyle;
        return FALSE;
    }

    if (!::SetWindowSubclass(m_hWnd, FeatureToolbarPaintSubclass, reinterpret_cast<UINT_PTR>(this),
                             reinterpret_cast<DWORD_PTR>(this))) {
        DestroyWindow();
        return FALSE;
    }
    g_toolBarStates[this].parent = pParentWnd;
    ::SendMessageW(m_hWnd, TB_BUTTONSTRUCTSIZE, sizeof(TBBUTTON), 0);
    RegisterToolbarDropTarget(*this);
    CTooltipManager::CreateToolTip(m_pToolTip, this, 2);
    RegisterToolbar(this);
    return TRUE;
}
BOOL CMFCToolBar::LoadToolBar(UINT id, UINT cold, UINT menu, BOOL locked, UINT disabled,
                                 UINT disabledMenu, UINT hot) {
    CMFCToolBarInfo info{cold, hot, disabled, 0, 0, 0, menu, disabledMenu};
    return openmfc::detail::Virtual<208>(impl__LoadToolBarEx_CMFCToolBar__UEAAHIAEAVCMFCToolBarInfo__H_Z)(this, id, info, locked);
}
BOOL CMFCToolBar::LoadBitmap(UINT id) {
    return openmfc::detail::Virtual<205>(impl__LoadBitmapW_CMFCToolBar__UEAAHIIIHII_Z)(this, id, 0, 0, FALSE, 0, 0);
}
BOOL CMFCToolBar::SetButtons(const UINT* lpIDArray, int nIDCount, BOOL bImages) {
    if (nIDCount < 0) return FALSE;
    if (m_bStretchButton) EndToolbarStretch(*this);
    ToolBarState& state = g_toolBarStates[this];
    ClearToolBarButtons(state);
    m_Buttons.RemoveAll();
    DeleteToolbarCopies(m_OrigButtons);
    m_iButtonCapture = m_iHighlighted = m_iSelected = -1;
    int image = m_iImagesOffset;
    for (int i = 0; lpIDArray && i < nIDCount; ++i) {
        const UINT id = lpIDArray[i];
        auto* original = new CMFCToolBarButton(id, -1);
        original->m_bImage = FALSE;
        m_OrigButtons.AddTail(original);
        int index = -1;
        if (id) {
            if (bImages) {
                index = image++;
                if (!m_bLocked) impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A.Add(id, index);
            } else {
                index = impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A.Lookup(id);
                if (index == -1) continue;
            }
        } else if (state.buttons.empty()) continue;
        auto button = std::make_unique<CMFCToolBarButton>(id, index, nullptr, FALSE, m_bLocked);
        if (!id) button->m_nStyle = TBSTYLE_SEP;
        button->OnChangeParentWnd(this);
        m_Buttons.AddTail(button.get());
        state.buttons.push_back(button.get());
        state.ownedButtons.insert(button.release());
    }
    if (m_pCustomizeBtn) {
        m_Buttons.AddTail(m_pCustomizeBtn);
        state.buttons.push_back(m_pCustomizeBtn);
    }

    if (m_hWnd) {
        int existing = static_cast<int>(::SendMessageW(m_hWnd, TB_BUTTONCOUNT, 0, 0));
        while (existing-- > 0) {
            ::SendMessageW(m_hWnd, TB_DELETEBUTTON, 0, 0);
        }

        for (CMFCToolBarButton* button : state.buttons) {
            TBBUTTON tb = {};
            tb.iBitmap = button->m_iImage;
            tb.idCommand = static_cast<int>(button->m_nID);
            tb.fsState = TBSTATE_ENABLED;
            tb.fsStyle = (button->m_nStyle & TBSTYLE_SEP) ? TBSTYLE_SEP : TBSTYLE_BUTTON;
            ::SendMessageW(m_hWnd, TB_ADDBUTTONSW, 1, reinterpret_cast<LPARAM>(&tb));
        }
        impl__RebuildAccelerationKeys_CMFCToolBar__IEAAXXZ(this);
        HWND parent = m_pDockSite ? reinterpret_cast<CWnd*>(m_pDockSite)->m_hWnd : ::GetParent(m_hWnd);
        if (parent && lpIDArray) {
            HWND bar = m_hWnd;
            ::SendMessageW(parent, impl__AFX_WM_RESETTOOLBAR__3IA, m_uiOriginalResID, 0);
            if (!::IsWindow(bar)) return TRUE;
            OnReset();
            DeleteToolbarCopies(m_OrigResetButtons);
            for (int i = 0; i < GetCount(); ++i) {
                auto* item = GetButton(i);
                if (!item) continue;
                if (auto* copy = CloneToolBarButton(*item)) m_OrigResetButtons.AddTail(copy);
            }
        }
    }
    return TRUE;
}
int CMFCToolBar::ReplaceButton(UINT id, const CMFCToolBarButton& button, BOOL replaceAll) {
    auto& state = g_toolBarStates[this];
    int count = 0;
    for (size_t i = 0; i < state.buttons.size(); ++i) {
        auto* old = state.buttons[i];
        if (!old || old == m_pCustomizeBtn || old->m_nID != id) continue;
        std::unique_ptr<CMFCToolBarButton> replacement(CloneToolBarButton(button));
        if (!replacement) break;
        if (m_bStretchButton && m_pDragButton == old) EndToolbarStretch(*this);
        if (m_pDragButton == old) m_pDragButton = nullptr;
        state.ownedButtons.insert(replacement.get());
        state.buttons[i] = replacement.release();
        old->OnCancelMode();
        DeleteSideButton(this, old);
        ButtonChangeParentWnd(state.buttons[i], this);
        ++count;
        if (!replaceAll) break;
    }
    if (count) {
        RestoreNativeToolbarButtons(*this);
        impl__RebuildAccelerationKeys_CMFCToolBar__IEAAXXZ(this);
    }
    return count;
}
int CMFCToolBar::GetCount() const {
    auto it = g_toolBarStates.find(this);
    return it == g_toolBarStates.end() ? 0 : static_cast<int>(it->second.buttons.size());
}
CMFCToolBarButton* CMFCToolBar::GetButton(int nIndex) const {
    auto it = g_toolBarStates.find(this);
    if (it == g_toolBarStates.end()) return nullptr;
    if (nIndex < 0 || nIndex >= static_cast<int>(it->second.buttons.size())) return nullptr;
    return it->second.buttons[nIndex];
}
void CMFCToolBar::SetSizes(SIZE sizeButton, SIZE sizeImage) {
    impl__m_sizeCurButton_CMFCToolBar__1VCSize__A = impl__m_sizeButton_CMFCToolBar__1VCSize__A =
        {sizeButton.cx, sizeButton.cy};
    impl__m_sizeCurImage_CMFCToolBar__1VCSize__A = impl__m_sizeImage_CMFCToolBar__1VCSize__A =
        {sizeImage.cx, sizeImage.cy};
    for (auto* strip : {&impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A,
                        &impl__m_ColdImages_CMFCToolBar__1VCMFCToolBarImages__A,
                        &impl__m_DisabledImages_CMFCToolBar__1VCMFCToolBarImages__A,
                        &impl__m_MenuImages_CMFCToolBar__1VCMFCToolBarImages__A,
                        &impl__m_DisabledMenuImages_CMFCToolBar__1VCMFCToolBarImages__A})
        strip->SetImageSize(sizeImage, TRUE);
    SIZE large{ScaleLarge(sizeImage.cx), ScaleLarge(sizeImage.cy)};
    for (auto* strip : {&impl__m_LargeImages_CMFCToolBar__1VCMFCToolBarImages__A,
                        &impl__m_LargeColdImages_CMFCToolBar__1VCMFCToolBarImages__A,
                        &impl__m_LargeDisabledImages_CMFCToolBar__1VCMFCToolBarImages__A})
        strip->SetImageSize(large, TRUE);
    for (auto& entry : g_toolBarStates) {
        if (entry.first && entry.first->m_bLocked) continue;
        entry.second.buttonSize = CSize(sizeButton);
        entry.second.imageSize = CSize(sizeImage);
        if (entry.first && entry.first->GetSafeHwnd()) {
            ::SendMessageW(entry.first->GetSafeHwnd(), TB_SETBUTTONSIZE, 0, MAKELPARAM(sizeButton.cx, sizeButton.cy));
            ::SendMessageW(entry.first->GetSafeHwnd(), TB_SETBITMAPSIZE, 0, MAKELPARAM(sizeImage.cx, sizeImage.cy));
        }
    }
}
CSize CMFCToolBar::GetButtonSize() const {
    // Some visual managers draw a wider border.
    CSize extra(0, 0);
    if (DrawsItself(this) && IsButtonExtraSizeAvailable())
        extra = CMFCVisualManager::GetInstance()->GetButtonExtraBorder();
    if (m_bLocked) {
        const CSize& locked = m_bLargeIconsAreEnbaled ? m_sizeCurButtonLocked : m_sizeButtonLocked;
        return CSize(locked.cx + extra.cx, locked.cy + extra.cy);
    }
    const auto size = m_bLargeIconsAreEnbaled ? impl__m_sizeCurButton_CMFCToolBar__1VCSize__A :
                                                impl__m_sizeButton_CMFCToolBar__1VCSize__A;
    return CSize(size.cx + extra.cx, size.cy + extra.cy);
}
void CMFCToolBar::EnableDocking(DWORD dwDockStyle) {
    g_toolBarStates[this].dockStyle = dwDockStyle;
    // Retail's override is exactly two stores:
    //     mov DWORD PTR [rcx+0x108],0x1   ; m_dwControlBarStyle = 1
    //     mov DWORD PTR [rcx+0x100],edx   ; m_dwEnabledAlignment = dwDockStyle
    // The side table above is what OpenMFC's own docking code reads, but these
    // members are what a real client sees, and previously they were left at
    // zero -- so an MSVC caller could not tell a dockable toolbar from a fixed
    // one. Note the literal is assigned, not OR'd: retail discards any style
    // bits already present, and that is reproduced rather than "corrected".
    m_dwControlBarStyle  = 1;
    m_dwEnabledAlignment = dwDockStyle;
}
void CMFCToolBar::AdjustLayout() {
    ToolBarState& state = g_toolBarStates[this];
    const int count = static_cast<int>(state.buttons.size());
    if (m_hWnd) {
        ::SendMessageW(m_hWnd, TB_SETBUTTONSIZE, 0, MAKELPARAM(state.buttonSize.cx, state.buttonSize.cy));
        ::SendMessageW(m_hWnd, TB_SETBITMAPSIZE, 0, MAKELPARAM(state.imageSize.cx, state.imageSize.cy));
        ::SendMessageW(m_hWnd, TB_AUTOSIZE, 0, 0);
        if (DrawsItself(this)) {
            AdjustLocations();
            if (m_pDockBarRow) RelayoutBarOwner(*this);
        } else if (GetRuntimeClass() == RUNTIME_CLASS(CMFCToolBar)) {
            openmfc::detail::Virtual<251>(impl__AdjustLocations_CMFCToolBar__MEAAXXZ)(this);
        }
        ::InvalidateRect(m_hWnd, nullptr, TRUE);
    }

    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    PaneCoreState& paneState = g_paneCoreState_Mfccore[this];
    if (paneState.recentRect.IsRectEmpty()) {
        paneState.recentRect = CRect(0, 0, std::max(1, count) * state.buttonSize.cx, state.buttonSize.cy);
    } else if (count > 0) {
        paneState.recentRect.right = paneState.recentRect.left + count * state.buttonSize.cx;
        paneState.recentRect.bottom = paneState.recentRect.top + state.buttonSize.cy;
    }
}
void CMFCToolBar::AdjustSize() {
    AdjustLayout();
}
CString CMFCToolBar::GetButtonText(int nIndex) const {
    CMFCToolBarButton* button = GetButton(nIndex);
    return button ? button->m_strText : CString();
}
void CMFCToolBar::GetButtonText(int nIndex, CString& rString) const {
    rString = GetButtonText(nIndex);
}
// The class statics below were generated as 8-byte `void*` blobs.  Sizes and
// initial values are taken from the retail image: the .data bytes at each
// symbol's RVA, and the distance to the next static in declaration order.
//
//   ?m_sizeButton@       0x3b1e38  17 00 00 00 16 00 00 00   ->  CSize(23, 22)
//   ?m_sizeCurButton@    0x3b1ee8  17 00 00 00 16 00 00 00   ->  CSize(23, 22)
//   ?m_sizeImage@        0x3b1cb8  10 00 00 00 0f 00 00 00   ->  CSize(16, 15)
//   ?m_sizeCurImage@     0x3b1c78  10 00 00 00 0f 00 00 00   ->  CSize(16, 15)
//   ?m_sizeMenuButton@   0x3b1d08  ff..ff ff..ff             ->  CSize(-1, -1)
//   ?m_sizeMenuImage@    0x3b1c38  ff..ff ff..ff             ->  CSize(-1, -1)
//
// (m_sizeImage's pair is confirmed a second time by the retail body at
// 0x180159280, which resets 0x3b1cb8/0x3b1cbc to 0x10/0xf after clearing the
// eight static image wells.)
//
// A plain two-LONG POD is used rather than CSize so the initialisation is a
// constant one -- these are read from other translation units and must not
// depend on a dynamic initialiser running first.  The 8-byte footprint is
// unchanged, so nothing that already links against them moves.
namespace {

}

// ?m_lstBasicCommands@ 0x3b2020 and ?m_lstUnpermittedCommands@ 0x3b2058 are
// 0x38 = 56 bytes apart, which is sizeof(CList<UINT,UINT>) (CObject vfptr plus
// m_pNodeHead/m_pNodeTail/m_nCount/m_pNodeFree/m_pBlocks/m_nBlockSize).  Both
// are defined with the retail layout (UIntList, near the top of this file) and
// the retail .data image state: every field zero except m_nBlockSize = 10 at
// +0x30 (mfc140u .data bytes at 0x3b2050 / 0x3b2088 read 0a 00 00 00 ...).
// The vfptr retail keeps at +0 has no OpenMFC equivalent and stays NULL.
// Symbol: ?m_lstBasicCommands@CMFCToolBar@@1V?$CList@II@@A
extern "C" UIntList impl__m_lstBasicCommands_CMFCToolBar__1V__CList_II__A =
    { nullptr, nullptr, nullptr, 0, nullptr, nullptr, kUIntListBlockSize };

// Symbol: ?m_lstUnpermittedCommands@CMFCToolBar@@1V?$CList@II@@A
extern "C" UIntList impl__m_lstUnpermittedCommands_CMFCToolBar__1V__CList_II__A =
    { nullptr, nullptr, nullptr, 0, nullptr, nullptr, kUIntListBlockSize };

// A pointer; 0x3b70d0/0x3be370 lives in .bss in the retail image, i.e. it
// starts NULL.  Already correct at 8 zero bytes.
// Symbol: ?m_pUserImages@CMFCToolBar@@1PEAVCMFCToolBarImages@@EA
extern "C" void* impl__m_pUserImages_CMFCToolBar__1PEAVCMFCToolBarImages__EA = nullptr;

// Symbol: ?m_sizeButton@CMFCToolBar@@1VCSize@@A
extern "C" StaticCSize impl__m_sizeButton_CMFCToolBar__1VCSize__A = { 23, 22 };

// Symbol: ?m_sizeCurButton@CMFCToolBar@@1VCSize@@A
extern "C" StaticCSize impl__m_sizeCurButton_CMFCToolBar__1VCSize__A = { 23, 22 };

// Symbol: ?m_sizeCurImage@CMFCToolBar@@1VCSize@@A
extern "C" StaticCSize impl__m_sizeCurImage_CMFCToolBar__1VCSize__A = { 16, 15 };

// Symbol: ?m_sizeImage@CMFCToolBar@@1VCSize@@A
extern "C" StaticCSize impl__m_sizeImage_CMFCToolBar__1VCSize__A = { 16, 15 };

// Symbol: ?m_sizeMenuButton@CMFCToolBar@@1VCSize@@A
extern "C" StaticCSize impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A = { -1, -1 };

// Symbol: ?m_sizeMenuImage@CMFCToolBar@@1VCSize@@A
extern "C" StaticCSize impl__m_sizeMenuImage_CMFCToolBar__1VCSize__A = { -1, -1 };

// Several toolbar clients refer to this exported storage by its link name.
// Construct both the CObject and its inline CMap before the first profile save.
// Symbol: ?m_UsageCount@CMFCToolBar@@1VCMFCCmdUsageCount@@A
extern "C" alignas(8) unsigned char impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A[80] = {};
namespace {
using openmfc::detail::CommandUsageCount;
struct ToolbarUsage {
    CommandUsageCount* value = new (impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A) CommandUsageCount;
    ~ToolbarUsage() { value->~CommandUsageCount(); }
} toolbarUsage;
}

// Child IDs are dense and one based. Hidden or unlaid-out buttons and
// separators do not contribute a child (mfc140u 0x15ba50, 0x15ba90).
// Symbol: ?AccGetButtonByChildId@CMFCToolBar@@IEAAPEAVCMFCToolBarButton@@J@Z
extern "C" CMFCToolBarButton* MS_ABI impl__AccGetButtonByChildId_CMFCToolBar__IEAAPEAVCMFCToolBarButton__J_Z(
    CMFCToolBar* pThis, long lVal)
{
    if (!pThis || lVal <= 0) return nullptr;
    for (auto pos = pThis->m_Buttons.GetHeadPosition(); pos != nullptr;) {
        auto* button = static_cast<CMFCToolBarButton*>(pThis->m_Buttons.GetNext(pos));
        if (!button) AfxThrowInvalidArgException();
        if (button->GetAccCount() > 0 && --lVal == 0) return button;
    }
    return nullptr;
}

// Symbol: ?AccGetButtonsCount@CMFCToolBar@@MEAAHXZ
extern "C" int MS_ABI impl__AccGetButtonsCount_CMFCToolBar__MEAAHXZ(CMFCToolBar* pThis)
{
    if (!pThis) return 0;
    int count = 0;
    for (auto pos = pThis->m_Buttons.GetHeadPosition(); pos != nullptr;) {
        auto* button = static_cast<CMFCToolBarButton*>(pThis->m_Buttons.GetNext(pos));
        if (!button) AfxThrowInvalidArgException();
        count += button->GetAccCount();
    }
    return count;
}

// Symbol: ?AccGetChildIdByButtonIndex@CMFCToolBar@@IEAAHH@Z
extern "C" int MS_ABI impl__AccGetChildIdByButtonIndex_CMFCToolBar__IEAAHH_Z(
    CMFCToolBar* pThis, int nButtonIndex)
{
    if (!pThis || nButtonIndex < 0 || nButtonIndex >= pThis->m_Buttons.GetCount()) return 0;
    int id = 0;
    for (auto pos = pThis->m_Buttons.GetHeadPosition(); pos != nullptr;) {
        auto* button = static_cast<CMFCToolBarButton*>(pThis->m_Buttons.GetNext(pos));
        if (!button) AfxThrowInvalidArgException();
        const bool available = button->GetAccCount() > 0;
        if (available) ++id;
        if (nButtonIndex-- == 0) return available ? id : 0;
    }
    return 0;
}

// Symbol: ?AccNotifyObjectFocusEvent@CMFCToolBar@@MEAAXH@Z
extern "C" void MS_ABI impl__AccNotifyObjectFocusEvent_CMFCToolBar__MEAAXH_Z(
    CMFCToolBar* pThis, int iButton)
{
    if (!pThis) return;
    EnsureGlobalDataInitialized();
    if (!GlobalDataInt(0x278)) return; // AFX_GLOBAL_DATA::m_bEnableAccessibility
    auto* button = pThis->GetButton(iButton);
    if (!button) return;
    button->SetACCData(pThis, pThis->m_AccData);
    const int id = impl__AccGetChildIdByButtonIndex_CMFCToolBar__IEAAHH_Z(pThis, iButton);
    if (id > 0) ::NotifyWinEvent(EVENT_OBJECT_FOCUS, pThis->GetSafeHwnd(), OBJID_CLIENT, id);
}

// Retail (RVA 0x156fa0, mfc140u), fully transcribed:
//     if (m_lstBasicCommands.Find(uiCmd) == NULL)      // 0x11f1c on 0x3b2020
//         m_lstBasicCommands.AddTail(uiCmd);           // 0x12284
// Runs on the retail-layout list through the UIntList helpers near the top of
// this file.
// Symbol: ?AddBasicCommand@CMFCToolBar@@SAXI@Z
extern "C" void MS_ABI impl__AddBasicCommand_CMFCToolBar__SAXI_Z(unsigned int uiCmd) {
    if (UIntListFind(&impl__m_lstBasicCommands_CMFCToolBar__1V__CList_II__A, uiCmd) == nullptr) {
        UIntListAddTail(&impl__m_lstBasicCommands_CMFCToolBar__1V__CList_II__A, uiCmd);
    }
}

// Retail (0x18015a780) is a single tail jump, fully transcribed:
//     jmp CMFCCmdUsageCount::AddCmd(&CMFCToolBar::m_UsageCount, uiCmd)
// (rcx = 0x1803b1fd0 = ?m_UsageCount@CMFCToolBar@@1VCMFCCmdUsageCount@@A,
//  target 0x1800232e0 = ?AddCmd@CMFCCmdUsageCount@@QEAAXI@Z).
// Symbol: ?AddCommandUsage@CMFCToolBar@@SAXI@Z
extern "C" void MS_ABI impl__AddCommandUsage_CMFCToolBar__SAXI_Z(unsigned int uiCmd) {
    impl__AddCmd_CMFCCmdUsageCount__QEAAXI_Z(
        impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A, uiCmd);
}

extern "C" int MS_ABI impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(
    const CMFCToolBar*, const CMFCToolBarButton*);
extern "C" int MS_ABI impl__InsertSeparator_CMFCToolBar__UEAAH_J_Z(CMFCToolBar*, __int64);

// Symbol: ?AddRemoveSeparator@CMFCToolBar@@MEAAXPEBVCMFCToolBarButton@@AEBVCPoint@@1@Z
extern "C" void MS_ABI impl__AddRemoveSeparator_CMFCToolBar__MEAAXPEBVCMFCToolBarButton__AEBVCPoint__1_Z(
    CMFCToolBar* toolbar, const CMFCToolBarButton* button, const CPoint* start, const CPoint* drop)
{
    if (!toolbar || !button || !start || !drop) return;
    const int index = impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(toolbar, button);
    if (index <= 0) return;

    const int delta = ToolbarIsHorizontal(*toolbar) ? drop->x - start->x : drop->y - start->y;
    const auto* previous = toolbar->GetButton(index - 1);
    if (!previous || (delta > -6 && delta < 6)) return;
    const bool separator = (previous->m_nStyle & TBSTYLE_SEP) != 0;
    if (delta > 0) {
        if (separator || openmfc::detail::Virtual<212>(impl__InsertSeparator_CMFCToolBar__UEAAH_J_Z)(toolbar, index) < 0) return;
        RestoreNativeToolbarButtons(*toolbar);
    } else if (!separator || !previous->IsVisible() ||
               !openmfc::detail::Virtual<213>(impl__RemoveButton_CMFCToolBar__UEAAHH_Z)(toolbar, index - 1)) {
        return;
    }
    toolbar->m_iSelected = -1;
    ::RedrawWindow(toolbar->GetSafeHwnd(), nullptr, nullptr, 0x505);
}

// Retail (0x1801569b0), fully transcribed: it builds a throwaway CMFCToolBar on
// the stack (ctor 0x18014d2b0, dtor 0x18014d6b0) purely so the image-loading
// path runs, and returns what LoadToolBar (0x18014e300) returns:
//     CMFCToolBar bar;
//     return bar.LoadToolBar(uiResID, uiColdResID, uiMenuResID,
//                            /*bLocked*/ FALSE, uiDisabledResID,
//                            uiMenuDisabledResID, /*uiHotResID*/ uiBmpResID);
// The argument shuffle is worth spelling out because it is not the identity:
// the collection's uiBmpResID lands in LoadToolBar's *uiHotResID* slot (arg 8),
// bLocked is hard-wired to 0 (arg 5), and the remaining four pass straight
// through.
// Caveat: OpenMFC's CMFCToolBar::LoadToolBar accepts everything without parsing
// the RT_TOOLBAR resource, so this reproduces retail's control flow and return
// value but loads no images.
// Symbol: ?AddToolBarForImageCollection@CMFCToolBar@@SAHIIIIII@Z
extern "C" int MS_ABI impl__AddToolBarForImageCollection_CMFCToolBar__SAHIIIIII_Z(
    unsigned int uiResID, unsigned int uiBmpResID, unsigned int uiColdResID,
    unsigned int uiMenuResID, unsigned int uiDisabledResID,
    unsigned int uiMenuDisabledResID)
{
    CMFCToolBar bar;
    return bar.LoadToolBar(uiResID, uiColdResID, uiMenuResID, FALSE,
                           uiDisabledResID, uiMenuDisabledResID, uiBmpResID) ? 1 : 0;
}

// Symbol: ?AdjustLocations@CMFCToolBar@@MEAAXXZ
extern "C" void MS_ABI impl__AdjustLocations_CMFCToolBar__MEAAXXZ(CMFCToolBar* pThis) {
    if (!pThis || !pThis->m_hWnd) return;
    MeasureToolbar(*pThis, !ToolbarIsHorizontal(*pThis), true);
    impl__UpdateTooltips_CMFCToolBar__IEAAXXZ(pThis);
}

// Retail (0x18015b3a0), transcribed:
//     m_bAutoGrayInactiveImages = bEnable;            // 0x1803be358
//     m_nGrayImagePercentage    = nGrayImagePercentage; // 0x1803be34c
//     if (bEnable) { m_Images.CopyTo(m_ColdImages);
//                    m_ColdImages.GrayImages(m_nGrayImagePercentage); }
//     else         { m_ColdImages.Clear(); }
//     for (pBar in the global toolbar list at 0x1803b2098) {
//         if (CWnd::FromHandlePermanent(pBar->m_hWnd) == NULL) continue;
//         if (pBar->m_bLocked) {                       // 0x10b8
//             if (m_bAutoGrayInactiveImages) {
//                 pBar->m_ImagesLocked.CopyTo(pBar->m_ColdImagesLocked);
//                 pBar->m_ColdImagesLocked.GrayImages(m_nGrayImagePercentage);
//             } else pBar->m_ColdImagesLocked.Clear();
//         }
//         if (bRedrawAllToolbars)
//             ::RedrawWindow(pBar->m_hWnd, NULL, NULL, 0x585);
//     }
// (0x18016f2f0 = CMFCToolBarImages::CopyTo, 0x180170110 =
//  CMFCToolBarImages::GrayImages, 0x18016f690 = CMFCToolBarImages::Clear,
//  0x1802c7130 = USER32!RedrawWindow.  Note the second CopyTo/GrayImages pair
//  re-reads the class static rather than the parameter, which is reproduced.)
//
// Symbol: ?AutoGrayInactiveImages@CMFCToolBar@@SAXHHH@Z
extern "C" void MS_ABI impl__AutoGrayInactiveImages_CMFCToolBar__SAXHHH_Z(
    int bEnable, int nGrayImagePercentage, int bRedrawAllToolbars)
{
    impl__m_bAutoGrayInactiveImages_CMFCToolBar__1HA = bEnable;
    impl__m_nGrayImagePercentage_CMFCToolBar__1HA    = nGrayImagePercentage;

    if (bEnable) {
        impl__CopyTo_CMFCToolBarImages__QEAAHAEAV1__Z(
            &impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A,
            &impl__m_ColdImages_CMFCToolBar__1VCMFCToolBarImages__A);
        impl__GrayImages_CMFCToolBarImages__QEAAHH_Z(
            &impl__m_ColdImages_CMFCToolBar__1VCMFCToolBarImages__A,
            impl__m_nGrayImagePercentage_CMFCToolBar__1HA);
    } else {
        impl__Clear_CMFCToolBarImages__QEAAXXZ(&impl__m_ColdImages_CMFCToolBar__1VCMFCToolBarImages__A);
    }

    for (auto* pBar : SnapshotToolBars()) {
        if (!IsLiveToolbar(pBar)) continue;
        const HWND hwnd = pBar->GetSafeHwnd();

        if (pBar->m_bLocked) {
            if (impl__m_bAutoGrayInactiveImages_CMFCToolBar__1HA) {
                impl__CopyTo_CMFCToolBarImages__QEAAHAEAV1__Z(
                    &pBar->m_ImagesLocked, &pBar->m_ColdImagesLocked);
                impl__GrayImages_CMFCToolBarImages__QEAAHH_Z(
                    &pBar->m_ColdImagesLocked,
                    impl__m_nGrayImagePercentage_CMFCToolBar__1HA);
            } else {
                impl__Clear_CMFCToolBarImages__QEAAXXZ(&pBar->m_ColdImagesLocked);
            }
        }

        if (bRedrawAllToolbars) {
            ::RedrawWindow(hwnd, nullptr, nullptr, 0x585);
        }
    }
}

// Retail (0x18014f000), fully transcribed: a linear scan of m_Buttons (0x1190)
// returning the 0-based position of pButton, or -1.
//     iIndex = 0;
//     for (node = m_Buttons.head; node != NULL; node = node->next) {
//         if (node->data == NULL) AfxThrowInvalidArgException();  // 0x180227720
//         if (node->data == pButton) return iIndex;
//         iIndex++;
//     }
//     return -1;
// Deviation: the scan runs over the mfccore.cpp side table via
// GetCount()/GetButton(), which is where OpenMFC keeps the live buttons; the
// retail NULL-element throw therefore has no counterpart (a NULL slot simply
// does not match).
// Symbol: ?ButtonToIndex@CMFCToolBar@@QEBAHPEBVCMFCToolBarButton@@@Z
extern "C" int MS_ABI impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(
    const CMFCToolBar* pThis, const CMFCToolBarButton* pButton)
{
    if (!pThis) return -1;

    const int nCount = pThis->GetCount();
    for (int i = 0; i < nCount; ++i) {
        if (pThis->GetButton(i) == pButton) return i;
    }
    return -1;
}

CSize CMFCToolBar::CalcFixedLayout(BOOL stretch, BOOL horizontal) {
    if (DrawsItself(this)) {
        constexpr DWORD modeStretch = 1, modeHorizontal = 2;
        return CalcLayout((stretch ? modeStretch : 0) | (horizontal ? modeHorizontal : 0), -1);
    }
    const HWND toolbar = m_hWnd;
    const bool horizontalControl = toolbar && (::GetWindowLongPtrW(toolbar, GWL_STYLE) & CCS_VERT) == 0;
    SIZE content{};
    if (!toolbar || horizontalControl != (horizontal != FALSE) ||
        !::SendMessageW(toolbar, TB_GETMAXSIZE, 0, reinterpret_cast<LPARAM>(&content))) {
        // A detached toolbar has only its button model. The button sizes also
        // let a live toolbar report fixed layout in the opposite orientation.
        content = {};
        const CSize defaultSize = GetButtonSize();
        const int count = GetCount();
        for (int index = 0; index < count; ++index) {
            const auto* button = GetButton(index);
            if (!button || !button->m_bVisible || button->m_bIsHidden) continue;
            CSize size = defaultSize;
            RECT bounds{};
            TBBUTTON item{};
            if (toolbar && ::SendMessageW(toolbar, TB_GETBUTTON, index, reinterpret_cast<LPARAM>(&item)) &&
                (item.fsState & TBSTATE_HIDDEN)) continue;
            const bool measured = toolbar &&
                ::SendMessageW(toolbar, TB_GETITEMRECT, index, reinterpret_cast<LPARAM>(&bounds));
            if (measured) size.SetSize(bounds.right - bounds.left, bounds.bottom - bounds.top);
            if (button->m_nStyle & TBSTYLE_SEP) {
                int gap = button->m_iImage > 0 ? button->m_iImage : 8;
                if (measured) gap = horizontalControl ? size.cx : size.cy;
                size = horizontal ? CSize(gap, defaultSize.cy) : CSize(defaultSize.cx, gap);
            }
            if (horizontal) {
                content.cx += size.cx;
                content.cy = (std::max)(content.cy, static_cast<LONG>(size.cy));
            } else {
                content.cx = (std::max)(content.cx, static_cast<LONG>(size.cx));
                content.cy += size.cy;
            }
        }
    }

    RECT bounds{}, client{};
    if (toolbar && ::GetWindowRect(toolbar, &bounds) && ::GetClientRect(toolbar, &client)) {
        content.cx += (bounds.right - bounds.left) - (client.right - client.left);
        content.cy += (bounds.bottom - bounds.top) - (client.bottom - client.top);
    }
    constexpr LONG stretchSize = 32767;
    if (stretch) {
        if (horizontal) content.cx = (std::max)(content.cx, stretchSize);
        else content.cy = (std::max)(content.cy, stretchSize);
    }
    return CSize(content);
}

// Symbol: ?CalcFixedLayout@CMFCToolBar@@UEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__CalcFixedLayout_CMFCToolBar__UEAA_AVCSize__HH_Z(
    CMFCToolBar* toolbar, CSize* result, BOOL stretch, BOOL horizontal) {
    if (result) *result = toolbar ? toolbar->CMFCToolBar::CalcFixedLayout(stretch, horizontal) : CSize();
    return result;
}

// Symbol: ?CalcLayout@CMFCToolBar@@MEAA?AVCSize@@KH@Z
extern "C" CSize* MS_ABI impl__CalcLayout_CMFCToolBar__MEAA_AVCSize__KH_Z(
    CMFCToolBar* pThis, CSize* pRet, unsigned long dwMode, int nLength) {
    if (!pRet || !pThis) return pRet;
    constexpr DWORD stretch = 1, horizontal = 2, mru = 4, horizontalDock = 8, verticalDock = 16,
                    lengthY = 32, commit = 64;
    const BOOL horz = (dwMode & horizontal) != 0;
    pThis->m_nMaxBtnHeight = openmfc::detail::Virtual<265>(impl__CalcMaxButtonHeight_CMFCToolBar__MEAAHXZ)(pThis);
    RECT inside{};
    impl__CalcInsideRect_CPane__QEBAXAEAVCRect__H_Z(pThis, &inside, horz);
    const int dx = inside.left - inside.right;
    const int dy = inside.top - inside.bottom;
    if (!(pThis->m_dwStyle & 2)) {
        int length = horz ? 32767 : 0;
        BOOL vertical = FALSE;
        if (pThis->m_dwStyle & 4) {
            if (dwMode & mru) length = pThis->m_nMRUWidth;
            else if (dwMode & horizontalDock) length = 32767;
            else if (dwMode & verticalDock) length = 0;
            else if (nLength != -1) {
                vertical = (dwMode & lengthY) != 0;
                length = nLength - (vertical ? dy : dx);
            } else if (pThis->m_dwStyle & 1) length = pThis->m_nMRUWidth;
        }
        SizeToolbar(*pThis, length, vertical);
    }
    CSize size = pThis->CalcSize(!horz);
    if ((dwMode & commit) && (pThis->m_dwStyle & 5) == 5 && horz) pThis->m_nMRUWidth = size.cx;
    size.cx += dx;
    size.cy += dy;
    if (dwMode & stretch) (horz ? size.cx : size.cy) = 32767;
    impl__RebuildAccelerationKeys_CMFCToolBar__IEAAXXZ(pThis);
    *pRet = size;
    return pRet;
}

// Symbol: ?CalcMaxButtonHeight@CMFCToolBar@@MEAAHXZ
extern "C" int MS_ABI impl__CalcMaxButtonHeight_CMFCToolBar__MEAAHXZ(CMFCToolBar* pThis) {
    if (!pThis) return 0;
    pThis->m_bDrawTextLabels = FALSE;
    if (!pThis->m_bTextLabels || !ToolbarIsHorizontal(*pThis)) return 0;
    ToolbarDC draw(*pThis, nullptr);
    const CSize size = pThis->GetButtonSize();
    int maximum = 0;
    for (int i = 0; i < pThis->GetCount(); ++i) {
        auto* button = pThis->GetButton(i);
        if (!button || !button->m_bTextBelow) continue;
        if (button->m_strText.IsEmpty()) openmfc::detail::Virtual<234>(impl__OnSetDefaultButtonText_CMFCToolBar__UEAAHPEAVCMFCToolBarButton___Z)(pThis, button);
        SIZE measured = button->OnCalculateSize(draw.dc, size, TRUE);
        maximum = (std::max)(maximum, static_cast<int>(measured.cy));
    }
    pThis->m_bDrawTextLabels = maximum > size.cy;
    return maximum;
}

// Symbol: ?CalcSize@CMFCToolBar@@UEAA?AVCSize@@H@Z
extern "C" CSize* MS_ABI impl__CalcSize_CMFCToolBar__UEAA_AVCSize__H_Z(
    CMFCToolBar* pThis, CSize* pRet, int bVertDock) {
    if (pRet) *pRet = pThis ? MeasureToolbar(*pThis, bVertDock, false) : CSize(0, 0);
    return pRet;
}

// Retail (0x18015b2f0), fully transcribed:
//     if (!m_bHasBrother)        return FALSE;   // 0x110c
//     if (!m_pBrotherToolBar)    return FALSE;   // 0x12f8
//     dwThis    = GetCurrentAlignment();                    // vslot 0x338
//     dwBrother = m_pBrotherToolBar->GetCurrentAlignment();
//     if (dwBrother == 0)        return FALSE;
//     return dwThis == dwBrother;
// GetCurrentAlignment is not overridden by CMFCToolBar -- slot 0x338 of the
// retail CMFCToolBar vtable (0x1803157c8) points at
// ?GetCurrentAlignment@CBasePane@@UEBAKXZ (RVA 0xcdb0), whose whole body is
// `return m_dwStyle & 0xF000;` -- so it is inlined here rather than dispatched.
// m_dwStyle sits at 0x104, which include/openmfc/afxmfc.h already pins.
// Symbol: ?CanHandleSiblings@CMFCToolBar@@QEAAHXZ
extern "C" int MS_ABI impl__CanHandleSiblings_CMFCToolBar__QEAAHXZ(CMFCToolBar* pThis) {
    if (!pThis) return FALSE;
    if (!pThis->m_bHasBrother) return FALSE;

    CMFCToolBar* pBrother = pThis->m_pBrotherToolBar;
    if (!pBrother) return FALSE;

    const DWORD dwThis    = pThis->m_dwStyle & 0xF000u;
    const DWORD dwBrother = pBrother->m_dwStyle & 0xF000u;
    if (dwBrother == 0) return FALSE;
    return dwThis == dwBrother ? TRUE : FALSE;
}

// Retail (0x180159720), transcribed:
//     m_Images.Clear(); m_ColdImages.Clear(); m_MenuImages.Clear();
//     m_DisabledImages.Clear(); m_DisabledMenuImages.Clear();
//     m_LargeImages.Clear(); m_LargeColdImages.Clear();
//     m_LargeDisabledImages.Clear();
//     m_DefaultImages.RemoveAll();          // 0x1803b1f90
//     m_UsageCount.<map at +8>.RemoveAll(); // 0x1803b1fd8
//     m_UsageCount.m_nTotalCount = 0;       // 0x1803b2010 == m_UsageCount+0x40
//     CMFCToolBarImages::CleanUp();         // tail jump, 0x18016b080
// The eight statics are the ones defined above in this file; the retail
// addresses 0x1803c25a0/0x3c2740/0x3c28e0/0x3c2a80/0x3c2c20/0x3c2dc0/0x3c2f60/
// 0x3c3100 map to m_Images / m_ColdImages / m_MenuImages / m_DisabledImages /
// m_DisabledMenuImages / m_LargeImages / m_LargeColdImages /
// m_LargeDisabledImages in that order.
// Symbol: ?CleanUpImages@CMFCToolBar@@SAXXZ
extern "C" void MS_ABI impl__CleanUpImages_CMFCToolBar__SAXXZ() {
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&impl__m_ColdImages_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&impl__m_MenuImages_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&impl__m_DisabledImages_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&impl__m_DisabledMenuImages_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&impl__m_LargeImages_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&impl__m_LargeColdImages_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&impl__m_LargeDisabledImages_CMFCToolBar__1VCMFCToolBarImages__A);

    impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A.Clear();
    toolbarUsage.value->Reset();
    impl__CleanUp_CMFCToolBarImages__SAXXZ();
}

// Retail (0x1801597b0), fully transcribed:
//     if (!m_bLocked) return;                       // 0x10b8
//     m_ImagesLocked.Clear();              // 0x3f8
//     m_ColdImagesLocked.Clear();          // 0x590
//     m_DisabledImagesLocked.Clear();      // 0x728
//     m_LargeImagesLocked.Clear();         // 0x8c0
//     m_LargeColdImagesLocked.Clear();     // 0xa58
//     m_LargeDisabledImagesLocked.Clear(); // 0xbf0
//     m_MenuImagesLocked.Clear();          // 0xd88
//     m_DisabledMenuImagesLocked.Clear();  // 0xf20
// The eight offsets are exactly the ones include/openmfc/afxmfc.h documents for
// the locked image block, in the same order.
// Symbol: ?CleanUpLockedImages@CMFCToolBar@@QEAAXXZ
extern "C" void MS_ABI impl__CleanUpLockedImages_CMFCToolBar__QEAAXXZ(CMFCToolBar* pThis) {
    if (!pThis) return;
    if (!pThis->m_bLocked) return;

    impl__Clear_CMFCToolBarImages__QEAAXXZ(&pThis->m_ImagesLocked);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&pThis->m_ColdImagesLocked);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&pThis->m_DisabledImagesLocked);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&pThis->m_LargeImagesLocked);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&pThis->m_LargeColdImagesLocked);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&pThis->m_LargeDisabledImagesLocked);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&pThis->m_MenuImagesLocked);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&pThis->m_DisabledMenuImagesLocked);
}

// Retail (0x18014eed0), fully transcribed: the index of the first button at or
// after iIndexFirst whose m_nID (0x24) is nIDFind, or -1.
//     iIndex = 0;
//     for (node = m_Buttons.head; node != NULL; node = node->next) {
//         if (node->data == NULL) AfxThrowInvalidArgException();   // 0x180227720
//         if (iIndex >= iIndexFirst && node->data->m_nID == nIDFind) return iIndex;
//         iIndex++;
//     }
//     return -1;
// Note the guard is `iIndex >= iIndexFirst`, i.e. iIndexFirst is inclusive.
// Same side-table deviation as ButtonToIndex above; m_nID @36 in
// include/openmfc/afxmfc.h matches the retail 0x24.
// Symbol: ?CommandToIndex@CMFCToolBar@@QEBAHIH@Z
extern "C" int MS_ABI impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(
    const CMFCToolBar* pThis, unsigned int nIDFind, int iIndexFirst)
{
    if (!pThis) return -1;

    const int nCount = pThis->GetCount();
    for (int i = 0; i < nCount; ++i) {
        if (i < iIndexFirst) continue;
        const CMFCToolBarButton* pButton = pThis->GetButton(i);
        if (pButton && pButton->m_nID == nIDFind) return i;
    }
    return -1;
}
// Retail (mfc140.dll RVA 0x154850): it calls
// ?CreateFromOleData@CMFCToolBarButton@@SAPEAV1@PEAVCOleDataObject@@@Z
// (0x15adf0) to rebuild a button from the drag-and-drop payload, then, if that
// button carries text, splits m_strText at the first TAB and keeps only the
// part before it as the label.
// Symbol: ?CreateDroppedButton@CMFCToolBar@@MEAAPEAVCMFCToolBarButton@@PEAVCOleDataObject@@@Z
extern "C" CMFCToolBarButton* MS_ABI impl__CreateDroppedButton_CMFCToolBar__MEAAPEAVCMFCToolBarButton__PEAVCOleDataObject___Z(
    CMFCToolBar* pThis, COleDataObject* pDataObject) {
    (void)pThis;
    std::unique_ptr<CMFCToolBarButton> button(
        impl__CreateFromOleData_CMFCToolBarButton__SAPEAV1_PEAVCOleDataObject___Z(pDataObject));
    if (button) {
        const int tab = button->m_strText.Find(L'\t');
        if (tab >= 0) button->m_strText = button->m_strText.Left(tab);
    }
    return button.release();
}

// Clears the highlight, tells the owner window to show its idle message and gives
// the focus back.
// Symbol: ?Deactivate@CMFCToolBar@@UEAAXXZ
extern "C" void MS_ABI impl__Deactivate_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;

    const int iHighlighted = pThis->m_iHighlighted;
    if (iHighlighted >= 0 && iHighlighted < pThis->GetCount()) {
        pThis->m_iHot         = -1;
        pThis->m_iHighlighted = -1;
        impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pThis, iHighlighted);
        if (HWND hWnd = pThis->GetSafeHwnd()) {
            ::UpdateWindow(hWnd);
            ShowIdleMessage(*pThis);
        }
    }
    RestoreToolbarFocus(*pThis);
}

extern "C" int MS_ABI impl__DrawButton_CMFCToolBar__MEAAHPEAVCDC__PEAVCMFCToolBarButton__PEAVCMFCToolBarImages__HH_Z(
    CMFCToolBar*, CDC*, CMFCToolBarButton*, CMFCToolBarImages*, BOOL, BOOL);
extern "C" void MS_ABI impl__DrawSeparator_CMFCToolBar__MEAAXPEAVCDC__AEBVCRect__H_Z(
    CMFCToolBar*, CDC*, const CRect*, BOOL);

void CMFCToolBar::DoPaint(CDC* dc) {
    const HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc) return;
    HGDIOBJ previousFont = nullptr;
    if (DrawsItself(this)) {
        CRect client, clip;
        GetClientRect(client);
        ::GetClipBox(hdc, clip);
        CMFCVisualManager::GetInstance()->OnFillBarBackground(dc, this, client, clip, FALSE);
        OnFillBackground(dc);
        ::SetTextColor(hdc, ::GetSysColor(COLOR_BTNTEXT));
        ::SetBkMode(hdc, TRANSPARENT);
        previousFont = ::SelectObject(hdc, ::GetStockObject(DEFAULT_GUI_FONT));
    }
    const BOOL horizontal = ToolbarIsHorizontal(*this);
    const int highlighted = m_iHighlighted >= 0 || !m_hWnd || DrawsItself(this) ? m_iHighlighted :
        static_cast<int>(::SendMessageW(m_hWnd, TB_GETHOTITEM, 0, 0));
    const int count = GetCount();
    for (int index = 0; index < count; ++index) {
        auto* button = GetButton(index);
        if (!button || !button->IsVisible() || button->IsHidden()) continue;
        if (button->m_rect.IsRectEmpty() && m_hWnd) {
            RECT bounds{};
            if (::SendMessageW(m_hWnd, TB_GETITEMRECT, index, reinterpret_cast<LPARAM>(&bounds)))
                button->m_rect = CRect(bounds);
        }
        const CRect& bounds = button->m_rect;
        if (bounds.IsRectEmpty() || !::RectVisible(hdc, bounds)) continue;
        if (button->m_nStyle & TBSTYLE_SEP) {
            DrawSeparator(dc, bounds, horizontal);
            continue;
        }
        const BOOL hot = index == highlighted || index == m_iButtonCapture;
        const auto image = ToolbarImagesForButton(*this, *button, hot);
        // Pixels in the color of a button face are the background of the images.
        if (image.images && DrawsItself(this)) image.images->SetTransparentColor(::GetSysColor(COLOR_BTNFACE));
        DrawButton(dc, button, image.images, hot, image.dedicatedDisabled);
    }
    if (previousFont) ::SelectObject(hdc, previousFont);
}

// Symbol: ?DoPaint@CMFCToolBar@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DoPaint_CMFCToolBar__MEAAXPEAVCDC___Z(CMFCToolBar* toolbar, CDC* dc) {
    if (toolbar) toolbar->CMFCToolBar::DoPaint(dc);
}

// Symbol: ?DrawButton@CMFCToolBar@@MEAAHPEAVCDC@@PEAVCMFCToolBarButton@@PEAVCMFCToolBarImages@@HH@Z
extern "C" int MS_ABI impl__DrawButton_CMFCToolBar__MEAAHPEAVCDC__PEAVCMFCToolBarButton__PEAVCMFCToolBarImages__HH_Z(
    CMFCToolBar* toolbar, CDC* dc, CMFCToolBarButton* button, CMFCToolBarImages* images,
    BOOL hot, BOOL dedicatedDisabled)
{
    if (!toolbar || !dc || !dc->GetSafeHdc() || !button) return FALSE;
    if (!button->IsVisible() || button->IsHidden() || button->m_rect.IsRectEmpty() ||
        !::RectVisible(dc->GetSafeHdc(), button->m_rect)) return TRUE;
    const BOOL customize = impl__m_bCustomizeMode_CMFCToolBar__1HA &&
        !impl__m_bAltCustomizeMode_CMFCToolBar__1HA && !toolbar->m_bLocked;
    if (auto* combo = AsComboButton(button); combo && openmfc::detail::IsFlatToolBarCombo(*combo)) {
        openmfc::detail::Virtual<8>(impl__OnDraw_CMFCToolBarComboBoxButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z)(
            combo, dc, static_cast<const RECT*>(button->m_rect), images, ToolbarIsHorizontal(*toolbar),
            customize, hot, toolbar->m_bShowHotBorder, toolbar->m_bGrayDisabledButtons && !dedicatedDisabled);
    } else {
        button->OnDraw(dc, button->m_rect, images, ToolbarIsHorizontal(*toolbar), customize, hot,
                       toolbar->m_bShowHotBorder, toolbar->m_bGrayDisabledButtons && !dedicatedDisabled);
    }
    return TRUE;
}

// Symbol: ?DrawDragCursor@CMFCToolBar@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DrawDragCursor_CMFCToolBar__MEAAXPEAVCDC___Z(CMFCToolBar* toolbar, CDC* dc) {
    if (toolbar && dc) PaintToolbarDragMarker(*toolbar, dc->GetSafeHdc());
}

// Retail (RVA 0x1561a0, mfc140u) is a single forward, fully transcribed:
//     CMFCVisualManager* pVM = CMFCVisualManager::GetInstance();   // 0x9774, see below
//     pVM->OnDrawSeparator(pDC, this, rect, bHorz);                // vftable +0xa0
// The CRect argument is copied into the outgoing frame ([rsp+0x30]) and passed
// by address in r9, bHorz goes in the [rsp+0x20] stack slot.  Slot 0xa0 (20) of
// the mfc140u CMFCVisualManager vftable at 0x18031c128 is
// ?OnDrawSeparator@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCBasePane@@VCRect@@H@Z
// (RVA 0x185140).  0x9774 is not an export: it is the inlined
// CMFCVisualManager::GetInstance() --
//     if (m_pVisManager == NULL) {                              // 0x3be3c0
//         m_pVisManager = m_pRTIDefault ? m_pRTIDefault->CreateObject()   // 0x3be3b8
//                                       : new CMFCVisualManager();        // 0x108 bytes
//         m_pVisManager->m_bAutoDestroy(+0x104) = TRUE;
//         m_pVisManager->OnUpdateSystemColors();                // vslot 0x70
//     }
//     return m_pVisManager;
//
// OpenMFC: the current manager is read from the exported static
// ?m_pVisManager@CMFCVisualManager@@1PEAV1@EA, which
// phase4/src/detail/MfccoreSupport.cpp keeps in step with its C++ singleton, and
// the draw goes through the exported OnDrawSeparator thunk
// (featurepack/visualmanager/Thunks.cpp), which dispatches virtually on the C++
// object -- so a derived visual manager's override IS reached.
// Use a system-color separator until the visual manager has been initialized.
// Symbol: ?DrawSeparator@CMFCToolBar@@MEAAXPEAVCDC@@AEBVCRect@@H@Z
extern "C" void MS_ABI impl__DrawSeparator_CMFCToolBar__MEAAXPEAVCDC__AEBVCRect__H_Z(
    CMFCToolBar* pThis, CDC* pDC, const CRect* pRect, int bHorz)
{
    if (!pThis || !pRect) return;
    CMFCVisualManager* pVM =
        static_cast<CMFCVisualManager*>(impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA);
    if (!pVM) {
        if (pDC && pDC->GetSafeHdc()) {
            RECT line = *static_cast<const RECT*>(*pRect);
            if (bHorz) {
                line.left = line.left + (line.right - line.left) / 2;
                line.right = line.left + 1;
            } else {
                line.top = line.top + (line.bottom - line.top) / 2;
                line.bottom = line.top + 1;
            }
            ::FillRect(pDC->GetSafeHdc(), &line, ::GetSysColorBrush(COLOR_BTNSHADOW));
        }
        return;
    }
    CRect rect(*pRect);
    openmfc::detail::Virtual<20>(impl__OnDrawSeparator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z)(
        pVM, pDC, pThis, rect, bHorz);
}

// Symbol: ?DropDownMenu@CMFCToolBar@@IEAAHPEAVCMFCToolBarButton@@@Z
extern "C" int MS_ABI impl__DropDownMenu_CMFCToolBar__IEAAHPEAVCMFCToolBarButton___Z(
    CMFCToolBar* toolbar, CMFCToolBarButton* button) {
    auto* menu = AsMenuButton(button);
    if (!toolbar || !menu || !menu->ClickMenu(toolbar, nullptr)) return FALSE;
    if (auto* popup = menu->GetOpenPopup()) {
        ::SendMessageW(popup->GetSafeHwnd(), WM_KEYDOWN, VK_HOME, 0);
    }
    for (int i = 0; i < toolbar->GetCount(); ++i) {
        if (toolbar->GetButton(i) == menu) {
            if (toolbar->m_iHot != i) openmfc::detail::Virtual<238>(impl__OnChangeHot_CMFCToolBar__UEAAXH_Z)(toolbar, i);
            break;
        }
    }
    return TRUE;
}

// Symbol: ?EnableContextMenuItems@CMFCToolBar@@MEAAHPEAVCMFCToolBarButton@@PEAVCMenu@@@Z
extern "C" int MS_ABI impl__EnableContextMenuItems_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__PEAVCMenu___Z(
    CMFCToolBar* pThis, CMFCToolBarButton* pButton, CMenu* pMenu) {
    if (!pThis || !pButton || !pMenu) return FALSE;
    HMENU menu = pMenu->GetSafeHmenu();
    if (!pButton->OnCustomizeMenu(pMenu)) {
        const bool below = pButton->m_bTextBelow && (pThis->m_dwStyle & 0xa000u);
        if (!pButton->m_bImage || pButton->GetImage() < 0)
            ::EnableMenuItem(menu, CopyImageCommand, MF_GRAYED);
        if (pButton->m_nID == 0 || pButton->m_nID == UINT_MAX)
            ::EnableMenuItem(menu, ResetCommand, MF_GRAYED);
        const UINT checked = !pButton->m_bText && !below ? ImageCommand :
                              pButton->m_bImage ? ImageTextCommand : TextCommand;
        ::CheckMenuItem(menu, checked, MF_CHECKED);
        if (below) ::EnableMenuItem(menu, ImageCommand, MF_GRAYED);
        if (ToolbarMenuMode(*pThis, pButton)) {
            for (UINT id = ImageCommand; id <= ImageTextCommand; ++id)
                ::EnableMenuItem(menu, id, MF_GRAYED);
            pButton->m_bText = TRUE;
        }
    }
    CMFCToolBarButton* previous = nullptr;
    for (auto pos = pThis->m_Buttons.GetHeadPosition(); pos != nullptr;) {
        auto* item = static_cast<CMFCToolBarButton*>(pThis->m_Buttons.GetNext(pos));
        if (item == pButton) {
            if (!previous) ::EnableMenuItem(menu, StartGroupCommand, MF_GRAYED);
            else if (previous->m_nStyle & kTbbsSeparator) ::CheckMenuItem(menu, StartGroupCommand, MF_CHECKED);
            break;
        }
        previous = item;
    }
    return TRUE;
}

void CMFCToolBar::EnableCustomizeButton(BOOL enable, int command, const CString& text, BOOL quickCustomize) {
    auto& state = g_toolBarStates[this];
    if (enable) {
        if (!state.customizeButton) {
            auto button = std::make_unique<openmfc::detail::cmfccustomizebutton::CZButton>();
            button->OnChangeParentWnd(this);
            state.customizeButton = std::move(button);
        }
        auto* button = static_cast<openmfc::detail::cmfccustomizebutton::CZButton*>(state.customizeButton.get());
        button->m_nCommandID = command;
        button->m_str138 = text;
        button->m_strText = text;
        m_pCustomizeBtn = button;
        if (!ContainsPtr(state.buttons, m_pCustomizeBtn)) state.buttons.push_back(button);
    } else if (m_pCustomizeBtn) {
        auto* current = m_pCustomizeBtn;
        if (m_pDragButton == current) m_pDragButton = nullptr;
        const auto pos = std::find(state.buttons.begin(), state.buttons.end(), current);
        if (pos != state.buttons.end()) {
            const int index = static_cast<int>(pos - state.buttons.begin());
            for (int* tracked : {&m_iSelected, &m_iButtonCapture, &m_iHighlighted})
                if (*tracked == index) *tracked = -1;
            state.buttons.erase(pos);
        }
        current->OnCancelMode();
        m_pCustomizeBtn = nullptr;
        DeleteSideButton(this, current);
    }
    m_bQuickCustomize = quickCustomize;
    RestoreNativeToolbarButtons(*this);
    auto* parent = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(m_hWnd)));
    if (parent && parent->IsKindOf(RUNTIME_CLASS(CPaneFrameWnd)))
        static_cast<CPaneFrameWnd*>(parent)->UpdateToolbarOptionsButton();
}

// Symbol: ?EnableCustomizeButton@CMFCToolBar@@QEAAXHHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" void MS_ABI impl__EnableCustomizeButton_CMFCToolBar__QEAAXHHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    CMFCToolBar* toolbar, BOOL enable, int command, const CString* text, BOOL quickCustomize) {
    if (toolbar) toolbar->EnableCustomizeButton(enable, command, text ? *text : CString(), quickCustomize);
}

void CMFCToolBar::EnableCustomizeButton(BOOL enable, int command, UINT textResource, BOOL quickCustomize) {
    CString text;
    if (enable && textResource && !text.LoadString(textResource)) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    EnableCustomizeButton(enable, command, text, quickCustomize);
}

// Symbol: ?EnableCustomizeButton@CMFCToolBar@@QEAAXHHIH@Z
extern "C" void MS_ABI impl__EnableCustomizeButton_CMFCToolBar__QEAAXHHIH_Z(
    CMFCToolBar* toolbar, BOOL enable, int command, UINT textResource, BOOL quickCustomize) {
    if (toolbar) toolbar->EnableCustomizeButton(enable, command, textResource, quickCustomize);
}

namespace {
CRect DropButtonRect(const CMFCToolBar& toolbar, const CMFCToolBarButton& button, int index) {
    if (!button.m_rect.IsRectEmpty()) return button.m_rect;
    RECT bounds{};
    ::SendMessageW(toolbar.GetSafeHwnd(), TB_GETITEMRECT, index, reinterpret_cast<LPARAM>(&bounds));
    return CRect(bounds);
}
}

// Symbol: ?FindDropIndex@CMFCToolBar@@MEBAHVCPoint@@AEAVCRect@@@Z
extern "C" int MS_ABI impl__FindDropIndex_CMFCToolBar__MEBAHVCPoint__AEAVCRect___Z(
    const CMFCToolBar* toolbar, CPoint point, CRect* marker) {
    if (!marker) return -1;
    marker->SetRectEmpty();
    RECT boundsClient{};
    if (!toolbar || !::GetClientRect(toolbar->GetSafeHwnd(), &boundsClient)) return -1;
    const CRect client(boundsClient);

    const int count = toolbar->GetCount();
    const bool horizontal = ToolbarIsHorizontal(*toolbar);
    int index = -1;
    int edge = 0;
    if (count == 0 || (count == 1 && toolbar->m_pCustomizeBtn)) {
        *marker = client;
        index = 0;
    } else if (!horizontal) {
        for (int i = 0; i < count; ++i) {
            const auto* button = toolbar->GetButton(i);
            if (!button) continue;
            const auto bounds = DropButtonRect(*toolbar, *button, i);
            if (point.y > bounds.bottom) continue;
            const bool after = (std::max)(point.y, 0) > bounds.CenterPoint().y;
            *marker = bounds;
            index = i + after;
            edge = after ? bounds.bottom : bounds.top;
            break;
        }
    } else {
        const int height = (std::max)(1, openmfc::detail::Virtual<215>(impl__GetRowHeight_CMFCToolBar__UEBAHXZ)(toolbar));
        int rowGap = height;
        CRect last(0, 0, 0, 0);
        for (int i = 0; i < count; ++i) {
            const auto* button = toolbar->GetButton(i);
            if (!button || button->IsHidden() || !button->IsVisible()) continue;
            const auto bounds = DropButtonRect(*toolbar, *button, i);
            if (i > 0 && bounds.top > last.bottom) {
                rowGap = bounds.top - last.bottom;
                break;
            }
            last = bounds;
        }
        const int targetRow = (std::max)(0, point.y) / (height + rowGap);
        int row = 0;
        for (int i = 0; i < count; ++i) {
            const auto* button = toolbar->GetButton(i);
            if (!button || button->IsHidden() || !button->IsVisible()) continue;
            const auto bounds = DropButtonRect(*toolbar, *button, i);
            if (i > 0 && bounds.top >= last.bottom) ++row;
            if (row > targetRow) {
                *marker = last;
                index = i - 1;
                edge = last.right;
                break;
            }
            if (row == targetRow && point.x <= bounds.right) {
                const bool after = point.x > bounds.CenterPoint().x;
                *marker = bounds;
                index = i + after;
                edge = after ? bounds.right : bounds.left;
                break;
            }
            last = bounds;
        }
        if (index == -1 && row == targetRow) {
            *marker = last;
            index = count;
            edge = last.right;
        }
    }

    if (index < 0) return -1;
    if (toolbar->m_pCustomizeBtn && index == count) index = (std::max)(0, count - 1);
    if (horizontal) {
        marker->left = (std::clamp)(edge - 3, client.left, (std::max)(client.left, client.right - 6));
        marker->right = marker->left + 6;
    } else {
        marker->top = (std::clamp)(edge - 3, client.top, (std::max)(client.top, client.bottom - 6));
        marker->bottom = marker->top + 6;
    }
    return index;
}

// Symbol: ?FromHandlePermanent@CMFCToolBar@@SAPEAV1@PEAUHWND__@@@Z
extern "C" CMFCToolBar* MS_ABI impl__FromHandlePermanent_CMFCToolBar__SAPEAV1_PEAUHWND_____Z(
    HWND hWnd)
{
    if (hWnd == nullptr) return nullptr;
    for (auto pos = liveToolbars.GetHeadPosition(); pos != nullptr;) {
        auto* toolbar = static_cast<CMFCToolBar*>(liveToolbars.GetNext(pos));
        if (toolbar->GetSafeHwnd() == hWnd) return toolbar;
    }
    return nullptr;
}

// Symbol: ?GetAllToolbars@CMFCToolBar@@SAAEBVCObList@@XZ
extern "C" const CObList* MS_ABI impl__GetAllToolbars_CMFCToolBar__SAAEBVCObList__XZ() {
    return &liveToolbars;
}

// Retail (mfc140.dll RVA 0x14d760), fully transcribed:
//     CMFCToolBarButton* p = GetButton(nIndex);        // 0x14e470
//     if (p == NULL) { nID = 0; nStyle = 0; iImage = -1; return; }
//     nID    = p->m_nID;                               // +0x24
//     nStyle = p->m_nStyle;                            // +0x28
//     iImage = p->m_bUserButton ? p->m_iUserImage : p->m_iImage;  // +0x08, +0x4c/+0x48
// The image selection is the `neg/sbb/and $4` idiom at 0x14d790: it turns
// m_bUserButton into a 0 or 4 byte displacement added to +0x48, i.e. exactly
// CMFCToolBarButton::GetImage().  All four offsets match the layout pinned in
// include/openmfc/afxmfc.h (m_nID @36, m_nStyle @40, m_bUserButton @8,
// m_iImage @72, m_iUserImage @76).  Note that iImage is written on BOTH paths,
// including the not-found one -- the -1 is set up before the join.
// Symbol: ?GetButtonInfo@CMFCToolBar@@QEBAXHAEAI0AEAH@Z
extern "C" void MS_ABI impl__GetButtonInfo_CMFCToolBar__QEBAXHAEAI0AEAH_Z(
    const CMFCToolBar* pThis, int nIndex, unsigned int* pnID,
    unsigned int* pnStyle, int* piImage)
{
    if (!pThis) return;

    const CMFCToolBarButton* pButton = pThis->GetButton(nIndex);
    if (!pButton) {
        if (pnID)    *pnID = 0;
        if (pnStyle) *pnStyle = 0;
        if (piImage) *piImage = -1;
        return;
    }

    if (pnID)    *pnID    = pButton->m_nID;
    if (pnStyle) *pnStyle = pButton->m_nStyle;
    if (piImage) *piImage = pButton->m_bUserButton ? pButton->m_iUserImage
                                                   : pButton->m_iImage;
}

// Retail (mfc140.dll RVA 0x14d650), fully transcribed:
//     CMFCToolBarButton* p = GetButton(nIndex);   // 0x14e470
//     return p ? p->m_nStyle : 0;                 // +0x28
// (On the NULL path retail simply leaves eax as GetButton returned it, i.e. 0.)
// Symbol: ?GetButtonStyle@CMFCToolBar@@QEBAIH@Z
extern "C" unsigned int MS_ABI impl__GetButtonStyle_CMFCToolBar__QEBAIH_Z(
    const CMFCToolBar* pThis, int nIndex)
{
    if (!pThis) return 0;
    const CMFCToolBarButton* pButton = pThis->GetButton(nIndex);
    return pButton ? pButton->m_nStyle : 0u;
}

// Retail (mfc140.dll RVA 0x150ff0), fully transcribed:
//     lstButtons.RemoveAll();                              // 0x83d0
//     if (uiCmd == 0) return 0;                            // before the walk
//     for (node = <all-toolbars CObList>.m_pNodeHead; node; node = node->pNext) {
//         CMFCToolBar* pBar = node->data;
//         if (pBar == NULL) AfxThrowInvalidArgException(); // 0x225b80
//         if (CWnd::FromHandlePermanent(pBar->m_hWnd) == NULL) continue;  // 0x2891d0
//         for (b = pBar->m_Buttons.m_pNodeHead; b; b = b->pNext) {
//             CMFCToolBarButton* pButton = b->data;
//             if (pButton == NULL) break;                  // moves to the next bar
//             if (pButton->m_nID == uiCmd)                 // +0x24
//                 lstButtons.AddTail(pButton);             // 0x230490
//         }
//     }
//     return lstButtons.m_nCount;                          // CObList + 0x18
// (0x83d0/0x230490 disassemble as CPtrList::RemoveAll/AddTail -- the identical
// CObList bodies are folded onto them by ICF; the parameter is AEAVCObList@@.
// The zero-command early return happens AFTER the list has already been
// emptied, which is why the RemoveAll is unconditional here too.)
//
// Symbol: ?GetCommandButtons@CMFCToolBar@@SAHIAEAVCObList@@@Z
extern "C" int MS_ABI impl__GetCommandButtons_CMFCToolBar__SAHIAEAVCObList___Z(
    unsigned int uiCmd, CObList* pLstButtons)
{
    if (!pLstButtons) return 0;
    impl__RemoveAll_CObList__QEAAXXZ(pLstButtons);
    if (uiCmd == 0) return 0;

    int nCount = 0;
    for (auto* pBar : SnapshotToolBars()) {
        if (!IsLiveToolbar(pBar)) continue;

        const int nButtons = pBar->GetCount();
        for (int i = 0; i < nButtons; ++i) {
            CMFCToolBarButton* pButton = pBar->GetButton(i);
            if (!pButton) break;
            if (pButton->m_nID == uiCmd) {
                pLstButtons->AddTail(static_cast<CObject*>(pButton));
                ++nCount;
            }
        }
    }
    return nCount;
}

// Symbol: ?GetDroppedDownMenu@CMFCToolBar@@QEBAPEAVCMFCToolBarMenuButton@@PEAH@Z
extern "C" CMFCToolBarMenuButton* MS_ABI impl__GetDroppedDownMenu_CMFCToolBar__QEBAPEAVCMFCToolBarMenuButton__PEAH_Z(
    const CMFCToolBar* toolbar, int* index) {
    const int count = toolbar ? toolbar->GetCount() : 0;
    for (int i = 0; i < count; ++i) {
        auto* menu = AsMenuButton(toolbar->GetButton(i));
        if (menu && menu->IsDroppedDown()) {
            if (index) *index = i;
            return menu;
        }
    }
    if (count > 0 && index) *index = -1;
    return nullptr;
}

// Retail (mfc140.dll RVA 0x1550d0), fully transcribed:
//     if (CMFCToolBar::m_clrTextHot != (COLORREF)-1)   // 0x3aab54
//         return CMFCToolBar::m_clrTextHot;
//     if (afxGlobalData.<first DWORD> == 0) {          // 0x3ba380
//         afxGlobalData.Initialize();                  // 0x6a5c0
//         afxGlobalData.<first DWORD> = 1;
//     }
//     return *(COLORREF*)(&afxGlobalData + 0x34);
// afxGlobalData + 0x34 is the cached button-text colour:
// ?UpdateSysColors@AFX_GLOBAL_DATA@@QEAAXXZ (RVA 0x6afd0) fills it at 0x6b0bb
// with ::GetSysColor(0x12), and 0x12 is COLOR_BTNTEXT.  (Its neighbours check
// out the same way: +0x28 <- COLOR_BTNFACE(15), +0x2c <- COLOR_BTNSHADOW(16),
// +0x30 <- COLOR_BTNHIGHLIGHT(20).)
//
// Deviations: OpenMFC models neither afxGlobalData nor its lazy Initialize, so
// the fallback reads the colour live from the system instead of from the
// cache.  Also note that retail's m_clrTextHot static is initialised to
// 0xFFFFFFFF (verified in the retail image at 0x3aab54) whereas OpenMFC's
// storage in featurepack/toolbar/StaticData.cpp starts at 0, so today the
// sentinel branch is never taken and this returns black; see the header
// request filed alongside this change.
// Symbol: ?GetHotTextColor@CMFCToolBar@@SAKXZ
extern "C" unsigned long MS_ABI impl__GetHotTextColor_CMFCToolBar__SAKXZ() {
    if (impl__m_clrTextHot_CMFCToolBar__1KA != 0xFFFFFFFFu) {
        return impl__m_clrTextHot_CMFCToolBar__1KA;
    }
    return static_cast<unsigned long>(::GetSysColor(COLOR_BTNTEXT));
}

// Retail (mfc140.dll RVA 0x158df0), fully transcribed.  It is a four-way pick
// between the caller's two "regular" collections and its two "large" ones.
// With the parameters numbered by register (rdx, r8, r9, [rsp+0x28]):
//     BOOL bMenuMode = m_bMenuMode;                       // 0x10ec
//     if (m_bLocked) {                                    // 0x10b8
//         if (bMenuMode)                       return p2;
//         if (CMFCToolBar::m_bLargeIcons == 0) return p2; // 0x3b70c8
//         if (p4->m_iCount > 0)                return p4; // CMFCToolBarImages +8
//         return p2;
//     }
//     if (bMenuMode)                       return p1;
//     if (CMFCToolBar::m_bLargeIcons == 0) return p1;
//     if (p3->m_iCount > 0)                return p3;
//     return p1;
// So the odd parameters serve the unlocked bar and the even ones the locked
// bar, and the large pair is only taken when large icons are on AND that
// collection actually holds images.  m_iCount at CMFCToolBarImages + 8 is the
// offset pinned in include/openmfc/afxmfc.h; retail's GetCount() is inline
// (mfc140 exports no ?GetCount@CMFCToolBarImages@@ at all), which is why the
// count appears here as a bare member load.
//
// Deviation, and it matters: the count is read straight out of that member,
// exactly as retail does, using the same raw-offset idiom the sibling
// featurepack/toolbar/CMFCToolBarImages.cpp uses on its own members.  OpenMFC
// keeps the live image count in a side table and writes the member only in
// CopyTemp, so until m_iCount is maintained the large-image branches will not
// fire and this returns the regular collection -- which is also what retail
// returns whenever large icons are off.  The control flow is otherwise exact.
// Symbol: ?GetImageList@CMFCToolBar@@IEBAPEAVCMFCToolBarImages@@AEAV2@000@Z
extern "C" CMFCToolBarImages* MS_ABI
impl__GetImageList_CMFCToolBar__IEBAPEAVCMFCToolBarImages__AEAV2_000_Z(
    const CMFCToolBar* pThis,
    CMFCToolBarImages* pRegularUnlocked,   // p1: chosen when !m_bLocked
    CMFCToolBarImages* pRegularLocked,     // p2: chosen when  m_bLocked
    CMFCToolBarImages* pLargeUnlocked,     // p3
    CMFCToolBarImages* pLargeLocked)       // p4
// (The parameters are named for the roles the disassembly proves, not for the
// names the shipping afxtoolbar.h gives them, which are not evidenced here.)
{
    if (!pThis) return pRegularUnlocked;

    // CMFCToolBarImages::m_iCount lives at +8 (see the layout comment in
    // include/openmfc/afxmfc.h); it is protected, so it is read by offset the
    // way featurepack/toolbar/CMFCToolBarImages.cpp reads its own members.
    const auto imageCount = [](const CMFCToolBarImages* p) -> int {
        return p ? *reinterpret_cast<const int*>(
                        reinterpret_cast<const char*>(p) + 8) : 0;
    };

    const bool bLargeAvailable =
        pThis->m_bMenuMode == 0 && impl__m_bLargeIcons_CMFCToolBar__1HA != 0;

    if (pThis->m_bLocked) {
        if (bLargeAvailable && imageCount(pLargeLocked) > 0) {
            return pLargeLocked;
        }
        return pRegularLocked;
    }

    if (bLargeAvailable && imageCount(pLargeUnlocked) > 0) {
        return pLargeUnlocked;
    }
    return pRegularUnlocked;
}

// Retail (mfc140.dll RVA 0x14d5e0), fully transcribed:
//     if (lpRect == NULL) AfxThrowInvalidArgException();   // 0x225b80
//     CMFCToolBarButton* p = GetButton(nIndex);            // 0x14e470
//     *lpRect = (p == NULL) ? CRect(0,0,0,0)
//                           : p->GetInvalidateRect();      // button vtable +0x120
//
// Deviation: OpenMFC has no DLL-internal vtable for CMFCToolBarButton, so the
// virtual cannot be dispatched.  Both the base CMFCToolBarButton vtable
// (0x180313e98) and the CMFCToolBarMenuButton one (0x180316338) put the same
// body at +0x120 (RVA 0x23890), whose whole text is
// `movups 0x68(%rcx),%xmm0 ; mov %rdx,%rax ; movdqu %xmm0,(%rdx) ; ret`
// -- i.e. `return m_rect` into the hidden CRect slot.
// The null-lpRect throw becomes a plain early return: OpenMFC does not raise
// MFC exceptions from these thunks.
// Symbol: ?GetInvalidateItemRect@CMFCToolBar@@UEBAXHPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__GetInvalidateItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z(
    const CMFCToolBar* pThis, int nIndex, RECT* lpRect)
{
    if (!lpRect) return;
    ::SetRectEmpty(lpRect);
    if (!pThis) return;

    if (const CMFCToolBarButton* pButton = pThis->GetButton(nIndex)) {
        const CRect rc = pButton->GetInvalidateRect();
        lpRect->left   = rc.left;
        lpRect->top    = rc.top;
        lpRect->right  = rc.right;
        lpRect->bottom = rc.bottom;
    }
}

// Retail (mfc140.dll RVA 0x14d580), fully transcribed:
//     CMFCToolBarButton* p = GetButton(nIndex);   // 0x14e470
//     return p ? p->m_nID : 0;                    // +0x24
// (As in GetButtonStyle, the NULL path just leaves GetButton's zero in eax.)
// Symbol: ?GetItemID@CMFCToolBar@@QEBAIH@Z
extern "C" unsigned int MS_ABI impl__GetItemID_CMFCToolBar__QEBAIH_Z(
    const CMFCToolBar* pThis, int nIndex)
{
    if (!pThis) return 0;
    const CMFCToolBarButton* pButton = pThis->GetButton(nIndex);
    return pButton ? pButton->m_nID : 0u;
}

// Retail (mfc140.dll RVA 0x14d5a0), fully transcribed:
//     if (lpRect == NULL) AfxThrowInvalidArgException();   // 0x225b80
//     CMFCToolBarButton* p = GetButton(nIndex);            // 0x14e470
//     *lpRect = (p == NULL) ? CRect(0,0,0,0) : p->m_rect;  // +0x68
// (the copy is a single 16-byte movups/movdqu pair, so all four LONGs move).
// m_rect @104 in include/openmfc/afxmfc.h is the same 0x68.  The only
// deviation is the null-lpRect throw, which becomes an early return.
// Symbol: ?GetItemRect@CMFCToolBar@@UEBAXHPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__GetItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z(
    const CMFCToolBar* pThis, int nIndex, RECT* lpRect)
{
    if (!lpRect) return;
    ::SetRectEmpty(lpRect);
    if (!pThis) return;

    if (const CMFCToolBarButton* pButton = pThis->GetButton(nIndex)) {
        const CRect& rc = pButton->m_rect;
        lpRect->left   = rc.left;
        lpRect->top    = rc.top;
        lpRect->right  = rc.right;
        lpRect->bottom = rc.bottom;
    }
}

// Retail (mfc140.dll RVA 0x155b90), fully transcribed:
//     CSize sz = CMFCToolBar::m_sizeMenuButton;       // 0x3aaee8, loaded as one qword
//     if (sz.cx == -1) sz = CMFCToolBar::m_sizeButton; // 0x3aaf88 (cmove on the qword)
//     *pRet = sz; return pRet;
// Only cx is tested; the whole 8-byte CSize is then swapped.  Both statics are
// defined in this file and already carry retail's initial values, verified
// against the retail image: m_sizeMenuButton = (-1,-1), m_sizeButton = (23,22).
//
// The generated stub this replaces also had the struct return wrong -- the
// hidden CSize slot arrives in rcx for a static (no `this`) and must come back
// in rax; it returned nullptr.  Both are fixed here.
// Symbol: ?GetMenuButtonSize@CMFCToolBar@@SA?AVCSize@@XZ
extern "C" CSize* MS_ABI impl__GetMenuButtonSize_CMFCToolBar__SA_AVCSize__XZ(CSize* pRet) {
    if (!pRet) return pRet;
    if (impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A.cx == -1) {
        pRet->cx = impl__m_sizeButton_CMFCToolBar__1VCSize__A.cx;
        pRet->cy = impl__m_sizeButton_CMFCToolBar__1VCSize__A.cy;
    } else {
        pRet->cx = impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A.cx;
        pRet->cy = impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A.cy;
    }
    return pRet;
}

// Retail (RVA 0x157400, mfc140u), fully transcribed:
//     CSize size = (m_sizeMenuImage.cx == -1) ? m_sizeImage : m_sizeMenuImage;
//                                   // 0x3b1c38 cx test, cmove of 0x3b1cb8
//     if (!afxGlobalData.<+0>) { Initialize(); <+0> = 1; }      // 0x3c1620
//     double scale = afxGlobalData.<+0x2c0> ? afxGlobalData.<+0x2b8> : 1.0;
//     if (scale != 1.0) {              // ucomisd against the 1.0 at 0x34ff68
//         size.cy = (int)(size.cy * scale + 0.5);   // 0.5 is 0x34fef0
//         size.cx = (int)(size.cx * scale + 0.5);   // the gate + scale are
//     }                                             // re-read before each use
//     return size;
// The hidden CSize slot arrives in rcx (static, no `this`) and is returned in
// rax.  The generated stub took a `void**` and returned nullptr, which is
// wrong on both counts.
// Symbol: ?GetMenuImageSize@CMFCToolBar@@SA?AVCSize@@XZ
extern "C" CSize* MS_ABI impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(CSize* pRet) {
    if (!pRet) return pRet;
    if (impl__m_sizeMenuImage_CMFCToolBar__1VCSize__A.cx == -1) {
        pRet->cx = impl__m_sizeImage_CMFCToolBar__1VCSize__A.cx;
        pRet->cy = impl__m_sizeImage_CMFCToolBar__1VCSize__A.cy;
    } else {
        pRet->cx = impl__m_sizeMenuImage_CMFCToolBar__1VCSize__A.cx;
        pRet->cy = impl__m_sizeMenuImage_CMFCToolBar__1VCSize__A.cy;
    }
    EnsureGlobalDataInitialized();
    const double scale = GlobalDataInt(kGlobalDataImageScaleOn) != 0
                             ? GlobalDataDouble(kGlobalDataImageScale) : 1.0;
    if (scale != 1.0) {
        pRet->cy = static_cast<int>(pRet->cy * scale + 0.5);
        pRet->cx = static_cast<int>(pRet->cx * scale + 0.5);
    }
    return pRet;
}

// Retail (RVA 0x158d10, mfc140u), fully transcribed:
//     if (m_bDrawTextLabels) return m_nMaxBtnHeight;              // 0x10cc, 0x1130
//     int cy = m_bMenuMode                                         // 0x10ec
//         ? (m_sizeMenuButton.cy > 0 ? m_sizeMenuButton.cy : m_sizeButton.cy)
//                                                // 0x3b1d0c / 0x3b1e3c
//         : GetButtonSize().cy;                  // 0x239b4, the inlined
//                                                // afxtoolbar.h GetButtonSize
//     if (!afxGlobalData.<+0>) { Initialize(); <+0> = 1; }
//     int cyText = (m_dwStyle & CBRS_ORIENT_HORZ /*0xa000*/)      // 0x104
//                      ? afxGlobalData.<+0x2a8> : afxGlobalData.<+0x2ac>;
//     if (cyText > cy) return cyText;      // both re-read after the gate
//     return cy;                           // recomputed the same way
// Note the menu-mode select tests `m_sizeMenuButton.cy > 0`, not the `cx == -1`
// that GetMenuButtonSize uses.
// Deviation: GetButtonSize() is the side-table CMFCToolBar::GetButtonSize
// defined in this file (the size registered by SetSizes, default 23x22).  The
// retail inline at 0x239b4 instead selects
//     m_bLocked ? (m_bLargeIconsAreEnbaled ? m_sizeCurButtonLocked /*0x1168*/
//                                          : m_sizeButtonLocked    /*0x1158*/)
//               : (m_bLargeIconsAreEnbaled ? m_sizeCurButton /*0x3b1ee8*/
//                                          : m_sizeButton    /*0x3b1e38*/)
// and then adds CMFCVisualManager::GetInstance()->GetButtonExtraBorder()
// (vslot 0x290) when IsButtonExtraSizeAvailable() (vslot 0x6c8).  OpenMFC's
// SetSizes writes only the side table, not the exported m_sizeButton static,
// so the side table is the value that tracks SetSizes here; the locked /
// large-icon selection and the extra border are not reproduced.
// Symbol: ?GetRowHeight@CMFCToolBar@@UEBAHXZ
extern "C" int MS_ABI impl__GetRowHeight_CMFCToolBar__UEBAHXZ(const CMFCToolBar* pThis) {
    if (!pThis) return 0;
    if (pThis->m_bDrawTextLabels) return pThis->m_nMaxBtnHeight;

    int cy;
    if (pThis->m_bMenuMode) {
        const long cyMenu = impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A.cy;
        cy = static_cast<int>(cyMenu > 0 ? cyMenu : impl__m_sizeButton_CMFCToolBar__1VCSize__A.cy);
    } else {
        cy = pThis->GetButtonSize().cy;
    }

    EnsureGlobalDataInitialized();
    const int cyText = GlobalDataTextHeight((pThis->m_dwStyle & 0xa000) != 0);
    return cyText > cy ? cyText : cy;
}

// Retail (RVA 0x150390, mfc140u), fully transcribed:
//     int i = 0;
//     for (node = m_Buttons.head (0x1190); node; node = node->next, i++) {
//         pButton = node->data;  if (!pButton) AfxThrowInvalidArgException();
//         if (::PtInRect(&pButton->m_rect /*+0x68*/, point) &&
//             !pButton->m_bIsHidden /*+0x54*/)
//             return (pButton->m_nStyle & kTbbsSeparator /*+0x28 bit 0*/) ? -1 : i;
//     }
//     return -1;
// (0x1802c72f8 resolves to USER32!PtInRect.)  Same side-table deviation as
// CommandToIndex: the walk runs over GetCount()/GetButton().
// Symbol: ?HitTest@CMFCToolBar@@UEAAHVCPoint@@@Z
extern "C" int MS_ABI impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z(CMFCToolBar* pThis, CPoint point) {
    if (!pThis) return -1;
    const int nCount = pThis->GetCount();
    for (int i = 0; i < nCount; ++i) {
        const CMFCToolBarButton* pButton = pThis->GetButton(i);
        if (!pButton || pButton->IsHidden() || !pButton->IsVisible()) continue;
        if (DropButtonRect(*pThis, *pButton, i).PtInRect(point)) {
            return (pButton->m_nStyle & 0x1) ? -1 : i;
        }
    }
    return -1;
}

// Retail (RVA 0x14eac0, mfc140u), fully decoded:
//     if (!pButton) AfxThrowInvalidArgException();
//     if (m_lstUnpermittedCommands.Find(pButton->m_nID)) return -1;   // 0x11f1c on 0x3b2058
//     if (iInsertAt != -1) {
//         if (iInsertAt < 0 || iInsertAt > m_Buttons.GetCount()) return -1;
//         if (iInsertAt < m_Buttons.GetCount()) {
//             m_Buttons.InsertBefore(m_Buttons.FindIndex(iInsertAt), pButton); // 0x232010
//             pButton->OnChangeParentWnd(this);                     // vslot 0x60
//             return iInsertAt;
//         }
//     }
//     if (m_pCustomizeBtn == NULL) {                                // 0x1300
//         m_Buttons.AddTail(pButton);                               // 0x231e70
//         pButton->OnChangeParentWnd(this);
//         return m_Buttons.GetCount() - 1;
//     }
//     iInsertAt = m_Buttons.GetCount() - 1;          // keep the customize
//     m_Buttons.InsertBefore(FindIndex(iInsertAt), pButton);   // button last
//     pButton->OnChangeParentWnd(this);
//     return iInsertAt;
// (FindIndex is inlined as a head-walk that throws on a bad index.)
// Deviations:
//  * the button goes into the side table that GetCount()/GetButton()/
//    CommandToIndex/HitTest read (mfccore.cpp g_toolBarStates), not the
//    m_Buttons CObList, and is marked owned so the toolbar's cleanup deletes it
//    as retail's RemoveAllButtons would.  RemoveButton/RemoveAllButtons above
//    still operate on the CObList, so a button inserted here is not removable
//    through them -- a pre-existing split this change does not widen: those two
//    already could not see SetButtons' buttons either.
// Symbol: ?InsertButton@CMFCToolBar@@MEAAHPEAVCMFCToolBarButton@@H@Z
extern "C" int MS_ABI impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z(
    CMFCToolBar* pThis, CMFCToolBarButton* pButton, int iInsertAt) {
    if (!pThis || !pButton) return -1;

    ToolBarState& state = g_toolBarStates[pThis];
    const int nCount = static_cast<int>(state.buttons.size());
    const auto attach = [pThis, pButton](int index) {
        SyncToolbarButtonList(*pThis);
        ButtonChangeParentWnd(pButton, pThis);
        if (IsEmbeddedToolbarControl(*pButton)) RestoreNativeToolbarButtons(*pThis);
        return index;
    };

    // SetNonPermittedCommands bans commands from every toolbar.
    if (UIntListFind(&impl__m_lstUnpermittedCommands_CMFCToolBar__1V__CList_II__A, pButton->m_nID)) return -1;

    if (iInsertAt != -1) {
        if (iInsertAt < 0 || iInsertAt > nCount) return -1;
        if (iInsertAt < nCount) {
            state.buttons.insert(state.buttons.begin() + iInsertAt, pButton);
            state.ownedButtons.insert(pButton);
            return attach(iInsertAt);
        }
    }

    if (pThis->m_pCustomizeBtn == nullptr) {
        state.buttons.push_back(pButton);
        state.ownedButtons.insert(pButton);
        return attach(nCount);
    }

    // A customize button is present: insert in front of it (it stays last).
    iInsertAt = nCount - 1;
    if (iInsertAt < 0) return -1;   // retail's FindIndex(-1) throws here
    state.buttons.insert(state.buttons.begin() + iInsertAt, pButton);
    state.ownedButtons.insert(pButton);
    return attach(iInsertAt);
}

// Retail (RVA 0x14e940, mfc140u), fully transcribed:
//     CRuntimeClass* pRTC = button.GetRuntimeClass();   // vslot 0
//     if (!pRTC) AfxThrowInvalidArgException();
//     CMFCToolBarButton* pButton = (CMFCToolBarButton*)pRTC->CreateObject();  // 0x234d60
//     if (!pButton) AfxThrowInvalidArgException();
//     pButton->CopyFrom(button);                        // vslot 0x38
//     int iIndex = InsertButton(pButton, (int)iInsertAt);   // vslot 0x690
//     if (iIndex < 0) delete pButton;                   // vslot 8, flag 1
//     return iIndex;
// GetRuntimeClass is slot 0 under both vtable ABIs, so the C++ virtual call is
// safe on MSVC-built and mingw-built buttons alike.  Deviations: CopyFrom
// goes through the exported base body (a derived CopyFrom override is not
// reached -- no dispatchable button vtable); InsertButton is this file's
// export rather than vslot 0x690; and the throws are early returns.
// Symbol: ?InsertButton@CMFCToolBar@@UEAAHAEBVCMFCToolBarButton@@_J@Z
extern "C" int MS_ABI impl__InsertButton_CMFCToolBar__UEAAHAEBVCMFCToolBarButton___J_Z(
    CMFCToolBar* pThis, const CMFCToolBarButton* pSrc, __int64 iInsertAt) {
    if (!pThis || !pSrc) return -1;

    CMFCToolBarButton* pButton = nullptr;
    if (pSrc->IsKindOf(RUNTIME_CLASS(CMFCToolBarComboBoxButton)) ||
        pSrc->IsKindOf(RUNTIME_CLASS(CMFCToolBarDateTimeCtrl))) {
        pButton = CloneToolBarButton(*pSrc);
    } else {
        CRuntimeClass* type = pSrc->GetRuntimeClass();
        if (!type) return -1;
        pButton = static_cast<CMFCToolBarButton*>(
            impl__CreateObject_CRuntimeClass__QEAAPEAVCObject__XZ(type));
        if (pButton) pButton->CopyFrom(*pSrc);
    }
    if (!pButton) return -1;

    const int iIndex = impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z(
        pThis, pButton, static_cast<int>(iInsertAt));
    if (iIndex < 0) {
        delete pButton;
    }
    return iIndex;
}

// Retail (RVA 0x15b500, mfc140u), fully transcribed:
//     if (iInsertAt != -1 && (iInsertAt < 0 || iInsertAt > m_OrigResetButtons.GetCount()))
//         return -1;                                             // 0x1210
//     pRTC = button.GetRuntimeClass(); if (!pRTC) throw;
//     pButton = pRTC->CreateObject(); if (!pButton) throw;        // 0x234d60
//     pButton->CopyFrom(button);                                  // vslot 0x38
//     if (iInsertAt == -1 || iInsertAt == m_OrigResetButtons.GetCount()) {
//         m_OrigResetButtons.AddTail(pButton);                    // 0x231e70
//         return m_OrigResetButtons.GetCount() - 1;
//     }
//     m_OrigResetButtons.InsertBefore(FindIndex(iInsertAt), pButton);  // 0x232010
//     return iInsertAt;
// m_OrigResetButtons (0x11f8) is the real CObList here, as in
// RemoveResetStateButton above.  Same CopyFrom / throw deviations as the
// InsertButton overload above.
// Symbol: ?InsertResetStateButton@CMFCToolBar@@IEAAHAEBVCMFCToolBarButton@@H@Z
extern "C" int MS_ABI impl__InsertResetStateButton_CMFCToolBar__IEAAHAEBVCMFCToolBarButton__H_Z(
    CMFCToolBar* pThis, const CMFCToolBarButton* pSrc, int iInsertAt) {
    if (!pThis || !pSrc) return -1;

    const INT_PTR nCount = pThis->m_OrigResetButtons.GetCount();
    if (iInsertAt != -1 && (iInsertAt < 0 || iInsertAt > nCount)) return -1;

    CRuntimeClass* pRTC = pSrc->GetRuntimeClass();
    if (!pRTC) return -1;
    CMFCToolBarButton* pButton = static_cast<CMFCToolBarButton*>(
        impl__CreateObject_CRuntimeClass__QEAAPEAVCObject__XZ(pRTC));
    if (!pButton) return -1;

    pButton->CopyFrom(*pSrc);

    if (iInsertAt == -1 || iInsertAt == nCount) {
        pThis->m_OrigResetButtons.AddTail(pButton);
        return static_cast<int>(pThis->m_OrigResetButtons.GetCount() - 1);
    }

    CObList::POSITION pos = pThis->m_OrigResetButtons.FindIndex(iInsertAt);
    if (pos == CObList::POSITION(nullptr)) {
        delete pButton;   // retail throws before allocating; keep no leak
        return -1;
    }
    pThis->m_OrigResetButtons.InsertBefore(pos, pButton);
    return iInsertAt;
}

// Retail (RVA 0x14ebb0, mfc140u), fully transcribed:
//     if (m_Buttons.GetCount() == 0 || iInsertAt == 0) return -1;   // 0x11a0
//     CMFCToolBarButton* pSep = new CMFCToolBarButton();   // 0x88 bytes, ctor 0x15bec0
//     pSep->m_nStyle = kTbbsSeparator;                     // +0x28 = 1
//     int iIndex = InsertButton(pSep, (int)iInsertAt);     // vslot 0x690
//     if (iIndex == -1) delete pSep;                       // vslot 8, flag 1
//     return iIndex;
// Deviations: the count comes from the side table (GetCount()), and
// InsertButton is this file's export rather than vslot 0x690.
// Symbol: ?InsertSeparator@CMFCToolBar@@UEAAH_J@Z
extern "C" int MS_ABI impl__InsertSeparator_CMFCToolBar__UEAAH_J_Z(CMFCToolBar* pThis, __int64 iInsertAt) {
    if (!pThis) return -1;
    if (pThis->GetCount() == 0 || iInsertAt == 0 || iInsertAt < -1 || iInsertAt > INT_MAX) return -1;

    std::unique_ptr<CMFCToolBarButton> separator(new (std::nothrow) CMFCToolBarButton());
    if (!separator) return -1;
    separator->m_nStyle = TBSTYLE_SEP;
    const int index = openmfc::detail::Virtual<210>(impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z)(
        pThis, separator.get(), static_cast<int>(iInsertAt));
    if (index >= 0) separator.release();
    return index;
}

// Retail (RVA 0x152290, mfc140u), fully transcribed:
//     if (m_bDisableCustomize) return;                        // 0x10f8
//     m_iDragIndex = -1;                                      // 0x1148
//     CRect rect = m_rectDrag; ::InflateRect(&rect, 2, 2);    // 0x12a0
//     ::InvalidateRect(m_hWnd, &rect, TRUE);
//     ::UpdateWindow(m_hWnd);
//     ::SetRectEmpty(&m_rectDrag);
//     m_iDragIndex = -1;                                      // written twice
//     m_DropSource.m_bDeleteOnDrop = TRUE;                    // 0x3c2578, see top
// (0x1802c72e8/0x2c7128/0x2c7300/0x2c7348 resolve to USER32!InflateRect /
// InvalidateRect / UpdateWindow / SetRectEmpty.)
// Symbol: ?OnDragLeave@CMFCToolBar@@MEAAXXZ
extern "C" void MS_ABI impl__OnDragLeave_CMFCToolBar__MEAAXXZ(CMFCToolBar* pThis) {
    if (!pThis) return;
    if (pThis->m_bDisableCustomize) return;

    pThis->m_iDragIndex = -1;
    RECT rect = { pThis->m_rectDrag.left, pThis->m_rectDrag.top,
                  pThis->m_rectDrag.right, pThis->m_rectDrag.bottom };
    ::InflateRect(&rect, 2, 2);
    ::InvalidateRect(pThis->m_hWnd, &rect, TRUE);
    ::UpdateWindow(pThis->m_hWnd);
    pThis->m_rectDrag.left = pThis->m_rectDrag.top = 0;
    pThis->m_rectDrag.right = pThis->m_rectDrag.bottom = 0;
    pThis->m_iDragIndex = -1;
    SetDropSourceDeleteOnDrop(TRUE);
}

// Retail (RVA 0x152340, mfc140u), fully transcribed:
//     if (m_bLocked || m_bDisableCustomize) return DROPEFFECT_NONE;  // 0x10b8, 0x10f8
//     CMFCToolBarButton* p = CMFCToolBarButton::CreateFromOleData(pDataObject); // 0x15c790
//     if (!p) return DROPEFFECT_NONE;
//     BOOL bAllow = p->CanBeDropped(this);    // vslot 0x30; the base body is
//     delete p;                               // `mov eax,1; ret` (0x3a60)
//     if (!bAllow) return DROPEFFECT_NONE;
//     m_bIsDragCopy = dwKeyState & MK_CONTROL;                  // 0x10e0 (the
//                                                               // masked word, 8, not 1)
//     if (m_pDragButton == NULL) {                              // 0x12f0
//         int iSel = m_iSelected; m_iSelected = -1;             // 0x113c
//         if (iSel != -1) { InvalidateButton(iSel); ::UpdateWindow(m_hWnd); }  // 0x14fe50
//     }
//     CRect rectOld = m_rectDrag;                               // 0x12a0
//     int iDrag = FindDropIndex(point, m_rectDrag);             // vslot 0x7d0, by reference
//     if (!::EqualRect(&rectOld, &m_rectDrag)) {
//         m_iDragIndex = iDrag;                                 // 0x1148
//         ::InflateRect(&rectOld, 2, 2); ::InvalidateRect(m_hWnd, &rectOld, TRUE);
//         CRect r2 = m_rectDrag; ::InflateRect(&r2, 2, 2);
//         ::InvalidateRect(m_hWnd, &m_rectDrag, TRUE);   // NB: the member, not
//         ::UpdateWindow(m_hWnd);                        // the inflated copy
//     }
//     int iHot = HitTest(point);                                // vslot 0x730
//     int iPrev = m_iHighlighted; m_iHighlighted = iHot;        // 0x1138
//     if (iPrev != iHot) OnChangeHot(iHot);                     // vslot 0x770
//     if (iDrag == -1) return DROPEFFECT_NONE;
//     return m_bIsDragCopy ? DROPEFFECT_COPY : DROPEFFECT_MOVE; // neg/sbb +2
// The second InflateRect really is on a copy that is then never used -- the
// invalidate at 0x15248b passes rdi (&m_rectDrag).  Reproduced as-is.
// FindDropIndex, HitTest and OnChangeHot use their toolbar base implementations.
// Symbol: ?OnDragOver@CMFCToolBar@@MEAAKPEAVCOleDataObject@@KVCPoint@@@Z
extern "C" unsigned long MS_ABI impl__OnDragOver_CMFCToolBar__MEAAKPEAVCOleDataObject__KVCPoint___Z(
    CMFCToolBar* pThis, COleDataObject* pDataObject, unsigned long dwKeyState, CPoint point) {
    if (!pThis) return DROPEFFECT_NONE;
    if (pThis->m_bLocked || pThis->m_bDisableCustomize) return DROPEFFECT_NONE;

    std::unique_ptr<CMFCToolBarButton> probe(CMFCToolBarButton::CreateFromOleData(pDataObject));
    if (!probe || !probe->CanBeDropped(pThis)) return DROPEFFECT_NONE;
    probe.reset();

    // Retail stores the masked word itself (`and $0x8,%ebp; mov %ebp,0x10e0`),
    // so a client reading m_bIsDragCopy sees 8, not 1.
    pThis->m_bIsDragCopy = static_cast<int>(dwKeyState & MK_CONTROL);

    if (pThis->m_pDragButton == nullptr) {
        const int iSel = pThis->m_iSelected;
        pThis->m_iSelected = -1;
        if (iSel != -1) {
            impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pThis, iSel);
            ::UpdateWindow(pThis->m_hWnd);
        }
    }

    RECT rectOld = { pThis->m_rectDrag.left, pThis->m_rectDrag.top,
                     pThis->m_rectDrag.right, pThis->m_rectDrag.bottom };
    const int iDragIndex = openmfc::detail::Virtual<250>(impl__FindDropIndex_CMFCToolBar__MEBAHVCPoint__AEAVCRect___Z)(
        pThis, point, &pThis->m_rectDrag);
    RECT rectNew = { pThis->m_rectDrag.left, pThis->m_rectDrag.top,
                     pThis->m_rectDrag.right, pThis->m_rectDrag.bottom };
    pThis->m_iDragIndex = iDragIndex;
    if (!::EqualRect(&rectOld, &rectNew)) {
        ::InflateRect(&rectOld, 2, 2);
        ::InvalidateRect(pThis->m_hWnd, &rectOld, TRUE);
        RECT rectInflated = rectNew;
        ::InflateRect(&rectInflated, 2, 2);     // computed and unused, as retail
        ::InvalidateRect(pThis->m_hWnd, &rectNew, TRUE);
        ::UpdateWindow(pThis->m_hWnd);
    }

    const int iHot = openmfc::detail::Virtual<230>(impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z)(pThis, point);
    const int iPrevHot = pThis->m_iHighlighted;
    pThis->m_iHighlighted = iHot;
    if (iPrevHot != iHot) {
        openmfc::detail::Virtual<238>(impl__OnChangeHot_CMFCToolBar__UEAAXH_Z)(pThis, iHot);
    }

    if (iDragIndex == -1) return DROPEFFECT_NONE;
    return pThis->m_bIsDragCopy ? DROPEFFECT_COPY : DROPEFFECT_MOVE;
}

// Retail (RVA 0x152520, mfc140u), fully decoded:
//     if (m_bDisableCustomize) return FALSE;                     // 0x10f8
//     int iDragIndex = m_iDragIndex; if (iDragIndex < 0) return FALSE;   // 0x1148
//     CMFCToolBarButton* pDragButton = m_pDragButton; m_pDragButton = NULL; // 0x12f0
//     OnDragLeave();                                             // vslot 0x7b8
//     int iHit = HitTest(point);                                 // vslot 0x730
//     if (iHit >= 0 && GetButton(iHit) == pDragButton) return FALSE;  // 0x14fe00
//     CMFCToolBarButton* pButton = CreateDroppedButton(pDataObject);   // vslot 0x808
//     if (!pButton) return FALSE;
//     if (!pButton->OnBeforeDrop(this)) { delete pButton; return TRUE; }  // vslot 0x100
//     pButton->m_bDragFromCollection = FALSE;                    // +0x20
//     if (pDragButton && dropEffect != DROPEFFECT_COPY) {
//         int iIndex = ButtonToIndex(pDragButton);               // 0x14f000
//         if (iDragIndex == iIndex || iDragIndex == iIndex + 1) {
//             AddRemoveSeparator(pDragButton, m_ptStartDrag, point);   // vslot 0x838
//             delete pButton; return TRUE;
//         }
//         RemoveButton(iIndex);                                  // vslot 0x6a8
//         if (iDragIndex > iIndex) iDragIndex--;
//         iDragIndex = min(iDragIndex, m_Buttons.GetCount());    // 0x11a0
//     }
//     if (InsertButton(pButton, iDragIndex) == -1) { delete pButton; return FALSE; }  // vslot 0x690
//     AdjustLayout();                                            // vslot 0x428
//     CWnd* pParent = CWnd::FromHandle(::GetParent(m_hWnd));     // 0x28ad70
//     if (pParent->IsKindOf(RUNTIME_CLASS(CMFCTabCtrl))) {       // 0x312be0
//         CWnd* pGrand = CWnd::FromHandle(::GetParent(pParent->m_hWnd));
//         if (pGrand && pGrand->IsKindOf(RUNTIME_CLASS(CMFCToolBar)))   // 0x3b15f8
//             pGrand->RecalcLayout();                            // vslot 0x430
//     }
//     if (m_bAltCustomizeMode) pButton->SaveBarState();          // 0x3be36c, vslot 0x110
//     m_iSelected = -1;
//     ::RedrawWindow(m_hWnd, NULL, NULL, 0x505);
//     pParent = CWnd::FromHandle(::GetParent(m_hWnd));
//     if (pParent && pParent->IsKindOf(RUNTIME_CLASS(CMFCPopupMenu)))   // 0x3b1448
//         ::RedrawWindow(pParent->m_hWnd, NULL, NULL, 0x505);
//     return TRUE;
// (0x1802c72d8 = USER32!GetParent, 0x2c7130 = RedrawWindow; the retail
// vtable at 0x1803157c8 names 0x7b8 OnDragLeave, 0x808 CreateDroppedButton,
// 0x838 AddRemoveSeparator, 0x430 CPane::RecalcLayout, 0x428 AdjustLayout.)
// The live toolbar owns the original and the restored button until a move succeeds.
// Symbol: ?OnDrop@CMFCToolBar@@MEAAHPEAVCOleDataObject@@KVCPoint@@@Z
extern "C" int MS_ABI impl__OnDrop_CMFCToolBar__MEAAHPEAVCOleDataObject__KVCPoint___Z(
    CMFCToolBar* pThis, COleDataObject* pDataObject, unsigned long dropEffect, CPoint point) {
    if (!pThis) return FALSE;
    if (pThis->m_bDisableCustomize) return FALSE;

    int iDragIndex = pThis->m_iDragIndex;
    if (iDragIndex < 0) return FALSE;

    CMFCToolBarButton* pDragButton = pThis->m_pDragButton;
    pThis->m_pDragButton = nullptr;

    openmfc::detail::Virtual<247>(impl__OnDragLeave_CMFCToolBar__MEAAXXZ)(pThis);

    const int iHit = openmfc::detail::Virtual<230>(impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z)(pThis, point);
    if (iHit >= 0 && pThis->GetButton(iHit) == pDragButton) return FALSE;

    CMFCToolBarButton* pButton =
        openmfc::detail::Virtual<257>(impl__CreateDroppedButton_CMFCToolBar__MEAAPEAVCMFCToolBarButton__PEAVCOleDataObject___Z)(
            pThis, pDataObject);
    if (!pButton) return FALSE;

    std::unique_ptr<CMFCToolBarButton> dropped(pButton);
    if (!dropped->OnBeforeDrop(pThis)) return FALSE;
    dropped->m_bDragFromCollection = FALSE;

    const int sourceIndex = pDragButton && dropEffect != DROPEFFECT_COPY ?
        impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(pThis, pDragButton) : -1;
    if (sourceIndex >= 0 && (iDragIndex == sourceIndex || iDragIndex == sourceIndex + 1)) {
        openmfc::detail::Virtual<263>(impl__AddRemoveSeparator_CMFCToolBar__MEAAXPEBVCMFCToolBarButton__AEBVCPoint__1_Z)(
            pThis, pDragButton, &pThis->m_ptStartDrag, &point);
        return TRUE;
    }

    // Insert first so a rejected insertion leaves the original button available.
    if (openmfc::detail::Virtual<210>(impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z)(pThis, dropped.get(), iDragIndex) < 0)
        return FALSE;
    dropped.release();
    if (sourceIndex >= 0) {
        const int originalIndex = impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(pThis, pDragButton);
        if (auto it = g_toolBarStates.find(pThis); it != g_toolBarStates.end())
            RemoveLiveToolbarButton(*pThis, it->second, originalIndex);
    }

    RestoreNativeToolbarButtons(*pThis);

    CWnd* pParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_hWnd));
    if (pParent && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                       pParent, impl__GetThisClass_CMFCTabCtrl__SAPEAUCRuntimeClass__XZ())) {
        CWnd* pGrand = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pParent->m_hWnd));
        if (pGrand && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                          pGrand, impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ())) {
            openmfc::detail::Virtual<134>(impl__RecalcLayout_CPane__UEAAXXZ)(static_cast<CPane*>(pGrand));   // vslot 0x430
        }
    }

    // A quick Alt+drag happens without the customize dialog, so the button
    // stores its bar now.
    if (impl__m_bAltCustomizeMode_CMFCToolBar__1HA && impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(pThis, pButton) >= 0)
        pButton->SaveBarState();

    pThis->m_iSelected = -1;
    ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, 0x505);

    pParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_hWnd));
    if (pParent && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                       pParent, impl__GetThisClass_CMFCPopupMenu__SAPEAUCRuntimeClass__XZ())) {
        ::RedrawWindow(pParent->m_hWnd, nullptr, nullptr, 0x505);
    }
    return TRUE;
}

// Retail: the WM_ERASEBKGND entry of the CMFCToolBar message map (0x315270,
// mfc140u) points at 0x3a60, a COMDAT-folded `mov eax,1; ret` shared with
// OnNcHitTest below and several unrelated exports.  The background is left
// to the paint path.
// Symbol: ?OnEraseBkgnd@CMFCToolBar@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCToolBar__IEAAHPEAVCDC___Z(CMFCToolBar* pThis, CDC* pDC) {
    (void)pThis; (void)pDC;
    return TRUE;
}

// Retail (RVA 0x159860, mfc140u; the WM_USER+23 (0x417) entry of the message
// map), fully transcribed.  lParam is a TBBUTTON*:
//     CMFCToolBarButton* p = GetButton((int)wParam);            // 0x14fe00
//     UINT style = p ? p->m_nStyle : 0;                         // +0x28
//     pTB->fsStyle = (BYTE)style;                               // +9
//     pTB->fsState = (BYTE)(style >> 16);                       // +8
//     p = GetButton((int)wParam);                               // called again
//     pTB->idCommand = p ? p->m_nID : 0;                        // +4, +0x24
//     pTB->iBitmap = 0; pTB->dwData = 0; pTB->iString = 0;      // +0, +0x10, +0x18
//     return TRUE;
// (When GetButton returns NULL retail just uses the zero left in eax.)
// Symbol: ?OnGetButton@CMFCToolBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnGetButton_CMFCToolBar__IEAA_J_K_J_Z(
    CMFCToolBar* pThis, unsigned __int64 wParam, __int64 lParam) {
    TBBUTTON* pTB = reinterpret_cast<TBBUTTON*>(lParam);
    if (!pThis || !pTB) return 0;   // retail would fault on a NULL lParam
    const CMFCToolBarButton* pButton = pThis->GetButton(static_cast<int>(wParam));
    const unsigned int nStyle = pButton ? pButton->m_nStyle : 0u;
    pTB->fsStyle = static_cast<BYTE>(nStyle);
    pTB->fsState = static_cast<BYTE>(nStyle >> 16);
    pButton = pThis->GetButton(static_cast<int>(wParam));
    pTB->idCommand = pButton ? static_cast<int>(pButton->m_nID) : 0;
    pTB->iBitmap = 0;
    pTB->dwData = 0;
    pTB->iString = 0;
    return TRUE;
}

// Retail (RVA 0x159830, mfc140u; the WM_USER+24 (0x418) entry of the message
// map) is `movslq 0x11a0(%rcx),%rax; ret` -- m_Buttons.GetCount().  Side-table
// deviation as everywhere in this file.
// Symbol: ?OnGetButtonCount@CMFCToolBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnGetButtonCount_CMFCToolBar__IEAA_J_K_J_Z(
    CMFCToolBar* pThis, unsigned __int64 wParam, __int64 lParam) {
    (void)wParam; (void)lParam;
    if (!pThis) return 0;
    return pThis->GetCount();
}

// Retail (RVA 0x1598d0, mfc140u; the WM_USER+75 (0x44b) entry of the message
// map), fully transcribed:
//     int iIndex = CommandToIndex((UINT)wParam, 0);            // 0x14eed0
//     CString str = GetButtonText(iIndex);                     // 0x14f210
//     if (lParam) ::lstrcpyW((LPWSTR)lParam, str);             // 0x1802c6618
//     return str.GetLength();                                  // CStringData -0x10
// Symbol: ?OnGetButtonText@CMFCToolBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnGetButtonText_CMFCToolBar__IEAA_J_K_J_Z(
    CMFCToolBar* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (!pThis) return 0;
    const int iIndex = impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(
        pThis, static_cast<unsigned int>(wParam), 0);
    const CString strText = pThis->GetButtonText(iIndex);
    if (lParam) {
        ::lstrcpyW(reinterpret_cast<wchar_t*>(lParam), strText.GetString());
    }
    return strText.GetLength();
}

// Retail (RVA 0x159840, mfc140u; the WM_USER+29 (0x41d) entry of the message
// map): `GetItemRect((int)wParam, (LPRECT)lParam)` through vslot 0x6e8 (the
// retail vtable at 0x1803157c8 names that slot GetItemRect), then return TRUE.
// Deviation: this file's GetItemRect export is called directly, so a
// derived-class override is not reached.
// Symbol: ?OnGetItemRect@CMFCToolBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnGetItemRect_CMFCToolBar__IEAA_J_K_J_Z(
    CMFCToolBar* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (!pThis) return 0;
    openmfc::detail::Virtual<221>(impl__GetItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z)(
        pThis, static_cast<int>(wParam), reinterpret_cast<RECT*>(lParam));
    return TRUE;
}

// Symbol: ?OnGlobalFontsChanged@CMFCToolBar@@UEAAXXZ
extern "C" void MS_ABI impl__OnGlobalFontsChanged_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis) {
    if (!pThis) return;
    for (int i = 0; i < pThis->GetCount(); ++i)
        if (auto* button = pThis->GetButton(i)) button->OnGlobalFontsChanged();
}

// Retail (RVA 0x156bc0, mfc140u; the WM_HELPHITTEST (0x366) entry of the
// message map), fully transcribed:
//     OnCancelMode();                                          // 0x1516b0
//     CPoint pt((short)LOWORD(lParam), (short)HIWORD(lParam));
//     int iHit = HitTest(pt);                                  // vslot 0x730
//     if (iHit < 0) { ::MessageBeep((UINT)-1); return -1; }    // 0x1802c7230
//     CMFCToolBarButton* p = GetButton(iHit); if (!p) return -1;   // 0x14fe00
//     if (p->OnContextHelp(this)) return -1;                   // vslot 0xd8; base
//                                                              // is `xor eax,eax` (0x71e0)
//     LRESULT lRes = CWnd::OnHelpHitTest(wParam, lParam);      // 0xc9b0, see below
//     UINT id = p->m_nID;                                      // +0x24
//     if (id - 0xF000 <= 0x1EF)                                // an SC_* id
//         lRes = 0x1EF00 + ((id - 0xF000) >> 4);   // HID_BASE_COMMAND + ID_COMMAND_FROM_SC(id)
//     if (p->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButtonsButton)))   // 0x3188a0
//         lRes = 0x1EF00 + ((p-><+0x88> - 0xF000) >> 4);       // its system-command id
//     if (lRes > 0) SetHelpMode(FALSE);                        // 0x156e50
//     return lRes;
// CWnd::OnHelpHitTest (0xc9b0, not exported) is:
//     INT_PTR nID = OnToolHitTest(pt, NULL);                   // vslot 0xf8
//     if (nID != -1) return HID_BASE_COMMAND /*0x10000*/ + nID;
//     nID = ::GetDlgCtrlID(m_hWnd);                            // 0x1802c72a8
//     return nID ? HID_BASE_CONTROL /*0x50000*/ + nID : 0;
// Symbol: ?OnHelpHitTest@CMFCToolBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnHelpHitTest_CMFCToolBar__IEAA_J_K_J_Z(
    CMFCToolBar* pThis, unsigned __int64 wParam, __int64 lParam) {
    (void)wParam;
    if (!pThis) return -1;

    impl__OnCancelMode_CMFCToolBar__IEAAXXZ(pThis);

    CPoint pt(static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam)));
    const int iHit = ToolbarHitTest(*pThis, pt);
    if (iHit < 0) {
        ::MessageBeep(static_cast<UINT>(-1));
        return -1;
    }
    CMFCToolBarButton* pButton = pThis->GetButton(iHit);
    if (!pButton) return -1;
    // A menu button opens its menu instead of asking for help.
    if (pButton->OnContextHelp(pThis)) return -1;

    // CWnd::OnHelpHitTest, inlined here (see the comment above).
    __int64 lRes;
    const __int64 nToolId = openmfc::detail::Virtual<31>(impl__OnToolHitTest_CMFCToolBar__MEBA_JVCPoint__PEAUtagTOOLINFOW___Z)(
        pThis, pt, nullptr);
    if (nToolId != -1) {
        lRes = 0x10000 + nToolId;
    } else {
        const int nCtrlId = ::GetDlgCtrlID(pThis->m_hWnd);
        lRes = nCtrlId ? 0x50000 + static_cast<unsigned int>(nCtrlId) : 0;
    }

    const unsigned int nID = pButton->m_nID;
    if (nID - 0xF000u <= 0x1EFu) {
        lRes = 0x1EF00 + ((nID - 0xF000u) >> 4);
    }
    if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            pButton, impl__GetThisClass_CMFCToolBarMenuButtonsButton__SAPEAUCRuntimeClass__XZ())) {
        unsigned int nSysCmd;
        std::memcpy(&nSysCmd, reinterpret_cast<const char*>(pButton) + 0x88, sizeof nSysCmd);
        lRes = 0x1EF00 + ((nSysCmd - 0xF000u) >> 4);
    }
    if (lRes > 0) {
        impl__SetHelpMode_CMFCToolBar__SAXH_Z(FALSE);
    }
    return lRes;
}

// Retail (RVA 0x159440, mfc140u; the WM_KILLFOCUS entry of the message map),
// fully transcribed:
//     CWnd::Default();                                            // 0x28ac80
//     if (CMFCToolBar::m_bCustomizeMode) return;                  // 0x3be35c
//     if (pNewWnd && pNewWnd->IsKindOf(RUNTIME_CLASS(CMFCPopupMenu)) &&   // 0x3b1448
//         ((CMFCPopupMenu*)pNewWnd)->GetParentToolBar() == this)  // 0xb75f0
//         return;
//     Deactivate();                                               // vslot 0x6d0
// Deviation: Deactivate is this file's export rather than vslot 0x6d0.
// Symbol: ?OnKillFocus@CMFCToolBar@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnKillFocus_CMFCToolBar__IEAAXPEAVCWnd___Z(CMFCToolBar* pThis, CWnd* pNewWnd) {
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    if (impl__m_bCustomizeMode_CMFCToolBar__1HA != 0) return;
    if (pNewWnd &&
        impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            pNewWnd, impl__GetThisClass_CMFCPopupMenu__SAPEAUCRuntimeClass__XZ()) &&
        impl__GetParentToolBar_CMFCPopupMenu__QEBAPEAVCMFCToolBar__XZ(pNewWnd) == pThis) {
        return;
    }
    openmfc::detail::Virtual<218>(impl__Deactivate_CMFCToolBar__UEAAXXZ)(pThis);
}

// Retail (RVA 0x1560c0, mfc140u; the WM_LBUTTONDBLCLK entry of the message
// map), fully transcribed:
//     int iHit = HitTest(point);                                  // vslot 0x730
//     if (iHit >= 0) {
//         CMFCToolBarButton* p = GetButton(iHit); if (!p) return;  // 0x14fe00
//         BOOL bSysMenu = p->IsKindOf(RUNTIME_CLASS(CMFCToolBarSystemMenuButton)); // 0x3b17a8
//         p->OnDblClk(this);                                       // vslot 0xa8
//         if (!bSysMenu) OnLButtonDown(nFlags, point);             // 0x150410
//         return;
//     }
//     if (IsDocked()) { CPane::OnLButtonDblClk(nFlags, point); return; }  // vslot 0x2e0, 0xa1a50
//     CPaneFrameWnd* pMini = GetParentMiniFrame(FALSE);            // vslot 0x460
//     if (pMini) pMini->OnDockToRecentPos();                       // vslot 0x340
// (Vtable slots named from the retail vtables: CMFCToolBar 0x1803157c8 --
// 0x2e0 CBasePane::IsDocked, 0x460 CBasePane::GetParentMiniFrame; CPaneFrameWnd
// 0x1802f7b88 -- 0x340 OnDockToRecentPos.)
// Symbol: ?OnLButtonDblClk@CMFCToolBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCToolBar__IEAAXIVCPoint___Z(
    CMFCToolBar* pThis, unsigned int nFlags, CPoint point) {
    if (!pThis) return;

    const int iHit = ToolbarHitTest(*pThis, point);
    if (iHit >= 0) {
        CMFCToolBarButton* pButton = pThis->GetButton(iHit);
        if (!pButton) return;
        const int bSysMenuButton = impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            pButton, impl__GetThisClass_CMFCToolBarSystemMenuButton__SAPEAUCRuntimeClass__XZ());
        pButton->OnDblClk(pThis);
        if (!bSysMenuButton) {
            impl__OnLButtonDown_CMFCToolBar__IEAAXIVCPoint___Z(pThis, nFlags, point);
        }
        return;
    }

    if (openmfc::detail::Virtual<92>(impl__IsDocked_CBasePane__UEBAHXZ)(pThis)) {
        impl__OnLButtonDblClk_CPane__IEAAXIVCPoint___Z(pThis, nFlags, point);
        return;
    }
    void* pMiniFrame = openmfc::detail::Virtual<140>(impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z)(pThis, FALSE);
    if (pMiniFrame) {
        openmfc::detail::Virtual<104>(impl__OnDockToRecentPos_CPaneFrameWnd__UEAAXXZ)(pMiniFrame);
    }
}

namespace {
constexpr int kToolbarStretchGrip = 6;
constexpr int kToolbarStretchMinimum = 5;

bool IsToolbarStretchGrip(const CMFCToolBar& toolbar, CMFCToolBarButton& button,
                          int index, CPoint point) {
    const CRect bounds = DropButtonRect(toolbar, button, index);
    return button.CanBeStretched() && std::abs(point.x - bounds.right) <= kToolbarStretchGrip;
}

bool SetToolbarStretchCursor(CMFCToolBar& toolbar) {
    if (!toolbar.m_bStretchButton) {
        const int index = toolbar.m_iSelected;
        if (!impl__m_bCustomizeMode_CMFCToolBar__1HA || toolbar.m_bLocked ||
            toolbar.m_bDisableCustomize || index < 0) return false;

        POINT cursor{};
        if (!::GetCursorPos(&cursor) || !::ScreenToClient(toolbar.GetSafeHwnd(), &cursor)) return false;
        auto* button = toolbar.GetButton(index);
        if (!button || openmfc::detail::Virtual<230>(impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z)(&toolbar, CPoint(cursor)) != index ||
            !IsToolbarStretchGrip(toolbar, *button, index, CPoint(cursor))) return false;
    }

    EnsureGlobalDataInitialized();
    auto cursor = static_cast<HCURSOR>(GlobalDataPtr(kGlobalDataCursorStretch));
    if (!cursor) cursor = ::LoadCursorW(nullptr, IDC_SIZEWE);
    if (!cursor) return false;
    ::SetCursor(cursor);
    return true;
}

void EndToolbarStretch(CMFCToolBar& toolbar, bool restoreCapture) {
    const HWND window = toolbar.GetSafeHwnd();
    const auto state = g_toolBarStates.find(&toolbar);
    HWND previousCapture = nullptr;
    HWND previousFocus = nullptr;
    if (state != g_toolBarStates.end()) {
        previousCapture = std::exchange(state->second.stretchPreviousCapture, nullptr);
        previousFocus = std::exchange(state->second.stretchPreviousFocus, nullptr);
    }

    toolbar.m_bStretchButton = FALSE;
    toolbar.m_pDragButton = nullptr;
    toolbar.m_rectTrack.SetRectEmpty();
    toolbar.m_pWndLastCapture = nullptr;
    if (window && ::GetCapture() == window) {
        ::ReleaseCapture();
        if (restoreCapture && previousCapture != window && ::IsWindow(previousCapture) && !::GetCapture())
            ::SetCapture(previousCapture);
    }
    if (::GetFocus() == window && ::IsWindow(previousFocus) && previousFocus != window)
        ::SetFocus(previousFocus);
    if (::IsWindow(window))
        ::RedrawWindow(window, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
}

void StartToolbarStretch(CMFCToolBar& toolbar, CMFCToolBarButton& button, int index) {
    const HWND window = toolbar.GetSafeHwnd();
    auto& state = g_toolBarStates[&toolbar];
    state.stretchPreviousCapture = ::GetCapture();
    state.stretchPreviousFocus = ::GetFocus();
    toolbar.m_pDragButton = &button;
    toolbar.m_bStretchButton = TRUE;
    toolbar.m_rectTrack = DropButtonRect(toolbar, button, index);
    if (button.GetHwnd()) toolbar.m_rectTrack.InflateRect(2, 2);
    ::SetCapture(window);
    if (CWnd::FromHandlePermanent(window) != &toolbar || !toolbar.m_bStretchButton) return;
    if (::GetCapture() != window) {
        EndToolbarStretch(toolbar, false);
        return;
    }
    ::SetFocus(window);
    if (CWnd::FromHandlePermanent(window) == &toolbar && toolbar.m_bStretchButton)
        SetToolbarStretchCursor(toolbar);
}

bool TryStartToolbarButtonDrag(CMFCToolBar& toolbar, CPoint point) {
    const bool alternate = !impl__m_bCustomizeMode_CMFCToolBar__1HA &&
        impl__m_bAltCustomization_CMFCToolBar__1HA && (::GetKeyState(VK_MENU) < 0);
    if ((!impl__m_bCustomizeMode_CMFCToolBar__1HA && !alternate) ||
        toolbar.m_bLocked || toolbar.m_bDisableCustomize) return false;

    const HWND window = toolbar.GetSafeHwnd();
    if (!window) return false;
    const int index = openmfc::detail::Virtual<230>(impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z)(&toolbar, point);
    auto* button = toolbar.GetButton(index);
    if (!button) {
        toolbar.m_iSelected = -1;
        return false;
    }
    if (toolbar.m_pDragButton || !button->IsEditable()) return true;
    toolbar.m_iSelected = index;
    impl__m_pSelToolbar_CMFCToolBar__1PEAV1_EA = &toolbar;

    if (!alternate && !impl__m_bAltCustomizeMode_CMFCToolBar__1HA &&
        IsToolbarStretchGrip(toolbar, *button, index, point)) {
        StartToolbarStretch(toolbar, *button, index);
        return true;
    }

    if (!button->CanBeStored() || !button->OnBeforeDrag()) return true;
    auto& source = impl__m_DropSource_CMFCToolBar__1VCMFCToolBarDropSource__A;
    source.m_bDeleteOnDrop = TRUE;
    source.m_bDragStarted = FALSE;
    source.m_bReleased = FALSE;
    source.m_bEscapePressed = FALSE;
    toolbar.m_pDragButton = button;
    toolbar.m_ptStartDrag = point;

    const auto bounds = DropButtonRect(toolbar, *button, index);
    RECT start = *static_cast<const RECT*>(bounds);
    ::MapWindowPoints(window, nullptr, reinterpret_cast<POINT*>(&start), 2);
    if (alternate) {
        impl__m_bCustomizeMode_CMFCToolBar__1HA = TRUE;
        impl__m_bAltCustomizeMode_CMFCToolBar__1HA = TRUE;
    }

    DROPEFFECT effect = DROPEFFECT_NONE;
    try {
        COleDataSource data;
        if (button->PrepareDrag(data))
            effect = data.DoDragDrop(DROPEFFECT_COPY | DROPEFFECT_MOVE, &start, &source);
    } catch (CException* error) {
        error->Delete();
    }
    if (alternate) {
        impl__m_bCustomizeMode_CMFCToolBar__1HA = FALSE;
        impl__m_bAltCustomizeMode_CMFCToolBar__1HA = FALSE;
        impl__m_pSelToolbar_CMFCToolBar__1PEAV1_EA = nullptr;
    }
    // The OLE message loop can destroy the toolbar or consume an in-place move.
    if (CWnd::FromHandlePermanent(window) != &toolbar) {
        if (impl__m_pSelToolbar_CMFCToolBar__1PEAV1_EA == &toolbar)
            impl__m_pSelToolbar_CMFCToolBar__1PEAV1_EA = nullptr;
        return true;
    }

    if (toolbar.m_pDragButton == button) {
        toolbar.m_pDragButton = nullptr;
        POINT cursor{};
        const bool removedFromToolbar = effect == DROPEFFECT_NONE && source.m_bDeleteOnDrop &&
            source.DragReachedDrop() && !source.m_bEscapePressed &&
            ::GetCursorPos(&cursor) && !::PtInRect(&start, cursor);
        if (effect == DROPEFFECT_MOVE || removedFromToolbar) {
            const int sourceIndex = impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(&toolbar, button);
            if (sourceIndex >= 0) openmfc::detail::Virtual<213>(impl__RemoveButton_CMFCToolBar__UEAAHH_Z)(&toolbar, sourceIndex);
        }
    }
    toolbar.m_ptStartDrag = CPoint(-1, -1);
    ::RedrawWindow(window, nullptr, nullptr, 0x505);
    return true;
}
}

// Symbol: ?OnLButtonDown@CMFCToolBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCToolBar__IEAAXIVCPoint___Z(
    CMFCToolBar* toolbar, unsigned int flags, CPoint point) {
    if (!toolbar) return;
    if (DrawsItself(toolbar)) PressBarButton(*toolbar, flags, point);
    else TryStartToolbarButtonDrag(*toolbar, point);
}

namespace {
constexpr UINT kPressedStyle = UINT(TBSTATE_PRESSED) << 16;
constexpr UINT kCheckedStyle = UINT(TBSTATE_CHECKED) << 16;

bool IsLiveBar(HWND window, const CMFCToolBar* bar) {
    return ::IsWindow(window) && CWnd::FromHandlePermanent(window) == bar;
}

bool ClickOpens(CMFCToolBar& bar, CMFCToolBarButton& button, CPoint point) {
    const POINT position = point;
    if (auto* menu = AsMenuButton(&button); menu && menu->ClickMenu(&bar, &position)) return true;
    if (auto* combo = AsComboButton(&button); combo && !openmfc::detail::HitToolBarComboArrow(*combo, point)) return false;
    return button.OnClick(&bar, FALSE) != FALSE;
}

void PressBarButton(CMFCToolBar& bar, UINT flags, CPoint point) {
    const HWND window = bar.m_hWnd;
    if (TryStartToolbarButtonDrag(bar, point)) return;
    const int hit = ToolbarHitTest(bar, point);
    if (hit < 0) {
        impl__OnLButtonDown_CPane__IEAAXIVCPoint___Z(&bar, flags, point);
        return;
    }
    impl__UpdateButton_CMFCToolBar__QEAAXH_Z(&bar, hit);
    auto* button = bar.GetButton(hit);
    if (!button || ((button->m_nStyle & kToolbarPaintDisabled) && !bar.AllowSelectDisabled())) return;
    bar.m_iButtonCapture = hit;
    bar.m_iHighlighted = hit;
    SetToolbarButtonStyle(bar, hit, button->m_nStyle | kPressedStyle);
    ::UpdateWindow(window);
    ShowToolbarPrompt(bar, button->m_nID);
    const HWND capture = ::GetCapture();
    bar.m_pWndLastCapture = capture && capture != window ? CWnd::FromHandle(capture) : nullptr;
    ::SetCapture(window);
    if (!ClickOpens(bar, *button, point) || !IsLiveBar(window, &bar)) return;

    // The button did its work already, for example with a menu.
    const int index = impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(&bar, button);
    bar.m_iButtonCapture = -1;
    if (::GetCapture() == window) ::ReleaseCapture();
    bar.m_pWndLastCapture = nullptr;
    if (index < 0) return;
    SetToolbarButtonStyle(bar, index, button->m_nStyle & ~kPressedStyle);
    bar.m_iHighlighted = -1;
    if (!button->IsDroppedDown()) ChangeHotButton(bar, -1);
    ::UpdateWindow(window);
}

void ReleaseBarButton(CMFCToolBar& bar, UINT flags, CPoint point) {
    const HWND window = bar.m_hWnd;
    const int captured = bar.m_iButtonCapture;
    if (captured < 0) {
        impl__OnLButtonUp_CPane__IEAAXIVCPoint___Z(&bar, flags, point);
        return;
    }
    const int hit = ToolbarHitTest(bar, point);
    if (::GetCapture() == window) ::ReleaseCapture();
    bar.m_pWndLastCapture = nullptr;
    auto* button = bar.GetButton(captured);
    bool toggled = false;
    if (button && hit == captured) {
        impl__UpdateButton_CMFCToolBar__QEAAXH_Z(&bar, captured);
        ShowIdleMessage(bar);
        bar.m_iHighlighted = -1;
        if (!(button->m_nStyle & kToolbarPaintDisabled) && !bar.OnSendCommand(button)) {
            impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(&bar, captured);
            ::UpdateWindow(window);
            const UINT command = button->m_nID;
            toggled = (button->m_nStyle & TBSTYLE_CHECK) != 0;
            if (!button->OnClickUp() && command && command != UINT(-1))
                ::SendMessageW(ToolbarOwner(bar), WM_COMMAND, command, 0);
        }
    } else {
        ShowIdleMessage(bar);
        bar.m_iHighlighted = -1;
    }
    if (!IsLiveBar(window, &bar)) return;
    bar.m_iButtonCapture = -1;
    // The command can replace the buttons.
    const int index = impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(&bar, button);
    if (index >= 0) {
        impl__UpdateButton_CMFCToolBar__QEAAXH_Z(&bar, index);
        UINT style = button->m_nStyle & ~kPressedStyle;
        if (toggled) style ^= kCheckedStyle;
        SetToolbarButtonStyle(bar, index, style);
        impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(&bar, index);
    }
    ::UpdateWindow(window);
    bar.m_ptLastMouse = CPoint(-1, -1);
    impl__OnMouseMove_CMFCToolBar__IEAAXIVCPoint___Z(&bar, flags, point);
}

void MS_ABI BarButtonDown(CMFCToolBar* bar, UINT flags, CPoint point) {
    if (DrawsItself(bar)) PressBarButton(*bar, flags, point);
    else impl__Default_CWnd__IEAA_JXZ(bar);
}

void MS_ABI BarButtonUp(CMFCToolBar* bar, UINT flags, CPoint point) {
    if (!DrawsItself(bar)) impl__Default_CWnd__IEAA_JXZ(bar);
    else if (bar->m_bStretchButton) impl__OnLButtonUp_CMFCToolBar__IEAAXIVCPoint___Z(bar, flags, point);
    else ReleaseBarButton(*bar, flags, point);
}

void MS_ABI BarDoubleClick(CMFCToolBar* bar, UINT flags, CPoint point) {
    OwnOrDefault(bar, &impl__OnLButtonDblClk_CMFCToolBar__IEAAXIVCPoint___Z, flags, point);
}

// The pane follows the mouse while its gripper is dragged.
void MS_ABI BarMouseMove(CMFCToolBar* bar, UINT flags, CPoint point) {
    if (DrawsItself(bar) && bar->m_bCaptured) impl__OnMouseMove_CPane__IEAAXIVCPoint___Z(bar, flags, point);
    else OwnOrDefault(bar, &impl__OnMouseMove_CMFCToolBar__IEAAXIVCPoint___Z, flags, point);
}

void MS_ABI BarMouseLeave(CMFCToolBar* bar) { OwnOrDefault(bar, &impl__OnMouseLeave_CMFCToolBar__IEAAXXZ); }
void MS_ABI BarCancelMode(CMFCToolBar* bar) { OwnOrDefault(bar, &impl__OnCancelMode_CMFCToolBar__IEAAXXZ); }
void MS_ABI BarSize(CMFCToolBar* bar, UINT type, int cx, int cy) {
    OwnOrDefault(bar, &impl__OnSize_CMFCToolBar__IEAAXIHH_Z, type, cx, cy);
}
}

// Retail (RVA 0x151260, mfc140u; the WM_LBUTTONUP entry of the message map)
// On release, commit only a width of at least five pixels and a change
// outside the six-pixel grip. The common control still routes ordinary clicks.
// Symbol: ?OnLButtonUp@CMFCToolBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCToolBar__IEAAXIVCPoint___Z(
    CMFCToolBar* toolbar, unsigned int flags, CPoint point) {
    if (!toolbar) return;
    if (!toolbar->m_bStretchButton) {
        if (DrawsItself(toolbar)) ReleaseBarButton(*toolbar, flags, point);
        return;
    }

    auto* button = toolbar->m_pDragButton;
    const HWND window = toolbar->GetSafeHwnd();
    const int index = impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(toolbar, button);
    const CRect bounds = index >= 0 ? DropButtonRect(*toolbar, *button, index) : CRect(0, 0, 0, 0);
    EndToolbarStretch(*toolbar);
    const int width = point.x - bounds.left;
    if (index < 0 || width < kToolbarStretchMinimum || std::abs(point.x - bounds.right) <= kToolbarStretchGrip ||
        CWnd::FromHandlePermanent(window) != toolbar) return;

    const int buttonIndex = impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(toolbar, button);
    if (buttonIndex < 0) return;
    button->OnSize(width);
    SetNativeToolbarButtonWidth(window, buttonIndex, width);
    toolbar->AdjustLayout();
    for (int i = 0; i < toolbar->GetCount(); ++i) {
        RECT item{};
        if (!::SendMessageW(window, TB_GETITEMRECT, i, reinterpret_cast<LPARAM>(&item)) || ::IsRectEmpty(&item))
            continue;
        auto* sibling = toolbar->GetButton(i);
        if (::EqualRect(sibling->m_rect, &item)) continue;
        sibling->m_rect = CRect(item);
        sibling->OnMove();
    }
}

// Retail (RVA 0x1567a0, mfc140u; the WM_MOUSELEAVE entry of the message
// map), fully transcribed:
//     if (m_hookMouseHelp != NULL) return;                        // 0x3be360
//     if (m_bMenuMode && !m_bCustomizeMode && GetDroppedDownMenu(NULL)) return;  // 0x157f30
//     m_bTracked = FALSE;  m_ptLastMouse = CPoint(-1, -1);        // 0x10e8, 0x12d8
//     CWnd* pFocus = CWnd::FromHandle(::GetFocus());
//     BOOL bIsFocus = (pFocus == this);
//     CWnd* pParent = CWnd::FromHandle(::GetParent(m_hWnd));
//     if (pParent && pParent->IsKindOf(RUNTIME_CLASS(CMFCTabCtrl))) {  // 0x312be0
//         bIsFocus = (pParent == pFocus);
//         if (!bIsFocus) bIsFocus = (CWnd::FromHandle(::GetParent(pParent->m_hWnd)) == pFocus);
//     }
//     if (m_iHighlighted < 0) {                                    // 0x1138
//         if (<tracked toolbar, 0x3c3728> == this) ShowCommandMessageString(-1);  // vslot 0x840
//         return;                    // NB: falls to the end either way
//     }
//     if (bIsFocus) return;
//     if (vslot 0x7f8 (this)) return;   // slot 255 of 0x1803157c8 -> 0x71e0, `xor eax,eax`
//     int iPrev = m_iHighlighted; m_iHighlighted = -1; OnChangeHot(-1);   // vslot 0x770
//     CMFCToolBarButton* p = InvalidateButton(iPrev);              // 0x14fe50
//     ::UpdateWindow(m_hWnd);
//     if (p && p->vslot 0xf0 (p)) return;    // button slot 30, IsDroppedDown
//     if (<tracked toolbar> != this) return;
//     HWND hOwner = m_hWndOwner /*+0xa0*/ ? m_hWndOwner : ::GetParent(m_hWnd);   // GetOwner()
//     ::SendMessage(CWnd::FromHandle(hOwner)->m_hWnd, WM_SETMESSAGESTRING /*0x362*/,
//                   AFX_IDS_IDLEMESSAGE /*0xe001*/, 0);                       // 0x1802c7120
// Symbol: ?OnMouseLeave@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnMouseLeave_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis) {
    if (!pThis) return;
    if (impl__m_hookMouseHelp_CMFCToolBar__1PEAUHHOOK____EA != nullptr) return;
    if (pThis->m_bMenuMode && impl__m_bCustomizeMode_CMFCToolBar__1HA == 0 &&
        impl__GetDroppedDownMenu_CMFCToolBar__QEBAPEAVCMFCToolBarMenuButton__PEAH_Z(pThis, nullptr) != nullptr) {
        return;
    }

    pThis->m_bTracked = FALSE;
    pThis->m_ptLastMouse = CPoint(-1, -1);

    CWnd* pFocus = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetFocus());
    bool bIsFocus = (pFocus == pThis);
    CWnd* pParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_hWnd));
    if (pParent && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                       pParent, impl__GetThisClass_CMFCTabCtrl__SAPEAUCRuntimeClass__XZ())) {
        bIsFocus = (pParent == pFocus);
        if (!bIsFocus) {
            CWnd* pGrand = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pParent->m_hWnd));
            bIsFocus = (pGrand == pFocus);
        }
    }

    if (pThis->m_iHighlighted < 0) {
        if (g_pTrackedToolBar == pThis) {
            ShowToolbarPrompt(*pThis, UINT_MAX);
        }
        return;
    }
    if (bIsFocus) return;
    if (Callback(pThis, 0x7f8, &KeepsSelection)(pThis)) return;

    const int iPrevHighlighted = pThis->m_iHighlighted;
    pThis->m_iHighlighted = -1;
    ChangeHotButton(*pThis, -1);
    CMFCToolBarButton* pButton =
        impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pThis, iPrevHighlighted);
    ::UpdateWindow(pThis->m_hWnd);
    // An open menu shows its own command prompts.
    if (pButton && pButton->IsDroppedDown()) return;
    if (g_pTrackedToolBar == pThis) ShowIdleMessage(*pThis);
}

// Resizes a button that is being stretched. Otherwise the button below the pointer
// becomes the highlighted and hot one and its prompt is shown. An empty part
// clears the highlight unless the toolbar has the focus. While a button is
// captured it is shown pressed only with the pointer above it.
// Symbol: ?OnMouseMove@CMFCToolBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCToolBar__IEAAXIVCPoint___Z(
    CMFCToolBar* toolbar, unsigned int, CPoint point) {
    if (!toolbar) return;
    if (toolbar->m_bStretchButton) {
        auto* button = toolbar->m_pDragButton;
        const int index = impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(toolbar, button);
        if (index < 0) {
            EndToolbarStretch(*toolbar);
            return;
        }
        const CRect bounds = DropButtonRect(*toolbar, *button, index);
        if (point.x - bounds.left >= kToolbarStretchMinimum && point.x != toolbar->m_rectTrack.right) {
            toolbar->m_rectTrack.right = point.x;
            ::RedrawWindow(toolbar->GetSafeHwnd(), nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
        }
        SetToolbarStretchCursor(*toolbar);
        return;
    }
    if (impl__m_bCustomizeMode_CMFCToolBar__1HA && !toolbar->m_bLocked) return;
    if (point.x == toolbar->m_ptLastMouse.x && point.y == toolbar->m_ptLastMouse.y) return;
    toolbar->m_ptLastMouse = point;

    const HWND window = toolbar->GetSafeHwnd();
    const int hit = ToolbarHitTest(*toolbar, point);
    if (!toolbar->m_bTracked && !impl__m_hookMouseHelp_CMFCToolBar__1PEAUHHOOK____EA && window) {
        TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, window, 0};
        ::TrackMouseEvent(&track);
    }
    toolbar->m_bTracked = TRUE;
    g_pTrackedToolBar = toolbar;

    auto* button = toolbar->GetButton(hit);
    // The button chosen from the keyboard stays while the toolbar has the focus.
    if (!button && ::GetFocus() == window) return;
    const int previous = toolbar->m_iHighlighted;
    if (hit != previous) {
        auto* open = impl__GetDroppedDownMenu_CMFCToolBar__QEBAPEAVCMFCToolBarMenuButton__PEAH_Z(toolbar, nullptr);
        if (open && open->IsExclusive()) return;
    }

    const int captured = toolbar->m_iButtonCapture;
    if (hit != previous && (captured < 0 || captured == hit)) {
        if (button) ShowToolbarPrompt(*toolbar, button->m_nID);
        else ShowIdleMessage(*toolbar);
    }
    if (auto* pressed = toolbar->GetButton(captured)) {
        constexpr UINT pressedStyle = UINT(TBSTATE_PRESSED) << 16;
        const UINT style = captured == hit ? pressed->m_nStyle | pressedStyle : pressed->m_nStyle & ~pressedStyle;
        if (style != pressed->m_nStyle) SetToolbarButtonStyle(*toolbar, captured, style);
    }

    const bool selectable = button && (!(button->m_nStyle & kToolbarPaintDisabled) || Callback(toolbar, 0x7e8, &AllowsSelectDisabled)(toolbar));
    toolbar->m_iHighlighted = selectable ? hit : -1;
    if (toolbar->m_iHighlighted == previous) return;
    impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(toolbar, previous);
    impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(toolbar, toolbar->m_iHighlighted);
    if (toolbar->m_iHot != toolbar->m_iHighlighted) ChangeHotButton(*toolbar, toolbar->m_iHighlighted);
    if (window) ::UpdateWindow(window);
}

// Retail (RVA 0x156fd0, mfc140u; the WM_NCCALCSIZE entry of the message map)
// is a tail jump: `m_Impl.CalcNcSize(lpncsp)` with rcx = this+0x1120 (m_Impl)
// and rdx = lpncsp, to ?CalcNcSize@CMFCControlBarImpl@@IEAAXPEAUtagNCCALCSIZE_PARAMS@@@Z
// (0x31910).  bCalcValidRects is not consulted.
// Symbol: ?OnNcCalcSize@CMFCToolBar@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CMFCToolBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    CMFCToolBar* pThis, int bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp) {
    (void)bCalcValidRects;
    if (!pThis) return;
    impl__CalcNcSize_CMFCControlBarImpl__IEAAXPEAUtagNCCALCSIZE_PARAMS___Z(&pThis->m_Impl, lpncsp);
}

// Retail: the WM_NCHITTEST entry of the message map (0x315270, mfc140u)
// points at 0x3a60, `mov eax,1; ret` -- HTCLIENT, shared by COMDAT folding
// with OnEraseBkgnd above.
// Symbol: ?OnNcHitTest@CMFCToolBar@@IEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_CMFCToolBar__IEAA_JVCPoint___Z(CMFCToolBar* pThis, CPoint point) {
    (void)pThis; (void)point;
    return HTCLIENT;
}

// Retail (RVA 0x156fe0, mfc140u; the WM_NCPAINT entry of the message map) is
// a tail jump: `m_Impl.DrawNcArea()` with rcx = this+0x1120, to
// ?DrawNcArea@CMFCControlBarImpl@@IEAAXXZ (0x31620).
// Symbol: ?OnNcPaint@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis) {
    if (!pThis) return;
    impl__DrawNcArea_CMFCControlBarImpl__IEAAXXZ(&pThis->m_Impl);
}

BOOL CMFCToolBar::OnNeedTipText(UINT, NMHDR* header, LRESULT* result) {
    if (!header || !m_pToolTip || !m_pToolTip->m_hWnd || header->hwndFrom != m_pToolTip->m_hWnd)
        return FALSE;
    POINT point{};
    ::GetCursorPos(&point);
    ::ScreenToClient(m_hWnd, &point);
    TOOLINFOW info{};
    info.cbSize = offsetof(TOOLINFOW, lpReserved);
    if (OnToolHitTest(CPoint(point.x, point.y), &info) < 0 || info.lpszText == LPSTR_TEXTCALLBACKW ||
        IS_INTRESOURCE(info.lpszText))
        return FALSE;
    static thread_local CString label;
    label = info.lpszText;
    std::free(info.lpszText);
    reinterpret_cast<NMTTDISPINFOW*>(header)->lpszText = const_cast<LPWSTR>(label.GetString());
    EnsureGlobalDataInitialized();
    if (void* font = GlobalDataPtr(kGlobalDataFontTooltip))
        ::SendMessageW(m_pToolTip->m_hWnd, WM_SETFONT, reinterpret_cast<WPARAM>(font), 0);
    if (result) *result = 0;
    return TRUE;
}

// Symbol: ?OnNeedTipText@CMFCToolBar@@IEAAHIPEAUtagNMHDR@@PEA_J@Z
extern "C" int MS_ABI impl__OnNeedTipText_CMFCToolBar__IEAAHIPEAUtagNMHDR__PEA_J_Z(
    CMFCToolBar* pThis, unsigned int id, NMHDR* pNMH, __int64* pResult) {
    return pThis && pThis->OnNeedTipText(id, pNMH, pResult);
}

// Retail (RVA 0x15ad80, mfc140u; the first ON_REGISTERED_MESSAGE entry of the
// message map, whose UINT lives at 0x3c1180 -- the other, 0x3c1184 ->
// 0x15b930, is OnUpdateToolTips), fully transcribed:
//     CString strName; GetWindowText(strName);                    // 0x28be00
//     strName.TrimLeft(); strName.TrimRight();                    // 0x127f0 / 0x12750
//     if (strName.IsEmpty() &&
//         !strName.LoadString(AfxFindStringResourceHandle(0x3ee8), 0x3ee8))  // 0x2aee00, 0xdb70
//         AfxThrowInvalidArgException();
//     CString strPrompt; strPrompt.Format(0x3eef, (LPCTSTR)strName);   // 0x66db0 = CStringT::Format(UINT, ...)
//     if (AfxMessageBox(strPrompt, MB_OKCANCEL | MB_ICONWARNING /*0x31*/, 0) == IDOK)  // 0x1cec10
//         RestoreOriginalState();                                  // vslot 0x720
//     return 0;
// (0x127f0 / 0x12750 are the two iswspace-driven CStringT trims; 0x3ee8 /
// 0x3eef are string ids in the AFXBARRES range.)
// Deviations: both string loads go through the AfxLoadString export into a
// 256-char buffer (OpenMFC's CString has no Format(UINT, ...)), and English
// text stands in when the resources carry no such string.
// Symbol: ?OnPromptReset@CMFCToolBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnPromptReset_CMFCToolBar__IEAA_J_K_J_Z(
    CMFCToolBar* pThis, unsigned __int64 wParam, __int64 lParam) {
    (void)wParam; (void)lParam;
    if (!pThis) return 0;

    CString strName;
    impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        pThis, &strName);
    strName.TrimLeft();
    strName.TrimRight();
    if (strName.IsEmpty()) {
        wchar_t szUntitled[256] = { 0 };
        if (!impl__AfxLoadString__YAHIPEA_WI_Z(0x3ee8, szUntitled, 256)) ::wcscpy_s(szUntitled, L"Toolbar");
        strName = szUntitled;
    }

    wchar_t szFormat[256] = { 0 };
    if (!impl__AfxLoadString__YAHIPEA_WI_Z(0x3eef, szFormat, 256))
        ::wcscpy_s(szFormat, L"Reset the toolbar '%s'? Your changes to it will be lost.");
    CString strPrompt;
    strPrompt.Format(szFormat, strName.GetString());
    if (impl__AfxMessageBox__YAHPEB_WII_Z(strPrompt.GetString(), MB_OKCANCEL | MB_ICONWARNING, 0) == IDOK) {
        Callback(pThis, 0x720, &impl__RestoreOriginalState_CMFCToolBar__UEAAHXZ)(pThis);
    }
    return 0;
}

// Retail (RVA 0x15b660, mfc140u; the WM_RBUTTONDOWN entry of the message
// map), fully transcribed:
//     CWnd::Default();                                            // 0x28ac80
//     if (CMFCToolBar::m_bCustomizeMode) return;                  // 0x3be35c
//     CWnd* pParent = CWnd::FromHandle(::GetParent(m_hWnd));      // 0x28ad70
//     if (pParent && pParent->IsKindOf(RUNTIME_CLASS(CPane))) {   // 0x2f5918
//         pParent = CWnd::FromHandle(::GetParent(m_hWnd));        // re-fetched
//         pParent->SetFocus();                                    // 0x2a9b60
//     }
// 0x2a9b60 is not in the RVA map but its body is CWnd::SetFocus exactly:
//     if (m_pCtrlSite /*+0xd0*/) return m_pCtrlSite->vslot 0x170 ();
//     CWnd* p = GetParent(); if (p && p->m_pCtrlCont /*+0xc8*/) p->m_pCtrlCont-><+0xd8> = NULL;
//     return CWnd::FromHandle(::SetFocus(m_hWnd));               // 0x1802c6da8 = USER32!SetFocus
// (OnLButtonDown calls the same routine on a CPane parent.)  It is called
// here through the exported ?SetFocus@CWnd@@QEAAPEAV1@XZ thunk
// (core/window/Thunks.cpp, which runs OpenMFC's C++ CWnd::SetFocus).  nFlags
// and point are not read by retail.
// Symbol: ?OnRButtonDown@CMFCToolBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnRButtonDown_CMFCToolBar__IEAAXIVCPoint___Z(
    CMFCToolBar* pThis, unsigned int nFlags, CPoint point) {
    (void)nFlags; (void)point;
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    if (impl__m_bCustomizeMode_CMFCToolBar__1HA != 0) return;
    CWnd* pParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_hWnd));
    if (pParent && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                       pParent, impl__GetThisClass_CPane__SAPEAUCRuntimeClass__XZ())) {
        pParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_hWnd));
        if (pParent) impl__SetFocus_CWnd__QEAAPEAV1_XZ(pParent);
    }
}

// Symbol: ?OnSetAccData@CMFCToolBar@@UEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CMFCToolBar__UEAAHJ_Z(CMFCToolBar* pThis, long lVal) {
    if (!pThis) return FALSE;
    pThis->m_AccData = CAccessibilityData();
    auto* button = impl__AccGetButtonByChildId_CMFCToolBar__IEAAPEAVCMFCToolBarButton__J_Z(pThis, lVal);
    if (!button) return FALSE;
    button->SetACCData(pThis, pThis->m_AccData);
    return TRUE;
}

// Retail (RVA 0x1547b0, mfc140u; the WM_SETCURSOR entry of the message map),
// fully transcribed:
//     CPoint pt(0, 0); ::GetCursorPos(&pt);                       // 0x1802c7320
//     if (m_bStretchButton) {                                     // 0x10e4
//         gate afxGlobalData; ::SetCursor(afxGlobalData.<+0x158>); return TRUE;
//     }
//     if (m_bCustomizeMode && m_iSelected != -1 && !m_bLocked) {  // 0x3be35c, 0x113c, 0x10b8
//         ::ScreenToClient(m_hWnd, &pt);
//         if (HitTest(pt) == m_iSelected) {                        // vslot 0x730
//             p = GetButton(m_iSelected);                          // 0x14fe00
//             if (p->CanBeStretched() &&                           // vslot 0x88
//                 labs(pt.x - p->m_rect.right /*+0x70*/) <= 6) {   // 0x1802c7860
//                 gate afxGlobalData; ::SetCursor(<+0x158>); return TRUE;
//             }
//         }
//     }
//     CPoint pt2 = pt; ::ScreenToClient(m_hWnd, &pt2);
//     CRect rectGripper(0,0,0,0);
//     m_Impl.GetGripperRect(rectGripper, TRUE);                    // 0x31a40, this+0x1120
//     if (::PtInRect(&rectGripper, pt2) && CMFCPopupMenu::m_pActivePopupMenu == NULL) {  // 0x3be288
//         gate afxGlobalData; ::SetCursor(afxGlobalData.<+0x170>); return TRUE;
//     }
//     return (BOOL)CWnd::Default();                                // 0x28ac80
// Keep a separate client point for the gripper test. Use the system horizontal
// resize cursor when the MFC cursor resource is unavailable.
// Symbol: ?OnSetCursor@CMFCToolBar@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_CMFCToolBar__IEAAHPEAVCWnd__II_Z(
    CMFCToolBar* pThis, CWnd* pWnd, unsigned int nHitTest, unsigned int message) {
    (void)pWnd; (void)nHitTest; (void)message;
    if (!pThis) return FALSE;

    POINT pt = { 0, 0 };
    ::GetCursorPos(&pt);

    if (SetToolbarStretchCursor(*pThis)) return TRUE;

    POINT pt2 = pt;
    ::ScreenToClient(pThis->m_hWnd, &pt2);
    RECT rectGripper = { 0, 0, 0, 0 };
    impl__GetGripperRect_CMFCControlBarImpl__QEAAXAEAVCRect__H_Z(&pThis->m_Impl, &rectGripper, TRUE);
    if (::PtInRect(&rectGripper, pt2) && impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA == nullptr) {
        EnsureGlobalDataInitialized();
        if (void* hCur = GlobalDataPtr(kGlobalDataCursorSizeAll)) {
            ::SetCursor(static_cast<HCURSOR>(hCur));
            return TRUE;
        }
    }
    return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
}

// Symbol: ?OnSetDefaultButtonText@CMFCToolBar@@UEAAHPEAVCMFCToolBarButton@@@Z
extern "C" int MS_ABI impl__OnSetDefaultButtonText_CMFCToolBar__UEAAHPEAVCMFCToolBarButton___Z(
    CMFCToolBar* pThis, CMFCToolBarButton* pButton) {
    if (!pButton || !pButton->m_nID || pButton->m_nID == UINT(-1)) return FALSE;
    CString text;
    if (!LoadToolbarLabel(pButton->m_nID, text)) return FALSE;
    pButton->m_strText = text;
    return TRUE;
}

// Retail (RVA 0x159280, mfc140u), fully transcribed -- eight calls to
// ?Clear@CMFCToolBarImages@@QEAAXXZ (0x16f690) on the class-static wells, in
// this order, then the image-size static reset:
//     m_Images.Clear();  m_ColdImages.Clear();  m_DisabledImages.Clear();
//     m_MenuImages.Clear();  m_DisabledMenuImages.Clear();
//     m_LargeImages.Clear();  m_LargeColdImages.Clear();  m_LargeDisabledImages.Clear();
//     m_sizeImage = CSize(16, 15);          // two DWORD stores at 0x3b1cb8 / 0x3b1cbc
// The per-toolbar *Locked wells are not touched.
// Symbol: ?ResetAllImages@CMFCToolBar@@SAXXZ
extern "C" void MS_ABI impl__ResetAllImages_CMFCToolBar__SAXXZ()
{
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&impl__m_ColdImages_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&impl__m_DisabledImages_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&impl__m_MenuImages_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&impl__m_DisabledMenuImages_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&impl__m_LargeImages_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&impl__m_LargeColdImages_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&impl__m_LargeDisabledImages_CMFCToolBar__1VCMFCToolBarImages__A);
    impl__m_sizeImage_CMFCToolBar__1VCSize__A.cx = 16;
    impl__m_sizeImage_CMFCToolBar__1VCSize__A.cy = 15;
}

// Every button of an unlocked toolbar returns to its default image. A floating
// toolbar may change its size with them.
// Symbol: ?ResetImages@CMFCToolBar@@UEAAXXZ
extern "C" void MS_ABI impl__ResetImages_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis || pThis->m_bLocked) return;
    for (int i = 0; i < pThis->GetCount(); ++i)
        if (auto* button = pThis->GetButton(i)) button->ResetImageToDefault();
    if (IsFloatingToolbar(*pThis)) RelayoutToolbar(*pThis);
}

// Retail (RVA 0x158720, mfc140u), fully transcribed:
//     if (::IsWindow(m_hwndLastFocus)) ::SetFocus(m_hwndLastFocus);   // +0x1310; IAT 0x2c7138 / 0x2c6da8
//     m_hwndLastFocus = NULL;
//     <the afxGlobalData one-time Initialize gate, repeated before each read>
//     if (afxGlobalData.bUnderlineKeyboardShortcuts        /* +0x27c, 0x3c189c */ &&
//         !afxGlobalData.bSysUnderlineKeyboardShortcuts    /* +0x280, 0x3c18a0 */ &&
//         !m_bCustomizeMode) {                             // 0x3be35c
//         afxGlobalData.bUnderlineKeyboardShortcuts = FALSE;
//         RedrawUnderlines();                              // 0x15b970
//     }
// The two afxGlobalData slots are the ones named near the top of this file
// (kGlobalDataUnderlineShortcuts / kGlobalDataSysUnderlineShortcuts, with the
// OnSettingChange evidence for the names).  AFX_GLOBAL_DATA::Initialize is an
// empty stub in OpenMFC, so both read back 0 today and the tail is never taken.
// Symbol: ?RestoreFocus@CMFCToolBar@@UEAAXXZ
extern "C" void MS_ABI impl__RestoreFocus_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;
    if (::IsWindow(pThis->m_hwndLastFocus)) {
        ::SetFocus(pThis->m_hwndLastFocus);
    }
    pThis->m_hwndLastFocus = nullptr;

    EnsureGlobalDataInitialized();
    if (GlobalDataInt(kGlobalDataUnderlineShortcuts) != 0 &&
        GlobalDataInt(kGlobalDataSysUnderlineShortcuts) == 0 &&
        impl__m_bCustomizeMode_CMFCToolBar__1HA == 0) {
        GlobalDataSetInt(kGlobalDataUnderlineShortcuts, 0);
        impl__RedrawUnderlines_CMFCToolBar__SAXXZ();
    }
}

namespace {
void MS_ABI RecalcPaneLayout(CMFCToolBar* bar) { openmfc::detail::Virtual<134>(impl__RecalcLayout_CPane__UEAAXXZ)(bar); }
void* MS_ABI MovePane(CMFCToolBar* bar, const CWnd* after, int x, int y, int cx, int cy, UINT flags, void* deferred) {
    return openmfc::detail::Virtual<144>(impl__SetWindowPos_CBasePane__UEAAPEAXPEBVCWnd__HHHHIPEAX_Z)(bar, after, x, y, cx, cy, flags, deferred);
}
}

// Reloads the toolbar resource and lets the dock site make room for the original
// size. FALSE for a toolbar that was not created from a resource.
// Symbol: ?RestoreOriginalState@CMFCToolBar@@UEAAHXZ
extern "C" int MS_ABI impl__RestoreOriginalState_CMFCToolBar__UEAAHXZ(CMFCToolBar* pThis)
{
    if (!pThis || pThis->m_uiOriginalResID == 0) return FALSE;

    const int bRet = Callback(pThis, 0x670, &impl__LoadToolBar_CMFCToolBar__UEAAHIIIHIII_Z)(
        pThis, pThis->m_uiOriginalResID, 0, 0, FALSE, 0, 0, 0) ? TRUE : FALSE;
    RelayoutToolbar(*pThis);

    if (IsFloatingToolbar(*pThis)) {
        Callback(pThis, 0x430, &RecalcPaneLayout)(pThis);
    } else if (pThis->m_pParentDockBar != nullptr) {
        CSize size(0, 0);
        Callback(pThis, 0x4d0, &impl__CalcFixedLayout_CMFCToolBar__UEAA_AVCSize__HH_Z)(
            pThis, &size, FALSE, ToolbarIsHorizontal(*pThis));

        RECT rect{};
        ::GetWindowRect(pThis->m_hWnd, &rect);
        if (rect.right - rect.left != size.cx || rect.bottom - rect.top != size.cy) {
            Callback(pThis, 0x480, &MovePane)(pThis, nullptr, 0, 0, size.cx, size.cy,
                                              SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE, nullptr);
            impl__UpdateVirtualRect_CPane__QEAAXXZ(pThis);
        }
        if (pThis->m_pDockBarRow != nullptr)
            Callback(pThis->m_pDockBarRow, 0x60, &impl__ArrangePanes_CDockingPanesRow__UEAAXPEAVCPane___Z)(
                pThis->m_pDockBarRow, pThis);
        if (CFrameWnd* pFrame = impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(pThis))
            Callback(pFrame, 0x300, &impl__RecalcLayout_CFrameWnd__UEAAXH_Z)(pFrame, TRUE);
    }

    ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, 0x505);
    return bRet;
}

// Symbol: ?SaveOriginalState@CMFCToolBar@@MEAAXAEAVCSettingsStore@@@Z
extern "C" void MS_ABI impl__SaveOriginalState_CMFCToolBar__MEAAXAEAVCSettingsStore___Z(
    CMFCToolBar* pThis, CSettingsStore& store) {
    if (pThis && !pThis->m_OrigButtons.IsEmpty())
        store.Write(L"OriginalItems", pThis->m_OrigButtons);
}

// Retail (RVA 0x158050, mfc140u), fully transcribed:
//     CString strPath = AFXGetRegPath(L"MFCToolBars", lpszProfileName);       // 0xd2070
//     CString strKey;  strKey.Format(L"%TsMFCToolBarParameters", strPath);    // 0xda00
//     CSettingsStoreSP sp;  CSettingsStore& reg = sp.Create(FALSE, FALSE);    // 0x12a550
//     BOOL bRet = FALSE;
//     if (reg.CreateKey(strKey))                                              // vslot 0x28
//         bRet = reg.Write(L"Tooltips",               m_bShowTooltips)        // vslot 0x80 = Write(LPCTSTR,int), 0x3b1b64
//             && reg.Write(L"ShortcutKeys",           m_bShowShortcutKeys)    // 0x3b1b60
//             && reg.Write(L"LargeIcons",             m_bLargeIcons)          // 0x3be368
//             && reg.Write(L"MenuAnimation",          CMFCPopupMenu::m_AnimationType)      // 0x3be290
//             && reg.Write(L"RecentlyUsedMenus",      CMFCMenuBar::m_bRecentlyUsedMenus)   // 0x3b1b08
//             && reg.Write(L"MenuShadows",            CMFCMenuBar::m_bMenuShadows)         // 0x3b1b00
//             && reg.Write(L"ShowAllMenusAfterDelay", CMFCMenuBar::m_bShowAllMenusDelay)   // 0x3b1b04
//             && reg.Write(L"CommandsUsage",          m_UsageCount);          // vslot 0x58 = Write(LPCTSTR,CObject&), 0x3b1fd0
//     return bRet;                       // then the owner's deleting-dtor release of the store
// This is the exact mirror of LoadParameters above (same key, same eight
// value names, literals 0x342b08..0x342be8).  Deviations: the CSettingsStoreSP
// owner is the hand-rolled SettingsStoreSP; "%Ts" is written as "%s" because
// OpenMFC's CString::Format has no %Ts (see ToolBarParametersKey); the store
// is OpenMFC's in-memory map, and its CObject& Write records only the pointer
// to m_UsageCount.
// Symbol: ?SaveParameters@CMFCToolBar@@SAHPEB_W@Z
extern "C" int MS_ABI impl__SaveParameters_CMFCToolBar__SAHPEB_W_Z(const wchar_t* lpszProfileName)
{
    const CString strKey = ToolBarParametersKey(lpszProfileName);

    SettingsStoreSP sp;
    void* pStore = sp.Create(FALSE, FALSE);
    if (!pStore) return FALSE;

    int bRet = FALSE;
    if (openmfc::detail::Virtual<5>(impl__CreateKey_CSettingsStore__UEAAHPEB_W_Z)(pStore, strKey.GetString())) {
        bRet =
            openmfc::detail::Virtual<16>(impl__Write_CSettingsStore__UEAAHPEB_WH_Z)(pStore, L"Tooltips", impl__m_bShowTooltips_CMFCToolBar__1HA) &&
            openmfc::detail::Virtual<16>(impl__Write_CSettingsStore__UEAAHPEB_WH_Z)(pStore, L"ShortcutKeys", impl__m_bShowShortcutKeys_CMFCToolBar__1HA) &&
            openmfc::detail::Virtual<16>(impl__Write_CSettingsStore__UEAAHPEB_WH_Z)(pStore, L"LargeIcons", impl__m_bLargeIcons_CMFCToolBar__1HA) &&
            openmfc::detail::Virtual<16>(impl__Write_CSettingsStore__UEAAHPEB_WH_Z)(pStore, L"MenuAnimation",
                                                       static_cast<int>(impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A)) &&
            openmfc::detail::Virtual<16>(impl__Write_CSettingsStore__UEAAHPEB_WH_Z)(pStore, L"RecentlyUsedMenus", impl__m_bRecentlyUsedMenus_CMFCMenuBar__1HA) &&
            openmfc::detail::Virtual<16>(impl__Write_CSettingsStore__UEAAHPEB_WH_Z)(pStore, L"MenuShadows", impl__m_bMenuShadows_CMFCMenuBar__1HA) &&
            openmfc::detail::Virtual<16>(impl__Write_CSettingsStore__UEAAHPEB_WH_Z)(pStore, L"ShowAllMenusAfterDelay", impl__m_bShowAllMenusDelay_CMFCMenuBar__1HA) &&
            openmfc::detail::Virtual<11>(impl__Write_CSettingsStore__UEAAHPEB_WAEAVCObject___Z)(
                pStore, L"CommandsUsage",
                reinterpret_cast<CObject*>(impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A));
    }
    return bRet ? TRUE : FALSE;
}

// Symbol: ?SaveResetOriginalState@CMFCToolBar@@IEAAXAEAVCSettingsStore@@@Z
extern "C" void MS_ABI impl__SaveResetOriginalState_CMFCToolBar__IEAAXAEAVCSettingsStore___Z(
    CMFCToolBar* pThis, CSettingsStore& store) {
    if (pThis && !pThis->m_OrigResetButtons.IsEmpty())
        store.Write(L"OrigResetItems", pThis->m_OrigResetButtons);
}

// Symbol: ?SaveState@CMFCToolBar@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__SaveState_CMFCToolBar__UEAAHPEB_WHI_Z(
    CMFCToolBar* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID) {
    if (!pThis) return FALSE;
    if (nIndex == -1) nIndex = impl__GetDlgCtrlID_CWnd__QEBAHXZ(pThis);
    SettingsStoreSP sp;
    auto* store = static_cast<CSettingsStore*>(sp.Create(FALSE, FALSE));
    if (store && store->CreateKey(ToolbarSettingsKey(lpszProfileName, nIndex, uiID))) {
        if (::IsWindow(pThis->m_hWnd)) {
            CString name;
            impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
                pThis, &name);
            store->Write(L"Name", name.GetString());
        }
        // CSettingsStore's object-reference overload calls the virtual
        // serializer and stores its stream without an extra class header.
        if (store->Write(L"Buttons", *pThis) && ResourceSmartUpdateEnabled())
            openmfc::detail::Virtual<268>(impl__SaveOriginalState_CMFCToolBar__MEAAXAEAVCSettingsStore___Z)(pThis, *store);
        impl__SaveResetOriginalState_CMFCToolBar__IEAAXAEAVCSettingsStore___Z(pThis, *store);
    }
    return impl__SaveState_CPane__UEAAHPEB_WHI_Z(pThis, lpszProfileName, nIndex, uiID);
}

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCCustomizeButton__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__Serialize_CBasePane__UEAAXAEAVCArchive___Z(CBasePane* pane, CArchive& archive);

extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCToolBarComboBoxButton__UEAAXPEAVCWnd___Z(CMFCToolBarComboBoxButton*, CWnd*);
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCToolBarEditBoxButton__UEAAXPEAVCWnd___Z(CMFCToolBarEditBoxButton*, CWnd*);
extern "C" void MS_ABI impl__OnShow_CMFCToolBarComboBoxButton__UEAAXH_Z(CMFCToolBarComboBoxButton*, int);
extern "C" void MS_ABI impl__OnShow_CMFCToolBarEditBoxButton__UEAAXH_Z(CMFCToolBarEditBoxButton*, int);

extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCToolBarDateTimeCtrl__UEAAXPEAVCWnd___Z(void*, CWnd*);
extern "C" void MS_ABI impl__OnShow_CMFCToolBarDateTimeCtrl__UEAAXH_Z(void*, int);

namespace {
bool ButtonCanBeStored(CMFCToolBarButton* button) {
    return !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
               button, impl__GetThisClass_CMFCToolBarSystemMenuButton__SAPEAUCRuntimeClass__XZ()) &&
           !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
               button, impl__GetThisClass_CMFCCustomizeButton__SAPEAUCRuntimeClass__XZ()) &&
           !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
               button, impl__GetThisClass_CMFCToolBarMenuButtonsButton__SAPEAUCRuntimeClass__XZ());
}

bool IsEmbeddedToolbarControl(const CMFCToolBarButton& button) {
    return button.IsKindOf(RUNTIME_CLASS(CMFCToolBarComboBoxButton)) ||
           button.IsKindOf(RUNTIME_CLASS(CMFCToolBarEditBoxButton)) ||
           button.IsKindOf(RUNTIME_CLASS(CMFCToolBarDateTimeCtrl));
}

void EnableToolbarButtonControl(CMFCToolBarButton& button, BOOL enabled) {
    if (auto* combo = AsComboButton(&button)) {
        openmfc::detail::SetToolBarComboEnabled(*combo, enabled);
    } else {
        button.EnableWindow(enabled);
    }
}

void RestoreToolbarControl(CMFCToolBar& toolbar, CMFCToolBarButton& button) {
    const int show = button.m_bVisible && !button.m_bIsHidden;
    if (button.IsKindOf(RUNTIME_CLASS(CMFCToolBarComboBoxButton))) {
        auto* combo = static_cast<CMFCToolBarComboBoxButton*>(&button);
        openmfc::detail::Virtual<12>(impl__OnChangeParentWnd_CMFCToolBarComboBoxButton__UEAAXPEAVCWnd___Z)(combo, &toolbar);
        openmfc::detail::Virtual<35>(impl__OnShow_CMFCToolBarComboBoxButton__UEAAXH_Z)(combo, show);
    } else if (button.IsKindOf(RUNTIME_CLASS(CMFCToolBarEditBoxButton))) {
        auto* edit = static_cast<CMFCToolBarEditBoxButton*>(&button);
        openmfc::detail::Virtual<12>(impl__OnChangeParentWnd_CMFCToolBarEditBoxButton__UEAAXPEAVCWnd___Z)(edit, &toolbar);
        openmfc::detail::Virtual<35>(impl__OnShow_CMFCToolBarEditBoxButton__UEAAXH_Z)(edit, show);
    } else if (auto* dateTime = AsDateTimeButton(&button)) {
        openmfc::detail::Virtual<12>(impl__OnChangeParentWnd_CMFCToolBarDateTimeCtrl__UEAAXPEAVCWnd___Z)(dateTime, &toolbar);
        openmfc::detail::Virtual<35>(impl__OnShow_CMFCToolBarDateTimeCtrl__UEAAXH_Z)(dateTime, show);
    }
    if (impl__m_bCustomizeMode_CMFCToolBar__1HA && !impl__m_bAltCustomizeMode_CMFCToolBar__1HA)
        EnableToolbarButtonControl(button, FALSE);
}

void SetNativeToolbarButtonWidth(HWND window, int index, int width) {
    TBBUTTONINFOW sizing{sizeof(sizing), TBIF_BYINDEX | TBIF_SIZE};
    sizing.cx = static_cast<WORD>((std::min)(width, int(MAXWORD)));
    ::SendMessageW(window, TB_SETBUTTONINFOW, index, reinterpret_cast<LPARAM>(&sizing));
}

void RestoreNativeToolbarButtons(CMFCToolBar& toolbar) {
    SyncToolbarButtonList(toolbar);
    const HWND window = toolbar.GetSafeHwnd();
    if (!window) return;
    if (DrawsItself(&toolbar)) {
        for (int i = 0; i < toolbar.GetCount(); ++i) RestoreToolbarControl(toolbar, *toolbar.GetButton(i));
        toolbar.AdjustLayout();
        return;
    }
    while (::SendMessageW(window, TB_BUTTONCOUNT, 0, 0) > 0) {
        if (!::SendMessageW(window, TB_DELETEBUTTON, 0, 0)) break;
    }
    for (int i = 0; i < toolbar.GetCount(); ++i) {
        const auto* button = toolbar.GetButton(i);
        const bool embedded = IsEmbeddedToolbarControl(*button);
        const bool separator = (button->m_nStyle & TBSTYLE_SEP) != 0;
        TBBUTTON native{};
        native.idCommand = static_cast<int>(button->m_nID);
        native.iBitmap = !embedded && button->m_bImage && button->GetImage() >= 0 ? button->GetImage() : I_IMAGENONE;
        if (separator) native.iBitmap = (std::max)(button->GetImage(), 0);
        native.fsStyle = separator ? BTNS_SEP : static_cast<BYTE>(button->m_nStyle);
        if (!(button->m_nStyle & (UINT(TBSTATE_ENABLED) << 16))) native.fsState |= TBSTATE_ENABLED;
        if (!button->m_bVisible || button->m_bIsHidden) native.fsState |= TBSTATE_HIDDEN;
        native.iString = -1;
        if (!embedded && !separator && button->m_bText && !button->m_strText.IsEmpty()) {
            std::wstring labels(button->m_strText.GetString(), button->m_strText.GetLength());
            labels.push_back(L'\0');
            native.iString = ::SendMessageW(window, TB_ADDSTRINGW, 0, reinterpret_cast<LPARAM>(labels.c_str()));
            native.fsStyle |= BTNS_AUTOSIZE;
        }
        ::SendMessageW(window, TB_ADDBUTTONSW, 1, reinterpret_cast<LPARAM>(&native));
        if (embedded && button->m_rect.Width() > 0)
            SetNativeToolbarButtonWidth(window, i, button->m_rect.Width());
    }
    toolbar.AdjustLayout();
    for (int i = 0; i < toolbar.GetCount(); ++i) {
        RECT bounds{};
        ::SendMessageW(window, TB_GETITEMRECT, i, reinterpret_cast<LPARAM>(&bounds));
        auto* button = toolbar.GetButton(i);
        if (!::IsRectEmpty(&bounds)) button->m_rect = CRect(bounds);
        RestoreToolbarControl(toolbar, *button);
    }
}
}

void openmfc::detail::mfccore::RefreshToolbarButtons(CMFCToolBar& toolbar) {
    RestoreNativeToolbarButtons(toolbar);
}

// The base pane and native CObList records are followed by the text-label flag,
// caption and MRU width. Load the whole record before replacing the buttons.
void CMFCToolBar::Serialize(CArchive& archive) {
    impl__Serialize_CBasePane__UEAAXAEAVCArchive___Z(this, archive);
    if (m_bLocked) return;

    CString caption;
    if (archive.IsStoring()) {
        std::vector<CMFCToolBarButton*> buttons;
        for (int i = 0; i < GetCount(); ++i) {
            auto* button = GetButton(i);
            if (button && button->CanBeStored() && ButtonCanBeStored(button)) buttons.push_back(button);
        }
        archive.WriteCount(buttons.size());
        for (auto* button : buttons) archive.WriteObjectValue(*button);
        if (::IsWindow(m_hWnd))
            impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
                this, &caption);
        archive << static_cast<int>(m_bTextLabels) << caption << static_cast<int>(m_nMRUWidth);
        return;
    }

    const auto count = archive.ReadCount();
    if (count > 65535) AfxThrowArchiveException(CArchiveException::badIndex, nullptr);
    std::vector<std::unique_ptr<CMFCToolBarButton>> loaded;
    loaded.reserve(static_cast<size_t>(count));
    for (ULONGLONG i = 0; i < count; ++i) {
        std::unique_ptr<CMFCToolBarButton> button(static_cast<CMFCToolBarButton*>(
            archive.ReadObjectValue(RUNTIME_CLASS(CMFCToolBarButton))));
        if (!button) {
            if (openmfc::detail::Virtual<227>(impl__CanBeRestored_CMFCToolBar__UEBAHXZ)(this))
                openmfc::detail::Virtual<228>(impl__RestoreOriginalState_CMFCToolBar__UEAAHXZ)(this);
            return;
        }
        button->m_nStyle &= 0xfffcffffu; // Clear transient checked and pressed states.
        loaded.push_back(std::move(button));
    }
    int textLabels = 0;
    int mruWidth = 0;
    archive >> textLabels >> caption >> mruWidth;

    auto& state = g_toolBarStates[this];
    auto* customize = m_pCustomizeBtn;
    const bool retainInList = customize && ContainsPtr(state.buttons, customize);
    const bool ownsCustomize = customize && state.ownedButtons.find(customize) != state.ownedButtons.end();
    ToolBarState restored;
    restored.buttons.reserve(loaded.size() + retainInList);
    restored.ownedButtons.reserve(loaded.size() + ownsCustomize);
    const auto& unpermitted = impl__m_lstUnpermittedCommands_CMFCToolBar__1V__CList_II__A;
    for (auto& button : loaded) {
        auto* node = unpermitted.m_pNodeHead;
        while (node && node->data != button->m_nID) node = node->pNext;
        if (node) {
            button.reset();
            continue;
        }
        ButtonChangeParentWnd(button.get(), this);
        restored.buttons.push_back(button.get());
        restored.ownedButtons.insert(button.get());
    }
    if (retainInList) restored.buttons.push_back(customize);
    if (ownsCustomize) restored.ownedButtons.insert(customize);
    for (auto& button : loaded) button.release();

    if (m_bStretchButton) EndToolbarStretch(*this);
    if (ownsCustomize) state.ownedButtons.erase(customize);
    state.buttons.swap(restored.buttons);
    state.ownedButtons.swap(restored.ownedButtons);
    ClearToolBarButtons(restored);
    m_iButtonCapture = -1;
    m_iHighlighted = -1;
    m_iSelected = -1;
    if (AllowChangeTextLabels()) m_bTextLabels = textLabels;
    m_nMRUWidth = mruWidth;
    if (::IsWindow(m_hWnd)) ::SetWindowTextW(m_hWnd, caption.GetString());
    RestoreNativeToolbarButtons(*this);
}

// Symbol: ?Serialize@CMFCToolBar@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMFCToolBar__UEAAXAEAVCArchive___Z(CMFCToolBar* toolbar, CArchive* archive)
{
    if (toolbar && archive) toolbar->CMFCToolBar::Serialize(*archive);
}

// Retail (RVA 0x156f50, mfc140u), fully transcribed -- see the UIntListAssignFrom
// helper near the top of this file for the instruction-level decoding:
//     m_lstBasicCommands.RemoveAll();                                   // 0x8350 on 0x3b2020
//     if (&lstCommands == NULL) AfxThrowInvalidArgException();
//     for (node = lstCommands.head; node; node = node->next) m_lstBasicCommands.AddTail(node->data);   // 0x12284
// Symbol: ?SetBasicCommands@CMFCToolBar@@SAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__SetBasicCommands_CMFCToolBar__SAXAEAV__CList_II___Z(const void* pListCommands)
{
    UIntListAssignFrom(&impl__m_lstBasicCommands_CMFCToolBar__1V__CList_II__A, pListCommands);
}

// Retail (RVA 0x14f150, mfc140u), fully transcribed:
//     CMFCToolBarButton* pButton = GetButton(nIndex);                    // 0x14fe00
//     if (pButton == NULL) return;                                        // (retail: ASSERT + return)
//     pButton->m_nID = nID;  pButton->m_nStyle = nStyle;                  // +0x24, +0x28
//     pButton->SetImage(iImage);                                          // button vslot 0x190 (slot 50)
//     if ((nStyle & kTbbsSeparator) && iImage > 0) AdjustLayout();        // vslot 0x428
//     InvalidateButton(nIndex);                                           // 0x14fe50
// Deviation: SetImage is reached through the exported base thunk (the real
// body), not dispatched -- a derived button's override is not seen.
// Symbol: ?SetButtonInfo@CMFCToolBar@@QEAAXHIIH@Z
extern "C" void MS_ABI impl__SetButtonInfo_CMFCToolBar__QEAAXHIIH_Z(
    CMFCToolBar* pThis, int nIndex, unsigned int nID, unsigned int nStyle, int iImage)
{
    if (!pThis) return;
    CMFCToolBarButton* pButton = pThis->GetButton(nIndex);
    if (!pButton) return;

    pButton->m_nID = nID;
    pButton->m_nStyle = nStyle;
    pButton->SetImage(iImage);

    if ((nStyle & 1u) != 0 && iImage > 0) {   // kTbbsSeparator: a separator's "image" is its width
        pThis->AdjustLayout();
    }
    impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pThis, nIndex);
}

// Retail (RVA 0x14f040, mfc140u), fully transcribed:
//     CMFCToolBarButton* pButton = GetButton(nIndex);                    // 0x14fe00
//     if (pButton == NULL) return;
//     UINT nOldStyle = pButton->m_nStyle;                                 // +0x28
//     if (nOldStyle == nStyle) return;
//     if (nStyle & TBBS_DISABLED /*0x40000, bt 18*/)
//         nStyle &= ~TBBS_PRESSED;                                        // 0x20000, btr 17 + cmovae
//     pButton->SetStyle(nStyle);                                          // button vslot 0x128 (slot 37) = `m_nStyle = nStyle`
//     if (((nStyle & nOldStyle) & TBBS_PRESSED) == 0)                     // and %r14d,%ebx ; bt $0x11
//         InvalidateButton(nIndex);                                       // 0x14fe50
// SetStyle is the header inline (RVA 0x237e0 is `mov %edx,0x28(%rcx); ret`),
// so the member store is made directly.
// Symbol: ?SetButtonStyle@CMFCToolBar@@UEAAXHI@Z
extern "C" void MS_ABI impl__SetButtonStyle_CMFCToolBar__UEAAXHI_Z(
    CMFCToolBar* pThis, int nIndex, unsigned int nStyle)
{
    if (!pThis) return;
    CMFCToolBarButton* pButton = pThis->GetButton(nIndex);
    if (!pButton) return;

    const unsigned int nOldStyle = pButton->m_nStyle;
    if (nOldStyle == nStyle) return;

    if (nStyle & 0x40000u) {      // TBBS_DISABLED
        nStyle &= ~0x20000u;      // TBBS_PRESSED
    }
    pButton->SetStyle(nStyle);

    if (((nStyle & nOldStyle) & 0x20000u) == 0) {
        impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pThis, nIndex);
    }
}

// Retail (RVA 0x14f1c0, mfc140u), fully transcribed:
//     if (lpszText == NULL) AfxThrowInvalidArgException();               // 0x227720
//     CMFCToolBarButton* pButton = GetButton(nIndex);                    // 0x14fe00
//     if (pButton == NULL) return FALSE;
//     pButton->m_strText.SetString(lpszText, wcslen(lpszText));          // +0x38; IAT 0x2c7748 wcslen, 0x2e30 SetString
//     return TRUE;
// The NULL-text throw becomes a FALSE return.
// Symbol: ?SetButtonText@CMFCToolBar@@QEAAHHPEB_W@Z
extern "C" int MS_ABI impl__SetButtonText_CMFCToolBar__QEAAHHPEB_W_Z(
    CMFCToolBar* pThis, int nIndex, const wchar_t* lpszText)
{
    if (!pThis || !lpszText) return FALSE;
    CMFCToolBarButton* pButton = pThis->GetButton(nIndex);
    if (!pButton) return FALSE;
    pButton->m_strText = lpszText;
    return TRUE;
}

// Retail (RVA 0x23450, mfc140u; a low-address ICF-shared body), fully transcribed:
//     if (nMinUsagePercentage >= 100) return FALSE;                      // unsigned compare, jb
//     CMFCCmdUsageCount::m_nStartCount = nStartCount;                    // 0x3be1ac
//     CMFCCmdUsageCount::m_nMinUsagePercentage = nMinUsagePercentage;    // 0x3b1ab8
//     return TRUE;
// Symbol: ?SetCommandUsageOptions@CMFCToolBar@@SAHII@Z
extern "C" int MS_ABI impl__SetCommandUsageOptions_CMFCToolBar__SAHII_Z(
    unsigned int nStartCount, unsigned int nMinUsagePercentage)
{
    if (nMinUsagePercentage >= 100u) return FALSE;
    impl__m_nStartCount_CMFCCmdUsageCount__1IA = nStartCount;
    impl__m_nMinUsagePercentage_CMFCCmdUsageCount__1IA = nMinUsagePercentage;
    return TRUE;
}

// Retail (RVA 0x1527e0, mfc140u), fully transcribed:
//     if (m_bCustomizeMode == bSet) return FALSE;                              // 0x3be35c
//     do {                                                                     // pass 1
//         bRestart = FALSE;
//         node = <all-toolbars list>.head (0x3b2098);  nCount = its count (0x3b20a8);
//         for (; node && !bRestart; node = node->next) {
//             pBar = node->data;  if (!pBar) AfxThrowInvalidArgException();
//             if (CWnd::FromHandlePermanent(pBar->m_hWnd)) {                  // 0x28adc0
//                 pBar->OnCustomizeMode(bSet);                                // vslot 0x818
//                 if (<list count> != nCount) bRestart = TRUE;                // a bar came or went: start over
//             }
//         }
//     } while (bRestart);
//     m_bCustomizeMode = bSet;
//     for (pBar in the list)                                                   // pass 2
//         if (FromHandlePermanent(pBar->m_hWnd) && !pBar->m_bLocked)           // +0x10b8
//             pBar->AdjustLayout();                                            // vslot 0x428
//     BOOL bFrameDone = FALSE;
//     for (pBar in the list) {                                                 // pass 3
//         if (!(pBar->GetStyle() & WS_VISIBLE)) continue;                      // 0x2a9690, bt 28
//         CWnd* pSite = pBar->GetDockSiteFrameWnd();                           // vslot 0x348
//         if (pSite && pSite->IsKindOf(RUNTIME_CLASS(CFrameWnd)) && !bFrameDone) {   // 0x33aef0
//             ((CFrameWnd*)pSite)->RecalcLayout(TRUE);                         // frame vslot 0x300
//             bFrameDone = TRUE;
//         }
//         if (FromHandlePermanent(pBar->m_hWnd))
//             ::RedrawWindow(pBar->m_hWnd, NULL, NULL, 0x585);                 // IAT 0x2c7130
//     }
//     if (!bSet) m_pSelToolbar = NULL;                                         // 0x3be338
//     return TRUE;
// Symbol: ?SetCustomizeMode@CMFCToolBar@@SAHH@Z
extern "C" int MS_ABI impl__SetCustomizeMode_CMFCToolBar__SAHH_Z(int bSet)
{
    if (impl__m_bCustomizeMode_CMFCToolBar__1HA == bSet) return FALSE;

    using openmfc::detail::sdk::Callback;
    bool bRestart;
    do {
        bRestart = false;
        const auto count = liveToolbars.GetCount();
        for (auto* bar : SnapshotToolBars()) {
            if (!IsLiveToolbar(bar)) continue;
            Callback(bar, 0x818, &impl__OnCustomizeMode_CMFCToolBar__MEAAXH_Z)(bar, bSet);
            if (liveToolbars.GetCount() != count) {
                bRestart = true;
                break;
            }
        }
    } while (bRestart);

    impl__m_bCustomizeMode_CMFCToolBar__1HA = bSet;

    const std::vector<CMFCToolBar*> bars = SnapshotToolBars();
    for (CMFCToolBar* pBar : bars) {
        if (!IsLiveToolbar(pBar) || pBar->m_bLocked) continue;
        Callback(pBar, 0x428, &impl__AdjustLayout_CMFCToolBar__UEAAXXZ)(pBar);
    }

    bool bFrameDone = false;
    for (CMFCToolBar* pBar : bars) {
        if (!IsLiveToolbar(pBar)) continue;
        const HWND hwnd = pBar->GetSafeHwnd();
        const LONG style = hwnd ? ::GetWindowLongW(hwnd, GWL_STYLE) : 0;
        if ((style & WS_VISIBLE) == 0) continue;

        auto* pSite = static_cast<CWnd*>(Callback(pBar, 0x348,
            &impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ)(pBar));
        if (pSite && !bFrameDone &&
            impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pSite, impl__GetThisClass_CFrameWnd__SAPEAUCRuntimeClass__XZ())) {
            Callback(pSite, 0x300, &impl__RecalcLayout_CFrameWnd__UEAAXH_Z)(static_cast<CFrameWnd*>(pSite), TRUE);
            bFrameDone = true;
        }
        if (hwnd) {
            ::RedrawWindow(hwnd, nullptr, nullptr, 0x585);
        }
    }

    if (!bSet) {
        impl__m_pSelToolbar_CMFCToolBar__1PEAV1_EA = nullptr;
    }
    return TRUE;
}

// Retail (RVA 0x14dd90, mfc140u), fully transcribed:
//     int cyDelta = cyHeight;
//     if (m_dwStyle & CBRS_BORDER_TOP    /*0x200, bt 9*/)  cyDelta -= afxData.cyBorder2;   // 0x3c32d4 = afxData+0x14
//     if (m_dwStyle & CBRS_BORDER_BOTTOM /*0x800, bt 11*/) cyDelta -= afxData.cyBorder2;
//     m_cyBottomBorder = (cyDelta - GetRowHeight()) / 2;                    // +0x1d4 (CPane); vslot 0x6b8
//     m_cyTopBorder    = cyDelta - m_cyBottomBorder - GetRowHeight();       // +0x1d0; GetRowHeight called again
//     if (m_cyTopBorder < 0) { m_cyBottomBorder += m_cyTopBorder;  m_cyTopBorder = 0; }
//     if (m_hWnd) ::RedrawWindow(m_hWnd, NULL, NULL, 0x505);               // IAT 0x2c7130
// (The two stores are to +0x1d4 first and +0x1d0 second; the names follow
// include/openmfc/afxmfc.h, which pins m_cyTopBorder at 0x1d0 and
// m_cyBottomBorder at 0x1d4.)  afxData.cyBorder2 is the constant 2 here, the
// value the retail AUX_DATA initialiser stores -- OpenMFC's exported afxData
// is a zero blob (same choice as featurepack/menu/CMFCPopupMenuBar.cpp and
// core/frame/CSplitterWnd.cpp).  GetRowHeight is this file's export, not
// dispatched.
// Symbol: ?SetHeight@CMFCToolBar@@QEAAXH@Z
extern "C" void MS_ABI impl__SetHeight_CMFCToolBar__QEAAXH_Z(CMFCToolBar* pThis, int cyHeight)
{
    if (!pThis) return;
    constexpr int kAuxDataCyBorder2 = 2;

    int cyDelta = cyHeight;
    if (pThis->m_dwStyle & 0x200u) cyDelta -= kAuxDataCyBorder2;   // CBRS_BORDER_TOP
    if (pThis->m_dwStyle & 0x800u) cyDelta -= kAuxDataCyBorder2;   // CBRS_BORDER_BOTTOM

    pThis->m_cyBottomBorder = (cyDelta - openmfc::detail::Virtual<215>(impl__GetRowHeight_CMFCToolBar__UEBAHXZ)(pThis)) / 2;
    pThis->m_cyTopBorder = cyDelta - pThis->m_cyBottomBorder - openmfc::detail::Virtual<215>(impl__GetRowHeight_CMFCToolBar__UEBAHXZ)(pThis);
    if (pThis->m_cyTopBorder < 0) {
        pThis->m_cyBottomBorder += pThis->m_cyTopBorder;
        pThis->m_cyTopBorder = 0;
    }

    if (pThis->m_hWnd) {
        ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, 0x505);
    }
}

// Retail (RVA 0x156e50, mfc140u), fully transcribed:
//     if (bOn) {
//         if (m_hookMouseHelp == NULL)                                          // 0x3be360
//             m_hookMouseHelp = ::SetWindowsHookExW(WH_MOUSE /*7*/, ToolBarMouseHookProc /*0x156cb0*/,
//                                                   NULL, ::GetCurrentThreadId());   // IAT 0x2c6c70 / 0x2c6638
//         return;
//     }
//     if (m_hookMouseHelp == NULL) return;
//     ::UnhookWindowsHookEx(m_hookMouseHelp);                                   // IAT 0x2c6c78
//     node = <all-toolbars list>.head;                                          // 0x3b2098, read before the clears
//     m_hookMouseHelp = NULL;  m_pLastHookedToolbar = NULL;                     // 0x3be340
//     for (; node; node = node->next) {
//         pBar = node->data;  if (!pBar) AfxThrowInvalidArgException();
//         if (CWnd::FromHandlePermanent(pBar->m_hWnd)) pBar->OnCancelMode();   // 0x28adc0, 0x1516b0 (direct call)
//     }
// Symbol: ?SetHelpMode@CMFCToolBar@@SAXH@Z
extern "C" void MS_ABI impl__SetHelpMode_CMFCToolBar__SAXH_Z(int bOn)
{
    if (bOn) {
        if (impl__m_hookMouseHelp_CMFCToolBar__1PEAUHHOOK____EA == nullptr) {
            impl__m_hookMouseHelp_CMFCToolBar__1PEAUHHOOK____EA = ::SetWindowsHookExW(
                WH_MOUSE, reinterpret_cast<HOOKPROC>(&impl__ToolBarMouseHookProc_CMFCToolBar__KA_JH_K_J_Z),
                nullptr, ::GetCurrentThreadId());
        }
        return;
    }

    if (impl__m_hookMouseHelp_CMFCToolBar__1PEAUHHOOK____EA == nullptr) return;
    ::UnhookWindowsHookEx(static_cast<HHOOK>(impl__m_hookMouseHelp_CMFCToolBar__1PEAUHHOOK____EA));
    const std::vector<CMFCToolBar*> bars = SnapshotToolBars();
    impl__m_hookMouseHelp_CMFCToolBar__1PEAUHHOOK____EA = nullptr;
    impl__m_pLastHookedToolbar_CMFCToolBar__1PEAV1_EA = nullptr;
    for (CMFCToolBar* pBar : bars) {
        if (IsLiveToolbar(pBar)) impl__OnCancelMode_CMFCToolBar__IEAAXXZ(pBar);
    }
}

// Makes a button hot, or none for NULL. An exclusive menu that is dropped down
// keeps the toolbar for itself.
// Symbol: ?SetHot@CMFCToolBar@@QEAAHPEAVCMFCToolBarButton@@@Z
extern "C" int MS_ABI impl__SetHot_CMFCToolBar__QEAAHPEAVCMFCToolBarButton___Z(
    CMFCToolBar* pThis, CMFCToolBarButton* pButton)
{
    if (!pThis) return FALSE;

    if (auto* open = impl__GetDroppedDownMenu_CMFCToolBar__QEBAPEAVCMFCToolBarMenuButton__PEAH_Z(pThis, nullptr);
        open && open->IsExclusive()) return TRUE;
    if (!pButton) {
        pThis->m_iHot = -1;
        return TRUE;
    }
    const int index = impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(pThis, pButton);
    if (index < 0) return FALSE;
    if (pThis->m_iHot != index) ChangeHotButton(*pThis, index);
    return TRUE;
}

// Retail (RVA 0x156a60, mfc140u), fully transcribed: a single store,
//     m_clrTextHot = clrText;                    // 0x3b1b54
// Symbol: ?SetHotTextColor@CMFCToolBar@@SAXK@Z
extern "C" void MS_ABI impl__SetHotTextColor_CMFCToolBar__SAXK_Z(unsigned long clrText)
{
    impl__m_clrTextHot_CMFCToolBar__1KA = static_cast<std::uint32_t>(clrText);
}

namespace {
// CBasePane::AdjustLayout does nothing; dock sites, caption bars and toolbars
// override it.
void AdjustParentPane(CBasePane& pane) {
    using Adjust = void (MS_ABI*)(CBasePane*);
    if (auto adjust = Callback<Adjust>(&pane, 0x428, nullptr)) return adjust(&pane);
    if (pane.IsKindOf(RUNTIME_CLASS(CMFCToolBar))) static_cast<CMFCToolBar&>(pane).AdjustLayout();
    else if (pane.IsKindOf(impl__GetThisClass_CDockSite__SAPEAUCRuntimeClass__XZ()))
        openmfc::detail::Virtual<133>(impl__AdjustLayout_CDockSite__UEAAXXZ)(&pane);
    else if (pane.IsKindOf(impl__GetThisClass_CMFCCaptionBar__SAPEAUCRuntimeClass__XZ()))
        openmfc::detail::Virtual<133>(impl__AdjustLayout_CMFCCaptionBar__MEAAXXZ)(reinterpret_cast<CMFCCaptionBar*>(&pane));
}
}

// Retail (RVA 0x158990, mfc140u), fully transcribed:
//     m_bLargeIcons = bLargeIcons;                                             // 0x3be368
//     if (bLargeIcons) {
//         m_sizeCurButton = Scale(m_sizeButton);  m_sizeCurImage = Scale(m_sizeImage);   // 0x3b1ee8 / 0x3b1c78 <- 0x3b1e38 / 0x3b1cb8
//     } else {
//         m_sizeCurButton = m_sizeButton;  m_sizeCurImage = m_sizeImage;      // two QWORD copies
//     }
//     for (pBar in the all-toolbars list (0x3b2098)) {
//         if (!CWnd::FromHandlePermanent(pBar->m_hWnd)) continue;             // 0x28adc0
//         if (pBar->m_bLocked) {                                              // +0x10b8
//             if (m_bLargeIcons) {
//                 if (pBar->m_sizeCurButtonLocked == Scale(pBar->m_sizeButtonLocked) &&    // +0x1168 vs +0x1158
//                     pBar->m_sizeCurImageLocked  == Scale(pBar->m_sizeImageLocked))       // +0x1170 vs +0x1160
//                     continue;                                               // nothing changed: no relayout
//                 pBar->m_sizeCurButtonLocked = Scale(pBar->m_sizeButtonLocked);
//                 pBar->m_sizeCurImageLocked  = Scale(pBar->m_sizeImageLocked);
//             } else {
//                 if (pBar->m_sizeCurButtonLocked == pBar->m_sizeButtonLocked &&
//                     pBar->m_sizeCurImageLocked  == pBar->m_sizeImageLocked)
//                     continue;
//                 pBar->m_sizeCurImageLocked  = pBar->m_sizeImageLocked;
//                 pBar->m_sizeCurButtonLocked = pBar->m_sizeButtonLocked;
//             }
//         }
//         pBar->AdjustLayout();                                               // vslot 0x428
//         if (pBar->m_bLocked) {
//             CWnd* pParent = CWnd::FromHandle(::GetParent(pBar->m_hWnd));    // IAT 0x2c72d8, 0x28ad70
//             if (pParent && pParent->IsKindOf(RUNTIME_CLASS(CBasePane)))     // 0x2dc540
//                 ((CBasePane*)pParent)->AdjustLayout();                      // vslot 0x428
//         }
//     }
// Scale(v) is the (int)(v * m_dblLargeImageRatio + 0.5) idiom (ScaleLarge
// near the top of this file); the comparisons are made component-wise on the
// freshly scaled values exactly as retail does.
// Symbol: ?SetLargeIcons@CMFCToolBar@@SAXH@Z
extern "C" void MS_ABI impl__SetLargeIcons_CMFCToolBar__SAXH_Z(int bLargeIcons)
{
    impl__m_bLargeIcons_CMFCToolBar__1HA = bLargeIcons;

    if (bLargeIcons) {
        impl__m_sizeCurButton_CMFCToolBar__1VCSize__A.cx = ScaleLarge(impl__m_sizeButton_CMFCToolBar__1VCSize__A.cx);
        impl__m_sizeCurButton_CMFCToolBar__1VCSize__A.cy = ScaleLarge(impl__m_sizeButton_CMFCToolBar__1VCSize__A.cy);
        impl__m_sizeCurImage_CMFCToolBar__1VCSize__A.cx  = ScaleLarge(impl__m_sizeImage_CMFCToolBar__1VCSize__A.cx);
        impl__m_sizeCurImage_CMFCToolBar__1VCSize__A.cy  = ScaleLarge(impl__m_sizeImage_CMFCToolBar__1VCSize__A.cy);
    } else {
        impl__m_sizeCurButton_CMFCToolBar__1VCSize__A = impl__m_sizeButton_CMFCToolBar__1VCSize__A;
        impl__m_sizeCurImage_CMFCToolBar__1VCSize__A  = impl__m_sizeImage_CMFCToolBar__1VCSize__A;
    }

    const std::vector<CMFCToolBar*> bars = SnapshotToolBars();
    for (CMFCToolBar* pBar : bars) {
        if (!IsLiveToolbar(pBar)) continue;
        const HWND hwnd = pBar->GetSafeHwnd();
        if (!hwnd) continue;

        if (pBar->m_bLocked) {
            if (impl__m_bLargeIcons_CMFCToolBar__1HA) {
                const int cxButton = ScaleLarge(pBar->m_sizeButtonLocked.cx);
                const int cyButton = ScaleLarge(pBar->m_sizeButtonLocked.cy);
                const int cxImage  = ScaleLarge(pBar->m_sizeImageLocked.cx);
                const int cyImage  = ScaleLarge(pBar->m_sizeImageLocked.cy);
                if (pBar->m_sizeCurButtonLocked.cx == cxButton && pBar->m_sizeCurButtonLocked.cy == cyButton &&
                    pBar->m_sizeCurImageLocked.cx == cxImage && pBar->m_sizeCurImageLocked.cy == cyImage) {
                    continue;
                }
                pBar->m_sizeCurButtonLocked = CSize(cxButton, cyButton);
                pBar->m_sizeCurImageLocked  = CSize(cxImage, cyImage);
            } else {
                if (pBar->m_sizeCurButtonLocked.cx == pBar->m_sizeButtonLocked.cx &&
                    pBar->m_sizeCurButtonLocked.cy == pBar->m_sizeButtonLocked.cy &&
                    pBar->m_sizeCurImageLocked.cx == pBar->m_sizeImageLocked.cx &&
                    pBar->m_sizeCurImageLocked.cy == pBar->m_sizeImageLocked.cy) {
                    continue;
                }
                pBar->m_sizeCurImageLocked  = pBar->m_sizeImageLocked;
                pBar->m_sizeCurButtonLocked = pBar->m_sizeButtonLocked;
            }
        }

        RelayoutToolbar(*pBar);

        if (pBar->m_bLocked) {
            CWnd* pParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(hwnd));
            if (pParent && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                               pParent, impl__GetThisClass_CBasePane__SAPEAUCRuntimeClass__XZ())) {
                AdjustParentPane(static_cast<CBasePane&>(*pParent));
            }
        }
    }
}

// Retail (RVA 0x14dc40, mfc140u), fully transcribed:
//     m_sizeImageLocked     = sizeImage;                     // +0x1160
//     m_bDontScaleLocked    = bDontScale;                    // +0x1178 (stored, not consulted here)
//     m_sizeButtonLocked    = sizeButton;                    // +0x1158
//     m_sizeCurButtonLocked = sizeButton;                    // +0x1168
//     m_sizeCurImageLocked  = sizeImage;                     // +0x1170
//     m_ImagesLocked.SetImageSize(sizeImage);                // +0x460  (= 0x3f8 + 0x68)
//     m_MenuImagesLocked.SetImageSize(sizeImage);            // +0xdf0  (= 0xd88 + 0x68)
//     m_ColdImagesLocked.SetImageSize(sizeImage);            // +0x5f8  (= 0x590 + 0x68)
//     m_DisabledImagesLocked.SetImageSize(sizeImage);        // +0x790  (= 0x728 + 0x68)
//     m_DisabledMenuImagesLocked.SetImageSize(sizeImage);    // +0xf88  (= 0xf20 + 0x68)
//     CSize sizeLarge = Scale(m_sizeImageLocked);            // the m_dblLargeImageRatio idiom, 0x3b1b58
//     m_LargeImagesLocked.SetImageSize(sizeLarge);           // +0x928  (= 0x8c0 + 0x68)
//     m_LargeColdImagesLocked.SetImageSize(sizeLarge);       // +0xac0  (= 0xa58 + 0x68)
//     m_LargeDisabledImagesLocked.SetImageSize(sizeLarge);   // +0xc58  (= 0xbf0 + 0x68)
//     if (m_bLargeIcons) {                                   // 0x3be368
//         m_sizeCurButtonLocked = Scale(m_sizeCurButtonLocked);
//         m_sizeCurImageLocked  = Scale(m_sizeCurImageLocked);
//     }
// SetImageSize is the inlined store into CMFCToolBarImages::m_sizeImage
// (SetImagesSizeImage near the top of this file).
// Symbol: ?SetLockedSizes@CMFCToolBar@@QEAAXUtagSIZE@@0H@Z
extern "C" void MS_ABI impl__SetLockedSizes_CMFCToolBar__QEAAXUtagSIZE__0H_Z(
    CMFCToolBar* pThis, SIZE sizeButton, SIZE sizeImage, int bDontScale)
{
    if (!pThis) return;

    pThis->m_sizeImageLocked     = CSize(sizeImage);
    pThis->m_bDontScaleLocked    = bDontScale;
    pThis->m_sizeButtonLocked    = CSize(sizeButton);
    pThis->m_sizeCurButtonLocked = CSize(sizeButton);
    pThis->m_sizeCurImageLocked  = CSize(sizeImage);

    SetImagesSizeImage(&pThis->m_ImagesLocked,             sizeImage.cx, sizeImage.cy);
    SetImagesSizeImage(&pThis->m_MenuImagesLocked,         sizeImage.cx, sizeImage.cy);
    SetImagesSizeImage(&pThis->m_ColdImagesLocked,         sizeImage.cx, sizeImage.cy);
    SetImagesSizeImage(&pThis->m_DisabledImagesLocked,     sizeImage.cx, sizeImage.cy);
    SetImagesSizeImage(&pThis->m_DisabledMenuImagesLocked, sizeImage.cx, sizeImage.cy);

    const int cxLarge = ScaleLarge(pThis->m_sizeImageLocked.cx);
    const int cyLarge = ScaleLarge(pThis->m_sizeImageLocked.cy);
    SetImagesSizeImage(&pThis->m_LargeImagesLocked,         cxLarge, cyLarge);
    SetImagesSizeImage(&pThis->m_LargeColdImagesLocked,     cxLarge, cyLarge);
    SetImagesSizeImage(&pThis->m_LargeDisabledImagesLocked, cxLarge, cyLarge);

    if (impl__m_bLargeIcons_CMFCToolBar__1HA) {
        pThis->m_sizeCurButtonLocked.cx = ScaleLarge(pThis->m_sizeCurButtonLocked.cx);
        pThis->m_sizeCurButtonLocked.cy = ScaleLarge(pThis->m_sizeCurButtonLocked.cy);
        pThis->m_sizeCurImageLocked.cx  = ScaleLarge(pThis->m_sizeCurImageLocked.cx);
        pThis->m_sizeCurImageLocked.cy  = ScaleLarge(pThis->m_sizeCurImageLocked.cy);
    }
}

// Retail (RVA 0x1573e0, mfc140u), fully transcribed -- four QWORD stores:
//     m_sizeMenuButton = sizeButton;                       // 0x3b1d08
//     m_sizeMenuImage  = sizeImage;                        // 0x3b1c38
//     m_MenuImages.SetImageSize(sizeImage);                // 0x3c2948 = ?m_MenuImages@ (0x3c28e0) + 0x68
//     m_DisabledMenuImages.SetImageSize(sizeImage);        // 0x3c2c88 = ?m_DisabledMenuImages@ (0x3c2c20) + 0x68
// Symbol: ?SetMenuSizes@CMFCToolBar@@SAXUtagSIZE@@0@Z
extern "C" void MS_ABI impl__SetMenuSizes_CMFCToolBar__SAXUtagSIZE__0_Z(SIZE sizeButton, SIZE sizeImage)
{
    impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A.cx = sizeButton.cx;
    impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A.cy = sizeButton.cy;
    impl__m_sizeMenuImage_CMFCToolBar__1VCSize__A.cx  = sizeImage.cx;
    impl__m_sizeMenuImage_CMFCToolBar__1VCSize__A.cy  = sizeImage.cy;
    SetImagesSizeImage(&impl__m_MenuImages_CMFCToolBar__1VCMFCToolBarImages__A,         sizeImage.cx, sizeImage.cy);
    SetImagesSizeImage(&impl__m_DisabledMenuImages_CMFCToolBar__1VCMFCToolBarImages__A, sizeImage.cx, sizeImage.cy);
}

// Retail (RVA 0x156f00, mfc140u), fully transcribed -- the SetBasicCommands
// shape (see UIntListAssignFrom) on ?m_lstUnpermittedCommands@ (0x3b2058).
// Symbol: ?SetNonPermittedCommands@CMFCToolBar@@SAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__SetNonPermittedCommands_CMFCToolBar__SAXAEAV__CList_II___Z(const void* pListCommands)
{
    UIntListAssignFrom(&impl__m_lstUnpermittedCommands_CMFCToolBar__1V__CList_II__A, pListCommands);
}

// Retail (RVA 0x15b060, mfc140u), fully transcribed:
//     if (!m_bHasBrother) return;                                            // +0x110c
//     CMFCToolBar* pBrother = m_pBrotherToolBar;  if (!pBrother) return;    // +0x12f8
//     CDockingPanesRow* pRow = m_pDockBarRow;                                // +0x130
//     CDockingPanesRow* pBrotherRow = pBrother->m_pDockBarRow;
//     if (pRow == pBrotherRow) return;
//     if (m_bElderBrother) {                                                 // +0x1110
//         pBrotherRow->RemovePane(pBrother);                                 // row vslot 0x58
//         pRow->AddPane(pBrother, DM_STANDARD /*5*/, NULL, FALSE);           // row vslot 0x48
//     } else {
//         pRow->RemovePane(this);
//         pBrotherRow->AddPane(this, DM_STANDARD, NULL, FALSE);
//     }
// Slots 0x58 / 0x48 of the CDockingPanesRow vftable (0x2e61f8, mfc140u) are
// ?RemovePane@ (0x4fba0) and ?AddPane@CDockingPanesRow@@UEAAXPEAVCPane@@W4AFX_DOCK_METHOD@@PEBUtagRECT@@H@Z
// (0x4f6c0); 5 is DM_STANDARD in the afxbasepane.h enum.  Retail does not
// NULL-check either row; both are guarded here.  Deviation: AddPane is an
// empty stub in featurepack/docking/CDockingPanesRow.cpp (with a placeholder
// parameter list -- see the headerRequest), so today the pane is removed from
// its row but not re-added to the sibling's.
// Symbol: ?SetOneRowWithSibling@CMFCToolBar@@QEAAXXZ
extern "C" void MS_ABI impl__SetOneRowWithSibling_CMFCToolBar__QEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;
    if (!pThis->m_bHasBrother) return;
    CMFCToolBar* pBrother = pThis->m_pBrotherToolBar;
    if (!pBrother) return;

    void* pRow = pThis->m_pDockBarRow;
    void* pBrotherRow = pBrother->m_pDockBarRow;
    if (pRow == pBrotherRow) return;
    if (!pRow || !pBrotherRow) return;

    constexpr int kDmStandard = 5;   // AFX_DOCK_METHOD::DM_STANDARD
    if (pThis->m_bElderBrother) {
        openmfc::detail::Virtual<11>(impl__RemovePane_CDockingPanesRow__UEAAXPEAVCPane___Z)(pBrotherRow, pBrother);
        openmfc::detail::Virtual<9>(impl__AddPane_CDockingPanesRow__UEAAXPEAVCPane__W4AFX_DOCK_METHOD__PEBUtagRECT__H_Z)(
            pRow, pBrother, kDmStandard, nullptr, FALSE);
    } else {
        openmfc::detail::Virtual<11>(impl__RemovePane_CDockingPanesRow__UEAAXPEAVCPane___Z)(pRow, pThis);
        openmfc::detail::Virtual<9>(impl__AddPane_CDockingPanesRow__UEAAXPEAVCPane__W4AFX_DOCK_METHOD__PEBUtagRECT__H_Z)(
            pBrotherRow, pThis, kDmStandard, nullptr, FALSE);
    }
}

// Retail (RVA 0x15b5e0, mfc140u), fully transcribed:
//     while (m_OrigButtons.GetCount() != 0) {                 // +0x11c0, count at +0x11d8
//         CObject* p = m_OrigButtons.RemoveHead();            // 0x231f40
//         if (p) delete p;                                    // vslot 0x08, flag 1 (deleting dtor)
//     }
//     m_OrigButtons.AddTail((CObList*)&lstOrigButtons);       // tail-jump to ?AddTail@CObList@@QEAAXPEAV1@@Z (0x231f00):
//                                                             //   the pointers are copied, the buttons are NOT cloned
// The delete goes through the buttons' virtual destructor as in retail.
// Deviation: OpenMFC's CObList keeps its elements in a side table keyed by
// the list object (include/openmfc/afx.h; detail/FilecoreSupport.h
// OPENMFC_DEFINE_LIST_METHODS) and never maintains the retail m_pNodeHead /
// m_nCount members.  A source list an MSVC client fills through the exported
// AddTail/AddHead/InsertAfter (those are DLL calls, not inlines) IS seen here;
// what a client cannot do is read m_OrigButtons back through its own inlined
// CObList::GetCount()/GetHeadPosition() (afxcoll.inl), which read the raw
// members and see an empty list.  That is a property of the CObList model,
// not of this body.
// Symbol: ?SetOrigButtons@CMFCToolBar@@QEAAXAEBVCObList@@@Z
extern "C" void MS_ABI impl__SetOrigButtons_CMFCToolBar__QEAAXAEBVCObList___Z(
    CMFCToolBar* pThis, const CObList* pListOrigButtons)
{
    if (!pThis) return;
    while (pThis->m_OrigButtons.GetCount() != 0) {
        CObject* p = pThis->m_OrigButtons.RemoveHead();
        if (p) delete p;
    }
    impl__AddTail_CObList__QEAAXPEAV1__Z(&pThis->m_OrigButtons, const_cast<CObList*>(pListOrigButtons));
}
