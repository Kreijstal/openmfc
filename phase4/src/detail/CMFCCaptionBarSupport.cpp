#include "CMFCCaptionBarSupport.h"

static_assert(sizeof(CMFCCaptionBar) == 0x6b8, "native caption bar size");
static_assert(offsetof(CMFCCaptionBar, m_clrBarText) == 0x3f8);
static_assert(offsetof(CMFCCaptionBar, m_bIsMessageBarMode) == 0x404);
static_assert(offsetof(CMFCCaptionBar, m_pToolTip) == 0x408);
static_assert(offsetof(CMFCCaptionBar, m_hIcon) == 0x410);
static_assert(offsetof(CMFCCaptionBar, m_Bitmap) == 0x418);
static_assert(offsetof(CMFCCaptionBar, m_bStretchImage) == 0x5b0);
static_assert(offsetof(CMFCCaptionBar, m_rectImage) == 0x5b8);
static_assert(offsetof(CMFCCaptionBar, m_hFont) == 0x5d8);
static_assert(offsetof(CMFCCaptionBar, m_arTextParts) == 0x5e8);
static_assert(offsetof(CMFCCaptionBar, m_textAlignment) == 0x610);
static_assert(offsetof(CMFCCaptionBar, m_rectDrawText) == 0x624);
static_assert(offsetof(CMFCCaptionBar, m_strBtnText) == 0x638);
static_assert(offsetof(CMFCCaptionBar, m_uiBtnID) == 0x650);
static_assert(offsetof(CMFCCaptionBar, m_rectButton) == 0x658);
static_assert(offsetof(CMFCCaptionBar, m_bBtnHasDropDownArrow) == 0x67c);
static_assert(offsetof(CMFCCaptionBar, m_nMargin) == 0x688);
static_assert(offsetof(CMFCCaptionBar, m_nCurrentHeight) == 0x694);
static_assert(offsetof(CMFCCaptionBar, m_rectClose) == 0x6a4);
