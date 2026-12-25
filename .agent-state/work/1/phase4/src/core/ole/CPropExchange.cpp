// CPropExchange and the PX_ functions with which a control lists its persistent
// properties in COleControl::DoPropExchange. What happens to a property is up
// to the classes derived from CPropExchange.

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <ocidl.h>
#include <oleauto.h>
#include <olectl.h>

#include <memory>

#include "core/ole/PropExchange.h"
#include "detail/VirtualCall.h"

extern "C" int MS_ABI impl__Open_CDataPathProperty__UEAAHPEAVCFileException___Z(void* pThis, CFileException* pError);  // CDataPathProperty.cpp

namespace {

struct FreeString {
    void operator()(OLECHAR* text) const { ::SysFreeString(text); }
};

// CPictureHolder as declared in afxctl.h.
struct PictureHolder {
    IPicture* picture;
};

// CDataPathProperty as declared in afxctl.h; its base class is only known by size.
struct DataPathProperty {
    BYTE monikerFile[96];
    COleControl* control;
    CString path;
};
constexpr unsigned kOpenSlot = 44;  // Open(CFileException*)

CPropExchange* Self(void* object) { return static_cast<CPropExchange*>(object); }

// Calls exchange(object) unless only the data of data path properties is wanted,
// which is loaded in a second pass.
template<class Function> BOOL Synchronous(void* object, Function exchange) {
    CPropExchange* px = Self(object);
    if (!px) return FALSE;  // Microsoft's DLL crashes
    return px->IsAsynchronous() ? TRUE : exchange(px);
}

BOOL Exchange(void* object, LPCWSTR name, VARTYPE type, void* value, const void* preset = nullptr) {
    return Synchronous(object, [&](CPropExchange* px) { return px->ExchangeProp(name, type, value, preset); });
}

BOOL ExchangeObject(void* object, LPCWSTR name, IUnknown** value, REFIID iid, IUnknown* preset) {
    return Synchronous(object, [&](CPropExchange* px) {
        return px->ExchangePersistentProp(name, value, iid, preset);
    });
}

BOOL ExchangeDataPath(void* object, LPCWSTR name, void* pathProperty, VARTYPE type, const void* preset) {
    CPropExchange* px = Self(object);
    auto* property = static_cast<DataPathProperty*>(pathProperty);
    if (!px || !property) return FALSE;
    const auto open = [property] {
        return openmfc::detail::Virtual<kOpenSlot>(impl__Open_CDataPathProperty__UEAAHPEAVCFileException___Z)(property, nullptr);
    };
    const BOOL loading = px->IsLoading();
    if (px->IsAsynchronous()) return loading ? open() : TRUE;

    CString path;
    if (!loading) path = property->path;
    const BOOL result = px->ExchangeProp(name, type, &path, preset);
    if (!result) return FALSE;
    if (loading) property->path = path;

    // Without a site the control cannot open the path yet. It repeats the
    // exchange when the site is there.
    COleControl* control = property->control;
    if (control && !control->m_pClientSite) {
        control->m_bDataPathPropertiesLoaded = FALSE;
        control->m_dwDataPathVersionToReport = px->GetVersion();
        return result;
    }
    return control && loading ? open() : result;
}

// A VBX control has separate properties for the parts of a font. The parts that
// are not there stay as they are.
void ExchangeFontParts(void* px, IFont* font) {
    BSTR old = nullptr;
    font->get_Name(&old);
    CString name(old);
    ::SysFreeString(old);
    if (Exchange(px, L"FontName", VT_BSTR, &name)) {
        const std::unique_ptr<OLECHAR, FreeString> text(::SysAllocString(name));
        font->put_Name(text.get());
    }

    CY size{};
    font->get_Size(&size);
    if (Exchange(px, L"FontSize", VT_CY, &size)) font->put_Size(size);

    const auto exchangeFlag = [&](LPCWSTR part, auto get, auto put) {
        BOOL value = FALSE;
        (font->*get)(&value);
        if (Exchange(px, part, VT_BOOL, &value)) (font->*put)(value);
    };
    exchangeFlag(L"FontBold", &IFont::get_Bold, &IFont::put_Bold);
    exchangeFlag(L"FontItalic", &IFont::get_Italic, &IFont::put_Italic);
    exchangeFlag(L"FontUnderline", &IFont::get_Underline, &IFont::put_Underline);
    exchangeFlag(L"FontStrikethru", &IFont::get_Strikethrough, &IFont::put_Strikethrough);
}

}  // namespace

