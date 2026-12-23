// Rectangle tracker geometry, interaction and drawing. The virtual method
// order and member offsets follow the release x64 CRectTracker ABI.
#define OPENMFC_APPCORE_IMPL
#include "detail/GdicoreSupport.h"
#include <new>
#include "detail/ClassTables.h"

extern "C" {
void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
void MS_ABI impl__AfxThrowResourceException__YAXXZ();
void MS_ABI impl__AfxLockTempMaps__YAXXZ();
BOOL MS_ABI impl__AfxUnlockTempMaps__YAHH_Z(int);
HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(LPCWSTR, LPCWSTR);
void MS_ABI impl__DrawDragRect_CDC__QEAAXPEBUtagRECT__UtagSIZE__01PEAVCBrush__2_Z(
    CDC*, const RECT*, SIZE, const RECT*, SIZE, CBrush*, CBrush*);
}

namespace {
enum Style : UINT {
    solidLine = 1, dottedLine = 2, hatchedBorder = 4,
    resizeInside = 8, resizeOutside = 16, hatchInside = 32
};
enum Hit {
    hitNothing = -1, hitTopLeft, hitTopRight, hitBottomRight, hitBottomLeft,
    hitTop, hitRight, hitBottom, hitLeft, hitMiddle
};

struct TrackerResources {
    std::mutex lock;
    HBRUSH hatch = nullptr;
    HPEN dots = nullptr;
    HCURSOR cursors[10]{};
    int handleSize = 0;

    void Clear() {
        if (hatch) ::DeleteObject(hatch);
        if (dots) ::DeleteObject(dots);
        hatch = nullptr;
        dots = nullptr;
    }
    ~TrackerResources() { Clear(); }

    int Initialize() {
        std::lock_guard<std::mutex> guard(lock);
        if (hatch && dots) return handleSize;
        WORD pattern[8] = {0x1111, 0x2222, 0x4444, 0x8888, 0x1111, 0x2222, 0x4444, 0x8888};
        if (HBITMAP bitmap = ::CreateBitmap(8, 8, 1, 1, pattern)) {
            hatch = ::CreatePatternBrush(bitmap);
            ::DeleteObject(bitmap);
        }
        dots = ::CreatePen(PS_DOT, 0, RGB(0, 0, 0));
        if (!hatch || !dots) {
            Clear();
            impl__AfxThrowResourceException__YAXXZ();
        }
        auto module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
            MAKEINTRESOURCEW(0x790b), RT_GROUP_CURSOR);
        auto load = [module](WORD id, LPCWSTR fallback) {
            HCURSOR cursor = ::LoadCursorW(module, MAKEINTRESOURCEW(id));
            return cursor ? cursor : ::LoadCursorW(nullptr, fallback);
        };
        cursors[0] = cursors[2] = load(0x7907, IDC_SIZENWSE);
        cursors[1] = cursors[3] = load(0x7908, IDC_SIZENESW);
        cursors[4] = cursors[6] = load(0x7909, IDC_SIZENS);
        cursors[5] = cursors[7] = load(0x790a, IDC_SIZEWE);
        cursors[8] = load(0x790b, IDC_SIZEALL);
        cursors[9] = load(0x790c, IDC_SIZEALL);
        return handleSize = ::GetProfileIntW(L"windows", L"oleinplaceborderwidth", 4);
    }
};

TrackerResources& Resources() {
    static TrackerResources resources;
    return resources;
}

RECT Normalized(RECT rect) {
    if (rect.left > rect.right) std::swap(rect.left, rect.right);
    if (rect.top > rect.bottom) std::swap(rect.top, rect.bottom);
    return rect;
}

struct Edge {
    int horizontal, vertical;
    int flipX, flipY;
};
constexpr Edge edges[] = {
    {-1,-1, 1,3}, {1,-1, 0,2}, {1,1, 3,1}, {-1,1, 2,0},
    { 0,-1, 4,6}, {1, 0, 7,5}, {0,1, 6,4}, {-1,0, 5,7}
};
struct Coordinates {
    LONG* x;
    LONG* y;
    LONG xValue;
    LONG yValue;
};

