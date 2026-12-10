#pragma once
// Native CMetaFileDC vtable for the stack DC passed to client OnDrawMetafile.
// Retail mfc140u 0x324ff8; slots from vtgen.py, inline bodies from 0x27d0
// and GrayStringW at 0x1e6cb0. Keep client virtual DC calls on native slots.
extern "C" int MS_ABI impl__DrawTextExW_CMetaFileDC__UEAAHPEA_WHPEAUtagRECT__IPEAUtagDRAWTEXTPARAMS___Z(
    CMetaFileDC* pThis, wchar_t* lpszString, int nCount, RECT* lpRect, unsigned int nFormat,
    DRAWTEXTPARAMS* lpDTParams);
extern "C" int MS_ABI impl__DrawTextW_CMetaFileDC__UEAAHPEB_WHPEAUtagRECT__I_Z(
    CMetaFileDC* pThis, const wchar_t* lpszString, int nCount, RECT* lpRect, unsigned int nFormat);
extern "C" int MS_ABI impl__Escape_CMetaFileDC__UEAAHHHPEBDPEAX_Z(
    CMetaFileDC* pThis, int nEscape, int nCount, const char* lpszInData, void* lpOutData);
extern "C" int MS_ABI impl__ExtTextOutW_CMetaFileDC__UEAAHHHIPEBUtagRECT__PEB_WIPEAH_Z(
    CMetaFileDC* pThis, int x, int y, unsigned int nOptions, const RECT* lpRect,
    const wchar_t* lpszString, unsigned int nCount, int* lpDxWidths);
extern "C" int MS_ABI impl__GetClipBox_CMetaFileDC__UEBAHPEAUtagRECT___Z(
    const CMetaFileDC* pThis, RECT* lpRect);
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMetaFileDC__UEBAPEAUCRuntimeClass__XZ(
    const CMetaFileDC* pThis);
extern "C" CPoint* MS_ABI impl__OffsetViewportOrg_CMetaFileDC__UEAA_AVCPoint__HH_Z(
    CMetaFileDC* pThis, CPoint* pRet, int nWidth, int nHeight);
extern "C" int MS_ABI impl__PtVisible_CMetaFileDC__UEBAHHH_Z(const CMetaFileDC* pThis, int x, int y);
extern "C" int MS_ABI impl__RectVisible_CMetaFileDC__UEBAHPEBUtagRECT___Z(
    const CMetaFileDC* /*pThis*/, const RECT* /*lpRect*/);
extern "C" void MS_ABI impl__ReleaseAttribDC_CDC__UEAAXXZ(CDC* self);
extern "C" void MS_ABI impl__ReleaseOutputDC_CMetaFileDC__MEAAXXZ(CMetaFileDC* /*pThis*/);
extern "C" BOOL MS_ABI impl__RestoreDC_CDC__UEAAHH_Z(CDC* self,int saved);
extern "C" int MS_ABI impl__SaveDC_CDC__UEAAHXZ(CDC* self);
extern "C" CSize* MS_ABI impl__ScaleViewportExt_CMetaFileDC__UEAA_AVCSize__HHHH_Z(
    CMetaFileDC* pThis, CSize* pRet, int xNum, int xDenom, int yNum, int yDenom);
