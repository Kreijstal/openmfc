// CSmartDockingGroupGuide: a guide of the central group. The group has one
// window; its guides paint themselves into it.

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "featurepack/docking/SmartDocking.h"
#include "featurepack/docking/SmartDockingThemeSupport.h"

#include <new>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

extern "C" void MS_ABI impl__InitImages_CSmartDockingStandaloneGuide__MEAAXAEAVCSmartDockingInfo___Z(void* pThis, void* params);
extern "C" void MS_ABI impl__Update_CSmartDockingGroupGuidesWnd__QEAAXXZ(void* pThis);

namespace openmfc::detail {
namespace {
constexpr int vs2008Theme = 2;       // AFX_SDT_VS2008
constexpr BYTE restingOpacity = 0xc0;
constexpr int openEdge = 7;          // the frame of a guide stops before the middle guide

SmartDockingGroupGuide& Guide(void* object) { return *static_cast<SmartDockingGroupGuide*>(object); }

void DrawGrip(HDC dc, const CRect& bounds, bool vertical) {
    static constexpr COLORREF colors[]{RGB(198, 198, 198), RGB(206, 206, 206)};
    for (int i = 0; i < 2; ++i) {
        const HPEN pen = ::CreatePen(PS_SOLID, 1, colors[i]);
        const auto previous = ::SelectObject(dc, pen);
        ::MoveToEx(dc, bounds.left + (vertical ? i : 0), bounds.top + (vertical ? 0 : i), nullptr);
        if (vertical) ::LineTo(dc, bounds.left + i, bounds.bottom);
        else ::LineTo(dc, bounds.right, bounds.top + i);
        ::SelectObject(dc, previous);
        ::DeleteObject(pen);
    }
}
} // namespace

CWnd* SmartDockingGroupGuide::GroupWindow() const {
    return m_pCentralGroup && m_pCentralGroup->m_Wnd.m_hWnd ? &m_pCentralGroup->m_Wnd : nullptr;
}

void SmartDockingGroupGuide::Create(int place, SmartDockingCentralGroup* centralGroup) {
    m_nSideNo = place;
    m_pCentralGroup = centralGroup;
    Virtual<11>(impl__InitImages_CSmartDockingStandaloneGuide__MEAAXAEAVCSmartDockingInfo___Z)(
        static_cast<void*>(this), static_cast<void*>(&SdParams()));

    CSize total(SdParams().cx, SdParams().cy);
    if (m_bIsDefaultImage) total.cx = total.cy = SdTheme() == vs2008Theme ? 110 : 88;
    const CSize size = m_Image.GetImageSize();
    m_nOffsetX = (total.cx - size.cx) / 2;
    m_nOffsetY = (total.cy - size.cy) / 2;
    switch (place) {
    case CentralLeftGuide: m_nOffsetX = 0; break;
    case CentralRightGuide: m_nOffsetX = total.cx - size.cx; break;
    case CentralTopGuide: m_nOffsetY = 0; break;
    case CentralBottomGuide: m_nOffsetY = total.cy - size.cy; break;
    }
    SetRegionFromImage();
    if (m_Rgn.GetSafeHandle()) ::OffsetRgn(static_cast<HRGN>(m_Rgn.GetSafeHandle()), m_nOffsetX, m_nOffsetY);

    CMFCVisualManager::GetInstance();   // It chooses the color of the frame.
    unsigned long background = ::GetSysColor(COLOR_BTNFACE), frame = ::GetSysColor(COLOR_BTNSHADOW);
    SdGetBaseGuideColors(background, frame);
    m_clrFrame = frame;
    m_penFrame.DeleteObject();
    m_penFrame.Attach(::CreatePen(PS_SOLID, 1, m_clrFrame));
    m_penHighlight.DeleteObject();
    m_penHighlight.Attach(::CreatePen(PS_SOLID, 1, RGB(65, 112, 202)));
}

void SmartDockingGroupGuide::DestroyImages() { m_Rgn.DeleteObject(); }

void SmartDockingGroupGuide::DrawFrame(CDC& dc) {
    const CRect bounds(CPoint(m_nOffsetX, m_nOffsetY), m_Image.GetImageSize());
    CRect grip = bounds;
    POINT frame[4];
    switch (m_nSideNo) {
    case CentralLeftGuide:
        grip.right -= openEdge;
        frame[0] = {grip.right, bounds.top};
        frame[1] = {bounds.left, bounds.top};
        frame[2] = {bounds.left, bounds.bottom};
        frame[3] = {grip.right, bounds.bottom};
        break;
    case CentralRightGuide:
        grip.left += openEdge;
        frame[0] = {grip.left, bounds.top};
        frame[1] = {bounds.right - 1, bounds.top};
        frame[2] = {bounds.right - 1, bounds.bottom};
        frame[3] = {grip.left, bounds.bottom};
        break;
    case CentralTopGuide:
        grip.bottom -= openEdge;
        frame[0] = {bounds.left, grip.bottom};
        frame[1] = {bounds.left, bounds.top};
        frame[2] = {bounds.right, bounds.top};
        frame[3] = {bounds.right, grip.bottom};
        break;
    case CentralBottomGuide:
        grip.top += openEdge;
        frame[0] = {bounds.left, grip.top};
        frame[1] = {bounds.left, bounds.bottom - 1};
        frame[2] = {bounds.right, bounds.bottom - 1};
        frame[3] = {bounds.right, grip.top};
        break;
    default:
        return;
    }
    const auto previous = ::SelectObject(dc.m_hDC, (m_bHiLited ? m_penHighlight : m_penFrame).GetSafeHandle());
    ::MoveToEx(dc.m_hDC, frame[0].x, frame[0].y, nullptr);
    for (int i = 1; i < 4; ++i) ::LineTo(dc.m_hDC, frame[i].x, frame[i].y);
    grip.DeflateRect(1, 1);
    DrawGrip(dc.m_hDC, grip, m_nSideNo == CentralTopGuide || m_nSideNo == CentralBottomGuide);
    ::SelectObject(dc.m_hDC, previous);
}

void SmartDockingGroupGuide::Draw(CDC& dc, BOOL alpha) {
    GuideImage& image = m_bHiLited && !m_ImageHot.IsEmpty() ? m_ImageHot : m_Image;
    image.DrawAt(dc, CPoint(m_nOffsetX, m_nOffsetY), alpha && !m_bHiLited ? restingOpacity : 255);
    if (m_bIsDefaultImage && SdTheme() != vs2008Theme && (!alpha || m_bHiLited)) DrawFrame(dc);
}

void SmartDockingGroupGuide::Highlight(BOOL highlighted) {
    if (m_bHiLited == highlighted) return;
    m_bHiLited = highlighted;
    if (CWnd* window = GroupWindow()) impl__Update_CSmartDockingGroupGuidesWnd__QEAAXXZ(window);
}

void SmartDockingGroupGuide::SetVisible(BOOL visible, BOOL redraw) {
    m_bVisible = visible;
    if (CWnd* window = redraw ? GroupWindow() : nullptr) impl__Update_CSmartDockingGroupGuidesWnd__QEAAXXZ(window);
}

BOOL SmartDockingGroupGuide::IsPtIn(CPoint point) const {
    const CWnd* window = GroupWindow();
    RECT bounds{};
    if (!m_bVisible || !window || !m_Rgn.GetSafeHandle() || !::GetWindowRect(window->m_hWnd, &bounds)) return FALSE;
    return ::PtInRegion(static_cast<HRGN>(m_Rgn.GetSafeHandle()), point.x - bounds.left, point.y - bounds.top);
}
} // namespace openmfc::detail

