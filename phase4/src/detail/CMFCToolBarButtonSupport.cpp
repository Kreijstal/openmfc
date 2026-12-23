#include "CMFCToolBarButtonSupport.h"

namespace openmfc { namespace detail { namespace cmfctoolbarbutton {
void tbb_Serialize(CMFCToolBarButton* b, CArchive* par) {
    CArchive& ar = *par;
    if (ar.IsStoring()) {
        ar << b->m_nID;
        ar << b->m_nStyle;
        ar << (int)b->GetImage();          // active image (user->iUserImage else iImage)
        ar << b->m_strText;
        ar << (UINT)b->m_bUserButton;
        ar << (UINT)0;                      // reserved DWORD, always 0 for base button
        ar << (UINT)b->m_bText;
        ar << (UINT)b->m_bImage;
        ar << (UINT)b->m_bVisible;
    } else {
        int img; UINT u, reserved;
        ar >> b->m_nID;
        ar >> b->m_nStyle;
        ar >> img;
        ar >> b->m_strText;
        ar >> u; b->m_bUserButton = u;
        ar >> reserved;
        ar >> u; b->m_bText = u;
        ar >> u; b->m_bImage = u;
        ar >> u; b->m_bVisible = u;
        const BOOL image = b->m_bImage, label = b->m_bText;
        b->SetImage(img);
        b->m_bImage = image;
        b->m_bText = label;
    }
}
void tbb_CopyFrom(CMFCToolBarButton* d, const CMFCToolBarButton* s) {
    d->m_nID = s->m_nID;
    d->m_nStyle = s->m_nStyle;
    d->m_dwdItemData = s->m_dwdItemData;
    d->m_strText = s->m_strText;
    d->m_strTextCustom = s->m_strTextCustom;
    d->m_bUserButton = s->m_bUserButton;
    d->m_bText = s->m_bText;
    d->m_bImage = s->m_bImage;
    d->m_bWrap = s->m_bWrap;
    d->m_bWholeText = s->m_bWholeText;
    d->m_bTextBelow = s->m_bTextBelow;
    d->m_bDragFromCollection = s->m_bDragFromCollection;
    d->m_iImage = s->m_iImage;
    d->m_iUserImage = s->m_iUserImage;
    d->m_bLocked = s->m_bLocked;
    d->m_bIsHidden = s->m_bIsHidden;
    d->m_bDisableFill = s->m_bDisableFill;
    d->m_bExtraSize = s->m_bExtraSize;
    d->m_bHorz = s->m_bHorz;
    d->m_bVisible = s->m_bVisible;
}
} } }
