#pragma once
// Shared internals of the former olecore.cpp translation unit.
// Definitions live in detail/OlecoreSupport.cpp, so file-scope state keeps a
// single instance across the classes this unit was split into.
namespace openmfc { namespace detail { namespace olecore {} } }
using namespace openmfc::detail::olecore;
// OLE/COM Implementation
// Provides MFC wrappers around the OLE32/OLEAUT32 COM APIs
//
// All exports use MSVC ABI via extern "C" + .def aliasing.

#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxole.h"
#include "detail/OleMenuSupport.h"
#include <algorithm>
#include <cstring>
#include <cwchar>
#include <cstdio>
#include <docobj.h>
#include <list>
#include <map>
#include <new>
#include <shlobj.h>
#include <vector>
#include "openmfc/afxdao.h"

// MinGW compat: Ambient property DISPIDs
#ifndef DISPID_AMBIENT_BACKCOLOR
#define DISPID_AMBIENT_BACKCOLOR    (-701)
#define DISPID_AMBIENT_DISPLAYNAME  (-702)
#define DISPID_AMBIENT_FONT         (-703)
#define DISPID_AMBIENT_FORECOLOR    (-704)
#define DISPID_AMBIENT_LOCALEID     (-705)
#define DISPID_AMBIENT_USERMODE     (-709)
#define DISPID_AMBIENT_UIDEAD       (-710)
#define DISPID_AMBIENT_SHOWGRABHANDLES (-711)
#define DISPID_AMBIENT_SHOWHATCHING (-712)
#define DISPID_AMBIENT_DISPLAYASDEFAULT (-713)
#define DISPID_AMBIENT_SUPPORTSMNEMONICS (-714)
#define DISPID_AMBIENT_APPEARANCE   (-716)
#define DISPID_AMBIENT_SCALEUNITS   (-807)
#endif
#ifndef DISPID_AMBIENT_TEXTALIGN
#define DISPID_AMBIENT_TEXTALIGN    (-708)
#endif
#ifndef VT_COLOR
#define VT_COLOR 0x0000000CL
#endif

// Stock control event DISPIDs (from olectl.h)
#ifndef DISPID_CLICK
#include <olectl.h>
#endif

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

extern "C" int MS_ABI impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z(
    CWnd* pThis, COleControlSite* pSite, long dispid, VARIANT* pVar);
extern "C" void MS_ABI impl__SetFont_CFontHolder__QEAAXPEAUIFont___Z(void* self, void* font);
extern "C" void* MS_ABI impl__GetFontDispatch_CFontHolder__QEAAPEAUIFontDisp__XZ(void* self);
extern "C" HFONT MS_ABI impl__GetFontHandle_CFontHolder__QEAAPEAUHFONT____XZ(void* self);

//=============================================================================
// Base classes needed by OLE
//=============================================================================


//=============================================================================
// CControlBar exports (extern "C" MS_ABI impl_ functions)
//=============================================================================


















































//=============================================================================
// OLE State
//=============================================================================
namespace openmfc { namespace detail { namespace olecore {
extern int g_nOleLockCount;
} } }
namespace openmfc { namespace detail { namespace olecore {
extern thread_local COleMessageFilter* g_pMessageFilter;
} } }
namespace openmfc { namespace detail { namespace olecore {
extern std::map<CString, CString> g_oleFactoryLicenseKeys;
} } }
namespace openmfc { namespace detail { namespace olecore {
extern BOOL g_userOleControlMode;
} } }


namespace openmfc { namespace detail { namespace olecore {
extern std::map<void*, COleControl*> g_reflectorControls_Olecore;
} } }

namespace openmfc { namespace detail { namespace olecore {
FORMATETC MakeFormatEtc(CLIPFORMAT cfFormat, FORMATETC* lpFormatEtc);
} } }

namespace openmfc { namespace detail { namespace olecore {
bool FormatMatches(const FORMATETC& cached, const FORMATETC& requested);
} } }

namespace openmfc { namespace detail { namespace olecore {
HGLOBAL DuplicateGlobalMemory(HGLOBAL source);
} } }

namespace openmfc { namespace detail { namespace olecore {
bool CopyStorageMedium(const STGMEDIUM& source, STGMEDIUM* dest);
} } }

namespace openmfc { namespace detail { namespace olecore {
LPOLESTR CopyOleString(const wchar_t* text);
} } }

namespace openmfc { namespace detail { namespace olecore {
class EmptyEnumConnectionPoints : public IEnumConnectionPoints {
public:
    EmptyEnumConnectionPoints() : m_refCount(1) {}
    virtual ~EmptyEnumConnectionPoints() {}

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) override {
        if (!ppvObject) return E_POINTER;
        if (riid == IID_IUnknown || riid == IID_IEnumConnectionPoints) {
            *ppvObject = static_cast<IEnumConnectionPoints*>(this);
            AddRef();
            return S_OK;
        }
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }

    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&m_refCount); }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG ref = InterlockedDecrement(&m_refCount);
        if (ref == 0) delete this;
        return ref;
    }

    HRESULT STDMETHODCALLTYPE Next(ULONG cConnections, IConnectionPoint** rgpcn, ULONG* pcFetched) override {
        if (pcFetched) *pcFetched = 0;
        if (cConnections == 0) return S_OK;
        if (cConnections > 0 && !rgpcn) return E_POINTER;
        if (cConnections > 1 && !pcFetched) return E_POINTER;
        return S_FALSE;
    }

    HRESULT STDMETHODCALLTYPE Skip(ULONG) override { return S_FALSE; }
    HRESULT STDMETHODCALLTYPE Reset() override { return S_OK; }

    HRESULT STDMETHODCALLTYPE Clone(IEnumConnectionPoints** ppEnum) override {
        if (!ppEnum) return E_POINTER;
        *ppEnum = new (std::nothrow) EmptyEnumConnectionPoints();
        return *ppEnum ? S_OK : E_OUTOFMEMORY;
    }

private:
    LONG m_refCount;
};
} } }

namespace openmfc { namespace detail { namespace olecore {
int CountDispatchParams(const BYTE* pbParamInfo);
} } }

namespace openmfc { namespace detail { namespace olecore {
HRESULT MakeDispatchVariant(VARTYPE vt, va_list* args, VARIANTARG* var);
} } }

namespace openmfc { namespace detail { namespace olecore {
HRESULT CopyDispatchResult(VARTYPE vt, void* pvRet, VARIANT* result);
} } }

namespace openmfc { namespace detail { namespace olecore {
void ResetOleVariant(COleVariant* pThis);
} } }

namespace openmfc { namespace detail { namespace olecore {
void AssignI2Variant(COleVariant* pThis, short value, VARTYPE vt);
} } }

namespace openmfc { namespace detail { namespace olecore {
void AssignI4Variant(COleVariant* pThis, long value, VARTYPE vt);
} } }

namespace openmfc { namespace detail { namespace olecore {
void SetOleVariantString(COleVariant* pThis, const wchar_t* text, VARTYPE vt);
} } }

namespace openmfc { namespace detail { namespace olecore {
const COleVariant* AssignOleVariant(COleVariant* pThis, const VARIANT* pSrc);
} } }

namespace openmfc { namespace detail { namespace olecore {
COleClientItem* FindDocumentItemByOleObject(const COleDocument* doc, IOleObject* object);
} } }