struct Tracker {
    UINT style = 0;
    RECT rect{};
    SIZE minimum{};
    int handleSize;
    BOOL allowInvert = FALSE;
    RECT last{};
    SIZE lastSize{};
    BOOL erase = FALSE;
    BOOL finalErase = FALSE;

    Tracker() : handleSize(Resources().Initialize()) {
        minimum.cx = minimum.cy = 2 * handleSize;
    }

    virtual void DrawTrackerRect(const RECT*, CWnd*, CDC*, CWnd*);
    virtual void AdjustRect(int, RECT*);
    // The base OnChangedRect export is an empty client notification hook.
    virtual void OnChangedRect(const RECT&) {}
    virtual UINT GetHandleMask() const;
    virtual ~Tracker() = default;
    virtual int GetHandleSize(const RECT* = nullptr) const;

    int NormalizeHit(int) const;
    Coordinates GetModifyPointers(int);
    RECT GetTrueRect() const;
    RECT GetHandleRect(int) const;
    int HitTestHandles(POINT) const;
    void Draw(CDC*) const;
    BOOL SetCursor(CWnd*, UINT) const;
    BOOL TrackHandle(int, CWnd*, POINT, CWnd*);
};

static_assert(sizeof(Tracker) == 0x50 && offsetof(Tracker, rect) == 0xc);
static_assert(offsetof(Tracker, handleSize) == 0x24 && offsetof(Tracker, last) == 0x2c);
static_assert(offsetof(Tracker, finalErase) == 0x48);

int Tracker::GetHandleSize(const RECT* bounds) const {
    if (style & resizeOutside) return handleSize;
    RECT r = Normalized(bounds ? *bounds : rect);
    return (std::min)(handleSize, int((std::min)(r.right - r.left, r.bottom - r.top) / 2));
}

UINT Tracker::GetHandleMask() const {
    RECT r = Normalized(rect);
    UINT mask = 0x0f;
    if (r.right - r.left > 3 * handleSize + 4) mask |= 0x50;
    if (r.bottom - r.top > 3 * handleSize + 4) mask |= 0xa0;
    return mask;
}

int Tracker::NormalizeHit(int handle) const {
    if (handle == hitNothing || handle == hitMiddle) return handle;
    if (handle < hitTopLeft || handle > hitLeft) impl__AfxThrowInvalidArgException__YAXXZ();
    if (rect.right < rect.left) handle = edges[handle].flipX;
    if (rect.bottom < rect.top) handle = edges[handle].flipY;
    return handle;
}

Coordinates Tracker::GetModifyPointers(int handle) {
    if (handle < hitTopLeft || handle > hitMiddle) impl__AfxThrowInvalidArgException__YAXXZ();
    auto edge = edges[handle == hitMiddle ? hitTopLeft : handle];
    LONG* x = !edge.horizontal ? nullptr : edge.horizontal < 0 ? &rect.left : &rect.right;
    LONG* y = !edge.vertical ? nullptr : edge.vertical < 0 ? &rect.top : &rect.bottom;
    return {x, y, x ? *x : rect.left + std::abs(rect.right - rect.left) / 2,
                  y ? *y : rect.top + std::abs(rect.bottom - rect.top) / 2};
}

RECT Tracker::GetTrueRect() const {
    RECT r = Normalized(rect);
    int border = style & (resizeOutside | hatchedBorder) ? GetHandleSize() - 1 : 0;
    if (style & (solidLine | dottedLine)) ++border;
    ::InflateRect(&r, border, border);
    return r;
}

RECT Tracker::GetHandleRect(int handle) const {
    if (handle < hitTopLeft || handle > hitLeft) impl__AfxThrowInvalidArgException__YAXXZ();
    RECT r = Normalized(rect);
    if (style & (solidLine | dottedLine)) ::InflateRect(&r, 1, 1);
    auto edge = edges[NormalizeHit(handle)];
    int size = GetHandleSize();
    if (style & resizeOutside) ::InflateRect(&r, size - 1, size - 1);
    auto position = [size](LONG a, LONG b, int side) {
        return side < 0 ? a : side > 0 ? b - size : a + (b - a - size) / 2;
    };
    LONG x = position(r.left, r.right, edge.horizontal);
    LONG y = position(r.top, r.bottom, edge.vertical);
    return {x, y, x + size, y + size};
}

