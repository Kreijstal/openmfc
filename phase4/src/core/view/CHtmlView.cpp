// CHtmlView: a view that shows a web browser control.

#define OPENMFC_APPCORE_IMPL

#include "detail/ViewrichSupport.h"
#include <mshtmcid.h>
#include <docobj.h>
#include "detail/HtmlControlSite.h"
#include "detail/OleStorage.h"
#include "detail/CCmdTargetVirtualsSupport.h"
#include <climits>
#include <exdispid.h>
#include <shlobj.h>

extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" int MS_ABI impl__PreCreateWindow_CView__MEAAHAEAUtagCREATESTRUCTW___Z(CView*, CREATESTRUCTW*);
extern "C" int MS_ABI impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(CWnd*, MSG*);
extern "C" unsigned long MS_ABI impl__GetStyle_CWnd__QEBAKXZ(const CWnd* pThis);
extern "C" int MS_ABI impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(
    CWnd* pThis, const CWnd* pWndInsertAfter, int x, int y, int cx, int cy, unsigned int nFlags);
extern "C" void MS_ABI impl__AfxThrowUserException__YAXXZ();
extern "C" const void* MS_ABI impl__GetThisEventSinkMap_CCmdTarget__KAPEBUAFX_EVENTSINKMAP__XZ();

// Defined later in this file.
extern "C" long MS_ABI impl__ExecFormsCommand_CHtmlView__QEAAJKPEAUtagVARIANT__0_Z(CHtmlView*, unsigned long, VARIANT*, VARIANT*);
extern "C" long MS_ABI impl__QueryFormsCommand_CHtmlView__QEAAJKPEAH00_Z(CHtmlView*, unsigned long, int*, int*, int*);

using openmfc::detail::storage::Owner;
using openmfc::detail::storage::Query;

namespace {
constexpr UINT browserId = 0xe900;  // AFX_IDW_PANE_FIRST

Owner<IDispatch> BrowserDocument(IWebBrowser2* browser) {
    IDispatch* document = nullptr;
    if (browser) browser->get_Document(&document);
    return Owner<IDispatch>(document);
}

// The editing commands exist only for HTML pages, not for other documents in the browser.
Owner<IOleCommandTarget> PageCommands(IWebBrowser2* browser) {
    auto document = BrowserDocument(browser);
    auto page = Query<IHTMLDocument2>(document.get());
    return Query<IOleCommandTarget>(page.get());
}

template<class Interface, class T>
T ReadNumber(IWebBrowser2* browser, HRESULT (STDMETHODCALLTYPE Interface::*get)(T*)) {
    T value{};
    if (browser && FAILED((static_cast<Interface*>(browser)->*get)(&value))) impl__AfxThrowUserException__YAXXZ();
    return value;
}

// Yes is VARIANT_TRUE, as the browser reports it.
BOOL ReadFlag(IWebBrowser2* browser, HRESULT (STDMETHODCALLTYPE IWebBrowser2::*get)(VARIANT_BOOL*)) {
    VARIANT_BOOL value = VARIANT_FALSE;
    return browser && SUCCEEDED((browser->*get)(&value)) ? value : FALSE;
}

CString ReadString(IWebBrowser2* browser, HRESULT (STDMETHODCALLTYPE IWebBrowser2::*get)(BSTR*)) {
    BSTR value = nullptr;
    CString text;
    if (browser && SUCCEEDED((browser->*get)(&value))) text = value ? value : L"";
    ::SysFreeString(value);
    return text;
}

IDispatch* ReadObject(IWebBrowser2* browser, HRESULT (STDMETHODCALLTYPE IWebBrowser2::*get)(IDispatch**)) {
    IDispatch* value = nullptr;
    return browser && SUCCEEDED((browser->*get)(&value)) ? value : nullptr;
}

// The text of an event argument, empty for any other type.
CString EventText(const VARIANT* value) {
    return CString(value && value->vt == VT_BSTR && value->bstrVal ? value->bstrVal : L"");
}
} // namespace