extern "C" CSize* MS_ABI impl__ScaleWindowExt_CDC__UEAA_AVCSize__HHHH_Z(CDC* self,CSize* output,int xn,int xd,int yn,int yd);
extern "C" CBrush* MS_ABI impl__SelectObject_CDC__QEAAPEAVCBrush__PEAV2__Z(CDC* pThis, CBrush* pBrush);
extern "C" CGdiObject* MS_ABI impl__SelectStockObject_CDC__UEAAPEAVCGdiObject__H_Z(CDC* self,int index);
extern "C" void MS_ABI impl__SetAttribDC_CMetaFileDC__UEAAXPEAUHDC_____Z(CMetaFileDC* pThis, HDC hDC);
extern "C" COLORREF MS_ABI impl__SetBkColor_CDC__UEAAKK_Z(CDC* self,COLORREF color);
extern "C" int MS_ABI impl__SetMapMode_CDC__UEAAHH_Z(CDC* self,int mode);
extern "C" void MS_ABI impl__SetOutputDC_CMetaFileDC__MEAAXPEAUHDC_____Z(CMetaFileDC* /*pThis*/, HDC /*hDC*/);
extern "C" COLORREF MS_ABI impl__SetTextColor_CDC__UEAAKK_Z(CDC* self,COLORREF color);
extern "C" CSize* MS_ABI impl__SetViewportExt_CMetaFileDC__UEAA_AVCSize__HH_Z(
    CMetaFileDC* pThis, CSize* pRet, int x, int y);
extern "C" CPoint* MS_ABI impl__SetViewportOrg_CMetaFileDC__UEAA_AVCPoint__HH_Z(
    CMetaFileDC* pThis, CPoint* pRet, int x, int y);
extern "C" CSize* MS_ABI impl__SetWindowExt_CDC__UEAA_AVCSize__HH_Z(CDC* self,CSize* output,int x,int y);
extern "C" CSize* MS_ABI impl__TabbedTextOutW_CMetaFileDC__UEAA_AVCSize__HHPEB_WHHPEAHH_Z(
    CMetaFileDC* pThis, CSize* pRet, int x, int y, const wchar_t* lpszString, int nCount,
    int nTabPositions, int* lpnTabStopPositions, int nTabOrigin);
extern "C" int MS_ABI impl__TextOutW_CMetaFileDC__UEAAHHHPEB_WH_Z(
    CMetaFileDC* pThis, int x, int y, const wchar_t* lpszString, int nCount);
