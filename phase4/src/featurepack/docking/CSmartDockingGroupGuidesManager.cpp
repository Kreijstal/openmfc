// Central smart docking guides share one layered popup window.
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "SmartDockingGroupSupport.h"
#include "SmartDockingThemeSupport.h"

#include <cstddef>
#include <new>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

extern "C" const wchar_t* MS_ABI impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
    UINT, HCURSOR, HBRUSH, HICON);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CSmartDockingGroupGuidesManager__SAPEAUCRuntimeClass__XZ();
extern "C" void* MS_ABI impl___0CSmartDockingGroupGuide__QEAA_XZ(void*);
extern "C" void MS_ABI impl___1CSmartDockingGroupGuide__UEAA_XZ(void*);
extern "C" void MS_ABI impl__Create_CSmartDockingGroupGuide__MEAAXW4SDMarkerPlace_CSmartDockingStandaloneGuide__PEAVCSmartDockingGroupGuidesManager___Z(
    void*, int, void*);
extern "C" void MS_ABI impl__DestroyImages_CSmartDockingGroupGuide__MEAAXXZ(void*);
extern "C" void MS_ABI impl__Draw_CSmartDockingGroupGuide__MEAAXAEAVCDC__H_Z(void*, CDC*, int);
extern "C" void MS_ABI impl__SetVisible_CSmartDockingGroupGuide__QEAAXHH_Z(void*, int, int);
extern "C" void MS_ABI impl__Update_CSmartDockingGroupGuidesWnd__QEAAXXZ(void*);
extern "C" void MS_ABI impl__SetSingleImage_CMFCToolBarImages__QEAAXXZ(CMFCToolBarImages*);

namespace {
using openmfc::detail::SdGroupGuideLayout;
using openmfc::detail::SmartDockingGroupWindow;
constexpr int firstGuide = 4;
constexpr int centerGuide = 8;

struct GroupGuide : SdGroupGuideLayout {
    GroupGuide() { impl___0CSmartDockingGroupGuide__QEAA_XZ(this); }
    ~GroupGuide() { impl___1CSmartDockingGroupGuide__UEAA_XZ(this); }
};

class BaseImage : public CMFCToolBarImages {
public:
    void LoadBase(UINT resource, COLORREF transparent) {
        Clear();
        if (!resource) return;
        m_bMapTo3DColors = FALSE;
        m_bAlwaysLight = TRUE;
        if (Load(resource)) {
            impl__SetSingleImage_CMFCToolBarImages__QEAAXXZ(this);
            m_clrTransparent = transparent;
        }
    }
    bool HasImage() const { return m_hbmImageWell != nullptr; }
};

// MSVC x64 vtable at mfc140u RVA 0x30f618. CObject owns slots 0 through
// 4. The five additional slots are used by CSmartDockingManager, including
// the inline GetGuide which has no standalone DLL export.
class GroupManager : public CObject {
public:
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CSmartDockingGroupGuidesManager__SAPEAUCRuntimeClass__XZ();
    }
    ~GroupManager() override { GroupManager::Destroy(); }
    virtual void Create(CWnd* owner);
    virtual void Destroy();
    virtual void Show(BOOL show) {
        if (::IsWindow(window.m_hWnd)) ::ShowWindow(window.m_hWnd, show ? SW_SHOWNOACTIVATE : SW_HIDE);
    }
    virtual BOOL AdjustPos(CRect host, int showCenter);
    virtual SdGroupGuideLayout* GetGuide(int place) {
        return place >= firstGuide && place <= centerGuide ? &guides[place - firstGuide] : nullptr;
    }
    void Draw(CDC& dc, CBrush& background, CBrush& border, const RECT& client);

    SmartDockingGroupWindow window;
    GroupGuide guides[5];
    BaseImage image;
    CRgn base;
    BOOL created = FALSE;
    BOOL middle = FALSE;
    BOOL layered = FALSE;
};
static_assert(offsetof(GroupManager, window) == 0x08);
static_assert(offsetof(GroupManager, guides) == 0x118);
static_assert(offsetof(GroupManager, image) == 0x1860);
static_assert(offsetof(GroupManager, base) == 0x19f8);
static_assert(offsetof(GroupManager, created) == 0x1a08);
static_assert(offsetof(GroupManager, middle) == 0x1a0c);
static_assert(offsetof(GroupManager, layered) == 0x1a10);
static_assert(sizeof(GroupManager) == 0x1a18);

