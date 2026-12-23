// CMFCOutlookBarPane — OpenMFC implementation.

#include "detail/CMFCOutlookBarPaneSupport.h"
#include "detail/CMFCToolBarImagesSupport.h"
#include "detail/SdkVirtual.h"

#include <algorithm>
#include <cstdio>
#include <memory>
#include <new>
#include <vector>
#include "detail/VirtualCall.h"

using namespace openmfc::detail::outlook;
using openmfc::detail::sdk::Callback;

extern "C" {
// Symbol: ?m_Images@CMFCOutlookBarPane@@1VCMFCToolBarImages@@A
// Button images shared by every pane.
CMFCToolBarImages impl__m_Images_CMFCOutlookBarPane__1VCMFCToolBarImages__A = CMFCToolBarImages();
// Symbol: ?m_csImage@CMFCOutlookBarPane@@1VCSize@@A
// Size of the shared images, set by the first image added.
CSize impl__m_csImage_CMFCOutlookBarPane__1VCSize__A = CSize(0, 0);
} // extern "C"

extern "C" std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" const unsigned char impl__wndTop_CWnd__2V1_B[];
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarPane__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarPaneButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ();
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize*);
extern "C" void MS_ABI impl__SetStdImage_CMFCButton__QEAAXW4IMAGES_IDS_CMenuImages__W4IMAGE_STATE_3_0_Z(
    CMFCButton*, int, int, int);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t*, const wchar_t*);
extern "C" HINSTANCE MS_ABI impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(UINT);
extern "C" int MS_ABI impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHPEAUHINSTANCE____I_Z(
    CString*, HINSTANCE, UINT);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd*);
extern "C" int MS_ABI impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(CWnd*, const CWnd*, int, int, int, int, unsigned int);
extern "C" int MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd*, int);
extern "C" void MS_ABI impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(CWnd*, CWnd*);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__UpdateSysColors_AFX_GLOBAL_DATA__QEAAXXZ(void*);

// CPane and docking
extern "C" void MS_ABI impl__CalcInsideRect_CPane__QEBAXAEAVCRect__H_Z(const CPane*, RECT*, int);
extern "C" void MS_ABI impl__OnNcDestroy_CPane__IEAAXXZ(CPane*);
extern "C" int MS_ABI impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(CBasePane*, int);
extern "C" void MS_ABI impl__RemovePane_CPaneFrameWnd__UEAAXPEAVCBasePane__HH_Z(void*, CBasePane*, int, int);
extern "C" void* MS_ABI impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z(const CBasePane*, int);
extern "C" CBasePane* MS_ABI impl__PaneFromPoint_CBasePane__QEBAPEAV1_VCPoint__H_NPEAUCRuntimeClass___Z(
    const CBasePane*, long long, int, bool, CRuntimeClass*);
extern "C" int MS_ABI impl__AddTab_CBaseTabbedPane__UEAAHPEAVCWnd__HHH_Z(CBaseTabbedPane*, CWnd*, int, int, int);

// CMFCToolBar
extern "C" int MS_ABI impl__OnCreate_CMFCToolBar__IEAAHPEAUtagCREATESTRUCTW___Z(CMFCToolBar*, LPCREATESTRUCTW);
extern "C" void MS_ABI impl__OnDestroy_CMFCToolBar__IEAAXXZ(CMFCToolBar*);
extern "C" void MS_ABI impl__OnSize_CMFCToolBar__IEAAXIHH_Z(CMFCToolBar*, unsigned int, int, int);
extern "C" void MS_ABI impl__OnSysColorChange_CMFCToolBar__IEAAXXZ(CMFCToolBar*);
extern "C" void MS_ABI impl__OnCancelMode_CMFCToolBar__IEAAXXZ(CMFCToolBar*);
extern "C" void MS_ABI impl__OnMouseLeave_CMFCToolBar__IEAAXXZ(CMFCToolBar*);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCToolBar__IEAAXIVCPoint___Z(CMFCToolBar*, unsigned int, CPoint);
extern "C" void MS_ABI impl__OnLButtonUp_CMFCToolBar__IEAAXIVCPoint___Z(CMFCToolBar*, unsigned int, CPoint);
extern "C" void MS_ABI impl__OnMouseMove_CMFCToolBar__IEAAXIVCPoint___Z(CMFCToolBar*, unsigned int, CPoint);
extern "C" int MS_ABI impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z(CMFCToolBar*, CPoint);
extern "C" CMFCToolBarButton* MS_ABI impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(CMFCToolBar*, int);
extern "C" void MS_ABI impl__OnChangeHot_CMFCToolBar__UEAAXH_Z(CMFCToolBar*, int);
extern "C" void MS_ABI impl__UpdateTooltips_CMFCToolBar__IEAAXXZ(CMFCToolBar*);
extern "C" void MS_ABI impl__AdjustLayout_CMFCToolBar__UEAAXXZ(CMFCToolBar*);
extern "C" void MS_ABI impl__DrawDragCursor_CMFCToolBar__MEAAXPEAVCDC___Z(CMFCToolBar*, CDC*);
extern "C" void MS_ABI impl__RemoveAllButtons_CMFCToolBar__UEAAXXZ(CMFCToolBar*);
extern "C" int MS_ABI impl__RemoveButton_CMFCToolBar__UEAAHH_Z(CMFCToolBar*, int);
extern "C" int MS_ABI impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z(CMFCToolBar*, CMFCToolBarButton*, int);
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCToolBar__MEAAHPEAUtagMSG___Z(CMFCToolBar*, MSG*);
extern "C" int MS_ABI impl__EnableContextMenuItems_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__PEAVCMenu___Z(
    CMFCToolBar*, CMFCToolBarButton*, CMenu*);
extern "C" CMFCToolBarButton* MS_ABI impl__CreateDroppedButton_CMFCToolBar__MEAAPEAVCMFCToolBarButton__PEAVCOleDataObject___Z(
    CMFCToolBar*, COleDataObject*);
extern "C" unsigned long MS_ABI impl__OnDragOver_CMFCToolBar__MEAAKPEAVCOleDataObject__KVCPoint___Z(
    CMFCToolBar*, COleDataObject*, unsigned long, CPoint);

// Visual manager backgrounds
extern "C" void MS_ABI impl__OnFillBarBackground_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z(
    CMFCVisualManagerOfficeXP*, CDC*, CBasePane*, CRect, CRect, int);
extern "C" void MS_ABI impl__OnFillBarBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z(
    CMFCVisualManagerOffice2003*, CDC*, CBasePane*, CRect, CRect, int);
extern "C" void MS_ABI impl__OnFillBarBackground_CMFCVisualManagerVS2008__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z(
    void*, CDC*, CBasePane*, CRect, CRect, int);
extern "C" void MS_ABI impl__OnFillBarBackground_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z(
    CMFCVisualManagerWindows*, CDC*, CBasePane*, CRect, CRect, int);

// Pane exports used before their definitions.
extern "C" void MS_ABI impl__AdjustLocations_CMFCOutlookBarPane__MEAAXXZ(CMFCOutlookBarPane*);
extern "C" void MS_ABI impl__DoPaint_CMFCOutlookBarPane__MEAAXPEAVCDC___Z(CMFCOutlookBarPane*, CDC*);
extern "C" void MS_ABI impl__OnEraseWorkArea_CMFCOutlookBarPane__MEAAXPEAVCDC__VCRect___Z(CMFCOutlookBarPane*, CDC*, CRect);
extern "C" int MS_ABI impl__OnCreate_CMFCOutlookBarPane__IEAAHPEAUtagCREATESTRUCTW___Z(CMFCOutlookBarPane*, LPCREATESTRUCTW);
extern "C" void MS_ABI impl__OnSize_CMFCOutlookBarPane__IEAAXIHH_Z(CMFCOutlookBarPane*, unsigned int, int, int);
extern "C" void MS_ABI impl__OnSysColorChange_CMFCOutlookBarPane__IEAAXXZ(CMFCOutlookBarPane*);
extern "C" void MS_ABI impl__OnTimer_CMFCOutlookBarPane__IEAAX_K_Z(CMFCOutlookBarPane*, unsigned __int64);
extern "C" void MS_ABI impl__OnLButtonUp_CMFCOutlookBarPane__IEAAXIVCPoint___Z(CMFCOutlookBarPane*, unsigned int, CPoint);
extern "C" void MS_ABI impl__OnNcCalcSize_CMFCOutlookBarPane__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    CMFCOutlookBarPane*, int, NCCALCSIZE_PARAMS*);
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCOutlookBarPane__MEAAHPEAUtagMSG___Z(CMFCOutlookBarPane*, MSG*);
extern "C" int MS_ABI impl__RestoreOriginalState_CMFCOutlookBarPane__UEAAHXZ(CMFCOutlookBarPane*);
extern "C" void MS_ABI impl__ScrollUp_CMFCOutlookBarPane__IEAAXXZ(CMFCOutlookBarPane*);
extern "C" void MS_ABI impl__ScrollDown_CMFCOutlookBarPane__IEAAXXZ(CMFCOutlookBarPane*);
extern "C" void MS_ABI impl__ScrollPageUp_CMFCOutlookBarPane__IEAAXXZ(CMFCOutlookBarPane*);
extern "C" void MS_ABI impl__ScrollPageDown_CMFCOutlookBarPane__IEAAXXZ(CMFCOutlookBarPane*);
extern "C" void MS_ABI impl__SetBackImage_CMFCOutlookBarPane__QEAAXI_Z(CMFCOutlookBarPane*, unsigned int);

