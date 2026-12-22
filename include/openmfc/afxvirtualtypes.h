#pragma once
// Names that only appear in the signatures of virtual functions. The virtual
// functions are declared so that every class has the vtable of the public
// headers; the types themselves are defined where they are used.
#include <windows.h>
#include <commctrl.h>
#include <ole2.h>
#include <olectl.h>
#include <richedit.h>
#include <richole.h>
#include <commdlg.h>
#include <mshtmhst.h>

enum AFX_CS_STATUS : int;
enum AFX_DOCK_METHOD : int;
enum AFX_DOCK_TYPE : int;
enum AFX_PREDOCK_STATE : int;
enum AFX_RibbonCategoryColor : int;
enum AFX_SMARTDOCK_THEME : int;

struct AFX_EVENTMAP;
class CControlFrameWnd;
class CDumpContext;
class CMFCCaptionMenuButton;
class CMFCEditBrowseCtrl;
class CMFCPropertySheet;
class CMFCRibbonCmdUI;
class CMFCRibbonColorButton;
class CMFCRibbonCommandsListBox;
class CMFCRibbonGalleryIcon;
class CMFCRibbonLaunchButton;
class CMFCRibbonLinkCtrl;
class CMFCRibbonPanelMenu;
class CMFCRibbonPanelMenuBar;
class CMFCRibbonRichEditCtrl;
class CMFCRibbonQuickAccessToolBar;
class CMFCRibbonKeyTip;
class CMFCStatusBarPaneInfo;
class CMFCToolTipCtrl;
class CMFCToolBarComboBoxEdit;
class CMFCToolBarDateTimeCtrlImpl;
struct CMFCToolBarInfo;
class CPaneContainerManager;
class CRibbonCategoryScroll;
class CSettingsStore;
class CSplitterWndEx;
