#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/CToolTipCtrlSupport.h"

#include <cstring>
#include "detail/MessageMapEntries.h"

using namespace openmfc::detail::ctooltipctrl;
static_assert(offsetof(CToolTipCtrl, m_mapString) == 0xe8);
static_assert(sizeof(CToolTipCtrl) == 0x120);

extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t* lpszName, const wchar_t* lpszType);                // core/runtime/Globals.cpp
extern "C" void*  MS_ABI impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(unsigned int nID);                                                  // featurepack/CMFC_misc_stubs.cpp
extern "C" int    MS_ABI impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHPEAUHINSTANCE____I_Z(CString* pThis, HINSTANCE hInst, UINT nID);   // core/collections/CStringT.cpp
extern "C" void   MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();                                                                                   // detail/MfcExceptionsSupport.cpp
extern "C" void   MS_ABI impl__AfxThrowMemoryException__YAXXZ();                                                                                       // detail/MfcExceptionsSupport.cpp

namespace {
BOOL AfxIsComboBoxControlImpl(HWND hWnd, UINT nStyle) {
    if (hWnd == nullptr) return FALSE;
    if ((static_cast<UINT>(::GetWindowLongW(hWnd, GWL_STYLE)) & 0x0F) != nStyle) return FALSE;
    wchar_t sz[10];
    ::GetClassNameW(hWnd, sz, 10);
    return ::CompareStringW(LOCALE_INVARIANT, NORM_IGNORECASE, sz, -1, L"combobox", -1) == CSTR_EQUAL;
}

HWND AfxChildWindowFromPointImpl(HWND hWnd, POINT pt) {
    ::ClientToScreen(hWnd, &pt);
    for (HWND h = ::GetWindow(hWnd, GW_CHILD); h != nullptr; h = ::GetWindow(h, GW_HWNDNEXT)) {
        if (static_cast<UINT>(::GetDlgCtrlID(h)) != 0xffffu &&
            (static_cast<DWORD>(::GetWindowLongW(h, GWL_STYLE)) & WS_VISIBLE)) {
            RECT rect = {};
            ::GetWindowRect(h, &rect);
            if (::PtInRect(&rect, pt)) return h;
        }
    }
    return nullptr;
}

} // namespace

OPENMFC_BEGIN_MESSAGE_MAP(CToolTipCtrl, CWnd)
    ON_MESSAGE(TTM_ADDTOOLW, &CToolTipCtrl::OnAddTool)
    ON_MESSAGE(TTM_WINDOWFROMPOINT, &CToolTipCtrl::OnWindowFromPoint)
    ON_MESSAGE(0x036c, &CToolTipCtrl::OnDisableModal) // WM_DISABLEMODAL
    ON_WM_ENABLE()
END_MESSAGE_MAP()

CToolTipCtrl::~CToolTipCtrl() {
    if (m_hWnd) DestroyWindow();
}

BOOL CToolTipCtrl::Create(CWnd* parent, DWORD style) {
    if (m_hWnd) return FALSE;
    INITCOMMONCONTROLSEX init{sizeof(init), ICC_BAR_CLASSES};
    ::InitCommonControlsEx(&init);
    HWND owner = parent ? parent->GetSafeHwnd() : nullptr;
    if (!static_cast<CWnd*>(this)->CreateEx(0, TOOLTIPS_CLASSW, nullptr, style | WS_POPUP,
                        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
                        owner, nullptr, nullptr))
        return FALSE;
    m_hWndOwner = owner;
    return TRUE;
}

BOOL CToolTipCtrl::CreateEx(CWnd* parent, DWORD style, DWORD exStyle) {
    return Create(parent, style) && CWnd::ModifyStyleEx(m_hWnd, 0, exStyle, 0);
}

BOOL CToolTipCtrl::AddTool(CWnd* window, const wchar_t* text, LPCRECT rect, UINT_PTR id) {
    TOOLINFOW info{};
    FillToolInfo(&info, window, id);
    info.lpszText = const_cast<LPWSTR>(text);
    if (rect) info.rect = *rect;
    return static_cast<BOOL>(::SendMessageW(m_hWnd, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&info)));
}

