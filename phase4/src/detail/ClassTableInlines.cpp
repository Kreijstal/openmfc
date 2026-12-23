// Virtual functions that the public headers define inline. The table of a
// class needs a function for them too, but nothing exports one.
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxmfc.h"

#include <commctrl.h>
#include <cstring>
#include <new>

namespace {
template<class T>
T& Member(const void* object, std::size_t offset) {
    return *reinterpret_cast<T*>(const_cast<char*>(static_cast<const char*>(object)) + offset);
}
}

#define OPENMFC_CONSTANT(name, value) extern "C" INT_PTR inline__##name(const void*) { return value; }
#define OPENMFC_NOTHING(name) extern "C" void inline__##name(const void*) {}

// CDataRecoveryHandler
extern "C" int inline__GetAutosaveInterval_CDataRecoveryHandler(const void* self) { return Member<int>(self, 364); }
extern "C" CString* inline__GetAutosavePath_CDataRecoveryHandler(const void* self, CString* result) {
    return new (result) CString(Member<CString>(self, 344));
}
extern "C" void inline__SetAutosavePath_CDataRecoveryHandler(void* self, const CString& path) { Member<CString>(self, 344) = path; }
extern "C" CString* inline__GetRestartIdentifier_CDataRecoveryHandler(const void* self, CString* result) {
    return new (result) CString(Member<CString>(self, 352));
}
extern "C" void inline__SetRestartIdentifier_CDataRecoveryHandler(void* self, const CString& id) { Member<CString>(self, 352) = id; }
extern "C" int inline__GetSaveDocumentInfoOnIdle_CDataRecoveryHandler(const void* self) { return Member<int>(self, 368); }
extern "C" void inline__SetSaveDocumentInfoOnIdle_CDataRecoveryHandler(void* self, int save) { Member<int>(self, 368) = save; }
extern "C" int inline__GetShutdownByRestartManager_CDataRecoveryHandler(const void* self) { return Member<int>(self, 372); }
extern "C" void inline__SetShutdownByRestartManager_CDataRecoveryHandler(void* self, int shutdown) { Member<int>(self, 372) = shutdown; }

// Docking
extern "C" CWnd* inline__GetWrappedWnd_CDockablePaneAdapter(const void* self) { return Member<CWnd*>(self, 1272); }
OPENMFC_CONSTANT(Create_CDockingPanesRow, TRUE)
OPENMFC_CONSTANT(ResizeByPaneDivider_CDockingPanesRow, 0)
extern "C" int inline__IsEmpty_CDockingPanesRow(const void* self) {
    return Member<CObList>(self, 40).IsEmpty();
}
extern "C" int inline__IsVisible_CDockingPanesRow(const void* self) { return Member<int>(self, 12); }
extern "C" CWnd* inline__GetDockSiteFrameWnd_CPaneContainerManager(const void* self) { return Member<CWnd*>(self, 152); }
extern "C" void* inline__GetGuide_CSmartDockingGroupGuidesManager(void* self, int place) {
    constexpr int kFirst = 4, kLast = 8, kGuideSize = 1192;
    return place < kFirst || place > kLast ? nullptr : static_cast<char*>(self) + 280 + (place - kFirst) * kGuideSize;
}
OPENMFC_CONSTANT(CanFloat_CMFCReBar, FALSE)
OPENMFC_CONSTANT(IsAccessibilityCompatible_CMFCReBar, FALSE)
OPENMFC_CONSTANT(OnShowControlBarMenu_CMFCReBar, FALSE)

// Controls
extern "C" CRect* inline__GetRect_CMFCCaptionButtonEx(const void* self, CRect* result) {
    *result = Member<CRect>(self, 56);
    return result;
}
extern "C" int inline__DefaultMouseClickOnClose_CMFCDropDownListBox(const void* self) { return !Member<void*>(self, 6632); }
extern "C" void* inline__GetHeaderCtrl_CMFCListCtrl(void* self) { return static_cast<char*>(self) + 232; }
extern "C" COLORREF inline__OnGetCellTextColor_CMFCListCtrl(const CWnd* self, int, int) {
    return static_cast<COLORREF>(::SendMessageW(self->m_hWnd, LVM_GETTEXTCOLOR, 0, 0));
}
extern "C" COLORREF inline__OnGetCellBkColor_CMFCListCtrl(const CWnd* self, int, int) {
    return static_cast<COLORREF>(::SendMessageW(self->m_hWnd, LVM_GETBKCOLOR, 0, 0));
}
OPENMFC_CONSTANT(OnGetCellFont_CMFCListCtrl, 0)

