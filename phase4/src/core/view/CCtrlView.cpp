// CCtrlView wraps a native control window. WM_PAINT and WM_PRINTCLIENT
// both reach that control's original procedure, bypassing CView::OnPaint.
#define OPENMFC_APPCORE_IMPL
#include "detail/ViewMessageMap.h"
#include "detail/Other11MsgmapSupport.h"
#include <new>

extern "C" int MS_ABI impl__AfxEndDeferRegisterClass__YAHJ_Z(long);

CCtrlView::CCtrlView(LPCWSTR className, DWORD style)
    : m_strClass(className), m_dwDefaultStyle(style) {}

const AFX_MSGMAP* CCtrlView::GetThisMessageMap() { return &classCCtrlView_msgmap; }
const AFX_MSGMAP* CCtrlView::GetMessageMap() const { return GetThisMessageMap(); }

BOOL CCtrlView::PreCreateWindow(CREATESTRUCTW& cs) {
    cs.lpszClass = m_strClass.GetString();
    impl__AfxEndDeferRegisterClass__YAHJ_Z(0x10);
    impl__AfxEndDeferRegisterClass__YAHJ_Z(0xfc000);
    constexpr DWORD defaultView = WS_CHILD | WS_VISIBLE | WS_BORDER;
    if ((cs.style | WS_BORDER) == defaultView)
        cs.style = m_dwDefaultStyle & (cs.style | ~WS_BORDER);
    return CView::PreCreateWindow(cs);
}

void CCtrlView::OnDraw(void*) {
    // The control paints its own client area through the native window proc.
}

// Symbol: ??0CCtrlView@@QEAA@PEB_WK@Z
extern "C" void* MS_ABI impl___0CCtrlView__QEAA_PEB_WK_Z(CCtrlView* self, LPCWSTR cls, DWORD style) {
    return new (self) CCtrlView(cls, style);
}
// Symbol: ??1CCtrlView@@UEAA@XZ
extern "C" void MS_ABI impl___1CCtrlView__UEAA_XZ(CCtrlView* self) {
    self->CCtrlView::~CCtrlView();
}
// Symbol: ?OnDraw@CCtrlView@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CCtrlView__MEAAXPEAVCDC___Z(CCtrlView* self, CDC* dc) {
    self->CCtrlView::OnDraw(dc);
}
// Symbol: ?OnPaint@CCtrlView@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CCtrlView__IEAAXXZ(CCtrlView* self) {
    self->Default();
}
// Symbol: ?OnPrintClient@CCtrlView@@IEAA_JPEAVCDC@@I@Z
extern "C" LRESULT MS_ABI impl__OnPrintClient_CCtrlView__IEAA_JPEAVCDC__I_Z(CCtrlView* self, CDC*, UINT) {
    return self->Default();
}
// Symbol: ?PreCreateWindow@CCtrlView@@MEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CCtrlView__MEAAHAEAUtagCREATESTRUCTW___Z(
    CCtrlView* self, CREATESTRUCTW* cs) {
    return cs && self->CCtrlView::PreCreateWindow(*cs);
}

namespace openmfc::detail::other11msgmap {
using docview::ViewHandler;
extern const AFX_MSGMAP_ENTRY CCtrlViewEntries[] = {
    {WM_PAINT, 0, 0, 0, AfxSig_vv, ViewHandler(&impl__OnPaint_CCtrlView__IEAAXXZ)},
    {WM_PRINTCLIENT, 0, 0, 0, AfxSig_l_D_u, ViewHandler(&impl__OnPrintClient_CCtrlView__IEAA_JPEAVCDC__I_Z)},
    {}
};
}
