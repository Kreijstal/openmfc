#pragma once
#include "openmfc/afxmfc.h"
#include "detail/FrameVirtualCall.h"
extern "C" SIZE openmfc_FrameToolbarButtonBaseSize(void*);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
namespace openmfc::detail {
inline void FrameGlobalData() {
    if (!*reinterpret_cast<BOOL*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A)) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
        *reinterpret_cast<BOOL*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A) = TRUE;
    }
}
inline CFont* FrameMenuFont(bool bold = false) {
    FrameGlobalData();
    return reinterpret_cast<CFont*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + (bold ? 0x1c8 : 0x1a8));
}
inline CSize FrameButtonSize(CMFCToolBar* bar) {
    SIZE size = openmfc_FrameToolbarButtonBaseSize(bar);
    if (FrameSlotCall<0x6c8, BOOL>(bar)) {
        auto* vm = CMFCVisualManager::GetInstance();
        CSize extra = FrameCompatibleVirtualCall<0x290>(vm, &CMFCVisualManager::GetButtonExtraBorder);
        size.cx += extra.cx; size.cy += extra.cy;
    }
    return CSize(size);
}
inline CSize FrameMeasureButton(CMFCToolBarButton* button, CDC* dc, const CSize& size) {
    CSize result;
    reinterpret_cast<CSize*(*)(void*, CSize*, CDC*, const CSize*, BOOL)>((*reinterpret_cast<void***>(button))[0x48 / 8])(button, &result, dc, &size, TRUE);
    return result;
}
}