void GroupManager::Create(CWnd* owner) {
    if (created) return;
    CRgn shape;
    if (!shape.Attach(::CreateRectRgn(0, 0, 0, 0))) return;
    const auto combined = static_cast<HRGN>(shape.GetSafeHandle());
    for (int i = firstGuide; i <= centerGuide; ++i) {
        auto& guide = guides[i - firstGuide];
        openmfc::detail::Virtual<12>(impl__Create_CSmartDockingGroupGuide__MEAAXW4SDMarkerPlace_CSmartDockingStandaloneGuide__PEAVCSmartDockingGroupGuidesManager___Z)(
            &guide, i, this);
        if (guide.m_Rgn_hObject)
            ::CombineRgn(combined, combined, guide.m_Rgn_hObject, RGN_OR);
    }

    const auto& params = SdParams();
    const int theme = SdTheme();
    const auto resource = params.m_uiBaseBmpResID ? params.m_uiBaseBmpResID : theme == 2 ? 0x42e7u : 0u;
    image.LoadBase(resource, params.m_clrTransparent);
    RECT bounds{};
    if (::GetRgnBox(combined, &bounds) <= NULLREGION) return;
    const int inset = params.m_nCentralGroupOffset;
    ::InflateRect(&bounds, -inset, -inset);
    const LONG cx = (bounds.left + bounds.right) / 2;
    const LONG cy = (bounds.top + bounds.bottom) / 2;
    const POINT diamond[] = {{bounds.left, cy}, {cx, bounds.bottom}, {bounds.right, cy}, {cx, bounds.top}};
    base.DeleteObject();
    if (!base.Attach(::CreatePolygonRgn(diamond, 4, ALTERNATE))) return;
    ::CombineRgn(combined, combined, static_cast<HRGN>(base.GetSafeHandle()), RGN_OR);
    ::GetRgnBox(combined, &bounds);

    // A layered window cannot use a CS_OWNDC class.
    const auto* cls = impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
        CS_SAVEBITS, nullptr, nullptr, nullptr);
    if (!cls || !window.CreateEx(WS_EX_TOPMOST | WS_EX_LAYERED, cls, L"", WS_POPUP, bounds, owner, 0)) {
        base.DeleteObject();
        return;
    }
    window.m_pCentralGroup = this;
    if (!params.m_bIsAlphaMarkers && theme != 2) {
        SdEnsureGlobalData();
        ::SetLayeredWindowAttributes(window.m_hWnd, params.m_clrTransparent, 0, LWA_COLORKEY);
    } else {
        impl__Update_CSmartDockingGroupGuidesWnd__QEAAXXZ(&window);
    }
    layered = created = TRUE;
}

void GroupManager::Destroy() {
    if (!created) return;
    created = FALSE;
    if (window.m_hWnd) window.DestroyWindow();
    window.m_pCentralGroup = nullptr;
    for (auto& guide : guides) {
        openmfc::detail::Virtual<13>(impl__DestroyImages_CSmartDockingGroupGuide__MEAAXXZ)(&guide);
        guide.m_pCentralGroup = nullptr;
    }
    base.DeleteObject();
    layered = FALSE;
}

BOOL GroupManager::AdjustPos(CRect host, int showCenter) {
    const auto hwnd = window.m_hWnd;
    if (!hwnd) return FALSE;
    if ((showCenter == 0 || showCenter == 1) && middle != showCenter) {
        middle = showCenter;
        impl__Update_CSmartDockingGroupGuidesWnd__QEAAXXZ(&window);
    }
    RECT client{}, current{};
    if (!::GetClientRect(hwnd, &client) || !::GetWindowRect(hwnd, &current)) return FALSE;
    const int x = (host.right - client.right + client.left + host.left) >> 1;
    const int y = (host.bottom + host.top - client.bottom + client.top) >> 1;
    if (x == current.left && y == current.top) return FALSE;
    return ::SetWindowPos(hwnd, HWND_TOPMOST, x, y, 0, 0, SWP_NOSIZE | SWP_NOACTIVATE);
}

void GroupManager::Draw(CDC& dc, CBrush& background, CBrush& border, const RECT& client) {
    const auto& params = SdParams();
    const BOOL alpha = params.m_bIsAlphaMarkers || SdTheme() == 2;
    if (!alpha) {
        const auto transparent = ::CreateSolidBrush(params.m_clrTransparent);
        ::FillRect(dc.m_hDC, &client, transparent);
        ::DeleteObject(transparent);
    }
    if (image.HasImage()) {
        image.DrawEx(&dc, CRect(client), 0, 1, 1, CRect(0, 0, 0, 0), alpha ? 0xc0 : 0xff);
    } else if (const auto region = static_cast<HRGN>(base.GetSafeHandle())) {
        ::FillRgn(dc.m_hDC, region, static_cast<HBRUSH>(background.GetSafeHandle()));
        const auto& center = guides[4];
        const bool highlighted = middle && !params.m_uiMarkerBmpResID[0] && center.m_bVisible && center.m_bHiLited;
        const auto highlight = highlighted ? ::CreateSolidBrush(RGB(0x41, 0x70, 0xca)) : nullptr;
        ::FrameRgn(dc.m_hDC, region, highlight ? highlight : static_cast<HBRUSH>(border.GetSafeHandle()), 1, 1);
        if (highlight) ::DeleteObject(highlight);
    }
    const int count = middle ? 5 : 4;
    for (int i = 0; i < count; ++i)
        if (guides[i].m_bVisible)
            openmfc::detail::Virtual<14>(impl__Draw_CSmartDockingGroupGuide__MEAAXAEAVCDC__H_Z)(&guides[i], &dc, alpha);
}
} // namespace