int Tracker::HitTestHandles(POINT point) const {
    UINT mask = GetHandleMask();
    RECT r = GetTrueRect();
    if (!::PtInRect(&r, point)) return hitNothing;
    for (int i = 0; i < 8; ++i) {
        if (!(mask & (1u << i))) continue;
        RECT handle = GetHandleRect(i);
        if (::PtInRect(&handle, point)) return i;
    }
    if (style & hatchedBorder) return hitMiddle;
    r = Normalized(rect);
    ::InflateRect(&r, 1, 1);
    return ::PtInRect(&r, point) ? hitMiddle : hitNothing;
}

void Tracker::AdjustRect(int handle, RECT*) {
    if (handle == hitMiddle) return;
    auto coord = GetModifyPointers(handle);
    auto clamp = [this](LONG* edge, LONG& lower, LONG& upper, LONG limit) {
        if (!edge) return;
        LONG span = upper - lower;
        if (allowInvert && span < 0) {
            span = -span;
            limit = -limit;
        }
        if (span < std::abs(limit)) {
            if (edge == &lower) lower = upper - limit;
            else upper = lower + limit;
        }
    };
    clamp(coord.x, rect.left, rect.right, minimum.cx);
    clamp(coord.y, rect.top, rect.bottom, minimum.cy);
}

BOOL Tracker::SetCursor(CWnd* wnd, UINT hit) const {
    if (hit != HTCLIENT || !wnd) return FALSE;
    POINT pt{};
    if (!::GetCursorPos(&pt) || !::ScreenToClient(wnd->m_hWnd, &pt)) return FALSE;
    int handle = NormalizeHit(HitTestHandles(pt));
    if (handle == hitNothing) return FALSE;
    if (handle == hitMiddle && (style & hatchedBorder) && !::PtInRect(&rect, pt)) handle = 9;
    ::SetCursor(Resources().cursors[handle]);
    return TRUE;
}

void Tracker::DrawTrackerRect(const RECT* bounds, CWnd* clip, CDC* dc, CWnd* wnd) {
    if (!bounds || !dc) return;
    RECT r = Normalized(*bounds);
    if (clip && wnd)
        ::MapWindowPoints(wnd->m_hWnd, clip->m_hWnd, reinterpret_cast<POINT*>(&r), 2);
    int border = finalErase ? 0 : 1;
    if (!finalErase && (style & hatchedBorder)) {
        border = (std::max)(1, GetHandleSize(&r) - 1);
        ::InflateRect(&r, border, border);
    }
    if (erase && !finalErase) return;
    SIZE size{border, border};
    impl__DrawDragRect_CDC__QEAAXPEBUtagRECT__UtagSIZE__01PEAVCBrush__2_Z(
        dc, &r, size, &last, lastSize, nullptr, nullptr);
    last = r;
    lastSize = size;
}

