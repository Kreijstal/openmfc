// Independent x64 client that creates one object of every class with a public
// constructor in the library. The object has to be of that class: its virtual
// table, type information and runtime class. It must fit in the size that the
// headers give it, and it can be deleted.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxdisp.h>
#include <afxctl.h>
#include <afxcmn.h>
#include <afxcview.h>
#include <afxdlgs.h>
#include <afxdb.h>
#include <afxhtml.h>
#include <afxdhtml.h>
#include <afxcontrolbars.h>
#include <afx.h>
#include <afxacceleratorkey.h>
#include <afxacceleratorkeyassignctrl.h>
#include <afxaccessibility.h>
#include <afxadv.h>
#include <afxanimationcontroller.h>
#include <afxanimationhelper.h>
#include <afxautohidebar.h>
#include <afxautohidebutton.h>
#include <afxautohidedocksite.h>
#include <afxbasepane.h>
#include <afxbaseribbonelement.h>
#include <afxbasetabbedpane.h>
#include <afxbasetabctrl.h>
#include <afxbasetoolbar.h>
#include <afxbutton.h>
#include <afxcaptionbar.h>
#include <afxcaptionbutton.h>
#include <afxcaptionmenubutton.h>
#include <afxcmdusagecount.h>
#include <afxcoll.h>
#include <afxcolorbar.h>
#include <afxcolorbutton.h>
#include <afxcolordialog.h>
#include <afxcolormenubutton.h>
#include <afxcolorpickerctrl.h>
#include <afxcolorpopupmenu.h>
#include <afxcolorpropertysheet.h>
#include <afxcommandmanager.h>
#include <afxcontextmenumanager.h>
#include <afxcontrolbarutil.h>
#include <afxcontrolrenderer.h>
#include <afxconv.h>
#include <afxctrlcontainer.h>
#include <afxcustomcolorspropertypage.h>
#include <afxcustomizebutton.h>
#include <afxcustomizemenubutton.h>
#include <afxdatarecovery.h>
#include <afxdb_.h>
#include <afxdesktopalertdialog.h>
#include <afxdesktopalertwnd.h>
#include <afxdialogex.h>
#include <afxdialogimpl.h>
#include <afxdockablepane.h>
#include <afxdockablepaneadapter.h>
#include <afxdockingmanager.h>
#include <afxdockingpanesrow.h>
#include <afxdocksite.h>
#include <afxdocob.h>
#include <afxdragframeimpl.h>
#include <afxdrawmanager.h>
#include <afxdropdownlistbox.h>
#include <afxdropdowntoolbar.h>
#include <afxdtctl.h>
#include <afxeditbrowsectrl.h>
#include <afxfontcombobox.h>
#include <afxframeimpl.h>
#include <afxframewndex.h>
#include <afxfullscreenimpl.h>
#include <afxglobals.h>
#include <afxglobalutils.h>
#include <afxheaderctrl.h>
#include <afximageeditordialog.h>
#include <afximagepaintarea.h>
#include <afxinet.h>
#include <afxkeyboardmanager.h>
#include <afxkeymapdialog.h>
#include <afxlayout.h>
#include <afxlinkctrl.h>
#include <afxlistctrl.h>
#include <afxmaskededit.h>
#include <afxmdichildwndex.h>
#include <afxmdiclientareawnd.h>
#include <afxmdiframewndex.h>
#include <afxmenubar.h>
#include <afxmenubutton.h>
#include <afxmenuhash.h>
#include <afxmenuimages.h>
#include <afxmenutearoffmanager.h>
#include <afxmousemanager.h>
#include <afxmousepropertypage.h>
#include <afxmt.h>
#include <afxmultidoctemplateex.h>
#include <afxmultipaneframewnd.h>
#include <afxocc.h>
#include <afxodlgs.h>
#include <afxolecntrframewndex.h>
#include <afxoledb.h>
#include <afxoledocipframewndex.h>
#include <afxoleipframewndex.h>
#include <afxoleserverdocex.h>
#include <afxoutlookbar.h>
#include <afxoutlookbarpane.h>
#include <afxoutlookbarpaneadapter.h>
#include <afxoutlookbarpanebutton.h>
#include <afxoutlookbartabctrl.h>
#include <afxpane.h>
#include <afxpanecontainer.h>
#include <afxpanecontainermanager.h>
#include <afxpanedialog.h>
#include <afxpanedivider.h>
#include <afxpaneframewnd.h>
#include <afxplex_.h>
#include <afxpopupmenu.h>
#include <afxpopupmenubar.h>
#include <afxpreviewviewex.h>
#include <afxpriv.h>
#include <afxpriv2.h>
#include <afxpropertygridctrl.h>
#include <afxpropertygridtooltipctrl.h>
#include <afxpropertypage.h>
#include <afxpropertysheet.h>
#include <afxrebar.h>
#include <afxrebarstate.h>
#include <afxrecentdocksiteinfo.h>
#include <afxregpath.h>
#include <afxrendertarget.h>
#include <afxribbonbar.h>
#include <afxribbonbutton.h>
#include <afxribbonbuttonsgroup.h>
#include <afxribboncategory.h>
#include <afxribboncheckbox.h>
#include <afxribboncollector.h>
#include <afxribboncolorbutton.h>
#include <afxribboncombobox.h>
#include <afxribboncommandslistbox.h>
#include <afxribbonconstructor.h>
#include <afxribboncustomizedialog.h>
#include <afxribbonedit.h>
#include <afxribboninfo.h>
#include <afxribboninfoloader.h>
#include <afxribbonkeyboardcustomizedialog.h>
#include <afxribbonkeytip.h>
#include <afxribbonlabel.h>
#include <afxribbonlinkctrl.h>
#include <afxribbonmainpanel.h>
#include <afxribbonminitoolbar.h>
#include <afxribbonpalettegallery.h>
#include <afxribbonpanel.h>
#include <afxribbonpanelmenu.h>
#include <afxribbonprogressbar.h>
#include <afxribbonquickaccesstoolbar.h>
#include <afxribbonslider.h>
#include <afxribbonstatusbar.h>
#include <afxribbonstatusbarpane.h>
#include <afxribbonundobutton.h>
#include <afxrich.h>
#include <afxsettingsstore.h>
#include <afxshelllistctrl.h>
#include <afxshellmanager.h>
#include <afxshelltreectrl.h>
#include <afxshowallbutton.h>
#include <afxsmartdockingguide.h>
#include <afxsmartdockinghighlighterwnd.h>
#include <afxsmartdockingmanager.h>
#include <afxsock.h>
#include <afxsound.h>
#include <afxspinbuttonctrl.h>
#include <afxsplitterwndex.h>
#include <afxstandardcolorspropertypage.h>
#include <afxstatusbar.h>
#include <afxstr.h>
#include <afxtabbedpane.h>
#include <afxtabctrl.h>
#include <afxtabview.h>
#include <afxtagmanager.h>
#include <afxtaskdialog.h>
#include <afxtaskspane.h>
#include <afxtaskspaneframewnd.h>
#include <afxtempl.h>
#include <afxtoolbar.h>
#include <afxtoolbarbutton.h>
#include <afxtoolbarbuttoncustomizedialog.h>
#include <afxtoolbarbuttonslistbutton.h>
#include <afxtoolbarcomboboxbutton.h>
#include <afxtoolbardatetimectrl.h>
#include <afxtoolbardropsource.h>
#include <afxtoolbardroptarget.h>
#include <afxtoolbareditboxbutton.h>
#include <afxtoolbarfontcombobox.h>
#include <afxtoolbarimages.h>
#include <afxtoolbarmenubutton.h>
#include <afxtoolbarmenubuttonsbutton.h>
#include <afxtoolbarnamedialog.h>
#include <afxtoolbarscommandslistbox.h>
#include <afxtoolbarscustomizedialog.h>
#include <afxtoolbarskeyboardpropertypage.h>
#include <afxtoolbarslistcheckbox.h>
#include <afxtoolbarslistpropertypage.h>
#include <afxtoolbarsmenupropertypage.h>
#include <afxtoolbarsoptionspropertypage.h>
#include <afxtoolbarspineditboxbutton.h>
#include <afxtoolbarstoolspropertypage.h>
#include <afxtoolbarsystemmenubutton.h>
#include <afxtooltipctrl.h>
#include <afxtooltipmanager.h>
#include <afxusertool.h>
#include <afxusertoolsmanager.h>
#include <afxvisualmanager.h>
#include <afxvisualmanageroffice2003.h>
#include <afxvisualmanageroffice2007.h>
#include <afxvisualmanagerofficexp.h>
#include <afxvisualmanagervs2005.h>
#include <afxvisualmanagervs2008.h>
#include <afxvisualmanagerwindows.h>
#include <afxvisualmanagerwindows7.h>
#include <afxvslistbox.h>
#include <afxwinappex.h>
#include <afxwindowsmanagerdialog.h>
#include <afxwinverapi.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <new>
#include <string>
#include <type_traits>
#include <typeinfo>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); std::exit(1); } } while (0)

