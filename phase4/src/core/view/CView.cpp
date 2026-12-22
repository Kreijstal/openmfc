// CView — OpenMFC implementation.
// Sources: docview.cpp, ole_olectors_exports.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DocviewSupport.h"

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

extern "C" void* MS_ABI impl___0CWnd__QEAA_XZ(void*);
extern "C" int MS_ABI impl__AfxEndDeferRegisterClass__YAHJ_Z(long);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();

// Symbol: ??1CView@@UEAA@XZ
extern "C" void MS_ABI impl___1CView__UEAA_XZ(CView* pThis) {
    if (pThis) pThis->CView::~CView();
}
// OnInitialUpdate
// Symbol: ?OnInitialUpdate@CView@@UEAAXXZ
extern "C" void MS_ABI impl__OnInitialUpdate_CView__UEAAXXZ(CView* pThis) {
    if (pThis) {
        pThis->OnUpdate(nullptr, 0, nullptr);
    }
}
// Symbol: ?OnPreparePrinting@CView@@MEAAHPEAUCPrintInfo@@@Z
extern "C" int MS_ABI impl__OnPreparePrinting_CView__MEAAHPEAUCPrintInfo___Z(
    CView* pThis, void* pInfo)
{
    return impl__OnPreparePrinting_CView__UEAAHPEAX_Z(pThis, pInfo);
}
// Symbol: ?OnBeginPrinting@CView@@MEAAXPEAVCDC@@PEAUCPrintInfo@@@Z
extern "C" void MS_ABI impl__OnBeginPrinting_CView__MEAAXPEAVCDC__PEAUCPrintInfo___Z(
    CView* pThis, void* pDC, void* pInfo)
{
    impl__OnBeginPrinting_CView__UEAAXPEAX0_Z(pThis, pDC, pInfo);
}
// Symbol: ?OnEndPrinting@CView@@MEAAXPEAVCDC@@PEAUCPrintInfo@@@Z
extern "C" void MS_ABI impl__OnEndPrinting_CView__MEAAXPEAVCDC__PEAUCPrintInfo___Z(
    CView* pThis, void* pDC, void* pInfo)
{
    impl__OnEndPrinting_CView__UEAAXPEAX0_Z(pThis, pDC, pInfo);
}
// Symbol: ?OnActivateView@CView@@MEAAXHPEAV1@0@Z
extern "C" void MS_ABI impl__OnActivateView_CView__MEAAXHPEAV1_0_Z(
    CView* pThis, int bActivate, CView* pActivateView, CView* pDeactiveView)
{
    impl__OnActivateView_CView__UEAAXHPEAV1_0_Z(pThis, bActivate, pActivateView, pDeactiveView);
}
// Symbol: ?GetRuntimeClass@CView@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CView__UEBAPEAUCRuntimeClass__XZ(const CView*) { return &CView::classCView; }
// Symbol: ?GetThisClass@CView@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CView__SAPEAUCRuntimeClass__XZ() { return &CView::classCView; }
// Symbol: ?CalcWindowRect@CView@@UEAAXPEAUtagRECT@@I@Z
extern "C" void MS_ABI impl__CalcWindowRect_CView__UEAAXPEAUtagRECT__I_Z(CView* pThis, RECT* rect, unsigned int adjustType) {
    if (!rect) impl__AfxThrowInvalidArgException__YAXXZ();
    if (!adjustType) {
        pThis->CWnd::CalcWindowRect(rect, 0);
        return;
    }
    const DWORD style = static_cast<DWORD>(::GetWindowLongPtrW(pThis->m_hWnd, GWL_STYLE));
    const DWORD ex = static_cast<DWORD>(::GetWindowLongPtrW(pThis->m_hWnd, GWL_EXSTYLE));
    ::AdjustWindowRectEx(rect, 0, FALSE, ex);
    const int overlap = (style & WS_BORDER) ? 1 : 0;
    if (style & WS_VSCROLL) rect->right += ::GetSystemMetrics(SM_CXVSCROLL) + 1 - overlap;
    if (style & WS_HSCROLL) rect->bottom += ::GetSystemMetrics(SM_CYHSCROLL) + 1 - overlap;
}
extern "C" INT_PTR MS_ABI impl__DoPrintDialog_CWinApp__QEAA_JPEAVCPrintDialog___Z(CWinApp*, CPrintDialog*);
extern "C" BOOL MS_ABI impl__GetPrinterDeviceDefaults_CWinApp__QEAAHPEAUtagPDW___Z(CWinApp*, PRINTDLGW*);
extern "C" HDC MS_ABI impl__CreatePrinterDC_CPrintDialog__QEAAPEAUHDC____XZ(CPrintDialog*);

