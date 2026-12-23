#pragma once
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afx.h"
#include <windows.h>

#ifndef MS_ABI
#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif
#endif

// A file that replaces an existing one only when it is complete. Documents are
// saved with it, so that a failure leaves the old contents.
class CMirrorFile : public CFile {
public:
    BOOL Open(const wchar_t* path, UINT flags, CFileException* error = nullptr) override;
    void Close() override;
    void Abort() override;

protected:
    CString m_strMirrorName;
};
static_assert(sizeof(CMirrorFile) == 0x30);