extern "C" CObject* MS_ABI impl__CreateObject_CMFCOutlookBarPane__SAPEAVCObject__XZ();

namespace {
CRuntimeClass* SerialClass() {
    auto* type = impl__GetThisClass_CMFCOutlookBarPane__SAPEAUCRuntimeClass__XZ();
    type->m_pfnCreateObject = &impl__CreateObject_CMFCOutlookBarPane__SAPEAVCObject__XZ;
    return type;
}
AFX_CLASSINIT paneClass(SerialClass());

constexpr UINT_PTR kScrollUpTimer = 0xec13;
constexpr UINT_PTR kScrollDownTimer = 0xec14;
constexpr UINT kScrollInterval = 200;
constexpr int kDockByMouse = 1;               // DM_MOUSE
constexpr int kDockImmediately = 1;           // CS_DOCK_IMMEDIATELY
constexpr UINT kStylePressed = UINT(TBSTATE_PRESSED) << 16;
constexpr UINT kStyleDisabled = UINT(TBSTATE_ENABLED) << 16;

CMFCToolBarImages& Images() { return impl__m_Images_CMFCOutlookBarPane__1VCMFCToolBarImages__A; }
CSize& ImageSize() { return impl__m_csImage_CMFCOutlookBarPane__1VCSize__A; }

// Overridable members, at their positions in the SDK CMFCOutlookBarPane table.
void AdjustLocations(CMFCOutlookBarPane* pane) {
    Callback(pane, 0x7d8, &impl__AdjustLocations_CMFCOutlookBarPane__MEAAXXZ)(pane);
}
void AdjustLayout(CMFCOutlookBarPane* pane) {
    Callback<void (MS_ABI*)(CMFCToolBar*)>(pane, 0x428, &impl__AdjustLayout_CMFCToolBar__UEAAXXZ)(pane);
}
int InsertButton(CMFCOutlookBarPane* pane, CMFCToolBarButton* button, int index) {
    return Callback<int (MS_ABI*)(CMFCToolBar*, CMFCToolBarButton*, int)>(
        pane, 0x690, &impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z)(pane, button, index);
}
BOOL RestoreOriginalState(CMFCOutlookBarPane* pane) {
    return Callback(pane, 0x720, &impl__RestoreOriginalState_CMFCOutlookBarPane__UEAAHXZ)(pane);
}
int HitTest(CMFCOutlookBarPane* pane, CPoint point) {
    return Callback<int (MS_ABI*)(CMFCToolBar*, CPoint)>(
        pane, 0x730, &impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z)(pane, point);
}
void ChangeHot(CMFCOutlookBarPane* pane, int index) {
    Callback<void (MS_ABI*)(CMFCToolBar*, int)>(
        pane, 0x770, &impl__OnChangeHot_CMFCToolBar__UEAAXH_Z)(pane, index);
}
BOOL MS_ABI NoSendCommand(CMFCToolBar*, const CMFCToolBarButton*) { return FALSE; }

// CMFCToolBar handlers may call CWnd::Default, which arrives at the pane's
// window procedure with the message still being handled. A scope around the
// base call sends that round trip to DefWindowProc.
class BaseHandlerScope {
public:
    BaseHandlerScope(const CMFCOutlookBarPane* pane, UINT message) : m_pane(pane), m_message(message), m_outer(s_top) {
        s_top = this;
    }
    ~BaseHandlerScope() { s_top = m_outer; }
    BaseHandlerScope(const BaseHandlerScope&) = delete;
    static bool Active(const CMFCOutlookBarPane* pane, UINT message) {
        return s_top && s_top->m_pane == pane && s_top->m_message == message;
    }

private:
    static thread_local const BaseHandlerScope* s_top;
    const CMFCOutlookBarPane* m_pane;
    UINT m_message;
    const BaseHandlerScope* m_outer;
};
thread_local const BaseHandlerScope* BaseHandlerScope::s_top = nullptr;

void Repaint(CMFCOutlookBarPane* pane) {
    if (!pane->m_hWnd) return;
    ::InvalidateRect(pane->m_hWnd, nullptr, TRUE);
    ::UpdateWindow(pane->m_hWnd);
}
void StopTimer(CMFCOutlookBarPane* pane, UINT_PTR id) {
    if (pane->m_hWnd) ::KillTimer(pane->m_hWnd, id);
}

CSize ScrollButtonSize() {
    CSize size(0, 0);
    impl__Size_CMenuImages__SA_AVCSize__XZ(&size);
    return CSize(size.cx + 6, size.cy + 6);
}

// Place or hide a scroll button at the right edge of the pane.
void PlaceScrollButton(CMFCButton& button, const CRect& client, bool show, bool bottom) {
    const CSize size = ScrollButtonSize();
    if (!show || size.cx > client.Width() - 5 || size.cy > client.Height() - 5) {
        impl__ShowWindow_CWnd__QEAAHH_Z(&button, SW_HIDE);
        return;
    }
    impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(
        &button, bottom ? reinterpret_cast<const CWnd*>(impl__wndTop_CWnd__2V1_B) : nullptr,
        client.right - size.cx - 5, bottom ? client.bottom - size.cy - 5 : client.top + 5, -1, -1,
        SWP_NOSIZE | SWP_NOACTIVATE | (bottom ? 0 : SWP_NOZORDER));
    impl__ShowWindow_CWnd__QEAAHH_Z(&button, SW_SHOWNOACTIVATE);
}

CMFCToolBarButton* CloneButton(const CMFCToolBarButton& source) {
    auto* type = source.GetRuntimeClass();
    auto* copy = static_cast<CMFCToolBarButton*>(type->CreateObject());
    if (copy) copy->CopyFrom(source);
    return copy;
}

HBITMAP LoadPaneBitmap(UINT id) {
    const auto* name = MAKEINTRESOURCEW(id);
    return static_cast<HBITMAP>(::LoadImageW(
        impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, MAKEINTRESOURCEW(2) /*RT_BITMAP*/), name,
        IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION | LR_LOADMAP3DCOLORS));
}

// Whether an image list is drawn by its alpha channel or by its transparent
// color depends on its recorded depth, which only alpha images set.
struct ImageListDepth : CMFCToolBarImages {
    using CMFCToolBarImages::m_nBitsPerPixel;
};
bool IsAlphaList(const CMFCToolBarImages& images) {
    return images.GetCount() && static_cast<const ImageListDepth&>(images).m_nBitsPerPixel == 32;
}
void MarkColorKeyed(CMFCToolBarImages& images) { static_cast<ImageListDepth&>(images).m_nBitsPerPixel = 0; }

// A plain bitmap is opaque except for the transparent color, whatever its
// fourth channel holds. Only a list that already stores alpha takes it as is.
int AddOpaqueImage(CMFCToolBarImages& images, HBITMAP bitmap) {
    if (IsAlphaList(images)) return images.AddImage(bitmap, FALSE);
    BITMAP info{};
    ::GetObjectW(bitmap, sizeof(info), &info);
    if (info.bmBitsPixel != 32) {
        const int index = images.AddImage(bitmap, FALSE);
        MarkColorKeyed(images);
        return index;
    }

    BITMAPINFO format{};
    format.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    format.bmiHeader.biWidth = info.bmWidth;
    format.bmiHeader.biHeight = info.bmHeight;
    format.bmiHeader.biPlanes = 1;
    format.bmiHeader.biBitCount = 24;
    void* bits = nullptr;
    const HBITMAP copy = ::CreateDIBSection(nullptr, &format, DIB_RGB_COLORS, &bits, nullptr, 0);
    const HDC source = ::CreateCompatibleDC(nullptr), target = ::CreateCompatibleDC(nullptr);
    int index = -1;
    if (copy && source && target) {
        const auto oldSource = ::SelectObject(source, bitmap);
        const auto oldTarget = ::SelectObject(target, copy);
        const BOOL copied = oldSource && ::BitBlt(target, 0, 0, info.bmWidth, info.bmHeight, source, 0, 0, SRCCOPY);
        if (oldSource) ::SelectObject(source, oldSource);
        ::SelectObject(target, oldTarget);
        if (copied) index = images.AddImage(copy, FALSE);
    }
    if (source) ::DeleteDC(source);
    if (target) ::DeleteDC(target);
    if (copy) ::DeleteObject(copy);
    MarkColorKeyed(images);
    return index;
}

// The first image fixes the size of the shared list.
void PrepareImages(CMFCOutlookBarPane* pane, CSize size) {
    if (Images().GetCount()) return;
    ImageSize() = size;
    Images().SetImageSize(size);
    Images().SetTransparentColor(pane->m_clrTransparentColor);
}