using openmfc::detail::Guide;

// Symbol: ??0CSmartDockingGroupGuide@@QEAA@XZ
extern "C" void* MS_ABI impl___0CSmartDockingGroupGuide__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CSmartDockingGroupGuide);
    return ::new (pThis) openmfc::detail::SmartDockingGroupGuide;
}
// Symbol: ??1CSmartDockingGroupGuide@@UEAA@XZ
extern "C" void MS_ABI impl___1CSmartDockingGroupGuide__UEAA_XZ(void* pThis) {
    if (pThis) Guide(pThis).openmfc::detail::SmartDockingGroupGuide::~SmartDockingGroupGuide();
}

// The central group places and shows all its guides.
// Symbol: ?AdjustPos@CSmartDockingGroupGuide@@UEAAXVCRect@@@Z
extern "C" void MS_ABI impl__AdjustPos_CSmartDockingGroupGuide__UEAAXVCRect___Z(
    void* /*pThis*/, const RECT* /*prcHost*/) {}

// Symbol: ?Create@CSmartDockingGroupGuide@@MEAAXW4SDMarkerPlace@CSmartDockingStandaloneGuide@@PEAVCSmartDockingGroupGuidesManager@@@Z
extern "C" void MS_ABI impl__Create_CSmartDockingGroupGuide__MEAAXW4SDMarkerPlace_CSmartDockingStandaloneGuide__PEAVCSmartDockingGroupGuidesManager___Z(
    void* pThis, int nSideNo, void* pCentralGroup) {
    if (pThis) Guide(pThis).Create(nSideNo, static_cast<openmfc::detail::SmartDockingCentralGroup*>(pCentralGroup));
}