// Symbol: ??0CSmartDockingGroupGuidesManager@@QEAA@XZ
extern "C" void* MS_ABI impl___0CSmartDockingGroupGuidesManager__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CSmartDockingGroupGuidesManager);
    return new (pThis) GroupManager();
}
// Symbol: ??1CSmartDockingGroupGuidesManager@@UEAA@XZ
extern "C" void MS_ABI impl___1CSmartDockingGroupGuidesManager__UEAA_XZ(void* pThis) {
    static_cast<GroupManager*>(pThis)->GroupManager::~GroupManager();
}
// Symbol: ?AdjustPos@CSmartDockingGroupGuidesManager@@UEAAHVCRect@@H@Z
extern "C" int MS_ABI impl__AdjustPos_CSmartDockingGroupGuidesManager__UEAAHVCRect__H_Z(
    void* pThis, const RECT* host, int showCenter) {
    return pThis && host && static_cast<GroupManager*>(pThis)->GroupManager::AdjustPos(*host, showCenter);
}
// Symbol: ?Create@CSmartDockingGroupGuidesManager@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__Create_CSmartDockingGroupGuidesManager__UEAAXPEAVCWnd___Z(void* pThis, CWnd* owner) {
    if (pThis) static_cast<GroupManager*>(pThis)->GroupManager::Create(owner);
}
// Symbol: ?CreateObject@CSmartDockingGroupGuidesManager@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CSmartDockingGroupGuidesManager__SAPEAVCObject__XZ() {
    return new (std::nothrow) GroupManager();
}
// Symbol: ?Destroy@CSmartDockingGroupGuidesManager@@UEAAXXZ
extern "C" void MS_ABI impl__Destroy_CSmartDockingGroupGuidesManager__UEAAXXZ(void* pThis) {
    if (pThis) static_cast<GroupManager*>(pThis)->GroupManager::Destroy();
}
// Symbol: ?DrawCentralGroupGuides@CSmartDockingGroupGuidesManager@@IEAAXAEAVCDC@@AEAVCBrush@@1VCRect@@@Z
extern "C" void MS_ABI impl__DrawCentralGroupGuides_CSmartDockingGroupGuidesManager__IEAAXAEAVCDC__AEAVCBrush__1VCRect___Z(
    void* pThis, CDC* dc, CBrush* background, CBrush* border, const RECT* client) {
    if (pThis && dc && dc->m_hDC && background && border && client)
        static_cast<GroupManager*>(pThis)->Draw(*dc, *background, *border, *client);
}
// Symbol: ?GetWindowRect@CSmartDockingGroupGuidesManager@@QEAAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__GetWindowRect_CSmartDockingGroupGuidesManager__QEAAXAEAVCRect___Z(
    void* pThis, RECT* bounds) {
    if (!bounds) return;
    const HWND window = pThis ? static_cast<GroupManager*>(pThis)->window.m_hWnd : nullptr;
    if (!window || !::GetWindowRect(window, bounds)) ::SetRectEmpty(bounds);
}
// Symbol: ?Show@CSmartDockingGroupGuidesManager@@UEAAXH@Z
extern "C" void MS_ABI impl__Show_CSmartDockingGroupGuidesManager__UEAAXH_Z(void* pThis, int show) {
    if (pThis) static_cast<GroupManager*>(pThis)->GroupManager::Show(show);
}
// Symbol: ?ShowGuide@CSmartDockingGroupGuidesManager@@QEAAXW4SDMarkerPlace@CSmartDockingStandaloneGuide@@HH@Z
extern "C" void MS_ABI impl__ShowGuide_CSmartDockingGroupGuidesManager__QEAAXW4SDMarkerPlace_CSmartDockingStandaloneGuide__HH_Z(
    void* pThis, int place, int show, int redraw) {
    if (!pThis) return;
    auto* guide = static_cast<GroupManager*>(pThis)->GetGuide(place);
    if (guide && guide->m_bVisible != show)
        impl__SetVisible_CSmartDockingGroupGuide__QEAAXHH_Z(guide, show, redraw);
}