// Symbol: ?ExchangeVersion@CPropExchange@@UEAAHAEAKKH@Z
extern "C" int MS_ABI impl__ExchangeVersion_CPropExchange__UEAAHAEAKKH_Z(
    void* pThis, unsigned long* pdwVersionLoaded, unsigned long dwVersionDefault, int bConvert) {
    // The member is protected; the classes of this library reach it through their base.
    struct Access : CPropExchange { static DWORD& Version(CPropExchange* px) { return px->*&Access::m_dwVersion; } };
    CPropExchange* px = Self(pThis);
    DWORD& version = Access::Version(px);
    if (px->IsLoading()) {
        const BOOL result = Exchange(px, L"_Version", VT_I4, &version, &dwVersionDefault);
        *pdwVersionLoaded = version;
        return result;
    }
    // Data is saved in the version it was loaded in, unless it is to be converted.
    version = bConvert ? dwVersionDefault : *pdwVersionLoaded;
    return Exchange(px, L"_Version", VT_I4, &version);
}

// Symbol: ?PX_Blob@@YAHPEAVCPropExchange@@PEB_WAEAPEAXPEAX@Z
extern "C" int MS_ABI impl__PX_Blob__YAHPEAVCPropExchange__PEB_WAEAPEAXPEAX_Z(
    void* pPX, const wchar_t* pszPropName, void** phBlob, void* hBlobDefault) {
    return Synchronous(pPX, [&](CPropExchange* px) { return px->ExchangeBlobProp(pszPropName, phBlob, hBlobDefault); });
}

// Symbol: ?PX_Bool@@YAHPEAVCPropExchange@@PEB_WAEAH@Z
extern "C" int MS_ABI impl__PX_Bool__YAHPEAVCPropExchange__PEB_WAEAH_Z(
    void* pPX, const wchar_t* pszPropName, int* pbValue) {
    return Exchange(pPX, pszPropName, VT_BOOL, pbValue);
}

// Symbol: ?PX_Bool@@YAHPEAVCPropExchange@@PEB_WAEAHH@Z
extern "C" int MS_ABI impl__PX_Bool__YAHPEAVCPropExchange__PEB_WAEAHH_Z(
    void* pPX, const wchar_t* pszPropName, int* pbValue, int bDefault) {
    return Exchange(pPX, pszPropName, VT_BOOL, pbValue, &bDefault);
}

// Symbol: ?PX_Color@@YAHPEAVCPropExchange@@PEB_WAEAK@Z
extern "C" int MS_ABI impl__PX_Color__YAHPEAVCPropExchange__PEB_WAEAK_Z(
    void* pPX, const wchar_t* pszPropName, unsigned long* pclrValue) {
    return Exchange(pPX, pszPropName, VT_I4, pclrValue);
}

// Symbol: ?PX_Color@@YAHPEAVCPropExchange@@PEB_WAEAKK@Z
extern "C" int MS_ABI impl__PX_Color__YAHPEAVCPropExchange__PEB_WAEAKK_Z(
    void* pPX, const wchar_t* pszPropName, unsigned long* pclrValue, unsigned long clrDefault) {
    return Exchange(pPX, pszPropName, VT_I4, pclrValue, &clrDefault);
}

// Symbol: ?PX_Currency@@YAHPEAVCPropExchange@@PEB_WAEATtagCY@@@Z
extern "C" int MS_ABI impl__PX_Currency__YAHPEAVCPropExchange__PEB_WAEATtagCY___Z(
    void* pPX, const wchar_t* pszPropName, CY* pcyValue) {
    return Exchange(pPX, pszPropName, VT_CY, pcyValue);
}

// Symbol: ?PX_Currency@@YAHPEAVCPropExchange@@PEB_WAEATtagCY@@T2@@Z
extern "C" int MS_ABI impl__PX_Currency__YAHPEAVCPropExchange__PEB_WAEATtagCY__T2__Z(
    void* pPX, const wchar_t* pszPropName, CY* pcyValue, long long cyDefault) {
    return Exchange(pPX, pszPropName, VT_CY, pcyValue, &cyDefault);
}

// Symbol: ?PX_DataPath@@YAHPEAVCPropExchange@@PEB_WAEAVCDataPathProperty@@1@Z
extern "C" int MS_ABI impl__PX_DataPath__YAHPEAVCPropExchange__PEB_WAEAVCDataPathProperty__1_Z(
    void* pPX, const wchar_t* pszPropName, void* pDataPathProp, const wchar_t* pszDefault) {
    return ExchangeDataPath(pPX, pszPropName, pDataPathProp, pszDefault ? VT_LPSTR : VT_BSTR, pszDefault);
}

// Symbol: ?PX_DataPath@@YAHPEAVCPropExchange@@PEB_WAEAVCDataPathProperty@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__PX_DataPath__YAHPEAVCPropExchange__PEB_WAEAVCDataPathProperty__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void* pPX, const wchar_t* pszPropName, void* pDataPathProp, const CString* pstrDefault) {
    return ExchangeDataPath(pPX, pszPropName, pDataPathProp, VT_BSTR, pstrDefault);
}