void MS_ABI BuiltInBackground(CMFCVisualManager* manager, CDC* dc, CBasePane* bar, CRect client, CRect clip, BOOL nonClient) {
    if (manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerWindows))) {
        openmfc::detail::Virtual<15>(impl__OnFillBarBackground_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z)(
            static_cast<CMFCVisualManagerWindows*>(manager), dc, bar, client, clip, nonClient);
    } else if (manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerVS2008))) {
        openmfc::detail::Virtual<15>(impl__OnFillBarBackground_CMFCVisualManagerVS2008__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z)(
            manager, dc, bar, client, clip, nonClient);
    } else if (manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerOffice2003))) {
        openmfc::detail::Virtual<15>(impl__OnFillBarBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z)(
            static_cast<CMFCVisualManagerOffice2003*>(manager), dc, bar, client, clip, nonClient);
    } else if (manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerOfficeXP))) {
        openmfc::detail::Virtual<15>(impl__OnFillBarBackground_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z)(
            static_cast<CMFCVisualManagerOfficeXP*>(manager), dc, bar, client, clip, nonClient);
    } else {
        // The default manager lets an Outlook pane paint its own work area.
        auto* pane = static_cast<CMFCOutlookBarPane*>(bar);
        Callback(pane, 0x878, &impl__OnEraseWorkArea_CMFCOutlookBarPane__MEAAXPEAVCDC__VCRect___Z)(pane, dc, client);
    }
}

// Paint into a memory surface the size of the client area.
class PaintBuffer {
public:
    PaintBuffer(HDC target, const CRect& client) : m_target(target), m_client(client) {
        m_dc = ::CreateCompatibleDC(target);
        m_bitmap = m_dc ? ::CreateCompatibleBitmap(target, client.Width(), client.Height()) : nullptr;
        if (m_bitmap) m_old = ::SelectObject(m_dc, m_bitmap);
        else if (m_dc) {
            ::DeleteDC(m_dc);
            m_dc = nullptr;
        }
        m_saved = ::SaveDC(Get());
        m_wrapper.m_hDC = Get();
    }
    ~PaintBuffer() {
        m_wrapper.m_hDC = nullptr;
        if (m_saved) ::RestoreDC(Get(), m_saved);
        if (!m_dc) return;
        ::BitBlt(m_target, m_client.left, m_client.top, m_client.Width(), m_client.Height(), m_dc, 0, 0, SRCCOPY);
        ::SelectObject(m_dc, m_old);
        ::DeleteObject(m_bitmap);
        ::DeleteDC(m_dc);
    }
    HDC Get() const { return m_dc ? m_dc : m_target; }
    CDC* operator&() { return &m_wrapper; }

private:
    HDC m_target, m_dc = nullptr;
    HBITMAP m_bitmap = nullptr;
    HGDIOBJ m_old = nullptr;
    CRect m_client;
    int m_saved = 0;
    CDC m_wrapper;
};

// Buttons are stacked whatever edge the style names. CMFCToolBar reads the
// orientation of its drop marker from the style.
class VerticalScope {
public:
    explicit VerticalScope(CMFCOutlookBarPane* pane) : m_pane(pane), m_style(pane->m_dwStyle) {
        constexpr DWORD alignment = 0xf000, left = 0x1000;
        pane->m_dwStyle = (m_style & ~alignment) | left;
    }
    ~VerticalScope() { m_pane->m_dwStyle = m_style; }
    VerticalScope(const VerticalScope&) = delete;

private:
    CMFCOutlookBarPane* m_pane;
    DWORD m_style;
};

void InvertFrame(HDC dc, const CRect& rect, int width) {
    const RECT edges[] = {
        {rect.left, rect.top, rect.right, rect.top + width},
        {rect.left, rect.bottom - width, rect.right, rect.bottom},
        {rect.left, rect.top + width, rect.left + width, rect.bottom - width},
        {rect.right - width, rect.top + width, rect.right, rect.bottom - width}};
    for (const RECT& edge : edges) ::InvertRect(dc, &edge);
}

void SetHighlight(CMFCOutlookBarPane* pane, int index) {
    const int old = pane->m_iHighlighted;
    if (old == index) return;
    pane->m_iHighlighted = index;
    ChangeHot(pane, index);
    if (old >= 0) impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pane, old);
    if (index >= 0) impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pane, index);
    ::UpdateWindow(pane->m_hWnd);
}

void MouseMove(CMFCOutlookBarPane* pane, UINT flags, CPoint point) {
    if (pane->m_bStretchButton) {
        BaseHandlerScope scope(pane, WM_MOUSEMOVE);
        impl__OnMouseMove_CMFCToolBar__IEAAXIVCPoint___Z(pane, flags, point);
        return;
    }
    int hit = HitTest(pane, point);
    if (const auto* button = pane->GetButton(hit);
        button && (button->m_nStyle & kStyleDisabled) && !impl__m_bCustomizeMode_CMFCToolBar__1HA) hit = -1;
    if (auto* captured = pane->GetButton(pane->m_iButtonCapture)) {
        const UINT style = hit == pane->m_iButtonCapture ? captured->m_nStyle | kStylePressed
                                                         : captured->m_nStyle & ~kStylePressed;
        if (style != captured->m_nStyle) {
            captured->SetStyle(style);
            impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pane, pane->m_iButtonCapture);
        }
    }
    SetHighlight(pane, hit);
    if (!pane->m_bTracked && pane->m_hWnd) {
        TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, pane->m_hWnd, 0};
        pane->m_bTracked = ::TrackMouseEvent(&track);
    }
}

void ButtonDown(CMFCOutlookBarPane* pane, UINT flags, CPoint point) {
    if (impl__m_bCustomizeMode_CMFCToolBar__1HA) {
        BaseHandlerScope scope(pane, WM_LBUTTONDOWN);
        impl__OnLButtonDown_CMFCToolBar__IEAAXIVCPoint___Z(pane, flags, point);
        return;
    }
    const int hit = HitTest(pane, point);
    auto* button = pane->GetButton(hit);
    if (!button || (button->m_nStyle & kStyleDisabled)) return;
    pane->m_iButtonCapture = hit;
    button->SetStyle(button->m_nStyle | kStylePressed);
    pane->m_pWndLastCapture = CWnd::FromHandle(::GetCapture());
    ::SetCapture(pane->m_hWnd);
    impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pane, hit);
    ::UpdateWindow(pane->m_hWnd);
}

// End a click. The button's command is sent when it was released over the button.
void ReleaseButton(CMFCOutlookBarPane* pane, CPoint point) {
    const int index = pane->m_iButtonCapture;
    if (index < 0) return;
    const HWND window = pane->m_hWnd;
    auto* button = pane->GetButton(index);
    pane->m_iButtonCapture = -1;
    if (::GetCapture() == window) ::ReleaseCapture();
    pane->m_pWndLastCapture = nullptr;
    if (!button) return;
    button->SetStyle(button->m_nStyle & ~kStylePressed);
    impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pane, index);
    if (HitTest(pane, point) != index || (button->m_nStyle & kStyleDisabled)) return;

    const UINT command = button->m_nID;
    if (button->OnClickUp()) return;
    const auto send = Callback<BOOL (MS_ABI*)(CMFCToolBar*, const CMFCToolBarButton*)>(pane, 0x7e0, &NoSendCommand);
    if (send(pane, button) || !command || command == UINT(-1)) return;
    const HWND owner = pane->m_hWndOwner ? pane->m_hWndOwner : ::GetParent(window);
    if (owner) ::SendMessageW(owner, WM_COMMAND, command, 0);
}

void Paint(CMFCOutlookBarPane* pane, HDC target) {
    CDC dc;
    dc.m_hDC = target;
    Callback(pane, 0x4d8, &impl__DoPaint_CMFCOutlookBarPane__MEAAXPEAVCDC___Z)(pane, &dc);
    dc.m_hDC = nullptr;
}

