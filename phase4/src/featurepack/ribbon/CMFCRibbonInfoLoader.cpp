// CMFCRibbonInfoLoader — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <cstddef>
#include <cstdint>
#include <cwchar>
#include <cstdlib>
#include <cstring>

// CMFCRibbonInfoLoader is not declared in include/openmfc. Its constructor
// (RVA 0x10c6b0, mfc140u) places m_Info at +0x08 and clears m_hInstance at
// +0x10; Load (RVA 0x10c720, mfc140u) stores the selected module there.
namespace {
struct RibbonInfoLoaderLayout {
    void* vfptr;
    void* m_Info;
    HINSTANCE m_hInstance;
};
static_assert(offsetof(RibbonInfoLoaderLayout, m_Info) == 0x08, "loader info offset");
static_assert(offsetof(RibbonInfoLoaderLayout, m_hInstance) == 0x10, "loader instance offset");
static_assert(sizeof(RibbonInfoLoaderLayout) == 0x18, "loader size");

// XID's CString and resource value offsets are pinned by the retail accesses
// in LoadImageW (RVA 0x10c940, mfc140u) and RI_XID in CMFCRibbonInfo.cpp.
struct RibbonInfoLoaderXID {
    CString m_Name;
    unsigned int m_Value;
    unsigned int _pad_0c;
};
static_assert(offsetof(RibbonInfoLoaderXID, m_Value) == 0x08, "XID value offset");
static_assert(sizeof(RibbonInfoLoaderXID) == 0x10, "XID size");

// CMFCToolBarImages offsets follow include/openmfc/afxmfc.h: m_iCount +0x08,
// m_sizeImage +0x68, and m_hbmImageWell +0xa0.
struct RibbonLoaderImagesPrefix {
    std::uint8_t _pad_00[0x08];
    int m_iCount;
    std::uint8_t _pad_0c[0x5c];
    LONG m_sizeImageCx;
    LONG m_sizeImageCy;
    std::uint8_t _pad_70[0x30];
    HBITMAP m_hbmImageWell;
};
static_assert(offsetof(RibbonLoaderImagesPrefix, m_iCount) == 0x08, "image count offset");
static_assert(offsetof(RibbonLoaderImagesPrefix, m_sizeImageCx) == 0x68, "image size offset");
static_assert(offsetof(RibbonLoaderImagesPrefix, m_hbmImageWell) == 0xa0, "image well offset");
static_assert(sizeof(BITMAP) == 0x20, "retail GetObjectW bitmap buffer size");
} // namespace

extern "C" int MS_ABI impl__Read_CMFCRibbonInfo__UEAAHPEAEI_Z(void* pThis, unsigned char* pData, unsigned int cb);
extern "C" void MS_ABI impl__GetArrayImages_CMFCRibbonInfo__QEAAXAEAV__CArray_PEAVXImage_CMFCRibbonInfo__PEAV12____Z(
    void* pThis, void* pArray);
extern "C" void  MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void  MS_ABI impl___3_YAXPEAX_Z(void* ptr);
extern "C" void MS_ABI impl__Clear_CMFCToolBarImages__QEAAXXZ(CMFCToolBarImages* pThis);
extern "C" void MS_ABI impl__UpdateCount_CMFCToolBarImages__IEAAXXZ(CMFCToolBarImages* pThis);
extern "C" int MS_ABI impl__ConvertTo32Bits_CMFCToolBarImages__QEAAHK_Z(CMFCToolBarImages* pThis, unsigned long clrDest);
extern "C" int MS_ABI impl__SmoothResize_CMFCToolBarImages__QEAAHN_Z(CMFCToolBarImages* pThis, double dblImageScale);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void  MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" void MS_ABI impl___1CMFCRibbonInfoLoader__UEAA_XZ(void* pThis);
extern "C" int MS_ABI impl__LoadImageW_CMFCRibbonInfoLoader__MEAAHAEBVXID_CMFCRibbonInfo__AEAVCMFCToolBarImages__H_Z(
    void* pThis, const void* id, void* images, int single);
extern "C" int MS_ABI impl__LoadImageW_CMFCRibbonInfoLoader__UEAAHAEAVXImage_CMFCRibbonInfo__H_Z(
    void* pThis, void* image, int index);

extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
    const wchar_t* name, const wchar_t* type);
extern "C" int MS_ABI impl__LoadFromBuffer_CMFCRibbonInfoLoader__UEAAHPEAEI_Z(
    void* pThis, void* buffer, unsigned int size);
