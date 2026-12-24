// CMFCToolBar — OpenMFC implementation.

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
#include <windowsx.h>
#include "detail/ToolBarComboSupport.h"
#include "detail/SettingsStore.h"
#include "openmfc/afxstat_.h"

#include <algorithm>
#include <array>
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

extern "C" std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" std::int32_t impl__m_bLargeIcons_CMFCToolBar__1HA;
extern "C" void*        impl__m_pLastHookedToolbar_CMFCToolBar__1PEAV1_EA;
extern "C" void*        impl__m_pSelToolbar_CMFCToolBar__1PEAV1_EA;

extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" void MS_ABI   impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(CWnd* pThis, CWnd* pOldWnd);
extern "C" void MS_ABI   impl__UpdateDialogControls_CWnd__QEAAXPEAVCCmdTarget__H_Z(
                             CWnd* pThis, CCmdTarget* pTarget, int bDisableIfNoHandler);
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

extern "C" int MS_ABI impl__RemoveButton_CMFCToolBar__UEAAHH_Z(CMFCToolBar* pThis, int iIndex);
extern "C" void MS_ABI impl__RedrawCustomizeButton_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis);
extern "C" void MS_ABI impl__RebuildAccelerationKeys_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis);

extern "C" void MS_ABI impl__CleanUp_CMFCToolBarImages__SAXXZ();
extern "C" void MS_ABI impl__AddCmd_CMFCCmdUsageCount__QEAAXI_Z(void* pThis, unsigned int cmd);

extern "C" std::int32_t impl__m_bAutoGrayInactiveImages_CMFCToolBar__1HA;
extern "C" std::int32_t impl__m_nGrayImagePercentage_CMFCToolBar__1HA;

extern "C" CSize* MS_ABI impl__CalcLayout_CMFCToolBar__MEAA_AVCSize__KH_Z(
                             CMFCToolBar* pThis, CSize* pRet, unsigned long dwMode, int nLength);

extern "C" std::uint32_t impl__m_clrTextHot_CMFCToolBar__1KA;

extern "C" int  MS_ABI impl__CanBeRestored_CMFCToolBar__UEBAHXZ(const CMFCToolBar* pThis);
extern "C" int  MS_ABI impl__RestoreOriginalState_CMFCToolBar__UEAAHXZ(CMFCToolBar* pThis);
extern "C" void MS_ABI impl__RestoreFocus_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis);

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarSystemMenuButton__SAPEAUCRuntimeClass__XZ();
extern "C" CMFCToolBar* MS_ABI impl__GetParentToolBar_CMFCPopupMenu__QEBAPEAVCMFCToolBar__XZ(const void* pThis);
extern "C" void* MS_ABI impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z(
                            const CBasePane* pThis, int bNoAssert);
extern "C" void MS_ABI impl__OnLButtonDblClk_CPane__IEAAXIVCPoint___Z(
                           CPane* pThis, unsigned int nFlags, CPoint point);
extern "C" int  MS_ABI impl__IsUserDefinedToolbar_CFrameImpl__IEBAHPEBVCMFCToolBar___Z(
                           const void* pImpl, const void* pToolBar);
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* pThis);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                          const CObject* pThis, const CRuntimeClass* pClass);
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];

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
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarMenuButton__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__SetHot_CMFCToolBar__QEAAHPEAVCMFCToolBarButton___Z(
                          CMFCToolBar* pThis, CMFCToolBarButton* pButton);
namespace {
static_assert(offsetof(CWnd, m_hWnd) == 0x40, "CWnd::m_hWnd @0x40");
} // namespace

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
// The button styles of afxext.h.
constexpr UINT kTbbsSeparator = TBSTYLE_SEP;
constexpr UINT kTbbsChecked = UINT(TBSTATE_CHECKED) << 16;
constexpr UINT kTbbsPressed = UINT(TBSTATE_PRESSED) << 16;
constexpr UINT kTbbsDisabled = UINT(TBSTATE_ENABLED) << 16;
constexpr UINT kTbbsIndeterminate = UINT(TBSTATE_INDETERMINATE) << 16;
// The live button list. m_Buttons mirrors it.
inline std::vector<CMFCToolBarButton*>& SideButtons(CMFCToolBar* pThis)
{
    return g_toolBarStates[pThis].buttons;
}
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

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarMenuButtonsButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCCustomizeButton__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarComboBoxButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    void* pThis, CDC* pDC, const RECT* pRect, CMFCToolBarImages* pImages,
    int bHorz, int bCustomizeMode, int bHighlight, int bDrawBorder, int bGrayDisabledButtons);
extern "C" std::int32_t impl__m_bAltCustomizeMode_CMFCToolBar__1HA;
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCDropDownFrame__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__Serialize_CBasePane__UEAAXAEAVCArchive___Z(CBasePane* pThis, CArchive& ar);
extern "C" void MS_ABI impl__RemoveAllButtons_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis);
extern "C" void MS_ABI impl__AdjustLocations_CMFCToolBar__MEAAXXZ(CMFCToolBar* pThis);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIChildWndEx__SAPEAUCRuntimeClass__XZ();

namespace {
constexpr int kGlobalDataInitGate       = 0x000;
constexpr int kGlobalDataTextHeightHorz = 0x2a8;
constexpr int kGlobalDataTextHeightVert = 0x2ac;

inline unsigned char* GlobalDataBytes() { return impl__afxGlobalData__3UAFX_GLOBAL_DATA__A; }
inline int GlobalDataInt(int off) { int v; std::memcpy(&v, GlobalDataBytes() + off, sizeof v); return v; }

inline void EnsureGlobalDataInitialized()
{
    if (GlobalDataInt(kGlobalDataInitGate) == 0) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(GlobalDataBytes());
        const int one = 1;
        std::memcpy(GlobalDataBytes() + kGlobalDataInitGate, &one, sizeof one);
    }
}
} // namespace

extern "C" void MS_ABI impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
                           const CWnd* pThis, CString* pString);
extern "C" int  MS_ABI impl__AfxLoadString__YAHIPEA_WI_Z(unsigned int nID, wchar_t* lpszBuf, unsigned int nMaxBuf);
extern "C" int  MS_ABI impl__AfxExtractSubString__YAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_WH_W_Z(
                           CString* pString, const wchar_t* lpszFullString, int iSubString, wchar_t chSep);
extern "C" int  MS_ABI impl__AfxMessageBox__YAHPEB_WII_Z(const wchar_t* lpszText, unsigned int nType, unsigned int nIDHelp);
extern "C" void* impl__m_hookMouseHelp_CMFCToolBar__1PEAUHHOOK____EA;
extern "C" void  MS_ABI impl__RecalcLayout_CPane__UEAAXXZ(CPane* pThis);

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
void SetNativeButtonState(CMFCToolBar& toolbar, int index, const CMFCToolBarButton& button);
CRect DropButtonRect(const CMFCToolBar& toolbar, const CMFCToolBarButton& button, int index);
void DeleteToolbarCopies(CObList& list);
void TakeButton(CMFCToolBar& toolbar, int index);
bool DrawsItself(const CMFCToolBar* bar);
CMFCToolBarButton* CopyButton(const CMFCToolBarButton& source);

void SetDropSourceDeleteOnDrop(BOOL value) {
    impl__m_DropSource_CMFCToolBar__1VCMFCToolBarDropSource__A.m_bDeleteOnDrop = value;
}

CMFCToolBar* g_pTrackedToolBar = nullptr;

constexpr int kGlobalDataCursorStretch = 0x158;
constexpr int kGlobalDataFontTooltip   = 0x1b0;
inline void* GlobalDataPtr(int off) { void* v; std::memcpy(&v, GlobalDataBytes() + off, sizeof v); return v; }

inline int GlobalDataTextHeight(bool bHorz)
{
    return GlobalDataInt(bHorz ? kGlobalDataTextHeightHorz : kGlobalDataTextHeightVert);
}

}  // namespace

class CMFCCaptionBar;
extern "C" UINT impl__AFX_WM_RESETRPROMPT__3IA;
extern "C" void MS_ABI impl__AdjustSizeImmediate_CPane__UEAAXH_Z(CPane* pThis, int bRecalcLayout);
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
extern "C" void MS_ABI impl__GetInvalidateItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z(const CMFCToolBar* pThis, int nIndex, RECT* lpRect);
extern "C" CMFCToolBarButton* MS_ABI impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(CMFCToolBar* pThis, int iButton);
extern "C" CMFCToolBarMenuButton* MS_ABI impl__GetDroppedDownMenu_CMFCToolBar__QEBAPEAVCMFCToolBarMenuButton__PEAH_Z(const CMFCToolBar* toolbar, int* index);
extern "C" CSize* MS_ABI impl__StretchPane_CMFCToolBar__UEAA_AVCSize__HH_Z(CMFCToolBar* pThis, CSize* pRet, int length, BOOL vertical);
extern "C" void MS_ABI impl__UpdateImagesColor_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis);
extern "C" void MS_ABI impl__OnGlobalFontsChanged_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis);
extern "C" __int64 MS_ABI impl__OnPromptReset_CMFCToolBar__IEAA_J_K_J_Z(CMFCToolBar* pThis, unsigned __int64 wParam, __int64 lParam);
extern "C" int MS_ABI impl__LoadToolBar_CMFCToolBar__UEAAHIIIHIII_Z(CMFCToolBar*, UINT, UINT, UINT, BOOL, UINT, UINT, UINT);
extern "C" void MS_ABI impl__OnAfterFloat_CPane__UEAAXXZ(CPane* pThis);
extern "C" void MS_ABI impl__OnBeforeChangeParent_CPane__UEAAXPEAVCWnd__H_Z(CPane* pThis, CWnd* pWndNewParent, int bDelay);
extern "C" void MS_ABI impl__OnCancelMode_CPane__IEAAXXZ(CPane* pThis);
extern "C" int MS_ABI impl__IsTabbed_CPane__UEBAHXZ(const CPane* pThis);
extern "C" void MS_ABI impl__OnSettingChange_CBasePane__IEAAXIPEB_W_Z(CBasePane* pThis, unsigned int nFlags, const wchar_t* lpszSection);
extern "C" void MS_ABI impl__OnSize_CBasePane__IEAAXIHH_Z(CBasePane* pThis, unsigned int nType, int cx, int cy);
extern "C" int MS_ABI impl__PreTranslateMessage_CBasePane__UEAAHPEAUtagMSG___Z(CBasePane* pThis, MSG* pMsg);
extern "C" void MS_ABI impl__SizeToContent_CPaneFrameWnd__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__UpdateFonts_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__UpdateSysColors_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__ShowToolBar_CMFCToolBarsCustomizeDialog__IEAAXPEAVCMFCToolBar__H_Z(void* pThis, void* pToolBar, int bShow);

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

BOOL VisualManagerRoundsToolbar(CMFCToolBar& bar) {
    auto* manager = CurrentVisualManager();
    return manager && manager->IsToolbarRoundShape(&bar);
}

void UpdateVisualManagerColors() {
    if (auto* manager = CurrentVisualManager()) manager->OnUpdateSystemColors();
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

extern "C" void  MS_ABI impl__UpdateVirtualRect_CPane__QEAAXXZ(CPane* pThis);
extern "C" void  MS_ABI impl__ArrangePanes_CDockingPanesRow__UEAAXPEAVCPane___Z(void* pRow, CPane* pInitialBar);
extern "C" CFrameWnd* MS_ABI impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(const CWnd* pWnd);
extern "C" void* MS_ABI impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(void* pThis, int bAdmin, int bReadOnly);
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
extern "C" void MS_ABI impl__SetLargeIcons_CMFCToolBar__SAXH_Z(int bLargeIcons);
extern "C" unsigned char impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A[80];
extern "C" int MS_ABI impl__SmartUpdate_CMFCToolBar__MEAAHAEBVCObList___Z(CMFCToolBar* pThis, const CObList& lstButtons);
extern "C" int MS_ABI impl__LoadState_CPane__UEAAHPEB_WHI_Z(CPane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID);
extern "C" int MS_ABI impl__ResizeRow_CDockSite__QEAAHPEAVCDockingPanesRow__HH_Z(void* pThis, void* pRow, int nNewSize, int bAdjustLayout);
extern "C" void* impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA;
extern "C" std::int32_t impl__m_bIsRTL_CMFCToolBarImages__1HA;
extern "C" unsigned long MS_ABI impl__GetExStyle_CWnd__QEBAKXZ(const CWnd* pThis);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t* lpszName, const wchar_t* lpszType);
extern "C" _AFX_THREAD_STATE* MS_ABI impl__AfxGetThreadState__YAPEAV_AFX_THREAD_STATE__XZ();
extern "C" void MS_ABI impl__SetRoundedRgn_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis);
static_assert(offsetof(_AFX_THREAD_STATE, m_bNeedTerm) == 0x1dc, "layout");
extern "C" CSize* MS_ABI impl__CalcFixedLayout_CMFCToolBar__UEAA_AVCSize__HH_Z(
    CMFCToolBar* pThis, CSize* pRet, int bStretch, int bHorz);

extern "C" int   MS_ABI impl__GetDlgCtrlID_CWnd__QEBAHXZ(const CWnd* pThis);
extern "C" CWinApp* MS_ABI impl__AfxGetApp__YAPEAVCWinApp__XZ();
extern "C" int   MS_ABI impl__SaveState_CPane__UEAAHPEB_WHI_Z(CPane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID);
extern "C" void  MS_ABI impl__RecalcLayout_CFrameWnd__UEAAXH_Z(CFrameWnd* pThis, int bNotify);
extern "C" void* MS_ABI impl__SetWindowPos_CBasePane__UEAAPEAXPEBVCWnd__HHHHIPEAX_Z(
                            CBasePane* pThis, const CWnd* pWndInsertAfter, int x, int y, int cx, int cy, unsigned int nFlags, void* pExtra);