// Window procedure of the pane's window class. CWnd reaches it for messages
// that no message map entry took, so a derived class sees every message first.
LRESULT CALLBACK PaneWindowProc(HWND window, UINT message, WPARAM wp, LPARAM lp) {
    auto* object = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
    if (!object || !object->IsKindOf(impl__GetThisClass_CMFCOutlookBarPane__SAPEAUCRuntimeClass__XZ()))
        return ::DefWindowProcW(window, message, wp, lp);
    auto* pane = static_cast<CMFCOutlookBarPane*>(object);
    if (BaseHandlerScope::Active(pane, message)) return ::DefWindowProcW(window, message, wp, lp);
    const CPoint point(static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp)));
    switch (message) {
    case WM_CREATE:
        return impl__OnCreate_CMFCOutlookBarPane__IEAAHPEAUtagCREATESTRUCTW___Z(pane, reinterpret_cast<CREATESTRUCTW*>(lp));
    case WM_DESTROY:
        StopTimer(pane, kScrollUpTimer);
        StopTimer(pane, kScrollDownTimer);
        impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(pane, FALSE);
        if (auto* frame = openmfc::detail::Virtual<140>(impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z)(pane, TRUE))
            openmfc::detail::Virtual<97>(impl__RemovePane_CPaneFrameWnd__UEAAXPEAVCBasePane__HH_Z)(frame, pane, FALSE, FALSE);
        {
            BaseHandlerScope scope(pane, WM_DESTROY);
            impl__OnDestroy_CMFCToolBar__IEAAXXZ(pane);
        }
        break;
    case WM_ERASEBKGND:
        return TRUE;
    case WM_PAINT: {
        PAINTSTRUCT paint{};
        if (HDC dc = ::BeginPaint(window, &paint)) Paint(pane, dc);
        ::EndPaint(window, &paint);
        return 0;
    }
    case WM_PRINTCLIENT:
        Paint(pane, reinterpret_cast<HDC>(wp));
        return 0;
    case WM_SIZE:
        impl__OnSize_CMFCOutlookBarPane__IEAAXIHH_Z(pane, static_cast<UINT>(wp), LOWORD(lp), HIWORD(lp));
        return 0;
    case WM_NCCALCSIZE:
        impl__OnNcCalcSize_CMFCOutlookBarPane__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
            pane, static_cast<BOOL>(wp), reinterpret_cast<NCCALCSIZE_PARAMS*>(lp));
        return 0;
    case WM_SYSCOLORCHANGE:
        impl__OnSysColorChange_CMFCOutlookBarPane__IEAAXXZ(pane);
        return 0;
    case WM_TIMER:
        if (wp != kScrollUpTimer && wp != kScrollDownTimer) break;
        impl__OnTimer_CMFCOutlookBarPane__IEAAX_K_Z(pane, wp);
        return 0;
    case WM_MOUSEMOVE:
        MouseMove(pane, static_cast<UINT>(wp), point);
        return 0;
    case WM_MOUSELEAVE:
        impl__OnMouseLeave_CMFCToolBar__IEAAXXZ(pane);
        return 0;
    case WM_LBUTTONDOWN:
    case WM_LBUTTONDBLCLK:
        ButtonDown(pane, static_cast<UINT>(wp), point);
        return 0;
    case WM_LBUTTONUP:
        impl__OnLButtonUp_CMFCOutlookBarPane__IEAAXIVCPoint___Z(pane, static_cast<UINT>(wp), point);
        return 0;
    case WM_CANCELMODE: {
        BaseHandlerScope scope(pane, message);
        impl__OnCancelMode_CMFCToolBar__IEAAXXZ(pane);
        return 0;
    }
    case TB_AUTOSIZE:
        // CMFCToolBar::AdjustLayout asks the window to arrange its buttons.
        AdjustLocations(pane);
        return 0;
    }
    return ::DefWindowProcW(window, message, wp, lp);
}

const wchar_t* PaneWindowClass() {
    static wchar_t name[64];
    static const ATOM atom = [] {
        std::swprintf(name, 64, L"Afx:ToolBar:OutlookPane:%p", static_cast<void*>(&__ImageBase));
        WNDCLASSW type{};
        type.style = CS_DBLCLKS;
        type.lpfnWndProc = PaneWindowProc;
        type.hInstance = reinterpret_cast<HINSTANCE>(&__ImageBase);
        type.hCursor = ::LoadCursorW(nullptr, IDC_ARROW);
        type.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
        type.lpszClassName = name;
        // A CWnd is created with the application's instance; a global class
        // is visible from there as well.
        type.style |= CS_GLOBALCLASS;
        return ::RegisterClassW(&type);
    }();
    return atom ? name : nullptr;
}
} // namespace

CMFCOutlookBarPane::CMFCOutlookBarPane() {
    m_bLocked = TRUE;
    m_dwEnabledAlignment = 0;
    m_cxLeftBorder = m_cxRightBorder = 6;
    m_cyTopBorder = m_cyBottomBorder = 1;
    m_clrBackColor = GetGlobalColor(GlobalColor::BtnShadow);
}

CMFCOutlookBarPane::~CMFCOutlookBarPane() {
    if (m_hWnd) ::DestroyWindow(m_hWnd);
}

CRuntimeClass* CMFCOutlookBarPane::GetRuntimeClass() const {
    return impl__GetThisClass_CMFCOutlookBarPane__SAPEAUCRuntimeClass__XZ();
}

CSize CMFCOutlookBarPane::CalcFixedLayout(BOOL, BOOL) {
    RECT bounds{};
    if (m_hWnd) ::GetWindowRect(m_hWnd, &bounds);
    return CSize(bounds.right - bounds.left, bounds.bottom - bounds.top);
}

BOOL CMFCOutlookBarPane::PreTranslateMessage(MSG* message) {
    return impl__PreTranslateMessage_CMFCOutlookBarPane__MEAAHPEAUtagMSG___Z(this, message);
}

// Symbol: ?AddBitmapImage@CMFCOutlookBarPane@@IEAAHPEAUHBITMAP__@@@Z
extern "C" int MS_ABI impl__AddBitmapImage_CMFCOutlookBarPane__IEAAHPEAUHBITMAP_____Z(
    CMFCOutlookBarPane* pane, HBITMAP bitmap) {
    BITMAP info{};
    if (!pane || !::GetObjectW(bitmap, sizeof(info), &info)) return -1;
    PrepareImages(pane, CSize(info.bmWidth, info.bmHeight));
    return AddOpaqueImage(Images(), bitmap);
}

// Symbol: ?InternalAddButton@CMFCOutlookBarPane@@IEAAHHPEB_WIH@Z
extern "C" int MS_ABI impl__InternalAddButton_CMFCOutlookBarPane__IEAAHHPEB_WIH_Z(
    CMFCOutlookBarPane* pane, int image, const wchar_t* label, unsigned int id, int index) {
    if (!pane) return FALSE;
    auto button = std::make_unique<CMFCOutlookBarPaneButton>();
    button->m_nID = id;
    button->m_iImage = image;
    button->m_strText = label ? label : L"";
    button->m_bTextBelow = pane->m_bTextLabels;
    // An index past the end adds nothing; the documented result is still TRUE.
    if (InsertButton(pane, button.get(), index) >= 0) button.release()->OnChangeParentWnd(pane);
    AdjustLayout(pane);
    return TRUE;
}

// Symbol: ?AddButton@CMFCOutlookBarPane@@QEAAHPEAUHBITMAP__@@PEB_WIH@Z
extern "C" int MS_ABI impl__AddButton_CMFCOutlookBarPane__QEAAHPEAUHBITMAP____PEB_WIH_Z(
    CMFCOutlookBarPane* pane, HBITMAP bitmap, const wchar_t* label, unsigned int id, int index) {
    const int image = impl__AddBitmapImage_CMFCOutlookBarPane__IEAAHPEAUHBITMAP_____Z(pane, bitmap);
    return impl__InternalAddButton_CMFCOutlookBarPane__IEAAHHPEB_WIH_Z(pane, image, label, id, index);
}

// Symbol: ?AddButton@CMFCOutlookBarPane@@QEAAHPEB_W0IH@Z
extern "C" int MS_ABI impl__AddButton_CMFCOutlookBarPane__QEAAHPEB_W0IH_Z(
    CMFCOutlookBarPane* pane, const wchar_t* fileName, const wchar_t* label, unsigned int id, int index) {
    const auto bitmap = static_cast<HBITMAP>(::LoadImageW(
        nullptr, fileName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE | LR_CREATEDIBSECTION | LR_LOADMAP3DCOLORS));
    if (!pane || !bitmap) return FALSE;
    const int result = impl__AddButton_CMFCOutlookBarPane__QEAAHPEAUHBITMAP____PEB_WIH_Z(pane, bitmap, label, id, index);
    ::DeleteObject(bitmap);
    return result;
}

// Symbol: ?AddButton@CMFCOutlookBarPane@@QEAAHIPEB_WIH@Z
extern "C" int MS_ABI impl__AddButton_CMFCOutlookBarPane__QEAAHIPEB_WIH_Z(
    CMFCOutlookBarPane* pane, unsigned int resource, const wchar_t* label, unsigned int id, int index) {
    const HBITMAP bitmap = pane ? LoadPaneBitmap(resource) : nullptr;
    if (!bitmap) return FALSE;
    const int result = impl__AddButton_CMFCOutlookBarPane__QEAAHPEAUHBITMAP____PEB_WIH_Z(pane, bitmap, label, id, index);
    ::DeleteObject(bitmap);
    return result;
}

// Symbol: ?AddButton@CMFCOutlookBarPane@@QEAAHIIIH@Z
extern "C" int MS_ABI impl__AddButton_CMFCOutlookBarPane__QEAAHIIIH_Z(
    CMFCOutlookBarPane* pane, unsigned int resource, unsigned int labelResource, unsigned int id, int index) {
    CString label;
    const HINSTANCE module = impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(labelResource);
    if (!module || !impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHPEAUHINSTANCE____I_Z(
                       &label, module, labelResource))
        impl__AfxThrowInvalidArgException__YAXXZ();
    return impl__AddButton_CMFCOutlookBarPane__QEAAHIPEB_WIH_Z(pane, resource, label.GetString(), id, index);
}