// Symbol: ??0CHtmlView@@IEAA@XZ
extern "C" void* MS_ABI impl___0CHtmlView__IEAA_XZ(CHtmlView* pThis) {
    new (pThis) CHtmlView();
    return pThis;
}
// Symbol: ??1CHtmlView@@UEAA@XZ
extern "C" void MS_ABI impl___1CHtmlView__UEAA_XZ(CHtmlView* pThis) {
    pThis->CHtmlView::~CHtmlView();
}
// Symbol: ?Create@CHtmlView@@UEAAHPEB_W0KAEBUtagRECT@@PEAVCWnd@@IPEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__Create_CHtmlView__UEAAHPEB_W0KAEBUtagRECT__PEAVCWnd__IPEAUCCreateContext___Z(
    CHtmlView* pThis, const wchar_t* lpszClassName, const wchar_t* lpszWindowName,
    unsigned long dwStyle, const RECT& rect, CWnd* pParentWnd, unsigned int nID,
    CCreateContext* pContext) {
    return pThis->CHtmlView::Create(lpszClassName, lpszWindowName, dwStyle, rect,
                                     pParentWnd, nID, pContext);
}
// Symbol: ?OnDraw@CHtmlView@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CHtmlView__UEAAXPEAVCDC___Z(CHtmlView* pThis, CDC* pDC) {
    pThis->CHtmlView::OnDraw(pDC);
}
// Symbol: ?Navigate@CHtmlView@@QEAAXPEB_WK00PEAXK@Z
extern "C" void MS_ABI impl__Navigate_CHtmlView__QEAAXPEB_WK00PEAXK_Z(
    CHtmlView* pThis, const wchar_t* lpszURL, unsigned long dwFlags,
    const wchar_t* lpszTargetFrameName, const wchar_t* lpszHeaders,
    void* lpvPostData, unsigned long dwPostDataLen) {
    pThis->Navigate(lpszURL, dwFlags, lpszTargetFrameName, lpszHeaders,
                    lpvPostData, dwPostDataLen);
}
// Symbol: ?Navigate2@CHtmlView@@QEAAXPEB_WK00PEAXK@Z
extern "C" void MS_ABI impl__Navigate2_CHtmlView__QEAAXPEB_WK00PEAXK_Z(
    CHtmlView* pThis, const wchar_t* lpszURL, unsigned long dwFlags,
    const wchar_t* lpszTargetFrameName, const wchar_t* lpszHeaders,
    void* lpvPostData, unsigned long dwPostDataLen) {
    pThis->Navigate2(lpszURL, dwFlags, lpszTargetFrameName, lpszHeaders,
                     lpvPostData, dwPostDataLen);
}
// Symbol: ?Navigate2@CHtmlView@@QEAAXPEFAU_ITEMIDLIST@@KPEB_W@Z
extern "C" void MS_ABI impl__Navigate2_CHtmlView__QEAAXPEFAU_ITEMIDLIST__KPEB_W_Z(
    CHtmlView* pThis, LPITEMIDLIST pIDL, unsigned long dwFlags,
    const wchar_t* lpszTargetFrameName) {
    pThis->Navigate2(pIDL, dwFlags, lpszTargetFrameName);
}
// Symbol: ?GoBack@CHtmlView@@QEAAXXZ
extern "C" void MS_ABI impl__GoBack_CHtmlView__QEAAXXZ(CHtmlView* pThis) { pThis->GoBack(); }
// Symbol: ?GoForward@CHtmlView@@QEAAXXZ
extern "C" void MS_ABI impl__GoForward_CHtmlView__QEAAXXZ(CHtmlView* pThis) { pThis->GoForward(); }
// Symbol: ?GoHome@CHtmlView@@QEAAXXZ
extern "C" void MS_ABI impl__GoHome_CHtmlView__QEAAXXZ(CHtmlView* pThis) { pThis->GoHome(); }
// Symbol: ?GoSearch@CHtmlView@@QEAAXXZ
extern "C" void MS_ABI impl__GoSearch_CHtmlView__QEAAXXZ(CHtmlView* pThis) { pThis->GoSearch(); }
// Symbol: ?Stop@CHtmlView@@QEAAXXZ
extern "C" void MS_ABI impl__Stop_CHtmlView__QEAAXXZ(CHtmlView* pThis) { pThis->Stop(); }
// Symbol: ?Refresh@CHtmlView@@QEAAXXZ
extern "C" void MS_ABI impl__Refresh_CHtmlView__QEAAXXZ(CHtmlView* pThis) { pThis->Refresh(); }
// Symbol: ?Refresh2@CHtmlView@@QEAAXH@Z
extern "C" void MS_ABI impl__Refresh2_CHtmlView__QEAAXH_Z(CHtmlView* pThis, int nLevel) {
    pThis->Refresh2(nLevel);
}
// Symbol: ?GetBusy@CHtmlView@@QEBAHXZ
extern "C" int MS_ABI impl__GetBusy_CHtmlView__QEBAHXZ(const CHtmlView* pThis) {
    return pThis->GetBusy();
}
// Symbol: ?GetReadyState@CHtmlView@@QEBA?AW4tagREADYSTATE@@XZ
extern "C" READYSTATE MS_ABI impl__GetReadyState_CHtmlView__QEBA_AW4tagREADYSTATE__XZ(
    const CHtmlView* pThis) {
    return pThis->GetReadyState();
}
// Symbol: ?GetLocationName@CHtmlView@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetLocationName_CHtmlView__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CHtmlView* pThis, CString* pRet) {
    return new (pRet) CString(pThis->GetLocationName());
}
// Symbol: ?GetLocationURL@CHtmlView@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetLocationURL_CHtmlView__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CHtmlView* pThis, CString* pRet) {
    return new (pRet) CString(pThis->GetLocationURL());
}
// Symbol: ?GetFullName@CHtmlView@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetFullName_CHtmlView__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CHtmlView* pThis, CString* pRet) {
    return new (pRet) CString(pThis->GetFullName());
}
// Symbol: ?GetType@CHtmlView@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetType_CHtmlView__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CHtmlView* pThis, CString* pRet) {
    return new (pRet) CString(pThis->GetType());
}
// Symbol: ?GetHtmlDocument@CHtmlView@@QEBAPEAUIDispatch@@XZ
extern "C" IDispatch* MS_ABI impl__GetHtmlDocument_CHtmlView__QEBAPEAUIDispatch__XZ(
    const CHtmlView* pThis) {
    return pThis->GetHtmlDocument();
}
// Symbol: ?GetApplication@CHtmlView@@QEBAPEAUIDispatch@@XZ
extern "C" IDispatch* MS_ABI impl__GetApplication_CHtmlView__QEBAPEAUIDispatch__XZ(
    const CHtmlView* pThis) {
    return pThis->GetApplication();
}
// Symbol: ?GetContainer@CHtmlView@@QEBAPEAUIDispatch@@XZ
extern "C" IDispatch* MS_ABI impl__GetContainer_CHtmlView__QEBAPEAUIDispatch__XZ(
    const CHtmlView* pThis) {
    return pThis->GetContainer();
}
// Symbol: ?GetParentBrowser@CHtmlView@@QEBAPEAUIDispatch@@XZ
extern "C" IDispatch* MS_ABI impl__GetParentBrowser_CHtmlView__QEBAPEAUIDispatch__XZ(
    const CHtmlView* pThis) {
    return pThis->GetParentBrowser();
}
// Symbol: ?GetLeft@CHtmlView@@QEBAJXZ
extern "C" long MS_ABI impl__GetLeft_CHtmlView__QEBAJXZ(const CHtmlView* pThis) {
    return pThis->GetLeft();
}
// Symbol: ?GetTop@CHtmlView@@QEBAJXZ
extern "C" long MS_ABI impl__GetTop_CHtmlView__QEBAJXZ(const CHtmlView* pThis) {
    return pThis->GetTop();
}
// Symbol: ?GetWidth@CHtmlView@@QEBAJXZ
extern "C" long MS_ABI impl__GetWidth_CHtmlView__QEBAJXZ(const CHtmlView* pThis) {
    return pThis->GetWidth();
}
// Symbol: ?GetHeight@CHtmlView@@QEBAJXZ
extern "C" long MS_ABI impl__GetHeight_CHtmlView__QEBAJXZ(const CHtmlView* pThis) {
    return pThis->GetHeight();
}
// Symbol: ?GetVisible@CHtmlView@@QEBAHXZ
extern "C" int MS_ABI impl__GetVisible_CHtmlView__QEBAHXZ(const CHtmlView* pThis) {
    return pThis->GetVisible();
}
// Symbol: ?GetFullScreen@CHtmlView@@QEBAHXZ
extern "C" int MS_ABI impl__GetFullScreen_CHtmlView__QEBAHXZ(const CHtmlView* pThis) {
    return pThis->GetFullScreen();
}
// Symbol: ?GetMenuBar@CHtmlView@@QEBAHXZ
extern "C" int MS_ABI impl__GetMenuBar_CHtmlView__QEBAHXZ(const CHtmlView* pThis) {
    return pThis->GetMenuBar();
}
// Symbol: ?GetAddressBar@CHtmlView@@QEBAHXZ
extern "C" int MS_ABI impl__GetAddressBar_CHtmlView__QEBAHXZ(const CHtmlView* pThis) {
    return pThis->GetAddressBar();
}
// Symbol: ?GetStatusBar@CHtmlView@@QEBAHXZ
extern "C" int MS_ABI impl__GetStatusBar_CHtmlView__QEBAHXZ(const CHtmlView* pThis) {
    return pThis->GetStatusBar();
}
// Symbol: ?GetToolBar@CHtmlView@@QEBAHXZ
extern "C" int MS_ABI impl__GetToolBar_CHtmlView__QEBAHXZ(const CHtmlView* pThis) {
    return pThis->GetToolBar();
}
// Symbol: ?GetOffline@CHtmlView@@QEBAHXZ
extern "C" int MS_ABI impl__GetOffline_CHtmlView__QEBAHXZ(const CHtmlView* pThis) {
    return pThis->GetOffline();
}
// Symbol: ?GetSilent@CHtmlView@@QEBAHXZ
extern "C" int MS_ABI impl__GetSilent_CHtmlView__QEBAHXZ(const CHtmlView* pThis) {
    return pThis->GetSilent();
}
// Symbol: ?GetTheaterMode@CHtmlView@@QEBAHXZ
extern "C" int MS_ABI impl__GetTheaterMode_CHtmlView__QEBAHXZ(const CHtmlView* pThis) {
    return pThis->GetTheaterMode();
}
// Symbol: ?GetRegisterAsBrowser@CHtmlView@@QEBAHXZ
extern "C" int MS_ABI impl__GetRegisterAsBrowser_CHtmlView__QEBAHXZ(const CHtmlView* pThis) {
    return pThis->GetRegisterAsBrowser();
}
// Symbol: ?GetRegisterAsDropTarget@CHtmlView@@QEBAHXZ
extern "C" int MS_ABI impl__GetRegisterAsDropTarget_CHtmlView__QEBAHXZ(const CHtmlView* pThis) {
    return pThis->GetRegisterAsDropTarget();
}
// Symbol: ?GetTopLevelContainer@CHtmlView@@QEBAHXZ
extern "C" int MS_ABI impl__GetTopLevelContainer_CHtmlView__QEBAHXZ(const CHtmlView* pThis) {
    return pThis->GetTopLevelContainer();
}
// Symbol: ?ExecWB@CHtmlView@@QEAAXW4OLECMDID@@W4OLECMDEXECOPT@@PEAUtagVARIANT@@2@Z
extern "C" void MS_ABI impl__ExecWB_CHtmlView__QEAAXW4OLECMDID__W4OLECMDEXECOPT__PEAUtagVARIANT__2_Z(
    CHtmlView* pThis, OLECMDID cmdID, OLECMDEXECOPT cmdexecopt,
    VARIANT* pvaIn, VARIANT* pvaOut) {
    pThis->ExecWB(cmdID, cmdexecopt, pvaIn, pvaOut);
}
// Symbol: ?LoadFromResource@CHtmlView@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__LoadFromResource_CHtmlView__QEAAHPEB_W_Z(
    CHtmlView* pThis, const wchar_t* lpszResource) {
    return pThis->LoadFromResource(lpszResource);
}
// Symbol: ?LoadFromResource@CHtmlView@@QEAAHI@Z
extern "C" int MS_ABI impl__LoadFromResource_CHtmlView__QEAAHI_Z(
    CHtmlView* pThis, unsigned int nRes) {
    return pThis->LoadFromResource(nRes);
}
// Symbol: ?GetProperty@CHtmlView@@QEAAHPEB_WAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__GetProperty_CHtmlView__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CHtmlView* pThis, const wchar_t* lpszProperty, CString& strValue) {
    return pThis->GetProperty(lpszProperty, strValue);
}
// Symbol: ?PutProperty@CHtmlView@@QEAAXPEB_WAEBUtagVARIANT@@@Z
extern "C" void MS_ABI impl__PutProperty_CHtmlView__QEAAXPEB_WAEBUtagVARIANT___Z(
    CHtmlView* pThis, const wchar_t* lpszProperty, const VARIANT& vtValue) {
    pThis->PutProperty(lpszProperty, vtValue);
}
// Symbol: ?GetSource@CHtmlView@@UEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__GetSource_CHtmlView__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CHtmlView* pThis, CString& strRef) {
    return pThis->CHtmlView::GetSource(strRef);
}
// Symbol: ?OnGetOptionKeyPath@CHtmlView@@UEAAJPEAPEA_WK@Z
extern "C" long MS_ABI impl__OnGetOptionKeyPath_CHtmlView__UEAAJPEAPEA_WK_Z(
    CHtmlView* pThis, wchar_t** ppszKey, unsigned long dwReserved) {
    return pThis->CHtmlView::OnGetOptionKeyPath(ppszKey, dwReserved);
}
// Symbol: ?OnBeforeNavigate2@CHtmlView@@UEAAXPEB_WK0AEAVCByteArray@@0PEAH@Z
extern "C" void MS_ABI impl__OnBeforeNavigate2_CHtmlView__UEAAXPEB_WK0AEAVCByteArray__0PEAH_Z(
    CHtmlView* pThis, const wchar_t* lpszURL, unsigned long nFlags,
    const wchar_t* lpszTargetFrameName, CByteArray& baPostData,
    const wchar_t* lpszHeaders, BOOL* pbCancel) {
    pThis->CHtmlView::OnBeforeNavigate2(lpszURL, nFlags, lpszTargetFrameName,
                             baPostData, lpszHeaders, pbCancel);
}
// Symbol: ?OnNavigateComplete2@CHtmlView@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__OnNavigateComplete2_CHtmlView__UEAAXPEB_W_Z(
    CHtmlView* pThis, const wchar_t* lpszURL) {
    pThis->CHtmlView::OnNavigateComplete2(lpszURL);
}
// Symbol: ?OnDocumentComplete@CHtmlView@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__OnDocumentComplete_CHtmlView__UEAAXPEB_W_Z(
    CHtmlView* pThis, const wchar_t* lpszURL) {
    pThis->CHtmlView::OnDocumentComplete(lpszURL);
}
// Symbol: ?OnProgressChange@CHtmlView@@UEAAXJJ@Z
extern "C" void MS_ABI impl__OnProgressChange_CHtmlView__UEAAXJJ_Z(
    CHtmlView* pThis, long lProgress, long lProgressMax) {
    pThis->CHtmlView::OnProgressChange(lProgress, lProgressMax);
}
// Symbol: ?OnTitleChange@CHtmlView@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__OnTitleChange_CHtmlView__UEAAXPEB_W_Z(
    CHtmlView* pThis, const wchar_t* lpszText) {
    pThis->CHtmlView::OnTitleChange(lpszText);
}
// Symbol: ?OnStatusTextChange@CHtmlView@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__OnStatusTextChange_CHtmlView__UEAAXPEB_W_Z(
    CHtmlView* pThis, const wchar_t* lpszText) {
    pThis->CHtmlView::OnStatusTextChange(lpszText);
}
// Symbol: ?OnCommandStateChange@CHtmlView@@UEAAXJH@Z
extern "C" void MS_ABI impl__OnCommandStateChange_CHtmlView__UEAAXJH_Z(
    CHtmlView* pThis, long lCommand, int bEnable) {
    pThis->CHtmlView::OnCommandStateChange(lCommand, bEnable);
}
// Symbol: ?OnDownloadBegin@CHtmlView@@UEAAXXZ
extern "C" void MS_ABI impl__OnDownloadBegin_CHtmlView__UEAAXXZ(CHtmlView* pThis) {
    pThis->CHtmlView::OnDownloadBegin();
}
// Symbol: ?OnDownloadComplete@CHtmlView@@UEAAXXZ
extern "C" void MS_ABI impl__OnDownloadComplete_CHtmlView__UEAAXXZ(CHtmlView* pThis) {
    pThis->CHtmlView::OnDownloadComplete();
}
// Symbol: ?OnFullScreen@CHtmlView@@UEAAXH@Z
extern "C" void MS_ABI impl__OnFullScreen_CHtmlView__UEAAXH_Z(CHtmlView* pThis, int bFullScreen) {
    pThis->CHtmlView::OnFullScreen(bFullScreen);
}
// Symbol: ?OnMenuBar@CHtmlView@@UEAAXH@Z
extern "C" void MS_ABI impl__OnMenuBar_CHtmlView__UEAAXH_Z(CHtmlView* pThis, int bMenuBar) {
    pThis->CHtmlView::OnMenuBar(bMenuBar);
}
// Symbol: ?OnNavigateError@CHtmlView@@UEAAXPEB_W0KPEAH@Z
extern "C" void MS_ABI impl__OnNavigateError_CHtmlView__UEAAXPEB_W0KPEAH_Z(
    CHtmlView* pThis, const wchar_t* lpszURL, const wchar_t* lpszFrame,
    unsigned long dwError, BOOL* pbCancel) {
    pThis->CHtmlView::OnNavigateError(lpszURL, lpszFrame, dwError, pbCancel);
}
// Symbol: ?OnNewWindow2@CHtmlView@@UEAAXPEAPEAUIDispatch@@PEAH@Z
extern "C" void MS_ABI impl__OnNewWindow2_CHtmlView__UEAAXPEAPEAUIDispatch__PEAH_Z(
    CHtmlView* pThis, IDispatch** ppDisp, BOOL* bCancel) {
    pThis->CHtmlView::OnNewWindow2(ppDisp, bCancel);
}
// Symbol: ?OnPropertyChange@CHtmlView@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__OnPropertyChange_CHtmlView__UEAAXPEB_W_Z(
    CHtmlView* pThis, const wchar_t* lpszProperty) {
    pThis->CHtmlView::OnPropertyChange(lpszProperty);
}
// Symbol: ?OnQuit@CHtmlView@@UEAAXXZ
extern "C" void MS_ABI impl__OnQuit_CHtmlView__UEAAXXZ(CHtmlView* pThis) {
    pThis->CHtmlView::OnQuit();
}
// Symbol: ?OnStatusBar@CHtmlView@@UEAAXH@Z
extern "C" void MS_ABI impl__OnStatusBar_CHtmlView__UEAAXH_Z(CHtmlView* pThis, int bStatusBar) {
    pThis->CHtmlView::OnStatusBar(bStatusBar);
}
// Symbol: ?OnTheaterMode@CHtmlView@@UEAAXH@Z
extern "C" void MS_ABI impl__OnTheaterMode_CHtmlView__UEAAXH_Z(CHtmlView* pThis, int bTheaterMode) {
    pThis->CHtmlView::OnTheaterMode(bTheaterMode);
}
// Symbol: ?OnToolBar@CHtmlView@@UEAAXH@Z
extern "C" void MS_ABI impl__OnToolBar_CHtmlView__UEAAXH_Z(CHtmlView* pThis, int bToolBar) {
    pThis->CHtmlView::OnToolBar(bToolBar);
}
// Symbol: ?OnVisible@CHtmlView@@UEAAXH@Z
extern "C" void MS_ABI impl__OnVisible_CHtmlView__UEAAXH_Z(CHtmlView* pThis, int bVisible) {
    pThis->CHtmlView::OnVisible(bVisible);
}
// Symbol: ?OnTranslateUrl@CHtmlView@@UEAAJKPEA_WPEAPEA_W@Z
extern "C" long MS_ABI impl__OnTranslateUrl_CHtmlView__UEAAJKPEA_WPEAPEA_W_Z(
    CHtmlView* pThis, unsigned long dwTranslate, wchar_t* pchURLIn, wchar_t** ppchURLOut) {
    return pThis->CHtmlView::OnTranslateUrl(dwTranslate, pchURLIn, ppchURLOut);
}
namespace {
void UpdateEditCommand(CHtmlView* view, DWORD command, CCmdUI* ui) {
    BOOL enabled = FALSE;
    impl__QueryFormsCommand_CHtmlView__QEAAJKPEAH00_Z(view, command, nullptr, &enabled, nullptr);
    if (ui) ui->Enable(enabled);
}
}
// Symbol: ?OnUpdateEditCopy@CHtmlView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateEditCopy_CHtmlView__IEAAXPEAVCCmdUI___Z(CHtmlView* pThis, CCmdUI* ui) {
    UpdateEditCommand(pThis, IDM_COPY, ui);
}
// Symbol: ?OnUpdateEditCut@CHtmlView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateEditCut_CHtmlView__IEAAXPEAVCCmdUI___Z(CHtmlView* pThis, CCmdUI* ui) {
    UpdateEditCommand(pThis, IDM_CUT, ui);
}
// Symbol: ?OnUpdateEditPaste@CHtmlView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateEditPaste_CHtmlView__IEAAXPEAVCCmdUI___Z(CHtmlView* pThis, CCmdUI* ui) {
    UpdateEditCommand(pThis, IDM_PASTE, ui);
}
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CHtmlView__KAPEBUAFX_MSGMAP__XZ();
extern "C" const void* MS_ABI impl__GetThisEventSinkMap_CHtmlView__KAPEBUAFX_EVENTSINKMAP__XZ();
const AFX_MSGMAP* CHtmlView::GetMessageMap() const {
    return impl__GetThisMessageMap_CHtmlView__KAPEBUAFX_MSGMAP__XZ();
}
const AFX_EVENTSINKMAP* CHtmlView::GetEventSinkMap() const {
    return static_cast<const AFX_EVENTSINKMAP*>(impl__GetThisEventSinkMap_CHtmlView__KAPEBUAFX_EVENTSINKMAP__XZ());
}

