#pragma once
#include "detail/DlgcommonSupport.h"

namespace openmfc::detail::button {

void SetBitmaps(CMFCButton& button, HBITMAP image, BOOL destroy, HBITMAP hot,
                BOOL mapColors, BOOL checked, HBITMAP disabled);
void SetIcons(CMFCButton& button, HICON image, BOOL destroy, HICON hot,
              BOOL checked, HICON disabled, BOOL alphaBlend);
void SetResources(CMFCButton& button, UINT image, UINT hot, BOOL checked, UINT disabled);
void DestroyToolTip(CMFCButton& button);
void Refresh(const CMFCButton& button);
CString Caption(const CMFCButton& button);

} // namespace openmfc::detail::button
