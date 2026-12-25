// CBlobProperty: a blob of a control as an object that a property bag can
// store with IPersistStream. The memory starts with the number of bytes that
// follow, and the stream has the same form.

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <algorithm>
#include <cstring>
#include <new>
#include <vector>

extern "C" void MS_ABI impl___3_YAXPEAX_Z(void* ptr);                 // detail/MemcoreSupport.cpp (operator delete)

namespace {

// The class that stored property bags name (GetClassID of Microsoft's DLL
// returns it).
constexpr CLSID kBlobClass = {0xF6F07540, 0x42EC, 0x11CE, {0x81, 0x35, 0x00, 0xAA, 0x00, 0x4B, 0xB8, 0x51}};

class LockedBlob {
public:
    explicit LockedBlob(HGLOBAL blob)
        : blob_(blob), size_(blob ? ::GlobalSize(blob) : 0),
          bytes_(size_ >= sizeof(DWORD) ? static_cast<const BYTE*>(::GlobalLock(blob)) : nullptr) {}
    ~LockedBlob() { if (bytes_) ::GlobalUnlock(blob_); }
    LockedBlob(const LockedBlob&) = delete;
    LockedBlob& operator=(const LockedBlob&) = delete;

    explicit operator bool() const { return bytes_ != nullptr; }
    const BYTE* Bytes() const { return bytes_; }
    SIZE_T Size() const { return size_; }
    DWORD Count() const {
        DWORD count;
        std::memcpy(&count, bytes_, sizeof(count));
        return count;
    }

private:
    HGLOBAL blob_;
    SIZE_T size_;
    const BYTE* bytes_;
};

HRESULT ReadExactly(IStream* stream, void* buffer, ULONG count) {
    ULONG read = 0;
    const HRESULT result = stream->Read(buffer, count, &read);
    if (FAILED(result)) return result;
    return read == count ? S_OK : E_FAIL;
}

HRESULT WriteExactly(IStream* stream, const void* buffer, ULONG count) {
    ULONG written = 0;
    const HRESULT result = stream->Write(buffer, count, &written);
    if (FAILED(result)) return result;
    return written == count ? S_OK : E_FAIL;
}

}  // namespace

class CBlobProperty final : public IPersistStream {
public:
    explicit CBlobProperty(HGLOBAL blob) : blob_(blob) {}
    static void* operator new(std::size_t, void* place) { return place; }
    static void operator delete(void*, void*) {}
    static void operator delete(void* object) { impl___3_YAXPEAX_Z(object); }

    // The memory belongs to the caller, also after Load replaced it.
    HGLOBAL GetBlob() const { return blob_; }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** result) override {
        if (!result) return E_POINTER;
        const bool known = iid == IID_IUnknown || iid == IID_IPersist || iid == IID_IPersistStream;
        *result = known ? this : nullptr;
        if (!known) return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ::InterlockedIncrement(&references_); }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG left = ::InterlockedDecrement(&references_);
        if (!left) delete this;
        return left;
    }

    HRESULT STDMETHODCALLTYPE GetClassID(CLSID* type) override {
        if (!type) return E_POINTER;
        *type = kBlobClass;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE IsDirty() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE Load(IStream* stream) override;
    HRESULT STDMETHODCALLTYPE Save(IStream* stream, BOOL clearDirty) override;
    HRESULT STDMETHODCALLTYPE GetSizeMax(ULARGE_INTEGER* size) override;

private:
    LONG references_ = 1;
    HGLOBAL blob_;
};

// The blob changes only when everything was read. The memory grows with the
// data, because the count of a damaged stream can be anything.
HRESULT STDMETHODCALLTYPE CBlobProperty::Load(IStream* stream) {
    if (!stream) return E_POINTER;
    constexpr DWORD step = 0x10000;
    DWORD count = 0;
    HRESULT result = ReadExactly(stream, &count, sizeof(count));
    if (FAILED(result)) return result;

    HGLOBAL loaded = nullptr;
    try {
        std::vector<BYTE> bytes(sizeof(count));
        std::memcpy(bytes.data(), &count, sizeof(count));
        for (DWORD left = count; left;) {
            const DWORD part = (std::min)(left, step);
            const std::size_t end = bytes.size();
            bytes.resize(end + part);
            result = ReadExactly(stream, bytes.data() + end, part);
            if (FAILED(result)) return result;
            left -= part;
        }
        loaded = ::GlobalAlloc(GMEM_MOVEABLE, bytes.size());
        void* const memory = loaded ? ::GlobalLock(loaded) : nullptr;
        if (!memory) {
            if (loaded) ::GlobalFree(loaded);
            return E_OUTOFMEMORY;
        }
        std::memcpy(memory, bytes.data(), bytes.size());
        ::GlobalUnlock(loaded);
    } catch (const std::bad_alloc&) {
        return E_OUTOFMEMORY;
    }
    if (blob_) ::GlobalFree(blob_);
    blob_ = loaded;
    return S_OK;
}

