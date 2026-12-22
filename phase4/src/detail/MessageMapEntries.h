#pragma once
#include "openmfc/afxwin.h"
#include <cstddef>
#include <cstring>

namespace openmfc::message_maps {
// The layout of AFX_MSGMAP_ENTRY, with plain pointers.
struct Entry {
    UINT message, code, id, lastId;
    const void* signature;   // an AfxSig value, or the variable that holds a registered message
    const void* handler;

    constexpr Entry() : message(0), code(0), id(0), lastId(0), signature(nullptr), handler(nullptr) {}
    template<class Handler> Entry(UINT m, UINT c, UINT first, UINT last, UINT_PTR sig, Handler* function)
        : message(m), code(c), id(first), lastId(last), signature(reinterpret_cast<const void*>(sig)),
          handler(reinterpret_cast<const void*>(function)) {}
    template<class Handler> Entry(UINT m, UINT c, UINT first, UINT last, const UINT* registered, Handler* function)
        : message(m), code(c), id(first), lastId(last), signature(registered),
          handler(reinterpret_cast<const void*>(function)) {}
};
static_assert(sizeof(Entry) == sizeof(AFX_MSGMAP_ENTRY));
static_assert(offsetof(Entry, signature) == offsetof(AFX_MSGMAP_ENTRY, nSig));
static_assert(offsetof(Entry, handler) == offsetof(AFX_MSGMAP_ENTRY, pfn));

inline const AFX_MSGMAP_ENTRY* Entries(const Entry* table) { return reinterpret_cast<const AFX_MSGMAP_ENTRY*>(table); }

// An exported function as the handler of an entry in an ordinary message map.
template<class Function> AFX_PMSG Handler(Function* function) {
    AFX_PMSG handler;
    static_assert(sizeof handler == sizeof function);
    std::memcpy(&handler, &function, sizeof handler);
    return handler;
}

extern const Entry CAutoHideDockSite[];
extern const Entry CBasePane[];
extern const Entry CCommonDialog[];
extern const Entry CDockSite[];
extern const Entry CDockablePaneAdapter[];
extern const Entry CDocument[];
extern const Entry CDummyDockablePane[];
extern const Entry CFrameWndEx[];
extern const Entry CMDIChildWnd[];
extern const Entry CMDIFrameWnd[];
extern const Entry CMDIFrameWndEx[];
extern const Entry CMFCColorPopupMenu[];
extern const Entry CMFCDropDownListBox[];
extern const Entry CMFCEditBrowseCtrl[];
extern const Entry CMFCHeaderCtrl[];
extern const Entry CMFCKeyMapDialog[];
extern const Entry CMFCListCtrl[];
extern const Entry CMFCMaskedEdit[];
extern const Entry CMFCMenuBar[];
extern const Entry CMFCMousePropertyPage[];
extern const Entry CMFCOutlookBarPaneAdapter[];
extern const Entry CMFCOutlookBarTabCtrl[];
extern const Entry CMFCOutlookBarToolBar[];
extern const Entry CMFCPreviewCtrlImpl[];
extern const Entry CMFCPrintPreviewToolBar[];
extern const Entry CMFCPropertyGridCtrl[];
extern const Entry CMFCPropertyGridToolTipCtrl[];
extern const Entry CMFCPropertyPage[];
extern const Entry CMFCPropertySheet[];
extern const Entry CMFCPropertySheetListBox[];
extern const Entry CMFCReBar[];
extern const Entry CMFCRibbonBar[];
extern const Entry CMFCRibbonCommandsListBox[];
extern const Entry CMFCRibbonCustomizePropertyPage[];
extern const Entry CMFCRibbonKeyTip[];
extern const Entry CMFCRibbonKeyboardCustomizeDialog[];
extern const Entry CMFCRibbonPanelMenu[];
extern const Entry CMFCRibbonPanelMenuBar[];
extern const Entry CMFCRibbonStatusBar[];
extern const Entry CMFCShadowWnd[];
extern const Entry CMFCShellListCtrl[];
extern const Entry CMFCShellTreeCtrl[];
extern const Entry CMFCSpinButtonCtrl[];
extern const Entry CMFCStatusBar[];
extern const Entry CMFCTasksPane[];
extern const Entry CMFCTasksPaneFrameWnd[];
extern const Entry CMFCTasksPaneToolBar[];
extern const Entry CMFCToolBarComboBoxEdit[];
extern const Entry CMFCToolBarDateTimeCtrlImpl[];
extern const Entry CMFCToolBarEditCtrl[];
extern const Entry CMFCToolBarsCommandsListBox[];
extern const Entry CMFCToolBarsCommandsPropertyPage[];
extern const Entry CMFCToolBarsCustomizeDialog[];
extern const Entry CMFCToolBarsKeyboardPropertyPage[];
extern const Entry CMFCToolBarsOptionsPropertyPage[];
extern const Entry CMFCToolTipCtrl[];
extern const Entry CMFCWindowsManagerDialog[];
extern const Entry COleDBRecordView[];
extern const Entry COlePropertyPage[];
extern const Entry COleResizeBar[];
extern const Entry COleServerDoc[];
extern const Entry COutlookOptionsDlg[];
extern const Entry CPaneDialog[];
extern const Entry CPaneTrackingWnd[];
extern const Entry CPreviewViewEx[];
extern const Entry CPrintDialog[];
extern const Entry CReBar[];
extern const Entry CScreenWnd[];
extern const Entry CSmartDockingHighlighterWnd[];
extern const Entry CSplitButton[];
extern const Entry CSplitterWnd[];
extern const Entry CStatusBar[];
extern const Entry CToolBarCtrl[];
extern const Entry CWinApp[];
}

#define OPENMFC_EXPORTED_HANDLER(message, code, first, last, signature, function) \
    {message, code, first, last, signature, openmfc::message_maps::Handler(function)},

// BEGIN_MESSAGE_MAP takes the map of the C++ base class, which is that of a more
// distant class if the base declares none. This uses the exported map.
#define OPENMFC_BEGIN_MESSAGE_MAP(theClass, baseClass) \
    extern "C" const AFX_MSGMAP* impl__GetThisMessageMap_##baseClass##__KAPEBUAFX_MSGMAP__XZ(); \
    const AFX_MSGMAP* theClass::GetMessageMap() const { return GetThisMessageMap(); } \
    const AFX_MSGMAP* AFXAPI theClass::GetThisMessageMap() { \
        using ThisClass = theClass; \
        struct TheBaseClass { \
            static const AFX_MSGMAP* GetThisMessageMap() { \
                return impl__GetThisMessageMap_##baseClass##__KAPEBUAFX_MSGMAP__XZ(); \
            } \
        }; \
        static const AFX_MSGMAP_ENTRY entries[] = {