namespace openmfc { namespace detail { namespace olecore {
void CopyVariantByteArray(COleVariant* pThis, CByteArray* bytes);
} } }

namespace openmfc { namespace detail { namespace olecore {
struct OleDispatchDriverLayout {
    LPDISPATCH m_lpDispatch;
    BOOL m_bAutoRelease;
};
} } }

namespace openmfc { namespace detail { namespace olecore {
OleDispatchDriverLayout* DispatchDriverLayout(COleDispatchDriver* pThis);
} } }

namespace openmfc { namespace detail { namespace olecore {
const OleDispatchDriverLayout* DispatchDriverLayout(const COleDispatchDriver* pThis);
} } }

// Symbol: ??0COleVariant@@QEAA@AEBUtagVARIANT@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" COleVariant* MS_ABI impl___0COleVariant__QEAA_AEBUtagVARIANT___Z(
    COleVariant* pThis, const VARIANT* pSrc
);
} } }

// Symbol: ??0COleVariant@@QEAA@AEBV0@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" COleVariant* MS_ABI impl___0COleVariant__QEAA_AEBV0__Z(
    COleVariant* pThis, const COleVariant* pSrc
);
} } }

// Symbol: ??0COleVariant@@QEAA@FG@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" COleVariant* MS_ABI impl___0COleVariant__QEAA_FG_Z(
    COleVariant* pThis, short value, VARTYPE vt
);
} } }

// Symbol: ??0COleVariant@@QEAA@JG@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" COleVariant* MS_ABI impl___0COleVariant__QEAA_JG_Z(
    COleVariant* pThis, long value, VARTYPE vt
);
} } }

// Symbol: ??0COleVariant@@QEAA@PEB_WG@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" COleVariant* MS_ABI impl___0COleVariant__QEAA_PEB_WG_Z(
    COleVariant* pThis, const wchar_t* text, VARTYPE vt
);
} } }

// Symbol: ??0COleVariant@@QEAA@PEBUtagVARIANT@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" COleVariant* MS_ABI impl___0COleVariant__QEAA_PEBUtagVARIANT___Z(
    COleVariant* pThis, const VARIANT* pSrc
);
} } }

// Symbol: ??4COleVariant@@QEAAAEBV0@AEBV0@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" const COleVariant* MS_ABI impl___4COleVariant__QEAAAEBV0_AEBV0__Z(
    COleVariant* pThis, const COleVariant* pSrc
);
} } }

// Symbol: ??4COleVariant@@QEAAAEBV0@AEBUtagVARIANT@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" const COleVariant* MS_ABI impl___4COleVariant__QEAAAEBV0_AEBUtagVARIANT___Z(
    COleVariant* pThis, const VARIANT* pSrc
);
} } }

// Symbol: ??4COleVariant@@QEAAAEBV0@PEBUtagVARIANT@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" const COleVariant* MS_ABI impl___4COleVariant__QEAAAEBV0_PEBUtagVARIANT___Z(
    COleVariant* pThis, const VARIANT* pSrc
);
} } }

// Symbol: ??4COleVariant@@QEAAAEBV0@F@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" const COleVariant* MS_ABI impl___4COleVariant__QEAAAEBV0_F_Z(
    COleVariant* pThis, short value
);
} } }

// Symbol: ??4COleVariant@@QEAAAEBV0@J@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" const COleVariant* MS_ABI impl___4COleVariant__QEAAAEBV0_J_Z(
    COleVariant* pThis, long value
);
} } }

// Symbol: ??4COleVariant@@QEAAAEBV0@M@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" const COleVariant* MS_ABI impl___4COleVariant__QEAAAEBV0_M_Z(
    COleVariant* pThis, float value
);
} } }

// Symbol: ??4COleVariant@@QEAAAEBV0@N@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" const COleVariant* MS_ABI impl___4COleVariant__QEAAAEBV0_N_Z(
    COleVariant* pThis, double value
);
} } }

// Symbol: ??4COleVariant@@QEAAAEBV0@QEB_W@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" const COleVariant* MS_ABI impl___4COleVariant__QEAAAEBV0_QEB_W_Z(
    COleVariant* pThis, const wchar_t* text
);
} } }

// Symbol: ??4COleVariant@@QEAAAEBV0@_J@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" const COleVariant* MS_ABI impl___4COleVariant__QEAAAEBV0__J_Z(
    COleVariant* pThis, __int64 value
);
} } }

// Symbol: ??4COleVariant@@QEAAAEBV0@_K@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" const COleVariant* MS_ABI impl___4COleVariant__QEAAAEBV0__K_Z(
    COleVariant* pThis, unsigned __int64 value
);
} } }

// Symbol: ?SetString@COleVariant@@QEAAXPEB_WG@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" void MS_ABI impl__SetString_COleVariant__QEAAXPEB_WG_Z(
    COleVariant* pThis, const wchar_t* text, VARTYPE vt
);
} } }

// Symbol: ?Attach@COleVariant@@QEAAXAEAUtagVARIANT@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" void MS_ABI impl__Attach_COleVariant__QEAAXAEAUtagVARIANT___Z(
    COleVariant* pThis, VARIANT* pSrc
);
} } }

// Symbol: ?Detach@COleVariant@@QEAA?AUtagVARIANT@@XZ
namespace openmfc { namespace detail { namespace olecore {
extern "C" VARIANT* MS_ABI impl__Detach_COleVariant__QEAA_AUtagVARIANT__XZ(
    COleVariant* pThis, VARIANT* pRet);
} } }

// Symbol: ?ChangeType@COleVariant@@QEAAXGPEAUtagVARIANT@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" void MS_ABI impl__ChangeType_COleVariant__QEAAXGPEAUtagVARIANT___Z(
    COleVariant* pThis, VARTYPE vtNew, VARIANT* pSrc
);
} } }

//----------------------------------------------------------------------------
// COleVariant – remaining operators, ctor, archive support
//----------------------------------------------------------------------------


namespace openmfc { namespace detail { namespace olecore {
struct CArchiveStream : IStream {
    CArchive* m_ar;
    LONG m_ref;

    explicit CArchiveStream(CArchive* ar) : m_ar(ar), m_ref(1) {}