// Symbol: ?AddButton@CMFCOutlookBarPane@@QEAAHPEAUHICON__@@PEB_WIHH@Z
extern "C" int MS_ABI impl__AddButton_CMFCOutlookBarPane__QEAAHPEAUHICON____PEB_WIHH_Z(
    CMFCOutlookBarPane* pane, HICON icon, const wchar_t* label, unsigned int id, int index, int alphaBlend) {
    ICONINFO info{};
    if (!pane || !::GetIconInfo(icon, &info)) return FALSE;
    BITMAP bitmap{};
    ::GetObjectW(info.hbmColor ? info.hbmColor : info.hbmMask, sizeof(bitmap), &bitmap);
    if (!info.hbmColor) bitmap.bmHeight /= 2;
    if (info.hbmColor) ::DeleteObject(info.hbmColor);
    if (info.hbmMask) ::DeleteObject(info.hbmMask);
    PrepareImages(pane, CSize(bitmap.bmWidth, bitmap.bmHeight));
    const bool keyed = !alphaBlend && !IsAlphaList(Images());
    const int image = Images().AddIcon(icon, alphaBlend);
    if (keyed) MarkColorKeyed(Images());
    return impl__InternalAddButton_CMFCOutlookBarPane__IEAAHHPEB_WIH_Z(pane, image, label, id, index);
}

// Symbol: ?AdjustLocations@CMFCOutlookBarPane@@MEAAXXZ
extern "C" void MS_ABI impl__AdjustLocations_CMFCOutlookBarPane__MEAAXXZ(CMFCOutlookBarPane* pane) {
    if (!pane || !pane->m_hWnd) return;
    RECT bounds{};
    ::GetClientRect(pane->m_hWnd, &bounds);
    const CRect client(bounds);
    const CSize extra = ButtonExtraBorder();
    const CSize defaultSize(client.Width() - 2 + extra.cx, ImageSize().cy + extra.cy);

    PlaceScrollButton(pane->m_btnUp, client, pane->m_iFirstVisibleButton > 0, false);

    const HDC hdc = ::GetDC(pane->m_hWnd);
    CDC dc;
    dc.m_hDC = hdc;
    const auto oldFont = ::SelectObject(hdc, GetRegularFont()->GetSafeHandle());
    int y = client.top + pane->m_nExtraSpace - pane->m_iScrollOffset;
    for (int i = 0; i < pane->GetCount(); ++i) {
        auto* button = pane->GetButton(i);
        if (!button) impl__AfxThrowInvalidArgException__YAXXZ();
        button->m_bTextBelow = pane->m_bTextLabels;
        if (button->IsKindOf(impl__GetThisClass_CMFCOutlookBarPaneButton__SAPEAUCRuntimeClass__XZ()))
            static_cast<CMFCOutlookBarPaneButton*>(button)->m_sizeImage = ImageSize();
        const CSize size(button->OnCalculateSize(&dc, defaultSize, FALSE));
        const int width = client.Width() - 1, cx = (std::min)(width, static_cast<int>(size.cx));
        const int x = client.left + (width - cx) / 2;
        button->m_rect = CRect(x, y, x + cx, y + size.cy);
        y += size.cy + pane->m_nExtraSpace;
        button->OnMove();
    }
    if (oldFont) ::SelectObject(hdc, oldFont);
    dc.m_hDC = nullptr;
    ::ReleaseDC(pane->m_hWnd, hdc);

    pane->m_bScrollDown = y > client.bottom;
    PlaceScrollButton(pane->m_btnDown, client, pane->m_bScrollDown, true);
    for (auto* button : {&pane->m_btnUp, &pane->m_btnDown})
        if (button->m_hWnd) ::RedrawWindow(button->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
    impl__OnMouseLeave_CMFCToolBar__IEAAXXZ(pane);
    impl__UpdateTooltips_CMFCToolBar__IEAAXXZ(pane);
}

// Symbol: ?CalcFixedLayout@CMFCOutlookBarPane@@MEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__CalcFixedLayout_CMFCOutlookBarPane__MEAA_AVCSize__HH_Z(
    CMFCOutlookBarPane* pane, CSize* result, int stretch, int horizontal) {
    if (result) *result = pane ? pane->CMFCOutlookBarPane::CalcFixedLayout(stretch, horizontal) : CSize(0, 0);
    return result;
}

// Symbol: ?ClearAll@CMFCOutlookBarPane@@QEAAXXZ
extern "C" void MS_ABI impl__ClearAll_CMFCOutlookBarPane__QEAAXXZ(CMFCOutlookBarPane*) { Images().Clear(); }

// Symbol: ?CopyButtonsList@CMFCOutlookBarPane@@IEAAXAEBVCObList@@AEAV2@@Z
extern "C" void MS_ABI impl__CopyButtonsList_CMFCOutlookBarPane__IEAAXAEBVCObList__AEAV2__Z(
    CMFCOutlookBarPane* pane, const CObList* source, CObList* target) {
    if (!pane || !source || !target) return;
    std::vector<CMFCToolBarButton*> copies;
    for (auto position = source->GetHeadPosition(); position != nullptr;) {
        const auto* button = static_cast<const CMFCToolBarButton*>(source->GetNext(position));
        if (!button) impl__AfxThrowInvalidArgException__YAXXZ();
        if (auto* copy = CloneButton(*button)) copies.push_back(copy);
    }
    if (target == &pane->m_Buttons) {
        // The live list belongs to the toolbar.
        openmfc::detail::Virtual<214>(impl__RemoveAllButtons_CMFCToolBar__UEAAXXZ)(pane);
        for (auto* copy : copies) {
            openmfc::detail::Virtual<210>(impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z)(pane, copy, -1);
            copy->OnChangeParentWnd(pane);
        }
        return;
    }
    while (target->GetCount()) delete target->RemoveHead();
    for (auto* copy : copies) {
        copy->OnChangeParentWnd(pane);
        target->AddTail(copy);
    }
}

// Symbol: ?Create@CMFCOutlookBarPane@@UEAAHPEAVCWnd@@KIK@Z
extern "C" int MS_ABI impl__Create_CMFCOutlookBarPane__UEAAHPEAVCWnd__KIK_Z(
    CMFCOutlookBarPane* pane, CWnd* parent, unsigned long style, unsigned int id, unsigned long controlBarStyle) {
    if (!pane || !parent || pane->m_hWnd) return FALSE;
    constexpr DWORD common = CCS_NODIVIDER | CCS_NOPARENTALIGN | CCS_NORESIZE;
    // The pane has neither a gripper nor control bar borders.
    constexpr DWORD gripper = 0x00400000, barBorders = 0x0f00;
    style = (style & ~(gripper | barBorders)) | WS_CLIPCHILDREN | WS_CLIPSIBLINGS;
    pane->m_dwStyle = style | common;
    pane->m_cxLeftBorder = pane->m_cxRightBorder = pane->m_cyTopBorder = pane->m_cyBottomBorder = 0;
    const DWORD window = (style & 0xffff0000u) | common | TBSTYLE_FLAT;
    if (!pane->CWnd::Create(PaneWindowClass(), nullptr, window, RECT{}, parent, id)) return FALSE;
    pane->m_dwControlBarStyle = controlBarStyle;
    AdjustLayout(pane);
    return TRUE;
}

// Symbol: ?CreateDroppedButton@CMFCOutlookBarPane@@MEAAPEAVCMFCToolBarButton@@PEAVCOleDataObject@@@Z
extern "C" CMFCToolBarButton* MS_ABI impl__CreateDroppedButton_CMFCOutlookBarPane__MEAAPEAVCMFCToolBarButton__PEAVCOleDataObject___Z(
    CMFCOutlookBarPane* pane, COleDataObject* data) {
    std::unique_ptr<CMFCToolBarButton> button(
        impl__CreateDroppedButton_CMFCToolBar__MEAAPEAVCMFCToolBarButton__PEAVCOleDataObject___Z(pane, data));
    if (button && !button->IsKindOf(impl__GetThisClass_CMFCOutlookBarPaneButton__SAPEAUCRuntimeClass__XZ())) button.reset();
    return button.release();
}

// Symbol: ?CreateObject@CMFCOutlookBarPane@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCOutlookBarPane__SAPEAVCObject__XZ() {
    return new (std::nothrow) CMFCOutlookBarPane;
}

