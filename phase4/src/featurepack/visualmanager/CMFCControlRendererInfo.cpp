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
static_assert(sizeof(CMFCControlRendererInfo) == 0x58);
static_assert(offsetof(CMFCControlRendererInfo, m_rectImage) == 0x10);

CMFCControlRendererInfo::CMFCControlRendererInfo() { CommonInit(); }
CMFCControlRendererInfo::CMFCControlRendererInfo(const CMFCControlRendererInfo&) = default;
CMFCControlRendererInfo::~CMFCControlRendererInfo() = default;
CMFCControlRendererInfo& CMFCControlRendererInfo::operator=(const CMFCControlRendererInfo&) = default;

CMFCControlRendererInfo::CMFCControlRendererInfo(UINT id, const CRect& image, const CRect& corners,
                                                 const CRect& sides, const CRect& interior)
    : CMFCControlRendererInfo(id, CLR_INVALID, image, corners, sides, interior, TRUE) {}

CMFCControlRendererInfo::CMFCControlRendererInfo(UINT id, DWORD key, const CRect& image, const CRect& corners,
                                                 const CRect& sides, const CRect& interior, BOOL pre)
    : m_uiBmpResID(id), m_rectImage(image), m_rectCorners(corners), m_rectSides(sides),
      m_rectInter(interior), m_clrTransparent(key), m_bPreMultiplyCheck(pre) {}

CMFCControlRendererInfo::CMFCControlRendererInfo(const wchar_t* id, const CRect& image, const CRect& corners,
                                                 const CRect& sides, const CRect& interior)
    : CMFCControlRendererInfo(id, CLR_INVALID, image, corners, sides, interior, TRUE) {}

CMFCControlRendererInfo::CMFCControlRendererInfo(const wchar_t* id, DWORD key, const CRect& image,
                                                 const CRect& corners, const CRect& sides,
                                                 const CRect& interior, BOOL pre)
    : CMFCControlRendererInfo(0u, key, image, corners, sides, interior, pre) {
    SetResourceID(id);
}

void CMFCControlRendererInfo::CommonInit() {
    m_uiBmpResID = 0;
    m_strBmpResID.Empty();
    m_rectImage.SetRectEmpty();
    m_rectCorners.SetRectEmpty();
    m_rectSides.SetRectEmpty();
    m_rectInter.SetRectEmpty();
    m_clrTransparent = CLR_INVALID;
    m_bPreMultiplyCheck = TRUE;
}
const wchar_t* CMFCControlRendererInfo::GetResourceID() const {
    return m_strBmpResID.IsEmpty() ? MAKEINTRESOURCEW(m_uiBmpResID) : m_strBmpResID.GetString();
}
void CMFCControlRendererInfo::SetResourceID(const wchar_t* id) {
    if (IS_INTRESOURCE(id)) {
        m_strBmpResID.Empty();
        m_uiBmpResID = static_cast<UINT>(reinterpret_cast<UINT_PTR>(id));
    } else {
        m_strBmpResID = id;
    }
}