CWinApp app;
int classes = 0, failures = 0;

void Fail(const char* name, const char* text) {
    std::printf("%s %s\n", name, text);
    ++failures;
}

#undef new
template<class T>
void Create(const char* name) {
    if constexpr (std::is_default_constructible_v<T> && std::is_destructible_v<T>) {
        constexpr std::size_t kGuard = 4096;
        auto* memory = static_cast<unsigned char*>(std::malloc(sizeof(T) + kGuard));
        CHECK(memory);
        std::memset(memory, 0xcd, sizeof(T) + kGuard);
        T* object = ::new (static_cast<void*>(memory)) T;
        if (static_cast<void*>(object) != memory) {
            Fail(name, "has a constructor that does not return the object");
            object = reinterpret_cast<T*>(memory);
        }
        ++classes;
        const std::string type = typeid(*object).name();
        if (type != std::string("class ") + name) Fail(name, type.c_str());
        if constexpr (std::is_base_of_v<CObject, T>) {
            const CRuntimeClass* runtime = object->GetRuntimeClass();
            if (runtime != T::GetThisClass()) Fail(name, runtime->m_lpszClassName);
        }
        object->~T();
        for (std::size_t i = 0; i < kGuard; ++i) {
            if (memory[sizeof(T) + i] == 0xcd) continue;
            Fail(name, "is larger than in the headers");
            break;
        }
        std::free(memory);
        // The deleting destructor is in the table.
        T* other = new T;
        delete other;
    }
}