void CToolTipCtrl::UpdateTipText(const wchar_t* text, CWnd* window, UINT_PTR id) {
    TOOLINFOW info{};
    FillToolInfo(&info, window, id);
    info.lpszText = const_cast<LPWSTR>(text);
    ::SendMessageW(m_hWnd, TTM_UPDATETIPTEXTW, 0, reinterpret_cast<LPARAM>(&info));
}

void CToolTipCtrl::Activate(BOOL bActivate) {
    if (m_hWnd) ::SendMessageW(m_hWnd, TTM_ACTIVATE, (WPARAM)bActivate, 0);
}
void CToolTipCtrl::SetMaxTipWidth(int iWidth) {
    if (m_hWnd) ::SendMessageW(m_hWnd, TTM_SETMAXTIPWIDTH, 0, (LPARAM)iWidth);
}
int CToolTipCtrl::GetText(CWnd* window, UINT_PTR id, wchar_t* buffer, int capacity) const {
    if (!buffer || capacity <= 0) return 0;
    TOOLINFOW info{};
    FillToolInfo(&info, window, id);
    info.lpszText = buffer;
    buffer[0] = 0;
    ::SendMessageW(m_hWnd, TTM_GETTEXTW, capacity, reinterpret_cast<LPARAM>(&info));
    buffer[capacity - 1] = 0;
    return ::lstrlenW(buffer);
}

// Symbol: ?CreateEx@CToolTipCtrl@@UEAAHPEAVCWnd@@KK@Z
extern "C" int MS_ABI impl__CreateEx_CToolTipCtrl__UEAAHPEAVCWnd__KK_Z(
    CToolTipCtrl* pThis, CWnd* pParentWnd, DWORD dwStyle, DWORD dwExStyle) {
    return pThis && pThis->CToolTipCtrl::CreateEx(pParentWnd, dwStyle, dwExStyle);
}
// Symbol: ?DelTool@CToolTipCtrl@@QEAAXPEAVCWnd@@_K@Z
extern "C" void MS_ABI impl__DelTool_CToolTipCtrl__QEAAXPEAVCWnd___K_Z(
    CToolTipCtrl* pThis, CWnd* pWnd, UINT_PTR nIDTool) {
    TOOLINFOW info = {};
    FillToolInfo(&info, pWnd, nIDTool);
    ::SendMessageW(pThis->m_hWnd, TTM_DELTOOLW, 0, (LPARAM)&info);
}
// Symbol: ?FillInToolInfo@CToolTipCtrl@@QEBAXAEAUtagTOOLINFOW@@PEAVCWnd@@_K@Z
extern "C" void MS_ABI impl__FillInToolInfo_CToolTipCtrl__QEBAXAEAUtagTOOLINFOW__PEAVCWnd___K_Z(
    const CToolTipCtrl* pThis, TOOLINFOW* pInfo, CWnd* pWnd, UINT_PTR nIDTool) {
    if (pInfo) FillToolInfo(pInfo, pWnd, nIDTool);
}
// Symbol: ?GetMessageMap@CToolTipCtrl@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CToolTipCtrl__MEBAPEBUAFX_MSGMAP__XZ(
    const CToolTipCtrl* pThis) {
    return CToolTipCtrl::GetThisMessageMap();
}
CRuntimeClass* CToolTipCtrl::GetThisClass() {
    return &g_classCToolTipCtrl;
}

