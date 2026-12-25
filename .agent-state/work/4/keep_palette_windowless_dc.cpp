// CPalette with its handle map and in a DC, and the exported CWindowlessDC, which borrows a DC.
#include <afxwin.h>
#include <cstdio>
#include <cstring>
#include <new>

static int g_failed, g_checks;
#define CHECK(e) do { ++g_checks; if (!(e)) { ++g_failed; printf("FAILED line %d: %s\n", __LINE__, #e); } } while (0)

// Exported by the DLL, but not part of the public headers.
class CWindowlessDC : public CDC {
public:
    __declspec(dllimport) CWindowlessDC(HDC dc, CPoint& origin);
    __declspec(dllimport) HDC Detach();
    POINT saved;
};

CWinApp theApp;

static void Palettes() {
    struct { LOGPALETTE head; PALETTEENTRY more[3]; } data = {};
    data.head.palVersion = 0x300;
    data.head.palNumEntries = 4;
    PALETTEENTRY* entries = data.head.palPalEntry;
    for (int i = 0; i < 4; ++i) entries[i].peRed = static_cast<BYTE>(i * 80);

    CPalette palette;
    CHECK(palette.m_hObject == nullptr);
    CHECK(palette.CreatePalette(&data.head));
    CHECK(palette.IsKindOf(RUNTIME_CLASS(CPalette)) && palette.IsKindOf(RUNTIME_CLASS(CGdiObject)));
    CHECK(!strcmp(palette.GetRuntimeClass()->m_lpszClassName, "CPalette"));
    CHECK(CPalette::FromHandle(palette) == &palette);
    CHECK(palette.GetEntryCount() == 4);
    CHECK(palette.GetNearestPaletteIndex(RGB(170, 0, 0)) == 2);
    PALETTEENTRY read[2] = {};
    CHECK(palette.GetPaletteEntries(2, 2, read) == 2 && read[0].peRed == 160 && read[1].peRed == 240);
    read[0].peGreen = 77;
    CHECK(palette.SetPaletteEntries(1, 1, read) == 1);
    PALETTEENTRY changed = {};
    CHECK(palette.GetPaletteEntries(1, 1, &changed) == 1 && changed.peRed == 160 && changed.peGreen == 77);
    CHECK(palette.ResizePalette(6) && palette.GetEntryCount() == 6);

    CDC dc;
    CHECK(dc.CreateCompatibleDC(nullptr));
    CPalette* previous = dc.SelectPalette(&palette, FALSE);
    CHECK(previous && previous->m_hObject == ::GetStockObject(DEFAULT_PALETTE));
    CHECK(dc.GetCurrentPalette() == &palette);
    dc.SelectPalette(previous, FALSE);

    const HGDIOBJ handle = palette.m_hObject;
    CHECK(palette.DeleteObject() && !palette.m_hObject && ::GetObjectType(handle) == 0);
    HGDIOBJ destroyed;
    {
        CPalette local;
        CHECK(local.CreateHalftonePalette(&dc) && local.GetEntryCount() == 256);
        destroyed = local.m_hObject;
    }
    CHECK(::GetObjectType(destroyed) == 0);
}

static CPoint OriginOf(HDC dc) {
    CPoint point;
    ::GetViewportOrgEx(dc, &point);
    return point;
}

static void WindowlessDCs() {
    const HDC borrowed = ::CreateCompatibleDC(nullptr);
    ::SetViewportOrgEx(borrowed, 3, 4, nullptr);
    alignas(16) BYTE memory[sizeof(CWindowlessDC)];
    CPoint origin(10, 20);
    CWindowlessDC* dc = new (memory) CWindowlessDC(borrowed, origin);
    CHECK(!strcmp(dc->GetRuntimeClass()->m_lpszClassName, "CWindowlessDC"));
    CHECK(dc->IsKindOf(RUNTIME_CLASS(CDC)) && dc->GetRuntimeClass()->m_nObjectSize == sizeof(CWindowlessDC));
    CHECK(dc->m_hDC == borrowed && dc->m_hAttribDC == borrowed);
    CHECK(OriginOf(borrowed) == CPoint(13, 24) && origin == CPoint(10, 20));
    dc->SetViewportOrg(100, 100);
    CHECK(dc->Detach() == borrowed && !dc->m_hDC && !dc->m_hAttribDC);
    CHECK(OriginOf(borrowed) == CPoint(3, 4));
    CObject* object = dc;
    object->~CObject();
    CHECK(::GetObjectType(borrowed) == OBJ_MEMDC);

    // Not given back: the object deletes the DC as every CDC does.
    object = new (memory) CWindowlessDC(borrowed, origin);
    object->~CObject();
    CHECK(::GetObjectType(borrowed) == 0);
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0));
    Palettes();
    WindowlessDCs();
    printf("palette and windowless DC: %d checks, %d failed\n", g_checks, g_failed);
    ::TerminateProcess(::GetCurrentProcess(), g_failed != 0);
}