void Tracker::Draw(CDC* dc) const {
    if (!dc || !dc->GetSafeHdc()) return;
    auto& resources = Resources();
    HDC hdc = dc->GetSafeHdc();
    int saved = dc->SaveDC();
    dc->SetMapMode(MM_TEXT);
    dc->SetViewportOrg(0, 0);
    ::SetWindowOrgEx(hdc, 0, 0, nullptr);
    RECT r = Normalized(rect);
    if (style & (solidLine | dottedLine)) {
        ::SelectObject(hdc, style & dottedLine ? resources.dots : ::GetStockObject(BLACK_PEN));
        ::SelectObject(hdc, ::GetStockObject(NULL_BRUSH));
        int old = ::SetROP2(hdc, R2_COPYPEN);
        ::InflateRect(&r, 1, 1);
        ::Rectangle(hdc, r.left, r.top, r.right, r.bottom);
        ::SetROP2(hdc, old);
    }
    if (style & (hatchInside | hatchedBorder)) {
        ::UnrealizeObject(resources.hatch);
        ::SelectObject(hdc, resources.hatch);
        if (style & hatchInside) {
            ::SelectObject(hdc, ::GetStockObject(NULL_PEN));
            ::SetBkMode(hdc, TRANSPARENT);
            int old = ::SetROP2(hdc, R2_MASKNOTPEN);
            ::Rectangle(hdc, r.left, r.top, r.right, r.bottom);
            ::SetROP2(hdc, old);
        }
        if (style & hatchedBorder) {
            ::SetBkMode(hdc, OPAQUE);
            RECT outer = GetTrueRect();
            auto fill = [hdc](LONG l, LONG t, LONG r, LONG b) {
                if (l < r && t < b) ::PatBlt(hdc, l, t, r - l, b - t, 0x000f0001);
            };
            fill(outer.left, outer.top, outer.right, r.top);
            fill(outer.left, r.bottom, outer.right, outer.bottom);
            fill(outer.left, r.top, r.left, r.bottom);
            fill(r.right, r.top, outer.right, r.bottom);
        }
    }
    if (style & (resizeInside | resizeOutside)) {
        UINT mask = GetHandleMask();
        for (int i = 0; i < 8; ++i) {
            if (!(mask & (1u << i))) continue;
            RECT handle = GetHandleRect(i);
            ::FillRect(hdc, &handle, static_cast<HBRUSH>(::GetStockObject(BLACK_BRUSH)));
        }
    }
    dc->RestoreDC(saved);
}

struct TrackingContext {
    HWND owner, clip;
    HDC handle = nullptr;

    TrackingContext(HWND owner, HWND clip) : owner(owner), clip(clip) {
        impl__AfxLockTempMaps__YAXXZ();
        ::SetCapture(owner);
        ::UpdateWindow(owner);
        if (clip) ::UpdateWindow(clip);
        handle = clip ? ::GetDCEx(clip, nullptr, DCX_CACHE) : ::GetDC(owner);
    }
    ~TrackingContext() {
        if (handle) ::ReleaseDC(clip ? clip : owner, handle);
        if (::GetCapture() == owner) ::ReleaseCapture();
        impl__AfxUnlockTempMaps__YAHH_Z(FALSE);
    }
};

BOOL Tracker::TrackHandle(int handle, CWnd* wnd, POINT start, CWnd* clip) {
    if (!wnd || !wnd->m_hWnd || ::GetCapture()) return FALSE;
    RECT original = rect;
    auto coord = GetModifyPointers(handle);
    LONG dx = start.x - coord.xValue, dy = start.y - coord.yValue;
    TrackingContext context(wnd->m_hWnd, clip ? clip->m_hWnd : nullptr);
    CDC* dc = GetTempDC(context.handle);
    if (!dc) impl__AfxThrowInvalidArgException__YAXXZ();
    BOOL drawn = FALSE;
    MSG msg{};
    while (::GetCapture() == context.owner) {
        BOOL result = ::GetMessageW(&msg, nullptr, 0, 0);
        if (result <= 0) {
            if (!result) ::PostQuitMessage(int(msg.wParam));
            break;
        }
        if (::GetCapture() != context.owner) break;
        if (msg.message == WM_RBUTTONDOWN || (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE)) {
            if (drawn) {
                finalErase = erase = TRUE;
                DrawTrackerRect(&rect, clip, dc, wnd);
            }
            rect = original;
            break;
        }
        if (msg.message != WM_MOUSEMOVE && msg.message != WM_LBUTTONUP) {
            if (msg.message != WM_KEYDOWN) ::DispatchMessageW(&msg);
            continue;
        }
        RECT previous = rect;
        if (coord.x) *coord.x = SHORT(LOWORD(msg.lParam)) - dx;
        if (coord.y) *coord.y = SHORT(HIWORD(msg.lParam)) - dy;
        if (handle == hitMiddle) {
            rect.right = rect.left + original.right - original.left;
            rect.bottom = rect.top + original.bottom - original.top;
        }
        AdjustRect(handle, &rect);
        finalErase = msg.message == WM_LBUTTONUP;
        if (!finalErase && ::EqualRect(&rect, &previous)) continue;
        if (drawn) {
            erase = TRUE;
            DrawTrackerRect(&previous, clip, dc, wnd);
        }
        OnChangedRect(previous);
        if (finalErase) break;
        drawn = TRUE;
        if (!::EqualRect(&rect, &previous)) {
            erase = FALSE;
            DrawTrackerRect(&rect, clip, dc, wnd);
        }
    }
    erase = FALSE;
    if (!drawn) rect = original;
    return !::EqualRect(&original, &rect);
}
} // namespace