    STDMETHOD(QueryInterface)(REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        if (riid == IID_IUnknown) { *ppv = static_cast<IUnknown*>(this); AddRef(); return S_OK; }
        *ppv = nullptr; return E_NOINTERFACE;
    }
    STDMETHOD_(ULONG, AddRef)() { return InterlockedIncrement(&m_ref); }
    STDMETHOD_(ULONG, Release)() {
        LONG r = InterlockedDecrement(&m_ref);
        if (r == 0) { delete this; return 0; }
        return r;
    }
    STDMETHOD(Read)(void* pv, ULONG cb, ULONG* pcbRead) {
        ULONG n = m_ar->Read(pv, cb);
        if (pcbRead) *pcbRead = n;
        return S_OK;
    }
    STDMETHOD(Write)(const void* pv, ULONG cb, ULONG* pcbWritten) {
        m_ar->Write(pv, cb);
        if (pcbWritten) *pcbWritten = cb;
        return S_OK;
    }
    STDMETHOD(Seek)(LARGE_INTEGER dlibMove, DWORD dwOrigin, ULARGE_INTEGER* plibNewPosition) {
        if (!m_ar || !m_ar->GetFile()) return STG_E_INVALIDHANDLE;
        DWORD origin = STREAM_SEEK_SET;
        if (dwOrigin == STREAM_SEEK_SET) {
            origin = CFile::begin;
        } else if (dwOrigin == STREAM_SEEK_CUR) {
            origin = CFile::current;
        } else if (dwOrigin == STREAM_SEEK_END) {
            origin = CFile::end;
        } else {
            return STG_E_INVALIDFUNCTION;
        }
        ULONGLONG pos = m_ar->GetFile()->Seek(dlibMove.QuadPart, origin);
        if (plibNewPosition) plibNewPosition->QuadPart = pos;
        return S_OK;
    }
    STDMETHOD(SetSize)(ULARGE_INTEGER libNewSize) {
        if (!m_ar || !m_ar->GetFile()) return STG_E_INVALIDHANDLE;
        m_ar->GetFile()->SetLength(libNewSize.QuadPart);
        return S_OK;
    }
    STDMETHOD(CopyTo)(IStream* pstm, ULARGE_INTEGER cb, ULARGE_INTEGER* pcbRead, ULARGE_INTEGER* pcbWritten) {
        if (!pstm) return STG_E_INVALIDPOINTER;
        BYTE buffer[4096];
        ULONGLONG remaining = cb.QuadPart;
        ULONGLONG totalRead = 0, totalWritten = 0;
        while (remaining > 0) {
            ULONG toRead = static_cast<ULONG>(std::min<ULONGLONG>(remaining, sizeof(buffer)));
            ULONG readNow = 0;
            ULONG wroteNow = 0;
            HRESULT hr = Read(buffer, toRead, &readNow);
            if (FAILED(hr)) return hr;
            if (readNow == 0) break;
            totalRead += readNow;
            hr = pstm->Write(buffer, readNow, &wroteNow);
            if (FAILED(hr)) return hr;
            totalWritten += wroteNow;
            if (wroteNow != readNow) return STG_E_WRITEFAULT;
            remaining -= readNow;
        }
        if (pcbRead) pcbRead->QuadPart = totalRead;
        if (pcbWritten) pcbWritten->QuadPart = totalWritten;
        return S_OK;
    }
    STDMETHOD(Commit)(DWORD) { return S_OK; }
    STDMETHOD(Revert)() { return STG_E_INVALIDFUNCTION; }
    STDMETHOD(LockRegion)(ULARGE_INTEGER, ULARGE_INTEGER, DWORD) { return STG_E_INVALIDFUNCTION; }
    STDMETHOD(UnlockRegion)(ULARGE_INTEGER, ULARGE_INTEGER, DWORD) { return STG_E_INVALIDFUNCTION; }
    STDMETHOD(Stat)(STATSTG* pstatstg, DWORD grfStatFlag) {
        if (!pstatstg) return STG_E_INVALIDPOINTER;
        if (!m_ar || !m_ar->GetFile()) return STG_E_INVALIDHANDLE;
        ZeroMemory(pstatstg, sizeof(*pstatstg));
        pstatstg->type = STGTY_STREAM;
        pstatstg->cbSize.QuadPart = m_ar->GetFile()->GetLength();
        pstatstg->grfMode = 0;
        pstatstg->grfLocksSupported = 0;
        pstatstg->grfStateBits = 0;
        if ((grfStatFlag & STATFLAG_NONAME) == 0) {
            pstatstg->pwcsName = nullptr;
        }
        return S_OK;
    }
    STDMETHOD(Clone)(IStream** ppstm) {
        if (!ppstm) return STG_E_INVALIDPOINTER;
        AddRef();
        *ppstm = this;
        return S_OK;
    }
};
} } }

// _AfxCompareSafeArrays_Olecore — adapted from MFC olevar.cpp.
namespace openmfc { namespace detail { namespace olecore {
BOOL _AfxCompareSafeArrays_Olecore(SAFEARRAY* parray1, SAFEARRAY* parray2);
} } }

// _AfxCreateOneDimArray — from MFC olevar.cpp.
namespace openmfc { namespace detail { namespace olecore {
void _AfxCreateOneDimArray(COleVariant* pThis, DWORD dwSize);
} } }

// _AfxCopyBinaryData — from MFC olevar.cpp.
namespace openmfc { namespace detail { namespace olecore {
void _AfxCopyBinaryData(COleVariant* pThis, const void* pvSrc, DWORD dwSize);
} } }


// Symbol: ??0COleVariant@@QEAA@PEFBU_ITEMIDLIST@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" COleVariant* MS_ABI impl___0COleVariant__QEAA_PEFBU_ITEMIDLIST___Z(
    COleVariant* pThis, const ITEMIDLIST* pidl);
} } }

// Symbol: ??4COleVariant@@QEAAAEBV0@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" const COleVariant* MS_ABI impl___4COleVariant__QEAAAEBV0_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    COleVariant* pThis, const CString* strSrc);
} } }

// Symbol: ??4COleVariant@@QEAAAEBV0@AEBVCByteArray@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" const COleVariant* MS_ABI impl___4COleVariant__QEAAAEBV0_AEBVCByteArray___Z(
    COleVariant* pThis, const CByteArray* arrSrc);
} } }

// Symbol: ??4COleVariant@@QEAAAEBV0@AEBVCLongBinary@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" const COleVariant* MS_ABI impl___4COleVariant__QEAAAEBV0_AEBVCLongBinary___Z(
    COleVariant* pThis, const CLongBinary* lbSrc);
} } }

// Symbol: ??4COleVariant@@QEAAAEBV0@AEBVCOleCurrency@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" const COleVariant* MS_ABI impl___4COleVariant__QEAAAEBV0_AEBVCOleCurrency___Z(
    COleVariant* pThis, const COleCurrency* curSrc);
} } }

// Symbol: ??4COleVariant@@QEAAAEBV0@AEBVCOleDateTime@ATL@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" const COleVariant* MS_ABI impl___4COleVariant__QEAAAEBV0_AEBVCOleDateTime_ATL___Z(
    COleVariant* pThis, const COleDateTime* dateSrc);
} } }

// Symbol: ??4COleVariant@@QEAAAEBV0@E@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" const COleVariant* MS_ABI impl___4COleVariant__QEAAAEBV0_E_Z(
    COleVariant* pThis, unsigned char nSrc);
} } }

// Symbol: ??5@YAAEAVCArchive@@AEAV0@AEAVCOleVariant@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" CArchive* MS_ABI impl___5_YAAEAVCArchive__AEAV0_AEAVCOleVariant___Z(
    CArchive* ar, COleVariant* varSrc);
} } }

// Symbol: ??6@YAAEAVCArchive@@AEAV0@VCOleVariant@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" CArchive* MS_ABI impl___6_YAAEAVCArchive__AEAV0_VCOleVariant___Z(
    CArchive* ar, const VARIANT* varSrc);
} } }

// Symbol: ??8COleVariant@@QEBAHAEBUtagVARIANT@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" int MS_ABI impl___8COleVariant__QEBAHAEBUtagVARIANT___Z(
    const COleVariant* pThis, const VARIANT* var);
} } }

// Symbol: ??0COleDispatchDriver@@QEAA@XZ
namespace openmfc { namespace detail { namespace olecore {
extern "C" COleDispatchDriver* MS_ABI impl___0COleDispatchDriver__QEAA_XZ(
    COleDispatchDriver* pThis
);
} } }

