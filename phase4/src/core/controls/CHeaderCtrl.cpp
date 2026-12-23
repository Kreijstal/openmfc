// CHeaderCtrl — OpenMFC implementation.
// Sources: typed_stubs-generated baseline; Win32 header-control wrappers.

#define OPENMFC_APPCORE_IMPL

#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include <windows.h>
#include <commctrl.h>
#include "detail/VirtualCall.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

extern "C" int MS_ABI impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z(
    CWnd* pThis, unsigned int message, unsigned __int64 wParam, __int64 lParam, __int64* pResult); // core/window/Thunks.cpp
extern "C" IMAGE_DOS_HEADER __ImageBase;

namespace {
HWND HeaderHwnd(const CWnd* pThis) {
    return pThis ? pThis->GetSafeHwnd() : nullptr;
}
// Client-built objects carry an MSVC vftable with retail slot numbers; objects
// built by this DLL get the CHeaderCtrl base body (same scheme as CMDIChildWnd.cpp).
bool HeaderIsOwnObject(const void* pObject) {
    const unsigned char* vptr = *static_cast<const unsigned char* const*>(pObject);
    const unsigned char* base = reinterpret_cast<const unsigned char*>(&__ImageBase);
    const IMAGE_NT_HEADERS* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(
        base + reinterpret_cast<const IMAGE_DOS_HEADER*>(base)->e_lfanew);
    return vptr >= base && vptr < base + nt->OptionalHeader.SizeOfImage;
}
}

// Symbol: ?Create@CHeaderCtrl@@UEAAHKAEBUtagRECT@@PEAVCWnd@@I@Z
extern "C" int MS_ABI impl__Create_CHeaderCtrl__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z(
    CWnd* pThis, DWORD dwStyle, const RECT* pRect, CWnd* pParentWnd, UINT nID) {
    if (!pThis || !pRect) return FALSE;
    return static_cast<CWnd*>(pThis)->Create(L"SysHeader32", L"", dwStyle, *pRect, pParentWnd, nID, nullptr);
}

// Symbol: ?CreateEx@CHeaderCtrl@@UEAAHKKAEBUtagRECT@@PEAVCWnd@@I@Z
extern "C" int MS_ABI impl__CreateEx_CHeaderCtrl__UEAAHKKAEBUtagRECT__PEAVCWnd__I_Z(
    CWnd* pThis, DWORD dwExStyle, DWORD dwStyle, const RECT* pRect, CWnd* pParentWnd, UINT nID) {
    if (!pThis || !pRect) return FALSE;
    return static_cast<CWnd*>(pThis)->CreateEx(dwExStyle, L"SysHeader32", L"", dwStyle,
        pRect->left, pRect->top, pRect->right - pRect->left, pRect->bottom - pRect->top,
        pParentWnd ? pParentWnd->GetSafeHwnd() : nullptr, (HMENU)(UINT_PTR)nID, nullptr);
}

// Symbol: ?DrawItem@CHeaderCtrl@@UEAAXPEAUtagDRAWITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__DrawItem_CHeaderCtrl__UEAAXPEAUtagDRAWITEMSTRUCT___Z(
    CWnd* pThis, DRAWITEMSTRUCT* pDraw) {
    (void)pThis;
    if (!pDraw || !pDraw->hDC) return;
    HBRUSH brush = ::GetSysColorBrush(
        (pDraw->itemState & ODS_SELECTED) ? COLOR_HIGHLIGHT : COLOR_BTNFACE);
    ::FillRect(pDraw->hDC, &pDraw->rcItem, brush);
    if (pDraw->itemState & ODS_SELECTED) {
        ::SetBkColor(pDraw->hDC, ::GetSysColor(COLOR_HIGHLIGHT));
        ::SetTextColor(pDraw->hDC, ::GetSysColor(COLOR_HIGHLIGHTTEXT));
    }
    ::DrawFocusRect(pDraw->hDC, &pDraw->rcItem);
}

// Symbol: ?GetOrderArray@CHeaderCtrl@@QEBAHPEAHH@Z
extern "C" int MS_ABI impl__GetOrderArray_CHeaderCtrl__QEBAHPEAHH_Z(
    const CWnd* pThis, int* piArray, int iCount) {
    if (!piArray || iCount <= 0) return FALSE;
    return (int)::SendMessageW(HeaderHwnd(pThis), HDM_GETORDERARRAY, (WPARAM)iCount, (LPARAM)piArray);
}

// Retail RVA 0x296400 (mfc140u, folded with CTabCtrl::OnChildNotify): for any
// message other than WM_DRAWITEM tail-call CWnd::OnChildNotify; for WM_DRAWITEM
// call this->DrawItem((LPDRAWITEMSTRUCT)lParam) through vtable slot +0x2e8 and
// return TRUE (pResult untouched).
// Symbol: ?OnChildNotify@CHeaderCtrl@@MEAAHI_K_JPEA_J@Z
extern "C" int MS_ABI impl__OnChildNotify_CHeaderCtrl__MEAAHI_K_JPEA_J_Z(
    CWnd* pThis, UINT message, UINT64 wParam, INT64 lParam, INT64* pResult) {
    if (message != WM_DRAWITEM)
        return impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z(pThis, message, wParam, lParam, pResult);
    DRAWITEMSTRUCT* pDraw = reinterpret_cast<DRAWITEMSTRUCT*>(lParam);
    if (HeaderIsOwnObject(pThis)) {
        openmfc::detail::Virtual<93>(impl__DrawItem_CHeaderCtrl__UEAAXPEAUtagDRAWITEMSTRUCT___Z)(pThis, pDraw);
    } else {
        using DrawItemFn = void (MS_ABI*)(void*, DRAWITEMSTRUCT*);
        reinterpret_cast<DrawItemFn>((*reinterpret_cast<void* const* const*>(pThis))[0x2e8 / 8])(pThis, pDraw);
    }
    return TRUE;
}

// Symbol: ?SetOrderArray@CHeaderCtrl@@QEAAHHPEAH@Z
extern "C" int MS_ABI impl__SetOrderArray_CHeaderCtrl__QEAAHHPEAH_Z(
    CWnd* pThis, int iCount, int* piArray) {
    if (!piArray || iCount <= 0) return FALSE;
    return (int)::SendMessageW(HeaderHwnd(pThis), HDM_SETORDERARRAY, (WPARAM)iCount, (LPARAM)piArray);
}
