#pragma once
// The data of CDialogEx as in afxdialogex.h. The class in openmfc/afxwin.h only reserves
// the space for it.
#include "openmfc/afxwin.h"
#include <new>

extern "C" void* MS_ABI impl___0CDialogImpl__IEAA_AEAVCWnd___Z(void* pThis, void* pWnd);   // core/dialog/CDialogImpl.cpp
extern "C" void MS_ABI impl___1CDialogImpl__MEAA_XZ(void* pThis);                              // likewise

namespace openmfc::detail {

struct DialogExMembers {
    HBITMAP m_hBkgrBitmap;
    SIZE m_sizeBkgrBitmap;
    CBrush m_brBkgr;
    int m_BkgrLocation;
    struct {                     // CDialogImpl
        void** table;
        CWnd* dialog;
    } m_Impl;
    BOOL m_bAutoDestroyBmp;
};

inline DialogExMembers& MembersOf(CDialogEx* dialog) {
    struct Access : CDialogEx {
        using CDialogEx::m_clrBackground;        // the first word of the space
        using CDialogEx::_dialogex_padding;      // the rest of it
    };
    static_assert(sizeof(CDialogEx) - sizeof(CDialog) == sizeof(DialogExMembers), "space for the members");
    return reinterpret_cast<DialogExMembers&>(static_cast<Access*>(dialog)->m_clrBackground);
}

// Every constructor calls this before CommonConstruct.
inline void ConstructMembers(CDialogEx* dialog) {
    auto& members = MembersOf(dialog);
    new (&members) DialogExMembers{};
    impl___0CDialogImpl__IEAA_AEAVCWnd___Z(&members.m_Impl, dialog);
}

// For the destructors of the dialogs in this library. The compiler of the program
// generates the same for its own classes.
inline void DestroyMembers(CDialogEx* dialog) {
    auto& members = MembersOf(dialog);
    impl___1CDialogImpl__MEAA_XZ(&members.m_Impl);
    members.m_brBkgr.~CBrush();
}

} // namespace openmfc::detail