extern "C" int MS_ABI impl__Load_CMFCRibbonInfoLoader__QEAAHPEB_W0PEAUHINSTANCE_____Z(
    void* pThis, const wchar_t* name, const wchar_t* type, void* hinst);
extern "C" int MS_ABI impl__LoadStr_CMFCToolBarImages__QEAAHPEB_WPEAUHINSTANCE____H_Z(
    CMFCToolBarImages* pThis, const wchar_t* name, HINSTANCE hInst, int bAdd);

extern "C" int MS_ABI impl__LoadFromBuffer_CMFCRibbonInfoLoader__UEAAHPEB_W_Z(
    void* pThis, const wchar_t* buffer);

namespace {
// The loader's vftable in retail slot order (mfc140u vftable at RVA 0x306170):
//   [0] scalar deleting destructor (RVA 0x10c6d0), [1] LoadFromBuffer(LPBYTE, UINT),
//   [2] LoadFromBuffer(LPCTSTR), [3] LoadImage(const XID&, CMFCToolBarImages&, BOOL),
//   [4] LoadImage(XImage&, BOOL).
// OpenMFC cannot store the retail image's table address, so the constructor and
// destructor install this equivalent local table (a client subclass's constructor
// still overwrites +0 with its own table afterwards, as with retail).
void* MS_ABI loader_scalar_deleting_dtor(void* pThis, unsigned int flags) {
    // Retail RVA 0x10c6d0: the destructor body (vftable store), then
    // operator delete(this, 0x18) when bit 0 of the flags is set.
    impl___1CMFCRibbonInfoLoader__UEAA_XZ(pThis);
    if (flags & 1u) {
        impl___3_YAXPEAX_Z(pThis);
    }
    return pThis;
}
void* const* loader_vftable() {
    static void* const table[5] = {
        reinterpret_cast<void*>(&loader_scalar_deleting_dtor),
        reinterpret_cast<void*>(&impl__LoadFromBuffer_CMFCRibbonInfoLoader__UEAAHPEAEI_Z),
        reinterpret_cast<void*>(&impl__LoadFromBuffer_CMFCRibbonInfoLoader__UEAAHPEB_W_Z),
        reinterpret_cast<void*>(&impl__LoadImageW_CMFCRibbonInfoLoader__MEAAHAEBVXID_CMFCRibbonInfo__AEAVCMFCToolBarImages__H_Z),
        reinterpret_cast<void*>(&impl__LoadImageW_CMFCRibbonInfoLoader__UEAAHAEAVXImage_CMFCRibbonInfo__H_Z),
    };
    return table;
}
void* loader_slot(void* pThis, int n) { return (*static_cast<void***>(pThis))[n]; }
typedef int (MS_ABI* LoaderLoadIdFn)(void*, const void*, void*, int);
typedef int (MS_ABI* LoaderLoadImageFn)(void*, void*, int);

// afxGlobalData fields read by LoadImage(XImage&) (offsets from mfc140u RVA
// 0x10c9d0: the one-time gate at +0x00, the colour passed to ConvertTo32Bits
// and stored as the transparent colour at +0x28, the ribbon image scale double
// at +0x2b8 and its enable flag at +0x2c0).
unsigned char* loader_gd() { return impl__afxGlobalData__3UAFX_GLOBAL_DATA__A; }
int loader_gd_int(std::size_t off) { int v; std::memcpy(&v, loader_gd() + off, sizeof v); return v; }
void loader_gd_init() {
    // if (afxGlobalData.<+0> == 0) { afxGlobalData.Initialize(); <+0> = 1; }
    if (loader_gd_int(0) == 0) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(loader_gd());
        const int one = 1;
        std::memcpy(loader_gd(), &one, sizeof one);
    }
}
} // namespace

// Symbol: ??0CMFCRibbonInfoLoader@@QEAA@AEAVCMFCRibbonInfo@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonInfoLoader__QEAA_AEAVCMFCRibbonInfo___Z(
    void* pThis, void* info) {
    // Retail RVA 0x10c6b0 (mfc140u) stores m_Info at +0x08, installs its
    // vftable, and clears m_hInstance at +0x10 (local equivalent table, see
    // loader_vftable).
    RibbonInfoLoaderLayout* loader = static_cast<RibbonInfoLoaderLayout*>(pThis);
    loader->vfptr = const_cast<void**>(loader_vftable());
    loader->m_Info = info;
    loader->m_hInstance = nullptr;
    return pThis;
}