// Symbol: ?DoPreparePrinting@CView@@QEAAHPEAUCPrintInfo@@@Z
extern "C" int MS_ABI impl__DoPreparePrinting_CView__QEAAHPEAUCPrintInfo___Z(
    CView*, CPrintInfo* info) {
    if (!info || !info->m_pPD) return FALSE;
    auto* app = AfxGetApp();
    if (!app) return FALSE;
    CPrintDialog* dialog = info->m_pPD;
    auto& pd = dialog->m_pd;
    if (pd.nMaxPage < pd.nMinPage) pd.nMaxPage = pd.nMinPage;
    auto prompt = [&]() {
        return impl__DoPrintDialog_CWinApp__QEAA_JPEAVCPrintDialog___Z(app, dialog) == IDOK;
    };
    if (info->m_bPreview || info->m_bDirect || (info->m_bDocObject && !(info->m_dwFlags & 2))) {
        if (!pd.hDC) {
            if (!impl__GetPrinterDeviceDefaults_CWinApp__QEAAHPEAUtagPDW___Z(app, &pd)
                && (!info->m_bDocObject || (info->m_dwFlags & 1)) && !prompt()) return FALSE;
            if (!pd.hDC && !impl__CreatePrinterDC_CPrintDialog__QEAAPEAUHDC____XZ(dialog)) return FALSE;
        }
        pd.nFromPage = pd.nMinPage;
        pd.nToPage = pd.nMaxPage;
    } else {
        pd.nFromPage = pd.nMinPage;
        pd.nToPage = pd.nMaxPage;
        if (!prompt()) return FALSE;
    }
    if (!pd.hDC) return FALSE;
    info->m_nNumPreviewPages = app->m_nNumPreviewPages;
    if (!info->m_strPageDesc.LoadStringW(0xf044))
        info->m_strPageDesc = L"Page %u\nPages %u-%u";
    return TRUE;
}
// Symbol: ?DoPrintPreview@CView@@QEAAHIPEAV1@PEAUCRuntimeClass@@PEAUCPrintPreviewState@@@Z
extern "C" int MS_ABI impl__DoPrintPreview_CView__QEAAHIPEAV1_PEAUCRuntimeClass__PEAUCPrintPreviewState___Z(CView* pThis, unsigned int, CView* previewView, CRuntimeClass*, void*) { if (pThis && pThis->m_hWnd) ::ShowWindow(pThis->m_hWnd, SW_HIDE); if (previewView && previewView->m_hWnd) ::ShowWindow(previewView->m_hWnd, SW_SHOW); return previewView != nullptr; }
// The base view has no selection model. A derived view supplies one.
// Symbol: ?IsSelected@CView@@UEBAHPEBVCObject@@@Z
extern "C" int MS_ABI impl__IsSelected_CView__UEBAHPEBVCObject___Z(
    const CView*, const CObject*) {
    return FALSE;
}
// Symbol: ?OnActivateFrame@CView@@MEAAXIPEAVCFrameWnd@@@Z
extern "C" void MS_ABI impl__OnActivateFrame_CView__MEAAXIPEAVCFrameWnd___Z(
    CView*, UINT, CFrameWnd*) {
    // The base implementation is a notification hook.
}
// Symbol: ?OnCreate@CView@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CView__IEAAHPEAUtagCREATESTRUCTW___Z(CView* pThis, CREATESTRUCTW* pCreateStruct) {
    if (!pThis || pThis->Default() == -1) return -1;
    auto* context = pCreateStruct ? static_cast<CCreateContext*>(pCreateStruct->lpCreateParams) : nullptr;
    if (context && context->m_pCurrentDoc) context->m_pCurrentDoc->AddView(pThis);
    return 0;
}
// Symbol: ?OnDestroy@CView@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CView__IEAAXXZ(CView* pThis) {
    if (auto* frame = pThis->GetParentFrame()) {
        if (frame->GetActiveView() == pThis) frame->SetActiveView(nullptr, TRUE);
    }
    pThis->CWnd::OnDestroy();
}
// Symbol: ?OnDragLeave@CView@@UEAAXXZ
extern "C" void MS_ABI impl__OnDragLeave_CView__UEAAXXZ(CView*) {
    // A view opts into drag-and-drop by overriding the base callbacks.
}
// Symbol: ?OnDragEnter@CView@@UEAAKPEAVCOleDataObject@@KVCPoint@@@Z
extern "C" unsigned long MS_ABI impl__OnDragEnter_CView__UEAAKPEAVCOleDataObject__KVCPoint___Z(CView* pThis, COleDataObject* p0, unsigned long p1, CPoint p2) {
    return (unsigned long)pThis->CView::OnDragEnter(p0, p1, p2);
}
// Symbol: ?OnDragOver@CView@@UEAAKPEAVCOleDataObject@@KVCPoint@@@Z
extern "C" unsigned long MS_ABI impl__OnDragOver_CView__UEAAKPEAVCOleDataObject__KVCPoint___Z(CView* pThis, COleDataObject* p0, unsigned long p1, CPoint p2) {
    return (unsigned long)pThis->CView::OnDragOver(p0, p1, p2);
}
// Symbol: ?OnDrop@CView@@UEAAHPEAVCOleDataObject@@KVCPoint@@@Z
extern "C" int MS_ABI impl__OnDrop_CView__UEAAHPEAVCOleDataObject__KVCPoint___Z(CView* pThis, COleDataObject* p0, unsigned long p1, CPoint p2) {
    return (int)pThis->CView::OnDrop(p0, p1, p2);
}
// Symbol: ?OnDropEx@CView@@UEAAKPEAVCOleDataObject@@KKVCPoint@@@Z
extern "C" unsigned long MS_ABI impl__OnDropEx_CView__UEAAKPEAVCOleDataObject__KKVCPoint___Z(CView* pThis, COleDataObject* p0, unsigned long p1, unsigned long p2, CPoint p3) {
    return (unsigned long)pThis->CView::OnDropEx(p0, p1, p2, p3);
}
// This value requests the default edge-scroll processing in COleDropTarget.
// Symbol: ?OnDragScroll@CView@@UEAAKKVCPoint@@@Z
extern "C" unsigned long MS_ABI impl__OnDragScroll_CView__UEAAKKVCPoint___Z(
    CView*, DWORD, CPoint) {
    return DROPEFFECT_SCROLL;
}
// Symbol: ?OnDraw@CView@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CView__MEAAXPEAVCDC___Z(CView*, CDC*) {
    // The exported base of the pure virtual drawing hook is empty.
}
// Symbol: ?OnEndPrintPreview@CView@@MEAAXPEAVCDC@@PEAUCPrintInfo@@UtagPOINT@@PEAVCPreviewView@@@Z
extern "C" void MS_ABI impl__OnEndPrintPreview_CView__MEAAXPEAVCDC__PEAUCPrintInfo__UtagPOINT__PEAVCPreviewView___Z(CView* pThis, CDC*, void*, POINT, void*) { if (pThis && pThis->m_hWnd) ::ShowWindow(pThis->m_hWnd, SW_SHOW); }
// Symbol: ?OnFilePrint@CView@@IEAAXXZ
extern "C" void MS_ABI impl__OnFilePrint_CView__IEAAXXZ(CView* pThis) { if (pThis && pThis->m_hWnd) ::InvalidateRect(pThis->m_hWnd, nullptr, TRUE); }
// Symbol: ?OnFilePrintPreview@CView@@IEAAXXZ
extern "C" void MS_ABI impl__OnFilePrintPreview_CView__IEAAXXZ(CView* pThis) { if (pThis && pThis->m_hWnd) ::ShowWindow(pThis->m_hWnd, SW_SHOW); }
// Symbol: ?OnMouseActivate@CView@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnMouseActivate_CView__IEAAHPEAVCWnd__II_Z(
    CView* self, CWnd*, UINT, UINT) {
    int result = static_cast<int>(self->Default());
    if (result == MA_NOACTIVATE || result == MA_NOACTIVATEANDEAT) return result;
    auto* frame = self->GetParentFrame();
    if (!frame) return result;
    HWND focus = ::GetFocus();
    if (frame->GetActiveView() == self && focus != self->m_hWnd && !::IsChild(self->m_hWnd, focus))
        self->OnActivateView(TRUE, self, self);
    else
        frame->SetActiveView(self, TRUE);
    return result;
}
// Symbol: ?PostNcDestroy@CView@@MEAAXXZ
extern "C" void MS_ABI impl__PostNcDestroy_CView__MEAAXXZ(CView* pThis) {
    if (pThis && pThis->m_pDocument) pThis->m_pDocument->RemoveView(pThis);
    if (pThis && pThis->m_bFrameOwnsView) delete pThis;
}
void CView::PostNcDestroy() {
    impl__PostNcDestroy_CView__MEAAXXZ(this);
}
// Symbol: ?PreCreateWindow@CView@@MEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CView__MEAAHAEAUtagCREATESTRUCTW___Z(CView*, CREATESTRUCTW* cs) {
    if (!cs) return FALSE;
    if (!cs->lpszClass) {
        impl__AfxEndDeferRegisterClass__YAHJ_Z(8);
        cs->lpszClass = L"AfxFrameOrView140u";
    }
    if (cs->style & WS_BORDER) {
        cs->dwExStyle |= WS_EX_CLIENTEDGE;
        cs->style &= ~WS_BORDER;
    }
    return TRUE;
}
CView::CView() { impl___0CView__QEAA_XZ(this); }
CView::~CView() {
    if (m_pDocument) m_pDocument->RemoveView(this);
}
BOOL CView::PreCreateWindow(CREATESTRUCTW& cs) {
    return impl__PreCreateWindow_CView__MEAAHAEAUtagCREATESTRUCTW___Z(this, &cs);
}
void CView::CalcWindowRect(RECT* rect, UINT adjust) {
    impl__CalcWindowRect_CView__UEAAXPEAUtagRECT__I_Z(this, rect, adjust);
}
CDocument* CView::GetDocument() const { return impl__GetDocument_CView__UEBAPEAVCDocument__XZ(this); }
void CView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) { impl__OnUpdate_CView__UEAAXPEAV1_KPEAVCObject___Z(this, pSender, lHint, pHint); }
void CView::OnInitialUpdate() { impl__OnInitialUpdate_CView__UEAAXXZ(this); }
int CView::OnPreparePrinting(void* pInfo) { return impl__OnPreparePrinting_CView__UEAAHPEAX_Z(this, pInfo); }
void CView::OnBeginPrinting(void* pDC, void* pInfo) { impl__OnBeginPrinting_CView__UEAAXPEAX0_Z(this, pDC, pInfo); }
void CView::OnEndPrinting(void* pDC, void* pInfo) { impl__OnEndPrinting_CView__UEAAXPEAX0_Z(this, pDC, pInfo); }
void CView::OnActivateView(int bActivate, CView* pActivateView, CView* pDeactiveView) { impl__OnActivateView_CView__UEAAXHPEAV1_0_Z(this, bActivate, pActivateView, pDeactiveView); }
CFrameWnd* CView::GetParentFrame() const { return impl__GetParentFrame_CView__UEBAPEAVCFrameWnd__XZ(this); }
// The SDK base view declines drops. OnDropEx returns the sentinel that
// instructs COleDropTarget to fall back to OnDrop.
DWORD CView::OnDragEnter(COleDataObject*, DWORD, CPoint) { return DROPEFFECT_NONE; }
DWORD CView::OnDragOver(COleDataObject*, DWORD, CPoint) { return DROPEFFECT_NONE; }
BOOL CView::OnDrop(COleDataObject*, DWORD, CPoint) { return FALSE; }
DWORD CView::OnDropEx(COleDataObject*, DWORD, DWORD, CPoint) { return DWORD(-1); }

