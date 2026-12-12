// CDragListBox — OpenMFC implementation.
// Sources: ctrlcore.cpp

#define OPENMFC_APPCORE_IMPL
#include "detail/RetailControlVftables.h"

#include "detail/CtrlcoreSupport.h"

// Symbol: ?OnChildNotify@CDragListBox@@MEAAHI_K_JPEA_J@Z
extern "C" int MS_ABI impl__OnChildNotify_CDragListBox__MEAAHI_K_JPEA_J_Z(
    CDragListBox* pThis, UINT p0, ULONGLONG p1, LONGLONG p2, LONGLONG* p3) {
    if (!pThis) {
        return FALSE;
    }
    return impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z(
        pThis, p0, static_cast<unsigned __int64>(p1), static_cast<__int64>(p2), p3);
}
// Symbol: ?PreSubclassWindow@CDragListBox@@UEAAXXZ
extern "C" void MS_ABI impl__PreSubclassWindow_CDragListBox__UEAAXXZ(CDragListBox* pThis) {
    // Retail 0x2944e0 tail-calls the native drag-list initializer.
    ::MakeDragList(pThis->m_hWnd);
}
// Symbol: ?BeginDrag@CDragListBox@@UEAAHVCPoint@@@Z
extern "C" int MS_ABI impl__BeginDrag_CDragListBox__UEAAHVCPoint___Z(CDragListBox* pThis, CPoint pt) {
    return pThis ? pThis->CDragListBox::BeginDrag(pt) : FALSE;
}
// Symbol: ?CancelDrag@CDragListBox@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__CancelDrag_CDragListBox__UEAAXVCPoint___Z(CDragListBox* pThis, CPoint pt) {
    if (pThis) pThis->CDragListBox::CancelDrag(pt);
}
// Symbol: ?Dragging@CDragListBox@@UEAAIVCPoint@@@Z
extern "C" unsigned int MS_ABI impl__Dragging_CDragListBox__UEAAIVCPoint___Z(CDragListBox* pThis, CPoint pt) {
    return pThis ? pThis->CDragListBox::Dragging(pt) : (unsigned int)LB_ERR;
}
// Symbol: ?Dropped@CDragListBox@@UEAAXHVCPoint@@@Z
extern "C" void MS_ABI impl__Dropped_CDragListBox__UEAAXHVCPoint___Z(CDragListBox* pThis, int nSrcIndex, CPoint pt) {
    if (pThis) pThis->CDragListBox::Dropped(nSrcIndex, pt);
}
// Symbol: ?DrawInsert@CDragListBox@@UEAAXH@Z
extern "C" void MS_ABI impl__DrawInsert_CDragListBox__UEAAXH_Z(CDragListBox* pThis, int nItem) {
    if (pThis) pThis->CDragListBox::DrawInsert(nItem);
}
// Symbol: ?DrawSingle@CDragListBox@@QEAAXH@Z
extern "C" void MS_ABI impl__DrawSingle_CDragListBox__QEAAXH_Z(CDragListBox* pThis, int nItem) {
    if (pThis) pThis->DrawSingle(nItem);
}
// Symbol: ??1CDragListBox@@UEAA@XZ
extern "C" void MS_ABI impl___1CDragListBox__UEAA_XZ(CDragListBox* pThis) {
    if (pThis) pThis->CDragListBox::~CDragListBox();
}
namespace {
void DragInsert(CDragListBox* p, int index) {
    reinterpret_cast<void (MS_ABI*)(void*, int)>((*reinterpret_cast<void***>(p))[98])(p, index);
}
}
extern "C" CBrush* MS_ABI impl__GetHalftoneBrush_CDC__SAPEAVCBrush__XZ();
// Retail 0x2944f0 / 0x294540 / 0x294560.
int CDragListBox::BeginDrag(CPoint point) {
    m_nLast = -1;
    DragInsert(this, ::LBItemFromPt(m_hWnd, POINT{point.x, point.y}, TRUE));
    return TRUE;
}
CDragListBox::~CDragListBox() { InstallControlVft(this, g_retailVft_CDragListBox); }
void CDragListBox::CancelDrag(CPoint) { DragInsert(this, -1); }
unsigned int CDragListBox::Dragging(CPoint point) {
    POINT pt{point.x, point.y};
    int index = ::LBItemFromPt(m_hWnd, pt, FALSE);
    DragInsert(this, index);
    ::LBItemFromPt(m_hWnd, pt, TRUE);
    return index == -1 ? DL_STOPCURSOR : DL_MOVECURSOR;
}
// Retail 0x2945c0: move the string and its user data, preserving the insertion index.
void CDragListBox::Dropped(int source, CPoint point) {
    DragInsert(this, -1);
    int target = ::LBItemFromPt(m_hWnd, POINT{point.x, point.y}, TRUE);
    if (source == -1 || target == -1 || target == source || target == source + 1) return;
    int length = static_cast<int>(::SendMessageW(m_hWnd, LB_GETTEXTLEN, source, 0));
    CString text;
    wchar_t* buffer = text.GetBuffer(length > 0 ? length + 1 : 1);
    int copied = static_cast<int>(::SendMessageW(m_hWnd, LB_GETTEXT, source, reinterpret_cast<LPARAM>(buffer)));
    text.ReleaseBuffer(copied < 0 ? 0 : copied);
    LRESULT data = ::SendMessageW(m_hWnd, LB_GETITEMDATA, source, 0);
    ::SendMessageW(m_hWnd, LB_DELETESTRING, source, 0);
    if (source < target) --target;
    int inserted = static_cast<int>(::SendMessageW(m_hWnd, LB_INSERTSTRING, target, reinterpret_cast<LPARAM>(text.GetString())));
    ::SendMessageW(m_hWnd, LB_SETITEMDATA, inserted, data);
    ::SendMessageW(m_hWnd, LB_SETCURSEL, inserted, 0);
}
// Retail 0x294700 / 0x294740: XOR the old marker off and the new marker on.
void CDragListBox::DrawInsert(int index) {
    if (m_nLast == index) return;
    DrawSingle(m_nLast);
    DrawSingle(index);
    m_nLast = index;
}
void CDragListBox::DrawSingle(int index) {
    if (index == -1) return;
    CBrush* brush = impl__GetHalftoneBrush_CDC__SAPEAVCBrush__XZ();
    RECT rect{};
    ::GetClientRect(m_hWnd, &rect);
    HRGN clip = ::CreateRectRgnIndirect(&rect);
    HDC dc = ::GetDC(m_hWnd);
    ::SelectClipRgn(dc, clip);
    ::SendMessageW(m_hWnd, LB_GETITEMRECT, index, reinterpret_cast<LPARAM>(&rect));
    rect.bottom = rect.top + 2;
    rect.top -= 2;
    HGDIOBJ old = ::SelectObject(dc, brush ? brush->m_hObject : nullptr);
    ::PatBlt(dc, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, PATINVERT);
    ::SelectObject(dc, old);
    ::ReleaseDC(m_hWnd, dc);
    ::DeleteObject(clip);
}