CHtmlView::CHtmlView() = default;
CHtmlView::~CHtmlView() {
    if (m_pBrowser) m_pBrowser->Release();
}

BOOL CHtmlView::CreateControlSite(COleControlContainer* container, COleControlSite** site, UINT, REFCLSID) {
    if (!site) return FALSE;
    *site = openmfc::dhtml::NewViewSite(container);
    return TRUE;
}

BOOL CHtmlView::Create(LPCWSTR className, LPCWSTR title, DWORD style, const RECT& rect, CWnd* parent,
                       UINT id, CCreateContext* context) {
    m_pCreateContext = context;
    if (!CWnd::Create(className, title, style, rect, parent, id, context)) return FALSE;
    impl__AfxEnableControlContainer__YAXPEAVCOccManager___Z(nullptr);
    RECT client{};
    ::GetClientRect(m_hWnd, &client);
    if (m_wndBrowser.CreateControl(CLSID_WebBrowser, title, WS_CHILD | WS_VISIBLE, client, this, browserId)) {
        auto browser = openmfc::detail::storage::Query<IWebBrowser2>(m_wndBrowser.GetControlUnknown());
        if (browser) {
            if (m_pBrowser) m_pBrowser->Release();
            m_pBrowser = browser.release();
            return TRUE;
        }
    }
    DestroyWindow();
    return FALSE;
}
void CHtmlView::OnDraw(void*) {
    // The hosted WebBrowser paints itself.
}