namespace {
static void MS_ABI CtlMetaNoop(void*) {}
static BOOL MS_ABI CtlMetaGrayString(CDC* dc, CBrush* brush, GRAYSTRINGPROC output,
    LPARAM data, int count, int x, int y, int width, int height)
{
    return ::GrayStringW(dc->m_hDC, brush ? reinterpret_cast<HBRUSH>(brush->m_hObject) : nullptr,
        output, data, count, x, y, width, height);
}
extern "C" void MS_ABI impl___1CMetaFileDC__UEAA_XZ(void*);
static void* MS_ABI CMetaFileDC_DeletingDtor(void* p, unsigned int flags)
{
    // Retail mfc140u 0x2b0380: array cookie, reverse destruction, optional
    // allocation release; the array branch returns the cookie address.
    if (flags & 2) {
        static_assert(sizeof(CMetaFileDC) == 0x20, "retail metafile DC array stride");
        BYTE* elements = static_cast<BYTE*>(p);
        BYTE* cookie = elements - sizeof(size_t);
        size_t count = *reinterpret_cast<const size_t*>(cookie);
        while (count != 0)
            impl___1CMetaFileDC__UEAA_XZ(elements + --count * 0x20);
        if (flags & 1) ::operator delete(cookie);
        return cookie;
    }
    impl___1CMetaFileDC__UEAA_XZ(p);
    // Retail 0x2b03de: flag 4 selects the no-op sized-deletion hook.
    if ((flags & 1) && !(flags & 4)) ::operator delete(p);
    return p;
}
static void* const kCtlMetaFileVtable[32] = {
    (void*)&impl__GetRuntimeClass_CMetaFileDC__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x205e90
    (void*)&CMetaFileDC_DeletingDtor,   // 1 +0x8 CMetaFileDC::~CMetaFileDC() [vector deleting]
    (void*)&CtlMetaNoop,   // 2 +0x10 RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&CtlMetaNoop,   // 3 +0x18 RVA 0x27d0 void CObject::AssertValid() const
    (void*)&CtlMetaNoop,   // 4 +0x20 RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__SetAttribDC_CMetaFileDC__UEAAXPEAUHDC_____Z,   // 5 +0x28 0x2055a0
    (void*)&impl__SetOutputDC_CMetaFileDC__MEAAXPEAUHDC_____Z,   // 6 +0x30 0x27d0
    (void*)&impl__ReleaseAttribDC_CDC__UEAAXXZ,   // 7 +0x38 0x2a2590
    (void*)&impl__ReleaseOutputDC_CMetaFileDC__MEAAXXZ,   // 8 +0x40 0x27d0
    (void*)&impl__SaveDC_CDC__UEAAHXZ,   // 9 +0x48 0x2a2600
    (void*)&impl__RestoreDC_CDC__UEAAHH_Z,   // 10 +0x50 0x2a2650
    (void*)&impl__SelectStockObject_CDC__UEAAPEAVCGdiObject__H_Z,   // 11 +0x58 0x2a26d0
    (void*)&impl__SelectObject_CDC__QEAAPEAVCBrush__PEAV2__Z,   // 12 +0x60 0x2a2730
    (void*)&impl__SetBkColor_CDC__UEAAKK_Z,   // 13 +0x68 0x2a2820
    (void*)&impl__SetTextColor_CDC__UEAAKK_Z,   // 14 +0x70 0x2a2960
    (void*)&impl__SetMapMode_CDC__UEAAHH_Z,   // 15 +0x78 0x2a2a70
    (void*)&impl__SetViewportOrg_CMetaFileDC__UEAA_AVCPoint__HH_Z,   // 16 +0x80 0x205d70
    (void*)&impl__OffsetViewportOrg_CMetaFileDC__UEAA_AVCPoint__HH_Z,   // 17 +0x88 0x205db0
    (void*)&impl__SetViewportExt_CMetaFileDC__UEAA_AVCSize__HH_Z,   // 18 +0x90 0x205df0
    (void*)&impl__ScaleViewportExt_CMetaFileDC__UEAA_AVCSize__HHHH_Z,   // 19 +0x98 0x205e30
    (void*)&impl__SetWindowExt_CDC__UEAA_AVCSize__HH_Z,   // 20 +0xa0 0x2a2d20
    (void*)&impl__ScaleWindowExt_CDC__UEAA_AVCSize__HHHH_Z,   // 21 +0xa8 0x2a2d80
    (void*)&impl__GetClipBox_CMetaFileDC__UEBAHPEAUtagRECT___Z,   // 22 +0xb0 0x205610
    (void*)&impl__PtVisible_CMetaFileDC__UEBAHHH_Z,   // 23 +0xb8 0x205630
    (void*)&impl__RectVisible_CMetaFileDC__UEBAHPEBUtagRECT___Z,   // 24 +0xc0 0x3a60
    (void*)&impl__TextOutW_CMetaFileDC__UEAAHHHPEB_WH_Z,   // 25 +0xc8 0x205640
    (void*)&impl__ExtTextOutW_CMetaFileDC__UEAAHHHIPEBUtagRECT__PEB_WIPEAH_Z,   // 26 +0xd0 0x2056f0
    (void*)&impl__TabbedTextOutW_CMetaFileDC__UEAA_AVCSize__HHPEB_WHHPEAHH_Z,   // 27 +0xd8 0x205790
    (void*)&impl__DrawTextW_CMetaFileDC__UEAAHPEB_WHPEAUtagRECT__I_Z,   // 28 +0xe0 0x205a40
    (void*)&impl__DrawTextExW_CMetaFileDC__UEAAHPEA_WHPEAUtagRECT__IPEAUtagDRAWTEXTPARAMS___Z,   // 29 +0xe8 0x205b20
    (void*)&CtlMetaGrayString,   // 30 +0xf0 RVA 0x1e6cb0 BOOL CDC::GrayStringW(CBrush *, BOOL (*)(HDC, LPARAM, int) __attribute__((stdcall)), LPARAM, int, int, int, int, int)
    (void*)&impl__Escape_CMetaFileDC__UEAAHHHPEBDPEAX_Z,   // 31 +0xf8 0x205c10
};

}