// Symbol: ?DoPaint@CMFCOutlookBarPane@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DoPaint_CMFCOutlookBarPane__MEAAXPEAVCDC___Z(CMFCOutlookBarPane* pane, CDC* dc) {
    if (!pane || !dc || !dc->GetSafeHdc() || !pane->m_hWnd) return;
    RECT bounds{}, clip{};
    ::GetClientRect(pane->m_hWnd, &bounds);
    const CRect client(bounds);
    if (client.IsRectEmpty()) return;
    ::GetClipBox(dc->GetSafeHdc(), &clip);
    ::IntersectRect(&clip, &clip, &bounds);

    PaintBuffer buffer(dc->GetSafeHdc(), client);
    const HDC hdc = buffer.Get();
    auto* manager = CMFCVisualManager::GetInstance();
    Callback(manager, 0x78, &BuiltInBackground)(manager, &buffer, pane, client, CRect(clip), FALSE);

    ::SelectObject(hdc, GetRegularFont()->GetSafeHandle());
    ::SetBkMode(hdc, TRANSPARENT);
    tagAFXDrawState state{};
    auto* images = Images().GetCount() && Images().PrepareDrawImage(state) ? &Images() : nullptr;
    const BOOL customize = impl__m_bCustomizeMode_CMFCToolBar__1HA;
    for (int i = 0; i < pane->GetCount(); ++i) {
        auto* button = pane->GetButton(i);
        if (!button || button->m_rect.bottom < client.top || button->m_rect.top > client.bottom) continue;
        const bool hot = pane->m_iButtonCapture == -1 ? i == pane->m_iHighlighted : i == pane->m_iButtonCapture;
        button->OnDraw(&buffer, button->m_rect, images, FALSE, customize, hot && !customize, TRUE, TRUE);
        if (customize && !pane->m_bLocked && i == pane->m_iSelected) InvertFrame(hdc, button->m_rect, 2);
    }
    if (images) images->EndDrawImage(state);
    if (pane->m_iDragIndex >= 0) {
        VerticalScope vertical(pane);
        Callback<void (MS_ABI*)(CMFCToolBar*, CDC*)>(
            pane, 0x790, &impl__DrawDragCursor_CMFCToolBar__MEAAXPEAVCDC___Z)(pane, &buffer);
    }
}

// Symbol: ?Dock@CMFCOutlookBarPane@@UEAAHPEAVCBasePane@@PEBUtagRECT@@W4AFX_DOCK_METHOD@@@Z
extern "C" int MS_ABI impl__Dock_CMFCOutlookBarPane__UEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
    CMFCOutlookBarPane* pane, CBasePane* target, const RECT*, int method) {
    // A pane lives on the pages of an Outlook bar and has no place of its own.
    if (!pane || !target || method != kDockByMouse ||
        !target->IsKindOf(impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ())) return FALSE;
    if (auto* frame = openmfc::detail::Virtual<140>(impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z)(pane, TRUE))
        openmfc::detail::Virtual<97>(impl__RemovePane_CPaneFrameWnd__UEAAXPEAVCBasePane__HH_Z)(frame, pane, FALSE, FALSE);
    auto* bar = static_cast<CBaseTabbedPane*>(target);
    Callback(bar, 0x778, &impl__AddTab_CBaseTabbedPane__UEAAHPEAVCWnd__HHH_Z)(bar, pane, TRUE, TRUE, TRUE);
    return TRUE;
}

// Symbol: ?EnableContextMenuItems@CMFCOutlookBarPane@@MEAAHPEAVCMFCToolBarButton@@PEAVCMenu@@@Z
extern "C" int MS_ABI impl__EnableContextMenuItems_CMFCOutlookBarPane__MEAAHPEAVCMFCToolBarButton__PEAVCMenu___Z(
    CMFCOutlookBarPane* pane, CMFCToolBarButton* button, CMenu* menu) {
    if (!pane) return FALSE;
    if (impl__m_bCustomizeMode_CMFCToolBar__1HA && menu) {
        for (UINT command : {0x420e, 0x420f, 0x4211, 0x4212, 0x4213, 0x4214, 0x4215})
            ::EnableMenuItem(menu->GetSafeHmenu(), command, MF_GRAYED);
    }
    return impl__EnableContextMenuItems_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__PEAVCMenu___Z(pane, button, menu);
}

// Symbol: ?IsChangeState@CMFCOutlookBarPane@@UEBA?AW4AFX_CS_STATUS@@HPEAPEAVCBasePane@@@Z
extern "C" int MS_ABI impl__IsChangeState_CMFCOutlookBarPane__UEBA_AW4AFX_CS_STATUS__HPEAPEAVCBasePane___Z(
    const CMFCOutlookBarPane* pane, int offset, CBasePane** target) {
    if (!pane || !target) return 0;
    POINT cursor{};
    ::GetCursorPos(&cursor);
    const long long packed = static_cast<std::uint32_t>(cursor.x) |
        (static_cast<unsigned long long>(static_cast<std::uint32_t>(cursor.y)) << 32);
    auto* type = impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ();
    auto* found = impl__PaneFromPoint_CBasePane__QEBAPEAV1_VCPoint__H_NPEAUCRuntimeClass___Z(pane, packed, offset, true, type);
    *target = found && found->IsKindOf(type) ? found : nullptr;
    return *target ? kDockImmediately : 0;
}

// Symbol: ?OnBeforeFloat@CMFCOutlookBarPane@@UEAAHAEAVCRect@@W4AFX_DOCK_METHOD@@@Z
extern "C" int MS_ABI impl__OnBeforeFloat_CMFCOutlookBarPane__UEAAHAEAVCRect__W4AFX_DOCK_METHOD___Z(
    CMFCOutlookBarPane* pane, CRect*, int method) {
    if (!pane || !pane->m_hWnd || method != kDockByMouse) return TRUE;
    // The mouse has to leave the page before the pane is torn off.
    CWnd* parent = CWnd::FromHandle(::GetParent(pane->m_hWnd));
    if (!parent) return TRUE;
    RECT bounds{};
    POINT cursor{};
    ::GetWindowRect(parent->m_hWnd, &bounds);
    ::GetCursorPos(&cursor);
    if (::PtInRect(&bounds, cursor)) return FALSE;
    // The adapter around a page is a child of the tab window to return to.
    pane->m_hRecentOutlookWnd = ::GetParent(parent->m_hWnd);
    return TRUE;
}

// Symbol: ?OnCreate@CMFCOutlookBarPane@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCOutlookBarPane__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMFCOutlookBarPane* pane, LPCREATESTRUCTW create) {
    if (!pane) return -1;
    {
        BaseHandlerScope scope(pane, WM_CREATE);
        if (impl__OnCreate_CMFCToolBar__IEAAHPEAUtagCREATESTRUCTW___Z(pane, create) == -1) return -1;
    }

    const CSize size = ScrollButtonSize();
    const RECT rect{-3, -3, size.cx - 3, size.cy - 3};
    const struct { CMFCButton& button; int image; } buttons[] = {{pane->m_btnUp, 24}, {pane->m_btnDown, 13}};
    for (const auto& item : buttons) {
        if (!item.button.Create(L"", WS_CHILD | BS_PUSHBUTTON, rect, pane, UINT(-1))) return -1;
        impl__SetStdImage_CMFCButton__QEAAXW4IMAGES_IDS_CMenuImages__W4IMAGE_STATE_3_0_Z(&item.button, item.image, 0, 0);
        item.button.m_bDrawFocus = FALSE;
    }
    return 0;
}

// Symbol: ?OnDragOver@CMFCOutlookBarPane@@MEAAKPEAVCOleDataObject@@KVCPoint@@@Z
extern "C" unsigned long MS_ABI impl__OnDragOver_CMFCOutlookBarPane__MEAAKPEAVCOleDataObject__KVCPoint___Z(
    CMFCOutlookBarPane* pane, COleDataObject* data, unsigned long keyState, CPoint point) {
    if (!pane) return DROPEFFECT_NONE;
    std::unique_ptr<CMFCToolBarButton> button(CMFCToolBarButton::CreateFromOleData(data));
    if (!button || !button->IsKindOf(impl__GetThisClass_CMFCOutlookBarPaneButton__SAPEAUCRuntimeClass__XZ()))
        return DROPEFFECT_NONE;

    // Hovering over a scroll button scrolls the pane.
    const auto over = [pane, point](const CMFCButton& scroll) {
        RECT bounds{};
        if (!scroll.m_hWnd || !::IsWindowVisible(scroll.m_hWnd) || !::GetClientRect(scroll.m_hWnd, &bounds)) return false;
        ::MapWindowPoints(scroll.m_hWnd, pane->m_hWnd, reinterpret_cast<POINT*>(&bounds), 2);
        return ::PtInRect(&bounds, point) != FALSE;
    };
    if (over(pane->m_btnUp)) {
        impl__ScrollUp_CMFCOutlookBarPane__IEAAXXZ(pane);
        return DROPEFFECT_NONE;
    }
    if (over(pane->m_btnDown)) {
        impl__ScrollDown_CMFCOutlookBarPane__IEAAXXZ(pane);
        return DROPEFFECT_NONE;
    }
    VerticalScope vertical(pane);
    return impl__OnDragOver_CMFCToolBar__MEAAKPEAVCOleDataObject__KVCPoint___Z(pane, data, keyState, point);
}

// Symbol: ?OnEraseBkgnd@CMFCOutlookBarPane@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCOutlookBarPane__IEAAHPEAVCDC___Z(CMFCOutlookBarPane*, CDC*) { return TRUE; }