// Customization
OPENMFC_CONSTANT(CanBeStored_CMFCCustomizeButton, FALSE)
OPENMFC_CONSTANT(IsEditable_CMFCCustomizeButton, FALSE)
OPENMFC_CONSTANT(IsEmptyMenuAllowed_CMFCCustomizeButton, TRUE)
OPENMFC_NOTHING(OnInitToolsPage_CMFCToolBarsCustomizeDialog)
OPENMFC_NOTHING(OnBeforeChangeTool_CMFCToolBarsCustomizeDialog)
OPENMFC_NOTHING(OnAfterChangeTool_CMFCToolBarsCustomizeDialog)
OPENMFC_CONSTANT(CheckToolsValidity_CMFCToolBarsCustomizeDialog, TRUE)
OPENMFC_CONSTANT(OnAssignKey_CMFCToolBarsCustomizeDialog, TRUE)
OPENMFC_CONSTANT(OnRemoveKey_CMFCToolBarsCustomizeDialog, TRUE)

// Outlook bar
OPENMFC_CONSTANT(DoesAllowDynInsertBefore_CMFCOutlookBar, FALSE)
extern "C" void inline__GetPaneName_CMFCOutlookBar(const void* self, CString& name) { name = Member<CString>(self, 1376); }
extern "C" int inline__AllowDestroyEmptyTabbedPane_CMFCOutlookBar(const CBaseTabbedPane* self) { return self->CanFloat(); }
extern "C" int inline__CanSetCaptionTextToTabName_CMFCOutlookBar(const CBaseTabbedPane* self) {
    return Member<int>(self, 1360) ? TRUE : self->CBaseTabbedPane::CanSetCaptionTextToTabName();
}
OPENMFC_NOTHING(OnScroll_CMFCOutlookBar)
OPENMFC_CONSTANT(OnBeforeAnimation_CMFCOutlookBar, TRUE)
OPENMFC_NOTHING(OnAfterAnimation_CMFCOutlookBar)
extern "C" void inline__EnableInPlaceEdit_CMFCOutlookBarTabCtrl(void* self, int enable) { Member<int>(self, 560) = enable; }
extern "C" void inline__CalcRectEdit_CMFCOutlookBarTabCtrl(void*, CRect& rect) { rect.DeflateRect(1, 1); }
OPENMFC_NOTHING(OnScrollUp_CMFCOutlookBarTabCtrl)
OPENMFC_NOTHING(OnScrollDown_CMFCOutlookBarTabCtrl)
OPENMFC_CONSTANT(IsTabbed_CMFCOutlookBarToolBar, FALSE)
OPENMFC_CONSTANT(LoadState_CMFCOutlookBarToolBar, TRUE)
OPENMFC_CONSTANT(SaveState_CMFCOutlookBarToolBar, TRUE)
OPENMFC_CONSTANT(AllowShowOnPaneMenu_CMFCOutlookBarToolBar, FALSE)
OPENMFC_CONSTANT(AllowShowOnList_CMFCOutlookBarToolBar, FALSE)

// Property grid
extern "C" int inline__OnKillFocus_CMFCPropertyGridColorProperty(const void* self, CWnd* next) {
    return next->GetSafeHwnd() != Member<CWnd*>(self, 384)->GetSafeHwnd();
}
extern "C" int inline__OnEditKillFocus_CMFCPropertyGridColorProperty(const void* self) { return !Member<void*>(self, 384); }
extern "C" int inline__IsValueChanged_CMFCPropertyGridColorProperty(const void* self) {
    return Member<COLORREF>(self, 352) != Member<COLORREF>(self, 356);
}
extern "C" int inline__IsValueChanged_CMFCPropertyGridFontProperty(const void* self) {
    const auto& now = Member<LOGFONTW>(self, 352);
    const auto& before = Member<LOGFONTW>(self, 444);
    return std::memcmp(&now, &before, sizeof(LOGFONTW)) != 0 || lstrcmpW(now.lfFaceName, before.lfFaceName) != 0;
}

