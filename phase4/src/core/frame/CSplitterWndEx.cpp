// CSplitterWndEx — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/ClassTables.h"

extern "C" void* MS_ABI impl___0CSplitterWnd__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CSplitterWnd__UEAA_XZ(void* pThis);

// Symbol: ??0CSplitterWndEx@@QEAA@XZ
extern "C" void* MS_ABI impl___0CSplitterWndEx__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CSplitterWndEx);
    return pThis ? impl___0CSplitterWnd__QEAA_XZ(pThis) : nullptr;
}
// Symbol: ??1CSplitterWndEx@@UEAA@XZ
extern "C" void MS_ABI impl___1CSplitterWndEx__UEAA_XZ(void* pThis) {
    if (pThis) impl___1CSplitterWnd__UEAA_XZ(pThis);
}
// Symbol: ?OnDrawSplitter@CSplitterWndEx@@UEAAXPEAVCDC@@W4ESplitType@CSplitterWnd@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__OnDrawSplitter_CSplitterWndEx__UEAAXPEAVCDC__W4ESplitType_CSplitterWnd__AEBVCRect___Z(
    CSplitterWnd* pThis, CDC* pDC, int type, const CRect& bounds) {
    if (!pThis) return;
    if (!pDC) {
        ::RedrawWindow(pThis->m_hWnd, bounds, nullptr, RDW_INVALIDATE | RDW_NOCHILDREN);
        return;
    }
    CRect rect = bounds;
    auto* manager = CMFCVisualManager::GetInstance();
    auto* splitter = reinterpret_cast<CSplitterWndEx*>(pThis);
    switch (type) {   // CSplitterWnd::ESplitType
    case 0: manager->OnDrawSplitterBox(pDC, splitter, rect); break;
    case 1: manager->OnFillSplitterBackground(pDC, splitter, rect); break;
    case 2: break;   // the intersection keeps the background
    case 3: manager->OnDrawSplitterBorder(pDC, splitter, rect); break;
    }
}
