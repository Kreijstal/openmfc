#pragma once
#include "openmfc/afxmfc.h"
#ifndef MS_ABI
#ifdef __GNUC__
#define MS_ABI __attribute__((ms_abi))
#else
#define MS_ABI
#endif
#endif
namespace openmfc::detail::cribboncategoryscroll {
using S_Cribboncategoryscroll=CRibbonCategoryScroll;
}
using namespace openmfc::detail::cribboncategoryscroll;