// Ribbon
extern "C" CString* inline__GetToolTipText_CMFCRibbonDefaultPanelButton(const void* self, CString* result) {
    return Member<CRect>(self, 200).IsRectEmpty() ? new (result) CString : new (result) CString(Member<CString>(self, 160));
}
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" CSize* inline__GetImageSize_CMFCRibbonDefaultPanelButton(const void*, CSize* result, int) {
    void* data = impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if (!Member<int>(data, 0)) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);
        Member<int>(data, 0) = TRUE;
    }
    const double scale = Member<double>(data, 0x2b8);   // m_dblRibbonImageScale
    const int size = scale == 1. ? 16 : static_cast<int>(.5 + scale * 16);
    *result = CSize(size, size);
    return result;
}
extern "C" void* inline__GetParentPanel_CMFCRibbonDefaultPanelButton(const void* self) { return Member<void*>(self, 632); }
OPENMFC_CONSTANT(CanBeAddedToQuickAccessToolBar_CMFCRibbonDefaultPanelButton, TRUE)
OPENMFC_CONSTANT(IsDefaultPanelButton_CMFCRibbonDefaultPanelButton, TRUE)
extern "C" void inline__OnClick_CMFCRibbonDefaultPanelButton(CMFCRibbonButton* self, long long) { self->OnShowPopupMenu(); }
OPENMFC_CONSTANT(IsEmptyMenuAllowed_CMFCRibbonGalleryMenuButton, TRUE)
OPENMFC_CONSTANT(HasButton_CMFCRibbonGalleryMenuButton, TRUE)
OPENMFC_CONSTANT(IsRibbonMiniToolBar_CMFCRibbonMiniToolBar, TRUE)
namespace {
constexpr std::size_t kPanelMenuBar = 6600;   // in CMFCRibbonPanelMenu
}
extern "C" void* inline__GetMenuBar_CMFCRibbonPanelMenu(void* self) { return static_cast<char*>(self) + kPanelMenuBar; }
extern "C" int inline__DefaultMouseClickOnClose_CMFCRibbonPanelMenu(const void* self) {
    constexpr std::size_t kIsQuickAccessPopup = 5168, kIsFloaty = 5176;
    return Member<int>(self, kPanelMenuBar + kIsFloaty) && !Member<int>(self, kPanelMenuBar + kIsQuickAccessPopup);
}
OPENMFC_NOTHING(SetActive_CMFCRibbonPanelMenu)
OPENMFC_CONSTANT(IsRibbonPanel_CMFCRibbonPanelMenuBar, TRUE)
extern "C" int inline__IsRibbonPanelInRegularMode_CMFCRibbonPanelMenuBar(const void* self) {
    auto* panel = Member<CMFCRibbonPanel*>(self, 5472);
    return !Member<int>(self, 5160) && !(panel && panel->IsMainPanel());
}
OPENMFC_CONSTANT(IsQuickAccessToolBar_CMFCRibbonQuickAccessToolBar, TRUE)
OPENMFC_CONSTANT(HasMenu_CMFCRibbonUndoButton, TRUE)
OPENMFC_CONSTANT(IsAutoRepeatMode_CRibbonCategoryScroll, TRUE)
extern "C" void inline__OnClick_CRibbonCategoryScroll(CMFCRibbonButton* self, long long) { self->OnAutoRepeat(); }