namespace {
struct BrowserArgument : VARIANT {
    BrowserArgument() : VARIANT{} {}
    BrowserArgument(const BrowserArgument&) = delete;
    ~BrowserArgument() { ::VariantClear(this); }

    void String(LPCWSTR text) {
        vt = VT_BSTR;
        if (text && !(bstrVal = ::SysAllocString(text))) AfxThrowMemoryException();
    }

    void Bytes(const void* data, UINT count) {
        if (!data) return;
        auto* bytes = ::SafeArrayCreateVector(VT_UI1, 0, count);
        if (!bytes) AfxThrowMemoryException();
        vt = VT_ARRAY | VT_UI1;
        parray = bytes;
        if (count) std::memcpy(bytes->pvData, data, count);
    }
};
}

void openmfc::dhtml::Navigate(IWebBrowser2* browser, LPCWSTR url, DWORD flags, LPCWSTR target,
                              LPCWSTR headers, const void* data, DWORD size, bool secondVersion) {
    if (!browser) return;
    BrowserArgument location, options, frame, post, extra;
    location.String(url);
    frame.String(target);
    extra.String(headers);
    options.vt = VT_I4;
    options.lVal = flags;
    if (data && !size) size = static_cast<DWORD>(std::strlen(static_cast<const char*>(data)));
    post.Bytes(data, size);
    if (secondVersion) browser->Navigate2(&location, &options, &frame, &post, &extra);
    else browser->Navigate(location.bstrVal, &options, &frame, &post, &extra);
}