extern "C" void  MS_ABI impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget* pThis);
extern "C" void  MS_ABI impl__EndWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget* pThis);
extern "C" void* impl__m_pUserImages_CMFCToolBar__1PEAVCMFCToolBarImages__EA;
extern "C" CMFCToolBarImages impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A;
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

inline void GlobalDataSetInt(int off, int v) { std::memcpy(GlobalDataBytes() + off, &v, sizeof v); }

constexpr int kGlobalDataUnderlineShortcuts    = 0x27c;
constexpr int kGlobalDataSysUnderlineShortcuts = 0x280;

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

inline CString ToolBarParametersKey(const wchar_t* lpszProfileName)
{
    return SettingsPath(L"MFCToolBars", lpszProfileName) + L"MFCToolBarParameters";
}

inline SIZE ScaleLarge(SIZE size);
inline int ScaleLarge(long v)
{
    return static_cast<int>(v * impl__m_dblLargeImageRatio_CMFCToolBar__2NA + 0.5);
}

inline SIZE ScaleLarge(SIZE size) { return {ScaleLarge(size.cx), ScaleLarge(size.cy)}; }

// The buttons by the upper case character that selects them. Programs read this
// member with the inline CMap of the SDK, so its entries, hash function and
// allocation follow afxtempl.h.
struct PlexBlock {
    CPlex* next;
    void* Data() { return this + 1; }
};

class AcceleratorMap : public CObject {
public:
    CMFCToolBarButton* Find(UINT key) const {
        if (!buckets) return nullptr;
        for (auto* entry = buckets[Hash(key) % bucketCount]; entry; entry = entry->next)
            if (entry->key == key) return entry->button;
        return nullptr;
    }

    void Set(UINT key, CMFCToolBarButton* button) {
        if (!buckets) buckets = new Entry*[bucketCount]{};
        const UINT hash = Hash(key);
        Entry*& first = buckets[hash % bucketCount];
        for (auto* entry = first; entry; entry = entry->next) {
            if (entry->key != key) continue;
            entry->button = button;
            return;
        }
        if (!unused) Grow();
        Entry* entry = unused;
        unused = entry->next;
        *entry = {key, button, first, hash};
        first = entry;
        ++count;
    }

    void Clear() {
        delete[] buckets;
        if (blocks) impl__FreeDataChain_CPlex__QEAAXXZ(blocks);
        buckets = nullptr;
        blocks = nullptr;
        unused = nullptr;
        count = 0;
    }

private:
    struct Entry {
        UINT key;
        CMFCToolBarButton* button;
        Entry* next;
        UINT hash;
    };

    static UINT Hash(UINT key) {
        const long value = static_cast<long>(key);
        const long hash = 16807 * (value % 127773) - 2836 * (value / 127773);
        return static_cast<UINT>(hash < 0 ? hash + 2147483647 : hash);
    }

    void Grow() {
        auto* block = impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(&blocks, blockSize, sizeof(Entry));
        auto* entries = static_cast<Entry*>(reinterpret_cast<PlexBlock*>(block)->Data());
        for (INT_PTR i = 0; i < blockSize; ++i) {
            entries[i].next = unused;
            unused = &entries[i];
        }
    }

    Entry** buckets = nullptr;
    UINT bucketCount = 17;
    INT_PTR count = 0;
    Entry* unused = nullptr;
    CPlex* blocks = nullptr;
    INT_PTR blockSize = 10;
};
static_assert(sizeof(AcceleratorMap) == sizeof(CMFCToolBar::m_AccelKeys));

AcceleratorMap& Accelerators(CMFCToolBar& bar) { return reinterpret_cast<AcceleratorMap&>(bar.m_AccelKeys); }

using CommandList = CList<UINT, UINT>;

void CopyCommands(CommandList& target, const void* source) {
    if (!source) AfxThrowInvalidArgException();
    if (&target == source) return;
    target.RemoveAll();
    const auto& commands = *static_cast<const CommandList*>(source);
    for (auto pos = commands.GetHeadPosition(); pos.pNode;) target.AddTail(commands.GetNext(pos));
}

// Windows knows the upper case of all letters, not only of the Latin ones.
UINT AcceleratorKey(wchar_t character) {
    return static_cast<UINT>(reinterpret_cast<UINT_PTR>(::CharUpperW(reinterpret_cast<LPWSTR>(static_cast<UINT_PTR>(character)))));
}

bool IsRealCommand(UINT id) { return id && id != UINT(-1); }
} // namespace

#include "openmfc/afxmfc.h"
#include "detail/MessageMapEntries.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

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
extern "C" CommandList impl__m_lstBasicCommands_CMFCToolBar__1V__CList_II__A;
extern "C" CommandList impl__m_lstUnpermittedCommands_CMFCToolBar__1V__CList_II__A;
extern "C" BOOL MS_ABI impl__IsFrequentlyUsedCmd_CMFCCmdUsageCount__QEBAHI_Z(
    const openmfc::detail::CommandUsageCount*, UINT);

// Symbol: ?IsCommandRarelyUsed@CMFCToolBar@@SAHI@Z
extern "C" int MS_ABI impl__IsCommandRarelyUsed_CMFCToolBar__SAHI_Z(unsigned int nCmdID) {
    const auto& basic = impl__m_lstBasicCommands_CMFCToolBar__1V__CList_II__A;
    if (basic.IsEmpty() || !openmfc::detail::CommandUsageCount::Trackable(nCmdID)) return FALSE;
    if (nCmdID == 0x427c || nCmdID == 0x427d || nCmdID == 0x4280 || basic.Find(nCmdID).pNode)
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
extern "C" CMFCToolBarImages impl__m_ColdImages_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" CMFCToolBarImages impl__m_DisabledImages_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" CMFCToolBarImages impl__m_LargeImages_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" CMFCToolBarImages impl__m_LargeColdImages_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" CMFCToolBarImages impl__m_LargeDisabledImages_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" CMFCToolBarImages impl__m_MenuImages_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" CMFCToolBarImages impl__m_DisabledMenuImages_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" UINT impl__AFX_WM_RESETTOOLBAR__3IA;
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
    if (bLocked && info.m_uiMenuDisabledResID)
        return pThis->m_MenuImagesLocked.Load(info.m_uiMenuResID, nullptr, TRUE);
    return load(info.m_uiMenuDisabledResID, pThis->m_DisabledMenuImagesLocked,
                impl__m_DisabledMenuImages_CMFCToolBar__1VCMFCToolBarImages__A);
}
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
namespace {
struct ParameterOption {
    const wchar_t* name;
    BOOL* value;
};

const std::array<ParameterOption, 5>& ParameterOptions() {
    static const std::array<ParameterOption, 5> options{{
        {L"Tooltips", &impl__m_bShowTooltips_CMFCToolBar__1HA},
        {L"ShortcutKeys", &impl__m_bShowShortcutKeys_CMFCToolBar__1HA},
        {L"RecentlyUsedMenus", &impl__m_bRecentlyUsedMenus_CMFCMenuBar__1HA},
        {L"MenuShadows", &impl__m_bMenuShadows_CMFCMenuBar__1HA},
        {L"ShowAllMenusAfterDelay", &impl__m_bShowAllMenusDelay_CMFCMenuBar__1HA},
    }};
    return options;
}

CObject& UsageCounter() {
    return *reinterpret_cast<openmfc::detail::CommandUsageCount*>(impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A);
}
}

