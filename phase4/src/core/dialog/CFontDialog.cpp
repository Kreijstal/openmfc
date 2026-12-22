// CFontDialog — OpenMFC implementation.
// Sources: dlgcommon.cpp, frame_font_exports.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DlgcommonSupport.h"
#include "detail/FrameFontExportsSupport.h"

// Export wrappers (placement-new the C++ ctors above; matches .def aliases).
// Symbol: ??0CFontDialog@@QEAA@PEAUtagLOGFONTW@@KPEAVCDC@@PEAVCWnd@@@Z
// Ordinal: 497
// Ctor taking LOGFONTW*
extern "C" CFontDialog* MS_ABI impl___0CFontDialog__QEAA_PEAUtagLOGFONTW__KPEAVCDC__PEAVCWnd___Z(
    CFontDialog* pThis, LOGFONTW* lpLogFont, unsigned long dwFlags, CDC* pdcPrinter, CWnd* pParentWnd) {
    return new(pThis) CFontDialog(lpLogFont, dwFlags, pdcPrinter, pParentWnd);
}
// Symbol: ??0CFontDialog@@QEAA@AEBU_charformatw@@KPEAVCDC@@PEAVCWnd@@@Z
// Ordinal: 496
// Ctor taking const CHARFORMATW&
extern "C" CFontDialog* MS_ABI impl___0CFontDialog__QEAA_AEBU_charformatw__KPEAVCDC__PEAVCWnd___Z(
    CFontDialog* pThis, const CHARFORMATW& cf, unsigned long dwFlags, CDC* pdcPrinter, CWnd* pParentWnd) {
    return new(pThis) CFontDialog(cf, dwFlags, pdcPrinter, pParentWnd);
}
extern "C" UINT_PTR CALLBACK impl__AfxCommDlgProc__YA_KPEAUHWND____I_K_J_Z(HWND, UINT, WPARAM, LPARAM);
extern "C" HWND MS_ABI impl__PreModal_CDialog__IEAAPEAUHWND____XZ(CDialog*);
extern "C" void MS_ABI impl__PostModal_CDialog__IEAAXXZ(CDialog*);
extern "C" BOOL MS_ABI impl__AfxHelpEnabled__YAHXZ();
void CFontDialog::Initialize(LOGFONTW* initial, DWORD flags, CDC* printer, CWnd* parent) {
    m_pParentWnd = parent;
    m_nIDHelp = 0x7006;   // AFX_IDD_FONT
    m_cf.lStructSize = sizeof(m_cf);
    m_cf.Flags = flags | CF_ENABLEHOOK;
    if (impl__AfxHelpEnabled__YAHXZ()) m_cf.Flags |= CF_SHOWHELP;
    m_cf.lpfnHook = impl__AfxCommDlgProc__YA_KPEAUHWND____I_K_J_Z;
    m_cf.lpszStyle = m_szStyleName;
    m_cf.lpLogFont = initial ? initial : &m_lf;   // the choice goes to the font of the caller
    if (initial) m_cf.Flags |= CF_INITTOLOGFONTSTRUCT;
    if (printer) {
        m_cf.hDC = printer->m_hDC;
        m_cf.Flags |= CF_PRINTERFONTS;
    }
}
CFontDialog::CFontDialog(LOGFONTW* lpLogFont, unsigned long dwFlags, CDC* pdcPrinter, CWnd* pParentWnd)
    : m_cf{}, m_lf{}, m_szStyleName{} {
    if (lpLogFont) m_lf = *lpLogFont;
    Initialize(lpLogFont, dwFlags, pdcPrinter, pParentWnd);
}
CFontDialog::CFontDialog(const CHARFORMATW& format, unsigned long dwFlags, CDC* pdcPrinter, CWnd* pParentWnd)
    : m_cf{}, m_lf{}, m_szStyleName{} {
    const DWORD known = FillInLogFont(format);
    Initialize(&m_lf, dwFlags | known, pdcPrinter, pParentWnd);
    if (format.dwMask & CFM_COLOR) m_cf.rgbColors = format.crTextColor;
}
intptr_t CFontDialog::DoModal() {
    m_cf.hwndOwner = impl__PreModal_CDialog__IEAAPEAUHWND____XZ(this);
    const BOOL chosen = ::ChooseFontW(&m_cf);
    impl__PostModal_CDialog__IEAAXXZ(this);
    if (!chosen) return IDCANCEL;
    m_lf = *m_cf.lpLogFont;
    return IDOK;
}
void CFontDialog::GetCurrentFont(LOGFONTW* lpLogFont) {
    if (!lpLogFont) AfxThrowInvalidArgException();
    // While the dialog is open its controls hold the font.
    if (m_hWnd) ::SendMessageW(m_hWnd, WM_CHOOSEFONT_GETLOGFONT, 0, reinterpret_cast<LPARAM>(lpLogFont));
    else *lpLogFont = m_lf;
}
CString CFontDialog::GetFaceName() const { return CString(m_cf.lpLogFont->lfFaceName); }
CString CFontDialog::GetStyleName() const { return CString(m_cf.lpszStyle); }
int CFontDialog::GetSize() const { return m_cf.iPointSize; }   // in tenths of a point
unsigned long CFontDialog::GetColor() const { return m_cf.rgbColors; }
int CFontDialog::GetWeight() const { return static_cast<int>(m_cf.lpLogFont->lfWeight); }
int CFontDialog::IsStrikeOut() const { return m_cf.lpLogFont->lfStrikeOut; }
int CFontDialog::IsUnderline() const { return m_cf.lpLogFont->lfUnderline; }
int CFontDialog::IsBold() const { return m_cf.lpLogFont->lfWeight == FW_BOLD; }
int CFontDialog::IsItalic() const { return m_cf.lpLogFont->lfItalic; }