void CHtmlView::Navigate(LPCWSTR url, DWORD flags, LPCWSTR target, LPCWSTR headers, void* data, DWORD size) {
    openmfc::dhtml::Navigate(m_pBrowser, url ? url : L"", flags, target, headers, data, size);
}
void CHtmlView::Navigate2(LPITEMIDLIST item, DWORD flags, LPCWSTR target) {
    if (!m_pBrowser) return;
    BrowserArgument location, options, frame, empty;
    if (item) location.Bytes(item, ::ILGetSize(item));
    frame.String(target);
    options.vt = VT_I4;
    options.lVal = flags;
    m_pBrowser->Navigate2(&location, &options, &frame, &empty, &empty);
}
void CHtmlView::Navigate2(LPCWSTR url, DWORD flags, LPCWSTR target, LPCWSTR headers, void* data, DWORD size) {
    openmfc::dhtml::Navigate(m_pBrowser, url, flags, target, headers, data, size, true);
}
void CHtmlView::GoBack() { if (m_pBrowser) m_pBrowser->GoBack(); }
void CHtmlView::GoForward() { if (m_pBrowser) m_pBrowser->GoForward(); }
void CHtmlView::GoHome() { if (m_pBrowser) m_pBrowser->GoHome(); }
void CHtmlView::GoSearch() { if (m_pBrowser) m_pBrowser->GoSearch(); }
void CHtmlView::Stop() { if (m_pBrowser) m_pBrowser->Stop(); }
void CHtmlView::Refresh() { if (m_pBrowser) m_pBrowser->Refresh(); }
void CHtmlView::Refresh2(int nLevel) { if (m_pBrowser) { VARIANT v; v.vt = VT_I4; v.lVal = nLevel; m_pBrowser->Refresh2(&v); } }
BOOL CHtmlView::GetBusy() const { return ReadFlag(m_pBrowser, &IWebBrowser2::get_Busy); }
READYSTATE CHtmlView::GetReadyState() const { return ReadNumber(m_pBrowser, &IWebBrowser2::get_ReadyState); }
CString CHtmlView::GetLocationName() const { return ReadString(m_pBrowser, &IWebBrowser2::get_LocationName); }
CString CHtmlView::GetLocationURL() const { return ReadString(m_pBrowser, &IWebBrowser2::get_LocationURL); }
CString CHtmlView::GetFullName() const { return ReadString(m_pBrowser, &IWebBrowser2::get_FullName); }
CString CHtmlView::GetType() const { return ReadString(m_pBrowser, &IWebBrowser2::get_Type); }
LPDISPATCH CHtmlView::GetHtmlDocument() const { return BrowserDocument(m_pBrowser).release(); }
void CHtmlView::ExecWB(OLECMDID cmdID, OLECMDEXECOPT cmdexecopt,
                       VARIANT* pvaIn, VARIANT* pvaOut) {
    if (m_pBrowser) m_pBrowser->ExecWB(cmdID, cmdexecopt, pvaIn, pvaOut);
}
BOOL CHtmlView::LoadFromResource(const wchar_t* lpszResource) {
    wchar_t module[MAX_PATH];
    if (!m_pBrowser || !::GetModuleFileNameW(AfxGetInstanceHandle(), module, MAX_PATH)) return FALSE;
    CString url;
    url.Format(L"res://%s/%s", module, lpszResource);
    Navigate(url.GetString());
    return TRUE;
}
BOOL CHtmlView::LoadFromResource(UINT nRes) {
    CString name;
    name.Format(L"%u", nRes);
    return LoadFromResource(name.GetString());
}
void CHtmlView::Print() {
    if (m_pBrowser) {
        VARIANT vIn, vOut;
        VariantInit(&vIn); VariantInit(&vOut);
        m_pBrowser->ExecWB(OLECMDID_PRINT, OLECMDEXECOPT_DONTPROMPTUSER, &vIn, &vOut);
    }
}
void CHtmlView::PrintPreview() {
    if (m_pBrowser) {
        VARIANT vIn, vOut;
        VariantInit(&vIn); VariantInit(&vOut);
        m_pBrowser->ExecWB(OLECMDID_PRINTPREVIEW, OLECMDEXECOPT_DONTPROMPTUSER, &vIn, &vOut);
    }
}
void CHtmlView::OnBeforeNavigate2(const wchar_t*, DWORD, const wchar_t*, CByteArray&,
                                 const wchar_t*, BOOL* pbCancel) {
    if (pbCancel) *pbCancel = FALSE;
}
void CHtmlView::OnNavigateComplete2(const wchar_t*) {}
void CHtmlView::OnDocumentComplete(const wchar_t*) {}
void CHtmlView::OnProgressChange(long, long) {}
void CHtmlView::OnTitleChange(const wchar_t*) {}
void CHtmlView::OnStatusTextChange(const wchar_t* lpszText) {
    if (auto* frame = GetParentFrame()) frame->SetMessageText(lpszText);
}
void CHtmlView::OnCommandStateChange(long, BOOL) {}
void CHtmlView::OnDownloadBegin() {}
void CHtmlView::OnDownloadComplete() {}
void CHtmlView::OnFullScreen(BOOL) {}
void CHtmlView::OnMenuBar(BOOL) {}
void CHtmlView::OnNavigateError(const wchar_t*, const wchar_t*, DWORD, BOOL* pbCancel) {
    if (pbCancel) *pbCancel = FALSE;
}
void CHtmlView::OnNewWindow2(LPDISPATCH*, BOOL* bCancel) {
    if (bCancel) *bCancel = FALSE;
}
void CHtmlView::OnPropertyChange(const wchar_t*) {}
void CHtmlView::OnQuit() {}
void CHtmlView::OnStatusBar(BOOL) {}
void CHtmlView::OnTheaterMode(BOOL) {}
void CHtmlView::OnToolBar(BOOL) {}
void CHtmlView::OnVisible(BOOL) {}
HRESULT CHtmlView::OnTranslateUrl(DWORD, wchar_t*, wchar_t**) { return S_FALSE; }
BOOL CHtmlView::GetSource(CString& strRef) {
    auto document = BrowserDocument(m_pBrowser);
    auto page = Query<IPersistStreamInit>(document.get());
    if (!page) return FALSE;
    IStream* memory = nullptr;
    if (FAILED(::CreateStreamOnHGlobal(nullptr, TRUE, &memory))) return FALSE;
    Owner<IStream> stream(memory);
    if (FAILED(page->Save(stream.get(), FALSE))) return FALSE;
    STATSTG status{};
    HGLOBAL block = nullptr;
    if (FAILED(stream->Stat(&status, STATFLAG_NONAME)) || FAILED(::GetHGlobalFromStream(stream.get(), &block)))
        return FALSE;
    // The page is taken as ANSI text, whatever its encoding is.
    const auto size = static_cast<int>(status.cbSize.QuadPart);
    const auto* bytes = size > 0 ? static_cast<const char*>(::GlobalLock(block)) : nullptr;
    if (!bytes) return FALSE;
    const int length = ::MultiByteToWideChar(CP_ACP, 0, bytes, size, nullptr, 0);
    ::MultiByteToWideChar(CP_ACP, 0, bytes, size, strRef.GetBufferSetLength(length), length);
    strRef.ReleaseBuffer(length);
    ::GlobalUnlock(block);
    return TRUE;
}
HRESULT CHtmlView::OnGetOptionKeyPath(wchar_t**, DWORD) { return S_FALSE; }
LPDISPATCH CHtmlView::GetApplication() const { return ReadObject(m_pBrowser, &IWebBrowser2::get_Application); }
LPDISPATCH CHtmlView::GetContainer() const { return ReadObject(m_pBrowser, &IWebBrowser2::get_Container); }
LPDISPATCH CHtmlView::GetParentBrowser() const { return ReadObject(m_pBrowser, &IWebBrowser2::get_Parent); }
long CHtmlView::GetLeft() const { return ReadNumber(m_pBrowser, &IWebBrowser2::get_Left); }
long CHtmlView::GetTop() const { return ReadNumber(m_pBrowser, &IWebBrowser2::get_Top); }
long CHtmlView::GetWidth() const { return ReadNumber(m_pBrowser, &IWebBrowser2::get_Width); }
long CHtmlView::GetHeight() const { return ReadNumber(m_pBrowser, &IWebBrowser2::get_Height); }
BOOL CHtmlView::GetToolBar() const { return ReadNumber(m_pBrowser, &IWebBrowser2::get_ToolBar); }
BOOL CHtmlView::GetVisible() const { return ReadFlag(m_pBrowser, &IWebBrowser2::get_Visible); }
BOOL CHtmlView::GetFullScreen() const { return ReadFlag(m_pBrowser, &IWebBrowser2::get_FullScreen); }
BOOL CHtmlView::GetMenuBar() const { return ReadFlag(m_pBrowser, &IWebBrowser2::get_MenuBar); }
BOOL CHtmlView::GetAddressBar() const { return ReadFlag(m_pBrowser, &IWebBrowser2::get_AddressBar); }
BOOL CHtmlView::GetStatusBar() const { return ReadFlag(m_pBrowser, &IWebBrowser2::get_StatusBar); }
BOOL CHtmlView::GetOffline() const { return ReadFlag(m_pBrowser, &IWebBrowser2::get_Offline); }
BOOL CHtmlView::GetSilent() const { return ReadFlag(m_pBrowser, &IWebBrowser2::get_Silent); }
BOOL CHtmlView::GetTheaterMode() const { return ReadFlag(m_pBrowser, &IWebBrowser2::get_TheaterMode); }
BOOL CHtmlView::GetRegisterAsBrowser() const { return ReadFlag(m_pBrowser, &IWebBrowser2::get_RegisterAsBrowser); }
BOOL CHtmlView::GetRegisterAsDropTarget() const { return ReadFlag(m_pBrowser, &IWebBrowser2::get_RegisterAsDropTarget); }
BOOL CHtmlView::GetTopLevelContainer() const {
    // The only flag that is returned without looking at the result of the call.
    VARIANT_BOOL value = VARIANT_FALSE;
    if (m_pBrowser) m_pBrowser->get_TopLevelContainer(&value);
    return value;
}
BOOL CHtmlView::GetProperty(const wchar_t* lpszProperty, CString& strValue) {
    if (!m_pBrowser) return FALSE;
    BrowserArgument name, value;
    name.String(lpszProperty);
    value.vt = VT_BSTR;
    if (FAILED(m_pBrowser->GetProperty(name.bstrVal, &value))) return FALSE;
    strValue = value.vt == VT_BSTR && value.bstrVal ? value.bstrVal : L"";
    return TRUE;
}
void CHtmlView::PutProperty(const wchar_t* lpszProperty, const VARIANT& vtValue) {
    if (!m_pBrowser) return;
    BrowserArgument name;
    name.String(lpszProperty);
    m_pBrowser->PutProperty(name.bstrVal, vtValue);
}

extern "C" void MS_ABI impl__InvokeHelper_CWnd__QEAAXJGGPEAXPEBEZZ(
    CWnd*, DISPID, WORD, VARTYPE, void*, const BYTE*, ...);