// Symbol: ?LoadLargeIconsState@CMFCToolBar@@SAHPEB_W@Z
extern "C" int MS_ABI impl__LoadLargeIconsState_CMFCToolBar__SAHPEB_W_Z(
    const wchar_t* lpszProfileName)
{
    SettingsStoreSP sp;
    auto* store = static_cast<CSettingsStore*>(sp.Create(FALSE, TRUE));
    return store && store->Open(ToolBarParametersKey(lpszProfileName)) &&
           store->Read(L"LargeIcons", impl__m_bLargeIcons_CMFCToolBar__1HA);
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
// Symbol: ?LoadParameters@CMFCToolBar@@SAHPEB_W@Z
extern "C" int MS_ABI impl__LoadParameters_CMFCToolBar__SAHPEB_W_Z(
    const wchar_t* lpszProfileName)
{
    SettingsStoreSP sp;
    auto* store = static_cast<CSettingsStore*>(sp.Create(FALSE, TRUE));
    if (!store || !store->Open(ToolBarParametersKey(lpszProfileName))) return FALSE;

    for (const auto& option : ParameterOptions()) store->Read(option.name, *option.value);
    int animation = 0;
    if (store->Read(L"MenuAnimation", animation)) impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A = animation;
    BOOL large = FALSE;
    if (store->Read(L"LargeIcons", large)) impl__SetLargeIcons_CMFCToolBar__SAXH_Z(large);
    store->Read(L"CommandsUsage", UsageCounter());
    return TRUE;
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
    if (!pThis->SetButtons(commands.data(), header[3], TRUE)) {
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

    const bool active = pThis->m_iButtonCapture >= 0 || pThis->m_iHighlighted >= 0;
    pThis->m_iButtonCapture = -1;
    pThis->m_iHighlighted = -1;
    if (active) ChangeHotButton(*pThis, -1);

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
        // The pane sizing above does not reach the buttons.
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
extern "C" void MS_ABI impl__OnLButtonDown_CPane__IEAAXIVCPoint___Z(CPane*, UINT, CPoint);
extern "C" void MS_ABI impl__OnLButtonUp_CPane__IEAAXIVCPoint___Z(CPane*, UINT, CPoint);
extern "C" void MS_ABI impl__OnMouseMove_CPane__IEAAXIVCPoint___Z(CPane*, UINT, CPoint);
extern "C" void MS_ABI impl__OnMouseLeave_CMFCToolBar__IEAAXXZ(CMFCToolBar*);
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

bool DrawsItself(const CMFCToolBar* bar) { return SelfDrawnBars().count(bar) != 0; }

bool NeedsCommonControl(const CMFCToolBar& bar) {
    if (CommonControlBars().count(&bar)) return true;
    for (auto* type = bar.GetRuntimeClass(); type; type = type->m_pfnGetBaseClass ? type->m_pfnGetBaseClass() : nullptr)
        for (const char* name : {"CMFCOutlookBarPane", "CMFCOutlookBarToolBar",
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
    if ((bar->m_dwStyle & CBRS_GRIPPER) && bar->m_pParentDockBar && !IsFloatingToolbar(*bar)) {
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
void MS_ABI BarButtonDown(CMFCToolBar* bar, UINT flags, CPoint point);
void PressBarButton(CMFCToolBar& bar, UINT flags, CPoint point);
void ReleaseBarButton(CMFCToolBar& bar, UINT flags, CPoint point);
void MS_ABI BarButtonUp(CMFCToolBar* bar, UINT flags, CPoint point);
void MS_ABI BarDoubleClick(CMFCToolBar* bar, UINT flags, CPoint point);
void MS_ABI BarCancelMode(CMFCToolBar* bar);
void MS_ABI BarSize(CMFCToolBar* bar, UINT type, int cx, int cy);
}

constexpr UINT kHelpHitTest = 0x0366;   // WM_HELPHITTEST

extern "C" int MS_ABI impl__OnCreate_CMFCToolBar__IEAAHPEAUtagCREATESTRUCTW___Z(CMFCToolBar*, LPCREATESTRUCTW);
extern "C" void MS_ABI impl__OnDestroy_CMFCToolBar__IEAAXXZ(CMFCToolBar*);
extern "C" void MS_ABI impl__OnKillFocus_CMFCToolBar__IEAAXPEAVCWnd___Z(CMFCToolBar*, CWnd*);
extern "C" __int64 MS_ABI impl__OnHelpHitTest_CMFCToolBar__IEAA_J_K_J_Z(CMFCToolBar*, unsigned __int64, __int64);
extern "C" __int64 MS_ABI impl__OnGetButtonCount_CMFCToolBar__IEAA_J_K_J_Z(CMFCToolBar*, unsigned __int64, __int64);
extern "C" __int64 MS_ABI impl__OnGetButton_CMFCToolBar__IEAA_J_K_J_Z(CMFCToolBar*, unsigned __int64, __int64);
extern "C" __int64 MS_ABI impl__OnGetItemRect_CMFCToolBar__IEAA_J_K_J_Z(CMFCToolBar*, unsigned __int64, __int64);
extern "C" __int64 MS_ABI impl__OnGetButtonText_CMFCToolBar__IEAA_J_K_J_Z(CMFCToolBar*, unsigned __int64, __int64);
extern "C" void MS_ABI impl__OnSysColorChange_CMFCToolBar__IEAAXXZ(CMFCToolBar*);
extern "C" void MS_ABI impl__OnWindowPosChanging_CMFCToolBar__IEAAXPEAUtagWINDOWPOS___Z(CMFCToolBar*, WINDOWPOS*);
extern "C" void MS_ABI impl__OnWindowPosChanged_CMFCToolBar__IEAAXPEAUtagWINDOWPOS___Z(CMFCToolBar*, WINDOWPOS*);
namespace {

void MS_ABI BarKillFocus(CMFCToolBar* bar, CWnd* next) {
    OwnOrDefault(bar, &impl__OnKillFocus_CMFCToolBar__IEAAXPEAVCWnd___Z, next);
}

void MS_ABI BarColorChange(CMFCToolBar* bar) { OwnOrDefault(bar, &impl__OnSysColorChange_CMFCToolBar__IEAAXXZ); }
void MS_ABI BarPositionChanging(CMFCToolBar* bar, WINDOWPOS* position) {
    OwnOrDefault(bar, &impl__OnWindowPosChanging_CMFCToolBar__IEAAXPEAUtagWINDOWPOS___Z, position);
}
void MS_ABI BarPositionChanged(CMFCToolBar* bar, WINDOWPOS* position) {
    OwnOrDefault(bar, &impl__OnWindowPosChanged_CMFCToolBar__IEAAXPEAUtagWINDOWPOS___Z, position);
}

// The messages a toolbar shares with the common control.
template<auto Handler>
LRESULT MS_ABI ControlMessage(CMFCToolBar* bar, WPARAM wp, LPARAM lp) {
    return DrawsItself(bar) ? Handler(bar, wp, lp) : impl__Default_CWnd__IEAA_JXZ(bar);
}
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
    TOOLBAR_HANDLER(WM_CREATE, AfxSig_i_v_s, impl__OnCreate_CMFCToolBar__IEAAHPEAUtagCREATESTRUCTW___Z)
    TOOLBAR_HANDLER(WM_DESTROY, AfxSig_v_v_v, impl__OnDestroy_CMFCToolBar__IEAAXXZ)
    TOOLBAR_HANDLER(WM_KILLFOCUS, AfxSig_v_W_v, BarKillFocus)
    TOOLBAR_HANDLER(kHelpHitTest, AfxSig_l_w_l, impl__OnHelpHitTest_CMFCToolBar__IEAA_J_K_J_Z)
    TOOLBAR_HANDLER(WM_SYSCOLORCHANGE, AfxSig_v_v_v, BarColorChange)
    TOOLBAR_HANDLER(WM_WINDOWPOSCHANGING, AfxSig_v_v_WINDOWPOS, BarPositionChanging)
    TOOLBAR_HANDLER(WM_WINDOWPOSCHANGED, AfxSig_v_v_WINDOWPOS, BarPositionChanged)
    TOOLBAR_HANDLER(TB_BUTTONCOUNT, AfxSig_l_w_l, ControlMessage<&impl__OnGetButtonCount_CMFCToolBar__IEAA_J_K_J_Z>)
    TOOLBAR_HANDLER(TB_GETBUTTON, AfxSig_l_w_l, ControlMessage<&impl__OnGetButton_CMFCToolBar__IEAA_J_K_J_Z>)
    TOOLBAR_HANDLER(TB_GETITEMRECT, AfxSig_l_w_l, ControlMessage<&impl__OnGetItemRect_CMFCToolBar__IEAA_J_K_J_Z>)
    TOOLBAR_HANDLER(TB_GETBUTTONTEXTW, AfxSig_l_w_l, ControlMessage<&impl__OnGetButtonText_CMFCToolBar__IEAA_J_K_J_Z>)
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
void AttachToolbarServices(CMFCToolBar& toolbar) {
    if (!toolbar.m_bNoDropTarget && impl__AfxGetThreadState__YAPEAV_AFX_THREAD_STATE__XZ()->m_bNeedTerm)
        toolbar.m_DropTarget.Register(&toolbar);
    if (!toolbar.m_pToolTip) CTooltipManager::CreateToolTip(toolbar.m_pToolTip, &toolbar, 2);
    RegisterToolbar(&toolbar);
}
}

// Symbol: ?OnCreate@CMFCToolBar@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCToolBar__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMFCToolBar* pThis, LPCREATESTRUCTW lpCreateStruct)
{
    (void)lpCreateStruct;
    if (!pThis || impl__Default_CWnd__IEAA_JXZ(pThis) == -1) return -1;

    if (!pThis->m_penDrag.GetSafeHandle())
        pThis->m_penDrag.Attach(::CreatePen(PS_SOLID, 1, ::GetSysColor(COLOR_BTNTEXT)));
    AttachToolbarServices(*pThis);
    if (auto* frame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis))
        impl__m_bIsRTL_CMFCToolBarImages__1HA = impl__GetExStyle_CWnd__QEBAKXZ(frame) & WS_EX_LAYOUTRTL;
    pThis->m_bRoundShape = VisualManagerRoundsToolbar(*pThis);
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
// Symbol: ?OnCustomizeMode@CMFCToolBar@@MEAAXH@Z
extern "C" void MS_ABI impl__OnCustomizeMode_CMFCToolBar__MEAAXH_Z(CMFCToolBar* pThis, int bCustomize)
{
    if (!pThis) return;
    pThis->m_iSelected = pThis->m_iButtonCapture = pThis->m_iHighlighted = -1;
    for (int i = 0; i < pThis->GetCount(); ++i) {
        auto* button = pThis->GetButton(i);
        if (!button) continue;
        button->OnCancelMode();
        EnableToolbarButtonControl(*button, !bCustomize);
    }
}
extern "C" void MS_ABI impl__OnDestroy_CPane__IEAAXXZ(CPane*);
// Symbol: ?OnDestroy@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;
    UnregisterToolbar(pThis);
    pThis->m_DropTarget.Revoke();
    CTooltipManager::DeleteToolTip(pThis->m_pToolTip);
    if (impl__m_pLastHookedToolbar_CMFCToolBar__1PEAV1_EA == pThis) {
        impl__m_pLastHookedToolbar_CMFCToolBar__1PEAV1_EA = nullptr;
    }
    impl__OnDestroy_CPane__IEAAXXZ(pThis);
}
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
// Symbol: ?RebuildAccelerationKeys@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__RebuildAccelerationKeys_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;
    auto& keys = Accelerators(*pThis);
    keys.Clear();
    for (int i = 0; i < pThis->GetCount(); ++i) {
        auto* button = pThis->GetButton(i);
        if (!button || !button->m_bText) continue;
        const int key = button->m_strText.Find(L'&') + 1;
        if (key > 0 && key < button->m_strText.GetLength())
            keys.Set(AcceleratorKey(button->m_strText[key]), button);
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
// Symbol: ?RedrawUnderlines@CMFCToolBar@@SAXXZ
extern "C" void MS_ABI impl__RedrawUnderlines_CMFCToolBar__SAXXZ()
{
    for (auto* bar : SnapshotToolBars())
        if (IsLiveToolbar(bar)) bar->RedrawWindow(nullptr, nullptr, 0x505);
}
// Symbol: ?RemoveAllButtons@CMFCToolBar@@UEAAXXZ
extern "C" void MS_ABI impl__RemoveAllButtons_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;
    if (pThis->m_bStretchButton) EndToolbarStretch(*pThis);
    Accelerators(*pThis).Clear();
    pThis->m_pDragButton = nullptr;
    pThis->m_iSelected = pThis->m_iButtonCapture = pThis->m_iHighlighted = -1;
    auto& buttons = SideButtons(pThis);
    while (!buttons.empty()) {
        auto* button = buttons.front();
        TakeButton(*pThis, 0);
        if (!button) continue;
        if (button == pThis->m_pCustomizeBtn) pThis->m_pCustomizeBtn = nullptr;
        button->OnCancelMode();
        DeleteSideButton(pThis, button);
    }
    pThis->m_pCustomizeBtn = nullptr;
    g_toolBarStates[pThis].customizeButton.reset();
    if (pThis->m_hWnd && !DrawsItself(pThis)) RestoreNativeToolbarButtons(*pThis);
}

namespace {
bool IsSeparator(const CMFCToolBarButton* button) { return button && (button->m_nStyle & kTbbsSeparator); }

bool BelongsToLibrary(const void* address) {
    const auto* image = reinterpret_cast<const BYTE*>(&__ImageBase);
    const auto* header = reinterpret_cast<const IMAGE_NT_HEADERS*>(image + __ImageBase.e_lfanew);
    return address >= image && address < image + header->OptionalHeader.SizeOfImage;
}

// A copy of the same class. The buttons with an own control also copy the state of it.
CMFCToolBarButton* CopyButton(const CMFCToolBarButton& source) {
    auto* type = source.GetRuntimeClass();
    if (!type->m_pfnCreateObject || (BelongsToLibrary(type) && (IsEmbeddedToolbarControl(source) ||
            source.IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton)))))
        return CloneToolBarButton(source);
    auto* copy = static_cast<CMFCToolBarButton*>(type->m_pfnCreateObject());
    if (copy) copy->CopyFrom(source);
    return copy;
}

// Removes the entry only. The button stays alive.
void TakeButton(CMFCToolBar& toolbar, int index) {
    auto& buttons = SideButtons(&toolbar);
    buttons.erase(buttons.begin() + index);
    const auto pos = toolbar.m_Buttons.FindIndex(index);
    if (pos != nullptr) toolbar.m_Buttons.RemoveAt(pos);
}

void DropButton(CMFCToolBar& toolbar, int index) {
    auto* button = toolbar.GetButton(index);
    TakeButton(toolbar, index);
    DeleteSideButton(&toolbar, button);
}
}
// Symbol: ?RemoveButton@CMFCToolBar@@UEAAHH@Z
extern "C" int MS_ABI impl__RemoveButton_CMFCToolBar__UEAAHH_Z(CMFCToolBar* pThis, int iIndex)
{
    auto* button = pThis ? pThis->GetButton(iIndex) : nullptr;
    if (!button || button == pThis->m_pCustomizeBtn) return FALSE;

    if (pThis->m_bStretchButton && pThis->m_pDragButton == button) EndToolbarStretch(*pThis);
    if (pThis->m_pDragButton == button) pThis->m_pDragButton = nullptr;
    button->OnCancelMode();
    TakeButton(*pThis, iIndex);
    const auto follow = [iIndex](int& index) {
        if (index < iIndex) return false;
        index = index == iIndex ? -1 : index - 1;
        return true;
    };
    follow(pThis->m_iSelected);
    follow(pThis->m_iButtonCapture);
    if (follow(pThis->m_iHighlighted)) pThis->OnChangeHot(pThis->m_iHighlighted);
    DeleteSideButton(pThis, button);

    // No separator stays at the end or next to another one.
    int last = pThis->GetCount() - (pThis->m_pCustomizeBtn ? 2 : 1);
    while (last > 0 && IsSeparator(pThis->GetButton(last))) DropButton(*pThis, last--);
    if (iIndex > 0 && IsSeparator(pThis->GetButton(iIndex - 1)) && IsSeparator(pThis->GetButton(iIndex)))
        pThis->RemoveButton(iIndex);

    impl__RebuildAccelerationKeys_CMFCToolBar__IEAAXXZ(pThis);
    if (pThis->m_hWnd && !DrawsItself(pThis)) RestoreNativeToolbarButtons(*pThis);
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
// Symbol: ?RemoveStateFromRegistry@CMFCToolBar@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__RemoveStateFromRegistry_CMFCToolBar__UEAAHPEB_WHI_Z(
    CMFCToolBar* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID)
{
    if (!pThis) return FALSE;
    if (nIndex == -1) nIndex = impl__GetDlgCtrlID_CWnd__QEBAHXZ(pThis);
    SettingsStoreSP sp;
    auto* store = static_cast<CSettingsStore*>(sp.Create(FALSE, FALSE));
    return store && store->DeleteKey(ToolbarSettingsKey(lpszProfileName, nIndex, uiID));
}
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
namespace {
using ImageLists = std::array<CMFCToolBarImages*, 8>;   // the large ones come last

const ImageLists& SharedImageLists() {
    static const ImageLists lists{
        &impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A, &impl__m_ColdImages_CMFCToolBar__1VCMFCToolBarImages__A,
        &impl__m_DisabledImages_CMFCToolBar__1VCMFCToolBarImages__A, &impl__m_MenuImages_CMFCToolBar__1VCMFCToolBarImages__A,
        &impl__m_DisabledMenuImages_CMFCToolBar__1VCMFCToolBarImages__A, &impl__m_LargeImages_CMFCToolBar__1VCMFCToolBarImages__A,
        &impl__m_LargeColdImages_CMFCToolBar__1VCMFCToolBarImages__A, &impl__m_LargeDisabledImages_CMFCToolBar__1VCMFCToolBarImages__A};
    return lists;
}

ImageLists LockedImageLists(CMFCToolBar& bar) {
    return {&bar.m_ImagesLocked, &bar.m_ColdImagesLocked, &bar.m_DisabledImagesLocked, &bar.m_MenuImagesLocked,
            &bar.m_DisabledMenuImagesLocked, &bar.m_LargeImagesLocked, &bar.m_LargeColdImagesLocked,
            &bar.m_LargeDisabledImagesLocked};
}

void SetImageSizes(const ImageLists& lists, SIZE image) {
    constexpr size_t firstLarge = 5;
    for (size_t i = 0; i < lists.size(); ++i) lists[i]->SetImageSize(i < firstLarge ? image : ScaleLarge(image), TRUE);
}

// The sizes in use follow the large icon mode.
void UpdateSharedSizes() {
    const auto& button = impl__m_sizeButton_CMFCToolBar__1VCSize__A;
    const auto& image = impl__m_sizeImage_CMFCToolBar__1VCSize__A;
    const bool large = impl__m_bLargeIcons_CMFCToolBar__1HA != 0;
    impl__m_sizeCurButton_CMFCToolBar__1VCSize__A = large ? StaticCSize{ScaleLarge(button.cx), ScaleLarge(button.cy)} : button;
    impl__m_sizeCurImage_CMFCToolBar__1VCSize__A = large ? StaticCSize{ScaleLarge(image.cx), ScaleLarge(image.cy)} : image;
}

void UpdateLockedSizes(CMFCToolBar& bar) {
    const bool large = impl__m_bLargeIcons_CMFCToolBar__1HA != 0;
    bar.m_sizeCurButtonLocked = large ? CSize(ScaleLarge(SIZE{bar.m_sizeButtonLocked.cx, bar.m_sizeButtonLocked.cy})) : bar.m_sizeButtonLocked;
    bar.m_sizeCurImageLocked = large ? CSize(ScaleLarge(SIZE{bar.m_sizeImageLocked.cx, bar.m_sizeImageLocked.cy})) : bar.m_sizeImageLocked;
}

// The sizes a common control is told.
void UpdateControlSizes(CMFCToolBar& bar) {
    auto& state = g_toolBarStates[&bar];
    state.buttonSize = bar.GetButtonSize();
    if (bar.m_bLocked) state.imageSize = bar.m_bLargeIconsAreEnbaled ? bar.m_sizeCurImageLocked : bar.m_sizeImageLocked;
    else {
        const auto& image = bar.m_bLargeIconsAreEnbaled ? impl__m_sizeCurImage_CMFCToolBar__1VCSize__A
                                                        : impl__m_sizeImage_CMFCToolBar__1VCSize__A;
        state.imageSize = CSize(image.cx, image.cy);
    }
}
}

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
// Symbol: ?SetSiblingToolBar@CMFCToolBar@@QEAAXPEAV1@@Z
extern "C" void MS_ABI impl__SetSiblingToolBar_CMFCToolBar__QEAAXPEAV1__Z(
    CMFCToolBar* pThis, CMFCToolBar* pSibling)
{
    if (!pThis || !pSibling) return;
    pThis->m_pBrotherToolBar = pSibling;
    pThis->m_bHasBrother = TRUE;
    pThis->m_bElderBrother = TRUE;
    pSibling->m_pBrotherToolBar = pThis;
    pSibling->m_bHasBrother = TRUE;
    pSibling->m_bElderBrother = FALSE;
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
    // The place beside the other toolbar is given up, too.
    CRect rect;
    lower->GetWindowRect(rect);
    ::MapWindowPoints(nullptr, site->m_hWnd, reinterpret_cast<POINT*>(static_cast<RECT*>(rect)), 2);
    (ToolbarIsHorizontal(*lower) ? rect.left : rect.top) = 0;
    ::SetWindowPos(lower->m_hWnd, nullptr, rect.left, rect.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    impl__UpdateVirtualRect_CPane__QEAAXXZ(lower);
    RelayoutBarOwner(*pThis);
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
namespace {
// The ID under which the texts of a command are stored. The system commands and
// the windows of the MDI menu have ranges of their own.
UINT ResourceOfCommand(UINT id) {
    constexpr UINT firstSystemCommand = 0xf000, lastSystemCommand = 0xf1ef, firstMdiChild = 0xff00;
    constexpr UINT systemTexts = 0xef00, mdiChildText = 0xef1f;
    if (id >= firstSystemCommand && id <= lastSystemCommand) return systemTexts + ((id - firstSystemCommand) >> 4);
    return id >= firstMdiChild ? mdiChildText : id;
}
}

// Symbol: ?ShowCommandMessageString@CMFCToolBar@@MEAAXI@Z
extern "C" void MS_ABI impl__ShowCommandMessageString_CMFCToolBar__MEAAXI_Z(
    CMFCToolBar* pThis, unsigned int nID) {
    if (!pThis || impl__m_hookMouseHelp_CMFCToolBar__1PEAUHHOOK____EA) return;
    HWND owner = pThis->m_hWndOwner ? pThis->m_hWndOwner : ::GetParent(pThis->m_hWnd);
    if (!owner) return;
    constexpr UINT separator = UINT(-20), idleMessage = 0xe001;   // AFX_IDS_IDLEMESSAGE
    const UINT prompt = nID == UINT(-1) || nID == separator ? idleMessage : ResourceOfCommand(nID);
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
    auto* button = Accelerators(*pThis).Find(CKeyboardManager::TranslateCharToUpper(nChar));
    if (!button) return FALSE;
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
// Symbol: ?UpdateImagesColor@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateImagesColor_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;
    for (auto* images : pThis->m_bLocked ? LockedImageLists(*pThis) : SharedImageLists()) images->OnSysColorChange();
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

// Symbol: ?accDoDefaultAction@CMFCToolBar@@MEAAJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accDoDefaultAction_CMFCToolBar__MEAAJUtagVARIANT___Z(
    CMFCToolBar* pThis, VARIANT varChild)
{
    if (varChild.vt != VT_I4) return E_INVALIDARG;
    auto* button = impl__AccGetButtonByChildId_CMFCToolBar__IEAAPEAVCMFCToolBarButton__J_Z(pThis, varChild.lVal);
    if (!button) return S_OK;
    if (!IsRealCommand(button->m_nID)) button->OnClick(pThis, FALSE);
    else if (!button->OnClickUp()) ::SendMessageW(ToolbarOwner(*pThis), WM_COMMAND, button->m_nID, 0);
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
// Symbol: ?EnableLargeIcons@CMFCToolBar@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableLargeIcons_CMFCToolBar__QEAAXH_Z(
    CMFCToolBar* pThis, int bEnable)
{
    if (!pThis) return;
    pThis->m_bLargeIconsAreEnbaled = bEnable;
}
// Symbol: ?EnableTextLabels@CMFCToolBar@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableTextLabels_CMFCToolBar__QEAAXH_Z(
    CMFCToolBar* pThis, int bEnable)
{
    if (!pThis) return;
    if (pThis->m_bMenuMode) return;
    pThis->m_bTextLabels = bEnable;
    pThis->AdjustLayout();
}
// Symbol: ?GetHighlightedButton@CMFCToolBar@@QEBAPEAVCMFCToolBarButton@@XZ
extern "C" CMFCToolBarButton* MS_ABI
impl__GetHighlightedButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__XZ(const CMFCToolBar* pThis)
{
    if (!pThis) return nullptr;
    const int iHighlighted = pThis->m_iHighlighted;
    if (iHighlighted < 0) return nullptr;
    return pThis->GetButton(iHighlighted);
}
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
// Symbol: ?IsOneRowWithSibling@CMFCToolBar@@QEAAHXZ
extern "C" int MS_ABI impl__IsOneRowWithSibling_CMFCToolBar__QEAAHXZ(CMFCToolBar* pThis)
{
    if (!pThis) return FALSE;
    const CMFCToolBar* pBrother = pThis->m_pBrotherToolBar;
    if (!pBrother) return FALSE;
    return pThis->m_pDockBarRow == pBrother->m_pDockBarRow ? TRUE : FALSE;
}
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

extern "C" int MS_ABI impl__OnClick_CMFCToolBarComboBoxButton__UEAAHPEAVCWnd__H_Z(CMFCToolBarComboBoxButton*, CWnd*, int);

extern "C" int MS_ABI impl__NotifyCommand_CMFCToolBarDateTimeCtrl__UEAAHH_Z(void*, int);
namespace {
constexpr UINT kToolbarPaintDisabled = UINT(TBSTATE_ENABLED) << 16;
void RestoreNativeToolbarButtons(CMFCToolBar& toolbar);

bool ToolbarIsHorizontal(const CMFCToolBar& toolbar) {
    constexpr DWORD alignmentMask = 0xf000;
    constexpr DWORD horizontalAlignment = 0xa000;
    const DWORD alignment = toolbar.GetCurrentAlignment() & alignmentMask;
    if (!alignment) return !DrawsItself(&toolbar);
    return (alignment & horizontalAlignment) != 0;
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

extern "C" void* MS_ABI impl___0CMFCControlBarImpl__QEAA_PEAVCPane___Z(void*, void*);

CMFCToolBar::CMFCToolBar()
    : m_bLocked(FALSE), m_bLargeIconsAreEnbaled(TRUE), m_bMasked(FALSE), m_bPermament(FALSE), m_bTextLabels(FALSE),
      m_bDrawTextLabels(FALSE), m_bResourceWasChanged(FALSE), m_bLeaveFocus(TRUE), m_bFloating(FALSE),
      m_bNoDropTarget(FALSE), m_bIsDragCopy(FALSE), m_bStretchButton(FALSE), m_bTracked(FALSE), m_bMenuMode(FALSE),
      m_bDisableControlsIfNoHandler(TRUE), m_bRouteCommandsViaFrame(TRUE), m_bDisableCustomize(FALSE),
      m_bShowHotBorder(TRUE), m_bGrayDisabledButtons(TRUE), m_bIgnoreSetText(FALSE), m_bQuickCustomize(FALSE),
      m_bHasBrother(FALSE), m_bElderBrother(FALSE), m_bAllowReflections(FALSE), m_bRoundShape(FALSE),
      m_bInUpdateShadow(FALSE), m_Impl{}, m_nMaxBtnHeight(0), m_iButtonCapture(-1), m_iHighlighted(-1), m_iSelected(-1),
      m_iHot(-1), m_nTooltipsCount(0), m_iDragIndex(-1), m_iImagesOffset(0), m_nMaxLen(0), m_iAccHotItem(-10),
      m_sizeButtonLocked(23, 22), m_sizeImageLocked(16, 15), m_sizeCurButtonLocked(23, 22), m_sizeCurImageLocked(16, 15),
      m_bDontScaleLocked(FALSE), m_sizeLast(0, 0), m_rectDrag(0, 0, 0, 0), m_rectTrack(0, 0, 0, 0), m_ptStartDrag(-1, -1),
      m_ptLastMouse(-1, -1), m_pWndLastCapture(nullptr), m_pToolTip(nullptr), m_pDragButton(nullptr),
      m_pBrotherToolBar(nullptr), m_pCustomizeBtn(nullptr), m_uiOriginalResID(0), m_hwndLastFocus(nullptr) {
    impl___0CMFCControlBarImpl__QEAA_PEAVCPane___Z(&m_Impl, this);
    new (m_AccelKeys) AcceleratorMap;
    m_cxLeftBorder = m_cxRightBorder = 6;
    m_cyTopBorder = m_cyBottomBorder = 1;
    g_toolBarStates[this];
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
    Accelerators(*this).Clear();
    auto& state = g_toolBarStates[this];
    for (auto* button : state.buttons)
        if (state.ownedButtons.count(button)) button->OnCancelMode();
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
    m_hWndOwner = pParentWnd->m_hWnd;
    m_pDockSite = reinterpret_cast<CDockSite*>(GetParentFrame());
    ::SendMessageW(m_hWnd, TB_BUTTONSTRUCTSIZE, sizeof(TBBUTTON), 0);
    // A derived class may handle WM_CREATE without the inherited function.
    AttachToolbarServices(*this);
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
    // The customize button outlives the others and stays the last one.
    auto& state = g_toolBarStates[this];
    std::unique_ptr<CMFCToolBarButton> customize;
    if (m_pCustomizeBtn && state.customizeButton.get() == m_pCustomizeBtn) {
        const int index = impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(this, m_pCustomizeBtn);
        if (index >= 0) TakeButton(*this, index);
        customize = std::move(state.customizeButton);
        m_pCustomizeBtn = nullptr;
    }
    RemoveAllButtons();
    DeleteToolbarCopies(m_OrigButtons);
    int image = m_iImagesOffset;
    auto& defaults = impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A;
    for (int i = 0; i < nIDCount; ++i) {
        const UINT id = lpIDArray ? lpIDArray[i] : 0;
        if (lpIDArray) {
            auto* original = new CMFCToolBarButton(id, -1);
            original->m_bImage = FALSE;
            m_OrigButtons.AddTail(original);
        }
        if (!id) {
            InsertSeparator(-1);
            continue;
        }
        const int index = bImages ? image++ : defaults.Lookup(id);
        if (index < 0) continue;
        if (bImages && !m_bLocked) defaults.Add(id, index);
        InsertButton(CMFCToolBarButton(id, index, nullptr, FALSE, m_bLocked), -1);
    }
    if (customize && InsertButton(customize.get(), -1) >= 0) {
        state.ownedButtons.erase(customize.get());
        m_pCustomizeBtn = customize.get();
        state.customizeButton = std::move(customize);
    }
    const HWND window = m_hWnd;
    if (!window || !lpIDArray) return TRUE;
    const CWnd* frame = m_pDockSite ? reinterpret_cast<CWnd*>(m_pDockSite) : impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(this);
    const HWND parent = frame ? frame->m_hWnd : ::GetParent(window);

    OnReset();
    ::SendMessageW(parent, impl__AFX_WM_RESETTOOLBAR__3IA, m_uiOriginalResID, 0);
    if (!::IsWindow(window)) return TRUE;
    DeleteToolbarCopies(m_OrigResetButtons);
    for (int i = 0; i < GetCount(); ++i) {
        const auto* item = GetButton(i);
        if (!item) continue;
        if (auto* copy = CopyButton(*item)) m_OrigResetButtons.AddTail(copy);
    }
    return TRUE;
}
int CMFCToolBar::ReplaceButton(UINT id, const CMFCToolBarButton& button, BOOL replaceAll) {
    int count = 0;
    for (int i = 0; i < GetCount(); ++i) {
        auto* old = GetButton(i);
        if (!old || old == m_pCustomizeBtn || old->m_nID != id) continue;
        if (m_pDragButton == old) {
            if (m_bStretchButton) EndToolbarStretch(*this);
            m_pDragButton = nullptr;
        }
        old->OnCancelMode();
        TakeButton(*this, i);
        const bool replaced = InsertButton(button, i) >= 0;
        DeleteSideButton(this, old);
        if (!replaced) break;
        ++count;
        if (!replaceAll) break;
    }
    if (count) impl__RebuildAccelerationKeys_CMFCToolBar__IEAAXXZ(this);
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
    impl__m_sizeButton_CMFCToolBar__1VCSize__A = {sizeButton.cx, sizeButton.cy};
    impl__m_sizeImage_CMFCToolBar__1VCSize__A = {sizeImage.cx, sizeImage.cy};
    UpdateSharedSizes();
    SetImageSizes(SharedImageLists(), sizeImage);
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
    m_dwControlBarStyle  = 1;
    m_dwEnabledAlignment = dwDockStyle;
}
namespace {
// A toolbar that is not docked spans its parent as soon as its thickness is wrong.
// Its position belongs to the program.
void FitToParent(CMFCToolBar& bar) {
    auto* parent = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(bar.m_hWnd)));
    if (!parent || parent->IsKindOf(impl__GetThisClass_CDockSite__SAPEAUCRuntimeClass__XZ()) ||
        parent->IsKindOf(impl__GetThisClass_CMFCReBar__SAPEAUCRuntimeClass__XZ()) ||
        parent->IsKindOf(RUNTIME_CLASS(CMiniFrameWnd))) return;
    // A menu bar is laid out during its creation, when it has no size yet.
    if (!bar.GetCount() && bar.IsKindOf(RUNTIME_CLASS(CMFCMenuBar))) return;
    const bool horizontal = ToolbarIsHorizontal(bar);
    const CSize size = bar.CalcFixedLayout(TRUE, horizontal);
    CRect window, client;
    bar.GetWindowRect(window);
    parent->GetClientRect(client);
    if (horizontal ? window.Height() == size.cy : window.Width() == size.cx) return;
    ::SetWindowPos(bar.m_hWnd, nullptr, 0, 0, horizontal ? client.Width() : size.cx, horizontal ? size.cy : client.Height(),
                   SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

// The band of a rebar can be as narrow as one button, but wants to show all of them.
void AdjustBand(CMFCToolBar& bar) {
    const HWND rebar = ::GetParent(bar.m_hWnd);
    const int count = static_cast<int>(::SendMessageW(rebar, RB_GETBANDCOUNT, 0, 0));
    for (int i = 0; i < count; ++i) {
        REBARBANDINFOW band{};
        band.cbSize = REBARBANDINFOW_V6_SIZE;
        band.fMask = RBBIM_CHILD | RBBIM_CHILDSIZE | RBBIM_IDEALSIZE;
        if (!::SendMessageW(rebar, RB_GETBANDINFOW, i, reinterpret_cast<LPARAM>(&band)) || band.hwndChild != bar.m_hWnd) continue;
        const DWORD alignment = static_cast<CBasePane*>(static_cast<CWnd*>(CWnd::FromHandlePermanent(rebar)))->GetCurrentAlignment();
        const CSize size = bar.CalcFixedLayout(FALSE, (alignment & CBRS_ORIENT_HORZ) != 0);
        band.fMask = RBBIM_CHILDSIZE | RBBIM_IDEALSIZE;
        band.cxMinChild = bar.GetButtonSize().cx;
        band.cyMinChild = size.cy;
        band.cxIdeal = size.cx;
        ::SendMessageW(rebar, RB_SETBANDINFOW, i, reinterpret_cast<LPARAM>(&band));
        return;
    }
}
}

void CMFCToolBar::AdjustLayout() {
    ToolBarState& state = g_toolBarStates[this];
    const int count = static_cast<int>(state.buttons.size());
    if (m_hWnd) {
        ::SendMessageW(m_hWnd, TB_SETBUTTONSIZE, 0, MAKELPARAM(state.buttonSize.cx, state.buttonSize.cy));
        ::SendMessageW(m_hWnd, TB_SETBITMAPSIZE, 0, MAKELPARAM(state.imageSize.cx, state.imageSize.cy));
        ::SendMessageW(m_hWnd, TB_AUTOSIZE, 0, 0);
        m_nMaxBtnHeight = CalcMaxButtonHeight();
        impl__RebuildAccelerationKeys_CMFCToolBar__IEAAXXZ(this);
        if (DrawsItself(this)) {
            if (!m_pDockBarRow) FitToParent(*this);
            AdjustLocations();
            if (ParentIsRebar(*this)) AdjustBand(*this);
            else if (m_pDockBarRow) RelayoutBarOwner(*this);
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
namespace {

}

// Symbol: ?m_lstBasicCommands@CMFCToolBar@@1V?$CList@II@@A
extern "C" CommandList impl__m_lstBasicCommands_CMFCToolBar__1V__CList_II__A{};

// Symbol: ?m_lstUnpermittedCommands@CMFCToolBar@@1V?$CList@II@@A
extern "C" CommandList impl__m_lstUnpermittedCommands_CMFCToolBar__1V__CList_II__A{};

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
// It has to be constructed before the first profile is saved.
// Symbol: ?m_UsageCount@CMFCToolBar@@1VCMFCCmdUsageCount@@A
extern "C" alignas(8) unsigned char impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A[80] = {};
namespace {
using openmfc::detail::CommandUsageCount;
struct ToolbarUsage {
    CommandUsageCount* value = new (impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A) CommandUsageCount;
    ~ToolbarUsage() { value->~CommandUsageCount(); }
} toolbarUsage;
}

extern "C" StaticCSize impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A;
extern "C" StaticCSize impl__m_sizeMenuImage_CMFCToolBar__1VCSize__A;

// Symbol: ?AccGetButtonByChildId@CMFCToolBar@@IEAAPEAVCMFCToolBarButton@@J@Z
extern "C" CMFCToolBarButton* MS_ABI impl__AccGetButtonByChildId_CMFCToolBar__IEAAPEAVCMFCToolBarButton__J_Z(
    CMFCToolBar* pThis, long lVal)
{
    for (int i = 0; pThis && lVal > 0 && i < pThis->GetCount(); ++i) {
        auto* button = pThis->GetButton(i);
        if (button && button->GetAccCount() > 0 && --lVal == 0) return button;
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

// Symbol: ?AddBasicCommand@CMFCToolBar@@SAXI@Z
extern "C" void MS_ABI impl__AddBasicCommand_CMFCToolBar__SAXI_Z(unsigned int uiCmd)
{
    auto& commands = impl__m_lstBasicCommands_CMFCToolBar__1V__CList_II__A;
    if (!commands.Find(uiCmd).pNode) commands.AddTail(uiCmd);
}

// Symbol: ?AddCommandUsage@CMFCToolBar@@SAXI@Z
extern "C" void MS_ABI impl__AddCommandUsage_CMFCToolBar__SAXI_Z(unsigned int uiCmd)
{
    impl__AddCmd_CMFCCmdUsageCount__QEAAXI_Z(impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A, uiCmd);
}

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

// Symbol: ?AddToolBarForImageCollection@CMFCToolBar@@SAHIIIIII@Z
extern "C" int MS_ABI impl__AddToolBarForImageCollection_CMFCToolBar__SAHIIIIII_Z(
    unsigned int uiResID, unsigned int uiBmpResID, unsigned int uiColdResID,
    unsigned int uiMenuResID, unsigned int uiDisabledResID,
    unsigned int uiMenuDisabledResID)
{
    if (!uiResID) AfxThrowInvalidArgException();
    // Loading the resource adds its images and commands to the shared ones.
    CMFCToolBar toolbar;
    CMFCToolBarInfo info{uiColdResID, uiBmpResID, uiDisabledResID, 0, 0, 0, uiMenuResID, uiMenuDisabledResID};
    return toolbar.LoadToolBarEx(uiResID, info, FALSE);
}

// Symbol: ?AdjustLocations@CMFCToolBar@@MEAAXXZ
extern "C" void MS_ABI impl__AdjustLocations_CMFCToolBar__MEAAXXZ(CMFCToolBar* pThis) {
    if (!pThis || !pThis->m_hWnd) return;
    MeasureToolbar(*pThis, !ToolbarIsHorizontal(*pThis), true);
    impl__UpdateTooltips_CMFCToolBar__IEAAXXZ(pThis);
}

// Symbol: ?AutoGrayInactiveImages@CMFCToolBar@@SAXHHH@Z
extern "C" void MS_ABI impl__AutoGrayInactiveImages_CMFCToolBar__SAXHHH_Z(
    int bEnable, int nGrayImagePercentage, int bRedrawAllToolbars)
{
    impl__m_bAutoGrayInactiveImages_CMFCToolBar__1HA = bEnable;
    impl__m_nGrayImagePercentage_CMFCToolBar__1HA = nGrayImagePercentage;
    auto& cold = impl__m_ColdImages_CMFCToolBar__1VCMFCToolBarImages__A;
    if (!bEnable) cold.Clear();
    else if (impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A.CopyTo(cold)) cold.GrayImages(nGrayImagePercentage);
    if (!bRedrawAllToolbars) return;
    for (auto* bar : SnapshotToolBars())
        if (IsLiveToolbar(bar)) bar->RedrawWindow(nullptr, nullptr, 0x505);
}

// Symbol: ?ButtonToIndex@CMFCToolBar@@QEBAHPEBVCMFCToolBarButton@@@Z
extern "C" int MS_ABI impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(
    const CMFCToolBar* pThis, const CMFCToolBarButton* pButton)
{
    for (int i = 0; pThis && pButton && i < pThis->GetCount(); ++i)
        if (pThis->GetButton(i) == pButton) return i;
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

// Symbol: ?CanHandleSiblings@CMFCToolBar@@QEAAHXZ
extern "C" int MS_ABI impl__CanHandleSiblings_CMFCToolBar__QEAAHXZ(CMFCToolBar* pThis)
{
    if (!pThis || !pThis->m_bHasBrother || !pThis->m_pBrotherToolBar) return FALSE;
    const auto& sibling = *pThis->m_pBrotherToolBar;
    const auto* site = pThis->GetParentDockSite();
    return site && site == sibling.GetParentDockSite() && !pThis->IsFloating() && !sibling.IsFloating();
}

extern "C" void MS_ABI impl__ResetAllImages_CMFCToolBar__SAXXZ();

// Symbol: ?CleanUpImages@CMFCToolBar@@SAXXZ
extern "C" void MS_ABI impl__CleanUpImages_CMFCToolBar__SAXXZ()
{
    impl__ResetAllImages_CMFCToolBar__SAXXZ();
    impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A.Clear();
    impl__CleanUp_CMFCToolBarImages__SAXXZ();
}

// Symbol: ?CleanUpLockedImages@CMFCToolBar@@QEAAXXZ
extern "C" void MS_ABI impl__CleanUpLockedImages_CMFCToolBar__QEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis || !pThis->m_bLocked) return;
    for (auto* images : LockedImageLists(*pThis)) images->Clear();
}

// Symbol: ?CommandToIndex@CMFCToolBar@@QEBAHIH@Z
extern "C" int MS_ABI impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(
    const CMFCToolBar* pThis, unsigned int nIDFind, int iIndexFirst)
{
    for (int i = (std::max)(iIndexFirst, 0); pThis && i < pThis->GetCount(); ++i)
        if (const auto* button = pThis->GetButton(i); button && button->m_nID == nIDFind) return i;
    return -1;
}
// Symbol: ?CreateDroppedButton@CMFCToolBar@@MEAAPEAVCMFCToolBarButton@@PEAVCOleDataObject@@@Z
extern "C" CMFCToolBarButton* MS_ABI impl__CreateDroppedButton_CMFCToolBar__MEAAPEAVCMFCToolBarButton__PEAVCOleDataObject___Z(
    CMFCToolBar* pThis, COleDataObject* pDataObject)
{
    (void)pThis;
    if (!pDataObject) AfxThrowInvalidArgException();
    return CMFCToolBarButton::CreateFromOleData(pDataObject);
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
    if (customize && impl__m_pSelToolbar_CMFCToolBar__1PEAV1_EA == toolbar &&
        toolbar->GetButton(toolbar->m_iSelected) == button) {
        CRect frame = button->m_rect;
        for (int line = 0; line < 2; ++line, frame.DeflateRect(1, 1))
            ::FrameRect(dc->GetSafeHdc(), frame, ::GetSysColorBrush(COLOR_BTNTEXT));
    }
    return TRUE;
}

// Symbol: ?DrawDragCursor@CMFCToolBar@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DrawDragCursor_CMFCToolBar__MEAAXPEAVCDC___Z(CMFCToolBar* toolbar, CDC* dc) {
    if (toolbar && dc) PaintToolbarDragMarker(*toolbar, dc->GetSafeHdc());
}

// Symbol: ?DrawSeparator@CMFCToolBar@@MEAAXPEAVCDC@@AEBVCRect@@H@Z
extern "C" void MS_ABI impl__DrawSeparator_CMFCToolBar__MEAAXPEAVCDC__AEBVCRect__H_Z(
    CMFCToolBar* pThis, CDC* pDC, const CRect* pRect, int bHorz)
{
    if (!pThis || !pRect) return;
    CMFCVisualManager::GetInstance()->OnDrawSeparator(pDC, pThis, *pRect, bHorz);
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
    if (!button.m_rect.IsRectEmpty() || DrawsItself(&toolbar) || !toolbar.m_hWnd) return button.m_rect;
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

// Symbol: ?GetButtonInfo@CMFCToolBar@@QEBAXHAEAI0AEAH@Z
extern "C" void MS_ABI impl__GetButtonInfo_CMFCToolBar__QEBAXHAEAI0AEAH_Z(
    const CMFCToolBar* pThis, int nIndex, unsigned int* pnID,
    unsigned int* pnStyle, int* piImage)
{
    const auto* button = pThis ? pThis->GetButton(nIndex) : nullptr;
    *pnID = button ? button->m_nID : 0;
    *pnStyle = button ? button->m_nStyle : 0;
    *piImage = button ? button->GetImage() : -1;
}

// Symbol: ?GetButtonStyle@CMFCToolBar@@QEBAIH@Z
extern "C" unsigned int MS_ABI impl__GetButtonStyle_CMFCToolBar__QEBAIH_Z(
    const CMFCToolBar* pThis, int nIndex)
{
    const auto* button = pThis ? pThis->GetButton(nIndex) : nullptr;
    return button ? button->m_nStyle : 0;
}

// Symbol: ?GetCommandButtons@CMFCToolBar@@SAHIAEAVCObList@@@Z
extern "C" int MS_ABI impl__GetCommandButtons_CMFCToolBar__SAHIAEAVCObList___Z(
    unsigned int uiCmd, CObList* pLstButtons)
{
    if (!pLstButtons) AfxThrowInvalidArgException();
    pLstButtons->RemoveAll();
    if (!IsRealCommand(uiCmd)) return 0;
    for (auto* bar : SnapshotToolBars())
        for (int i = 0; i < bar->GetCount(); ++i)
            if (auto* button = bar->GetButton(i); button && button->m_nID == uiCmd) pLstButtons->AddTail(button);
    return static_cast<int>(pLstButtons->GetCount());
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

// Symbol: ?GetHotTextColor@CMFCToolBar@@SAKXZ
extern "C" unsigned long MS_ABI impl__GetHotTextColor_CMFCToolBar__SAKXZ()
{
    const COLORREF color = impl__m_clrTextHot_CMFCToolBar__1KA;
    return color == CLR_NONE ? ::GetSysColor(COLOR_BTNTEXT) : color;
}

// Symbol: ?GetImageList@CMFCToolBar@@IEBAPEAVCMFCToolBarImages@@AEAV2@000@Z
extern "C" CMFCToolBarImages* MS_ABI
impl__GetImageList_CMFCToolBar__IEBAPEAVCMFCToolBarImages__AEAV2_000_Z(
    const CMFCToolBar* pThis,
    CMFCToolBarImages* pRegularUnlocked,
    CMFCToolBarImages* pRegularLocked,
    CMFCToolBarImages* pLargeUnlocked,
    CMFCToolBarImages* pLargeLocked)
{
    const bool large = impl__m_bLargeIcons_CMFCToolBar__1HA && !pThis->m_bMenuMode;
    auto* regular = pThis->m_bLocked ? pRegularLocked : pRegularUnlocked;
    auto* big = pThis->m_bLocked ? pLargeLocked : pLargeUnlocked;
    return large && big->GetCount() > 0 ? big : regular;
}

// Symbol: ?GetInvalidateItemRect@CMFCToolBar@@UEBAXHPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__GetInvalidateItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z(
    const CMFCToolBar* pThis, int nIndex, RECT* lpRect)
{
    if (!lpRect) AfxThrowInvalidArgException();
    const auto* button = pThis ? pThis->GetButton(nIndex) : nullptr;
    *lpRect = button ? *static_cast<const RECT*>(button->GetInvalidateRect()) : RECT{};
}

// Symbol: ?GetItemID@CMFCToolBar@@QEBAIH@Z
extern "C" unsigned int MS_ABI impl__GetItemID_CMFCToolBar__QEBAIH_Z(
    const CMFCToolBar* pThis, int nIndex)
{
    const auto* button = pThis ? pThis->GetButton(nIndex) : nullptr;
    return button ? button->m_nID : 0;
}

// Symbol: ?GetItemRect@CMFCToolBar@@UEBAXHPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__GetItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z(
    const CMFCToolBar* pThis, int nIndex, RECT* lpRect)
{
    if (!lpRect) AfxThrowInvalidArgException();
    const auto* button = pThis ? pThis->GetButton(nIndex) : nullptr;
    *lpRect = button ? *static_cast<const RECT*>(DropButtonRect(*pThis, *button, nIndex)) : RECT{};
}

// Symbol: ?GetMenuButtonSize@CMFCToolBar@@SA?AVCSize@@XZ
extern "C" CSize* MS_ABI impl__GetMenuButtonSize_CMFCToolBar__SA_AVCSize__XZ(CSize* pRet)
{
    const auto& menu = impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A;
    const auto& size = menu.cx < 0 ? impl__m_sizeButton_CMFCToolBar__1VCSize__A : menu;
    return new (pRet) CSize(size.cx, size.cy);
}

// Symbol: ?GetMenuImageSize@CMFCToolBar@@SA?AVCSize@@XZ
extern "C" CSize* MS_ABI impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(CSize* pRet)
{
    const auto& menu = impl__m_sizeMenuImage_CMFCToolBar__1VCSize__A;
    const auto& size = menu.cx < 0 ? impl__m_sizeImage_CMFCToolBar__1VCSize__A : menu;
    return new (pRet) CSize(size.cx, size.cy);
}

// Symbol: ?GetRowHeight@CMFCToolBar@@UEBAHXZ
extern "C" int MS_ABI impl__GetRowHeight_CMFCToolBar__UEBAHXZ(const CMFCToolBar* pThis)
{
    if (!pThis) return 0;
    if (pThis->m_bDrawTextLabels) return pThis->m_nMaxBtnHeight;
    EnsureGlobalDataInitialized();
    int height = pThis->GetButtonSize().cy;
    if (pThis->m_bMenuMode) {
        const int menu = impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A.cy;
        height = menu > 0 ? menu : impl__m_sizeButton_CMFCToolBar__1VCSize__A.cy;
    }
    return (std::max)(height, GlobalDataTextHeight(ToolbarIsHorizontal(*pThis)));
}

// Symbol: ?HitTest@CMFCToolBar@@UEAAHVCPoint@@@Z
extern "C" int MS_ABI impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z(CMFCToolBar* pThis, CPoint point)
{
    for (int i = 0; pThis && i < pThis->GetCount(); ++i) {
        const auto* button = pThis->GetButton(i);
        if (button && DropButtonRect(*pThis, *button, i).PtInRect(point)) return IsSeparator(button) ? -1 : i;
    }
    return -1;
}

// Symbol: ?InsertButton@CMFCToolBar@@MEAAHPEAVCMFCToolBarButton@@H@Z
extern "C" int MS_ABI impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z(
    CMFCToolBar* pThis, CMFCToolBarButton* pButton, int iInsertAt)
{
    if (!pButton) AfxThrowInvalidArgException();
    if (!pThis || impl__m_lstUnpermittedCommands_CMFCToolBar__1V__CList_II__A.Find(pButton->m_nID).pNode) return -1;
    const int count = pThis->GetCount();
    // The customize button stays the last one.
    const int end = pThis->m_pCustomizeBtn && count && pThis->GetButton(count - 1) == pThis->m_pCustomizeBtn ? count - 1 : count;
    if (iInsertAt < -1 || iInsertAt > count) return -1;
    const int index = iInsertAt == -1 ? end : (std::min)(iInsertAt, end);

    auto& state = g_toolBarStates[pThis];
    state.buttons.insert(state.buttons.begin() + index, pButton);
    state.ownedButtons.insert(pButton);
    const auto next = pThis->m_Buttons.FindIndex(index);
    if (next != nullptr) pThis->m_Buttons.InsertBefore(next, pButton);
    else pThis->m_Buttons.AddTail(pButton);
    ButtonChangeParentWnd(pButton, pThis);
    if (pThis->m_hWnd && !DrawsItself(pThis)) RestoreNativeToolbarButtons(*pThis);
    return index;
}

// Symbol: ?InsertButton@CMFCToolBar@@UEAAHAEBVCMFCToolBarButton@@_J@Z
extern "C" int MS_ABI impl__InsertButton_CMFCToolBar__UEAAHAEBVCMFCToolBarButton___J_Z(
    CMFCToolBar* pThis, const CMFCToolBarButton* pSrc, __int64 iInsertAt)
{
    if (!pThis || !pSrc) return -1;
    std::unique_ptr<CMFCToolBarButton> button(CopyButton(*pSrc));
    if (!button) return -1;
    const int index = pThis->InsertButton(button.get(), static_cast<int>(iInsertAt));
    if (index >= 0) button.release();
    return index;
}

// Symbol: ?InsertResetStateButton@CMFCToolBar@@IEAAHAEBVCMFCToolBarButton@@H@Z
extern "C" int MS_ABI impl__InsertResetStateButton_CMFCToolBar__IEAAHAEBVCMFCToolBarButton__H_Z(
    CMFCToolBar* pThis, const CMFCToolBarButton* pSrc, int iInsertAt)
{
    if (!pThis || !pSrc) return -1;
    auto& originals = pThis->m_OrigResetButtons;
    const int count = static_cast<int>(originals.GetCount());
    if (iInsertAt < -1 || iInsertAt > count) return -1;
    const int index = iInsertAt == -1 ? count : iInsertAt;
    auto* copy = CopyButton(*pSrc);
    if (!copy) return -1;
    const auto next = originals.FindIndex(index);
    if (index < count && next != nullptr) originals.InsertBefore(next, copy);
    else originals.AddTail(copy);
    return index;
}

// Symbol: ?InsertSeparator@CMFCToolBar@@UEAAH_J@Z
extern "C" int MS_ABI impl__InsertSeparator_CMFCToolBar__UEAAH_J_Z(CMFCToolBar* pThis, __int64 iInsertAt)
{
    if (!pThis || iInsertAt == 0 || pThis->GetCount() == 0) return -1;
    auto separator = std::make_unique<CMFCToolBarButton>();
    separator->m_nStyle = kTbbsSeparator;
    const int index = pThis->InsertButton(separator.get(), static_cast<int>(iInsertAt));
    if (index >= 0) separator.release();
    return index;
}

namespace {
void SetDragMarker(CMFCToolBar& bar, const CRect& marker) {
    if (bar.m_rectDrag == marker) return;
    bar.m_rectDrag = marker;
    if (bar.m_hWnd) bar.RedrawWindow(nullptr, nullptr, 0x505);
}
}

// Symbol: ?OnDragLeave@CMFCToolBar@@MEAAXXZ
extern "C" void MS_ABI impl__OnDragLeave_CMFCToolBar__MEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;
    pThis->m_iDragIndex = -1;
    SetDragMarker(*pThis, CRect(0, 0, 0, 0));
    // Outside of the toolbars the button is about to be deleted.
    SetDropSourceDeleteOnDrop(TRUE);
}

// Symbol: ?OnDragOver@CMFCToolBar@@MEAAKPEAVCOleDataObject@@KVCPoint@@@Z
extern "C" unsigned long MS_ABI impl__OnDragOver_CMFCToolBar__MEAAKPEAVCOleDataObject__KVCPoint___Z(
    CMFCToolBar* pThis, COleDataObject* pDataObject, unsigned long dwKeyState, CPoint point)
{
    if (!pThis || pThis->m_bLocked || pThis->m_bDisableCustomize) return DROPEFFECT_NONE;
    if (!pDataObject) AfxThrowInvalidArgException();
    std::unique_ptr<CMFCToolBarButton> button(CMFCToolBarButton::CreateFromOleData(pDataObject));
    if (!button || !button->CanBeDropped(pThis)) return DROPEFFECT_NONE;

    CRect marker;
    pThis->m_iDragIndex = pThis->FindDropIndex(point, marker);
    pThis->m_bIsDragCopy = dwKeyState & MK_CONTROL;
    SetDragMarker(*pThis, marker);

    // Menus open below the pointer, so that the button can be dropped there.
    const int hit = pThis->HitTest(point);
    if (hit != pThis->m_iHighlighted) {
        pThis->m_iHighlighted = hit;
        pThis->OnChangeHot(hit);
    }
    if (pThis->m_iDragIndex == -1) return DROPEFFECT_NONE;
    return pThis->m_bIsDragCopy ? DROPEFFECT_COPY : DROPEFFECT_MOVE;
}

// Symbol: ?OnDrop@CMFCToolBar@@MEAAHPEAVCOleDataObject@@KVCPoint@@@Z
extern "C" int MS_ABI impl__OnDrop_CMFCToolBar__MEAAHPEAVCOleDataObject__KVCPoint___Z(
    CMFCToolBar* pThis, COleDataObject* pDataObject, unsigned long dropEffect, CPoint point)
{
    if (!pThis || pThis->m_iDragIndex == -1) return FALSE;
    int index = std::exchange(pThis->m_iDragIndex, -1);
    pThis->m_rectDrag.SetRectEmpty();

    auto* dragged = std::exchange(pThis->m_pDragButton, nullptr);
    if (const int hit = pThis->HitTest(point); dragged && pThis->GetButton(hit) == dragged) return FALSE;

    std::unique_ptr<CMFCToolBarButton> button(pThis->CreateDroppedButton(pDataObject));
    if (!button) return FALSE;
    if (!button->OnBeforeDrop(pThis)) return TRUE;

    if (dragged && dropEffect != DROPEFFECT_COPY) {
        const int source = impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(pThis, dragged);
        // A move by less than a button sets or removes the separator before it.
        if (index == source || index == source + 1) {
            pThis->AddRemoveSeparator(dragged, pThis->m_ptStartDrag, point);
            return TRUE;
        }
        pThis->RemoveButton(source);
        if (index > source) --index;
        index = (std::min)(index, pThis->GetCount());
    }
    if (pThis->InsertButton(button.get(), index) < 0) return FALSE;
    auto* inserted = button.release();
    pThis->AdjustLayout();
    if (impl__m_bAltCustomizeMode_CMFCToolBar__1HA) inserted->SaveBarState();
    return TRUE;
}

// Symbol: ?OnEraseBkgnd@CMFCToolBar@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCToolBar__IEAAHPEAVCDC___Z(CMFCToolBar* pThis, CDC* pDC)
{
    return !pThis || EraseBar(pThis, pDC);
}

// Symbol: ?OnGetButton@CMFCToolBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnGetButton_CMFCToolBar__IEAA_J_K_J_Z(
    CMFCToolBar* pThis, unsigned __int64 wParam, __int64 lParam)
{
    auto* result = reinterpret_cast<TBBUTTON*>(lParam);
    if (!pThis || !result) return FALSE;
    *result = {};
    if (const auto* button = pThis->GetButton(static_cast<int>(wParam))) {
        result->idCommand = static_cast<int>(button->m_nID);
        result->fsStyle = LOBYTE(LOWORD(button->m_nStyle));
        result->fsState = LOBYTE(HIWORD(button->m_nStyle));
    }
    return TRUE;
}

// Symbol: ?OnGetButtonCount@CMFCToolBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnGetButtonCount_CMFCToolBar__IEAA_J_K_J_Z(
    CMFCToolBar* pThis, unsigned __int64 wParam, __int64 lParam)
{
    (void)wParam;
    (void)lParam;
    return pThis ? pThis->GetCount() : 0;
}

// Symbol: ?OnGetButtonText@CMFCToolBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnGetButtonText_CMFCToolBar__IEAA_J_K_J_Z(
    CMFCToolBar* pThis, unsigned __int64 wParam, __int64 lParam)
{
    const int index = impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(pThis, static_cast<UINT>(wParam), 0);
    const auto* button = pThis ? pThis->GetButton(index) : nullptr;
    const CString text = button ? button->m_strText : CString();
    // Like for the message of the common control, the buffer has to be large enough.
    if (lParam) std::wmemcpy(reinterpret_cast<wchar_t*>(lParam), text.GetString(), text.GetLength() + 1);
    return text.GetLength();
}

// Symbol: ?OnGetItemRect@CMFCToolBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnGetItemRect_CMFCToolBar__IEAA_J_K_J_Z(
    CMFCToolBar* pThis, unsigned __int64 wParam, __int64 lParam)
{
    if (!pThis) return FALSE;
    pThis->GetItemRect(static_cast<int>(wParam), reinterpret_cast<RECT*>(lParam));
    return TRUE;
}

// Symbol: ?OnGlobalFontsChanged@CMFCToolBar@@UEAAXXZ
extern "C" void MS_ABI impl__OnGlobalFontsChanged_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis) {
    if (!pThis) return;
    for (int i = 0; i < pThis->GetCount(); ++i)
        if (auto* button = pThis->GetButton(i)) button->OnGlobalFontsChanged();
}

// Symbol: ?OnHelpHitTest@CMFCToolBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnHelpHitTest_CMFCToolBar__IEAA_J_K_J_Z(
    CMFCToolBar* pThis, unsigned __int64 wParam, __int64 lParam)
{
    (void)wParam;
    if (!pThis) return -1;
    auto* button = pThis->GetButton(pThis->HitTest(CPoint(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam))));
    if (!button || button->OnContextHelp(pThis)) return -1;
    constexpr LRESULT commandHelp = 0x10000;   // HID_BASE_COMMAND
    return commandHelp + (IsRealCommand(button->m_nID) ? ResourceOfCommand(button->m_nID) : 0);
}

// Symbol: ?OnKillFocus@CMFCToolBar@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnKillFocus_CMFCToolBar__IEAAXPEAVCWnd___Z(CMFCToolBar* pThis, CWnd* pNewWnd)
{
    (void)pNewWnd;
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    pThis->Deactivate();
}

// Symbol: ?OnLButtonDblClk@CMFCToolBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCToolBar__IEAAXIVCPoint___Z(
    CMFCToolBar* pThis, unsigned int nFlags, CPoint point)
{
    if (!pThis) return;
    const HWND window = pThis->m_hWnd;
    auto* button = pThis->GetButton(pThis->HitTest(point));
    if (!button) {
        impl__OnLButtonDblClk_CPane__IEAAXIVCPoint___Z(pThis, nFlags, point);
        return;
    }
    button->OnDblClk(pThis);
    if (CWnd::FromHandlePermanent(window) == pThis)
        impl__OnLButtonDown_CMFCToolBar__IEAAXIVCPoint___Z(pThis, nFlags, point);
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
    toolbar.AccNotifyObjectFocusEvent(index);
    impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(&toolbar, toolbar.m_iSelected);
    impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(&toolbar, index);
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
            if (sourceIndex >= 0 && toolbar.OnBeforeRemoveButton(button, effect) && toolbar.RemoveButton(sourceIndex)) {
                toolbar.AdjustSizeImmediate(TRUE);
                toolbar.AdjustLayout();
            }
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
bool IsLiveBar(HWND window, const CMFCToolBar* bar) {
    return ::IsWindow(window) && CWnd::FromHandlePermanent(window) == bar;
}

bool ClickOpens(CMFCToolBar& bar, CMFCToolBarButton& button, CPoint point) {
    const POINT position = point;
    if (auto* menu = AsMenuButton(&button); menu && menu->ClickMenu(&bar, &position)) return true;
    if (auto* combo = AsComboButton(&button); combo && !openmfc::detail::HitToolBarComboArrow(*combo, point)) return false;
    return button.OnClick(&bar, FALSE) != FALSE;
}

void RedrawButton(CMFCToolBar& bar, int index) {
    impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(&bar, index);
    ::UpdateWindow(bar.m_hWnd);
}

void EndButtonCapture(CMFCToolBar& bar) {
    bar.m_iButtonCapture = -1;
    bar.m_pWndLastCapture = nullptr;
    if (::GetCapture() == bar.m_hWnd) ::ReleaseCapture();
}

void PressBarButton(CMFCToolBar& bar, UINT flags, CPoint point) {
    const HWND window = bar.m_hWnd;
    if (TryStartToolbarButtonDrag(bar, point)) return;
    const int hit = bar.HitTest(point);
    if (hit < 0) {
        impl__OnLButtonDown_CPane__IEAAXIVCPoint___Z(&bar, flags, point);
        return;
    }
    bar.AccNotifyObjectFocusEvent(hit);
    impl__UpdateButton_CMFCToolBar__QEAAXH_Z(&bar, hit);
    auto* button = bar.GetButton(hit);
    if (!button || (button->m_nStyle & kTbbsDisabled)) return;

    button->m_nStyle |= kTbbsPressed;
    bar.m_iButtonCapture = hit;
    RedrawButton(bar, hit);
    const HWND capture = ::GetCapture();
    bar.m_pWndLastCapture = capture && capture != window ? CWnd::FromHandle(capture) : nullptr;
    ::SetCapture(window);
    bar.ShowCommandMessageString(button->m_nID);
    if (!ClickOpens(bar, *button, point) || !IsLiveBar(window, &bar)) return;

    // The button did its work already, for example with a menu.
    EndButtonCapture(bar);
    bar.m_iHighlighted = -1;
    bar.OnChangeHot(-1);
    const int index = impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(&bar, button);
    if (index < 0) return;
    button->m_nStyle &= ~kTbbsPressed;
    RedrawButton(bar, index);
}

void ClickBarButton(CMFCToolBar& bar, CMFCToolBarButton& button, int index) {
    if ((button.m_nStyle & kTbbsDisabled) || bar.OnSendCommand(&button) || !IsRealCommand(button.m_nID)) return;
    RedrawButton(bar, index);
    const UINT command = button.m_nID;
    if (!button.OnClickUp()) ::SendMessageW(ToolbarOwner(bar), WM_COMMAND, command, 0);
}

void ReleaseBarButton(CMFCToolBar& bar, UINT flags, CPoint point) {
    const HWND window = bar.m_hWnd;
    auto* button = bar.GetButton(bar.m_iButtonCapture);
    if (!button) {
        impl__OnLButtonUp_CPane__IEAAXIVCPoint___Z(&bar, flags, point);
        return;
    }
    const int captured = bar.m_iButtonCapture;
    const bool clicked = bar.HitTest(point) == captured;
    if (clicked) impl__UpdateButton_CMFCToolBar__QEAAXH_Z(&bar, captured);
    const bool toggles = clicked && (button->m_nStyle & TBSTYLE_CHECK) && !(button->m_nStyle & kTbbsDisabled);
    EndButtonCapture(bar);
    ShowIdleMessage(bar);
    bar.RestoreFocus();
    bar.m_iHighlighted = -1;
    if (clicked && bar.GetButton(captured) == button) ClickBarButton(bar, *button, captured);
    if (!IsLiveBar(window, &bar)) return;

    // The command can replace the buttons.
    const int index = impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(&bar, button);
    if (index >= 0) {
        const UINT style = button->m_nStyle & ~kTbbsPressed;
        bar.SetButtonStyle(index, toggles ? style ^ kTbbsChecked : style);
        impl__UpdateButton_CMFCToolBar__QEAAXH_Z(&bar, index);
        RedrawButton(bar, index);
    }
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

// Symbol: ?OnLButtonUp@CMFCToolBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCToolBar__IEAAXIVCPoint___Z(
    CMFCToolBar* toolbar, unsigned int flags, CPoint point)
{
    if (!toolbar) return;
    if (!toolbar->m_bStretchButton) {
        ReleaseBarButton(*toolbar, flags, point);
        return;
    }
    auto* button = toolbar->m_pDragButton;
    const int index = impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(toolbar, button);
    const int width = index < 0 ? 0 : point.x - DropButtonRect(*toolbar, *button, index).left;
    EndToolbarStretch(*toolbar);
    if (width < kToolbarStretchMinimum) return;
    button->OnSize(width);
    if (!DrawsItself(toolbar)) SetNativeToolbarButtonWidth(toolbar->m_hWnd, index, button->m_rect.Width());
    toolbar->AdjustLayout();
    toolbar->AdjustSizeImmediate(TRUE);
}

// Symbol: ?OnMouseLeave@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnMouseLeave_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;
    pThis->m_bTracked = FALSE;
    pThis->m_ptLastMouse = CPoint(-1, -1);
    // The keyboard or an open menu holds the highlight.
    if (::GetFocus() == pThis->m_hWnd ||
        impl__GetDroppedDownMenu_CMFCToolBar__QEBAPEAVCMFCToolBarMenuButton__PEAH_Z(pThis, nullptr)) return;
    if (pThis->m_iHighlighted < 0) {
        pThis->ShowCommandMessageString(UINT(-1));
        return;
    }
    if (pThis->AlwaysSaveSelection()) return;

    const int highlighted = std::exchange(pThis->m_iHighlighted, -1);
    pThis->OnChangeHot(-1);
    impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pThis, highlighted);
    ::UpdateWindow(pThis->m_hWnd);
    if (pThis->m_iButtonCapture == -1 && !impl__m_bCustomizeMode_CMFCToolBar__1HA) ShowIdleMessage(*pThis);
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
    ChangeHotButton(*toolbar, toolbar->m_iHighlighted);
    if (window) ::UpdateWindow(window);
}

