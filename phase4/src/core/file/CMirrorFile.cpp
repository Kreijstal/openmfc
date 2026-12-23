// CMirrorFile: exported entry points.
#include "detail/CMirrorFileSupport.h"

// Symbol: ?Open@CMirrorFile@@UEAAHPEB_WIPEAVCFileException@@@Z
extern "C" int MS_ABI impl__Open_CMirrorFile__UEAAHPEB_WIPEAVCFileException___Z(
    CMirrorFile* file, const wchar_t* path, UINT flags, CFileException* error) {
    return file ? file->CMirrorFile::Open(path, flags, error) : FALSE;
}
// Symbol: ?Close@CMirrorFile@@UEAAXXZ
extern "C" void MS_ABI impl__Close_CMirrorFile__UEAAXXZ(CMirrorFile* file) {
    if (file) file->CMirrorFile::Close();
}
// Symbol: ?Abort@CMirrorFile@@UEAAXXZ
extern "C" void MS_ABI impl__Abort_CMirrorFile__UEAAXXZ(CMirrorFile* file) {
    if (file) file->CMirrorFile::Abort();
}
