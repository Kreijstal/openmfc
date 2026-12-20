#pragma once
#include "openmfc/afxmfc.h"

namespace openmfc::detail::cmfctoolbarbutton {
void tbb_Serialize(CMFCToolBarButton* button, CArchive* archive);
void tbb_CopyFrom(CMFCToolBarButton* button, const CMFCToolBarButton* source);
}