// Symbol: ??0COleDispatchDriver@@QEAA@PEAUIDispatch@@H@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" COleDispatchDriver* MS_ABI impl___0COleDispatchDriver__QEAA_PEAUIDispatch__H_Z(
    COleDispatchDriver* pThis, LPDISPATCH lpDispatch, BOOL bAutoRelease
);
} } }

// Symbol: ??0COleDispatchDriver@@QEAA@AEBV0@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" COleDispatchDriver* MS_ABI impl___0COleDispatchDriver__QEAA_AEBV0__Z(
    COleDispatchDriver* pThis, const COleDispatchDriver* pSrc
);
} } }

// Symbol: ??4COleDispatchDriver@@QEAAAEBV0@AEBV0@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" const COleDispatchDriver* MS_ABI impl___4COleDispatchDriver__QEAAAEBV0_AEBV0__Z(
    COleDispatchDriver* pThis, const COleDispatchDriver* pSrc
);
} } }

// Symbol: ?AttachDispatch@COleDispatchDriver@@QEAAXPEAUIDispatch@@H@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" void MS_ABI impl__AttachDispatch_COleDispatchDriver__QEAAXPEAUIDispatch__H_Z(
    COleDispatchDriver* pThis, LPDISPATCH lpDispatch, BOOL bAutoRelease
);
} } }

// Symbol: ?DetachDispatch@COleDispatchDriver@@QEAAPEAUIDispatch@@XZ
namespace openmfc { namespace detail { namespace olecore {
extern "C" LPDISPATCH MS_ABI impl__DetachDispatch_COleDispatchDriver__QEAAPEAUIDispatch__XZ(
    COleDispatchDriver* pThis
);
} } }

// Symbol: ?ReleaseDispatch@COleDispatchDriver@@QEAAXXZ
namespace openmfc { namespace detail { namespace olecore {
extern "C" void MS_ABI impl__ReleaseDispatch_COleDispatchDriver__QEAAXXZ(
    COleDispatchDriver* pThis
);
} } }

// Symbol: ?CreateDispatch@COleDispatchDriver@@QEAAHAEBU_GUID@@PEAVCOleException@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" int MS_ABI impl__CreateDispatch_COleDispatchDriver__QEAAHAEBU_GUID__PEAVCOleException___Z(
    COleDispatchDriver* pThis, REFCLSID clsid, COleException* pError
);
} } }

// Symbol: ?CreateDispatch@COleDispatchDriver@@QEAAHPEB_WPEAVCOleException@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" int MS_ABI impl__CreateDispatch_COleDispatchDriver__QEAAHPEB_WPEAVCOleException___Z(
    COleDispatchDriver* pThis, const wchar_t* progId, COleException* pError
);
} } }

// Symbol: ?InvokeHelper@COleDispatchDriver@@QEAAXJGGPEAXPEBEZZ
namespace openmfc { namespace detail { namespace olecore {
extern "C" void MS_ABI impl__InvokeHelper_COleDispatchDriver__QEAAXJGGPEAXPEBEZZ(
    COleDispatchDriver* pThis, DISPID dwDispID, WORD wFlags, VARTYPE vtRet,
    void* pvRet, const BYTE* pbParamInfo, ...
);
} } }

// Symbol: ?InvokeHelperV@COleDispatchDriver@@QEAAXJGGPEAXPEBEPEAD@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" void MS_ABI impl__InvokeHelperV_COleDispatchDriver__QEAAXJGGPEAXPEBEPEAD_Z(
    COleDispatchDriver* pThis, DISPID dwDispID, WORD wFlags, VARTYPE vtRet,
    void* pvRet, const BYTE* pbParamInfo, va_list args
);
} } }

// Symbol: ?SetProperty@COleDispatchDriver@@QEAAXJGZZ
namespace openmfc { namespace detail { namespace olecore {
extern "C" void MS_ABI impl__SetProperty_COleDispatchDriver__QEAAXJGZZ(
    COleDispatchDriver* pThis, DISPID dwDispID, VARTYPE vtProp, ...
);
} } }

// Symbol: ?GetProperty@COleDispatchDriver@@QEBAXJGPEAX@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" void MS_ABI impl__GetProperty_COleDispatchDriver__QEBAXJGPEAX_Z(
    const COleDispatchDriver* pThis, DISPID dwDispID, VARTYPE vtProp, void* pvProp
);
} } }

// Symbol: ?QueryInterface@COleConnPtContainer@@UEAAJAEBU_GUID@@PEAPEAX@Z
extern "C" ULONG MS_ABI impl__AddRef_COleConnPtContainer__UEAAKXZ(COleConnPtContainer* pThis);
namespace openmfc { namespace detail { namespace olecore {
extern "C" HRESULT MS_ABI impl__QueryInterface_COleConnPtContainer__UEAAJAEBU_GUID__PEAPEAX_Z(
    COleConnPtContainer* pThis, REFIID riid, void** ppv
);
} } }

// Symbol: ?AddRef@COleConnPtContainer@@UEAAKXZ
extern "C" ULONG MS_ABI impl__AddRef_COleConnPtContainer__UEAAKXZ(
    COleConnPtContainer* pThis
);

// Symbol: ?Release@COleConnPtContainer@@UEAAKXZ
namespace openmfc { namespace detail { namespace olecore {
extern "C" ULONG MS_ABI impl__Release_COleConnPtContainer__UEAAKXZ(
    COleConnPtContainer* pThis
);
} } }

// Symbol: ?EnumConnectionPoints@COleConnPtContainer@@UEAAJPEAPEAUIEnumConnectionPoints@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" HRESULT MS_ABI impl__EnumConnectionPoints_COleConnPtContainer__UEAAJPEAPEAUIEnumConnectionPoints___Z(
    COleConnPtContainer* pThis, IEnumConnectionPoints** ppEnum
);
} } }

// Symbol: ?FindConnectionPoint@COleConnPtContainer@@UEAAJAEBU_GUID@@PEAPEAUIConnectionPoint@@@Z
namespace openmfc { namespace detail { namespace olecore {
extern "C" HRESULT MS_ABI impl__FindConnectionPoint_COleConnPtContainer__UEAAJAEBU_GUID__PEAPEAUIConnectionPoint___Z(
    COleConnPtContainer* pThis, REFIID riid, IConnectionPoint** ppCP
);
} } }

