// CPictureHolder — OpenMFC implementation.
// Sources: collections_strings.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CollectionsStringsSupport.h"
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t*,const wchar_t*);
extern "C" int MS_ABI impl__CreateFromBitmap_CPictureHolder__QEAAHPEAUHBITMAP____PEAUHPALETTE____H_Z(void*,HBITMAP,HPALETTE,int);
extern "C" int MS_ABI impl__CreateFromIcon_CPictureHolder__QEAAHPEAUHICON____H_Z(void*,HICON,int);

// Symbol: ??0CPictureHolder@@QEAA@XZ
// Retail mfc140u RVA 0x76b20.
extern "C" void* MS_ABI impl___0CPictureHolder__QEAA_XZ(void* self) {
    *static_cast<IPicture**>(self)=nullptr;
    SetPictureState(self,nullptr,0);return self;
}
// Symbol: ??1CPictureHolder@@QEAA@XZ
// Retail mfc140u RVA 0x1e8780 (release helper 0x26ccc4).
extern "C" void MS_ABI impl___1CPictureHolder__QEAA_XZ(void* self) {
    auto*& picture=*static_cast<IPicture**>(self);
    if(picture){picture->Release();picture=nullptr;}
    g_pictureHolderStates.erase(self);
}
// Symbol: ?CreateEmpty@CPictureHolder@@QEAAHXZ
// Retail mfc140u RVA 0x1e8790.
extern "C" int MS_ABI impl__CreateEmpty_CPictureHolder__QEAAHXZ(void* self) {
    impl___1CPictureHolder__QEAA_XZ(self);
    PICTDESC desc={};desc.cbSizeofstruct=sizeof(desc);
    desc.picType=PICTYPE_NONE;
    return SUCCEEDED(::OleCreatePictureIndirect(&desc,IID_IPicture,FALSE,static_cast<void**>(self)));
}
// Symbol: ?CreateFromBitmap@CPictureHolder@@QEAAHI@Z
// Retail mfc140u RVA 0x1e87d0: resolve RT_BITMAP before loading.
extern "C" int MS_ABI impl__CreateFromBitmap_CPictureHolder__QEAAHI_Z(void* self, unsigned int bitmapId) {
    const wchar_t* name = MAKEINTRESOURCEW(LOWORD(bitmapId));
    HINSTANCE module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name,RT_BITMAP);
    HBITMAP bitmap = ::LoadBitmapW(module, name);
    return impl__CreateFromBitmap_CPictureHolder__QEAAHPEAUHBITMAP____PEAUHPALETTE____H_Z(self,bitmap,nullptr,TRUE);
}
// Symbol: ?CreateFromBitmap@CPictureHolder@@QEAAHPEAUHBITMAP__@@PEAUHPALETTE__@@H@Z
// Retail mfc140u RVA 0x1e8900.
extern "C" int MS_ABI impl__CreateFromBitmap_CPictureHolder__QEAAHPEAUHBITMAP____PEAUHPALETTE____H_Z(void* self, HBITMAP bitmap, HPALETTE palette, int own) {
    impl___1CPictureHolder__QEAA_XZ(self);
    PICTDESC desc={};desc.cbSizeofstruct=sizeof(desc);
    desc.picType=PICTYPE_BITMAP;desc.bmp.hbitmap=bitmap;desc.bmp.hpal=palette;
    BOOL result=SUCCEEDED(::OleCreatePictureIndirect(&desc,IID_IPicture,own,static_cast<void**>(self)));
    if(result)SetPictureState(self,bitmap,desc.picType);
    return result;
}
// Symbol: ?CreateFromBitmap@CPictureHolder@@QEAAHPEAVCBitmap@@PEAVCPalette@@H@Z
extern "C" int MS_ABI impl__CreateFromBitmap_CPictureHolder__QEAAHPEAVCBitmap__PEAVCPalette__H_Z(void* self, CBitmap* bitmap, CPalette*, int transferOwnership) {
    return impl__CreateFromBitmap_CPictureHolder__QEAAHPEAUHBITMAP____PEAUHPALETTE____H_Z(
        self, bitmap ? static_cast<HBITMAP>(bitmap->GetSafeHandle()) : nullptr, nullptr, transferOwnership);
}
// Symbol: ?CreateFromIcon@CPictureHolder@@QEAAHI@Z
// Retail mfc140u RVA 0x1e89d0: resolve RT_GROUP_ICON, then load with ownership TRUE.
extern "C" int MS_ABI impl__CreateFromIcon_CPictureHolder__QEAAHI_Z(void* self, unsigned int iconId) {
    const wchar_t* name = MAKEINTRESOURCEW(LOWORD(iconId));
    HINSTANCE module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name,RT_GROUP_ICON);
    HICON icon = ::LoadIconW(module, name);
    return impl__CreateFromIcon_CPictureHolder__QEAAHPEAUHICON____H_Z(self,icon,TRUE);
}
// Symbol: ?CreateFromIcon@CPictureHolder@@QEAAHPEAUHICON__@@H@Z
// Retail mfc140u RVA 0x1e8a20.
extern "C" int MS_ABI impl__CreateFromIcon_CPictureHolder__QEAAHPEAUHICON____H_Z(void* self, HICON icon, int own) {
    impl___1CPictureHolder__QEAA_XZ(self);
    PICTDESC desc={};desc.cbSizeofstruct=sizeof(desc);
    desc.picType=PICTYPE_ICON;desc.icon.hicon=icon;
    BOOL result=SUCCEEDED(::OleCreatePictureIndirect(&desc,IID_IPicture,own,static_cast<void**>(self)));
    if(result)SetPictureState(self,icon,desc.picType);
    return result;
}
// Symbol: ?CreateFromMetafile@CPictureHolder@@QEAAHPEAUHMETAFILE__@@HHH@Z
// Retail mfc140u RVA 0x1e8960.
extern "C" int MS_ABI impl__CreateFromMetafile_CPictureHolder__QEAAHPEAUHMETAFILE____HHH_Z(void* self, HMETAFILE metafile, int width, int height, int own) {
    impl___1CPictureHolder__QEAA_XZ(self);
    PICTDESC desc={};desc.cbSizeofstruct=sizeof(desc);
    desc.picType=PICTYPE_METAFILE;desc.wmf.hmeta=metafile;desc.wmf.xExt=width;desc.wmf.yExt=height;
    BOOL result=SUCCEEDED(::OleCreatePictureIndirect(&desc,IID_IPicture,own,static_cast<void**>(self)));
    if(result)SetPictureState(self,metafile,desc.picType,width,height);
    return result;
}
// Symbol: ?SetPictureDispatch@CPictureHolder@@QEAAXPEAUIPictureDisp@@@Z
// Retail mfc140u RVA 0x1e8ac0.
extern "C" void MS_ABI impl__SetPictureDispatch_CPictureHolder__QEAAXPEAUIPictureDisp___Z(void* self, void* dispatch) {
    auto*& picture=*static_cast<IPicture**>(self);
    if(picture)picture->Release();
    IPicture* replacement=nullptr;
    if(dispatch && SUCCEEDED(static_cast<IPictureDisp*>(dispatch)->QueryInterface(IID_IPicture,reinterpret_cast<void**>(&replacement))))picture=replacement;
    else picture=nullptr;
    SetPictureState(self,dispatch,dispatch?4:0);
}
// Symbol: ?GetPictureDispatch@CPictureHolder@@QEAAPEAUIPictureDisp@@XZ
// Retail mfc140u RVA 0x1e8a80.
extern "C" void* MS_ABI impl__GetPictureDispatch_CPictureHolder__QEAAPEAUIPictureDisp__XZ(void* self) {
    // afxctl.h: CPictureHolder contains only IPicture* m_pPict at +0.
    IPicture* picture=*static_cast<IPicture**>(self);
    IPictureDisp* dispatch=nullptr;
    if(picture)picture->QueryInterface(IID_IPictureDisp,reinterpret_cast<void**>(&dispatch));
    return dispatch;
}
// Symbol: ?GetType@CPictureHolder@@QEAAFXZ
// Retail mfc140u RVA 0x1e8c00.
extern "C" short MS_ABI impl__GetType_CPictureHolder__QEAAFXZ(void* self) {
    short type=-1;
    IPicture* picture=*static_cast<IPicture**>(self);
    if(picture)picture->get_Type(&type);
    return type;
}
// Symbol: ?Render@CPictureHolder@@QEAAXPEAVCDC@@AEBVCRect@@1@Z
extern "C" void MS_ABI impl__Render_CPictureHolder__QEAAXPEAVCDC__AEBVCRect__1_Z(void* self, CDC* dc, const CRect* dest, const CRect* source) {
    if (!dc || !dc->GetSafeHdc() || !dest) return;
    PictureHolderState& state = g_pictureHolderStates[self];
    if (state.type == 3 && state.picture) {
        ::DrawIconEx(dc->GetSafeHdc(), dest->left, dest->top, static_cast<HICON>(state.picture),
                     dest->Width(), dest->Height(), 0, nullptr, DI_NORMAL);
        return;
    }
    if (state.type == 1 && state.picture) {
        HDC memDC = ::CreateCompatibleDC(dc->GetSafeHdc());
        HGDIOBJ oldBitmap = memDC ? ::SelectObject(memDC, static_cast<HBITMAP>(state.picture)) : nullptr;
        int srcWidth = source ? source->Width() : dest->Width();
        int srcHeight = source ? source->Height() : dest->Height();
        int srcLeft = source ? source->left : 0;
        int srcTop = source ? source->top : 0;
        if (memDC) {
            ::StretchBlt(dc->GetSafeHdc(), dest->left, dest->top, dest->Width(), dest->Height(),
                         memDC, srcLeft, srcTop, srcWidth, srcHeight, SRCCOPY);
            if (oldBitmap) ::SelectObject(memDC, oldBitmap);
            ::DeleteDC(memDC);
        }
        return;
    }
    ::Rectangle(dc->GetSafeHdc(), dest->left, dest->top, dest->right, dest->bottom);
}
// Symbol: ?GetDisplayString@CPictureHolder@@QEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__GetDisplayString_CPictureHolder__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void* self, CString* value) {
    if (!value) return FALSE;
    PictureHolderState& state = g_pictureHolderStates[self];
    switch (state.type) {
    case 1: *value = L"Bitmap"; break;
    case 2: *value = L"Metafile"; break;
    case 3: *value = L"Icon"; break;
    default: *value = state.picture ? L"Picture" : L"Empty"; break;
    }
    return TRUE;
}
