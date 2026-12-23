#pragma once
// CPropExchange as declared in the public header afxctl.h, for the classes
// derived from it. Include it after openmfc/afxole.h.

#include <olectl.h>

extern "C" int MS_ABI impl__ExchangeVersion_CPropExchange__UEAAHAEAKKH_Z(  // CPropExchange.cpp
    void* pThis, unsigned long* pdwVersionLoaded, unsigned long dwVersionDefault, int bConvert);

class CPropExchange {
public:
    BOOL IsLoading() { return m_bLoading; }
    DWORD GetVersion() { return m_dwVersion; }
    BOOL IsAsynchronous() { return m_bAsync; }

    virtual BOOL ExchangeVersion(DWORD& loaded, DWORD preset, BOOL convert) {
        return impl__ExchangeVersion_CPropExchange__UEAAHAEAKKH_Z(this, &loaded, preset, convert);
    }
    virtual BOOL ExchangeProp(LPCWSTR name, VARTYPE type, void* value, const void* preset) = 0;
    virtual BOOL ExchangeBlobProp(LPCWSTR name, HGLOBAL* blob, HGLOBAL preset) = 0;
    virtual BOOL ExchangeFontProp(LPCWSTR name, CFontHolder& font, const FONTDESC* description, LPFONTDISP ambient) = 0;
    virtual BOOL ExchangePersistentProp(LPCWSTR name, LPUNKNOWN* object, REFIID iid, LPUNKNOWN preset) = 0;
    virtual ~CPropExchange() = default;

protected:
    explicit CPropExchange(BOOL loading) : m_bLoading(loading) {}

    BOOL m_bLoading;
    BOOL m_bAsync = FALSE;
    DWORD m_dwVersion = 0;
};