// In-place frames
extern "C" void impl__AddDefaultButtonsToCustomizePane_CFrameImpl__IEAAXPEAVCMFCPopupMenu__I_Z(void*, void*, UINT);
#define OPENMFC_IN_PLACE_FRAME(type) \
    OPENMFC_CONSTANT(OnShowPopupMenu_##type, TRUE) \
    extern "C" int inline__OnShowCustomizePane_##type(void* self, void* menu, UINT id) { \
        impl__AddDefaultButtonsToCustomizePane_CFrameImpl__IEAAXPEAVCMFCPopupMenu__I_Z(static_cast<char*>(self) + 664, menu, id); \
        return TRUE; \
    } \
    OPENMFC_CONSTANT(OnDrawMenuImage_##type, FALSE) \
    OPENMFC_CONSTANT(OnMenuButtonToolHitTest_##type, FALSE) \
    OPENMFC_CONSTANT(GetToolbarButtonToolTipText_##type, FALSE) \
    OPENMFC_NOTHING(OnDrawMenuLogo_##type) \
    OPENMFC_CONSTANT(OnTearOffMenu_##type, TRUE) \
    OPENMFC_CONSTANT(OnCloseMiniFrame_##type, TRUE) \
    OPENMFC_CONSTANT(OnCloseDockingPane_##type, TRUE)
OPENMFC_IN_PLACE_FRAME(COleIPFrameWndEx)
OPENMFC_IN_PLACE_FRAME(COleDocIPFrameWndEx)

// The destructor of a class without members.
extern "C" void inline__Destroy(void*) {}

// CMFCFilterChunkValueImpl
extern "C" int inline__IsValid_CMFCFilterChunkValueImpl(const void* self) { return Member<int>(self, 0x08); }
extern "C" PROPVARIANT* inline__GetValueNoAlloc_CMFCFilterChunkValueImpl(const void* self, PROPVARIANT* result) {
    *result = Member<PROPVARIANT>(self, 0x50);
    return result;
}
extern "C" CString* inline__GetString_CMFCFilterChunkValueImpl(const void* self) { return &Member<CString>(self, 0x68); }
extern "C" int inline__GetChunkType_CMFCFilterChunkValueImpl(const void* self) { return Member<int>(self, 0x18); }
extern "C" const GUID* inline__GetChunkGUID_CMFCFilterChunkValueImpl(const void* self) { return &Member<GUID>(self, 0x20); }
extern "C" DWORD inline__GetChunkPID_CMFCFilterChunkValueImpl(const void* self) { return Member<DWORD>(self, 0x38); }

// CObject
OPENMFC_NOTHING(AssertValid_CObject)
OPENMFC_NOTHING(Dump_CObject)

// Ribbon parts
extern "C" CSize* impl__GetRegularSize_CMFCRibbonCaptionButton__MEAA_AVCSize__PEAVCDC___Z(void*, CSize*, CDC*);
extern "C" CSize* inline__GetCompactSize_CMFCRibbonCaptionButton(void* self, CSize* result, CDC* dc) {
    return impl__GetRegularSize_CMFCRibbonCaptionButton__MEAA_AVCSize__PEAVCDC___Z(self, result, dc);
}
OPENMFC_CONSTANT(AddToListBox_CMFCRibbonCaptionButton, -1)
OPENMFC_CONSTANT(IsCaptionButton_CMFCRibbonCaptionButton, TRUE)
OPENMFC_CONSTANT(IsShowTooltipOnBottom_CMFCRibbonCaptionButton, FALSE)
OPENMFC_CONSTANT(IsFixedSize_CMFCRibbonMainPanel, TRUE)
OPENMFC_CONSTANT(IsMainPanel_CMFCRibbonMainPanel, TRUE)
OPENMFC_CONSTANT(IsDrawTooltipImage_CMFCRibbonLinkCtrl, FALSE)
OPENMFC_CONSTANT(OnDrawMenuImage_CMFCRibbonLinkCtrl, FALSE)
OPENMFC_CONSTANT(GetParentWnd_CMFCBaseAccessibleObject, 0)
extern "C" CString* inline__GetToolTipText_CMFCRibbonLinkCtrl(const void* self, CString* result) {
    return new (result) CString(Member<CString>(self, 0x270));   // m_strLink
}

// CVSListBoxEditCtrl
extern "C" void inline__OnBrowse_CVSListBoxEditCtrl(void* self) {
    auto* list = Member<CVSListBoxBase*>(self, 0x158);   // m_pParentList
    if (!list) return;
    const HWND window = list->GetSafeHwnd();
    list->OnBrowse();
    if (::IsWindow(window)) ::SetFocus(window);
}
