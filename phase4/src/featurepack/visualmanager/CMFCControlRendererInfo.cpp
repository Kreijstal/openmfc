// CMFCControlRendererInfo — OpenMFC implementation.
// Sources: collections_strings.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CollectionsStringsSupport.h"

// Symbol: ??0CMFCControlRendererInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCControlRendererInfo__QEAA_XZ(void* self) { return new (self) CMFCControlRendererInfo(); }
// Symbol: ??0CMFCControlRendererInfo@@QEAA@AEBV0@@Z
extern "C" void* MS_ABI impl___0CMFCControlRendererInfo__QEAA_AEBV0__Z(void* self, const CMFCControlRendererInfo* src) { return new (self) CMFCControlRendererInfo(*src); }
// Symbol: ??0CMFCControlRendererInfo@@QEAA@IAEBVCRect@@000@Z
extern "C" void* MS_ABI impl___0CMFCControlRendererInfo__QEAA_IAEBVCRect__000_Z(void* self, unsigned int id, const CRect* image, const CRect* corners, const CRect* sides, const CRect* interior) {
    CRect empty;
    return new (self) CMFCControlRendererInfo(id, image ? *image : empty, corners ? *corners : empty, sides ? *sides : empty, interior ? *interior : empty);
}
// Symbol: ??0CMFCControlRendererInfo@@QEAA@IKAEBVCRect@@000H@Z
extern "C" void* MS_ABI impl___0CMFCControlRendererInfo__QEAA_IKAEBVCRect__000H_Z(void* self, unsigned int id, unsigned long color, const CRect* image, const CRect* corners, const CRect* sides, const CRect* interior, int pre) {
    CRect empty;
    return new (self) CMFCControlRendererInfo(id, color, image ? *image : empty, corners ? *corners : empty, sides ? *sides : empty, interior ? *interior : empty, pre);
}
// Symbol: ??0CMFCControlRendererInfo@@QEAA@PEB_WAEBVCRect@@111@Z
extern "C" void* MS_ABI impl___0CMFCControlRendererInfo__QEAA_PEB_WAEBVCRect__111_Z(void* self, const wchar_t* id, const CRect* image, const CRect* corners, const CRect* sides, const CRect* interior) {
    CRect empty;
    return new (self) CMFCControlRendererInfo(id, image ? *image : empty, corners ? *corners : empty, sides ? *sides : empty, interior ? *interior : empty);
}
// Symbol: ??0CMFCControlRendererInfo@@QEAA@PEB_WKAEBVCRect@@111H@Z
extern "C" void* MS_ABI impl___0CMFCControlRendererInfo__QEAA_PEB_WKAEBVCRect__111H_Z(void* self, const wchar_t* id, unsigned long color, const CRect* image, const CRect* corners, const CRect* sides, const CRect* interior, int pre) {
    CRect empty;
    return new (self) CMFCControlRendererInfo(id, color, image ? *image : empty, corners ? *corners : empty, sides ? *sides : empty, interior ? *interior : empty, pre);
}
// Symbol: ??1CMFCControlRendererInfo@@QEAA@XZ
extern "C" void MS_ABI impl___1CMFCControlRendererInfo__QEAA_XZ(CMFCControlRendererInfo* self) { if (self) self->CMFCControlRendererInfo::~CMFCControlRendererInfo(); }
// Symbol: ??4CMFCControlRendererInfo@@QEAAAEAV0@AEBV0@@Z
extern "C" CMFCControlRendererInfo* MS_ABI impl___4CMFCControlRendererInfo__QEAAAEAV0_AEBV0__Z(CMFCControlRendererInfo* self, const CMFCControlRendererInfo* src) { return self && src ? &(*self = *src) : self; }
// Symbol: ?CommonInit@CMFCControlRendererInfo@@QEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCControlRendererInfo__QEAAXXZ(CMFCControlRendererInfo* self) { if (self) self->CommonInit(); }
// Symbol: ?GetResourceID@CMFCControlRendererInfo@@QEBAPEB_WXZ
extern "C" const wchar_t* MS_ABI impl__GetResourceID_CMFCControlRendererInfo__QEBAPEB_WXZ(const CMFCControlRendererInfo* self) { return self ? self->GetResourceID() : L""; }
// Symbol: ?SetResourceID@CMFCControlRendererInfo@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetResourceID_CMFCControlRendererInfo__QEAAXPEB_W_Z(CMFCControlRendererInfo* self, const wchar_t* id) { if (self) self->SetResourceID(id); }
// Retail 0x31b80..0x32020: CString owns named IDs; integer resource IDs
// remain integer pointers, including the low-word truncation in UINT ctors.
CMFCControlRendererInfo::CMFCControlRendererInfo() { CommonInit(); }
CMFCControlRendererInfo::CMFCControlRendererInfo(const CMFCControlRendererInfo& src) {
    CommonInit();
    *this = src;
}
CMFCControlRendererInfo::CMFCControlRendererInfo(UINT id, const CRect& image, const CRect& corners,
                                               const CRect& sides, const CRect& interior)
    : CMFCControlRendererInfo(MAKEINTRESOURCEW(static_cast<WORD>(id)), image, corners, sides, interior) {}
