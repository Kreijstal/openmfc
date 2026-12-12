// CMFCControlRenderer — OpenMFC implementation.
// Sources: collections_strings.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CollectionsStringsSupport.h"

#include "detail/RetailVisualVtables.h"
extern "C" int MS_ABI impl__LoadStr_CMFCToolBarImages__QEAAHPEB_WPEAUHINSTANCE____H_Z(CMFCToolBarImages*,const wchar_t*,HINSTANCE,int);
extern "C" void MS_ABI impl__Clear_CMFCToolBarImages__QEAAXXZ(CMFCToolBarImages*);
extern "C" int MS_ABI impl__Mirror_CMFCToolBarImages__QEAAHXZ(CMFCToolBarImages*);
extern "C" int MS_ABI impl__MirrorVert_CMFCToolBarImages__QEAAHXZ(CMFCToolBarImages*);
extern "C" int MS_ABI impl__SmoothResize_CMFCToolBarImages__QEAAHN_Z(CMFCToolBarImages*,double);
extern "C" void MS_ABI impl__OnSysColorChange_CMFCToolBarImages__QEAAXXZ(CMFCToolBarImages*);
extern "C" int MS_ABI impl__DrawEx_CMFCToolBarImages__QEAAHPEAVCDC__VCRect__HW4ImageAlignHorz_1_W4ImageAlignVert_1_1E_Z(CMFCToolBarImages*,CDC*,CRect,int,int,int,CRect,BYTE);
template<class F> static F RendererSlot(void* p, unsigned n) { return reinterpret_cast<F>((*static_cast<void***>(p))[n]); }

