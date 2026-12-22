#pragma once
#include "openmfc/afxole.h"

// Shared entry points for the dialogs, rich edit views and the exported methods.
extern "C" int AFXAPI impl__CreateFromFile_COleClientItem__QEAAHPEB_WAEBU_GUID__W4tagOLERENDER__GPEAUtagFORMATETC___Z(
    COleClientItem*, LPCWSTR, REFCLSID, OLERENDER, CLIPFORMAT, FORMATETC*);
extern "C" int AFXAPI impl__CreateLinkFromFile_COleClientItem__QEAAHPEB_WW4tagOLERENDER__GPEAUtagFORMATETC___Z(
    COleClientItem*, LPCWSTR, OLERENDER, CLIPFORMAT, FORMATETC*);
extern "C" int AFXAPI impl__CreateLinkFromData_COleClientItem__QEAAHPEAVCOleDataObject__W4tagOLERENDER__GPEAUtagFORMATETC___Z(
    COleClientItem*, COleDataObject*, OLERENDER, CLIPFORMAT, FORMATETC*);
extern "C" int AFXAPI impl__CreateStaticFromData_COleClientItem__QEAAHPEAVCOleDataObject__W4tagOLERENDER__GPEAUtagFORMATETC___Z(
    COleClientItem*, COleDataObject*, OLERENDER, CLIPFORMAT, FORMATETC*);