namespace openmfc { namespace detail { namespace olecore {
struct RetailCOleDocumentLayout {
    BYTE m_documentPrefix[0x180];
    BYTE m_docItemList[0x38];
    UINT m_dwNextItemNumber;
    BOOL m_bLastVisible;
    BOOL m_bCompoundFile;
    DWORD m_reserved_1c4;
    IStorage* m_lpRootStg;
    BOOL m_bSameAsLoad;
    BOOL m_bRemember;
    void* m_strStorageNameStorage;
    DVTARGETDEVICE* m_ptd;
};
#define ASSERT_RETAIL_DOC(member, offset) \
    static_assert(offsetof(RetailCOleDocumentLayout, member) == (offset), \
                  "RetailCOleDocumentLayout::" #member)
ASSERT_RETAIL_DOC(m_documentPrefix, 0x00);
ASSERT_RETAIL_DOC(m_docItemList, 0x180);
ASSERT_RETAIL_DOC(m_dwNextItemNumber, 0x1b8);
ASSERT_RETAIL_DOC(m_bLastVisible, 0x1bc);
ASSERT_RETAIL_DOC(m_bCompoundFile, 0x1c0);
ASSERT_RETAIL_DOC(m_reserved_1c4, 0x1c4);
ASSERT_RETAIL_DOC(m_lpRootStg, 0x1c8);
ASSERT_RETAIL_DOC(m_bSameAsLoad, 0x1d0);
ASSERT_RETAIL_DOC(m_bRemember, 0x1d4);
ASSERT_RETAIL_DOC(m_strStorageNameStorage, 0x1d8);
ASSERT_RETAIL_DOC(m_ptd, 0x1e0);
#undef ASSERT_RETAIL_DOC
static_assert(sizeof(RetailCOleDocumentLayout) == 0x1e8,
              "retail COleDocument size");

// SDK layout for verifying offsets across the client item family.
struct RetailCOleClientItemLayout {
    BYTE m_ccmdTargetPrefix[0x40];
    COleDocument* m_pDocument;
    IOleObject* m_lpObject;
    IViewObject2* m_lpViewObject;
    DWORD m_dwItemNumber;
    DVASPECT m_nDrawAspect;
    SCODE m_scLast;
    DWORD m_reserved_64;
    IStorage* m_lpStorage;
    ILockBytes* m_lpLockBytes;
    DWORD m_dwConnection;
    BYTE m_bFlags[8];
    IStorage* m_lpNewStorage;
    int m_nItemState;
    DWORD m_nItemType;
    CView* m_pView;
    DWORD m_dwContainerStyle;
    DWORD m_reserved_a4;
    COleFrameHook* m_pInPlaceFrame;
    COleFrameHook* m_pInPlaceDoc;
    HWND m_hWndServer;
    DWORD m_dwFrameMenuBarVisibility;
    DWORD m_reserved_c4;                   // +0xc4; gap before header-declared ClassesAllowed union
    void* m_ClassesAllowedInStorage;        // +0xc8; afxole.h ClassesAllowedInStorage union/member order
    DWORD m_nClassesAllowedInStorage;       // +0xd0; afxole.h member order
    DWORD m_reserved_d4;
    void* m_xOleClientSiteVftable;
    void* m_xAdviseSinkVftable;
    void* m_xOleIPSiteVftable;
};
#define ASSERT_RETAIL_ITEM(member, offset) \
    static_assert(offsetof(RetailCOleClientItemLayout, member) == (offset), \
                  "RetailCOleClientItemLayout::" #member)
ASSERT_RETAIL_ITEM(m_ccmdTargetPrefix, 0x00);
ASSERT_RETAIL_ITEM(m_pDocument, 0x40);
ASSERT_RETAIL_ITEM(m_lpObject, 0x48);
ASSERT_RETAIL_ITEM(m_lpViewObject, 0x50);
ASSERT_RETAIL_ITEM(m_dwItemNumber, 0x58);
ASSERT_RETAIL_ITEM(m_nDrawAspect, 0x5c);
ASSERT_RETAIL_ITEM(m_scLast, 0x60);
ASSERT_RETAIL_ITEM(m_reserved_64, 0x64);
ASSERT_RETAIL_ITEM(m_lpStorage, 0x68);
ASSERT_RETAIL_ITEM(m_lpLockBytes, 0x70);
ASSERT_RETAIL_ITEM(m_dwConnection, 0x78);
ASSERT_RETAIL_ITEM(m_bFlags, 0x7c);
ASSERT_RETAIL_ITEM(m_lpNewStorage, 0x88);
ASSERT_RETAIL_ITEM(m_nItemState, 0x90);
ASSERT_RETAIL_ITEM(m_nItemType, 0x94);
ASSERT_RETAIL_ITEM(m_pView, 0x98);
ASSERT_RETAIL_ITEM(m_dwContainerStyle, 0xa0);
ASSERT_RETAIL_ITEM(m_reserved_a4, 0xa4);
ASSERT_RETAIL_ITEM(m_pInPlaceFrame, 0xa8);
ASSERT_RETAIL_ITEM(m_pInPlaceDoc, 0xb0);
ASSERT_RETAIL_ITEM(m_hWndServer, 0xb8);
ASSERT_RETAIL_ITEM(m_dwFrameMenuBarVisibility, 0xc0);
ASSERT_RETAIL_ITEM(m_reserved_c4, 0xc4);
ASSERT_RETAIL_ITEM(m_ClassesAllowedInStorage, 0xc8);
ASSERT_RETAIL_ITEM(m_nClassesAllowedInStorage, 0xd0);
ASSERT_RETAIL_ITEM(m_reserved_d4, 0xd4);
ASSERT_RETAIL_ITEM(m_xOleClientSiteVftable, 0xd8);
ASSERT_RETAIL_ITEM(m_xAdviseSinkVftable, 0xe0);
ASSERT_RETAIL_ITEM(m_xOleIPSiteVftable, 0xe8);
#undef ASSERT_RETAIL_ITEM
static_assert(sizeof(RetailCOleClientItemLayout) == 0xf0,
              "retail COleClientItem size");

struct RetailCOleControlSiteLayout {
    BYTE m_ccmdTargetPrefix[0x40];
    COleControlContainer* m_pCtrlCont;
    HWND m_hWnd;
    CWnd* m_pWndCtrl;
    UINT m_nID;
    RECT m_rect;
    IID m_iidEvents;
    IOleObject* m_pObject;
    IOleInPlaceObject* m_pInPlaceObject;
    IOleInPlaceActiveObject* m_pActiveObject;
    IOleInPlaceObjectWindowless* m_pWindowlessObject;
    DWORD m_dwEventSink;
    DWORD m_dwPropNotifySink;
    DWORD m_dwStyleMask;
    DWORD m_dwStyle;
    DWORD m_dwMiscStatus;
    BOOL m_bIsWindowless;
    CONTROLINFO m_ctlInfo;
    BOOL m_bIgnoreNotify;
    DWORD m_dwNotifyDBEvents;
    void* m_pDataSourceControl;
    void* m_pBindings;
    void* m_pDSCSiteOrRowSource;
    DISPID m_defdispid;
    UINT m_dwType;                           // +0xf4; afxocc.h member order
    void* m_strDataFieldStorage;
    BOOL m_bIsDirty;                         // +0x100; afxocc.h member order
    DWORD m_reserved_104;
    BYTE m_varResult[0x18];
    void* m_dispDriverStorage[2];
    CDC* m_pDC;
    void* m_xOleClientSiteVftable;
    void* m_xOleIPSiteVftable;
    void* m_xOleControlSiteVftable;
    void* m_xAmbientPropsVftable;
    void* m_xPropertyNotifySinkVftable;
    void* m_xEventSinkVftable;
    void* m_xBoundObjectSiteVftable;
    void* m_xNotifyDBEventsVftable;
    void* m_xRowsetNotifyVftable;
};
#define ASSERT_RETAIL_SITE(member, offset) \
    static_assert(offsetof(RetailCOleControlSiteLayout, member) == (offset), \
                  "RetailCOleControlSiteLayout::" #member)
ASSERT_RETAIL_SITE(m_ccmdTargetPrefix, 0x00);
ASSERT_RETAIL_SITE(m_pCtrlCont, 0x40);
ASSERT_RETAIL_SITE(m_hWnd, 0x48);
ASSERT_RETAIL_SITE(m_pWndCtrl, 0x50);
ASSERT_RETAIL_SITE(m_nID, 0x58);
ASSERT_RETAIL_SITE(m_rect, 0x5c);
ASSERT_RETAIL_SITE(m_iidEvents, 0x6c);
ASSERT_RETAIL_SITE(m_pObject, 0x80);
ASSERT_RETAIL_SITE(m_pInPlaceObject, 0x88);
ASSERT_RETAIL_SITE(m_pActiveObject, 0x90);
ASSERT_RETAIL_SITE(m_pWindowlessObject, 0x98);
ASSERT_RETAIL_SITE(m_dwEventSink, 0xa0);
ASSERT_RETAIL_SITE(m_dwPropNotifySink, 0xa4);
ASSERT_RETAIL_SITE(m_dwStyleMask, 0xa8);
ASSERT_RETAIL_SITE(m_dwStyle, 0xac);
ASSERT_RETAIL_SITE(m_dwMiscStatus, 0xb0);
ASSERT_RETAIL_SITE(m_bIsWindowless, 0xb4);
ASSERT_RETAIL_SITE(m_ctlInfo, 0xb8);
ASSERT_RETAIL_SITE(m_bIgnoreNotify, 0xd0);
ASSERT_RETAIL_SITE(m_dwNotifyDBEvents, 0xd4);
ASSERT_RETAIL_SITE(m_pDataSourceControl, 0xd8);
ASSERT_RETAIL_SITE(m_pBindings, 0xe0);
ASSERT_RETAIL_SITE(m_pDSCSiteOrRowSource, 0xe8);
ASSERT_RETAIL_SITE(m_defdispid, 0xf0);
ASSERT_RETAIL_SITE(m_dwType, 0xf4);
ASSERT_RETAIL_SITE(m_strDataFieldStorage, 0xf8);
ASSERT_RETAIL_SITE(m_bIsDirty, 0x100);
ASSERT_RETAIL_SITE(m_reserved_104, 0x104);
ASSERT_RETAIL_SITE(m_varResult, 0x108);
ASSERT_RETAIL_SITE(m_dispDriverStorage, 0x120);
ASSERT_RETAIL_SITE(m_pDC, 0x130);
ASSERT_RETAIL_SITE(m_xOleClientSiteVftable, 0x138);
ASSERT_RETAIL_SITE(m_xOleIPSiteVftable, 0x140);
ASSERT_RETAIL_SITE(m_xOleControlSiteVftable, 0x148);
ASSERT_RETAIL_SITE(m_xAmbientPropsVftable, 0x150);
ASSERT_RETAIL_SITE(m_xPropertyNotifySinkVftable, 0x158);
ASSERT_RETAIL_SITE(m_xEventSinkVftable, 0x160);
ASSERT_RETAIL_SITE(m_xBoundObjectSiteVftable, 0x168);
ASSERT_RETAIL_SITE(m_xNotifyDBEventsVftable, 0x170);
ASSERT_RETAIL_SITE(m_xRowsetNotifyVftable, 0x178);
#undef ASSERT_RETAIL_SITE
static_assert(sizeof(RetailCOleControlSiteLayout) == 0x180,
              "retail COleControlSite size");
} } }

namespace openmfc { namespace detail { namespace olecore {
struct ContainerMenuMerge {
    MenuResource source;
    MenuResource help;
};
// A list node stays stable during reentrant COM calls. The references keep
// SDK inline accessors and existing storage helpers on the same fields.
struct ClientItemState {
    COleClientItem* const item;
    COleClientItem::Auxiliary interfaces;
    LONG activeVerb = OLEIVERB_PRIMARY;
    BOOL modified = FALSE;
    DWORD& itemNumber = item->m_dwItemNumber;
    SCODE& lastStatus = item->m_scLast;
    DWORD& adviseConnection = item->m_dwConnection;
    BYTE& linkUnavailable = item->m_bLinkUnavail;
    BYTE& monikerAssigned = item->m_bMoniker;
    BYTE& externallyLocked = item->m_bLocked;
    BYTE& needCommit = item->m_bNeedCommit;
    BYTE& closing = item->m_bClosing;
    IViewObject2*& viewObject = item->m_lpViewObject;
    IStorage*& storage = item->m_lpStorage;
    ILockBytes*& lockBytes = item->m_lpLockBytes;
    IStorage*& newStorage = item->m_lpNewStorage;
    CView* activeView = nullptr;
    DWORD savedViewStyle = 0;
    COleFrameHook* inPlaceFrame = nullptr;
    COleFrameHook* inPlaceDoc = nullptr;
    HWND serverWindow = nullptr;
    DWORD frameMenuBarVisibility = 0;
    std::map<HMENU, ContainerMenuMerge> mergedMenus;
    CString hostName;
    CString hostObjectName;
    IUnknown* attachedDataObject = nullptr;
    explicit ClientItemState(COleClientItem* object) : item(object) {}
    ClientItemState(const ClientItemState&) = delete;
    ClientItemState& operator=(const ClientItemState&) = delete;
    ~ClientItemState() {
        if (attachedDataObject) attachedDataObject->Release();
    }
};
} } }

namespace openmfc { namespace detail { namespace olecore {
struct ServerDocState {
    COleServerDoc* document = nullptr;
    std::vector<COleServerItem*> items;
    CString hostName;
    CString hostObjectName;
};
} } }

namespace openmfc { namespace detail { namespace olecore {
struct OleControlEventSink {
    IID iid = IID_NULL;
    DWORD cookie = 0;
    IUnknown* sink = nullptr;
};
} } }

namespace openmfc { namespace detail { namespace olecore {
struct OleControlDataSourceCacheEntry {
    FORMATETC format = {};
    STGMEDIUM medium = {};
    bool hasMedium = false;
};
} } }

namespace openmfc { namespace detail { namespace olecore {
struct OleControlState {
    COleControl* control = nullptr;
    COleControlContainer* container = nullptr;
    COleControlSite* mfcSite = nullptr;
    COLORREF backColor = RGB(255, 255, 255);
    COLORREF foreColor = RGB(0, 0, 0);
    BOOL enabled = TRUE;
    short appearance = 0;
    short borderStyle = 0;
    CString licenseKey;
    CString text;
    long readyState = 4;
    std::vector<OleControlEventSink> eventSinks;
    std::vector<IPropertyNotifySink*> propSinks;
    std::vector<IID> enabledConnectionPoints;
    RECT posRect = {0, 0, 0, 0};
    RECT clipRect = {0, 0, 0, 0};
    BOOL hasObjectRects = FALSE;
    std::vector<OleControlDataSourceCacheEntry> dataSourceEntries;
};
} } }

namespace openmfc { namespace detail { namespace olecore {
} } }
namespace openmfc { namespace detail { namespace olecore {
} } }
namespace openmfc { namespace detail { namespace olecore {
extern std::list<ClientItemState> g_clientItemStates;
} } }
namespace openmfc { namespace detail { namespace olecore {
extern std::vector<ServerDocState> g_serverDocStates;
} } }
namespace openmfc { namespace detail { namespace olecore {
extern std::vector<OleControlState> g_oleControlStates;
} } }
namespace openmfc { namespace detail { namespace olecore {
extern std::vector<COleObjectFactory*> g_oleObjectFactories;
} } }

namespace openmfc { namespace detail { namespace olecore {
CString ClsidKey(REFCLSID clsid);
} } }

namespace openmfc { namespace detail { namespace olecore {
CString FindFactoryLicense(REFCLSID clsid, const CString& fallbackProgId = CString());
} } }

namespace openmfc { namespace detail { namespace olecore {
BSTR AllocateLicenseBstr(const CString& value);
} } }

namespace openmfc { namespace detail { namespace olecore {
} } }

namespace openmfc { namespace detail { namespace olecore {
} } }

namespace openmfc { namespace detail { namespace olecore {
} } }

namespace openmfc { namespace detail { namespace olecore {
} } }

namespace openmfc { namespace detail { namespace olecore {
class OleItemContainerAdapter : public IOleItemContainer {
public:
    explicit OleItemContainerAdapter(COleDocument* document) : m_refCount(1), m_document(document) {}

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) override {
        if (!ppvObject) return E_POINTER;
        if (riid == IID_IUnknown || riid == IID_IOleContainer || riid == IID_IOleItemContainer) {
            *ppvObject = static_cast<IOleItemContainer*>(this);
            AddRef();
            return S_OK;
        }
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&m_refCount); }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG ref = InterlockedDecrement(&m_refCount);
        if (ref == 0) delete this;
        return ref;
    }
    HRESULT STDMETHODCALLTYPE ParseDisplayName(IBindCtx*, LPOLESTR, ULONG* pchEaten, IMoniker** ppmkOut) override {
        if (pchEaten) *pchEaten = 0;
        if (ppmkOut) *ppmkOut = nullptr;
        return E_FAIL;
    }
    HRESULT STDMETHODCALLTYPE EnumObjects(DWORD, IEnumUnknown** ppenum) override {
        if (ppenum) *ppenum = nullptr;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE LockContainer(BOOL) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE GetObject(LPOLESTR pszItem, DWORD, IBindCtx*, REFIID riid, void** ppvObject) override {
        if (!ppvObject) return E_POINTER;
        *ppvObject = nullptr;
        COleClientItem* item = m_document ? m_document->FindClientItem(pszItem) : nullptr;
        if (!item || !item->GetObject()) return MK_E_NOOBJECT;
        return item->GetObject()->QueryInterface(riid, ppvObject);
    }
    HRESULT STDMETHODCALLTYPE GetObjectStorage(LPOLESTR, IBindCtx*, REFIID, void** ppvStorage) override {
        if (!ppvStorage) return E_POINTER;
        *ppvStorage = nullptr;
        return E_FAIL;
    }
    HRESULT STDMETHODCALLTYPE IsRunning(LPOLESTR pszItem) override {
        COleClientItem* item = m_document ? m_document->FindClientItem(pszItem) : nullptr;
        return (item && item->IsRunning()) ? S_OK : S_FALSE;
    }

private:
    LONG m_refCount;
    COleDocument* m_document;
};
} } }

namespace openmfc { namespace detail { namespace olecore {
ClientItemState* GetClientItemState(COleClientItem* item, bool create);
} } }

namespace openmfc { namespace detail { namespace olecore {
ClientItemState* FindClientItemState(const COleClientItem* item);
} } }

namespace openmfc { namespace detail { namespace olecore {
void RemoveClientItemState(COleClientItem* item);
} } }

namespace openmfc { namespace detail { namespace olecore {
void AddOleObjectFactory(COleObjectFactory* factory);
} } }

namespace openmfc { namespace detail { namespace olecore {
void RemoveOleObjectFactory(COleObjectFactory* factory);
} } }

namespace openmfc { namespace detail { namespace olecore {
ServerDocState* GetServerDocState(COleServerDoc* document, bool create);
} } }

namespace openmfc { namespace detail { namespace olecore {
void RemoveServerDocState(COleServerDoc* document);
} } }

namespace openmfc { namespace detail { namespace olecore {
OleControlState* GetOleControlState(COleControl* control, bool create);
} } }

namespace openmfc { namespace detail { namespace olecore {
COleControl* GetControlFromDataSource(const COleControl::CControlDataSource* pSource);
} } }

namespace openmfc { namespace detail { namespace olecore {
OleControlDataSourceCacheEntry* FindControlDataSourceEntry(OleControlState* state,
                                                                const FORMATETC& format,
                                                                bool create);
} } }

namespace openmfc { namespace detail { namespace olecore {
OleControlDataSourceCacheEntry* FindControlDataSourceEntry(COleControl* control,
                                                                const FORMATETC& format,
                                                                bool create);
} } }

namespace openmfc { namespace detail { namespace olecore {
void ReleaseDataSourceEntryMedium(OleControlDataSourceCacheEntry& entry);
} } }

namespace openmfc { namespace detail { namespace olecore {
COleControlSite* MfcSiteOf(const COleControl* control);
} } }

namespace openmfc { namespace detail { namespace olecore {
template <typename Interface>
static Interface* QueryOleControlInterface(COleControl* control, REFIID iid) {
    if (!control) return nullptr;
    Interface* iface = nullptr;
    OleControlState* state = GetOleControlState(control, false);
    if (state && state->mfcSite && state->mfcSite->m_lpObject &&
        SUCCEEDED(state->mfcSite->m_lpObject->QueryInterface(iid, reinterpret_cast<void**>(&iface)))) {
        return iface;
    }
    if (SUCCEEDED(control->InternalQueryInterface(iid, reinterpret_cast<void**>(&iface)))) {
        return iface;
    }
    return nullptr;
}
} } }

namespace openmfc { namespace detail { namespace olecore {
void RemoveOleControlState(COleControl* control);
} } }

namespace openmfc { namespace detail { namespace olecore {
} } }

namespace openmfc { namespace detail { namespace olecore {
} } }

namespace openmfc { namespace detail { namespace olecore {
void AddServerDocItem(COleServerDoc* document, COleServerItem* item);
} } }

namespace openmfc { namespace detail { namespace olecore {
void RemoveServerDocItem(COleServerDoc* document, COleServerItem* item);
} } }

namespace openmfc { namespace detail { namespace olecore {
size_t ParseLinkedItemIndex(const wchar_t* itemName);
} } }








namespace openmfc { namespace detail { namespace olecore {
class OleMessageFilterAdapter : public IMessageFilter {
public:
    explicit OleMessageFilterAdapter(COleMessageFilter* filter) : m_refCount(1), m_filter(filter) {}

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) override {
        if (!ppvObject) return E_POINTER;
        if (riid == IID_IUnknown || riid == IID_IMessageFilter) {
            *ppvObject = static_cast<IMessageFilter*>(this);
            AddRef();
            return S_OK;
        }
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&m_refCount); }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG ref = InterlockedDecrement(&m_refCount);
        if (ref == 0) delete this;
        return ref;
    }
    DWORD STDMETHODCALLTYPE HandleInComingCall(DWORD, HTASK, DWORD, LPINTERFACEINFO) override {
        return SERVERCALL_ISHANDLED;
    }
    DWORD STDMETHODCALLTYPE RetryRejectedCall(HTASK, DWORD, DWORD rejectType) override {
        if (!m_filter) return static_cast<DWORD>(-1);
        if (rejectType == SERVERCALL_RETRYLATER) {
            if (m_filter->m_nRetryReply != 0) return m_filter->m_nRetryReply;
            return m_filter->m_bEnableBusy ? 250 : static_cast<DWORD>(-1);
        }
        return static_cast<DWORD>(-1);
    }
    DWORD STDMETHODCALLTYPE MessagePending(HTASK, DWORD, DWORD) override {
        if (!m_filter) return PENDINGMSG_WAITDEFPROCESS;
        MSG msg = {};
        BOOL hasMsg = ::PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
        return m_filter->OnMessagePending(hasMsg ? &msg : nullptr)
            ? PENDINGMSG_WAITDEFPROCESS
            : PENDINGMSG_CANCELCALL;
    }

private:
    LONG m_refCount;
    COleMessageFilter* m_filter;
};
} } }

