// The window behind the smart docking guides in the middle of a pane.
#define OPENMFC_APPCORE_IMPL
#include "SmartDockingGroupSupport.h"
#include "detail/Pane16MsgmapSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/CMemDCSupport.h"
#include "featurepack/docking/SmartDockingThemeSupport.h"
#include "featurepack/docking/SmartDockingLayered.h"
#include "detail/ClassTables.h"

#include <new>

extern "C" void MS_ABI impl__DrawCentralGroupGuides_CSmartDockingGroupGuidesManager__IEAAXAEAVCDC__AEAVCBrush__1VCRect___Z(
    void* pThis, CDC* pDC, CBrush* pbrBaseBackground, CBrush* pbrBaseBorder, const RECT* prectClient);

using openmfc::detail::SmartDockingGroupWindow;
namespace openmfc::detail::pane16msgmap {
namespace {
using ThisClass = SmartDockingGroupWindow;
const AFX_MSGMAP_ENTRY groupGuideEntries[] = {
    ON_WM_PAINT()
    ON_WM_CLOSE()
    ON_WM_ERASEBKGND()
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
} // namespace
const AFX_MSGMAP classCSmartDockingGroupGuidesWnd_msgmap = {gbm_CSmartDockingGroupGuidesWnd, groupGuideEntries};
} // namespace openmfc::detail::pane16msgmap

const AFX_MSGMAP* SmartDockingGroupWindow::GetMessageMap() const {
    return &classCSmartDockingGroupGuidesWnd_msgmap;
}

namespace {
SmartDockingGroupWindow& Group(void* window) { return *static_cast<SmartDockingGroupWindow*>(window); }

void DrawGuides(SmartDockingGroupWindow& window, CDC& dc, const RECT& client) {
    if (!window.m_pCentralGroup) return;
    impl__DrawCentralGroupGuides_CSmartDockingGroupGuidesManager__IEAAXAEAVCDC__AEAVCBrush__1VCRect___Z(
        window.m_pCentralGroup, &dc, &window.m_brBaseBackground, &window.m_brBaseBorder, &client);
}
}

SmartDockingGroupWindow::SmartDockingGroupWindow() {
    COLORREF background = ::GetSysColor(COLOR_BTNFACE);
    COLORREF border = ::GetSysColor(COLOR_BTNSHADOW);
    SdGetBaseGuideColors(background, border);
    const auto& params = SdParams();
    m_brBaseBackground.Attach(::CreateSolidBrush(
        params.m_clrBaseBackground == CLR_INVALID ? background : params.m_clrBaseBackground));
    m_brBaseBorder.Attach(::CreateSolidBrush(
        params.m_clrBaseBorder == CLR_INVALID ? border : params.m_clrBaseBorder));
}

// Symbol: ??0CSmartDockingGroupGuidesWnd@@IEAA@XZ
extern "C" void* MS_ABI impl___0CSmartDockingGroupGuidesWnd__IEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CSmartDockingGroupGuidesWnd);
    return new (pThis) SmartDockingGroupWindow();
}

// Symbol: ?OnClose@CSmartDockingGroupGuidesWnd@@QEAAXXZ
extern "C" void MS_ABI impl__OnClose_CSmartDockingGroupGuidesWnd__QEAAXXZ(void* pThis) {
    Group(pThis).OnClose();
}

// Symbol: ?OnEraseBkgnd@CSmartDockingGroupGuidesWnd@@QEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CSmartDockingGroupGuidesWnd__QEAAHPEAVCDC___Z(
    void* pThis, CDC* pDC) {
    return Group(pThis).OnEraseBkgnd(pDC);
}

// Symbol: ?OnPaint@CSmartDockingGroupGuidesWnd@@QEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CSmartDockingGroupGuidesWnd__QEAAXXZ(void* pThis) {
    Group(pThis).OnPaint();
}

// Symbol: ?Update@CSmartDockingGroupGuidesWnd@@QEAAXXZ
extern "C" void MS_ABI impl__Update_CSmartDockingGroupGuidesWnd__QEAAXXZ(void* pThis) {
    auto& window = Group(pThis);
    if (!window.m_hWnd || SdTheme() != 2) return;   // AFX_SDT_VS2008 has pictures with an alpha channel
    constexpr BYTE opaque = 255;
    openmfc::detail::UpdateLayeredGuide(window, opaque, [&window](HDC handle, const RECT& client) {
        CDC dc;
        dc.Attach(handle);
        DrawGuides(window, dc, client);
        dc.Detach();
    });
}

void SmartDockingGroupWindow::OnPaint() {
    CPaintDC paint(this);
    alignas(S_Cmemdc) unsigned char storage[sizeof(S_Cmemdc)];
    impl___0CMemDC__QEAA_AEAVCDC__PEAVCWnd___Z(storage, &paint, this);
    auto* buffer = reinterpret_cast<S_Cmemdc*>(storage);
    RECT client{};
    ::GetClientRect(m_hWnd, &client);
    CDC* dc = buffer->m_bMemDC ? reinterpret_cast<CDC*>(&buffer->m_dcMem) : &paint;
    const HBRUSH transparent = ::CreateSolidBrush(SdParams().m_clrTransparent);
    ::FillRect(dc->m_hDC, &client, transparent);
    ::DeleteObject(transparent);
    DrawGuides(*this, *dc, client);
    impl___1CMemDC__UEAA_XZ(storage);
}

void SmartDockingGroupWindow::OnClose() {
    // The docking manager destroys the window.
}

BOOL SmartDockingGroupWindow::OnEraseBkgnd(CDC*) { return TRUE; }