extern "C" {
// Symbol: ?AfxTrackerTerm@@YAXXZ
void MS_ABI impl__AfxTrackerTerm__YAXXZ() {
    auto& resources = Resources();
    std::lock_guard<std::mutex> guard(resources.lock);
    resources.Clear();
}

// Symbol: ??0CRectTracker@@QEAA@PEBUtagRECT@@I@Z
void* MS_ABI impl___0CRectTracker__QEAA_PEBUtagRECT__I_Z(Tracker* self, const RECT* source, UINT style) {
    const openmfc::detail::tables::InstallOnReturn installTable(self, openmfc::detail::tables::of::CRectTracker);
    new (self) Tracker;
    if (source) self->rect = *source;
    self->style = style;
    return self;
}

// Symbol: ??1CRectTracker@@UEAA@XZ
void MS_ABI impl___1CRectTracker__UEAA_XZ(Tracker* self) {
    self->Tracker::~Tracker();
}

// Symbol: ?Construct@CRectTracker@@IEAAXXZ
void MS_ABI impl__Construct_CRectTracker__IEAAXXZ(Tracker* self) {
    new (self) Tracker;
}

// Symbol: ?GetHandleSize@CRectTracker@@MEBAHPEBUtagRECT@@@Z
int MS_ABI impl__GetHandleSize_CRectTracker__MEBAHPEBUtagRECT___Z(const Tracker* self, const RECT* rect) {
    return self->Tracker::GetHandleSize(rect);
}

// Symbol: ?GetHandleMask@CRectTracker@@UEBAIXZ
unsigned int MS_ABI impl__GetHandleMask_CRectTracker__UEBAIXZ(const Tracker* self) {
    return self->Tracker::GetHandleMask();
}

// Symbol: ?GetHandleRect@CRectTracker@@IEBAXHPEAVCRect@@@Z
void MS_ABI impl__GetHandleRect_CRectTracker__IEBAXHPEAVCRect___Z(const Tracker* self, int handle, RECT* rect) {
    *rect = self->GetHandleRect(handle);
}

// Symbol: ?GetModifyPointers@CRectTracker@@IEAAXHPEAPEAH0PEAH1@Z
void MS_ABI impl__GetModifyPointers_CRectTracker__IEAAXHPEAPEAH0PEAH1_Z(
    Tracker* self, int handle, int** x, int** y, int* valueX, int* valueY) {
    auto coord = self->GetModifyPointers(handle);
    if (x) *x = reinterpret_cast<int*>(coord.x);
    if (y) *y = reinterpret_cast<int*>(coord.y);
    if (valueX) *valueX = coord.xValue;
    if (valueY) *valueY = coord.yValue;
}

// Symbol: ?GetTrueRect@CRectTracker@@QEBAXPEAUtagRECT@@@Z
void MS_ABI impl__GetTrueRect_CRectTracker__QEBAXPEAUtagRECT___Z(const Tracker* self, RECT* bounds) {
    *bounds = self->GetTrueRect();
}

// Symbol: ?HitTestHandles@CRectTracker@@IEBAHVCPoint@@@Z
int MS_ABI impl__HitTestHandles_CRectTracker__IEBAHVCPoint___Z(const Tracker* self, POINT pt) {
    return self->HitTestHandles(pt);
}

// Symbol: ?HitTest@CRectTracker@@QEBAHVCPoint@@@Z
int MS_ABI impl__HitTest_CRectTracker__QEBAHVCPoint___Z(const Tracker* self, POINT pt) {
    RECT bounds = self->GetTrueRect();
    if (!::PtInRect(&bounds, pt)) return hitNothing;
    return self->style & (resizeInside | resizeOutside) ? self->HitTestHandles(pt) : hitMiddle;
}

// Symbol: ?NormalizeHit@CRectTracker@@QEBAHH@Z
int MS_ABI impl__NormalizeHit_CRectTracker__QEBAHH_Z(const Tracker* self, int handle) {
    return self->NormalizeHit(handle);
}

// Symbol: ?OnChangedRect@CRectTracker@@UEAAXAEBVCRect@@@Z
void MS_ABI impl__OnChangedRect_CRectTracker__UEAAXAEBVCRect___Z(Tracker* self, const RECT& previous) {
    self->Tracker::OnChangedRect(previous);
}

// Symbol: ?AdjustRect@CRectTracker@@UEAAXHPEAUtagRECT@@@Z
void MS_ABI impl__AdjustRect_CRectTracker__UEAAXHPEAUtagRECT___Z(Tracker* self, int handle, RECT* rect) {
    self->Tracker::AdjustRect(handle, rect);
}

// Symbol: ?DrawTrackerRect@CRectTracker@@UEAAXPEBUtagRECT@@PEAVCWnd@@PEAVCDC@@1@Z
void MS_ABI impl__DrawTrackerRect_CRectTracker__UEAAXPEBUtagRECT__PEAVCWnd__PEAVCDC__1_Z(
    Tracker* self, const RECT* r, CWnd* clip, CDC* dc, CWnd* owner) {
    self->Tracker::DrawTrackerRect(r, clip, dc, owner);
}

// Symbol: ?Draw@CRectTracker@@QEBAXPEAVCDC@@@Z
void MS_ABI impl__Draw_CRectTracker__QEBAXPEAVCDC___Z(const Tracker* self, CDC* dc) {
    self->Draw(dc);
}

// Symbol: ?SetCursor@CRectTracker@@QEBAHPEAVCWnd@@I@Z
int MS_ABI impl__SetCursor_CRectTracker__QEBAHPEAVCWnd__I_Z(const Tracker* self, CWnd* wnd, UINT hit) {
    return self->SetCursor(wnd, hit);
}

// Symbol: ?Track@CRectTracker@@QEAAHPEAVCWnd@@VCPoint@@H0@Z
int MS_ABI impl__Track_CRectTracker__QEAAHPEAVCWnd__VCPoint__H0_Z(
    Tracker* self, CWnd* wnd, POINT start, BOOL allowInvert, CWnd* clip) {
    int handle = self->HitTestHandles(start);
    if (handle == hitNothing) return FALSE;
    self->allowInvert = allowInvert;
    return self->TrackHandle(handle, wnd, start, clip);
}

// Symbol: ?TrackRubberBand@CRectTracker@@QEAAHPEAVCWnd@@VCPoint@@H@Z
int MS_ABI impl__TrackRubberBand_CRectTracker__QEAAHPEAVCWnd__VCPoint__H_Z(
    Tracker* self, CWnd* wnd, POINT start, BOOL allowInvert) {
    self->allowInvert = allowInvert;
    self->rect = {start.x, start.y, start.x, start.y};
    return self->TrackHandle(hitBottomRight, wnd, start, nullptr);
}

// Symbol: ?TrackHandle@CRectTracker@@IEAAHHPEAVCWnd@@VCPoint@@0@Z
int MS_ABI impl__TrackHandle_CRectTracker__IEAAHHPEAVCWnd__VCPoint__0_Z(
    Tracker* self, int handle, CWnd* wnd, POINT start, CWnd* clip) {
    return self->TrackHandle(handle, wnd, start, clip);
}

} // extern "C"