// Symbol: ??0CMFCControlRenderer@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCControlRenderer__QEAA_XZ(void* self) { return new (self) CMFCControlRenderer(); }
// Symbol: ??1CMFCControlRenderer@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCControlRenderer__UEAA_XZ(CMFCControlRenderer* self) { if (self) self->CMFCControlRenderer::~CMFCControlRenderer(); }
// Symbol: ?Create@CMFCControlRenderer@@UEAAHAEBVCMFCControlRendererInfo@@H@Z
extern "C" int MS_ABI impl__Create_CMFCControlRenderer__UEAAHAEBVCMFCControlRendererInfo__H_Z(CMFCControlRenderer* self, const CMFCControlRendererInfo* info, int flip) { return self && info ? self->CMFCControlRenderer::Create(*info, flip) : FALSE; }
// Symbol: ?CleanUp@CMFCControlRenderer@@UEAAXXZ
extern "C" void MS_ABI impl__CleanUp_CMFCControlRenderer__UEAAXXZ(CMFCControlRenderer* self) { if (self) self->CMFCControlRenderer::CleanUp(); }
// Symbol: ?Mirror@CMFCControlRenderer@@UEAAXXZ
extern "C" void MS_ABI impl__Mirror_CMFCControlRenderer__UEAAXXZ(CMFCControlRenderer* self) { if (self) self->CMFCControlRenderer::Mirror(); }
// Symbol: ?OnSysColorChange@CMFCControlRenderer@@UEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CMFCControlRenderer__UEAAXXZ(CMFCControlRenderer* self) { if (self) self->CMFCControlRenderer::OnSysColorChange(); }
// Symbol: ?SmoothResize@CMFCControlRenderer@@QEAAHN@Z
extern "C" int MS_ABI impl__SmoothResize_CMFCControlRenderer__QEAAHN_Z(CMFCControlRenderer* self, double scale) { return self ? self->SmoothResize(scale) : FALSE; }
// Symbol: ?Draw@CMFCControlRenderer@@UEAAXPEAVCDC@@VCRect@@IE@Z
extern "C" void MS_ABI impl__Draw_CMFCControlRenderer__UEAAXPEAVCDC__VCRect__IE_Z(CMFCControlRenderer* self, CDC* dc, CRect rect, unsigned int index, unsigned char alpha) { if (self) self->CMFCControlRenderer::Draw(dc, rect, index, alpha); }
// Symbol: ?DrawFrame@CMFCControlRenderer@@UEAAXPEAVCDC@@VCRect@@IE@Z
extern "C" void MS_ABI impl__DrawFrame_CMFCControlRenderer__UEAAXPEAVCDC__VCRect__IE_Z(CMFCControlRenderer* self, CDC* dc, CRect rect, unsigned int index, unsigned char alpha) { if (self) self->CMFCControlRenderer::DrawFrame(dc, rect, index, alpha); }
// Symbol: ?FillInterior@CMFCControlRenderer@@UEAAXPEAVCDC@@VCRect@@IE@Z
extern "C" void MS_ABI impl__FillInterior_CMFCControlRenderer__UEAAXPEAVCDC__VCRect__IE_Z(CMFCControlRenderer* self, CDC* dc, CRect rect, unsigned int index, unsigned char alpha) { if (self) self->CMFCControlRenderer::FillInterior(dc, rect, index, alpha); }
// Symbol: ?FillInterior@CMFCControlRenderer@@UEAAXPEAVCDC@@VCRect@@W4ImageAlignHorz@CMFCToolBarImages@@W4ImageAlignVert@5@IE@Z
extern "C" void MS_ABI impl__FillInterior_CMFCControlRenderer__UEAAXPEAVCDC__VCRect__W4ImageAlignHorz_CMFCToolBarImages__W4ImageAlignVert_5_IE_Z(CMFCControlRenderer* self, CDC* dc, CRect rect, int horz, int vert, unsigned int index, unsigned char alpha) { if (self) self->CMFCControlRenderer::FillInterior(dc, rect, horz, vert, index, alpha); }
// Retail 0x320c0 / 0x32150. Member constructors/destructors own their state.
CMFCControlRenderer::CMFCControlRenderer() : m_bMirror(FALSE), m_bIsScaled(FALSE) {
    InstallVisualVtable(this, g_retailVft_CMFCControlRenderer);
}
CMFCControlRenderer::~CMFCControlRenderer() {
    InstallVisualVtable(this, g_retailVft_CMFCControlRenderer);
    CMFCControlRenderer::CleanUp();
}
BOOL CMFCControlRenderer::Create(const CMFCControlRendererInfo& info, BOOL flip) {
    // Retail RVA 0x32190. Resource load failure does not change the TRUE return.
    RendererSlot<void (MS_ABI*)(CMFCControlRenderer*)>(this,12)(this);
    m_Params = info;
    if (!m_Params.GetResourceID()) return TRUE;
    m_Bitmap.m_sizeImage = CSize(m_Params.m_rectImage.Width(), m_Params.m_rectImage.Height());
    m_Bitmap.m_bAutoCheckPremlt = m_Params.m_bPreMultiplyCheck;
    m_Bitmap.m_bMapTo3DColors = FALSE;
    impl__LoadStr_CMFCToolBarImages__QEAAHPEB_WPEAUHINSTANCE____H_Z(&m_Bitmap,m_Params.GetResourceID(),nullptr,FALSE);
    if (flip) impl__MirrorVert_CMFCToolBarImages__QEAAHXZ(&m_Bitmap);
    if (m_Params.m_clrTransparent != 0xff000000)
        m_Bitmap.m_clrTransparent = m_Params.m_clrTransparent;
    BITMAP bm = {};
    if (CMFCToolBarImages::m_bIsRTL && m_Bitmap.m_hbmImageWell &&
        m_Params.m_clrTransparent == 0xff000000 &&
        ::GetObjectW(m_Bitmap.m_hbmImageWell,sizeof(bm),&bm) && bm.bmBitsPixel == 32)
        RendererSlot<void (MS_ABI*)(CMFCControlRenderer*)>(this,11)(this);
    CRect& sides=m_Params.m_rectSides;
    const CRect& corners=m_Params.m_rectCorners;
    if (sides.left==0 && sides.top==0 && sides.right==0 && sides.bottom==0) sides=corners;
    CRect& interior=m_Params.m_rectInter;
    if (interior.left==0 && interior.top==0 && interior.right==0 && interior.bottom==0) {
        interior=CRect(corners.left,corners.top,m_Params.m_rectImage.Width()-corners.right,
                        m_Params.m_rectImage.Height()-corners.bottom);
    }
    if (flip) {
        LONG tmp=m_Params.m_rectCorners.top; m_Params.m_rectCorners.top=m_Params.m_rectCorners.bottom; m_Params.m_rectCorners.bottom=tmp;
        tmp=sides.top; sides.top=sides.bottom; sides.bottom=tmp;
        const LONG height=m_Params.m_rectImage.Height();
        tmp=interior.top; interior.top=height-interior.bottom; interior.bottom=height-tmp;
    }
    return TRUE;
}
void CMFCControlRenderer::CleanUp() {
    // Retail RVA 0x323f0 preserves m_bIsScaled.
    impl__Clear_CMFCToolBarImages__QEAAXXZ(&m_Bitmap);
    m_Bitmap.m_clrTransparent=(COLORREF)-1;
    m_Params=CMFCControlRendererInfo();
    m_bMirror=FALSE;
}
void CMFCControlRenderer::Draw(CDC* dc, CRect rect, UINT index, BYTE alpha) {
    // Retail RVA 0x32480: both operations dispatch virtually.
    const CRect& s=m_Params.m_rectSides;
    CRect interior(rect.left+s.left,rect.top+s.top,rect.right-s.right,rect.bottom-s.bottom);
    RendererSlot<void (MS_ABI*)(CMFCControlRenderer*,CDC*,CRect,UINT,BYTE)>(this,9)(this,dc,interior,index,alpha);
    RendererSlot<void (MS_ABI*)(CMFCControlRenderer*,CDC*,CRect,UINT,BYTE)>(this,7)(this,dc,rect,index,alpha);
}
void CMFCControlRenderer::DrawFrame(CDC* dc, CRect rect, UINT index, BYTE alpha) {
    // Retail RVA 0x32520: four sides stretch along their long axis; corners
    // retain their natural size and align to the destination's four corners.
    CRect image=m_Params.m_rectImage;
    if (m_Bitmap.m_iCount==1) { image.OffsetRect(0,index*image.Height()); index=0; }
    const CRect& c=m_Params.m_rectCorners;
    const CRect& s=m_Params.m_rectSides;
    const LONG x1=rect.left+c.left,x2=rect.right-c.right;
    const LONG y1=rect.top+c.top,y2=rect.bottom-c.bottom;
    if (x2<=x1 && y2<=y1) return;
    auto draw=[&](CRect bounds, CRect source, int h, int v) {
        impl__DrawEx_CMFCToolBarImages__QEAAHPEAVCDC__VCRect__HW4ImageAlignHorz_1_W4ImageAlignVert_1_1E_Z(
            &m_Bitmap,dc,bounds,index,h,v,source,alpha);
    };
    if (y2>y1) {
        if (s.left>0) {
            LONG x=m_bMirror?image.right-s.left:image.left;
            draw(CRect(rect.left,y1,rect.left+s.left,y2),CRect(x,image.top+c.top,x+s.left,image.bottom-c.bottom),0,3);
        }
        if (s.right>0) {
            LONG x=m_bMirror?image.left:image.right-s.right;
            draw(CRect(rect.right-s.right,y1,rect.right,y2),CRect(x,image.top+c.top,x+s.right,image.bottom-c.bottom),2,3);
        }
    }
    if (x2>x1) {
        LONG left=image.left+(m_bMirror?c.right:c.left),right=image.right-(m_bMirror?c.left:c.right);
        if (s.top>0) draw(CRect(x1,rect.top,x2,rect.top+s.top),CRect(left,image.top,right,image.top+s.top),3,0);
        if (s.bottom>0) draw(CRect(x1,rect.bottom-s.bottom,x2,rect.bottom),CRect(left,image.bottom-s.bottom,right,image.bottom),3,2);
    }
    if (c.left>0 && c.top>0) {
        LONG x=m_bMirror?image.right-c.left:image.left;
        draw(rect,CRect(x,image.top,x+c.left,image.top+c.top),0,0);
    }
    if (c.right>0 && c.top>0) {
        LONG x=m_bMirror?image.left:image.right-c.right;
        draw(rect,CRect(x,image.top,x+c.right,image.top+c.top),2,0);
    }
    if (c.left>0 && c.bottom>0) {
        LONG x=m_bMirror?image.right-c.left:image.left;
        draw(rect,CRect(x,image.bottom-c.bottom,x+c.left,image.bottom),0,2);
    }
    if (c.right>0 && c.bottom>0) {
        LONG x=m_bMirror?image.left:image.right-c.right;
        draw(rect,CRect(x,image.bottom-c.bottom,x+c.right,image.bottom),2,2);
    }
}
void CMFCControlRenderer::FillInterior(CDC* dc, CRect rect, UINT index, BYTE alpha) {
    // Retail RVA 0x32b90.
    RendererSlot<void (MS_ABI*)(CMFCControlRenderer*,CDC*,CRect,int,int,UINT,BYTE)>(this,8)(this,dc,rect,3,3,index,alpha);
}
void CMFCControlRenderer::FillInterior(CDC* dc, CRect rect, int horz, int vert, UINT index, BYTE alpha) {
    // Retail RVA 0x32a60.
    CRect source=m_Params.m_rectInter;
    if (source.IsRectEmpty()) return;
    if (m_bMirror) {
        LONG left=source.left; source.left=m_Params.m_rectImage.Width()-source.right;
        source.right=m_Params.m_rectImage.Width()-left;
    }
    source.OffsetRect(m_Params.m_rectImage.left,m_Params.m_rectImage.top);
    if (m_Bitmap.m_iCount==1) { source.OffsetRect(0,index*m_Params.m_rectImage.Height()); index=0; }
    impl__DrawEx_CMFCToolBarImages__QEAAHPEAVCDC__VCRect__HW4ImageAlignHorz_1_W4ImageAlignVert_1_1E_Z(
        &m_Bitmap,dc,rect,index,horz,vert,source,alpha);
}
void CMFCControlRenderer::Mirror() {
    // Retail RVA 0x323c0.
    if (impl__Mirror_CMFCToolBarImages__QEAAHXZ(&m_Bitmap)) m_bMirror=!m_bMirror;
}
void CMFCControlRenderer::OnSysColorChange() {
    // Retail RVA 0x32be0.
    if (m_Bitmap.m_hbmImageWell) impl__OnSysColorChange_CMFCToolBarImages__QEAAXXZ(&m_Bitmap);
}
BOOL CMFCControlRenderer::SmoothResize(double scale) {
    // Retail RVA 0x32c00.
    if (!(scale>1.0) || !impl__SmoothResize_CMFCToolBarImages__QEAAHN_Z(&m_Bitmap,scale)) return FALSE;
    auto resize=[&](CRect& r) {
        const int width=r.Width(),height=r.Height();
        r.left=static_cast<int>(r.left*scale+0.5); r.top=static_cast<int>(r.top*scale+0.5);
        r.right=r.left+static_cast<int>(width*scale+0.5); r.bottom=r.top+static_cast<int>(height*scale+0.5);
    };
    resize(m_Params.m_rectImage); resize(m_Params.m_rectInter);
    m_bIsScaled=TRUE;
    return TRUE;
}