// Symbol: ?PX_Double@@YAHPEAVCPropExchange@@PEB_WAEAN@Z
extern "C" int MS_ABI impl__PX_Double__YAHPEAVCPropExchange__PEB_WAEAN_Z(
    void* pPX, const wchar_t* pszPropName, double* pdoubleValue) {
    return Exchange(pPX, pszPropName, VT_R8, pdoubleValue);
}

// Symbol: ?PX_Double@@YAHPEAVCPropExchange@@PEB_WAEANN@Z
extern "C" int MS_ABI impl__PX_Double__YAHPEAVCPropExchange__PEB_WAEANN_Z(
    void* pPX, const wchar_t* pszPropName, double* pdoubleValue, double doubleDefault) {
    return Exchange(pPX, pszPropName, VT_R8, pdoubleValue, &doubleDefault);
}

// Symbol: ?PX_Float@@YAHPEAVCPropExchange@@PEB_WAEAM@Z
extern "C" int MS_ABI impl__PX_Float__YAHPEAVCPropExchange__PEB_WAEAM_Z(
    void* pPX, const wchar_t* pszPropName, float* pfloatValue) {
    return Exchange(pPX, pszPropName, VT_R4, pfloatValue);
}

// Symbol: ?PX_Float@@YAHPEAVCPropExchange@@PEB_WAEAMM@Z
extern "C" int MS_ABI impl__PX_Float__YAHPEAVCPropExchange__PEB_WAEAMM_Z(
    void* pPX, const wchar_t* pszPropName, float* pfloatValue, float floatDefault) {
    return Exchange(pPX, pszPropName, VT_R4, pfloatValue, &floatDefault);
}

// Symbol: ?PX_Font@@YAHPEAVCPropExchange@@PEB_WAEAVCFontHolder@@PEBUtagFONTDESC@@PEAUIFontDisp@@@Z
extern "C" int MS_ABI impl__PX_Font__YAHPEAVCPropExchange__PEB_WAEAVCFontHolder__PEBUtagFONTDESC__PEAUIFontDisp___Z(
    void* pPX, const wchar_t* pszPropName, void* pFontHolder, const FONTDESC* pFontDesc,
    IFontDisp* pFontDispAmbient) {
    return Synchronous(pPX, [&](CPropExchange* px) {
        return px->ExchangeFontProp(pszPropName, *static_cast<CFontHolder*>(pFontHolder), pFontDesc, pFontDispAmbient);
    });
}

// Symbol: ?PX_IUnknown@@YAHPEAVCPropExchange@@PEB_WAEAPEAUIUnknown@@AEBU_GUID@@PEAU2@@Z
extern "C" int MS_ABI impl__PX_IUnknown__YAHPEAVCPropExchange__PEB_WAEAPEAUIUnknown__AEBU_GUID__PEAU2__Z(
    void* pPX, const wchar_t* pszPropName, IUnknown** ppUnk, const GUID* piid, IUnknown* pUnkDefault) {
    return ExchangeObject(pPX, pszPropName, ppUnk, *piid, pUnkDefault);
}

// Symbol: ?PX_Long@@YAHPEAVCPropExchange@@PEB_WAEAJ@Z
extern "C" int MS_ABI impl__PX_Long__YAHPEAVCPropExchange__PEB_WAEAJ_Z(
    void* pPX, const wchar_t* pszPropName, long* plValue) {
    return Exchange(pPX, pszPropName, VT_I4, plValue);
}

// Symbol: ?PX_Long@@YAHPEAVCPropExchange@@PEB_WAEAJJ@Z
extern "C" int MS_ABI impl__PX_Long__YAHPEAVCPropExchange__PEB_WAEAJJ_Z(
    void* pPX, const wchar_t* pszPropName, long* plValue, long lDefault) {
    return Exchange(pPX, pszPropName, VT_I4, plValue, &lDefault);
}

// Symbol: ?PX_Picture@@YAHPEAVCPropExchange@@PEB_WAEAVCPictureHolder@@2@Z
extern "C" int MS_ABI impl__PX_Picture__YAHPEAVCPropExchange__PEB_WAEAVCPictureHolder__2_Z(
    void* pPX, const wchar_t* pszPropName, void* pPict, void* pPictDefault) {
    return ExchangeObject(pPX, pszPropName, reinterpret_cast<IUnknown**>(&static_cast<PictureHolder*>(pPict)->picture), IID_IPicture,
                          static_cast<PictureHolder*>(pPictDefault)->picture);
}

