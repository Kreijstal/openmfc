// CMDITabProxyWnd: the invisible window that stands for a document on the
// taskbar. Windows asks it for pictures of the document and sends it the
// commands of the user.

#define OPENMFC_APPCORE_IMPL

#include "detail/ClassTables.h"
#include "detail/Frame01MsgmapSupport.h"
#include "detail/MfccoreSupport.h"
#include "openmfc/afxmfc.h"

#include <algorithm>
#include <new>

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDITabProxyWnd__SAPEAUCRuntimeClass__XZ();
extern "C" CDC* MS_ABI impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(HDC hDC);
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* pThis);

namespace {
// The functions of the desktop window manager are missing in old versions of Windows.
template<class Function>
Function DwmFunction(const char* name) {
    static const HMODULE library = ::LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    return library ? reinterpret_cast<Function>(::GetProcAddress(library, name)) : nullptr;
}

class Bitmap {
public:
    explicit Bitmap(HBITMAP bitmap) : m_bitmap(bitmap) {}
    ~Bitmap() { if (m_bitmap) ::DeleteObject(m_bitmap); }
    Bitmap(const Bitmap&) = delete;
    Bitmap& operator=(const Bitmap&) = delete;
    operator HBITMAP() const { return m_bitmap; }
    HBITMAP Detach() { return std::exchange(m_bitmap, nullptr); }

private:
    HBITMAP m_bitmap;
};

// A memory device context with a bitmap in it.
class Canvas {
public:
    explicit Canvas(HBITMAP bitmap) : m_dc(::CreateCompatibleDC(nullptr)), m_previous(::SelectObject(m_dc, bitmap)) {}
    ~Canvas() {
        ::SelectObject(m_dc, m_previous);
        ::DeleteDC(m_dc);
    }
    Canvas(const Canvas&) = delete;
    Canvas& operator=(const Canvas&) = delete;
    operator HDC() const { return m_dc; }

private:
    HDC m_dc;
    HGDIOBJ m_previous;
};

HBITMAP CreatePicture(SIZE size, DWORD** pixels = nullptr) {
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), size.cx, size.cy, 1, 32, BI_RGB};
    void* bits = nullptr;
    const HBITMAP bitmap = ::CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (pixels) *pixels = static_cast<DWORD*>(bits);
    return bitmap;
}

// GDI leaves the alpha values of what it draws at zero.
void MakeOpaque(DWORD* pixels, SIZE size) {
    ::GdiFlush();
    std::for_each(pixels, pixels + size_t(size.cx) * size.cy, [](DWORD& pixel) { pixel |= 0xff000000; });
}

SIZE ClientSize(const CWnd* window) {
    RECT client{};
    if (window && window->m_hWnd) ::GetClientRect(window->m_hWnd, &client);
    return {client.right, client.bottom};
}

// A document without a view shows itself.
CWnd* PreviewWindow(CMDIChildWndEx& document) {
    auto* window = document.GetTaskbarPreviewWnd();
    return window ? window : &document;
}

CMDIFrameWndEx* MainFrame(const CMDIChildWndEx* document) {
    auto* frame = document ? impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(document) : nullptr;
    return frame && frame->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx)) ? static_cast<CMDIFrameWndEx*>(frame) : nullptr;
}
}

CMDITabProxyWnd::CMDITabProxyWnd() = default;
CMDITabProxyWnd::~CMDITabProxyWnd() = default;

CRuntimeClass* CMDITabProxyWnd::GetThisClass() { return impl__GetThisClass_CMDITabProxyWnd__SAPEAUCRuntimeClass__XZ(); }
CRuntimeClass* CMDITabProxyWnd::GetRuntimeClass() const { return GetThisClass(); }
const AFX_MSGMAP* CMDITabProxyWnd::GetMessageMap() const {
    return &openmfc::detail::frame01msgmap::classCMDITabProxyWnd_msgmap;
}

void CMDITabProxyWnd::SetRelatedMDIChildFrame(CMDIChildWndEx* document) { m_pRelatedMDIChildFrame = document; }

BOOL CMDITabProxyWnd::IsMDIChildActive() const {
    const auto* frame = MainFrame(m_pRelatedMDIChildFrame);
    return frame && !::IsIconic(frame->m_hWnd) && frame->MDIGetActive() == m_pRelatedMDIChildFrame;
}