// Symbol: ?GetRuntimeClass@CToolTipCtrl@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CToolTipCtrl__UEBAPEAUCRuntimeClass__XZ(
    const CToolTipCtrl* pThis) {
    (void)pThis;
    return &g_classCToolTipCtrl;
}
// Symbol: ?GetThisClass@CToolTipCtrl@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CToolTipCtrl__SAPEAUCRuntimeClass__XZ() {
    return &g_classCToolTipCtrl;
}
// Symbol: ?GetThisMessageMap@CToolTipCtrl@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CToolTipCtrl__KAPEBUAFX_MSGMAP__XZ() {
    return CToolTipCtrl::GetThisMessageMap();
}
// Symbol: ?GetToolInfo@CToolTipCtrl@@QEBAHAEAVCToolInfo@@PEAVCWnd@@_K@Z
extern "C" int MS_ABI impl__GetToolInfo_CToolTipCtrl__QEBAHAEAVCToolInfo__PEAVCWnd___K_Z(
    const CToolTipCtrl* pThis, CToolInfo* pInfo, CWnd* pWnd, UINT_PTR nIDTool) {
    if (!pThis || !pInfo) return FALSE;
    FillToolInfo(pInfo, pWnd, nIDTool);
    pInfo->lpszText = pInfo->szText;
    return static_cast<BOOL>(::SendMessageW(pThis->m_hWnd, TTM_GETTOOLINFOW,
                                           0, reinterpret_cast<LPARAM>(pInfo)));
}
// Symbol: ?HitTest@CToolTipCtrl@@QEBAHPEAVCWnd@@VCPoint@@PEAUtagTOOLINFOW@@@Z
extern "C" int MS_ABI impl__HitTest_CToolTipCtrl__QEBAHPEAVCWnd__VCPoint__PEAUtagTOOLINFOW___Z(
    const CToolTipCtrl* pThis, CWnd* pWnd, CPoint pt, TOOLINFOW* pInfo) {
    TTHITTESTINFOW hit{};
    hit.hwnd = pWnd ? pWnd->GetSafeHwnd() : nullptr;
    hit.pt = pt;
    hit.ti.cbSize = ToolInfoSize;
    if (!::SendMessageW(pThis->m_hWnd, TTM_HITTESTW, 0, reinterpret_cast<LPARAM>(&hit)))
        return FALSE;
    if (pInfo) std::memcpy(pInfo, &hit.ti, ToolInfoSize);
    return TRUE;
}

LRESULT CToolTipCtrl::OnAddTool(WPARAM wp, LPARAM lp) {
    auto* source = reinterpret_cast<const TOOLINFOW*>(lp);
    if (!source || source->cbSize > sizeof(TOOLINFOW)) return FALSE;
    TOOLINFOW info{};
    std::memcpy(&info, source, source->cbSize);
    // String keys retain the text when a caller passes a temporary buffer.
    if (!info.hinst && info.lpszText != LPSTR_TEXTCALLBACKW && !IS_INTRESOURCE(info.lpszText)) {
        const wchar_t* text = nullptr;
        if (!m_mapString.LookupKey(info.lpszText, text)) {
            m_mapString.SetAt(info.lpszText, nullptr);
            m_mapString.LookupKey(info.lpszText, text);
        }
        info.lpszText = const_cast<LPWSTR>(text);
    }
    return DefWindowProcW(TTM_ADDTOOLW, wp, reinterpret_cast<LPARAM>(&info));
}

LRESULT CToolTipCtrl::OnDisableModal(WPARAM, LPARAM) {
    Activate(FALSE);
    return 0;
}

void CToolTipCtrl::OnEnable(BOOL enable) {
    Activate(enable);
}

LRESULT CToolTipCtrl::OnWindowFromPoint(WPARAM, LPARAM lp) {
    if (!lp) return 0;
    POINT pt = *reinterpret_cast<const POINT*>(lp);
    HWND window = ::WindowFromPoint(pt);
    if (!window) return 0;
    HWND parent = ::GetParent(window);
    if (parent && AfxIsComboBoxControlImpl(parent, CBS_DROPDOWN))
        return reinterpret_cast<LRESULT>(parent);
    ::ScreenToClient(window, &pt);
    HWND child = AfxChildWindowFromPointImpl(window, pt);
    if (child && !::IsWindowEnabled(child)) window = child;
    return reinterpret_cast<LRESULT>(window);
}