namespace openmfc { namespace detail { namespace olecore {
extern thread_local OleMessageFilterAdapter* g_messageFilterAdapter;
} } }
namespace openmfc { namespace detail { namespace olecore {
extern thread_local IMessageFilter* g_previousMessageFilter;
} } }






//=============================================================================
// OLE Initialization / Termination
//=============================================================================
extern "C" {


MS_ABI BOOL impl__AfxOleInit();

MS_ABI void impl__AfxOleTerm(int bJustRevoke);

MS_ABI void impl__AfxOleLockApp();

MS_ABI void impl__AfxOleUnlockApp();

MS_ABI int impl__AfxOleCanExitApp();

MS_ABI int impl__AfxOleGetMessageFilter();

}

//=============================================================================
// COleCurrency
//=============================================================================





//=============================================================================
// COleDateTime
//=============================================================================


//=============================================================================
// COleSafeArray
//=============================================================================
// COleSafeArray : public tagVARIANT — the SAFEARRAY lives in `parray`, not
// inline. These operate on parray and keep vt / the cached dims in sync.








//=============================================================================
// COleDataObject
//=============================================================================














//=============================================================================
// COleDataSource
//=============================================================================














//=============================================================================
// COleDropTarget
//=============================================================================











//=============================================================================
// COleDropTarget::XDropTarget - nested COM IDropTarget
//=============================================================================