// A picture of the document that fits into the given size and keeps its proportions.
HBITMAP CMDITabProxyWnd::GetClientBitmap(int width, int height, BOOL thumbnail) {
    if (!m_pRelatedMDIChildFrame || width <= 0 || height <= 0) return nullptr;
    auto* window = PreviewWindow(*m_pRelatedMDIChildFrame);
    const SIZE full = ClientSize(window);
    if (full.cx <= 0 || full.cy <= 0) return nullptr;

    DWORD* pixels = nullptr;
    Bitmap picture(CreatePicture(full, &pixels));
    if (!picture) return nullptr;
    const CRect source(0, 0, full.cx, full.cy);
    BOOL hasAlpha = FALSE;
    {
        const Canvas canvas(picture);
        window->OnDrawIconicThumbnailOrLivePreview(*impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(canvas), source, CSize(width, height), thumbnail, hasAlpha);
    }
    if (!hasAlpha) MakeOpaque(pixels, full);

    const double scale = (std::min)(double(width) / full.cx, double(height) / full.cy);
    const SIZE size{(std::max)(1L, LONG(full.cx * scale)), (std::max)(1L, LONG(full.cy * scale))};
    if (size.cx == full.cx && size.cy == full.cy) return picture.Detach();

    DWORD* scaledPixels = nullptr;
    Bitmap scaled(CreatePicture(size, &scaledPixels));
    if (!scaled) return nullptr;
    const CRect target(0, 0, size.cx, size.cy);
    if (thumbnail && m_pRelatedMDIChildFrame->OnTaskbarTabThumbnailStretch(scaled, target, picture, source))
        return scaled.Detach();
    {
        const Canvas from(picture), to(scaled);
        ::SetStretchBltMode(to, COLORONCOLOR);
        ::StretchBlt(to, 0, 0, size.cx, size.cy, from, 0, 0, full.cx, full.cy, SRCCOPY);
    }
    if (!hasAlpha) MakeOpaque(scaledPixels, size);
    return scaled.Detach();
}

BOOL CMDITabProxyWnd::OnSendIconicThumbnail(int width, int height) {
    using SetThumbnail = HRESULT (WINAPI*)(HWND, HBITMAP, DWORD);
    if (!m_pRelatedMDIChildFrame) return FALSE;
    Bitmap picture(m_pRelatedMDIChildFrame->OnGetIconicThumbnail(width, height));
    const Bitmap own(picture ? nullptr : GetClientBitmap(width, height, TRUE));
    const HBITMAP shown = picture ? picture : own;
    if (const auto set = shown ? DwmFunction<SetThumbnail>("DwmSetIconicThumbnail") : nullptr) set(m_hWnd, shown, 0);
    return FALSE;
}

BOOL CMDITabProxyWnd::OnSendIconicLivePreviewBitmap() {
    using SetPreview = HRESULT (WINAPI*)(HWND, HBITMAP, POINT*, DWORD);
    if (!m_pRelatedMDIChildFrame) return FALSE;
    CPoint position(0, 0);
    Bitmap picture(m_pRelatedMDIChildFrame->OnGetIconicLivePreviewBitmap(IsMDIChildActive(), position));
    const auto* window = picture ? nullptr : PreviewWindow(*m_pRelatedMDIChildFrame);
    const SIZE size = ClientSize(window);
    if (window) {
        if (const auto* frame = MainFrame(m_pRelatedMDIChildFrame))
            ::MapWindowPoints(window->m_hWnd, frame->m_hWnd, reinterpret_cast<POINT*>(&position), 1);
    }
    const Bitmap own(window ? GetClientBitmap(size.cx, size.cy, FALSE) : nullptr);
    const HBITMAP shown = picture ? picture : own;
    POINT origin{position.x, position.y};
    if (const auto set = shown ? DwmFunction<SetPreview>("DwmSetIconicLivePreviewBitmap") : nullptr)
        set(m_hWnd, shown, &origin, 0);
    return FALSE;
}

// The default procedure would move the focus into this invisible window.
void CMDITabProxyWnd::OnActivate(UINT state, CWnd* other, BOOL minimized) {
    if (m_pRelatedMDIChildFrame) m_pRelatedMDIChildFrame->OnTaskbarTabThumbnailActivate(state, other, minimized);
}

int CMDITabProxyWnd::OnMouseActivate(CWnd* desktop, UINT hitTest, UINT message) {
    return m_pRelatedMDIChildFrame ? m_pRelatedMDIChildFrame->OnTaskbarTabThumbnailMouseActivate(desktop, hitTest, message)
                                   : static_cast<int>(Default());
}

// The commands of the thumbnail's menu are meant for the main window, except closing.
void CMDITabProxyWnd::OnSysCommand(UINT command, LPARAM lParam) {
    if (command == SC_CLOSE) {
        ::SendMessageW(m_hWnd, WM_CLOSE, 0, 0);
        return;
    }
    if (!m_pRelatedMDIChildFrame) return;
    if (command != SC_MINIMIZE) m_pRelatedMDIChildFrame->ActivateTopLevelFrame();
    if (const auto* frame = MainFrame(m_pRelatedMDIChildFrame)) ::SendMessageW(frame->m_hWnd, WM_SYSCOMMAND, command, lParam);
}