// Symbol: ?OnNcCalcSize@CMFCToolBar@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CMFCToolBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    CMFCToolBar* pThis, int bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
    if (pThis && lpncsp) MeasureBarFrame(pThis, bCalcValidRects, lpncsp);
}

// Symbol: ?OnNcHitTest@CMFCToolBar@@IEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_CMFCToolBar__IEAA_JVCPoint___Z(CMFCToolBar* pThis, CPoint point)
{
    return pThis ? HitBar(pThis, point) : HTNOWHERE;
}

// Symbol: ?OnNcPaint@CMFCToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis)
{
    if (pThis) PaintBarFrame(pThis);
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

// Symbol: ?OnPromptReset@CMFCToolBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnPromptReset_CMFCToolBar__IEAA_J_K_J_Z(
    CMFCToolBar* pThis, unsigned __int64 wParam, __int64 lParam)
{
    (void)wParam;
    (void)lParam;
    if (!pThis) return 0;
    CString name, format, prompt;
    impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(pThis, &name);
    name.TrimLeft();
    name.TrimRight();
    constexpr UINT promptText = 16111;
    if (!format.LoadString(promptText))
        format = L"All your changes will be lost! Do you really want to reset the toolbar '%Ts'?";
    prompt.Format(format, name.GetString());
    if (impl__AfxMessageBox__YAHPEB_WII_Z(prompt, MB_OKCANCEL, UINT(-1)) == IDOK && IsLiveToolbar(pThis))
        pThis->RestoreOriginalState();
    return 0;
}