HRESULT STDMETHODCALLTYPE CBlobProperty::Save(IStream* stream, BOOL) {
    if (!stream) return E_POINTER;
    const LockedBlob blob(blob_);
    if (!blob) return E_OUTOFMEMORY;
    // A count that is too large is written as the memory really is.
    const DWORD count = static_cast<DWORD>((std::min<SIZE_T>)(blob.Count(), blob.Size() - sizeof(DWORD)));
    if (count == blob.Count()) return WriteExactly(stream, blob.Bytes(), sizeof(count) + count);
    const HRESULT result = WriteExactly(stream, &count, sizeof(count));
    return FAILED(result) ? result : WriteExactly(stream, blob.Bytes() + sizeof(count), count);
}

HRESULT STDMETHODCALLTYPE CBlobProperty::GetSizeMax(ULARGE_INTEGER* size) {
    if (!size) return E_POINTER;
    const LockedBlob blob(blob_);
    if (!blob) return E_OUTOFMEMORY;
    size->QuadPart = sizeof(DWORD) + static_cast<ULONGLONG>(blob.Count());
    return S_OK;
}

namespace {
CBlobProperty* Self(void* object) { return static_cast<CBlobProperty*>(object); }
}  // namespace

// Symbol: ??0CBlobProperty@@QEAA@PEAX@Z
extern "C" void* MS_ABI impl___0CBlobProperty__QEAA_PEAX_Z(void* pThis, void* pBlob) {
    return new (pThis) CBlobProperty(pBlob);
}

// Symbol: ?AddRef@CBlobProperty@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__AddRef_CBlobProperty__UEAAKXZ(void* pThis) { return Self(pThis)->AddRef(); }

// Symbol: ?GetBlob@CBlobProperty@@QEAAPEAXXZ
extern "C" void* MS_ABI impl__GetBlob_CBlobProperty__QEAAPEAXXZ(void* pThis) { return Self(pThis)->GetBlob(); }

// Symbol: ?GetClassID@CBlobProperty@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetClassID_CBlobProperty__UEAAJPEAU_GUID___Z(void* pThis, GUID* pClassID) {
    return Self(pThis)->GetClassID(pClassID);
}

// Symbol: ?GetSizeMax@CBlobProperty@@UEAAJPEAT_ULARGE_INTEGER@@@Z
extern "C" long MS_ABI impl__GetSizeMax_CBlobProperty__UEAAJPEAT_ULARGE_INTEGER___Z(void* pThis, ULARGE_INTEGER* pcbSize) {
    return Self(pThis)->GetSizeMax(pcbSize);
}

// Symbol: ?IsDirty@CBlobProperty@@UEAAJXZ
extern "C" long MS_ABI impl__IsDirty_CBlobProperty__UEAAJXZ(void* pThis) { return Self(pThis)->IsDirty(); }

// Symbol: ?Load@CBlobProperty@@UEAAJPEAUIStream@@@Z
extern "C" long MS_ABI impl__Load_CBlobProperty__UEAAJPEAUIStream___Z(void* pThis, IStream* pStm) {
    return Self(pThis)->Load(pStm);
}

// Symbol: ?QueryInterface@CBlobProperty@@UEAAJAEBU_GUID@@PEAPEAX@Z
extern "C" long MS_ABI impl__QueryInterface_CBlobProperty__UEAAJAEBU_GUID__PEAPEAX_Z(void* pThis, const GUID* riid, void** ppvObj) {
    return Self(pThis)->QueryInterface(*riid, ppvObj);
}

// Symbol: ?Release@CBlobProperty@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__Release_CBlobProperty__UEAAKXZ(void* pThis) { return Self(pThis)->Release(); }

// Symbol: ?Save@CBlobProperty@@UEAAJPEAUIStream@@H@Z
extern "C" long MS_ABI impl__Save_CBlobProperty__UEAAJPEAUIStream__H_Z(void* pThis, IStream* pStm, int fClearDirty) {
    return Self(pThis)->Save(pStm, fClearDirty);
}