// Symbol: ??1CMFCRibbonInfoLoader@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonInfoLoader__UEAA_XZ(void* pThis) {
    // Retail RVA 0x10c700 (mfc140u) only rewrites +0 with the loader's
    // vftable (the local equivalent table, see loader_vftable).
    static_cast<RibbonInfoLoaderLayout*>(pThis)->vfptr = const_cast<void**>(loader_vftable());
}

// Symbol: ?Load@CMFCRibbonInfoLoader@@QEAAHIPEB_WPEAUHINSTANCE__@@@Z
extern "C" int MS_ABI impl__Load_CMFCRibbonInfoLoader__QEAAHIPEB_WPEAUHINSTANCE_____Z(
    void* pThis, unsigned int resource, const wchar_t* type, void* hinst) {
    // Retail RVA 0x10c710 (mfc140u) truncates the resource ID to a WORD,
    // forms MAKEINTRESOURCEW, then tail-calls the string-name overload.
    return impl__Load_CMFCRibbonInfoLoader__QEAAHPEB_W0PEAUHINSTANCE_____Z(
        pThis, MAKEINTRESOURCEW(static_cast<WORD>(resource)), type, hinst);
}

// Symbol: ?Load@CMFCRibbonInfoLoader@@QEAAHPEB_W0PEAUHINSTANCE__@@@Z
extern "C" int MS_ABI impl__Load_CMFCRibbonInfoLoader__QEAAHPEB_W0PEAUHINSTANCE_____Z(
    void* pThis, const wchar_t* name, const wchar_t* type, void* hinst) {
    // Retail RVA 0x10c720 (mfc140u): reject null name/type; resolve a null
    // module with AfxFindResourceHandle; save the module at +0x10; then do
    // FindResourceW -> SizeofResource -> LoadResource -> LockResource and
    // pass the locked bytes and size to this loader's byte-buffer overload.
    if (name == nullptr || type == nullptr) {
        return FALSE;
    }

    HINSTANCE module = static_cast<HINSTANCE>(hinst);
    if (module == nullptr) {
        module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, type);
        if (module == nullptr) {
            return FALSE;
        }
    }

    static_cast<RibbonInfoLoaderLayout*>(pThis)->m_hInstance = module;
    HRSRC resource = ::FindResourceW(module, name, type);
    if (resource == nullptr) {
        return FALSE;
    }

    DWORD size = ::SizeofResource(module, resource);
    if (size == 0) {
        return FALSE;
    }
    HGLOBAL loaded = ::LoadResource(module, resource);
    if (loaded == nullptr) {
        return FALSE;
    }
    void* bytes = ::LockResource(loaded);
    if (bytes == nullptr) {
        return FALSE;
    }
    return impl__LoadFromBuffer_CMFCRibbonInfoLoader__UEAAHPEAEI_Z(pThis, bytes, size);
}

// Symbol: ?LoadFromBuffer@CMFCRibbonInfoLoader@@UEAAHPEAEI@Z
extern "C" int MS_ABI impl__LoadFromBuffer_CMFCRibbonInfoLoader__UEAAHPEAEI_Z(
    void* pThis, void* buffer, unsigned int size) {
    // Retail RVA 0x10c830 (mfc140u):
    //   if (!lpBuffer || !nSize || !m_Info.Read(lpBuffer, nSize)) return FALSE;
    //   CMFCRibbonInfo::XArrayImages images;  m_Info.GetArrayImages(images);
    //   XImage* pMain = m_Info.GetRibbonBar().m_btnMain ? &m_btnMain->m_Image : NULL;
    //   for (int i = 0; i < images.GetSize(); i++) LoadImage(*images[i], images[i] == pMain);
    //   return TRUE;   (~CArray frees the buffer with free())
    // m_Info.Read goes through CMFCRibbonInfo vtable slot 2 in retail; the
    // CMFCRibbonInfo family stores no vtable in OpenMFC (CMFCRibbonInfo.cpp,
    // deviation 1), so that thunk is called directly.  LoadImage is the
    // loader's own slot 4 and is dispatched through this object's vtable.
    if (buffer == nullptr || size == 0) {
        return FALSE;
    }
    RibbonInfoLoaderLayout* loader = static_cast<RibbonInfoLoaderLayout*>(pThis);
    if (!impl__Read_CMFCRibbonInfo__UEAAHPEAEI_Z(loader->m_Info, static_cast<unsigned char*>(buffer), size)) {
        return FALSE;
    }
    struct { void* vfptr; void** m_pData; long long m_nSize; long long m_nMaxSize; long long m_nGrowBy; }
        images = { nullptr, nullptr, 0, 0, 0 };
    impl__GetArrayImages_CMFCRibbonInfo__QEAAXAEAV__CArray_PEAVXImage_CMFCRibbonInfo__PEAV12____Z(loader->m_Info, &images);
    // m_RibbonBar.m_btnMain lives at CMFCRibbonInfo+0x4c0 (0x18 + 0x4a8) and
    // XElementButtonApplication::m_Image at +0x88 of it.
    unsigned char* btnMain = *reinterpret_cast<unsigned char**>(static_cast<unsigned char*>(loader->m_Info) + 0x4c0);
    void* mainImage = btnMain != nullptr ? btnMain + 0x88 : nullptr;
    for (int i = 0; i < images.m_nSize; ++i) {
        if (i < 0 || i >= images.m_nSize) impl__AfxThrowInvalidArgException__YAXXZ();
        void* image = images.m_pData[i];
        reinterpret_cast<LoaderLoadImageFn>(loader_slot(pThis, 4))(pThis, image, image == mainImage ? TRUE : FALSE);
    }
    if (images.m_pData != nullptr) {
        std::free(images.m_pData);
    }
    return TRUE;
}