// Symbol: ?OnEraseWorkArea@CMFCOutlookBarPane@@MEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnEraseWorkArea_CMFCOutlookBarPane__MEAAXPEAVCDC__VCRect___Z(
    CMFCOutlookBarPane* pane, CDC* dc, CRect rect) {
    if (!pane || !dc || !dc->GetSafeHdc()) return;
    const CSize tile = pane->m_bmpBack.GetImageSize();
    if (pane->m_bmpBack.GetCount() && tile.cx > 0 && tile.cy > 0) {
        tagAFXDrawState state{};
        if (!pane->m_bmpBack.PrepareDrawImage(state)) return;
        for (int y = rect.top; y < rect.bottom; y += tile.cy)
            for (int x = rect.left; x < rect.right; x += tile.cx) pane->m_bmpBack.Draw(dc, x, y, 0);
        pane->m_bmpBack.EndDrawImage(state);
        return;
    }
    const HBRUSH brush = ::CreateSolidBrush(pane->m_clrBackColor);
    ::FillRect(dc->GetSafeHdc(), rect, brush);
    ::DeleteObject(brush);
}

// Symbol: ?OnLButtonUp@CMFCOutlookBarPane@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCOutlookBarPane__IEAAXIVCPoint___Z(
    CMFCOutlookBarPane* pane, unsigned int flags, CPoint point) {
    if (!pane) return;
    const HWND window = pane->m_hWnd;
    ReleaseButton(pane, point);
    // The command may have closed the pane.
    if (CWnd::FromHandlePermanent(window) != pane) return;
    {
        BaseHandlerScope scope(pane, WM_LBUTTONUP);
        impl__OnLButtonUp_CMFCToolBar__IEAAXIVCPoint___Z(pane, flags, point);
    }
    if (CWnd::FromHandlePermanent(window) == pane) impl__OnMouseLeave_CMFCToolBar__IEAAXXZ(pane);
}

// Symbol: ?OnNcCalcSize@CMFCOutlookBarPane@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CMFCOutlookBarPane__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    CMFCOutlookBarPane* pane, int, NCCALCSIZE_PARAMS* params) {
    if (!pane || !params) return;
    // Border widths, as offsets from an empty rectangle.
    RECT border{};
    impl__CalcInsideRect_CPane__QEBAXAEAVCRect__H_Z(pane, &border, FALSE);
    RECT& rect = params->rgrc[0];
    rect.left += border.left;
    rect.top += border.top;
    rect.right += border.right;
    rect.bottom += border.bottom;
}

// Symbol: ?OnNcDestroy@CMFCOutlookBarPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcDestroy_CMFCOutlookBarPane__IEAAXXZ(CMFCOutlookBarPane* pane) {
    if (pane) impl__OnNcDestroy_CPane__IEAAXXZ(pane);
}

// Symbol: ?OnSetFocus@CMFCOutlookBarPane@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CMFCOutlookBarPane__IEAAXPEAVCWnd___Z(CMFCOutlookBarPane* pane, CWnd* old) {
    if (pane) impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(pane, old);
}

// Symbol: ?OnSize@CMFCOutlookBarPane@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCOutlookBarPane__IEAAXIHH_Z(CMFCOutlookBarPane* pane, unsigned int type, int cx, int cy) {
    if (!pane) return;
    {
        BaseHandlerScope scope(pane, WM_SIZE);
        impl__OnSize_CMFCToolBar__IEAAXIHH_Z(pane, type, cx, cy);
    }
    if (pane->m_bDontAdjustLayout) AdjustLocations(pane);
    else AdjustLayout(pane);
    // Pull buttons back in while the last one leaves room at the bottom.
    while (pane->m_iScrollOffset > 0) {
        const auto* last = pane->GetButton(pane->GetCount() - 1);
        if (!last || cy <= last->m_rect.bottom) break;
        impl__ScrollUp_CMFCOutlookBarPane__IEAAXXZ(pane);
    }
}

// Symbol: ?OnSysColorChange@CMFCOutlookBarPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CMFCOutlookBarPane__IEAAXXZ(CMFCOutlookBarPane* pane) {
    if (!pane) return;
    {
        BaseHandlerScope scope(pane, WM_SYSCOLORCHANGE);
        impl__OnSysColorChange_CMFCToolBar__IEAAXXZ(pane);
    }
    impl__UpdateSysColors_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
    pane->m_clrBackColor = GetGlobalColor(GlobalColor::BtnShadow);
    if (const UINT image = pane->m_uiBackImageId) {
        // Reload: the bitmap is mapped to the system colors.
        pane->m_uiBackImageId = UINT(-1);
        impl__SetBackImage_CMFCOutlookBarPane__QEAAXI_Z(pane, image);
    } else if (pane->m_hWnd) {
        ::RedrawWindow(pane->m_hWnd, nullptr, nullptr, RDW_INVALIDATE);
    }
}

// Symbol: ?OnTimer@CMFCOutlookBarPane@@IEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CMFCOutlookBarPane__IEAAX_K_Z(CMFCOutlookBarPane* pane, unsigned __int64 id) {
    if (!pane) return;
    const auto held = [](const CMFCButton& button) { return button.m_bPushed && button.m_bHighlighted; };
    if (id == kScrollUpTimer) {
        if (!held(pane->m_btnUp)) return;
        if (pane->m_bPageScrollMode) impl__ScrollPageUp_CMFCOutlookBarPane__IEAAXXZ(pane);
        else impl__ScrollUp_CMFCOutlookBarPane__IEAAXXZ(pane);
    } else if (id == kScrollDownTimer) {
        if (!held(pane->m_btnDown)) return;
        if (pane->m_bPageScrollMode) impl__ScrollPageDown_CMFCOutlookBarPane__IEAAXXZ(pane);
        else impl__ScrollDown_CMFCOutlookBarPane__IEAAXXZ(pane);
    } else {
        impl__Default_CWnd__IEAA_JXZ(pane);
    }
}

// Symbol: ?PreTranslateMessage@CMFCOutlookBarPane@@MEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCOutlookBarPane__MEAAHPEAUtagMSG___Z(CMFCOutlookBarPane* pane, MSG* message) {
    if (!pane || !message) return FALSE;
    const UINT id = message->message;
    if (pane->m_hWnd && (id == WM_MOUSEMOVE || id == WM_LBUTTONDOWN || id == WM_LBUTTONUP)) {
        if (id == WM_LBUTTONUP) {
            StopTimer(pane, kScrollUpTimer);
            StopTimer(pane, kScrollDownTimer);
        }
        POINT cursor{};
        ::GetCursorPos(&cursor);
        ::ScreenToClient(pane->m_hWnd, &cursor);
        using Scroll = void (MS_ABI*)(CMFCOutlookBarPane*);
        const struct { const CMFCButton& button; UINT_PTR timer; Scroll line, page; } scrolls[] = {
            {pane->m_btnDown, kScrollDownTimer, &impl__ScrollDown_CMFCOutlookBarPane__IEAAXXZ,
             &impl__ScrollPageDown_CMFCOutlookBarPane__IEAAXXZ},
            {pane->m_btnUp, kScrollUpTimer, &impl__ScrollUp_CMFCOutlookBarPane__IEAAXXZ,
             &impl__ScrollPageUp_CMFCOutlookBarPane__IEAAXXZ}};
        for (const auto& scroll : scrolls) {
            RECT bounds{};
            const HWND window = scroll.button.m_hWnd;
            if (!window || !::GetClientRect(window, &bounds)) continue;
            ::MapWindowPoints(window, pane->m_hWnd, reinterpret_cast<POINT*>(&bounds), 2);
            if (!::PtInRect(&bounds, cursor)) continue;
            ::SendMessageW(window, id, message->wParam, message->wParam);
            if (id != WM_LBUTTONDOWN) continue;
            ::SetTimer(pane->m_hWnd, scroll.timer, kScrollInterval, nullptr);
            (pane->m_bPageScrollMode ? scroll.page : scroll.line)(pane);
        }
    }
    return impl__PreTranslateMessage_CMFCToolBar__MEAAHPEAUtagMSG___Z(pane, message);
}

// Symbol: ?RemoveAllButtons@CMFCOutlookBarPane@@UEAAXXZ
extern "C" void MS_ABI impl__RemoveAllButtons_CMFCOutlookBarPane__UEAAXXZ(CMFCOutlookBarPane* pane) {
    if (!pane) return;
    impl__RemoveAllButtons_CMFCToolBar__UEAAXXZ(pane);
    pane->m_iScrollOffset = pane->m_iFirstVisibleButton = 0;
    AdjustLocations(pane);
    Repaint(pane);
}

// Symbol: ?RemoveButtonByIndex@CMFCOutlookBarPane@@QEAAHH@Z
extern "C" int MS_ABI impl__RemoveButtonByIndex_CMFCOutlookBarPane__QEAAHH_Z(CMFCOutlookBarPane* pane, int index) {
    if (!pane || !openmfc::detail::Virtual<213>(impl__RemoveButton_CMFCToolBar__UEAAHH_Z)(pane, index)) return FALSE;
    if (pane->m_hWnd) {
        AdjustLocations(pane);
        Repaint(pane);
    }
    return TRUE;
}