// Symbol: ?GetProperty@CHtmlView@@QEAA?AVCOleVariant@@PEB_W@Z
extern "C" void* MS_ABI impl__GetProperty_CHtmlView__QEAA_AVCOleVariant__PEB_W_Z(
    CHtmlView* pThis, COleVariant* pRet, const wchar_t* lpszProperty) {
    new (pRet) COleVariant();
    constexpr BYTE types[] = {VT_BSTR, 0};
    impl__InvokeHelper_CWnd__QEAAXJGGPEAXPEBEZZ(
        pThis->GetControlWindow(), 303, DISPATCH_METHOD, VT_VARIANT, pRet, types, lpszProperty);
    return pRet;
}

// Symbol: ?Navigate2@CHtmlView@@QEAAXPEB_WKAEAVCByteArray@@00@Z
extern "C" void MS_ABI impl__Navigate2_CHtmlView__QEAAXPEB_WKAEAVCByteArray__00_Z(
    CHtmlView* pThis, const wchar_t* lpszURL, unsigned long dwFlags, CByteArray& baPostedData,
    const wchar_t* lpszTargetFrameName, const wchar_t* lpszHeader) {
    if (!pThis->m_pBrowser) return;
    BrowserArgument location, options, frame, post, extra;
    location.String(lpszURL);
    options.vt = VT_I4;
    options.lVal = static_cast<LONG>(dwFlags);
    frame.String(lpszTargetFrameName);
    extra.String(lpszHeader);
    // An empty array is passed as an array without elements.
    post.Bytes(baPostedData.GetSize() ? static_cast<const void*>(baPostedData.GetData()) : L"",
               static_cast<UINT>(baPostedData.GetSize()));
    pThis->m_pBrowser->Navigate2(&location, &options, &frame, &post, &extra);
}

// Symbol: ?BeforeNavigate2@CHtmlView@@MEAAXPEAUIDispatch@@PEAUtagVARIANT@@1111PEAF@Z
extern "C" void MS_ABI impl__BeforeNavigate2_CHtmlView__MEAAXPEAUIDispatch__PEAUtagVARIANT__1111PEAF_Z(
    CHtmlView* pThis, IDispatch* /*pDisp*/, VARIANT* URL, VARIANT* Flags, VARIANT* TargetFrameName,
    VARIANT* PostData, VARIANT* Headers, short* Cancel) {
    CByteArray data;
    const VARIANT* post = PostData && PostData->vt == (VT_VARIANT | VT_BYREF) ? PostData->pvarVal : nullptr;
    if (post && post->vt == (VT_ARRAY | VT_UI1) && post->parray) {
        const auto count = post->parray->rgsabound[0].cElements;
        data.SetSize(count);
        void* bytes = nullptr;
        if (count && SUCCEEDED(::SafeArrayAccessData(post->parray, &bytes))) {
            std::memcpy(data.GetData(), bytes, count);
            ::SafeArrayUnaccessData(post->parray);
        }
    }
    const DWORD flags = Flags && Flags->vt == VT_I4 ? static_cast<DWORD>(Flags->lVal) : 0;
    BOOL cancel = FALSE;
    pThis->OnBeforeNavigate2(EventText(URL).GetString(), flags, EventText(TargetFrameName).GetString(), data,
                             EventText(Headers).GetString(), &cancel);
    if (Cancel) *Cancel = cancel ? VARIANT_TRUE : VARIANT_FALSE;
}

// Symbol: ?CreateControlSite@CHtmlView@@UEAAHPEAVCOleControlContainer@@PEAPEAVCOleControlSite@@IAEBU_GUID@@@Z
extern "C" int MS_ABI impl__CreateControlSite_CHtmlView__UEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z(
    CHtmlView* pThis, COleControlContainer* pContainer, COleControlSite** ppSite,
    unsigned int nID, const GUID& clsid) {
    return pThis->CHtmlView::CreateControlSite(pContainer, ppSite, nID, clsid);
}

// Symbol: ?DocumentComplete@CHtmlView@@MEAAXPEAUIDispatch@@PEAUtagVARIANT@@@Z
extern "C" void MS_ABI impl__DocumentComplete_CHtmlView__MEAAXPEAUIDispatch__PEAUtagVARIANT___Z(
    CHtmlView* pThis, IDispatch* /*pDisp*/, VARIANT* URL) {
    pThis->OnDocumentComplete(EventText(URL).GetString());
}

// Symbol: ?ExecFormsCommand@CHtmlView@@QEAAJKPEAUtagVARIANT@@0@Z
extern "C" long MS_ABI impl__ExecFormsCommand_CHtmlView__QEAAJKPEAUtagVARIANT__0_Z(
    CHtmlView* pThis, unsigned long dwCommandID, VARIANT* pVarIn, VARIANT* pVarOut) {
    auto target = PageCommands(pThis->m_pBrowser);
    if (!target) return E_FAIL;
    return target->Exec(&CGID_MSHTML, dwCommandID, OLECMDEXECOPT_DONTPROMPTUSER, pVarIn, pVarOut);
}

// Symbol: ?NavigateComplete2@CHtmlView@@MEAAXPEAUIDispatch@@PEAUtagVARIANT@@@Z
extern "C" void MS_ABI impl__NavigateComplete2_CHtmlView__MEAAXPEAUIDispatch__PEAUtagVARIANT___Z(
    CHtmlView* pThis, IDispatch* /*pDisp*/, VARIANT* URL) {
    pThis->OnNavigateComplete2(EventText(URL).GetString());
}

// Symbol: ?NavigateError@CHtmlView@@MEAAXPEAUIDispatch@@PEAUtagVARIANT@@11PEAF@Z
extern "C" void MS_ABI impl__NavigateError_CHtmlView__MEAAXPEAUIDispatch__PEAUtagVARIANT__11PEAF_Z(
    CHtmlView* pThis, IDispatch* /*pDisp*/, VARIANT* pvURL, VARIANT* pvFrame, VARIANT* pvStatusCode, short* pvbCancel) {
    const DWORD status = pvStatusCode && pvStatusCode->vt == VT_I4 ? static_cast<DWORD>(pvStatusCode->lVal) : 0;
    BOOL cancel = FALSE;
    pThis->OnNavigateError(EventText(pvURL).GetString(), EventText(pvFrame).GetString(), status, &cancel);
    if (pvbCancel) *pvbCancel = cancel ? VARIANT_TRUE : VARIANT_FALSE;
}

// Symbol: ?OnDestroy@CHtmlView@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CHtmlView__IEAAXXZ(CHtmlView*) {
    // Neither the inherited handlers nor the default procedure see the message.
}

// Symbol: ?OnDocWindowActivate@CHtmlView@@UEAAJH@Z
extern "C" long MS_ABI impl__OnDocWindowActivate_CHtmlView__UEAAJH_Z(CHtmlView*, int) {
    return S_OK;
}

// Symbol: ?OnDrawIconicThumbnailOrLivePreview@CHtmlView@@UEAAXAEAVCDC@@VCRect@@VCSize@@HAEAH@Z
extern "C" void MS_ABI impl__OnDrawIconicThumbnailOrLivePreview_CHtmlView__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z(
    CHtmlView* pThis, CDC* pDC, const RECT* rect, long long /*szRequiredThumbnailSize*/,
    int /*bIsThumbnail*/, int* /*bAlphaChannelSet*/) {
    if (auto document = BrowserDocument(pThis->m_pBrowser))
        ::OleDraw(document.get(), DVASPECT_CONTENT, pDC->GetSafeHdc(), rect);
}

// Symbol: ?OnEditCopy@CHtmlView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditCopy_CHtmlView__IEAAXXZ(CHtmlView* pThis) {
    impl__ExecFormsCommand_CHtmlView__QEAAJKPEAUtagVARIANT__0_Z(pThis, IDM_COPY, nullptr, nullptr);
}
// Symbol: ?OnEditCut@CHtmlView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditCut_CHtmlView__IEAAXXZ(CHtmlView* pThis) {
    impl__ExecFormsCommand_CHtmlView__QEAAJKPEAUtagVARIANT__0_Z(pThis, IDM_CUT, nullptr, nullptr);
}
// Symbol: ?OnEditPaste@CHtmlView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditPaste_CHtmlView__IEAAXXZ(CHtmlView* pThis) {
    impl__ExecFormsCommand_CHtmlView__QEAAJKPEAUtagVARIANT__0_Z(pThis, IDM_PASTE, nullptr, nullptr);
}

