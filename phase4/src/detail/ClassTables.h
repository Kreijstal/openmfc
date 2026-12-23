#pragma once
// Virtual tables of classes that have no C++ definition in this library.
//
// Their constructors are exported C functions that build the base class and set
// the members. The virtual functions are exports as well. ClassTableData.cpp
// lists them for each class; the complete table with its type information is
// put together when the first object needs it.

namespace openmfc::detail::tables {
using Function = void (*)();

struct Override {
    unsigned slot;
    Function function;
};

struct Class {
    const char* name;           // as in type information, ".?AV...@@"
    void* const* baseTable;     // table of a base class that is defined in C++,
    const Class* baseClass;     // or a base class of this kind
    unsigned baseSlots;
    unsigned slots;
    const Override* overrides;
    unsigned overrideCount;
    unsigned destructorSlot;
    void* (*destructor)(void* object, unsigned flags);
    mutable void** table;
};

// The table for objects of this class.
void** Table(const Class& type);

// A constructor function creates one of these first. When the function returns,
// the object has the table of its class.
class InstallOnReturn {
public:
    InstallOnReturn(void* object, const Class& type) : object_(object), type_(type) {}
    ~InstallOnReturn() {
        if (object_) *static_cast<void***>(object_) = Table(type_);
    }
    InstallOnReturn(const InstallOnReturn&) = delete;
    InstallOnReturn& operator=(const InstallOnReturn&) = delete;

private:
    void* object_;
    const Class& type_;
};

// The classes, in ClassTableData.cpp.
namespace of {
extern const Class CArchiveStream;
extern const Class CAsyncMonikerFile;
extern const Class CChevronOwnerDrawMenu;
extern const Class CCmdTarget;
extern const Class CCommandManager;
extern const Class CContextMenuManager;
extern const Class CDHtmlControlSink;
extern const Class CDHtmlElementEventSink;
extern const Class CDataRecoveryHandler;
extern const Class CDialogEx;
extern const Class CDialogImpl;
extern const Class CDocManager;
extern const Class CDockContext;
extern const Class CDockState;
extern const Class CDockablePaneAdapter;
extern const Class CDockingManager;
extern const Class CDockingPanesRow;
extern const Class CDrawingManager;
extern const Class CFrameImpl;
extern const Class CFullScreenImpl;
extern const Class CHeaderCtrl;
extern const Class CHtmlEditDoc;
extern const Class CKeyboardManager;
extern const Class CMDIClientAreaWnd;
extern const Class CMDITabProxyWnd;
extern const Class CMFCAcceleratorKey;
extern const Class CMFCAcceleratorKeyAssignCtrl;
extern const Class CMFCBaseAccessibleObject;
extern const Class CMFCCaptionButtonEx;
extern const Class CMFCCaptionMenuButton;
extern const Class CMFCCmdUsageCount;
extern const Class CMFCControlBarImpl;
extern const Class CMFCCustomizeButton;
extern const Class CMFCCustomizeMenuButton;
extern const Class CMFCDragFrameImpl;
extern const Class CMFCDropDownListBox;
extern const Class CMFCEditBrowseCtrl;
extern const Class CMFCFilterChunkValueImpl;
extern const Class CMFCHeaderCtrl;
extern const Class CMFCKeyMapDialog;
extern const Class CMFCListCtrl;
extern const Class CMFCMaskedEdit;
extern const Class CMFCMousePropertyPage;
extern const Class CMFCOutlookBar;
extern const Class CMFCOutlookBarPaneAdapter;
extern const Class CMFCOutlookBarTabCtrl;
extern const Class CMFCOutlookBarToolBar;
extern const Class CMFCPreviewCtrlImpl;
extern const Class CMFCPropertyGridColorProperty;
extern const Class CMFCPropertyGridFileProperty;
extern const Class CMFCPropertyGridFontProperty;
extern const Class CMFCPropertyGridToolTipCtrl;
extern const Class CMFCPropertyPage;
extern const Class CMFCPropertySheet;
extern const Class CMFCPropertySheetCategoryInfo;
extern const Class CMFCReBar;
extern const Class CMFCRibbonCaptionButton;
extern const Class CMFCRibbonCmdUI;
extern const Class CMFCRibbonCollector;
extern const Class CMFCRibbonConstructor;
extern const Class CMFCRibbonContextCaption;
extern const Class CMFCRibbonCustomizeDialog;
extern const Class CMFCRibbonCustomizePropertyPage;
extern const Class CMFCRibbonDefaultPanelButton;
extern const Class CMFCRibbonGalleryMenuButton;
extern const Class CMFCRibbonInfo;
extern const Class CMFCRibbonInfoLoader;
extern const Class CMFCRibbonKeyboardCustomizeDialog;
extern const Class CMFCRibbonLaunchButton;
extern const Class CMFCRibbonLinkCtrl;
extern const Class CMFCRibbonMainPanel;
extern const Class CMFCRibbonMainPanelButton;
extern const Class CMFCRibbonMiniToolBar;
extern const Class CMFCRibbonPanelMenu;
extern const Class CMFCRibbonPanelMenuBar;
extern const Class CMFCRibbonQuickAccessToolBar;
extern const Class CMFCRibbonTabsGroup;
extern const Class CMFCRibbonUndoButton;
extern const Class CMFCShellListCtrl;
extern const Class CMFCShellTreeCtrl;
extern const Class CMFCSpinButtonCtrl;
extern const Class CMFCTasksPaneFrameWnd;
extern const Class CMFCToolBarComboBoxEdit;
extern const Class CMFCToolBarEditCtrl;
extern const Class CMFCToolBarImages;
extern const Class CMFCToolBarSpinEditBoxButton;
extern const Class CMFCToolBarsCommandsListBox;
extern const Class CMFCToolBarsCommandsPropertyPage;
extern const Class CMFCToolBarsCustomizeDialog;
extern const Class CMFCToolBarsKeyboardPropertyPage;
extern const Class CMFCToolBarsOptionsPropertyPage;
extern const Class CMFCToolBarsToolsPropertyPage;
extern const Class CMFCVisualManagerBitmapCache;
extern const Class CMFCWindowsManagerDialog;
extern const Class CMenuTearOffManager;
extern const Class CMonikerFile;
extern const Class CMouseManager;
extern const Class CObject;
extern const Class COleControlLock;
extern const Class COleDocIPFrameWnd;
extern const Class COleDocIPFrameWndEx;
extern const Class COleIPFrameWndEx;
extern const Class COleMessageFilter;
extern const Class COleTemplateServer;
extern const Class COleUILinkInfo;
extern const Class CPaneContainer;
extern const Class CPaneContainerManager;
extern const Class CPaneDialog;
extern const Class CPngImage;
extern const Class CPreviewDC;
extern const Class CPreviewViewEx;
extern const Class CPtrList;
extern const Class CRecentDockSiteInfo;
extern const Class CRecentPaneContainerInfo;
extern const Class CRectTracker;
extern const Class CSmartDockingGroupGuide;
extern const Class CSmartDockingGroupGuidesManager;
extern const Class CSmartDockingGroupGuidesWnd;
extern const Class CSmartDockingHighlighterWnd;
extern const Class CSmartDockingInfo;
extern const Class CSmartDockingManager;
extern const Class CSmartDockingStandaloneGuide;
extern const Class CSmartDockingStandaloneGuideWnd;
extern const Class CSplitterWndEx;
extern const Class CStdioFile;
extern const Class CTagManager;
extern const Class CTooltipManager;
extern const Class CUserToolsManager;
extern const Class CVSListBoxEditCtrl;
}
}
