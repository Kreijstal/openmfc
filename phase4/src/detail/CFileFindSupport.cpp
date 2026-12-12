#include "CFileFindSupport.h"
static_assert(offsetof(CFileFind,m_pFoundInfo)==8 && offsetof(CFileFind,m_hContext)==24, "retail finder state");
