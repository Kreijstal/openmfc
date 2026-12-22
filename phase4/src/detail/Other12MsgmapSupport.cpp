#include "Other12MsgmapSupport.h"
#include "detail/MessageMapEntries.h"
extern "C" void HandleByDefault();

extern const AFX_MSGMAP_ENTRY CHtmlViewEntries[];
extern const AFX_MSGMAP_ENTRY CPreviewViewEntries[];

const AFX_MSGMAP* AFXAPI gbm_CPreviewViewEx() { return &classCPreviewView_msgmap; }
namespace openmfc { namespace detail { namespace other12msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Other12Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CHtmlView() { return impl__GetThisMessageMap_CFormView__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_COutlookOptionsDlg() { return impl__GetThisMessageMap_CDialog__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CPreviewView() { return impl__GetThisMessageMap_CScrollView__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CPrintDialogEx() { return impl__GetThisMessageMap_CCommonDialog__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CReBar() { return impl__GetThisMessageMap_CControlBar__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CRichEditView() { return impl__GetThisMessageMap_CCtrlView__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CScreenWnd() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCHtmlView_msgmap = { gbm_CHtmlView, CHtmlViewEntries };
const AFX_MSGMAP classCOutlookOptionsDlg_msgmap = { gbm_COutlookOptionsDlg, openmfc::message_maps::Entries(openmfc::message_maps::COutlookOptionsDlg) };
const AFX_MSGMAP classCPreviewView_msgmap = { gbm_CPreviewView, CPreviewViewEntries };
const AFX_MSGMAP classCPreviewViewEx_msgmap = { gbm_CPreviewViewEx, openmfc::message_maps::Entries(openmfc::message_maps::CPreviewViewEx) };
static const AFX_MSGMAP_ENTRY printEntries[] = {
    ON_MESSAGE(WM_INITDIALOG, static_cast<LRESULT (CDialog::*)(WPARAM, LPARAM)>(&CPrintDialogEx::HandleInitDialog))
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
const AFX_MSGMAP classCPrintDialogEx_msgmap = { gbm_CPrintDialogEx, printEntries };
const AFX_MSGMAP classCReBar_msgmap = { gbm_CReBar, openmfc::message_maps::Entries(openmfc::message_maps::CReBar) };
namespace {
using ThisClass = CRichEditView;
UINT richFindReplaceMessage = CFindReplaceDialog::GetFindReplaceMessage();
const AFX_MSGMAP_ENTRY richEditEntries[] = {
    ON_WM_CREATE()
    ON_WM_DESTROY()
    ON_WM_KEYDOWN()
    ON_WM_DROPFILES()
    OPENMFC_MAP_ENTRY(WM_DEVMODECHANGE, 0, 0, 0, AfxSig_v_v_s, &ThisClass::OnDevModeChange)
    ON_NOTIFY_REFLECT(EN_SELCHANGE, &ThisClass::OnSelChange)
    ON_REGISTERED_MESSAGE(richFindReplaceMessage, &ThisClass::OnFindReplaceCmd)
    ON_COMMAND(0xe120, &ThisClass::OnEditClear)
    ON_UPDATE_COMMAND_UI(0xe120, &ThisClass::OnUpdateNeedSel)
    ON_COMMAND(0xe122, &ThisClass::OnEditCopy)
    ON_UPDATE_COMMAND_UI(0xe122, &ThisClass::OnUpdateNeedSel)
    ON_COMMAND(0xe123, &ThisClass::OnEditCut)
    ON_UPDATE_COMMAND_UI(0xe123, &ThisClass::OnUpdateNeedSel)
    ON_COMMAND(0xe124, &ThisClass::OnEditFind)
    ON_UPDATE_COMMAND_UI(0xe124, &ThisClass::OnUpdateNeedText)
    ON_COMMAND(0xe125, &ThisClass::OnEditPaste)
    ON_UPDATE_COMMAND_UI(0xe125, &ThisClass::OnUpdateNeedClip)
    ON_COMMAND(0xe127, &ThisClass::OnEditPasteSpecial)
    ON_UPDATE_COMMAND_UI(0xe127, &ThisClass::OnUpdateEditPasteSpecial)
    ON_COMMAND(0xe128, &ThisClass::OnEditRepeat)
    ON_UPDATE_COMMAND_UI(0xe128, &ThisClass::OnUpdateNeedFind)
    ON_COMMAND(0xe129, &ThisClass::OnEditReplace)
    ON_UPDATE_COMMAND_UI(0xe129, &ThisClass::OnUpdateNeedText)
    ON_COMMAND(0xe12a, &ThisClass::OnEditSelectAll)
    ON_UPDATE_COMMAND_UI(0xe12a, &ThisClass::OnUpdateNeedText)
    ON_COMMAND(0xe12b, &ThisClass::OnEditUndo)
    ON_UPDATE_COMMAND_UI(0xe12b, &ThisClass::OnUpdateEditUndo)
    ON_COMMAND(0xe12c, &ThisClass::OnEditRedo)
    ON_UPDATE_COMMAND_UI(0xe12c, &ThisClass::OnUpdateEditRedo)
    ON_COMMAND(0xe160, &ThisClass::OnFormatFont)
    ON_COMMAND(0xe200, &ThisClass::OnInsertObject)
    ON_COMMAND(0xe204, &ThisClass::OnEditProperties)
    ON_UPDATE_COMMAND_UI(0xe204, &ThisClass::OnUpdateEditProperties)
    OPENMFC_EXPORTED_HANDLER(WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, HandleByDefault)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}
const AFX_MSGMAP classCRichEditView_msgmap = { gbm_CRichEditView, richEditEntries };
const AFX_MSGMAP classCScreenWnd_msgmap = { gbm_CScreenWnd, openmfc::message_maps::Entries(openmfc::message_maps::CScreenWnd) };
} } }  // namespace openmfc::detail::other12msgmap