// Returns the CF_ flags of what the format leaves open.
DWORD CFontDialog::FillInLogFont(const CHARFORMATW& format) {
    DWORD flags = 0;
    if (format.dwMask & CFM_SIZE) {
        CWindowDC screen(nullptr);
        m_lf.lfHeight = -::MulDiv(format.yHeight, ::GetDeviceCaps(screen.m_hDC, LOGPIXELSY), 1440);   // twips
    } else {
        m_lf.lfHeight = 0;
    }
    m_lf.lfWidth = m_lf.lfEscapement = m_lf.lfOrientation = 0;
    if ((format.dwMask & (CFM_ITALIC | CFM_BOLD)) == (CFM_ITALIC | CFM_BOLD)) {
        m_lf.lfWeight = (format.dwEffects & CFE_BOLD) ? FW_BOLD : FW_NORMAL;
        m_lf.lfItalic = static_cast<BYTE>((format.dwEffects & CFE_ITALIC) != 0);
    } else {
        flags |= CF_NOSTYLESEL;
        m_lf.lfWeight = FW_DONTCARE;
        m_lf.lfItalic = FALSE;
    }
    if ((format.dwMask & (CFM_UNDERLINE | CFM_STRIKEOUT | CFM_COLOR)) == (CFM_UNDERLINE | CFM_STRIKEOUT | CFM_COLOR)) {
        flags |= CF_EFFECTS;
        m_lf.lfUnderline = static_cast<BYTE>((format.dwEffects & CFE_UNDERLINE) != 0);
        m_lf.lfStrikeOut = static_cast<BYTE>((format.dwEffects & CFE_STRIKEOUT) != 0);
    } else {
        m_lf.lfUnderline = m_lf.lfStrikeOut = FALSE;
    }
    if (format.dwMask & CFM_CHARSET) m_lf.lfCharSet = format.bCharSet;
    else flags |= CF_NOSCRIPTSEL;
    m_lf.lfOutPrecision = OUT_DEFAULT_PRECIS;
    m_lf.lfClipPrecision = CLIP_DEFAULT_PRECIS;
    m_lf.lfQuality = DEFAULT_QUALITY;
    if (format.dwMask & CFM_FACE) {
        m_lf.lfPitchAndFamily = format.bPitchAndFamily;
        lstrcpynW(m_lf.lfFaceName, format.szFaceName, LF_FACESIZE);
    } else {
        m_lf.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
        m_lf.lfFaceName[0] = 0;
    }
    return flags;
}

// The caller has set cbSize. Only what the user could choose is filled in.
void CFontDialog::GetCharFormat(CHARFORMATW& format) const {
    format.dwEffects = 0;
    format.dwMask = 0;
    if (!(m_cf.Flags & CF_NOSTYLESEL)) {
        format.dwMask |= CFM_BOLD | CFM_ITALIC;
        if (IsBold()) format.dwEffects |= CFE_BOLD;
        if (IsItalic()) format.dwEffects |= CFE_ITALIC;
    }
    if (!(m_cf.Flags & CF_NOSIZESEL)) {
        format.dwMask |= CFM_SIZE;
        format.yHeight = GetSize() * 2;   // twips
    }
    if (!(m_cf.Flags & CF_NOFACESEL)) {
        format.dwMask |= CFM_FACE;
        format.bPitchAndFamily = m_cf.lpLogFont->lfPitchAndFamily;
        lstrcpynW(format.szFaceName, m_cf.lpLogFont->lfFaceName, LF_FACESIZE);
    }
    if (m_cf.Flags & CF_EFFECTS) {
        format.dwMask |= CFM_UNDERLINE | CFM_STRIKEOUT | CFM_COLOR;
        if (IsUnderline()) format.dwEffects |= CFE_UNDERLINE;
        if (IsStrikeOut()) format.dwEffects |= CFE_STRIKEOUT;
        format.crTextColor = GetColor();
    }
    if (!(m_cf.Flags & CF_NOSCRIPTSEL)) {
        format.bCharSet = m_cf.lpLogFont->lfCharSet;
        format.dwMask |= CFM_CHARSET;
    }
    format.yOffset = 0;
}
// Symbol: ?FillInLogFont@CFontDialog@@QEAAKAEBU_charformatw@@@Z
extern "C" DWORD MS_ABI impl__FillInLogFont_CFontDialog__QEAAKAEBU_charformatw___Z(
    CFontDialog* pThis, const CHARFORMATW* pCharFormat) {
    return pThis->FillInLogFont(*pCharFormat);
}
// Symbol: ?GetCharFormat@CFontDialog@@QEBAXAEAU_charformatw@@@Z
extern "C" void MS_ABI impl__GetCharFormat_CFontDialog__QEBAXAEAU_charformatw___Z(
    const CFontDialog* pThis, CHARFORMATW* pCharFormat) {
    pThis->GetCharFormat(*pCharFormat);
}
// Symbol: ?GetRuntimeClass@CFontDialog@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CFontDialog__UEBAPEAUCRuntimeClass__XZ(
    const CFontDialog* pThis) {
    return CFontDialog::GetThisClass();
}
// Symbol: ?GetThisClass@CFontDialog@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFontDialog__SAPEAUCRuntimeClass__XZ() {
    return CFontDialog::GetThisClass();
}
