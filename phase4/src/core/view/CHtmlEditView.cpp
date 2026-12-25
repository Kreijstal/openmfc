// CHtmlEditView: a browser whose page can be edited. Commands of the frame are
// handed to the page through its IOleCommandTarget.
#define OPENMFC_APPCORE_IMPL
#include "detail/ViewrichSupport.h"
#include "detail/OleStorage.h"
#include <docobj.h>
#include <mshtml.h>

using openmfc::detail::storage::Owner;
using openmfc::detail::storage::Query;

extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CHtmlEditView__KAPEBUAFX_MSGMAP__XZ();
extern CRuntimeClass classCHtmlEditView;

class CHtmlEditView : public CHtmlView {
public:
    CRuntimeClass* GetRuntimeClass() const override { return &classCHtmlEditView; }
    const AFX_MSGMAP* GetMessageMap() const override {
        return impl__GetThisMessageMap_CHtmlEditView__KAPEBUAFX_MSGMAP__XZ();
    }
    BOOL Create(LPCWSTR className, LPCWSTR title, DWORD style, const RECT& rect, CWnd* parent,
                UINT id, CCreateContext* context) override;
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override;
    void OnNavigateComplete2(LPCWSTR url) override;
    BOOL OnPreparePrinting(void*) override { return TRUE; }   // the browser prints by itself

    // Virtual functions in the order of the public headers.
    virtual LPCTSTR GetStartDocument();
    virtual UINT GetDHtmlCommandMapping(UINT id, BOOL& hasHandler, UINT& elementType);
    virtual BOOL ExecHandler(UINT id);

    Owner<IHTMLDocument2> Page() const;

private:
    Owner<IOleCommandTarget> CommandTarget() const { return Query<IOleCommandTarget>(Page().get()); }
    DWORD QueryStatus(UINT command) const;
};
static_assert(sizeof(CHtmlEditView) == sizeof(CHtmlView));

namespace {
// Values of afxhtml.h.
constexpr UINT invalidCommand = 0xffffffff;              // AFX_INVALID_DHTML_CMD_ID
constexpr UINT checkBoxElement = 1, radioElement = 2;    // AFX_UI_ELEMTYPE_CHECBOX, AFX_UI_ELEMTYPE_RADIO
constexpr int updateCommandUI = -1;                      // CN_UPDATE_COMMAND_UI

// The command group of the browser's editor, CGID_MSHTML of mshtmhst.h.
constexpr GUID editorCommands = {0xde4ba900, 0x59ca, 0x11cf, {0x95, 0x92, 0x44, 0x45, 0x53, 0x54, 0, 0}};
}

Owner<IHTMLDocument2> CHtmlEditView::Page() const {
    IDispatch* document = nullptr;
    if (!m_pBrowser || m_pBrowser->get_Document(&document) != S_OK) return nullptr;
    const Owner<IDispatch> owner(document);
    IHTMLDocument2* page = nullptr;
    if (!document || document->QueryInterface(IID_PPV_ARGS(&page)) != S_OK) return nullptr;
    return Owner<IHTMLDocument2>(page);
}

BOOL CHtmlEditView::Create(LPCWSTR className, LPCWSTR title, DWORD style, const RECT& rect, CWnd* parent,
                           UINT id, CCreateContext* context) {
    if (!CHtmlView::Create(className, title, style, rect, parent, id, context)) return FALSE;
    if (LPCWSTR start = GetStartDocument()) Navigate(start);
    return TRUE;
}

LPCTSTR CHtmlEditView::GetStartDocument() { return L"about:blank"; }

// The base class knows no commands. A derived view fills in the command map of
// the BEGIN_DHTMLEDITING_CMDMAP macros.
UINT CHtmlEditView::GetDHtmlCommandMapping(UINT, BOOL& hasHandler, UINT& elementType) {
    hasHandler = FALSE;
    elementType = 0;
    return invalidCommand;
}

BOOL CHtmlEditView::ExecHandler(UINT) { return FALSE; }

// Without an answer from the page the command counts as disabled.
DWORD CHtmlEditView::QueryStatus(UINT command) const {
    const auto target = CommandTarget();
    OLECMD state{command, 0};
    return target && target->QueryStatus(&editorCommands, 1, &state, nullptr) == S_OK ? state.cmdf : 0;
}

BOOL CHtmlEditView::OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) {
    BOOL hasHandler = FALSE;
    UINT elementType = 0;
    const UINT command = GetDHtmlCommandMapping(id, hasHandler, elementType);
    if (command == invalidCommand) return CHtmlView::OnCmdMsg(id, code, extra, info);

    const DWORD status = QueryStatus(command);
    if (code == updateCommandUI) {
        if (auto* ui = static_cast<CCmdUI*>(extra)) {
            const BOOL on = (status & OLECMDF_LATCHED) != 0;
            ui->Enable((status & (OLECMDF_ENABLED | OLECMDF_LATCHED)) != 0);
            if (elementType == checkBoxElement) ui->SetCheck(on);
            else if (elementType == radioElement) ui->SetRadio(on);
        }
    } else if (status & OLECMDF_ENABLED) {
        if (hasHandler) return ExecHandler(id);
        if (const auto target = CommandTarget())
            target->Exec(&editorCommands, command, OLECMDEXECOPT_DODEFAULT, nullptr, nullptr);
    }
    return TRUE;
}