// Symbol: ?RemoveButton@CMFCOutlookBarPane@@QEAAHI@Z
extern "C" int MS_ABI impl__RemoveButton_CMFCOutlookBarPane__QEAAHI_Z(CMFCOutlookBarPane* pane, unsigned int id) {
    for (int i = 0; pane && i < pane->GetCount(); ++i) {
        const auto* button = pane->GetButton(i);
        if (button && button->m_nID == id) return impl__RemoveButtonByIndex_CMFCOutlookBarPane__QEAAHH_Z(pane, i);
    }
    return FALSE;
}

// Symbol: ?RestoreOriginalState@CMFCOutlookBarPane@@UEAAHXZ
extern "C" int MS_ABI impl__RestoreOriginalState_CMFCOutlookBarPane__UEAAHXZ(CMFCOutlookBarPane* pane) {
    if (!pane || !pane->m_OrigButtons.GetCount()) return FALSE;
    impl__CopyButtonsList_CMFCOutlookBarPane__IEAAXAEBVCObList__AEAV2__Z(pane, &pane->m_OrigButtons, &pane->m_Buttons);
    AdjustLayout(pane);
    if (pane->m_hWnd) ::RedrawWindow(pane->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
    return TRUE;
}

// Symbol: ?ScrollDown@CMFCOutlookBarPane@@IEAAXXZ
extern "C" void MS_ABI impl__ScrollDown_CMFCOutlookBarPane__IEAAXXZ(CMFCOutlookBarPane* pane) {
    if (!pane) return;
    const auto* button = pane->m_bScrollDown && pane->m_iFirstVisibleButton + 1 < pane->GetCount()
        ? pane->GetButton(pane->m_iFirstVisibleButton) : nullptr;
    if (!button) {
        StopTimer(pane, kScrollDownTimer);
        return;
    }
    ++pane->m_iFirstVisibleButton;
    pane->m_iScrollOffset += button->m_rect.Height();
    AdjustLocations(pane);
    Repaint(pane);
}

// Symbol: ?ScrollUp@CMFCOutlookBarPane@@IEAAXXZ
extern "C" void MS_ABI impl__ScrollUp_CMFCOutlookBarPane__IEAAXXZ(CMFCOutlookBarPane* pane) {
    if (!pane) return;
    const auto* button = pane->m_iScrollOffset > 0 && pane->m_iFirstVisibleButton > 0
        ? pane->GetButton(pane->m_iFirstVisibleButton) : nullptr;
    if (!button) {
        pane->m_iScrollOffset = pane->m_iFirstVisibleButton = 0;
        StopTimer(pane, kScrollUpTimer);
        return;
    }
    --pane->m_iFirstVisibleButton;
    pane->m_iScrollOffset = pane->m_iFirstVisibleButton ? pane->m_iScrollOffset - button->m_rect.Height() : 0;
    AdjustLocations(pane);
    Repaint(pane);
}

namespace {
// Number of buttons as tall as the first visible one that fill the pane.
int PageLength(const CMFCOutlookBarPane* pane) {
    const auto* button = pane->GetButton(pane->m_iFirstVisibleButton);
    const int height = button ? button->m_rect.Height() + pane->m_nExtraSpace : 0;
    RECT client{};
    if (pane->m_hWnd) ::GetClientRect(pane->m_hWnd, &client);
    return height > 0 ? (client.bottom - client.top) / height : 0;
}
}

// Symbol: ?ScrollPageUp@CMFCOutlookBarPane@@IEAAXXZ
extern "C" void MS_ABI impl__ScrollPageUp_CMFCOutlookBarPane__IEAAXXZ(CMFCOutlookBarPane* pane) {
    if (!pane) return;
    if (pane->m_iScrollOffset <= 0 || pane->m_iFirstVisibleButton <= 0) {
        impl__ScrollUp_CMFCOutlookBarPane__IEAAXXZ(pane);
        return;
    }
    for (int count = PageLength(pane); count > 0; --count) impl__ScrollUp_CMFCOutlookBarPane__IEAAXXZ(pane);
}

// Symbol: ?ScrollPageDown@CMFCOutlookBarPane@@IEAAXXZ
extern "C" void MS_ABI impl__ScrollPageDown_CMFCOutlookBarPane__IEAAXXZ(CMFCOutlookBarPane* pane) {
    if (!pane) return;
    if (!pane->m_bScrollDown) {
        StopTimer(pane, kScrollDownTimer);
        return;
    }
    for (int count = PageLength(pane); count > 0; --count) impl__ScrollDown_CMFCOutlookBarPane__IEAAXXZ(pane);
}

// Symbol: ?SetBackColor@CMFCOutlookBarPane@@QEAAXK@Z
extern "C" void MS_ABI impl__SetBackColor_CMFCOutlookBarPane__QEAAXK_Z(CMFCOutlookBarPane* pane, unsigned long color) {
    if (!pane) return;
    pane->m_clrBackColor = color;
    Repaint(pane);
}

// Symbol: ?SetBackImage@CMFCOutlookBarPane@@QEAAXI@Z
extern "C" void MS_ABI impl__SetBackImage_CMFCOutlookBarPane__QEAAXI_Z(CMFCOutlookBarPane* pane, unsigned int image) {
    if (!pane || pane->m_uiBackImageId == image) return;
    pane->m_bDrawShadedHighlight = FALSE;
    if (pane->m_bmpBack.GetCount()) pane->m_bmpBack.Clear();
    pane->m_uiBackImageId = 0;
    if (image) {
        if (const HBITMAP bitmap = LoadPaneBitmap(image)) {
            BITMAP info{};
            if (::GetObjectW(bitmap, sizeof(info), &info)) {
                pane->m_bmpBack.SetImageSize(CSize(info.bmWidth, info.bmHeight));
                AddOpaqueImage(pane->m_bmpBack, bitmap);
                pane->m_uiBackImageId = image;
            }
            ::DeleteObject(bitmap);
        }
        pane->m_bDrawShadedHighlight = GetScreenColorDepth() > 8;
    }
    Repaint(pane);
}

// Symbol: ?SetDefaultState@CMFCOutlookBarPane@@QEAAXXZ
extern "C" void MS_ABI impl__SetDefaultState_CMFCOutlookBarPane__QEAAXXZ(CMFCOutlookBarPane* pane) {
    if (pane)
        impl__CopyButtonsList_CMFCOutlookBarPane__IEAAXAEBVCObList__AEAV2__Z(pane, &pane->m_Buttons, &pane->m_OrigButtons);
}

// Symbol: ?SetTextColor@CMFCOutlookBarPane@@QEAAXKK@Z
extern "C" void MS_ABI impl__SetTextColor_CMFCOutlookBarPane__QEAAXKK_Z(
    CMFCOutlookBarPane* pane, unsigned long color, unsigned long) {
    if (!pane) return;
    pane->m_clrRegText = color;
    Repaint(pane);
}

// Symbol: ?SetTransparentColor@CMFCOutlookBarPane@@QEAAXK@Z
extern "C" void MS_ABI impl__SetTransparentColor_CMFCOutlookBarPane__QEAAXK_Z(CMFCOutlookBarPane* pane, unsigned long color) {
    if (!pane) return;
    pane->m_clrTransparentColor = color;
    if (!pane->m_hWnd) return;
    Images().SetTransparentColor(color);
    Repaint(pane);
}

// Symbol: ?SmartUpdate@CMFCOutlookBarPane@@UEAAHAEBVCObList@@@Z
extern "C" int MS_ABI impl__SmartUpdate_CMFCOutlookBarPane__UEAAHAEBVCObList___Z(
    CMFCOutlookBarPane* pane, const CObList* previous) {
    if (!pane || !previous || !previous->GetCount()) return FALSE;
    // The saved layout is dropped when the original buttons have changed.
    const auto same = [&] {
        const CObList& current = pane->m_OrigButtons;
        if (current.GetCount() != previous->GetCount()) return false;
        auto now = current.GetHeadPosition(), before = previous->GetHeadPosition();
        while (now != nullptr) {
            const auto* button = static_cast<const CMFCToolBarButton*>(current.GetNext(now));
            const auto* old = static_cast<const CMFCToolBarButton*>(previous->GetNext(before));
            if (!button || !old || !button->CompareWith(*old)) return false;
        }
        return true;
    };
    if (same()) return FALSE;
    RestoreOriginalState(pane);
    return TRUE;
}

// Symbol: ??1CMFCOutlookBarPane@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCOutlookBarPane__UEAA_XZ(CMFCOutlookBarPane* pane) {
    if (pane) pane->CMFCOutlookBarPane::~CMFCOutlookBarPane();
}

// Symbol: ??0CMFCOutlookBarPane@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCOutlookBarPane__QEAA_XZ(void* storage) {
    return storage ? new (storage) CMFCOutlookBarPane : nullptr;
}