// Symbol: ?OnRButtonDown@CMFCToolBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnRButtonDown_CMFCToolBar__IEAAXIVCPoint___Z(
    CMFCToolBar* pThis, unsigned int nFlags, CPoint point)
{
    (void)nFlags;
    (void)point;
    if (pThis) impl__Default_CWnd__IEAA_JXZ(pThis);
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

// Symbol: ?OnSetCursor@CMFCToolBar@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_CMFCToolBar__IEAAHPEAVCWnd__II_Z(
    CMFCToolBar* pThis, CWnd* pWnd, unsigned int nHitTest, unsigned int message)
{
    (void)pWnd;
    (void)message;
    if (!pThis) return FALSE;
    if (nHitTest == HTCLIENT && SetToolbarStretchCursor(*pThis)) return TRUE;
    return impl__Default_CWnd__IEAA_JXZ(pThis) != 0;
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

// Symbol: ?ResetAllImages@CMFCToolBar@@SAXXZ
extern "C" void MS_ABI impl__ResetAllImages_CMFCToolBar__SAXXZ()
{
    for (auto* images : SharedImageLists()) images->Clear();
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

// Symbol: ?RestoreFocus@CMFCToolBar@@UEAAXXZ
extern "C" void MS_ABI impl__RestoreFocus_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis)
{
    if (!pThis) return;
    if (const HWND last = std::exchange(pThis->m_hwndLastFocus, nullptr); ::IsWindow(last)) ::SetFocus(last);

    // The underlined keys were shown for the time the toolbar had the keyboard.
    if (GlobalDataInt(kGlobalDataUnderlineShortcuts) && !GlobalDataInt(kGlobalDataSysUnderlineShortcuts)) {
        GlobalDataSetInt(kGlobalDataUnderlineShortcuts, FALSE);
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

// Symbol: ?SaveParameters@CMFCToolBar@@SAHPEB_W@Z
extern "C" int MS_ABI impl__SaveParameters_CMFCToolBar__SAHPEB_W_Z(const wchar_t* lpszProfileName)
{
    SettingsStoreSP sp;
    auto* store = static_cast<CSettingsStore*>(sp.Create(FALSE, FALSE));
    if (!store || !store->CreateKey(ToolBarParametersKey(lpszProfileName))) return FALSE;

    for (const auto& option : ParameterOptions()) store->Write(option.name, *option.value);
    store->Write(L"MenuAnimation", static_cast<int>(impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A));
    store->Write(L"LargeIcons", impl__m_bLargeIcons_CMFCToolBar__1HA);
    store->Write(L"CommandsUsage", UsageCounter());
    return TRUE;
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

BYTE NativeButtonState(const CMFCToolBarButton& button) {
    BYTE state = 0;
    if (!(button.m_nStyle & kTbbsDisabled)) state |= TBSTATE_ENABLED;
    if (button.m_nStyle & kTbbsChecked) state |= TBSTATE_CHECKED;
    if (button.m_nStyle & kTbbsPressed) state |= TBSTATE_PRESSED;
    if (button.m_nStyle & kTbbsIndeterminate) state |= TBSTATE_INDETERMINATE;
    if (!button.IsVisible() || button.IsHidden()) state |= TBSTATE_HIDDEN;
    return state;
}

void SetNativeButtonState(CMFCToolBar& toolbar, int index, const CMFCToolBarButton& button) {
    TBBUTTONINFOW info{sizeof(info), TBIF_BYINDEX | TBIF_STATE};
    info.fsState = NativeButtonState(button);
    ::SendMessageW(toolbar.m_hWnd, TB_SETBUTTONINFOW, index, reinterpret_cast<LPARAM>(&info));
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
        native.fsState = NativeButtonState(*button);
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

// The records of the base pane and of the button list are followed by the text-label flag,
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
        if (unpermitted.Find(button->m_nID).pNode) {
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

// Symbol: ?SetBasicCommands@CMFCToolBar@@SAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__SetBasicCommands_CMFCToolBar__SAXAEAV__CList_II___Z(const void* pListCommands)
{
    CopyCommands(impl__m_lstBasicCommands_CMFCToolBar__1V__CList_II__A, pListCommands);
}

// Symbol: ?SetButtonInfo@CMFCToolBar@@QEAAXHIIH@Z
extern "C" void MS_ABI impl__SetButtonInfo_CMFCToolBar__QEAAXHIIH_Z(
    CMFCToolBar* pThis, int nIndex, unsigned int nID, unsigned int nStyle, int iImage)
{
    auto* button = pThis ? pThis->GetButton(nIndex) : nullptr;
    if (!button) return;
    button->m_nID = nID;
    button->m_nStyle = nStyle;
    button->SetImage(iImage);
    if (pThis->m_hWnd && !DrawsItself(pThis)) RestoreNativeToolbarButtons(*pThis);
    impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pThis, nIndex);
}

// Symbol: ?SetButtonStyle@CMFCToolBar@@UEAAXHI@Z
extern "C" void MS_ABI impl__SetButtonStyle_CMFCToolBar__UEAAXHI_Z(
    CMFCToolBar* pThis, int nIndex, unsigned int nStyle)
{
    auto* button = pThis ? pThis->GetButton(nIndex) : nullptr;
    if (!button || button->m_nStyle == nStyle) return;
    button->SetStyle(nStyle);
    if (pThis->m_hWnd && !DrawsItself(pThis)) SetNativeButtonState(*pThis, nIndex, *button);
    impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pThis, nIndex);
}

// Symbol: ?SetButtonText@CMFCToolBar@@QEAAHHPEB_W@Z
extern "C" int MS_ABI impl__SetButtonText_CMFCToolBar__QEAAHHPEB_W_Z(
    CMFCToolBar* pThis, int nIndex, const wchar_t* lpszText)
{
    if (!lpszText) AfxThrowInvalidArgException();
    auto* button = pThis ? pThis->GetButton(nIndex) : nullptr;
    if (!button) return FALSE;
    button->m_strText = lpszText;
    return TRUE;
}

// Symbol: ?SetCommandUsageOptions@CMFCToolBar@@SAHII@Z
extern "C" int MS_ABI impl__SetCommandUsageOptions_CMFCToolBar__SAHII_Z(
    unsigned int nStartCount, unsigned int nMinUsagePercentage)
{
    if (nMinUsagePercentage >= 100) return FALSE;
    impl__m_nStartCount_CMFCCmdUsageCount__1IA = nStartCount;
    impl__m_nMinUsagePercentage_CMFCCmdUsageCount__1IA = nMinUsagePercentage;
    return TRUE;
}

// Symbol: ?SetCustomizeMode@CMFCToolBar@@SAHH@Z
extern "C" int MS_ABI impl__SetCustomizeMode_CMFCToolBar__SAHH_Z(int bSet)
{
    if (!!bSet == !!impl__m_bCustomizeMode_CMFCToolBar__1HA) return FALSE;
    impl__m_bCustomizeMode_CMFCToolBar__1HA = bSet;
    if (!bSet) impl__m_pSelToolbar_CMFCToolBar__1PEAV1_EA = nullptr;

    const auto bars = SnapshotToolBars();
    for (auto* bar : bars)
        if (IsLiveToolbar(bar)) bar->OnCustomizeMode(bSet);
    for (auto* bar : bars)
        if (IsLiveToolbar(bar) && !bar->m_bLocked && ::IsWindowVisible(bar->m_hWnd)) {
            bar->AdjustLayout();
            if (IsLiveToolbar(bar)) bar->UpdateWindow();
        }
    return TRUE;
}

// Symbol: ?SetHeight@CMFCToolBar@@QEAAXH@Z
extern "C" void MS_ABI impl__SetHeight_CMFCToolBar__QEAAXH_Z(CMFCToolBar* pThis, int cyHeight)
{
    if (!pThis) return;
    // What the buttons and the border lines leave goes above and below. The odd
    // pixel is at the top. The top never becomes negative.
    constexpr int borderLine = 2;
    int rest = cyHeight - pThis->GetRowHeight();
    if (pThis->m_dwStyle & CBRS_BORDER_TOP) rest -= borderLine;
    if (pThis->m_dwStyle & CBRS_BORDER_BOTTOM) rest -= borderLine;
    pThis->m_cyBottomBorder = rest < 0 ? rest : rest / 2;
    pThis->m_cyTopBorder = rest < 0 ? 0 : rest - rest / 2;
}

namespace {
LRESULT CALLBACK HelpMouseHook(int code, WPARAM wp, LPARAM lp) {
    return impl__ToolBarMouseHookProc_CMFCToolBar__KA_JH_K_J_Z(code, wp, lp);
}
}

// Symbol: ?SetHelpMode@CMFCToolBar@@SAXH@Z
extern "C" void MS_ABI impl__SetHelpMode_CMFCToolBar__SAXH_Z(int bOn)
{
    auto& hook = impl__m_hookMouseHelp_CMFCToolBar__1PEAUHHOOK____EA;
    if (bOn) {
        if (!hook) hook = ::SetWindowsHookExW(WH_MOUSE, HelpMouseHook, nullptr, ::GetCurrentThreadId());
        return;
    }
    if (hook) ::UnhookWindowsHookEx(static_cast<HHOOK>(hook));
    hook = nullptr;
    impl__m_pLastHookedToolbar_CMFCToolBar__1PEAV1_EA = nullptr;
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

// Symbol: ?SetHotTextColor@CMFCToolBar@@SAXK@Z
extern "C" void MS_ABI impl__SetHotTextColor_CMFCToolBar__SAXK_Z(unsigned long clrText)
{
    impl__m_clrTextHot_CMFCToolBar__1KA = clrText;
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

// Symbol: ?SetLargeIcons@CMFCToolBar@@SAXH@Z
extern "C" void MS_ABI impl__SetLargeIcons_CMFCToolBar__SAXH_Z(int bLargeIcons)
{
    impl__m_bLargeIcons_CMFCToolBar__1HA = bLargeIcons;
    UpdateSharedSizes();
    for (auto* bar : SnapshotToolBars()) {
        if (!IsLiveToolbar(bar)) continue;
        const bool locked = bar->m_bLocked != 0;
        if (locked) UpdateLockedSizes(*bar);
        UpdateControlSizes(*bar);
        bar->AdjustLayout();
        if (!locked || !IsLiveToolbar(bar)) continue;
        auto* parent = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(bar->m_hWnd)));
        if (parent && parent->IsKindOf(RUNTIME_CLASS(CBasePane))) AdjustParentPane(*static_cast<CBasePane*>(parent));
    }
}

// Symbol: ?SetLockedSizes@CMFCToolBar@@QEAAXUtagSIZE@@0H@Z
extern "C" void MS_ABI impl__SetLockedSizes_CMFCToolBar__QEAAXUtagSIZE__0H_Z(
    CMFCToolBar* pThis, SIZE sizeButton, SIZE sizeImage, int bDontScale)
{
    if (!pThis) return;
    pThis->m_bDontScaleLocked = bDontScale;
    pThis->m_sizeButtonLocked = CSize(sizeButton);
    pThis->m_sizeImageLocked = CSize(sizeImage);
    UpdateLockedSizes(*pThis);
    SetImageSizes(LockedImageLists(*pThis), sizeImage);
    auto& state = g_toolBarStates[pThis];
    state.buttonSize = CSize(sizeButton);
    state.imageSize = CSize(sizeImage);
}

// Symbol: ?SetMenuSizes@CMFCToolBar@@SAXUtagSIZE@@0@Z
extern "C" void MS_ABI impl__SetMenuSizes_CMFCToolBar__SAXUtagSIZE__0_Z(SIZE sizeButton, SIZE sizeImage)
{
    impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A = {sizeButton.cx, sizeButton.cy};
    impl__m_sizeMenuImage_CMFCToolBar__1VCSize__A = {sizeImage.cx, sizeImage.cy};
    impl__m_MenuImages_CMFCToolBar__1VCMFCToolBarImages__A.SetImageSize(sizeImage, TRUE);
    impl__m_DisabledMenuImages_CMFCToolBar__1VCMFCToolBarImages__A.SetImageSize(sizeImage, TRUE);
}

// Symbol: ?SetNonPermittedCommands@CMFCToolBar@@SAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__SetNonPermittedCommands_CMFCToolBar__SAXAEAV__CList_II___Z(const void* pListCommands)
{
    CopyCommands(impl__m_lstUnpermittedCommands_CMFCToolBar__1V__CList_II__A, pListCommands);
}

extern "C" int inline__IsEmpty_CDockingPanesRow(const void* row);
extern "C" void MS_ABI impl__RemoveRow_CDockSite__QEAAXPEAVCDockingPanesRow___Z(void* site, void* row);

// Symbol: ?SetOneRowWithSibling@CMFCToolBar@@QEAAXXZ
extern "C" void MS_ABI impl__SetOneRowWithSibling_CMFCToolBar__QEAAXXZ(CMFCToolBar* pThis)
{
    if (!impl__CanHandleSiblings_CMFCToolBar__QEAAHXZ(pThis) || !pThis->m_pDockBarRow) return;
    auto* sibling = pThis->m_pBrotherToolBar;
    if (pThis->m_pDockBarRow == sibling->m_pDockBarRow) return;
    auto& elder = pThis->m_bElderBrother ? *pThis : *sibling;
    auto& younger = pThis->m_bElderBrother ? *sibling : *pThis;
    // The younger one leaves its row, which is deleted when it becomes empty, and follows the elder one.
    void* left = younger.m_pDockBarRow;
    openmfc::detail::Virtual<11>(impl__RemovePane_CDockingPanesRow__UEAAXPEAVCPane___Z)(left, &younger);
    constexpr int dockAtRect = 4;   // DM_RECT
    CRect rect;
    elder.GetWindowRect(rect);
    rect.OffsetRect(rect.Width(), 0);
    openmfc::detail::Virtual<9>(impl__AddPane_CDockingPanesRow__UEAAXPEAVCPane__W4AFX_DOCK_METHOD__PEBUtagRECT__H_Z)(
        elder.m_pDockBarRow, &younger, dockAtRect, rect, TRUE);
    RelayoutBarOwner(*pThis);
}

// Symbol: ?SetOrigButtons@CMFCToolBar@@QEAAXAEBVCObList@@@Z
extern "C" void MS_ABI impl__SetOrigButtons_CMFCToolBar__QEAAXAEBVCObList___Z(
    CMFCToolBar* pThis, const CObList* pListOrigButtons)
{
    if (!pThis || !pListOrigButtons || pListOrigButtons == &pThis->m_OrigButtons) return;
    // The toolbar takes the buttons over.
    DeleteToolbarCopies(pThis->m_OrigButtons);
    for (auto pos = pListOrigButtons->GetHeadPosition(); pos != nullptr;)
        pThis->m_OrigButtons.AddTail(pListOrigButtons->GetNext(pos));
}