// Each new page has to be made editable again.
void CHtmlEditView::OnNavigateComplete2(LPCWSTR) {
    const auto page = Page();
    if (!page) return;
    BSTR on = ::SysAllocString(L"On");
    if (!on) AfxThrowMemoryException();
    page->put_designMode(on);
    ::SysFreeString(on);
}

namespace {
CHtmlEditView* View(void* object) { return static_cast<CHtmlEditView*>(object); }
}

// Symbol: ??0CHtmlEditView@@QEAA@XZ
extern "C" void* MS_ABI impl___0CHtmlEditView__QEAA_XZ(void* pThis) {
    return ::new (pThis) CHtmlEditView();
}
// Symbol: ??1CHtmlEditView@@UEAA@XZ
extern "C" void MS_ABI impl___1CHtmlEditView__UEAA_XZ(void* pThis) {
    View(pThis)->CHtmlEditView::~CHtmlEditView();
}
// Symbol: ?Create@CHtmlEditView@@UEAAHPEB_W0KAEBUtagRECT@@PEAVCWnd@@IPEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__Create_CHtmlEditView__UEAAHPEB_W0KAEBUtagRECT__PEAVCWnd__IPEAUCCreateContext___Z(
    void* pThis, const wchar_t* lpszClassName, const wchar_t* lpszWindowName, unsigned long dwStyle,
    const RECT* rect, CWnd* pParentWnd, unsigned int nID, CCreateContext* pContext) {
    return View(pThis)->CHtmlEditView::Create(lpszClassName, lpszWindowName, dwStyle, *rect, pParentWnd, nID, pContext);
}

// Symbol: ?CreateObject@CHtmlEditView@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CHtmlEditView__SAPEAVCObject__XZ() {
    return new CHtmlEditView();
}

// Symbol: ?ExecHandler@CHtmlEditView@@UEAAHI@Z
extern "C" int MS_ABI impl__ExecHandler_CHtmlEditView__UEAAHI_Z(void* pThis, unsigned int nCmdID) {
    return View(pThis)->CHtmlEditView::ExecHandler(nCmdID);
}

// Symbol: ?GetDHtmlCommandMapping@CHtmlEditView@@UEAAIIAEAHAEAI@Z
extern "C" unsigned int MS_ABI impl__GetDHtmlCommandMapping_CHtmlEditView__UEAAIIAEAHAEAI_Z(
    void* pThis, unsigned int nIDWindowsCommand, int* bHasExecFunc, unsigned int* uiElemType) {
    return View(pThis)->CHtmlEditView::GetDHtmlCommandMapping(nIDWindowsCommand, *bHasExecFunc, *uiElemType);
}

// Symbol: ?GetDHtmlDocument@CHtmlEditView@@QEBAHPEAPEAUIHTMLDocument2@@@Z
extern "C" int MS_ABI impl__GetDHtmlDocument_CHtmlEditView__QEBAHPEAPEAUIHTMLDocument2___Z(
    const void* pThis, IHTMLDocument2** ppDocument) {
    if (!ppDocument) return FALSE;
    *ppDocument = static_cast<const CHtmlEditView*>(pThis)->Page().release();
    return *ppDocument != nullptr;
}

// Symbol: ?GetStartDocument@CHtmlEditView@@UEAAPEB_WXZ
extern "C" const wchar_t* MS_ABI impl__GetStartDocument_CHtmlEditView__UEAAPEB_WXZ(void* pThis) {
    return View(pThis)->CHtmlEditView::GetStartDocument();
}

// Symbol: ?OnCmdMsg@CHtmlEditView@@UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__OnCmdMsg_CHtmlEditView__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    void* pThis, unsigned int nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo) {
    return View(pThis)->CHtmlEditView::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
}

// Symbol: ?OnNavigateComplete2@CHtmlEditView@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__OnNavigateComplete2_CHtmlEditView__UEAAXPEB_W_Z(void* pThis, const wchar_t* strURL) {
    View(pThis)->CHtmlEditView::OnNavigateComplete2(strURL);
}

// Symbol: ?OnPaint@CHtmlEditView@@QEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CHtmlEditView__QEAAXXZ(void* pThis) {
    View(pThis)->Default();   // the browser window paints the page
}

// Symbol: ?OnPreparePrinting@CHtmlEditView@@UEAAHPEAUCPrintInfo@@@Z
extern "C" int MS_ABI impl__OnPreparePrinting_CHtmlEditView__UEAAHPEAUCPrintInfo___Z(void* pThis, void* pInfo) {
    return View(pThis)->CHtmlEditView::OnPreparePrinting(pInfo);
}