// Symbol: ?OnEnableModeless@CHtmlView@@UEAAJH@Z
extern "C" long MS_ABI impl__OnEnableModeless_CHtmlView__UEAAJH_Z(CHtmlView*, int) {
    return S_OK;
}

// Symbol: ?OnFilePrint@CHtmlView@@QEAAXXZ
extern "C" void MS_ABI impl__OnFilePrint_CHtmlView__QEAAXXZ(CHtmlView* pThis) {
    auto document = BrowserDocument(pThis->m_pBrowser);
    if (auto target = Query<IOleCommandTarget>(document.get()))
        target->Exec(nullptr, OLECMDID_PRINT, OLECMDEXECOPT_DODEFAULT, nullptr, nullptr);
}

// Symbol: ?OnFilterDataObject@CHtmlView@@UEAAJPEAUIDataObject@@PEAPEAU2@@Z
extern "C" long MS_ABI impl__OnFilterDataObject_CHtmlView__UEAAJPEAUIDataObject__PEAPEAU2__Z(
    CHtmlView*, IDataObject* /*pDataObject*/, IDataObject** /*ppDataObject*/) {
    return S_FALSE;
}

// Symbol: ?OnFrameWindowActivate@CHtmlView@@UEAAJH@Z
extern "C" long MS_ABI impl__OnFrameWindowActivate_CHtmlView__UEAAJH_Z(CHtmlView*, int) {
    return S_OK;
}

// Symbol: ?OnGetDropTarget@CHtmlView@@UEAAJPEAUIDropTarget@@PEAPEAU2@@Z
extern "C" long MS_ABI impl__OnGetDropTarget_CHtmlView__UEAAJPEAUIDropTarget__PEAPEAU2__Z(
    CHtmlView*, IDropTarget* /*pDropTarget*/, IDropTarget** /*ppDropTarget*/) {
    return S_FALSE;
}

// Symbol: ?OnGetExternal@CHtmlView@@UEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__OnGetExternal_CHtmlView__UEAAJPEAPEAUIDispatch___Z(CHtmlView*, IDispatch** /*lppDispatch*/) {
    return S_FALSE;
}

// Symbol: ?OnGetHostInfo@CHtmlView@@UEAAJPEAU_DOCHOSTUIINFO@@@Z
extern "C" long MS_ABI impl__OnGetHostInfo_CHtmlView__UEAAJPEAU_DOCHOSTUIINFO___Z(CHtmlView*, DOCHOSTUIINFO* /*pInfo*/) {
    return S_OK;
}

// Symbol: ?OnHideUI@CHtmlView@@UEAAJXZ
extern "C" long MS_ABI impl__OnHideUI_CHtmlView__UEAAJXZ(CHtmlView*) {
    return S_OK;
}

// Symbol: ?OnPaint@CHtmlView@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CHtmlView__IEAAXXZ(CHtmlView* pThis) {
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnResizeBorder@CHtmlView@@UEAAJPEBUtagRECT@@PEAUIOleInPlaceUIWindow@@H@Z
extern "C" long MS_ABI impl__OnResizeBorder_CHtmlView__UEAAJPEBUtagRECT__PEAUIOleInPlaceUIWindow__H_Z(
    CHtmlView*, const RECT* /*prcBorder*/, IOleInPlaceUIWindow* /*pUIWindow*/, int /*fFrameWindow*/) {
    return S_OK;
}

// Symbol: ?OnShowContextMenu@CHtmlView@@UEAAJKPEAUtagPOINT@@PEAUIUnknown@@PEAUIDispatch@@@Z
extern "C" long MS_ABI impl__OnShowContextMenu_CHtmlView__UEAAJKPEAUtagPOINT__PEAUIUnknown__PEAUIDispatch___Z(
    CHtmlView*, unsigned long /*dwID*/, POINT* /*ppt*/, IUnknown* /*pcmdtReserved*/, IDispatch* /*pdispReserved*/) {
    return S_FALSE;
}

// Symbol: ?OnShowUI@CHtmlView@@UEAAJKPEAUIOleInPlaceActiveObject@@PEAUIOleCommandTarget@@PEAUIOleInPlaceFrame@@PEAUIOleInPlaceUIWindow@@@Z
extern "C" long MS_ABI impl__OnShowUI_CHtmlView__UEAAJKPEAUIOleInPlaceActiveObject__PEAUIOleCommandTarget__PEAUIOleInPlaceFrame__PEAUIOleInPlaceUIWindow___Z(
    CHtmlView*, unsigned long /*dwID*/, IOleInPlaceActiveObject* /*pActiveObject*/,
    IOleCommandTarget* /*pCommandTarget*/, IOleInPlaceFrame* /*pFrame*/, IOleInPlaceUIWindow* /*pDoc*/) {
    return S_FALSE;
}

// Symbol: ?OnSize@CHtmlView@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CHtmlView__IEAAXIHH_Z(CHtmlView* pThis, unsigned int nType, int cx, int cy) {
    pThis->CScrollView::OnSize(nType, cx, cy);
    auto& browser = pThis->m_wndBrowser;
    if (!browser.GetSafeHwnd()) return;
    RECT rect{};
    ::GetClientRect(pThis->GetSafeHwnd(), &rect);
    ::AdjustWindowRectEx(&rect, impl__GetStyle_CWnd__QEBAKXZ(&browser), FALSE, WS_EX_CLIENTEDGE);
    impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(&browser, nullptr, rect.left, rect.top,
        rect.right - rect.left, rect.bottom - rect.top, SWP_NOACTIVATE | SWP_NOZORDER);
}

// Symbol: ?OnTranslateAccelerator@CHtmlView@@UEAAJPEAUtagMSG@@PEBU_GUID@@K@Z
extern "C" long MS_ABI impl__OnTranslateAccelerator_CHtmlView__UEAAJPEAUtagMSG__PEBU_GUID__K_Z(
    CHtmlView*, MSG* /*lpMsg*/, const GUID* /*pguidCmdGroup*/, unsigned long /*nCmdID*/) {
    return S_FALSE;
}

// Symbol: ?OnUpdateUI@CHtmlView@@UEAAJXZ
extern "C" long MS_ABI impl__OnUpdateUI_CHtmlView__UEAAJXZ(CHtmlView*) {
    return S_OK;
}

// Symbol: ?PreCreateWindow@CHtmlView@@UEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CHtmlView__UEAAHAEAUtagCREATESTRUCTW___Z(CHtmlView* pThis, CREATESTRUCTW* cs) {
    // The browser covers the view, which must not paint over it.
    cs->style |= WS_CLIPCHILDREN;
    return impl__PreCreateWindow_CView__MEAAHAEAUtagCREATESTRUCTW___Z(pThis, cs);
}

// Symbol: ?PreTranslateMessage@CHtmlView@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CHtmlView__UEAAHPEAUtagMSG___Z(CHtmlView* pThis, MSG* pMsg) {
    if (impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(pThis, pMsg)) return TRUE;
    // The accelerators of the program have priority over those of the page.
    for (auto* frame = pThis->GetParentFrame(); frame; frame = frame->GetParentFrame())
        if (frame->PreTranslateMessage(pMsg)) return TRUE;
    auto active = Query<IOleInPlaceActiveObject>(pThis->m_pBrowser);
    return active && active->TranslateAccelerator(pMsg) == S_OK;
}

// Symbol: ?QueryFormsCommand@CHtmlView@@QEAAJKPEAH00@Z
extern "C" long MS_ABI impl__QueryFormsCommand_CHtmlView__QEAAJKPEAH00_Z(
    CHtmlView* pThis, unsigned long dwCommandID, int* pbSupported, int* pbEnabled, int* pbChecked) {
    auto target = PageCommands(pThis->m_pBrowser);
    if (!target) return E_FAIL;
    OLECMD command{dwCommandID, 0};
    HRESULT hr = target->QueryStatus(&CGID_MSHTML, 1, &command, nullptr);
    if (FAILED(hr)) return hr;
    if (pbSupported) *pbSupported = (command.cmdf & OLECMDF_SUPPORTED) != 0;
    if (pbEnabled) *pbEnabled = (command.cmdf & OLECMDF_ENABLED) != 0;
    if (pbChecked) *pbChecked = (command.cmdf & OLECMDF_LATCHED) != 0;
    return hr;
}