// The document destroys this window when it is closed.
void CMDITabProxyWnd::OnClose() {
    if (m_pRelatedMDIChildFrame) m_pRelatedMDIChildFrame->OnPressTaskbarThmbnailCloseButton();
}

// Symbol: ??0CMDITabProxyWnd@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMDITabProxyWnd__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMDITabProxyWnd);
    return ::new (pThis) CMDITabProxyWnd;
}
// Symbol: ??1CMDITabProxyWnd@@UEAA@XZ
extern "C" void MS_ABI impl___1CMDITabProxyWnd__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<CMDITabProxyWnd*>(pThis)->CMDITabProxyWnd::~CMDITabProxyWnd();
}
// Symbol: ?CreateObject@CMDITabProxyWnd@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMDITabProxyWnd__SAPEAVCObject__XZ() {
    return impl___0CMDITabProxyWnd__QEAA_XZ(::operator new(sizeof(CMDITabProxyWnd)));
}

// Symbol: ?GetClientBitmap@CMDITabProxyWnd@@QEAAPEAUHBITMAP__@@HHH@Z
extern "C" HBITMAP MS_ABI impl__GetClientBitmap_CMDITabProxyWnd__QEAAPEAUHBITMAP____HHH_Z(
    void* pThis, int nWidth, int nHeight, int bIsThumbnail) {
    return pThis ? static_cast<CMDITabProxyWnd*>(pThis)->GetClientBitmap(nWidth, nHeight, bIsThumbnail) : nullptr;
}

// Symbol: ?IsMDIChildActive@CMDITabProxyWnd@@IEAAHXZ
extern "C" int MS_ABI impl__IsMDIChildActive_CMDITabProxyWnd__IEAAHXZ(void* pThis) {
    return pThis && static_cast<CMDITabProxyWnd*>(pThis)->IsMDIChildActive();
}

// Symbol: ?OnActivate@CMDITabProxyWnd@@IEAAXIPEAVCWnd@@H@Z
extern "C" void MS_ABI impl__OnActivate_CMDITabProxyWnd__IEAAXIPEAVCWnd__H_Z(
    void* pThis, unsigned int nState, CWnd* pWndOther, int bMinimized) {
    if (pThis) static_cast<CMDITabProxyWnd*>(pThis)->OnActivate(nState, pWndOther, bMinimized);
}

// Symbol: ?OnClose@CMDITabProxyWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnClose_CMDITabProxyWnd__IEAAXXZ(void* pThis) {
    if (pThis) static_cast<CMDITabProxyWnd*>(pThis)->OnClose();
}

// Symbol: ?OnMouseActivate@CMDITabProxyWnd@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnMouseActivate_CMDITabProxyWnd__IEAAHPEAVCWnd__II_Z(
    void* pThis, CWnd* pDesktopWnd, unsigned int nHitTest, unsigned int message) {
    return pThis ? static_cast<CMDITabProxyWnd*>(pThis)->OnMouseActivate(pDesktopWnd, nHitTest, message) : 0;
}

// Symbol: ?OnSendIconicLivePreviewBitmap@CMDITabProxyWnd@@IEAAHXZ
extern "C" int MS_ABI impl__OnSendIconicLivePreviewBitmap_CMDITabProxyWnd__IEAAHXZ(void* pThis) {
    return pThis && static_cast<CMDITabProxyWnd*>(pThis)->OnSendIconicLivePreviewBitmap();
}

// Symbol: ?OnSendIconicThumbnail@CMDITabProxyWnd@@IEAAHHH@Z
extern "C" int MS_ABI impl__OnSendIconicThumbnail_CMDITabProxyWnd__IEAAHHH_Z(void* pThis, int cx, int cy) {
    return pThis && static_cast<CMDITabProxyWnd*>(pThis)->OnSendIconicThumbnail(cx, cy);
}

// Symbol: ?OnSysCommand@CMDITabProxyWnd@@IEAAXI_J@Z
extern "C" void MS_ABI impl__OnSysCommand_CMDITabProxyWnd__IEAAXI_J_Z(void* pThis, unsigned int nID, __int64 lParam) {
    if (pThis) static_cast<CMDITabProxyWnd*>(pThis)->OnSysCommand(nID, lParam);
}

// Symbol: ?SetRelatedMDIChildFrame@CMDITabProxyWnd@@QEAAXPEAVCMDIChildWndEx@@@Z
extern "C" void MS_ABI impl__SetRelatedMDIChildFrame_CMDITabProxyWnd__QEAAXPEAVCMDIChildWndEx___Z(
    void* pThis, CMDIChildWndEx* pRelatedMDIFrame) {
    if (pThis) static_cast<CMDITabProxyWnd*>(pThis)->SetRelatedMDIChildFrame(pRelatedMDIFrame);
}