// Symbol: ?Create@CSmartDockingGroupGuide@@UEAAXW4SDMarkerPlace@CSmartDockingStandaloneGuide@@PEAVCWnd@@@Z
extern "C" void MS_ABI impl__Create_CSmartDockingGroupGuide__UEAAXW4SDMarkerPlace_CSmartDockingStandaloneGuide__PEAVCWnd___Z(
    void* /*pThis*/, int /*nSideNo*/, CWnd* /*pwndOwner*/) {}

// Symbol: ?Destroy@CSmartDockingGroupGuide@@UEAAXXZ
extern "C" void MS_ABI impl__Destroy_CSmartDockingGroupGuide__UEAAXXZ(void* /*pThis*/) {}

// Symbol: ?DestroyImages@CSmartDockingGroupGuide@@MEAAXXZ
extern "C" void MS_ABI impl__DestroyImages_CSmartDockingGroupGuide__MEAAXXZ(void* pThis) {
    if (pThis) Guide(pThis).DestroyImages();
}

// Symbol: ?Draw@CSmartDockingGroupGuide@@MEAAXAEAVCDC@@H@Z
extern "C" void MS_ABI impl__Draw_CSmartDockingGroupGuide__MEAAXAEAVCDC__H_Z(
    void* pThis, CDC* pDC, int bAlpha) {
    if (pThis && pDC) Guide(pThis).Draw(*pDC, bAlpha);
}

// Symbol: ?Highlight@CSmartDockingGroupGuide@@UEAAXH@Z
extern "C" void MS_ABI impl__Highlight_CSmartDockingGroupGuide__UEAAXH_Z(void* pThis, int bHiLite) {
    if (pThis) Guide(pThis).Highlight(bHiLite);
}

// Symbol: ?IsPtIn@CSmartDockingGroupGuide@@UEBAHVCPoint@@@Z
extern "C" int MS_ABI impl__IsPtIn_CSmartDockingGroupGuide__UEBAHVCPoint___Z(
    const void* pThis, long long point) {
    return pThis && Guide(const_cast<void*>(pThis)).IsPtIn(openmfc::detail::UnpackPoint(point));
}

// Symbol: ?SetVisible@CSmartDockingGroupGuide@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetVisible_CSmartDockingGroupGuide__QEAAXHH_Z(
    void* pThis, int bVisible, int bRedraw) {
    if (pThis) Guide(pThis).SetVisible(bVisible, bRedraw);
}

// Symbol: ?Show@CSmartDockingGroupGuide@@UEAAXH@Z
extern "C" void MS_ABI impl__Show_CSmartDockingGroupGuide__UEAAXH_Z(void* /*pThis*/, int /*bShow*/) {}