// Symbol: ?LoadFromBuffer@CMFCRibbonInfoLoader@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__LoadFromBuffer_CMFCRibbonInfoLoader__UEAAHPEB_W_Z(
    void* pThis, const wchar_t* buffer) {
    // Retail RVA 0x10c7d0 (mfc140u) returns FALSE for null; otherwise it
    // computes wcslen(buffer) * 2 bytes (excluding the terminator) and forwards
    // to the byte-buffer overload.
    if (buffer == nullptr) {
        return FALSE;
    }
    const unsigned int size = static_cast<unsigned int>(std::wcslen(buffer) * 2);
    return impl__LoadFromBuffer_CMFCRibbonInfoLoader__UEAAHPEAEI_Z(
        pThis, const_cast<wchar_t*>(buffer), size);
}

// Symbol: ?LoadImageW@CMFCRibbonInfoLoader@@MEAAHAEBVXID@CMFCRibbonInfo@@AEAVCMFCToolBarImages@@H@Z
extern "C" int MS_ABI impl__LoadImageW_CMFCRibbonInfoLoader__MEAAHAEBVXID_CMFCRibbonInfo__AEAVCMFCToolBarImages__H_Z(
    void* pThis, const void* id, void* images, int single) {
    // Retail RVA 0x10c940 (mfc140u): empty XID succeeds; otherwise try its
    // numeric resource ID first, fall back to its nonempty string name when
    // no image well was loaded, and for bSingle copy the well bitmap's
    // dimensions into CMFCToolBarImages::m_sizeImage and set m_iCount to 1
    // when GetObjectW succeeds.
    const RibbonInfoLoaderXID* ribbonID = static_cast<const RibbonInfoLoaderXID*>(id);
    RibbonLoaderImagesPrefix* imageState = static_cast<RibbonLoaderImagesPrefix*>(images);
    const bool nameEmpty = ribbonID->m_Name.IsEmpty();
    if (nameEmpty && ribbonID->m_Value == 0) {
        return TRUE;
    }

    HINSTANCE module = static_cast<RibbonInfoLoaderLayout*>(pThis)->m_hInstance;
    if (ribbonID->m_Value != 0) {
        impl__LoadStr_CMFCToolBarImages__QEAAHPEB_WPEAUHINSTANCE____H_Z(
            static_cast<CMFCToolBarImages*>(images),
            MAKEINTRESOURCEW(static_cast<WORD>(ribbonID->m_Value)), module, FALSE);
    }
    if (imageState->m_hbmImageWell == nullptr && !nameEmpty) {
        impl__LoadStr_CMFCToolBarImages__QEAAHPEB_WPEAUHINSTANCE____H_Z(
            static_cast<CMFCToolBarImages*>(images), ribbonID->m_Name.GetString(), module, FALSE);
    }

    if (imageState->m_hbmImageWell != nullptr && single) {
        BITMAP bitmap{};
        if (::GetObjectW(imageState->m_hbmImageWell, sizeof(bitmap), &bitmap) != 0) {
            imageState->m_sizeImageCx = bitmap.bmWidth;
            imageState->m_sizeImageCy = bitmap.bmHeight;
            imageState->m_iCount = 1;
        }
    }
    return imageState->m_hbmImageWell != nullptr;
}

