// CFormView — OpenMFC implementation.
// Sources: docview.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DocviewSupport.h"


// Symbol: ??0CFormView@@IEAA@PEB_W@Z
extern "C" void* MS_ABI impl___0CFormView__IEAA_PEB_W_Z(
    CFormView* pThis, const wchar_t* lpszTemplateName)
{
    new(pThis) CFormView(lpszTemplateName);
    return pThis;
}
// Symbol: ??0CFormView@@IEAA@I@Z
extern "C" void* MS_ABI impl___0CFormView__IEAA_I_Z(
    CFormView* pThis, unsigned int nIDTemplate)
{
    new(pThis) CFormView(nIDTemplate);
    return pThis;
}
// Symbol: ?GetRuntimeClass@CFormView@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CFormView__UEBAPEAUCRuntimeClass__XZ(const CFormView*) { return &CFormView::classCFormView; }
// Symbol: ?GetThisClass@CFormView@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFormView__SAPEAUCRuntimeClass__XZ() { return &CFormView::classCFormView; }
CFormView::~CFormView() { CleanupFormView(this); }
void CFormView::OnDraw(void* pDC) { impl__OnDraw_CFormView__UEAAXPEAX_Z(this, pDC); }
void CFormView::DoDataExchange(void* pDX) { impl__DoDataExchange_CFormView__UEAAXPEAX_Z(this, pDX); }
BOOL CFormView::Create(const wchar_t*, const wchar_t*, DWORD style, const RECT& rect,
                       CWnd* parent, UINT id, CCreateContext* context) {
    CREATESTRUCTW create{};
    create.style = static_cast<LONG>(style);
    if (!PreCreateWindow(create)) return FALSE;

    m_pCreateContext = context;   // OnCreate passes it to the view
    const BOOL created = CreateDlg(m_lpszTemplateName, parent);
    m_pCreateContext = nullptr;
    if (!created) return FALSE;

    // The caller decides about the borders, the template about everything else.
    ModifyStyle(m_hWnd, WS_BORDER | WS_CAPTION, create.style & (WS_BORDER | WS_CAPTION), 0);
    ModifyStyleEx(m_hWnd, WS_EX_CLIENTEDGE, create.dwExStyle & WS_EX_CLIENTEDGE, 0);
    ::SetWindowLongPtrW(m_hWnd, GWLP_ID, id);

    RECT size;
    ::GetWindowRect(m_hWnd, &size);
    const SIZE automatic{};
    SetScrollSizes(MM_TEXT, SIZE{size.right - size.left, size.bottom - size.top}, automatic, automatic);
    if (!ExecuteDlgInit(m_lpszTemplateName)) return FALSE;

    ::SetWindowPos(m_hWnd, nullptr, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top,
                   SWP_NOZORDER | SWP_NOACTIVATE);
    if (style & WS_VISIBLE) ::ShowWindow(m_hWnd, SW_SHOWNORMAL);
    return TRUE;
}
