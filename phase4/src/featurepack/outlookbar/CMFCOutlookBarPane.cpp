// CMFCOutlookBarPane — OpenMFC implementation.
// Sources: global_cmfcoutlookbarpane.cpp, manual_small_stub_implementations.cpp

#include "detail/CMFCOutlookBarPaneSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"

// Symbol: ?m_Images@CMFCOutlookBarPane@@1VCMFCToolBarImages@@A
// Static image well shared by all CMFCOutlookBarPane instances (mfc140u VA
// 0x1803c22c0).  Same definition pattern as CMFCToolBar::m_Images.
extern "C" {
CMFCToolBarImages impl__m_Images_CMFCOutlookBarPane__1VCMFCToolBarImages__A =
    CMFCToolBarImages();

// Symbol: ?m_csImage@CMFCOutlookBarPane@@1VCSize@@A
// Static cache of the last loaded image size (mfc140u VA 0x1803c2458).
CSize impl__m_csImage_CMFCOutlookBarPane__1VCSize__A = CSize(0, 0);
} // extern "C"

// Thunks used by AdjustLocations (each checked against its definition).
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize* pRet);                       // featurepack/controls/CMFCReBar.cpp
extern "C" CClientDC* MS_ABI impl___0CClientDC__QEAA_PEAVCWnd___Z(CClientDC* pThis, CWnd* pWnd);     // core/gdi/CClientDC.cpp
extern "C" void MS_ABI impl___1CClientDC__UEAA_XZ(CClientDC* pThis);                                 // core/gdi/CClientDC.cpp
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);                       // core/runtime/AFX_GLOBAL_DATA.cpp
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];                              // featurepack/CMFC_misc_stubs.cpp
extern "C" CFont* MS_ABI impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(CDC* pThis, CFont* pFont);  // core/gdi/CDC.cpp
extern "C" int MS_ABI impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(
    CWnd* pThis, const CWnd* pWndInsertAfter, int x, int y, int cx, int cy, unsigned int nFlags);
extern "C" int MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd* pThis, int nCmdShow);                    // core/window/CWnd.cpp
extern "C" const unsigned char impl__wndTop_CWnd__2V1_B[];                                            // core/window/CWnd.cpp
extern "C" void MS_ABI impl__OnMouseLeave_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis);                  // featurepack/toolbar/CMFCToolBar.cpp
extern "C" void MS_ABI impl__UpdateTooltips_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis);                // featurepack/toolbar/CMFCToolBar.cpp
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void* impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA;                                   // core/runtime/StaticData.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerWindows__SAPEAUCRuntimeClass__XZ();
extern "C" CSize* MS_ABI impl__GetButtonExtraBorder_CMFCVisualManagerWindows__UEBA_AVCSize__XZ(
    const CMFCVisualManagerWindows* pThis, CSize* pRet);                                              // featurepack/visualmanager/CMFCVisualManagerWindows.cpp
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject* pThis, const CRuntimeClass* pClass);
extern "C" void* MS_ABI impl__OnCalculateSize_CMFCOutlookBarPaneButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
    void* pThis, void* pSizeOut, void* pDC, const void* pSizeImage, int bHorz);                       // outlookbar/CMFCOutlookBarPaneButton.cpp