// Symbol: ?PX_Picture@@YAHPEAVCPropExchange@@PEB_WAEAVCPictureHolder@@@Z
extern "C" int MS_ABI impl__PX_Picture__YAHPEAVCPropExchange__PEB_WAEAVCPictureHolder___Z(
    void* pPX, const wchar_t* pszPropName, void* pPict) {
    return ExchangeObject(pPX, pszPropName, reinterpret_cast<IUnknown**>(&static_cast<PictureHolder*>(pPict)->picture), IID_IPicture,
                          nullptr);
}

// Symbol: ?PX_Short@@YAHPEAVCPropExchange@@PEB_WAEAF@Z
extern "C" int MS_ABI impl__PX_Short__YAHPEAVCPropExchange__PEB_WAEAF_Z(
    void* pPX, const wchar_t* pszPropName, short* psValue) {
    return Exchange(pPX, pszPropName, VT_I2, psValue);
}

// Symbol: ?PX_Short@@YAHPEAVCPropExchange@@PEB_WAEAFF@Z
extern "C" int MS_ABI impl__PX_Short__YAHPEAVCPropExchange__PEB_WAEAFF_Z(
    void* pPX, const wchar_t* pszPropName, short* psValue, short sDefault) {
    return Exchange(pPX, pszPropName, VT_I2, psValue, &sDefault);
}

// Symbol: ?PX_String@@YAHPEAVCPropExchange@@PEB_WAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@1@Z
extern "C" int MS_ABI impl__PX_String__YAHPEAVCPropExchange__PEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__1_Z(
    void* pPX, const wchar_t* pszPropName, CString* pstrValue, const wchar_t* lpszDefault) {
    return Exchange(pPX, pszPropName, VT_LPSTR, pstrValue, lpszDefault);
}

// Symbol: ?PX_String@@YAHPEAVCPropExchange@@PEB_WAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__PX_String__YAHPEAVCPropExchange__PEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void* pPX, const wchar_t* pszPropName, CString* pstrValue) {
    return Exchange(pPX, pszPropName, VT_BSTR, pstrValue);
}

// Symbol: ?PX_String@@YAHPEAVCPropExchange@@PEB_WAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEBV23@@Z
extern "C" int MS_ABI impl__PX_String__YAHPEAVCPropExchange__PEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEBV23__Z(
    void* pPX, const wchar_t* pszPropName, CString* pstrValue, const CString* pstrDefault) {
    return Exchange(pPX, pszPropName, VT_BSTR, pstrValue, pstrDefault);
}

// Symbol: ?PX_ULong@@YAHPEAVCPropExchange@@PEB_WAEAK@Z
extern "C" int MS_ABI impl__PX_ULong__YAHPEAVCPropExchange__PEB_WAEAK_Z(
    void* pPX, const wchar_t* pszPropName, unsigned long* pulValue) {
    return Exchange(pPX, pszPropName, VT_I4, pulValue);
}

// Symbol: ?PX_ULong@@YAHPEAVCPropExchange@@PEB_WAEAKK@Z
extern "C" int MS_ABI impl__PX_ULong__YAHPEAVCPropExchange__PEB_WAEAKK_Z(
    void* pPX, const wchar_t* pszPropName, unsigned long* pulValue, unsigned long ulDefault) {
    return Exchange(pPX, pszPropName, VT_I4, pulValue, &ulDefault);
}

// Symbol: ?PX_UShort@@YAHPEAVCPropExchange@@PEB_WAEAG@Z
extern "C" int MS_ABI impl__PX_UShort__YAHPEAVCPropExchange__PEB_WAEAG_Z(
    void* pPX, const wchar_t* pszPropName, unsigned short* pusValue) {
    return Exchange(pPX, pszPropName, VT_I2, pusValue);
}

// Symbol: ?PX_UShort@@YAHPEAVCPropExchange@@PEB_WAEAGG@Z
extern "C" int MS_ABI impl__PX_UShort__YAHPEAVCPropExchange__PEB_WAEAGG_Z(
    void* pPX, const wchar_t* pszPropName, unsigned short* pusValue, unsigned short usDefault) {
    return Exchange(pPX, pszPropName, VT_I2, pusValue, &usDefault);
}

// Symbol: ?PX_VBXFontConvert@@YAHPEAVCPropExchange@@AEAVCFontHolder@@@Z
extern "C" int MS_ABI impl__PX_VBXFontConvert__YAHPEAVCPropExchange__AEAVCFontHolder___Z(
    void* pPX, void* pFontHolder) {
    if (auto* font = reinterpret_cast<IFont*>(static_cast<CFontHolder*>(pFontHolder)->m_pFont)) ExchangeFontParts(pPX, font);
    return TRUE;
}