// Symbol: ?LoadImageW@CMFCRibbonInfoLoader@@UEAAHAEAVXImage@CMFCRibbonInfo@@H@Z
extern "C" int MS_ABI impl__LoadImageW_CMFCRibbonInfoLoader__UEAAHAEAVXImage_CMFCRibbonInfo__H_Z(
    void* pThis, void* image, int index) {
    // Retail RVA 0x10c9d0 (mfc140u).  XImage = { XID m_ID (+0x00),
    // XID m_ID_HDPI (+0x10), CMFCToolBarImages m_Image (+0x20) }.
    //   m_Image.Clear();
    //   if (image.m_ID.IsEmpty()) return TRUE;
    //   double dblScale = afxGlobalData.GetRibbonImageScale();
    //   if (dblScale >= 1.5 && LoadImage(image.m_ID_HDPI, image.m_Image, bSingle)) {   (slot 3)
    //     if (m_Image.m_hbmImageWell == NULL) goto load_normal;
    //     if (!bSingle) { m_Image.m_sizeImage = CSize(int(cx * 1.5), int(cy * 1.5)); m_Image.UpdateCount(); }
    //     dblScale /= 1.5;
    //   }
    //   if (m_Image.m_hbmImageWell == NULL) {
    // load_normal:
    //     LoadImage(image.m_ID, image.m_Image, bSingle);                                  (slot 3)
    //     if (m_Image.m_hbmImageWell == NULL) return FALSE;
    //   }
    //   if (dblScale > 1.0) {
    //     if (m_Image.<bpp +0x0c> < 32) m_Image.ConvertTo32Bits(afxGlobalData.<+0x28>);
    //     if (m_Image.<clrTransparent +0xd8> != afxGlobalData.<+0x28>) m_Image.<+0xd8> = afxGlobalData.<+0x28>;
    //     m_Image.SmoothResize(dblScale);
    //   }
    //   return m_Image.m_hbmImageWell != NULL;
    unsigned char* x = static_cast<unsigned char*>(image);
    CMFCToolBarImages* img = reinterpret_cast<CMFCToolBarImages*>(x + 0x20);
    unsigned char* imgBytes = x + 0x20;
    const int bSingle = index;
    auto well = [&]() { return *reinterpret_cast<HBITMAP*>(imgBytes + 0xa0); };
    impl__Clear_CMFCToolBarImages__QEAAXXZ(img);
    const RibbonInfoLoaderXID* id = reinterpret_cast<const RibbonInfoLoaderXID*>(x);
    if (id->m_Name.IsEmpty() && id->m_Value == 0) {
        return TRUE;
    }
    loader_gd_init();
    double dblScale = 1.0;
    if (loader_gd_int(0x2c0) != 0) {
        std::memcpy(&dblScale, loader_gd() + 0x2b8, sizeof dblScale);
    }
    LoaderLoadIdFn loadId = reinterpret_cast<LoaderLoadIdFn>(loader_slot(pThis, 3));
    bool loadNormal = false;
    if (dblScale >= 1.5 && loadId(pThis, x + 0x10, img, bSingle)) {
        if (well() == nullptr) {
            loadNormal = true;
        } else {
            if (!bSingle) {
                LONG* size = reinterpret_cast<LONG*>(imgBytes + 0x68);
                const int cx = static_cast<int>(static_cast<double>(size[0]) * 1.5);
                const int cy = static_cast<int>(static_cast<double>(size[1]) * 1.5);
                size[0] = cx;
                size[1] = cy;
                impl__UpdateCount_CMFCToolBarImages__IEAAXXZ(img);
            }
            dblScale /= 1.5;
        }
    }
    if (loadNormal || well() == nullptr) {
        loadId(pThis, x, img, bSingle);
        if (well() == nullptr) {
            return FALSE;
        }
    }
    if (dblScale > 1.0) {
        if (*reinterpret_cast<int*>(imgBytes + 0x0c) < 32) {
            loader_gd_init();
            impl__ConvertTo32Bits_CMFCToolBarImages__QEAAHK_Z(img, static_cast<unsigned long>(loader_gd_int(0x28)));
        }
        loader_gd_init();
        const int clr = loader_gd_int(0x28);
        if (*reinterpret_cast<int*>(imgBytes + 0xd8) != clr) {
            *reinterpret_cast<int*>(imgBytes + 0xd8) = clr;
        }
        impl__SmoothResize_CMFCToolBarImages__QEAAHN_Z(img, dblScale);
    }
    return well() != nullptr;
}