//=============================================================================
// COleDropSource
//=============================================================================






//=============================================================================
// COleDropSource::XDropSource - nested COM IDropSource
//=============================================================================











//=============================================================================
// COleMessageFilter
//=============================================================================

















//=============================================================================
// COleMessageFilter::XMessageFilter - nested COM IMessageFilter
//=============================================================================












//=============================================================================
// COleCmdUI
//=============================================================================






//=============================================================================
// COleFrameHook
//=============================================================================







//=============================================================================
// COleResizeBar
//=============================================================================




//=============================================================================
// COleStreamFile
//=============================================================================













//=============================================================================
// COlePropertyPage
//=============================================================================











//=============================================================================
// COleDocument
//=============================================================================



















//=============================================================================
// COleLinkingDoc
//=============================================================================









//=============================================================================
// COleServerDoc
//=============================================================================












//=============================================================================
// COleClientItem
//=============================================================================




























//=============================================================================
// COleServerItem
//=============================================================================













//=============================================================================
// COleObjectFactory
//=============================================================================
























//=============================================================================
// COleObjectFactory::XClassFactory - nested COM IClassFactory2
//=============================================================================










// Export wrappers for XClassFactory methods.






//=============================================================================
// COleTemplateServer
//=============================================================================









//=============================================================================
// COleControlSite
//=============================================================================