namespace {
constexpr std::size_t kGlobalFontRegular = 0x1a8;   // AFX_GLOBAL_DATA::fontRegular (0x1803c17c8 - 0x1803c1620)
constexpr std::size_t kScrollUpButton    = 0x14f8;  // CMFCOutlookBarScrollButton m_btnUp
constexpr std::size_t kScrollDownButton  = 0x2018;  // CMFCOutlookBarScrollButton m_btnDown
constexpr std::size_t kButtonsHead       = 0x1190;  // m_Buttons.m_pNodeHead (CObList at +0x1188)
static_assert(offsetof(OutlookBarPane, m_hwndScrollUp) == kScrollUpButton + 0x40, "m_btnUp.m_hWnd");
static_assert(offsetof(OutlookBarPane, m_hwndScrollDown) == kScrollDownButton + 0x40, "m_btnDown.m_hWnd");
static_assert(offsetof(OutlookBarPane, m_nScrollOffset) == 0x2b40, "+0x2b40");
static_assert(offsetof(OutlookBarPane, m_nScrollRangeStart) == 0x2b44, "+0x2b44");
static_assert(offsetof(OutlookBarPane, m_nScrollRangeEnd) == 0x2b48, "+0x2b48");
static_assert(offsetof(OutlookBarPane, m_bCanScrollDown) == 0x2b58, "+0x2b58");
}
// Retail (0x1800989f0): ignores `this`; caches the bitmap's size into the
// four global statics at 0x1803c2458/0x1803c2328 (once, guarded by the init
// flag 0x1803c22c8) and tail-calls the static image well at 0x1803c22c0
// (CMFCToolBarImages::AddImage, 0x18016d880).  The global image well is not
// modeled, so nothing is added and 0 is returned.
// Symbol: ?AddBitmapImage@CMFCOutlookBarPane@@IEAAHPEAUHBITMAP__@@@Z
extern "C" int MS_ABI impl__AddBitmapImage_CMFCOutlookBarPane__IEAAHPEAUHBITMAP_____Z(
    void* pThis, HBITMAP hBitmap)
{
    (void)pThis;
    if (hBitmap == nullptr)
        return 0;
    // TODO(clean-room): transcribed partially -- the global static image well
    // (0x1803c22c0) and the image-size cache globals are not modeled.
    return 0;
}
// Retail (0x1800982e0): LoadImageW(icon file) -> AddBitmapImage ->
// DeleteObject -> InternalAddButton.  Not transcribed (see AddBitmapImage /
// InternalAddButton notes).
// Symbol: ?AddButton@CMFCOutlookBarPane@@QEAAHPEB_W0IH@Z
extern "C" int MS_ABI impl__AddButton_CMFCOutlookBarPane__QEAAHPEB_W0IH_Z(
    void* pThis, const wchar_t* lpszIcon, const wchar_t* lpszLabel,
    unsigned int nID, int iInsertIndex)
{
    (void)lpszIcon; (void)lpszLabel; (void)nID; (void)iInsertIndex;
    if (pThis == nullptr)
        return 0;
    // TODO(clean-room): not transcribed -- image loading and the button-list
    // machinery are not modeled.
    return 0;
}
// Retail (0x180098370): AfxFindStringResourceHandle + CStringT::LoadStringW for
// the label, then the (UINT, const wchar_t*) AddButton overload.  Not
// transcribed.
// Symbol: ?AddButton@CMFCOutlookBarPane@@QEAAHIIIH@Z
extern "C" int MS_ABI impl__AddButton_CMFCOutlookBarPane__QEAAHIIIH_Z(
    void* pThis, unsigned int uiImageResId, unsigned int uiLabelResId,
    unsigned int nID, int iInsertIndex)
{
    (void)uiImageResId; (void)uiLabelResId; (void)nID; (void)iInsertIndex;
    if (pThis == nullptr)
        return 0;
    // TODO(clean-room): not transcribed -- string-resource lookup and the
    // button-list machinery are not modeled.
    return 0;
}
// Retail (0x180098420): AfxFindResourceHandle + LoadIconW + Attach + size
// cache + well->AddIcon + InternalAddButton.  Not transcribed (the icon is
// loaded from the app's resource handle which is not modeled here).
// Symbol: ?AddButton@CMFCOutlookBarPane@@QEAAHIPEB_WIH@Z
extern "C" int MS_ABI impl__AddButton_CMFCOutlookBarPane__QEAAHIPEB_WIH_Z(
    void* pThis, unsigned int uiImageResId, const wchar_t* lpszLabel,
    unsigned int nID, int iInsertIndex)
{
    (void)uiImageResId; (void)lpszLabel; (void)nID; (void)iInsertIndex;
    if (pThis == nullptr)
        return 0;
    // TODO(clean-room): not transcribed -- icon loading and the button-list
    // machinery are not modeled.
    return 0;
}
// Retail (0x180098530): AddBitmapImage then tail-call InternalAddButton.
// Symbol: ?AddButton@CMFCOutlookBarPane@@QEAAHPEAUHBITMAP__@@PEB_WIH@Z
extern "C" int MS_ABI impl__AddButton_CMFCOutlookBarPane__QEAAHPEAUHBITMAP____PEB_WIH_Z(
    void* pThis, HBITMAP hBitmap, const wchar_t* lpszLabel,
    unsigned int nID, int iInsertIndex)
{
    (void)hBitmap; (void)lpszLabel; (void)nID; (void)iInsertIndex;
    if (pThis == nullptr)
        return 0;
    // TODO(clean-room): not transcribed -- see AddBitmapImage / InternalAddButton.
    return 0;
}
// Retail (0x180098580): GetIconInfo + well->AddIcon + InternalAddButton.
// Not transcribed.
// Symbol: ?AddButton@CMFCOutlookBarPane@@QEAAHPEAUHICON__@@PEB_WIHH@Z
extern "C" int MS_ABI impl__AddButton_CMFCOutlookBarPane__QEAAHPEAUHICON____PEB_WIHH_Z(
    void* pThis, HICON hIcon, const wchar_t* lpszLabel,
    unsigned int nID, int iInsertIndex, int bAutoDestroy)
{
    (void)hIcon; (void)lpszLabel; (void)nID; (void)iInsertIndex; (void)bAutoDestroy;
    if (pThis == nullptr)
        return 0;
    // TODO(clean-room): not transcribed -- see AddBitmapImage / InternalAddButton.
    return 0;
}
// Retail mfc140u RVA 0x99120, transcribed:
//     if (this == NULL || m_hWnd == NULL) return;
//     CSize sizeScroll = CMenuImages::Size() + CSize(6, 6);         // 0x8f600
//     CClientDC dc(this);                                           // 0x2a3b20
//     CFont* pOldFont = dc.SelectObject(&GetGlobalData()->fontRegular); // afxGlobalData+0x1a8
//     CRect rectClient; ::GetClientRect(m_hWnd, &rectClient);
//     CSize sizeDefault(rectClient.Width() - 2, m_csImage.cy);      // 0x1803c245c
//     if (IsButtonExtraSizeAvailable())                             // vslot 0x6c8 (0x3a60: return 1)
//         sizeDefault += CMFCVisualManager::GetInstance()->GetButtonExtraBorder(); // 0x9774, vslot 0x290
//     int y = rectClient.top - m_nScrollOffset /*+0x2b40*/ + m_nScrollRangeEnd /*+0x2b48*/;
//     if (m_nScrollRangeStart /*+0x2b44*/ > 0 &&
//         sizeScroll.cx <= rectClient.Width() - 5 && sizeScroll.cy <= rectClient.Height() - 5) {
//         m_btnUp /*+0x14f8*/.SetWindowPos(NULL, rectClient.right - sizeScroll.cx - 5,
//                                          rectClient.top + 5, -1, -1, 0x15);
//         m_btnUp.ShowWindow(SW_SHOWNOACTIVATE);
//     } else m_btnUp.ShowWindow(SW_HIDE);
//     for (POSITION pos = m_Buttons.GetHeadPosition() /*+0x1190*/; pos != NULL;) {
//         CMFCToolBarButton* pButton = m_Buttons.GetNext(pos);   // NULL -> AfxThrowInvalidArgException
//         pButton->+0x1c = this->+0x10c8;                          // dword copy
//         pButton->+0x90 = m_csImage;                              // CSize copy
//         CSize sizeButton = pButton->OnCalculateSize(&dc, sizeDefault, FALSE); // vslot 0x48
//         int cxMax = rectClient.Width() - 1;
//         int cx = min(sizeButton.cx, cxMax);
//         int x = rectClient.left + (cxMax - cx) / 2;
//         pButton->m_rect /*+0x68*/ = CRect(x, y, x + cx, y + sizeButton.cy);
//         y += sizeButton.cy + m_nScrollRangeEnd /*+0x2b48*/;
//         pButton->OnMove();                                       // vslot 0x70
//     }
//     m_bCanScrollDown /*+0x2b58*/ = y > rectClient.bottom;
//     if (y > rectClient.bottom &&
//         sizeScroll.cx <= rectClient.Width() - 5 && sizeScroll.cy <= rectClient.Height() - 5) {
//         m_btnDown /*+0x2018*/.SetWindowPos(&CWnd::wndTop, rectClient.right - sizeScroll.cx - 5,
//                                            rectClient.bottom - sizeScroll.cy - 5, -1, -1, 0x11);
//         m_btnDown.ShowWindow(SW_SHOWNOACTIVATE);
//     } else m_btnDown.ShowWindow(SW_HIDE);
//     dc.SelectObject(pOldFont);
//     ::RedrawWindow(m_btnUp.m_hWnd, NULL, NULL, 0x105);
//     ::RedrawWindow(m_btnDown.m_hWnd, NULL, NULL, 0x105);
//     CMFCToolBar::OnMouseLeave();                                 // 0x1567a0
//     CMFCToolBar::UpdateTooltips();                               // 0x159ce0
// Deviations (devirtualised slots, as elsewhere in this file):
//  * vslot 0x6c8 is IsButtonExtraSizeAvailable; this class's vftable holds the
//    folded `return 1` body, so the test is taken unconditionally.
//  * GetInstance (0x9774) lazily creates the default manager; here the exported
//    m_pVisManager pointer is read and, when NULL, the base manager's
//    GetButtonExtraBorder (folded body 0x88e0, CSize(0,0)) is used.  A
//    CMFCVisualManagerWindows instance is dispatched to its thunk; any other
//    derived manager falls back to the base body.
//  * vslot 0x48 is dispatched to CMFCOutlookBarPaneButton::OnCalculateSize
//    (the only button class this pane creates; vftable slot verified at
//    0x9acb0) and vslot 0x70 is OnMove, an empty `ret` (0x27d0) in that
//    class's vftable, so it is omitted.
// Symbol: ?AdjustLocations@CMFCOutlookBarPane@@MEAAXXZ
extern "C" void MS_ABI impl__AdjustLocations_CMFCOutlookBarPane__MEAAXXZ(void* pThis)
{
    if (pThis == nullptr)
        return;
    OutlookBarPane* self = static_cast<OutlookBarPane*>(pThis);
    if (self->m_hWnd == nullptr)
        return;
    unsigned char* const base = static_cast<unsigned char*>(pThis);

    CSize sizeMenu(0, 0);
    impl__Size_CMenuImages__SA_AVCSize__XZ(&sizeMenu);
    const int cyScroll = sizeMenu.cy + 6;
    const int cxScroll = sizeMenu.cx + 6;

    alignas(CClientDC) unsigned char dcStorage[sizeof(CClientDC)];
    CClientDC* pDC = impl___0CClientDC__QEAA_PEAVCWnd___Z(
        reinterpret_cast<CClientDC*>(dcStorage), static_cast<CWnd*>(pThis));

    if (*reinterpret_cast<int*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A) == 0) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
        *reinterpret_cast<int*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A) = 1;
    }
    CFont* pOldFont = impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(
        pDC, reinterpret_cast<CFont*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + kGlobalFontRegular));

    RECT rectClient = { 0, 0, 0, 0 };
    ::GetClientRect(self->m_hWnd, &rectClient);
    CSize sizeDefault(rectClient.right - rectClient.left - 2,
                      impl__m_csImage_CMFCOutlookBarPane__1VCSize__A.cy);
    {
        CSize sizeExtra(0, 0);
        CMFCVisualManager* pVM = static_cast<CMFCVisualManager*>(impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA);
        if (pVM != nullptr &&
            impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                reinterpret_cast<const CObject*>(pVM),
                impl__GetThisClass_CMFCVisualManagerWindows__SAPEAUCRuntimeClass__XZ())) {
            impl__GetButtonExtraBorder_CMFCVisualManagerWindows__UEBA_AVCSize__XZ(
                reinterpret_cast<const CMFCVisualManagerWindows*>(pVM), &sizeExtra);
        }
        sizeDefault.cx += sizeExtra.cx;
        sizeDefault.cy += sizeExtra.cy;
    }

    int y = self->m_nScrollRangeEnd - self->m_nScrollOffset + rectClient.top;
    CWnd* pBtnUp = reinterpret_cast<CWnd*>(base + kScrollUpButton);
    CWnd* pBtnDown = reinterpret_cast<CWnd*>(base + kScrollDownButton);
    if (self->m_nScrollRangeStart > 0 &&
        cxScroll <= rectClient.right - rectClient.left - 5 &&
        cyScroll <= rectClient.bottom - rectClient.top - 5) {
        impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(pBtnUp, nullptr,
            rectClient.right - cxScroll - 5, rectClient.top + 5, -1, -1, 0x15);
        impl__ShowWindow_CWnd__QEAAHH_Z(pBtnUp, SW_SHOWNOACTIVATE);
    } else {
        impl__ShowWindow_CWnd__QEAAHH_Z(pBtnUp, SW_HIDE);
    }

    struct Node { Node* pNext; Node* pPrev; unsigned char* data; };
    for (Node* pNode = *reinterpret_cast<Node**>(base + kButtonsHead); pNode != nullptr;) {
        unsigned char* pButton = pNode->data;
        if (pButton == nullptr)
            impl__AfxThrowInvalidArgException__YAXXZ();
        pNode = pNode->pNext;
        *reinterpret_cast<int*>(pButton + 0x1c) = *reinterpret_cast<const int*>(base + 0x10c8);
        *reinterpret_cast<CSize*>(pButton + 0x90) = impl__m_csImage_CMFCOutlookBarPane__1VCSize__A;
        SIZE sizeButton = { 0, 0 };
        impl__OnCalculateSize_CMFCOutlookBarPaneButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
            pButton, &sizeButton, pDC, &sizeDefault, FALSE);
        const int cxMax = rectClient.right - rectClient.left - 1;
        const int cx = (cxMax < sizeButton.cx) ? cxMax : static_cast<int>(sizeButton.cx);
        const int x = (cxMax - cx) / 2 + rectClient.left;
        const int bottom = static_cast<int>(sizeButton.cy) + y;
        RECT* pRect = reinterpret_cast<RECT*>(pButton + 0x68);
        pRect->left = x;
        pRect->top = y;
        pRect->right = x + cx;
        pRect->bottom = bottom;
        y = self->m_nScrollRangeEnd + bottom;
    }

    self->m_bCanScrollDown = (y > rectClient.bottom) ? TRUE : FALSE;
    if (y > rectClient.bottom &&
        cxScroll <= rectClient.right - rectClient.left - 5 &&
        cyScroll <= rectClient.bottom - rectClient.top - 5) {
        impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(pBtnDown,
            reinterpret_cast<const CWnd*>(impl__wndTop_CWnd__2V1_B),
            rectClient.right - cxScroll - 5, rectClient.bottom - cyScroll - 5, -1, -1, 0x11);
        impl__ShowWindow_CWnd__QEAAHH_Z(pBtnDown, SW_SHOWNOACTIVATE);
    } else {
        impl__ShowWindow_CWnd__QEAAHH_Z(pBtnDown, SW_HIDE);
    }

    impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(pDC, pOldFont);
    ::RedrawWindow(self->m_hwndScrollUp, nullptr, nullptr, 0x105);
    ::RedrawWindow(self->m_hwndScrollDown, nullptr, nullptr, 0x105);
    impl__OnMouseLeave_CMFCToolBar__IEAAXXZ(static_cast<CMFCToolBar*>(pThis));
    impl__UpdateTooltips_CMFCToolBar__IEAAXXZ(static_cast<CMFCToolBar*>(pThis));
    impl___1CClientDC__UEAA_XZ(pDC);
}
// Retail (0x180098e20):
//     CSize size;
//     ::GetWindowRect(m_hWnd, &rect);
//     size = { rect.Width(), rect.Height() };
//     return size;
// The CSize is returned through the hidden pointer (rdx), so the impl exposes
// it as an explicit out parameter.
// Symbol: ?CalcFixedLayout@CMFCOutlookBarPane@@MEAA?AVCSize@@HH@Z
extern "C" void* MS_ABI impl__CalcFixedLayout_CMFCOutlookBarPane__MEAA_AVCSize__HH_Z(
    void* pThis, void* pSizeOut, int bStretch, int bHorz)
{
    (void)bStretch; (void)bHorz;
    if (pThis == nullptr || pSizeOut == nullptr)
        return pSizeOut;

    RECT rc = {};
    HWND hWnd = static_cast<OutlookBarPane*>(pThis)->m_hWnd;
    if (hWnd != nullptr) {
        ::GetWindowRect(hWnd, &rc);
    }

    long* pOut = static_cast<long*>(pSizeOut);
    pOut[0] = rc.right - rc.left;   // cx
    pOut[1] = rc.bottom - rc.top;   // cy
    return pSizeOut;
}
// Retail mfc140u RVA 0x99d40 tail-jumps to CMFCToolBarImages::Clear at
// mfc140u RVA 0x16f690 on the class-wide m_Images object.
// Symbol: ?ClearAll@CMFCOutlookBarPane@@QEAAXXZ
extern "C" void MS_ABI impl__ClearAll_CMFCOutlookBarPane__QEAAXXZ(void* pThis)
{
    (void)pThis;
    impl__Clear_CMFCToolBarImages__QEAAXXZ(
        &impl__m_Images_CMFCOutlookBarPane__1VCMFCToolBarImages__A);
}
// Retail (0x18009a320): RemoveHead-all from dst, then for each src button
// clone via CRuntimeClass::CreateObject + virtual slot 0x38 (CopyFrom) + slot
// 0x60 (SetOwner) and AddTail.  Not transcribed.
// Symbol: ?CopyButtonsList@CMFCOutlookBarPane@@IEAAXAEBVCObList@@AEAV2@@Z
extern "C" void MS_ABI impl__CopyButtonsList_CMFCOutlookBarPane__IEAAXAEBVCObList__AEAV2__Z(
    void* pThis, const void* pSrcList, void* pDstList)
{
    (void)pSrcList; (void)pDstList;
    if (pThis == nullptr)
        return;
    // TODO(clean-room): not transcribed -- button cloning via virtual slots
    // (0x38 CopyFrom, 0x60 SetOwner) and the CPtrList helpers are unmodeled.
}
// Retail (0x1800982b0): calls CMFCToolBar::Create (0x18014d850); on success
// stores the 5th stack argument into m_dwControlBarStyle (+0x108) and returns
// 1.  The base Create is not modeled, so nothing is created and 0 is returned.
// Symbol: ?Create@CMFCOutlookBarPane@@UEAAHPEAVCWnd@@KIK@Z
extern "C" int MS_ABI impl__Create_CMFCOutlookBarPane__UEAAHPEAVCWnd__KIK_Z(
    void* pThis, CWnd* pParentWnd, unsigned long dwStyle, unsigned int nID,
    unsigned long dwControlBarStyle)
{
    (void)pParentWnd; (void)dwStyle; (void)nID; (void)dwControlBarStyle;
    if (pThis == nullptr)
        return 0;
    // TODO(clean-room): not transcribed -- base CMFCToolBar::Create
    // (0x18014d850) is not modeled, so the window is not created.
    return 0;
}
// Retail (0x180099940): CMFCToolBar::CreateDroppedButton (0x1801561f0); if the
// result is not a CMFCOutlookBarPaneButton (IsKindOf against 0x1803b13b8) it
// is deleted via vtable slot 1 and nullptr returned.  The base helper is not
// modeled.
// Symbol: ?CreateDroppedButton@CMFCOutlookBarPane@@MEAAPEAVCMFCToolBarButton@@PEAVCOleDataObject@@@Z
extern "C" void* MS_ABI impl__CreateDroppedButton_CMFCOutlookBarPane__MEAAPEAVCMFCToolBarButton__PEAVCOleDataObject___Z(
    void* pThis, void* pDataObject)
{
    (void)pDataObject;
    if (pThis == nullptr)
        return nullptr;
    // TODO(clean-room): not transcribed -- base CMFCToolBar::CreateDroppedButton
    // (0x1801561f0) is not modeled.
    return nullptr;
}
// Retail (0x180098070):
//     void* p = operator new(0x2b68);
//     if (p) CMFCOutlookBarPane::CMFCOutlookBarPane(p);
//     return p;
// Symbol: ?CreateObject@CMFCOutlookBarPane@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCOutlookBarPane__SAPEAVCObject__XZ(void)
{
    void* pObj = ::operator new(0x2b68, std::nothrow);
    if (pObj != nullptr) {
        impl___0CMFCOutlookBarPane__QEAA_XZ(pObj);
    }
    return pObj;
}
// Retail (0x180099460, ~0x340 bytes): paints the bar background, the work
// area, the button wells and the scroll buttons using AFX_GLOBAL_DATA, the
// static image well and CMFCToolBarImages::PrepareDrawImage.  Not transcribed.
// Symbol: ?DoPaint@CMFCOutlookBarPane@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DoPaint_CMFCOutlookBarPane__MEAAXPEAVCDC___Z(
    void* pThis, void* pDC)
{
    (void)pDC;
    if (pThis == nullptr)
        return;
    // TODO(clean-room): not transcribed -- painting relies on unmodeled
    // globals and image machinery.
}
// Retail (0x180099f00): resolves the docking target through the parent window
// chain (vslot 0x460, GetWindowTextW, IsKindOf against 0x1803b1328), then
// docks via the target's vslot 0x308 / 0x778.  The docking host is not
// modeled; 0 is returned (nothing docked).
// Symbol: ?Dock@CMFCOutlookBarPane@@UEAAHPEAVCBasePane@@PEBUtagRECT@@W4AFX_DOCK_METHOD@@@Z
extern "C" int MS_ABI impl__Dock_CMFCOutlookBarPane__UEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
    void* pThis, CBasePane* pTargetBar, const RECT* lpRect, int dockMethod)
{
    (void)pTargetBar; (void)lpRect; (void)dockMethod;
    if (pThis == nullptr)
        return 0;
    // TODO(clean-room): not transcribed -- docking requires the parent-window
    // chain and the host's virtual dock slots.
    return 0;
}
// Retail (0x180099990):
//     if (customize-mode static at 0x1803be35c != 0) {
//         EnableMenuItem(pMenu->m_hMenu, 0x4212, MF_GRAYED);
//         EnableMenuItem(pMenu->m_hMenu, 0x4213, MF_GRAYED);
//         EnableMenuItem(pMenu->m_hMenu, 0x4214, MF_GRAYED);
//         EnableMenuItem(pMenu->m_hMenu, 0x4211, MF_GRAYED);
//         EnableMenuItem(pMenu->m_hMenu, 0x4215, MF_GRAYED);
//         EnableMenuItem(pMenu->m_hMenu, 0x420e, MF_GRAYED);
//         EnableMenuItem(pMenu->m_hMenu, 0x420f, MF_GRAYED);
//     }
//     CMFCToolBar::EnableContextMenuItems(pButton, pMenu);   // 0x180157550
//     return TRUE;
// The base call is not modeled.
// Symbol: ?EnableContextMenuItems@CMFCOutlookBarPane@@MEAAHPEAVCMFCToolBarButton@@PEAVCMenu@@@Z
extern "C" int MS_ABI impl__EnableContextMenuItems_CMFCOutlookBarPane__MEAAHPEAVCMFCToolBarButton__PEAVCMenu___Z(
    void* pThis, CMFCToolBarButton* pButton, CMenu* pMenu)
{
    if (pThis == nullptr)
        return FALSE;
    (void)pButton;

    if (impl__m_bCustomizeMode_CMFCToolBar__1HA != 0 && pMenu != nullptr) {
        static const UINT s_nContextMenuCmds[] = {
            0x4212, 0x4213, 0x4214, 0x4211, 0x4215, 0x420e, 0x420f,
        };
        for (UINT nCmd : s_nContextMenuCmds) {
            ::EnableMenuItem(pMenu->m_hMenu, nCmd, MF_GRAYED);
        }
    }

    // TODO(clean-room): transcribed partially -- the tail call to
    // CMFCToolBar::EnableContextMenuItems (0x180157550) is not modeled.
    return TRUE;
}
// Retail (0x180098910): allocates a CMFCOutlookBarPaneButton (0xa0 bytes),
// constructs it, stores nID at +0x24 and m_bTextLabels at +0x1c, sets the
// CString label at +0x38, then inserts it through the pane's vslot 0x690 and
// re-lays out via vslot 0x428.  The vtable indirections and the CString
// machinery are not modeled, so nothing is inserted and 0 is returned.
// Symbol: ?InternalAddButton@CMFCOutlookBarPane@@IEAAHHPEB_WIH@Z
extern "C" int MS_ABI impl__InternalAddButton_CMFCOutlookBarPane__IEAAHHPEB_WIH_Z(
    void* pThis, int iImage, const wchar_t* lpszLabel,
    unsigned int nID, int iInsertIndex)
{
    (void)iImage; (void)lpszLabel; (void)nID; (void)iInsertIndex;
    if (pThis == nullptr)
        return 0;
    // TODO(clean-room): not transcribed -- button creation plus the insert /
    // layout virtual calls (vslots 0x690 / 0x428) are not modeled.
    return 0;
}
// Retail (0x180099e70): finds the tabbed pane via an internal helper
// (0x18000ba50, passing the CMFCOutlookBarTabCtrl RTTI at 0x1803b1328 as the
// search class), IsKindOf-checks it and, on success, stores it into
// *ppTargetBar and returns AFX_CS_DOCK_IMMEDIATELY (1).  The search helper is
// not modeled, so *ppTargetBar is left null and AFX_CS_NOTHING (0) returned.
// Symbol: ?IsChangeState@CMFCOutlookBarPane@@UEBA?AW4AFX_CS_STATUS@@HPEAPEAVCBasePane@@@Z
extern "C" int MS_ABI impl__IsChangeState_CMFCOutlookBarPane__UEBA_AW4AFX_CS_STATUS__HPEAPEAVCBasePane___Z(
    void* pThis, int nSrollOffset, CBasePane** ppTargetBar)
{
    (void)nSrollOffset;
    if (pThis == nullptr || ppTargetBar == nullptr)
        return 0;

    *ppTargetBar = nullptr;
    // TODO(clean-room): transcribed partially -- the pane-search helper
    // (0x18000ba50) and the IsKindOf check against the CMFCOutlookBarTabCtrl
    // runtime class (0x1803b1328) are not modeled.
    return 0;   // AFX_CS_NOTHING
}
// Retail (0x18009a090): only works when dockMethod == AFX_DOCK_METHOD(1);
// then it resolves the pane under the float rect (GetWindowRect /
// CWnd::FromHandle / PtInRect / IsKindOf) and caches it into +0x2b50.  The
// default return value is 1 (TRUE) and that is what is returned here; the
// dockMethod == 1 branch is not transcribed.
// Symbol: ?OnBeforeFloat@CMFCOutlookBarPane@@UEAAHAEAVCRect@@W4AFX_DOCK_METHOD@@@Z
extern "C" int MS_ABI impl__OnBeforeFloat_CMFCOutlookBarPane__UEAAHAEAVCRect__W4AFX_DOCK_METHOD___Z(
    void* pThis, void* pRectFloat, int dockMethod)
{
    (void)pRectFloat; (void)dockMethod;
    if (pThis == nullptr)
        return 0;
    // TODO(clean-room): transcribed partially -- the dockMethod == 1 branch
    // (FromHandle/PtInRect/IsKindOf and the +0x2b50 cache) is not modeled.
    return TRUE;
}
// Retail (0x180098b50): CMFCToolBar::OnCreate (0x180151ff0); if that fails
// (-1) the failure propagates, otherwise the two CMFCOutlookBarScrollButton
// children (+0x14f8/+0x2018) are created via vslot 0x2d8, the loaded image
// size is cached into +0x13c8/+0x13cc, and 0 is returned.  The scroll-button
// creation is not modeled.
// Symbol: ?OnCreate@CMFCOutlookBarPane@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCOutlookBarPane__IEAAHPEAUtagCREATESTRUCTW___Z(
    void* pThis, LPCREATESTRUCTW lpCreateStruct)
{
    if (pThis == nullptr || lpCreateStruct == nullptr)
        return -1;

    int nRet = impl__OnCreate_CMFCToolBar__IEAAHPEAUtagCREATESTRUCTW___Z(
        reinterpret_cast<CMFCToolBar*>(pThis), lpCreateStruct);
    if (nRet == -1)
        return -1;

    // TODO(clean-room): transcribed partially -- retail then creates the two
    // CMFCOutlookBarScrollButton children (+0x14f8 / +0x2018) through vslot
    // 0x2d8 and caches the loaded bitmap size into +0x13c8 / +0x13cc.
    return 0;
}
// Retail (0x180099820): IsKindOf check, ScreenToClient, PtInRect against the
// scroll-button rectangles (GetWindowRect on +0x1538/+0x2058), ScrollUp /
// ScrollDown, else the base CMFCToolBar::OnDragOver (0x180152340).  Not
// transcribed; returns DROPEFFECT_NONE.
// Symbol: ?OnDragOver@CMFCOutlookBarPane@@MEAAKPEAVCOleDataObject@@KVCPoint@@@Z
extern "C" unsigned long MS_ABI impl__OnDragOver_CMFCOutlookBarPane__MEAAKPEAVCOleDataObject__KVCPoint___Z(
    void* pThis, void* pDataObject, unsigned long dwEffect, void* point)
{
    (void)pDataObject; (void)dwEffect; (void)point;
    if (pThis == nullptr)
        return 0;
    // TODO(clean-room): not transcribed -- base CMFCToolBar::OnDragOver
    // (0x180152340) and the internal ScrollUp/ScrollDown helpers are not
    // modeled.
    return 0;   // DROPEFFECT_NONE
}
// Retail (0x180003a60): `mov eax, 1; ret` -- the pane is fully drawn in
// DoPaint, so nothing is erased here.
// Symbol: ?OnEraseBkgnd@CMFCOutlookBarPane@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCOutlookBarPane__IEAAHPEAVCDC___Z(
    void* pThis, void* pDC)
{
    (void)pThis; (void)pDC;
    return TRUE;
}
// Retail (0x180099d50): draws the scroll work area (CMFCToolBarImages at
// +0x1360, PrepareDrawImage/Draw).  Not transcribed.
// Symbol: ?OnEraseWorkArea@CMFCOutlookBarPane@@MEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnEraseWorkArea_CMFCOutlookBarPane__MEAAXPEAVCDC__VCRect___Z(
    void* pThis, void* pDC, const RECT* pRectWorkArea)
{
    (void)pDC; (void)pRectWorkArea;
    if (pThis == nullptr)
        return;
    // TODO(clean-room): not transcribed -- scroll-work-area painting uses the
    // per-instance CMFCToolBarImages at +0x1360 and image drawing helpers.
}
// Retail (0x180099ca0): CMFCToolBar::OnLButtonUp (0x180151260) and, if
// ::GetCapture() is non-null, CMFCToolBar::OnMouseLeave (0x1801567a0).
// Neither base handler is modeled.
// Symbol: ?OnLButtonUp@CMFCOutlookBarPane@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCOutlookBarPane__IEAAXIVCPoint___Z(
    void* pThis, unsigned int nFlags, void* point)
{
    (void)nFlags; (void)point;
    if (pThis == nullptr)
        return;
    // TODO(clean-room): transcribed partially -- base CMFCToolBar::OnLButtonUp
    // (0x180151260) and OnMouseLeave (0x1801567a0) are not modeled.
}
// Retail (0x180098e80):
//     CRect rectClient;
//     ::GetClientRect(m_hWnd, &rectClient);
//     CPane::CalcInsideRect(rectClient);            // 0x1800a1950, not modeled
//     for (i = 0; i < 4; ++i)
//         lpncsp->rgrc[0].*(left/top/right/bottom) += rectClient[i];
// Only the CalcInsideRect adjustment is skipped (client rect is used as-is).
// Symbol: ?OnNcCalcSize@CMFCOutlookBarPane@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CMFCOutlookBarPane__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    void* pThis, int bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
    (void)bCalcValidRects;
    if (pThis == nullptr || lpncsp == nullptr)
        return;

    RECT rcClient = {};
    HWND hWnd = static_cast<OutlookBarPane*>(pThis)->m_hWnd;
    if (hWnd != nullptr) {
        ::GetClientRect(hWnd, &rcClient);
    }

    // TODO(clean-room): transcribed partially -- retail first runs
    // CPane::CalcInsideRect (0x1800a1950, not modeled) on rcClient.
    long* pDst = &lpncsp->rgrc[0].left;
    const long* pSrc = &rcClient.left;
    for (int i = 0; i < 4; ++i) {
        pDst[i] += pSrc[i];
    }
}
// Retail (0x18009a190): tail jump to CPane::OnNcDestroy (0x1800a1860), whose
// own tail is CWnd::OnNcDestroy (0x18028b900).  The CPane-level docking-host
// detach (vslots 0x460/0x308) is not modeled, so the CWnd tail is called
// directly.
// Symbol: ?OnNcDestroy@CMFCOutlookBarPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcDestroy_CMFCOutlookBarPane__IEAAXXZ(void* pThis)
{
    if (pThis == nullptr)
        return;
    // TODO(clean-room): transcribed partially -- CPane::OnNcDestroy's
    // docking-host detach is not modeled.
    impl__OnNcDestroy_CWnd__IEAAXXZ(reinterpret_cast<CWnd*>(pThis));
}
// Retail (0x18009a180): tail jump to CWnd::OnSetFocus (0x18028f2a0).
// Symbol: ?OnSetFocus@CMFCOutlookBarPane@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CMFCOutlookBarPane__IEAAXPEAVCWnd___Z(
    void* pThis, void* pOldWnd)
{
    if (pThis == nullptr)
        return;
    impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(reinterpret_cast<CWnd*>(pThis), pOldWnd);
}
// Retail (0x180098a60):
//     CMFCToolBar::OnSize(nType, cx, cy);          // 0x180155860, modeled
//     layout virtual (vslot 0x428 or 0x7d8, picked by +0x2b60);
//     while (m_nScrollOffset(+0x2b40) > 0) {
//         if (cy >= lastButton->rect.bottom) break;
//         ScrollUp();                               // 0x180098cd0, not exported
//     }
// The base OnSize is forwarded; the layout virtual and the ScrollUp loop are
// not modeled.
// Symbol: ?OnSize@CMFCOutlookBarPane@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCOutlookBarPane__IEAAXIHH_Z(
    void* pThis, unsigned int nType, int cx, int cy)
{
    (void)cx; (void)cy;
    if (pThis == nullptr)
        return;

    impl__OnSize_CMFCToolBar__IEAAXIHH_Z(
        reinterpret_cast<CMFCToolBar*>(pThis), nType, cx, cy);

    // TODO(clean-room): transcribed partially -- retail then invokes the
    // layout virtual (vslot 0x428/0x7d8, picked by +0x2b60) and, while the
    // scroll offset (+0x2b40) is positive, scrolls the button list up until
    // the last button's bottom (+0x74) fits within cy (internal ScrollUp at
    // 0x180098cd0).  The layout virtual and ScrollUp are not modeled.
}
// Retail (0x1800990b0):
//     CMFCToolBar::OnSysColorChange();              // 0x180151820, modeled
//     one-time AFX_GLOBAL_DATA::Initialize();       // 0x18006a790
//     m_color(+0x1358) = AFX_GLOBAL_DATA color (0x1803c164c);
//     if (m_iSel(+0x2b38) != 0) { m_iSel = -1; internal-mode-setter(0x180098f00); }
//     else ::RedrawWindow(m_hWnd, NULL, NULL, RDW_INVALIDATE);
// The AFX_GLOBAL_DATA object is not modeled; the base call and the redraw
// (the common no-selection path) survive.
// Symbol: ?OnSysColorChange@CMFCOutlookBarPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CMFCOutlookBarPane__IEAAXXZ(void* pThis)
{
    if (pThis == nullptr)
        return;

    impl__OnSysColorChange_CMFCToolBar__IEAAXXZ(reinterpret_cast<CMFCToolBar*>(pThis));

    OutlookBarPane* pPane = static_cast<OutlookBarPane*>(pThis);
    // TODO(clean-room): transcribed partially -- the AFX_GLOBAL_DATA object
    // (0x1803c1620), its colour member (0x1803c164c -> +0x1358) and the
    // internal mode-setter (0x180098f00) are not modeled; the redraw below is
    // the retail no-selection path.
    if (pPane->m_hWnd != nullptr) {
        ::RedrawWindow(pPane->m_hWnd, nullptr, nullptr, RDW_INVALIDATE);
    }
}
// Retail (0x180099c20):
//     switch (nIDEvent - 0xec13) {
//       case 0:  // up timer
//         if (gate@0x160c && gate@0x1614)
//             if (pageMode@0x2b64) ScrollPageUp(); else ScrollUp();
//         break;
//       case 1:  // down timer
//         if (gate@0x212c && gate@0x2134)
//             if (pageMode@0x2b64) ScrollPageDown(); else ScrollDown();
//         break;
//       default:
//         CWnd::Default();       // tail call
//     }
// The 0xec13/0xec14 ids are armed in PreTranslateMessage.
// Symbol: ?OnTimer@CMFCOutlookBarPane@@IEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CMFCOutlookBarPane__IEAAX_K_Z(
    void* pThis, unsigned __int64 nIDEvent)
{
    if (pThis == nullptr)
        return;

    OutlookBarPane* pPane = static_cast<OutlookBarPane*>(pThis);
    if (nIDEvent == 0xec13) {
        if (pPane->m_pScrollUpGate1 != 0 && pPane->m_pScrollUpGate2 != 0) {
            if (pPane->m_bScrollPageMode) {
                impl__ScrollPageUp_CMFCOutlookBarPane__IEAAXXZ(pThis);
            } else {
                impl__ScrollUp_CMFCOutlookBarPane__IEAAXXZ(pThis);
            }
        }
    } else if (nIDEvent == 0xec14) {
        if (pPane->m_pScrollDownGate1 != 0 && pPane->m_pScrollDownGate2 != 0) {
            if (pPane->m_bScrollPageMode) {
                impl__ScrollPageDown_CMFCOutlookBarPane__IEAAXXZ(pThis);
            } else {
                impl__ScrollDown_CMFCOutlookBarPane__IEAAXXZ(pThis);
            }
        }
    } else {
        // Retail tail-calls CWnd::Default for every other timer id.
        impl__Default_CWnd__IEAA_JXZ(reinterpret_cast<CWnd*>(pThis));
    }
}
// Retail (0x180099a50): for mouse messages the cursor is hit-tested against
// the two scroll buttons (client rects mapped through MapWindowPoints).  On
// the down button: SendMessageW (retail forwards wParam as both wParam and
// lParam), and on WM_LBUTTONDOWN arms the 0xec14 timer (200 ms) then scrolls.
// The up button mirrors that with the 0xec13 timer.  WM_LBUTTONUP kills both
// timers.  Always tails into CMFCToolBar::PreTranslateMessage.
// Symbol: ?PreTranslateMessage@CMFCOutlookBarPane@@MEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCOutlookBarPane__MEAAHPEAUtagMSG___Z(
    void* pThis, MSG* pMsg)
{
    if (pThis == nullptr || pMsg == nullptr)
        return 0;

    OutlookBarPane* pPane = static_cast<OutlookBarPane*>(pThis);
    const UINT nMsg = pMsg->message;

    if (nMsg == WM_MOUSEMOVE || nMsg == WM_LBUTTONDOWN || nMsg == WM_LBUTTONUP) {
        if (nMsg == WM_LBUTTONUP) {
            if (pPane->m_hWnd != nullptr) {
                ::KillTimer(pPane->m_hWnd, 0xec13);
                ::KillTimer(pPane->m_hWnd, 0xec14);
            }
        }

        POINT pt = {};
        if (::GetCursorPos(&pt) && pPane->m_hWnd != nullptr) {
            ::ScreenToClient(pPane->m_hWnd, &pt);
        }

        // Down scroll button hit test.
        if (pPane->m_hwndScrollDown != nullptr) {
            RECT rc = {};
            if (::GetClientRect(pPane->m_hwndScrollDown, &rc)) {
                ::MapWindowPoints(pPane->m_hwndScrollDown, pPane->m_hWnd,
                                  reinterpret_cast<LPPOINT>(&rc), 2);
                if (::PtInRect(&rc, pt)) {
                    ::SendMessageW(pPane->m_hwndScrollDown, pMsg->message,
                                   pMsg->wParam, pMsg->wParam);
                    if (pMsg->message == WM_LBUTTONDOWN) {
                        if (pPane->m_hWnd != nullptr) {
                            ::SetTimer(pPane->m_hWnd, 0xec14, 200, nullptr);
                        }
                        if (pPane->m_bScrollPageMode) {
                            impl__ScrollPageDown_CMFCOutlookBarPane__IEAAXXZ(pThis);
                        } else {
                            impl__ScrollDown_CMFCOutlookBarPane__IEAAXXZ(pThis);
                        }
                    }
                }
            }
        }

        // Up scroll button hit test.
        if (pPane->m_hwndScrollUp != nullptr) {
            RECT rc = {};
            if (::GetClientRect(pPane->m_hwndScrollUp, &rc)) {
                ::MapWindowPoints(pPane->m_hwndScrollUp, pPane->m_hWnd,
                                  reinterpret_cast<LPPOINT>(&rc), 2);
                if (::PtInRect(&rc, pt)) {
                    ::SendMessageW(pPane->m_hwndScrollUp, pMsg->message,
                                   pMsg->wParam, pMsg->wParam);
                    if (pMsg->message == WM_LBUTTONDOWN) {
                        if (pPane->m_hWnd != nullptr) {
                            ::SetTimer(pPane->m_hWnd, 0xec13, 200, nullptr);
                        }
                        if (pPane->m_bScrollPageMode) {
                            impl__ScrollPageUp_CMFCOutlookBarPane__IEAAXXZ(pThis);
                        } else {
                            impl__ScrollUp_CMFCOutlookBarPane__IEAAXXZ(pThis);
                        }
                    }
                }
            }
        }
    }

    // Retail tails into CMFCToolBar::PreTranslateMessage (0x180154940).
    return impl__PreTranslateMessage_CMFCToolBar__MEAAHPEAUtagMSG___Z(
        reinterpret_cast<CMFCToolBar*>(pThis), pMsg);
}
// Retail (0x180099ce0):
//     CMFCToolBar::RemoveAllButtons();        // 0x18014ec50
//     *(u64*)(+0x2b40) = 0;                  // offset + 8 bytes of pad
//     vslot 0x7d8 (internal layout);           // not modeled
//     if (m_hWnd) { UpdateWindow; InvalidateRect(m_hWnd, 0, TRUE); }
// Symbol: ?RemoveAllButtons@CMFCOutlookBarPane@@UEAAXXZ
extern "C" void MS_ABI impl__RemoveAllButtons_CMFCOutlookBarPane__UEAAXXZ(void* pThis)
{
    if (pThis == nullptr)
        return;

    impl__RemoveAllButtons_CMFCToolBar__UEAAXXZ(reinterpret_cast<CMFCToolBar*>(pThis));

    OutlookBarPane* pPane = static_cast<OutlookBarPane*>(pThis);
    *reinterpret_cast<std::int64_t*>(static_cast<char*>(pThis) + 0x2b40) = 0;

    // TODO(clean-room): transcribed partially -- retail invokes the layout
    // virtual (vslot 0x7d8) here; not modeled.
    if (pPane->m_hWnd != nullptr) {
        ::UpdateWindow(pPane->m_hWnd);
        ::InvalidateRect(pPane->m_hWnd, nullptr, TRUE);
    }
}
// Retail (0x1800987c0): walks the real m_Buttons CObList (node+0x0 = next,
// node+0x10 = button) comparing button->m_nID (+0x24); on a match it
// CObList::RemoveAt's the node, deletes the button through vslot 1 and, when
// m_hWnd is set, runs vslot 0x7d8 + UpdateWindow + InvalidateRect.  Uses the
// side-table CObList API here (the retail list-walk is not reachable).
// Symbol: ?RemoveButton@CMFCOutlookBarPane@@QEAAHI@Z
extern "C" int MS_ABI impl__RemoveButton_CMFCOutlookBarPane__QEAAHI_Z(
    void* pThis, unsigned int nID)
{
    if (pThis == nullptr)
        return 0;

    OutlookBarPane* pPane = static_cast<OutlookBarPane*>(pThis);
    const INT_PTR nCount = pPane->m_Buttons.GetCount();
    for (INT_PTR i = 0; i < nCount; ++i) {
        CObList::POSITION pos = pPane->m_Buttons.FindIndex(i);
        if (pos == CObList::POSITION(nullptr))
            continue;
        CMFCToolBarButton* pButton =
            static_cast<CMFCToolBarButton*>(pPane->m_Buttons.GetAt(pos));
        if (pButton != nullptr && pButton->m_nID == nID) {
            pPane->m_Buttons.RemoveAt(pos);
            delete pButton;
            // TODO(clean-room): transcribed partially -- the layout virtual
            // (vslot 0x7d8) is not modeled.
            if (pPane->m_hWnd != nullptr) {
                ::UpdateWindow(pPane->m_hWnd);
                ::InvalidateRect(pPane->m_hWnd, nullptr, TRUE);
            }
            return 1;
        }
    }
    return 0;
}
// Retail (0x180098860): bounds-checks `0 <= index < m_Buttons count`, walks to
// the node, CObList::RemoveAt's it, deletes the button through vslot 1, then
// vslot 0x7d8 + UpdateWindow + InvalidateRect when m_hWnd is set.
// Symbol: ?RemoveButtonByIndex@CMFCOutlookBarPane@@QEAAHH@Z
extern "C" int MS_ABI impl__RemoveButtonByIndex_CMFCOutlookBarPane__QEAAHH_Z(
    void* pThis, int index)
{
    if (pThis == nullptr)
        return 0;

    OutlookBarPane* pPane = static_cast<OutlookBarPane*>(pThis);
    if (index < 0 || static_cast<INT_PTR>(index) >= pPane->m_Buttons.GetCount())
        return 0;

    CObList::POSITION pos = pPane->m_Buttons.FindIndex(index);
    if (pos == CObList::POSITION(nullptr))
        return 0;

    CMFCToolBarButton* pButton =
        static_cast<CMFCToolBarButton*>(pPane->m_Buttons.GetAt(pos));
    pPane->m_Buttons.RemoveAt(pos);
    if (pButton != nullptr)
        delete pButton;

    // TODO(clean-room): transcribed partially -- the layout virtual
    // (vslot 0x7d8) is not modeled.
    if (pPane->m_hWnd != nullptr) {
        ::UpdateWindow(pPane->m_hWnd);
        ::InvalidateRect(pPane->m_hWnd, nullptr, TRUE);
    }
    return 1;
}
// Retail (0x18009a1c0):
//     if (m_OrigButtons count == 0) return 0;
//     CopyButtonsList(m_OrigButtons -> m_Buttons);   // 0x18009a320
//     vslot 0x85 (AdjustLocations);                  // not modeled
//     RedrawWindow(m_hWnd, 0, 0, 0x105);
//     return 1;
// Symbol: ?RestoreOriginalState@CMFCOutlookBarPane@@UEAAHXZ
extern "C" int MS_ABI impl__RestoreOriginalState_CMFCOutlookBarPane__UEAAHXZ(void* pThis)
{
    if (pThis == nullptr)
        return 0;

    OutlookBarPane* pPane = static_cast<OutlookBarPane*>(pThis);
    if (pPane->m_OrigButtons.GetCount() == 0)
        return 0;

    impl__CopyButtonsList_CMFCOutlookBarPane__IEAAXAEBVCObList__AEAV2__Z(
        pThis, &pPane->m_OrigButtons, &pPane->m_Buttons);

    // TODO(clean-room): transcribed partially -- retail then invokes the
    // AdjustLocations virtual (vslot 0x428); not modeled.
    if (pPane->m_hWnd != nullptr) {
        ::RedrawWindow(pPane->m_hWnd, nullptr, nullptr, 0x105);
    }
    return 1;
}
// Retail (0x180098d90):
//     if (m_bCanScrollDown == 0) { KillTimer(m_hWnd, 0xec14); return; }
//     if (m_nScrollRangeStart + 1 >= m_Buttons count) { KillTimer(m_hWnd, 0xec14); return; }
//     btn = GetButton(m_nScrollRangeStart);
//     if (!btn) { KillTimer(m_hWnd, 0xec14); return; }
//     ++m_nScrollRangeStart;
//     m_nScrollOffset += btn->m_rect.bottom - btn->m_rect.top;
//     vslot 0x7d8 (internal layout); InvalidateRect; UpdateWindow;
// Symbol: ?ScrollDown@CMFCOutlookBarPane@@IEAAXXZ
extern "C" void MS_ABI impl__ScrollDown_CMFCOutlookBarPane__IEAAXXZ(void* pThis)
{
    if (pThis == nullptr)
        return;

    OutlookBarPane* pPane = static_cast<OutlookBarPane*>(pThis);
    if (pPane->m_bCanScrollDown == 0 ||
        pPane->m_nScrollRangeStart + 1 >= static_cast<int>(pPane->m_Buttons.GetCount())) {
        if (pPane->m_hWnd != nullptr)
            ::KillTimer(pPane->m_hWnd, 0xec14);
        return;
    }

    CMFCToolBarButton* pButton = impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(
        reinterpret_cast<CMFCToolBar*>(pThis), pPane->m_nScrollRangeStart);
    if (pButton == nullptr) {
        if (pPane->m_hWnd != nullptr)
            ::KillTimer(pPane->m_hWnd, 0xec14);
        return;
    }

    ++pPane->m_nScrollRangeStart;
    pPane->m_nScrollOffset += (pButton->m_rect.bottom - pButton->m_rect.top);

    // TODO(clean-room): transcribed partially -- the layout virtual
    // (vslot 0x7d8) is not modeled.
    if (pPane->m_hWnd != nullptr) {
        ::InvalidateRect(pPane->m_hWnd, nullptr, TRUE);
        ::UpdateWindow(pPane->m_hWnd);
    }
}
// Retail (0x180098cd0):
//     if (m_nScrollOffset <= 0 || m_nScrollRangeStart <= 0) {
//         m_nScrollOffset = 0; m_nScrollRangeStart = 0;
//         KillTimer(m_hWnd, 0xec13); return;
//     }
//     btn = GetButton(m_nScrollRangeStart);
//     if (!btn) { KillTimer(m_hWnd, 0xec14); return; }
//     --m_nScrollRangeStart;
//     m_nScrollOffset += btn->m_rect.top - btn->m_rect.bottom;
//     if (m_nScrollRangeStart == 0) m_nScrollOffset = 0;
//     vslot 0x7d8 (internal layout); InvalidateRect; UpdateWindow;
// Symbol: ?ScrollUp@CMFCOutlookBarPane@@IEAAXXZ
extern "C" void MS_ABI impl__ScrollUp_CMFCOutlookBarPane__IEAAXXZ(void* pThis)
{
    if (pThis == nullptr)
        return;

    OutlookBarPane* pPane = static_cast<OutlookBarPane*>(pThis);
    if (pPane->m_nScrollOffset <= 0 || pPane->m_nScrollRangeStart <= 0) {
        pPane->m_nScrollOffset = 0;
        pPane->m_nScrollRangeStart = 0;
        if (pPane->m_hWnd != nullptr)
            ::KillTimer(pPane->m_hWnd, 0xec13);
        return;
    }

    CMFCToolBarButton* pButton = impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(
        reinterpret_cast<CMFCToolBar*>(pThis), pPane->m_nScrollRangeStart);
    if (pButton == nullptr) {
        if (pPane->m_hWnd != nullptr)
            ::KillTimer(pPane->m_hWnd, 0xec14);
        return;
    }

    --pPane->m_nScrollRangeStart;
    pPane->m_nScrollOffset += (pButton->m_rect.top - pButton->m_rect.bottom);
    if (pPane->m_nScrollRangeStart == 0)
        pPane->m_nScrollOffset = 0;

    // TODO(clean-room): transcribed partially -- the layout virtual
    // (vslot 0x7d8) is not modeled.
    if (pPane->m_hWnd != nullptr) {
        ::InvalidateRect(pPane->m_hWnd, nullptr, TRUE);
        ::UpdateWindow(pPane->m_hWnd);
    }
}
// Retail (0x18009a3e0): same guards as ScrollUp (reset + KillTimer 0xec13),
// then `n = (client height) / (m_nScrollRangeEnd - btn->top + btn->bottom)`
// and ScrollUp() n times.
// Symbol: ?ScrollPageUp@CMFCOutlookBarPane@@IEAAXXZ
extern "C" void MS_ABI impl__ScrollPageUp_CMFCOutlookBarPane__IEAAXXZ(void* pThis)
{
    if (pThis == nullptr)
        return;

    OutlookBarPane* pPane = static_cast<OutlookBarPane*>(pThis);
    if (pPane->m_nScrollOffset <= 0 || pPane->m_nScrollRangeStart <= 0) {
        pPane->m_nScrollOffset = 0;
        pPane->m_nScrollRangeStart = 0;
        if (pPane->m_hWnd != nullptr)
            ::KillTimer(pPane->m_hWnd, 0xec13);
        return;
    }

    CMFCToolBarButton* pButton = impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(
        reinterpret_cast<CMFCToolBar*>(pThis), pPane->m_nScrollRangeStart);
    if (pButton == nullptr) {
        if (pPane->m_hWnd != nullptr)
            ::KillTimer(pPane->m_hWnd, 0xec14);
        return;
    }

    RECT rc = {};
    if (pPane->m_hWnd != nullptr)
        ::GetClientRect(pPane->m_hWnd, &rc);

    const int nPageHeight =
        pPane->m_nScrollRangeEnd - pButton->m_rect.top + pButton->m_rect.bottom;
    int n = 0;
    if (nPageHeight > 0)
        n = (rc.bottom - rc.top) / nPageHeight;
    for (int i = 0; i < n; ++i) {
        impl__ScrollUp_CMFCOutlookBarPane__IEAAXXZ(pThis);
    }
}
// Retail (0x18009a4b0): same guards as ScrollDown (KillTimer 0xec14), then
// `n = (client height) / (m_nScrollRangeEnd - btn->top + btn->bottom)` and
// ScrollDown() n times.
// Symbol: ?ScrollPageDown@CMFCOutlookBarPane@@IEAAXXZ
extern "C" void MS_ABI impl__ScrollPageDown_CMFCOutlookBarPane__IEAAXXZ(void* pThis)
{
    if (pThis == nullptr)
        return;

    OutlookBarPane* pPane = static_cast<OutlookBarPane*>(pThis);
    if (pPane->m_bCanScrollDown == 0 ||
        pPane->m_nScrollRangeStart + 1 >= static_cast<int>(pPane->m_Buttons.GetCount())) {
        if (pPane->m_hWnd != nullptr)
            ::KillTimer(pPane->m_hWnd, 0xec14);
        return;
    }

    CMFCToolBarButton* pButton = impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(
        reinterpret_cast<CMFCToolBar*>(pThis), pPane->m_nScrollRangeStart);
    if (pButton == nullptr) {
        if (pPane->m_hWnd != nullptr)
            ::KillTimer(pPane->m_hWnd, 0xec14);
        return;
    }

    RECT rc = {};
    if (pPane->m_hWnd != nullptr)
        ::GetClientRect(pPane->m_hWnd, &rc);

    const int nPageHeight =
        pPane->m_nScrollRangeEnd - pButton->m_rect.top + pButton->m_rect.bottom;
    int n = 0;
    if (nPageHeight > 0)
        n = (rc.bottom - rc.top) / nPageHeight;
    for (int i = 0; i < n; ++i) {
        impl__ScrollDown_CMFCOutlookBarPane__IEAAXXZ(pThis);
    }
}
// Retail (0x180099020): m_color(+0x1358) = clr; if (m_hWnd) { InvalidateRect;
// UpdateWindow; }.
// Symbol: ?SetBackColor@CMFCOutlookBarPane@@QEAAXK@Z
extern "C" void MS_ABI impl__SetBackColor_CMFCOutlookBarPane__QEAAXK_Z(
    void* pThis, unsigned long clr)
{
    if (pThis == nullptr)
        return;

    OutlookBarPane* pPane = static_cast<OutlookBarPane*>(pThis);
    pPane->m_color = static_cast<COLORREF>(clr);
    if (pPane->m_hWnd != nullptr) {
        ::InvalidateRect(pPane->m_hWnd, nullptr, TRUE);
        ::UpdateWindow(pPane->m_hWnd);
    }
}
// Retail (0x180098f00): early-exits when m_iSel == iImage; otherwise clears
// the inner image well (+0x1360), loads the bitmap resource (AfxFindResource
// handle + LoadImageW + GetObjectW for the size), AddImage's it, caches the
// size into +0x13c8/+0x13cc and m_iSel, then sets m_bFlag1(+0x2b5c) from the
// AFX_GLOBAL_DATA glyph-count static and repaints.  The glyph-count static and
// the AFX_GLOBAL_DATA object are not modeled.
// Symbol: ?SetBackImage@CMFCOutlookBarPane@@QEAAXI@Z
extern "C" void MS_ABI impl__SetBackImage_CMFCOutlookBarPane__QEAAXI_Z(
    void* pThis, unsigned int iImage)
{
    if (pThis == nullptr)
        return;

    OutlookBarPane* pPane = static_cast<OutlookBarPane*>(pThis);
    if (pPane->m_iSel == static_cast<int>(iImage))
        return;

    pPane->m_bFlag1 = 0;
    if (pPane->m_imageWell.GetCount() > 0) {
        impl__Clear_CMFCToolBarImages__QEAAXXZ(&pPane->m_imageWell);
    }
    pPane->m_iSel = 0;

    if (iImage != 0) {
        HINSTANCE hInstRes = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
            MAKEINTRESOURCEW(iImage), RT_ICON);
        HBITMAP hBitmap = static_cast<HBITMAP>(::LoadImageW(
            hInstRes, MAKEINTRESOURCEW(iImage), IMAGE_BITMAP, 0, 0, 0x3000));
        if (hBitmap != nullptr) {
            BITMAP bm = {};
            if (::GetObjectW(hBitmap, sizeof(bm), &bm) != 0) {
                pPane->ImageWidth() = bm.bmWidth;
                pPane->ImageHeight() = bm.bmHeight;
                impl__AddImage_CMFCToolBarImages__QEAAHPEAUHBITMAP____H_Z(
                    &pPane->m_imageWell, hBitmap, FALSE);
                pPane->m_iSel = static_cast<int>(iImage);
            }
        }
    }

    // TODO(clean-room): transcribed partially -- retail runs
    // AFX_GLOBAL_DATA::Initialize() (0x18006a790, once) and sets
    // m_bFlag1(+0x2b5c) = (glyph-count static @0x1803c18a8 > 8); the global
    // object is not modeled, so m_bFlag1 stays 0.
    if (pPane->m_hWnd != nullptr) {
        ::InvalidateRect(pPane->m_hWnd, nullptr, TRUE);
        ::UpdateWindow(pPane->m_hWnd);
    }
}
// Retail (0x18009a1a0): tail jump to CopyButtonsList(m_Buttons, m_OrigButtons)
// (0x18009a320) -- i.e. snapshot the current buttons into the originals.
// Symbol: ?SetDefaultState@CMFCOutlookBarPane@@QEAAXXZ
extern "C" void MS_ABI impl__SetDefaultState_CMFCOutlookBarPane__QEAAXXZ(void* pThis)
{
    if (pThis == nullptr)
        return;

    OutlookBarPane* pPane = static_cast<OutlookBarPane*>(pThis);
    impl__CopyButtonsList_CMFCOutlookBarPane__IEAAXAEBVCObList__AEAV2__Z(
        pThis, &pPane->m_Buttons, &pPane->m_OrigButtons);
}
// Retail (0x180098b10): m_textColor(+0x1350) = clrText (second param ignored);
// if (m_hWnd) { InvalidateRect; UpdateWindow; }.
// Symbol: ?SetTextColor@CMFCOutlookBarPane@@QEAAXKK@Z
extern "C" void MS_ABI impl__SetTextColor_CMFCOutlookBarPane__QEAAXKK_Z(
    void* pThis, unsigned long clrText, unsigned long clrTextHighlight)
{
    (void)clrTextHighlight;
    if (pThis == nullptr)
        return;

    OutlookBarPane* pPane = static_cast<OutlookBarPane*>(pThis);
    pPane->m_textColor = static_cast<COLORREF>(clrText);
    if (pPane->m_hWnd != nullptr) {
        ::InvalidateRect(pPane->m_hWnd, nullptr, TRUE);
        ::UpdateWindow(pPane->m_hWnd);
    }
}
// Retail (0x180099060): m_transparentColor(+0x1354) = clr; if (m_hWnd) { if
// (clr != global transparent colour @0x1803c2398) global = clr;
// InvalidateRect; UpdateWindow; }.  The global static is not modeled.
// Symbol: ?SetTransparentColor@CMFCOutlookBarPane@@QEAAXK@Z
extern "C" void MS_ABI impl__SetTransparentColor_CMFCOutlookBarPane__QEAAXK_Z(
    void* pThis, unsigned long clr)
{
    if (pThis == nullptr)
        return;

    OutlookBarPane* pPane = static_cast<OutlookBarPane*>(pThis);
    pPane->m_transparentColor = static_cast<COLORREF>(clr);
    if (pPane->m_hWnd != nullptr) {
        // TODO(clean-room): transcribed partially -- retail also updates the
        // global transparent-colour static @0x1803c2398 when it differs; not
        // modeled.
        ::InvalidateRect(pPane->m_hWnd, nullptr, TRUE);
        ::UpdateWindow(pPane->m_hWnd);
    }
}
// Retail (0x18009a220, ~0xc0 bytes): diffs the caller's CObList against
// m_Buttons (counts, per-button nID/image/text) and re-lays-out through
// internal helpers.  The list-diff machinery is not modeled.
// Symbol: ?SmartUpdate@CMFCOutlookBarPane@@UEAAHAEBVCObList@@@Z
extern "C" int MS_ABI impl__SmartUpdate_CMFCOutlookBarPane__UEAAHAEBVCObList___Z(
    void* pThis, const void* pList)
{
    (void)pList;
    if (pThis == nullptr)
        return 0;
    // TODO(clean-room): not transcribed -- button-list diff / refresh against
    // the caller's CObList (retail 0x18009a220).
    return 0;
}
// Symbol: ??1CMFCOutlookBarPane@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCOutlookBarPane__UEAA_XZ(void* pThis) {
    if (pThis != nullptr) {
        static_cast<CWnd*>(pThis)->CWnd::~CWnd();
    }
}
// Symbol: ??0CMFCOutlookBarPane@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCOutlookBarPane__QEAA_XZ(void* pThis) {
    return pThis;
}
