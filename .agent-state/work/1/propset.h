#pragma once
#include <afxctl.h>
#include <afxole.h>
#include <cstdio>
#include <vector>
#include <new>
#define IMPORTED __declspec(dllimport)
class IMPORTED CProperty { public: CProperty(); ~CProperty(); DWORD GetType(); DWORD GetID(); void SetID(DWORD); void* GetRawValue(); BOOL Set(DWORD, void* const, DWORD); void* Get(DWORD*); private: DWORD a,b; void* c; };
class IMPORTED CPropertySection { public: CPropertySection(); explicit CPropertySection(CLSID); ~CPropertySection(); CLSID GetFormatID(); BOOL Set(DWORD,void*,DWORD); void* Get(DWORD,DWORD*); CPtrList* GetList(); DWORD GetSize(); DWORD GetCount(); BOOL SetName(DWORD,LPCTSTR); BOOL GetID(LPCTSTR,DWORD*); BOOL SetSectionName(LPCTSTR); LPCTSTR GetSectionName(); private: void* storage[64]; };
class IMPORTED CPropertySet { public:
 CPropertySet(); explicit CPropertySet(CLSID); ~CPropertySet();
 void AddProperty(CLSID, CProperty*); CPropertySection* AddSection(CLSID); void AddSection(CPropertySection*);
 void* Get(CLSID, DWORD); void* Get(CLSID, DWORD, DWORD*); WORD GetByteOrder(); CLSID GetClassID(); DWORD GetCount(); WORD GetFormatVersion(); CPtrList* GetList(); DWORD GetOSVersion();
 CProperty* GetProperty(CLSID, DWORD); CPropertySection* GetSection(CLSID); BOOL ReadFromStream(IStream*); void Remove(CLSID); void Remove(CLSID, DWORD); void RemoveAll();
 BOOL Set(CLSID, DWORD, void*); BOOL Set(CLSID, DWORD, void*, DWORD); void SetClassID(CLSID); void SetFormatVersion(WORD); void SetOSVersion(DWORD); BOOL WriteToStream(IStream*);
 void* storage[64]; };
static CComPtr<IStream> Mem(){ CComPtr<IStream> s; CreateStreamOnHGlobal(nullptr,TRUE,&s); return s; }
static std::vector<BYTE> All(IStream* s){ STATSTG st{}; s->Stat(&st,STATFLAG_NONAME); std::vector<BYTE> v(st.cbSize.LowPart); s->Seek(LARGE_INTEGER{},0,nullptr); ULONG n; if(!v.empty()) s->Read(v.data(),(ULONG)v.size(),&n); return v; }
static CComPtr<IStream> From(const std::vector<BYTE>& v){ auto s=Mem(); ULARGE_INTEGER z{}; s->SetSize(z); if(!v.empty()) s->Write(v.data(),(ULONG)v.size(),nullptr); s->Seek(LARGE_INTEGER{},0,nullptr); return s; }
static void Dump(const char* n,const std::vector<BYTE>& v){ printf("%s %zu:",n,v.size()); for(BYTE b:v) printf(" %02x",b); puts(""); }
static LONGLONG Pos(IStream*s){ ULARGE_INTEGER p{}; s->Seek(LARGE_INTEGER{},STREAM_SEEK_CUR,&p); return p.QuadPart; }