// Symbol: ??0CView@@IEAA@XZ
extern "C" void* MS_ABI impl___0CView__IEAA_XZ(void* self) {
    impl___0CWnd__QEAA_XZ(self);
    impl___0CView__QEAA_XZ(static_cast<CView*>(self));
    return self;
}

// Symbol: ?OnUpdate@CView@@MEAAXPEAV1@_JPEAVCObject@@@Z
extern "C" void MS_ABI impl__OnUpdate_CView__MEAAXPEAV1__JPEAVCObject___Z(CView* self,CView* sender,LPARAM hint,CObject* object) {
    impl__OnUpdate_CView__UEAAXPEAV1_KPEAVCObject___Z(self,sender,hint,object);
}

BOOL CView::IsSelected(const CObject* item) const { return impl__IsSelected_CView__UEBAHPEBVCObject___Z(this,item); }
void CView::OnDragLeave() { impl__OnDragLeave_CView__UEAAXXZ(this); }
DWORD CView::OnDragScroll(DWORD keys,CPoint point) { return impl__OnDragScroll_CView__UEAAKKVCPoint___Z(this,keys,point); }
void CView::OnActivateFrame(UINT state,CFrameWnd* frame) { impl__OnActivateFrame_CView__MEAAXIPEAVCFrameWnd___Z(this,state,frame); }
void CView::OnEndPrintPreview(CDC* dc,void* info,POINT point,CPreviewView* preview) { impl__OnEndPrintPreview_CView__MEAAXPEAVCDC__PEAUCPrintInfo__UtagPOINT__PEAVCPreviewView___Z(this,dc,info,point,preview); }