// Symbol: ?OnAddTool@CToolTipCtrl@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnAddTool_CToolTipCtrl__IEAA_J_K_J_Z(
    CToolTipCtrl* pThis, WPARAM wParam, LPARAM lParam) {
    return pThis->OnAddTool(wParam, lParam);
}
// Symbol: ?OnDisableModal@CToolTipCtrl@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnDisableModal_CToolTipCtrl__IEAA_J_K_J_Z(
    CToolTipCtrl* pThis, WPARAM wParam, LPARAM lParam) {
    return pThis->OnDisableModal(wParam, lParam);
}
// Symbol: ?OnEnable@CToolTipCtrl@@IEAAXH@Z
extern "C" void MS_ABI impl__OnEnable_CToolTipCtrl__IEAAXH_Z(CToolTipCtrl* pThis, int bEnable) {
    pThis->OnEnable(bEnable);
}
// Symbol: ?OnWindowFromPoint@CToolTipCtrl@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnWindowFromPoint_CToolTipCtrl__IEAA_J_K_J_Z(
    CToolTipCtrl* pThis, WPARAM wParam, LPARAM lParam) {
    return pThis->OnWindowFromPoint(wParam, lParam);
}
// Symbol: ?SetToolRect@CToolTipCtrl@@QEAAXPEAVCWnd@@_KPEBUtagRECT@@@Z
extern "C" void MS_ABI impl__SetToolRect_CToolTipCtrl__QEAAXPEAVCWnd___KPEBUtagRECT___Z(
    CToolTipCtrl* pThis, CWnd* pWnd, UINT_PTR nIDTool, const RECT* pRect) {
    TOOLINFOW info = {};
    FillToolInfo(&info, pWnd, nIDTool);
    if (pRect) info.rect = *pRect;
    ::SendMessageW(pThis->m_hWnd, TTM_NEWTOOLRECTW, 0, (LPARAM)&info);
}

// Symbol: ?AddTool@CToolTipCtrl@@QEAAHPEAVCWnd@@IPEBUtagRECT@@_K@Z
extern "C" int MS_ABI impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__IPEBUtagRECT___K_Z(
    CToolTipCtrl* pThis, CWnd* pWnd, UINT nIDText, const RECT* lpRectTool, UINT_PTR nIDTool) {
    TOOLINFOW ti = {};
    FillToolInfo(&ti, pWnd, nIDTool);
    if (lpRectTool != nullptr) {
        std::memcpy(&ti.rect, lpRectTool, sizeof(RECT));
    }
    ti.hinst = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
        MAKEINTRESOURCEW(static_cast<WORD>((nIDText >> 4) + 1)), RT_STRING);
    ti.lpszText = MAKEINTRESOURCEW(static_cast<WORD>(nIDText));
    return static_cast<int>(::SendMessageW(pThis->m_hWnd, TTM_ADDTOOLW, 0,
                                           reinterpret_cast<LPARAM>(&ti)));
}


// Symbol: ?GetText@CToolTipCtrl@@QEBAXAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEAVCWnd@@_K@Z
extern "C" void MS_ABI impl__GetText_CToolTipCtrl__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCWnd___K_Z(
    const CToolTipCtrl* pThis, CString& str, CWnd* pWnd, UINT_PTR nIDTool) {
    static const wchar_t kGuard[5] = { L'M', L'\0', L'F', L'C', L'\0' };
    static_assert(sizeof(kGuard) == 10, "retail compares 10 guard bytes");
    TOOLINFOW ti = {};
    FillToolInfo(&ti, pWnd, nIDTool);
    wchar_t* pBuf = str.GetBuffer(0x405);
    ti.lpszText = pBuf;
    std::memset(pBuf, 0, 0x400 * sizeof(wchar_t));
    std::memcpy(pBuf + 0x400, kGuard, sizeof(kGuard));
    ::SendMessageW(pThis->m_hWnd, TTM_GETTEXTW, 0, reinterpret_cast<LPARAM>(&ti));
    if (std::memcmp(pBuf + 0x400, kGuard, sizeof(kGuard)) != 0) {
        impl__AfxThrowMemoryException__YAXXZ();
        return;
    }
    str.ReleaseBuffer();
}


// Symbol: ?UpdateTipText@CToolTipCtrl@@QEAAXIPEAVCWnd@@_K@Z
extern "C" void MS_ABI impl__UpdateTipText_CToolTipCtrl__QEAAXIPEAVCWnd___K_Z(
    CToolTipCtrl* pThis, UINT nIDText, CWnd* pWnd, UINT_PTR nIDTool) {
    CString str;
    HINSTANCE hInst = static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(nIDText));
    if (hInst == nullptr ||
        !impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHPEAUHINSTANCE____I_Z(&str, hInst, nIDText)) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    pThis->UpdateTipText(str.GetString(), pWnd, nIDTool);
}
