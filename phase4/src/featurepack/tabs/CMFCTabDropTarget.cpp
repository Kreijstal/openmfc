// CMFCTabDropTarget — OpenMFC implementation.
// The drop target of a tab control passes everything on to the control.

#include "openmfc/afxmfc.h"

#ifndef MS_ABI
#ifdef __GNUC__
#define MS_ABI __attribute__((ms_abi))
#else
#define MS_ABI
#endif
#endif

extern "C" int impl__m_bCustomizeMode_CMFCToolBar__1HA;

namespace {
// Tabs take toolbar buttons, and only while the toolbars are customized.
bool Accepts(COleDataObject* data) {
    return impl__m_bCustomizeMode_CMFCToolBar__1HA && data &&
        data->IsDataAvailable(CMFCToolBarButton::GetClipboardFormat());
}
}

BOOL CMFCTabDropTarget::Register(CMFCBaseTabCtrl* tabs) {
    if (!COleDropTarget::Register(tabs)) return FALSE;
    m_pOwner = tabs;
    return TRUE;
}

DROPEFFECT CMFCTabDropTarget::OnDragEnter(CWnd*, COleDataObject* data, DWORD keys, CPoint point) {
    return m_pOwner && Accepts(data) ? m_pOwner->OnDragEnter(data, keys, point) : DROPEFFECT_NONE;
}

DROPEFFECT CMFCTabDropTarget::OnDragOver(CWnd*, COleDataObject* data, DWORD keys, CPoint point) {
    return m_pOwner && Accepts(data) ? m_pOwner->OnDragOver(data, keys, point) : DROPEFFECT_NONE;
}

DROPEFFECT CMFCTabDropTarget::OnDropEx(CWnd*, COleDataObject* data, DROPEFFECT effect, DROPEFFECT, CPoint point) {
    return m_pOwner && Accepts(data) && m_pOwner->OnDrop(data, effect, point) ? effect : DROPEFFECT_NONE;
}

void CMFCTabDropTarget::OnDragLeave(CWnd*) {
    if (m_pOwner) m_pOwner->OnDragLeave();
}

namespace {
// The exported functions take a point as the 8 bytes it is passed in.
CPoint Point(unsigned long long point) {
    return CPoint(static_cast<int>(point & 0xffffffff), static_cast<int>(point >> 32));
}
}

// Symbol: ?OnDragEnter@CMFCTabDropTarget@@UEAAKPEAVCWnd@@PEAVCOleDataObject@@KVCPoint@@@Z
extern "C" DWORD MS_ABI
impl__OnDragEnter_CMFCTabDropTarget__UEAAKPEAVCWnd__PEAVCOleDataObject__KVCPoint___Z(
    void* pThis, void* /*pWnd*/, void* pDataObject, DWORD dwKeyState, unsigned long long point)
{
    if (!pThis) return DROPEFFECT_NONE;
    return static_cast<CMFCTabDropTarget*>(pThis)->CMFCTabDropTarget::OnDragEnter(
        nullptr, static_cast<COleDataObject*>(pDataObject), dwKeyState, Point(point));
}
// Symbol: ?OnDragOver@CMFCTabDropTarget@@UEAAKPEAVCWnd@@PEAVCOleDataObject@@KVCPoint@@@Z
extern "C" DWORD MS_ABI
impl__OnDragOver_CMFCTabDropTarget__UEAAKPEAVCWnd__PEAVCOleDataObject__KVCPoint___Z(
    void* pThis, void* /*pWnd*/, void* pDataObject, DWORD dwKeyState, unsigned long long point)
{
    if (!pThis) return DROPEFFECT_NONE;
    return static_cast<CMFCTabDropTarget*>(pThis)->CMFCTabDropTarget::OnDragOver(
        nullptr, static_cast<COleDataObject*>(pDataObject), dwKeyState, Point(point));
}
// Symbol: ?OnDragLeave@CMFCTabDropTarget@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI
impl__OnDragLeave_CMFCTabDropTarget__UEAAXPEAVCWnd___Z(void* pThis, void* /*pWnd*/)
{
    if (pThis) static_cast<CMFCTabDropTarget*>(pThis)->CMFCTabDropTarget::OnDragLeave(nullptr);
}
// Symbol: ?OnDropEx@CMFCTabDropTarget@@UEAAKPEAVCWnd@@PEAVCOleDataObject@@KKVCPoint@@@Z
extern "C" DWORD MS_ABI
impl__OnDropEx_CMFCTabDropTarget__UEAAKPEAVCWnd__PEAVCOleDataObject__KKVCPoint___Z(
    void* pThis, void* /*pWnd*/, void* pDataObject, DWORD dropEffect,
    DWORD /*dropList*/, unsigned long long point)
{
    if (!pThis) return DROPEFFECT_NONE;
    return static_cast<CMFCTabDropTarget*>(pThis)->CMFCTabDropTarget::OnDropEx(
        nullptr, static_cast<COleDataObject*>(pDataObject), dropEffect, dropEffect, Point(point));
}
// Symbol: ?Register@CMFCTabDropTarget@@QEAAHPEAVCMFCBaseTabCtrl@@@Z
extern "C" int MS_ABI
impl__Register_CMFCTabDropTarget__QEAAHPEAVCMFCBaseTabCtrl___Z(void* pThis, void* pOwner)
{
    return pThis && pOwner &&
        static_cast<CMFCTabDropTarget*>(pThis)->Register(static_cast<CMFCBaseTabCtrl*>(pOwner));
}