namespace openmfc { namespace detail { namespace olecore {
HWND GetSiteParentWindow(const COleControlSite* pSite);
} } }

//=============================================================================
// COleControlContainer
//=============================================================================






//=============================================================================
// COleIPFrameWnd
//=============================================================================






//=============================================================================
// COleConnPtContainer
//=============================================================================


//=============================================================================
// CEnumOleVerb
//=============================================================================








//=============================================================================
// COleDialog
//=============================================================================





//=============================================================================
// COleBusyDialog
//=============================================================================




//=============================================================================
// COleChangeIconDialog
//=============================================================================





//=============================================================================
// COleChangeSourceDialog
//=============================================================================








//=============================================================================
// COleConvertDialog
//=============================================================================










//=============================================================================
// COleInsertDialog
//=============================================================================














//=============================================================================
// COleLinksDialog
//=============================================================================




//=============================================================================
// COlePasteSpecialDialog
//=============================================================================













//=============================================================================
// COlePropertiesDialog
//=============================================================================




//=============================================================================
// COleUpdateDialog
//=============================================================================




//=============================================================================
// COleControl
//=============================================================================
















extern "C" COleDispatchDriver* MS_ABI
impl__GetAmbientDispatchDriver_COleControl__IEAAPEAVCOleDispatchDriver__XZ(COleControl* pThis);







//=============================================================================
// OLE Helper Functions (extern "C" exports)
//=============================================================================
extern "C" {


MS_ABI int impl__AfxOleRegisterTypeLib(REFGUID guid, const wchar_t* lpszFileName);

MS_ABI int impl__AfxOleRegisterServerClass(REFCLSID clsid, const wchar_t* lpszClassName,
                                            const wchar_t* lpszShortTypeName,
                                            const wchar_t* lpszLongTypeName,
                                            int nAppType, const wchar_t** rglpszRegister,
                                            const wchar_t** rglpszOverwrite);

MS_ABI int impl__AfxOleRegisterControlClass(REFCLSID clsid, const wchar_t* lpszClassName,
                                             const wchar_t* lpszShortTypeName,
                                             const wchar_t* lpszLongTypeName,
                                             DWORD dwMiscStatus, DWORD dwFlags, DWORD dwVersion);

MS_ABI int impl__AfxOleUnregisterClass(REFCLSID clsid, const wchar_t* lpszClassName);

MS_ABI int impl__AfxOleSetEditMenu(COleClientItem* pItem, CMenu* pMenu, UINT iMenuItem,
                                    UINT nIDVerbMin, UINT nIDVerbMax, UINT nIDConvert);

MS_ABI int impl__AfxOleSetUserCtrl(BOOL bUserCtrl);

MS_ABI COLORREF impl__AfxOleTranslateColor(OLE_COLOR clrColor, HPALETTE hpal);

MS_ABI int impl__AfxOleUnregisterTypeLib(REFGUID guid, WORD wVerMajor, WORD wVerMinor, LCID lcid);

}

//=============================================================================
// COleClientItem - additional methods
//=============================================================================






// Fires the notification only. The ready state itself is owned by whoever
// transitions it (the constructor, or a derived control moving through
// LOADING/INTERACTIVE); stamping COMPLETE here would clobber an intermediate
// state the moment the container was told about it.






//=============================================================================
// COleDocObjectItem
//=============================================================================


//=============================================================================
// CEnumFormatEtc
//=============================================================================



//=============================================================================
// COleDocument OnUpdate* command-UI handlers
//=============================================================================







//=============================================================================
// COleServerDoc OnUpdate* command-UI handlers
//=============================================================================




//=============================================================================
// COleIPFrameWnd OnUpdate* command-UI handler
//=============================================================================


//=============================================================================
// COleDBRecordView OnUpdate* handlers (no header class yet)
//=============================================================================





//=============================================================================
// Frame Window Ex OnUpdate* handlers (no header class yet)
//=============================================================================



//=============================================================================
// CArray<COleVariant> template helpers
//=============================================================================