CMFCControlRendererInfo::CMFCControlRendererInfo(UINT id, DWORD color, const CRect& image,
                                               const CRect& corners, const CRect& sides,
                                               const CRect& interior, BOOL pre)
    : CMFCControlRendererInfo(id, image, corners, sides, interior) {
    m_clrTransparent = color;
    m_bPreMultiplyCheck = pre;
}
CMFCControlRendererInfo::CMFCControlRendererInfo(const wchar_t* id, const CRect& image,
                                               const CRect& corners, const CRect& sides,
                                               const CRect& interior) {
    CommonInit();
    SetResourceID(id);
    m_rectImage = image;
    m_rectCorners = corners;
    m_rectSides = sides;
    m_rectInter = interior;
}
CMFCControlRendererInfo::CMFCControlRendererInfo(const wchar_t* id, DWORD color,
                                               const CRect& image, const CRect& corners,
                                               const CRect& sides, const CRect& interior, BOOL pre)
    : CMFCControlRendererInfo(id, image, corners, sides, interior) {
    m_clrTransparent = color;
    m_bPreMultiplyCheck = pre;
}
CMFCControlRendererInfo::~CMFCControlRendererInfo() = default;
CMFCControlRendererInfo& CMFCControlRendererInfo::operator=(const CMFCControlRendererInfo& src) {
    m_uiBmpResID = src.m_uiBmpResID;
    m_strBmpResID = src.m_strBmpResID;
    m_rectImage = src.m_rectImage;
    m_rectCorners = src.m_rectCorners;
    m_rectSides = src.m_rectSides;
    m_rectInter = src.m_rectInter;
    m_clrTransparent = src.m_clrTransparent;
    m_bPreMultiplyCheck = src.m_bPreMultiplyCheck;
    return *this;
}
void CMFCControlRendererInfo::CommonInit() {
    // Retail RVA 0x31f70.
    m_uiBmpResID = 0;
    m_strBmpResID.Empty();
    m_rectImage.SetRectEmpty();
    m_rectCorners.SetRectEmpty();
    m_rectSides.SetRectEmpty();
    m_rectInter.SetRectEmpty();
    m_clrTransparent = 0xff000000;
    m_bPreMultiplyCheck = TRUE;
}
const wchar_t* CMFCControlRendererInfo::GetResourceID() const {
    // Retail RVA 0x31fd0: a nonempty string takes precedence over the UINT.
    return m_strBmpResID.IsEmpty() ? MAKEINTRESOURCEW(static_cast<WORD>(m_uiBmpResID)) : m_strBmpResID.GetString();
}
void CMFCControlRendererInfo::SetResourceID(const wchar_t* id) {
    // Retail RVA 0x31fe0 deliberately preserves the other representation.
    if (reinterpret_cast<UINT_PTR>(id) < 0x10000) m_uiBmpResID = static_cast<UINT>(reinterpret_cast<UINT_PTR>(id));
    else m_strBmpResID = id;
}