void CheckClasses() {
#define CLASS(name) Create<name>(#name);
    CLASS(CAnimationColor) CLASS(CAnimationController) CLASS(CAnimationPoint) CLASS(CAnimationRect)
    CLASS(CAnimationSize) CLASS(CAnimationValue) CLASS(CAnimationVariable) CLASS(CAsyncMonikerFile)
    CLASS(CAsyncSocket) CLASS(CAutoHideDockSite) CLASS(CBasePane) CLASS(CByteArray)
    CLASS(CChevronOwnerDrawMenu) CLASS(CColorDialog) CLASS(CCommandLineInfo) CLASS(CContextMenuManager)
    CLASS(CDBException) CLASS(CDBVariant) CLASS(CDC) CLASS(CDCRenderTarget) CLASS(CDHtmlControlSink)
    CLASS(CDHtmlDialog) CLASS(CDWordArray) CLASS(CDatabase) CLASS(CDialog) CLASS(CDialogBar) CLASS(CDialogEx)
    CLASS(CDocItem) CLASS(CDocManager) CLASS(CDockBar) CLASS(CDockSite) CLASS(CDockState) CLASS(CDockablePane)
    CLASS(CDockablePaneAdapter) CLASS(CDockingManager) CLASS(CEditView) CLASS(CEvent) CLASS(CFile)
    CLASS(CFileFind) CLASS(CFindReplaceDialog) CLASS(CFolderPickerDialog) CLASS(CFontDialog) CLASS(CFrameWnd)
    CLASS(CFrameWndEx) CLASS(CGestureConfig) CLASS(CGlobalUtils) CLASS(CHtmlEditCtrl) CLASS(CHtmlEditView)
    CLASS(CHtmlView) CLASS(CHwndRenderTarget) CLASS(CImageList) CLASS(CInternetSession)
    CLASS(CKeyboardManager) CLASS(CLongBinary) CLASS(CMDIChildWnd) CLASS(CMDIChildWndEx)
    CLASS(CMDIClientAreaWnd) CLASS(CMDIFrameWnd) CLASS(CMDIFrameWndEx) CLASS(CMDITabProxyWnd)
    CLASS(CMFCAcceleratorKey) CLASS(CMFCAcceleratorKeyAssignCtrl) CLASS(CMFCAutoHideBar)
    CLASS(CMFCAutoHideButton) CLASS(CMFCBaseAccessibleObject) CLASS(CMFCBaseToolBar)
    CLASS(CMFCBaseVisualManager) CLASS(CMFCButton) CLASS(CMFCCaptionBar) CLASS(CMFCCaptionButton)
    CLASS(CMFCCaptionMenuButton) CLASS(CMFCCmdUsageCount) CLASS(CMFCColorBar) CLASS(CMFCColorButton)
    CLASS(CMFCColorDialog) CLASS(CMFCColorMenuButton) CLASS(CMFCColorPickerCtrl) CLASS(CMFCControlRenderer)
    CLASS(CMFCCustomColorsPropertyPage) CLASS(CMFCCustomizeButton) CLASS(CMFCCustomizeMenuButton)
    CLASS(CMFCDesktopAlertDialog) CLASS(CMFCDesktopAlertWnd) CLASS(CMFCDragFrameImpl) CLASS(CMFCDropDownFrame)
    CLASS(CMFCDropDownListBox) CLASS(CMFCDropDownToolbarButton) CLASS(CMFCDynamicLayout)
    CLASS(CMFCEditBrowseCtrl) CLASS(CMFCFilterChunkValueImpl) CLASS(CMFCFontComboBox) CLASS(CMFCHeaderCtrl)
    CLASS(CMFCLinkCtrl) CLASS(CMFCListCtrl) CLASS(CMFCMaskedEdit) CLASS(CMFCMenuBar) CLASS(CMFCMenuButton)
    CLASS(CMFCMousePropertyPage) CLASS(CMFCOutlookBar) CLASS(CMFCOutlookBarPane)
    CLASS(CMFCOutlookBarPaneAdapter) CLASS(CMFCOutlookBarPaneButton) CLASS(CMFCOutlookBarTabCtrl)
    CLASS(CMFCPopupMenu) CLASS(CMFCPopupMenuBar) CLASS(CMFCPreviewCtrlImpl) CLASS(CMFCPropertyGridCtrl)
    CLASS(CMFCPropertyGridToolTipCtrl) CLASS(CMFCPropertyPage) CLASS(CMFCPropertySheet) CLASS(CMFCReBar)
    CLASS(CMFCRibbonBar) CLASS(CMFCRibbonButton) CLASS(CMFCRibbonButtonsGroup) CLASS(CMFCRibbonCaptionButton)
    CLASS(CMFCRibbonCategory) CLASS(CMFCRibbonCheckBox) CLASS(CMFCRibbonCmdUI) CLASS(CMFCRibbonColorButton)
    CLASS(CMFCRibbonComboBox) CLASS(CMFCRibbonContextCaption) CLASS(CMFCRibbonDefaultPanelButton)
    CLASS(CMFCRibbonEdit) CLASS(CMFCRibbonFontComboBox) CLASS(CMFCRibbonGallery) CLASS(CMFCRibbonGalleryIcon)
    CLASS(CMFCRibbonGalleryMenuButton) CLASS(CMFCRibbonInfo) CLASS(CMFCRibbonLabel)
    CLASS(CMFCRibbonLaunchButton) CLASS(CMFCRibbonLinkCtrl) CLASS(CMFCRibbonMainPanel)
    CLASS(CMFCRibbonMainPanelButton) CLASS(CMFCRibbonMiniToolBar) CLASS(CMFCRibbonPanel)
    CLASS(CMFCRibbonProgressBar) CLASS(CMFCRibbonQuickAccessToolBar) CLASS(CMFCRibbonSeparator)
    CLASS(CMFCRibbonSlider) CLASS(CMFCRibbonStatusBar) CLASS(CMFCRibbonStatusBarPane) CLASS(CMFCRibbonTab)
    CLASS(CMFCRibbonTabsGroup) CLASS(CMFCRibbonUndoButton) CLASS(CMFCShadowRenderer) CLASS(CMFCShellListCtrl)
    CLASS(CMFCShellTreeCtrl) CLASS(CMFCShowAllButton) CLASS(CMFCSpinButtonCtrl)
    CLASS(CMFCStandardColorsPropertyPage) CLASS(CMFCStatusBar) CLASS(CMFCTabCtrl) CLASS(CMFCTasksPane)
    CLASS(CMFCTasksPaneFrameWnd) CLASS(CMFCToolBar) CLASS(CMFCToolBarButton)
    CLASS(CMFCToolBarButtonsListButton) CLASS(CMFCToolBarComboBoxButton) CLASS(CMFCToolBarDateTimeCtrl)
    CLASS(CMFCToolBarDropSource) CLASS(CMFCToolBarDropTarget) CLASS(CMFCToolBarEditBoxButton)
    CLASS(CMFCToolBarFontComboBox) CLASS(CMFCToolBarFontSizeComboBox) CLASS(CMFCToolBarImages)
    CLASS(CMFCToolBarMenuButton) CLASS(CMFCToolBarMenuButtonsButton) CLASS(CMFCToolBarNameDialog)
    CLASS(CMFCToolBarSpinEditBoxButton) CLASS(CMFCToolBarSystemMenuButton) CLASS(CMFCToolBarsCommandsListBox)
    CLASS(CMFCToolBarsCommandsPropertyPage) CLASS(CMFCToolBarsKeyboardPropertyPage)
    CLASS(CMFCToolBarsListCheckBox) CLASS(CMFCToolBarsListPropertyPage) CLASS(CMFCToolBarsMenuPropertyPage)
    CLASS(CMFCToolBarsOptionsPropertyPage) CLASS(CMFCToolBarsToolsPropertyPage) CLASS(CMFCToolTipCtrl)
    CLASS(CMFCVisualManager) CLASS(CMFCVisualManagerBitmapCache) CLASS(CMFCVisualManagerOffice2003)
    CLASS(CMFCVisualManagerOffice2007) CLASS(CMFCVisualManagerOfficeXP) CLASS(CMFCVisualManagerVS2005)
    CLASS(CMFCVisualManagerVS2008) CLASS(CMFCVisualManagerWindows) CLASS(CMFCVisualManagerWindows7)
    CLASS(CMapPtrToPtr) CLASS(CMapPtrToWord) CLASS(CMapStringToOb) CLASS(CMapStringToPtr)
    CLASS(CMapStringToString) CLASS(CMapWordToOb) CLASS(CMapWordToPtr) CLASS(CMemFile) CLASS(CMenuHash)
    CLASS(CMenuTearOffManager) CLASS(CMetaFileDC) CLASS(CMiniDockFrameWnd) CLASS(CMiniFrameWnd)
    CLASS(CMouseManager) CLASS(CMultiPageDHtmlDialog) CLASS(CMultiPaneFrameWnd) CLASS(CMutex) CLASS(CObArray)
    CLASS(CObList) CLASS(COleClientItem) CLASS(COleDataSource) CLASS(COleDocIPFrameWnd)
    CLASS(COleDocIPFrameWndEx) CLASS(COleDocObjectItem) CLASS(COleDocument) CLASS(COleDropSource)
    CLASS(COleDropTarget) CLASS(COleIPFrameWnd) CLASS(COleIPFrameWndEx) CLASS(COleInsertDialog)
    CLASS(COleLinkingDoc) CLASS(COleMessageFilter) CLASS(COlePasteSpecialDialog) CLASS(COleResizeBar)
    CLASS(COleServerDocEx) CLASS(COleStreamFile) CLASS(COleTemplateServer) CLASS(CPageSetupDialog)
    CLASS(CPane) CLASS(CPaneContainer) CLASS(CPaneContainerManager) CLASS(CPaneDialog) CLASS(CPaneDivider)
    CLASS(CPaneFrameWnd) CLASS(CPngImage) CLASS(CPreviewDC) CLASS(CPreviewView) CLASS(CPreviewViewEx)
    CLASS(CPrintDialogEx) CLASS(CPropertyPage) CLASS(CPropertySheet) CLASS(CPtrArray) CLASS(CPtrList)
    CLASS(CReBar) CLASS(CRecentPaneContainerInfo) CLASS(CRecordset) CLASS(CRenderTarget)
    CLASS(CRichEditCntrItem) CLASS(CRichEditView) CLASS(CSemaphore) CLASS(CSettingsStore) CLASS(CSharedFile)
    CLASS(CShellManager) CLASS(CSmartDockingGroupGuide) CLASS(CSmartDockingGroupGuidesManager)
    CLASS(CSmartDockingHighlighterWnd) CLASS(CSmartDockingInfo) CLASS(CSmartDockingManager)
    CLASS(CSmartDockingStandaloneGuide) CLASS(CSmartDockingStandaloneGuideWnd) CLASS(CSocket)
    CLASS(CSocketWnd) CLASS(CSplitterWnd) CLASS(CSplitterWndEx) CLASS(CStatusBar) CLASS(CStdioFile)
    CLASS(CStringArray) CLASS(CStringList) CLASS(CTabView) CLASS(CTabbedPane) CLASS(CTagManager)
    CLASS(CToolBar) CLASS(CToolTipCtrl) CLASS(CTooltipManager) CLASS(CUIntArray) CLASS(CUserTool)
    CLASS(CUserToolsManager) CLASS(CVSListBox) CLASS(CVSListBoxEditCtrl) CLASS(CWinThread) CLASS(CWnd)
    CLASS(CWordArray)
#undef CLASS
}

// Members that inline functions of the headers read.
void CheckMembers() {
    CTagManager tags(L"<A>1</A>");
    CHECK(!tags.IsEmpty() && !std::wcscmp(tags.GetBuffer(), L"<A>1</A>"));
    tags.SetBuffer(L"");
    CHECK(tags.IsEmpty());
    CMenuTearOffManager menus;
    CHECK(!*menus.GetRegPath());
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0));
    CheckClasses();
    CheckMembers();
    std::printf("%d classes, %d failures\n", classes, failures);
    CHECK(classes > 200 && !failures);
    std::puts("Class table tests passed");
    std::fflush(stdout);
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
