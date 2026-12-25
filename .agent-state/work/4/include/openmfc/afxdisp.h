#pragma once
#include "afxwin.h"
#include <cstdarg>
#include <string>
#include <vector>

// OLE/COM Dispatch support (minimal)
#include <objbase.h>
#include <oleauto.h>

// Native x64 MFC exception storage and runtime identities.
class COleException : public CException {
    DECLARE_DYNAMIC(COleException)
public:
    COleException();
    ~COleException() override;
    int GetErrorMessage(wchar_t*,UINT,UINT* =nullptr) const override;
    static SCODE PASCAL Process(const CException*);
    LONG m_sc;
};

class COleDispatchException : public CException {
    DECLARE_DYNAMIC(COleDispatchException)
public:
    COleDispatchException(const wchar_t* description=nullptr,UINT helpID=0,WORD code=0);
    ~COleDispatchException() override;
    int GetErrorMessage(wchar_t*,UINT,UINT* =nullptr) const override;
    static void PASCAL Process(EXCEPINFO*,const CException*);
    WORD m_wCode;
    CString m_strDescription;
    DWORD m_dwHelpContext;
    CString m_strHelpFile;
    CString m_strSource;
    SCODE m_scError;
};

// OLE exception helpers
void AFXAPI AfxThrowOleException(LONG sc);
void AFXAPI AfxThrowOleDispatchException(WORD wCode, UINT nDescriptionID, UINT nHelpID);
void AFXAPI AfxThrowOleDispatchException(WORD wCode, const wchar_t* lpszDescription, UINT nHelpID);

// MFC-style parameter type descriptors for InvokeHelper
#ifndef VTS_I2
#define VTS_I2 "\x02"
#define VTS_I4 "\x03"
#define VTS_R4 "\x04"
#define VTS_R8 "\x05"
#define VTS_BOOL "\x0B"
#define VTS_BSTR "\x08"
#define VTS_DISPATCH "\x09"
#define VTS_UNKNOWN "\x0D"
#define VTS_VARIANT "\x0C"
#define VTS_UI1 "\x11"
#define VTS_UI2 "\x12"
#define VTS_UI4 "\x13"
#endif

class COleVariant : public VARIANT {
public:
    COleVariant() { VariantInit(this); }
    explicit COleVariant(const VARIANT& value) : COleVariant() {
        VariantCopy(this, const_cast<VARIANT*>(&value));
    }
    COleVariant(const COleVariant& value) : COleVariant(static_cast<const VARIANT&>(value)) {}
    COleVariant& operator=(const COleVariant& value) {
        if (this != &value) VariantCopy(this, const_cast<COleVariant*>(&value));
        return *this;
    }
    explicit COleVariant(const wchar_t* value) {
        VariantInit(this);
        vt = VT_BSTR;
        bstrVal = SysAllocString(value ? value : L"");
    }
    explicit COleVariant(long value) {
        VariantInit(this);
        vt = VT_I4;
        lVal = value;
    }
    explicit COleVariant(bool value) {
        VariantInit(this);
        vt = VT_BOOL;
        boolVal = value ? VARIANT_TRUE : VARIANT_FALSE;
    }
    ~COleVariant() { VariantClear(this); }
    void Clear() { VariantClear(this); VariantInit(this); }

    // Extract raw byte payload from a VARIANT array into CByteArray.
    void GetByteArrayFromVariantArray(CByteArray& ba);
};

class COleDispatchDriver {
public:
    COleDispatchDriver() : m_lpDispatch(nullptr), m_bAutoRelease(TRUE) {}
    explicit COleDispatchDriver(LPDISPATCH lpDispatch, BOOL bAutoRelease = TRUE)
        : m_lpDispatch(lpDispatch), m_bAutoRelease(bAutoRelease) {}
    ~COleDispatchDriver() { ReleaseDispatch(); }

    void AttachDispatch(LPDISPATCH lpDispatch, BOOL bAutoRelease = TRUE) {
        ReleaseDispatch();
        m_lpDispatch = lpDispatch;
        m_bAutoRelease = bAutoRelease;
    }

    LPDISPATCH DetachDispatch() {
        LPDISPATCH lpDispatch = m_lpDispatch;
        m_lpDispatch = nullptr;
        return lpDispatch;
    }

    void ReleaseDispatch() {
        if (m_lpDispatch && m_bAutoRelease) {
            m_lpDispatch->Release();
        }
        m_lpDispatch = nullptr;
    }

    LPDISPATCH GetIDispatch(BOOL bAddRef = FALSE) const {
        if (m_lpDispatch && bAddRef) {
            m_lpDispatch->AddRef();
        }
        return m_lpDispatch;
    }

    BOOL CreateDispatch(const wchar_t* lpszProgID, CException* /*pError*/ = nullptr) {
        CLSID clsid;
        HRESULT hr = CLSIDFromProgID(lpszProgID, &clsid);
        if (FAILED(hr)) {
            AfxThrowOleException(hr);
        }
        return CreateDispatch(clsid);
    }

    BOOL CreateDispatch(REFCLSID clsid, CException* /*pError*/ = nullptr) {
        ReleaseDispatch();
        LPDISPATCH lpDispatch = nullptr;
        HRESULT hr = CoCreateInstance(clsid, nullptr, CLSCTX_ALL, IID_IDispatch,
                                      reinterpret_cast<void**>(&lpDispatch));
        if (FAILED(hr)) {
            AfxThrowOleException(hr);
        }
        m_lpDispatch = lpDispatch;
        m_bAutoRelease = TRUE;
        return TRUE;
    }

    void InvokeHelper(DISPID dwDispID, WORD wFlags, VARTYPE vtRet, void* pvRet,
                      const unsigned char* pbParamInfo, ...) {
        va_list args;
        va_start(args, pbParamInfo);
        InvokeHelperV(dwDispID, wFlags, vtRet, pvRet, pbParamInfo, args);
        va_end(args);
    }

    void InvokeHelperV(DISPID dwDispID, WORD wFlags, VARTYPE vtRet, void* pvRet,
                       const unsigned char* pbParamInfo, va_list args);

    LPDISPATCH m_lpDispatch;
    BOOL m_bAutoRelease;
};