// Symbol: ?QueryStatusWB@CHtmlView@@QEBA?AW4OLECMDF@@W4OLECMDID@@@Z
extern "C" OLECMDF MS_ABI impl__QueryStatusWB_CHtmlView__QEBA_AW4OLECMDF__W4OLECMDID___Z(const CHtmlView* pThis, OLECMDID cmdID) {
    OLECMDF status{};
    if (pThis->m_pBrowser && FAILED(pThis->m_pBrowser->QueryStatusWB(cmdID, &status)))
        impl__AfxThrowUserException__YAXXZ();
    return status;
}

namespace {
// The dispatcher calls the entries as functions of the view.
template<auto Method> struct BrowserEvent;
template<class... Args, void (CHtmlView::*Method)(Args...)>
struct BrowserEvent<Method> {
    static void MS_ABI Invoke(CHtmlView* view, Args... args) { (view->*Method)(args...); }
};

template<auto Method> AFX_EVENTSINKMAP_ENTRY Event(DISPID id, const char* parameters = nullptr) {
    AFX_EVENTSINKMAP_ENTRY entry{};
    entry.dispEntry.lpszName = L"";
    entry.dispEntry.lDispID = id;
    entry.dispEntry.lpszParams = parameters;
    entry.dispEntry.vt = VT_BOOL;
    entry.dispEntry.pfn = reinterpret_cast<void*>(&BrowserEvent<Method>::Invoke);
    entry.nCtrlIDFirst = browserId;
    entry.nCtrlIDLast = UINT_MAX;
    return entry;
}

AFX_EVENTSINKMAP_ENTRY LastEvent() {
    AFX_EVENTSINKMAP_ENTRY entry{};
    entry.dispEntry.lDispID = DISPID_UNKNOWN;
    entry.dispEntry.vt = VT_VOID;
    entry.dispEntry.nPropOffset = static_cast<size_t>(-1);
    entry.nCtrlIDFirst = UINT_MAX;
    return entry;
}

// Parameters: 03 long, 08 string, 09 IDispatch*, 0b BOOL, 49 IDispatch**, 4b BOOL*, 4c VARIANT*.
const AFX_EVENTSINKMAP_ENTRY browserEvents[] = {
    Event<&CHtmlView::OnStatusTextChange>(DISPID_STATUSTEXTCHANGE, "\x08"),
    Event<&CHtmlView::OnProgressChange>(DISPID_PROGRESSCHANGE, "\x03\x03"),
    Event<&CHtmlView::OnCommandStateChange>(DISPID_COMMANDSTATECHANGE, "\x03\x0b"),
    Event<&CHtmlView::OnDownloadBegin>(DISPID_DOWNLOADBEGIN),
    Event<&CHtmlView::OnDownloadComplete>(DISPID_DOWNLOADCOMPLETE),
    Event<&CHtmlView::OnTitleChange>(DISPID_TITLECHANGE, "\x08"),
    Event<&CHtmlView::NavigateComplete2>(DISPID_NAVIGATECOMPLETE2, "\x09\x4c"),
    Event<&CHtmlView::BeforeNavigate2>(DISPID_BEFORENAVIGATE2, "\x09\x4c\x4c\x4c\x4c\x4c\x4b"),
    Event<&CHtmlView::OnPropertyChange>(DISPID_PROPERTYCHANGE, "\x08"),
    Event<&CHtmlView::OnNewWindow2>(DISPID_NEWWINDOW2, "\x49\x4b"),
    Event<&CHtmlView::DocumentComplete>(DISPID_DOCUMENTCOMPLETE, "\x09\x4c"),
    Event<&CHtmlView::NavigateError>(DISPID_NAVIGATEERROR, "\x09\x4c\x4c\x4c\x4b"),
    Event<&CHtmlView::OnQuit>(DISPID_ONQUIT),
    Event<&CHtmlView::OnVisible>(DISPID_ONVISIBLE, "\x0b"),
    Event<&CHtmlView::OnToolBar>(DISPID_ONTOOLBAR, "\x0b"),
    Event<&CHtmlView::OnMenuBar>(DISPID_ONMENUBAR, "\x0b"),
    Event<&CHtmlView::OnStatusBar>(DISPID_ONSTATUSBAR, "\x0b"),
    Event<&CHtmlView::OnFullScreen>(DISPID_ONFULLSCREEN, "\x0b"),
    Event<&CHtmlView::OnTheaterMode>(DISPID_ONTHEATERMODE, "\x0b"),
    LastEvent(),
};
UINT browserEventCount = UINT_MAX;  // counted at the first use

const AFX_EVENTSINKMAP browserEventMap = {
    reinterpret_cast<const AFX_EVENTSINKMAP* (AFXAPI*)()>(
        &impl__GetThisEventSinkMap_CCmdTarget__KAPEBUAFX_EVENTSINKMAP__XZ),
    browserEvents, &browserEventCount};
}

// Symbol: ?GetEventSinkMap@CHtmlView@@MEBAPEBUAFX_EVENTSINKMAP@@XZ
extern "C" const void* MS_ABI impl__GetEventSinkMap_CHtmlView__MEBAPEBUAFX_EVENTSINKMAP__XZ(const CHtmlView*) {
    return &browserEventMap;
}

// Symbol: ?GetThisEventSinkMap@CHtmlView@@KAPEBUAFX_EVENTSINKMAP@@XZ
extern "C" const void* MS_ABI impl__GetThisEventSinkMap_CHtmlView__KAPEBUAFX_EVENTSINKMAP__XZ() {
    return &browserEventMap;
}

// Both tables derive directly from CFormView's message map.
using openmfc::dhtml::Handler;
namespace {
constexpr UINT print = 0xe107, printDirect = 0xe108;
constexpr UINT copy = 0xe122, cut = 0xe123, paste = 0xe125;
}
extern const AFX_MSGMAP_ENTRY CHtmlViewEntries[] = {
    {WM_SIZE, 0, 0, 0, AfxSig_vwii, Handler(&impl__OnSize_CHtmlView__IEAAXIHH_Z)},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, Handler(&impl__OnPaint_CHtmlView__IEAAXXZ)},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, Handler(&impl__OnDestroy_CHtmlView__IEAAXXZ)},
    {WM_COMMAND, 0, copy, copy, AfxSigCmd_v, Handler(&impl__OnEditCopy_CHtmlView__IEAAXXZ)},
    {WM_COMMAND, UINT_MAX, copy, copy, AfxSigCmdUI, Handler(&impl__OnUpdateEditCopy_CHtmlView__IEAAXPEAVCCmdUI___Z)},
    {WM_COMMAND, 0, cut, cut, AfxSigCmd_v, Handler(&impl__OnEditCut_CHtmlView__IEAAXXZ)},
    {WM_COMMAND, UINT_MAX, cut, cut, AfxSigCmdUI, Handler(&impl__OnUpdateEditCut_CHtmlView__IEAAXPEAVCCmdUI___Z)},
    {WM_COMMAND, 0, paste, paste, AfxSigCmd_v, Handler(&impl__OnEditPaste_CHtmlView__IEAAXXZ)},
    {WM_COMMAND, UINT_MAX, paste, paste, AfxSigCmdUI, Handler(&impl__OnUpdateEditPaste_CHtmlView__IEAAXPEAVCCmdUI___Z)},
    {WM_COMMAND, 0, print, print, AfxSigCmd_v, Handler(&impl__OnFilePrint_CHtmlView__QEAAXXZ)},
    {}
};
extern "C" void MS_ABI impl__OnPaint_CHtmlEditView__QEAAXXZ(void*);
extern const AFX_MSGMAP_ENTRY CHtmlEditViewEntries[] = {
    {WM_COMMAND, 0, print, print, AfxSigCmd_v, Handler(&impl__OnFilePrint_CHtmlView__QEAAXXZ)},
    {WM_COMMAND, 0, printDirect, printDirect, AfxSigCmd_v, Handler(&impl__OnFilePrint_CHtmlView__QEAAXXZ)},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, Handler(&impl__OnPaint_CHtmlEditView__QEAAXXZ)},
    {WM_SIZE, 0, 0, 0, AfxSig_vwii, Handler(&impl__OnSize_CHtmlView__IEAAXIHH_Z)},
    {}
};
