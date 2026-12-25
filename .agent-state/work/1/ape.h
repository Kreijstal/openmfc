#define NOMINMAX
#include <algorithm>
using std::min;
#include <afxctl.h>
#include <afxole.h>
#include <cstdio>
#include <cstring>
#include <vector>
#include <functional>
#include <string>
#define IMPORTED __declspec(dllimport)
class CArchivePropExchange : public CPropExchange {
public:
    IMPORTED CArchivePropExchange(CArchive&);
    IMPORTED BOOL ExchangeProp(LPCTSTR, VARTYPE, void*, const void*) override;
    IMPORTED BOOL ExchangeBlobProp(LPCTSTR, HGLOBAL*, HGLOBAL) override;
    IMPORTED BOOL ExchangeFontProp(LPCTSTR, CFontHolder&, const FONTDESC*, LPFONTDISP) override;
    IMPORTED BOOL ExchangePersistentProp(LPCTSTR, LPUNKNOWN*, REFIID, LPUNKNOWN) override;
private: void* storage[8];
};
typedef std::vector<BYTE> Bytes;
inline void Dump(const Bytes& b){ for(BYTE x:b) printf("%02x",x); puts(""); }
inline void Guard(const std::function<void()>& f){
    try { f(); }
    catch(CArchiveException* e){ printf("  archive exception %d\n",e->m_cause); e->Delete(); }
    catch(COleException* e){ printf("  ole exception %08lx\n",e->m_sc); e->Delete(); }
    catch(CFileException* e){ printf("  file exception %d\n",e->m_cause); e->Delete(); }
    catch(CMemoryException* e){ printf("  memory exception\n"); e->Delete(); }
    catch(CException* e){ printf("  exception %S\n",CString(e->GetRuntimeClass()->m_lpszClassName).GetString()); e->Delete(); }
}
inline Bytes Save(const std::function<void(CPropExchange*)>& f){
    CMemFile file; Bytes r;
    Guard([&]{ CArchive ar(&file,CArchive::store); 
        try { CArchivePropExchange px(ar); f(&px); ar.Close(); } catch(...){ try{ ar.Close(); }catch(...){} throw; } });
    r.resize((size_t)file.GetLength()); file.SeekToBegin(); if(r.size()) file.Read(r.data(),(UINT)r.size()); return r;
}
inline void Load(const Bytes& b,const std::function<void(CPropExchange*)>& f){
    CMemFile file; if(b.size()) file.Write(b.data(),(UINT)b.size()); file.SeekToBegin();
    Guard([&]{ CArchive ar(&file,CArchive::load); 
        try { CArchivePropExchange px(ar); f(&px); BYTE x[64]; printf("  rest %u\n",ar.Read(x,64)); ar.Close(); } catch(...){ ar.Abort(); throw; } });
}
