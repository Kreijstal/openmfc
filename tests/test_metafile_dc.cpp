// CMetaFileDC with and without an attribute DC: which DC answers and changes, text and tabs with
// their positions, clipping, escapes, closing and destruction. Also CDC with two different DCs.
#include <afxwin.h>
#include <afxext.h>
#include <cstdio>
#include <vector>

static int g_failed, g_checks;
#define CHECK(e) do { ++g_checks; if (!(e)) { ++g_failed; printf("FAILED line %d: %s\n", __LINE__, #e); } } while (0)

CWinApp theApp;

struct MetaFile : CMetaFileDC {
    using CMetaFileDC::AdjustCP;
    using CMetaFileDC::ReleaseOutputDC;
    using CMetaFileDC::SetOutputDC;
};

struct MemoryDC {
    HDC handle = ::CreateCompatibleDC(nullptr);
    HBITMAP bitmap = ::CreateBitmap(300, 200, 1, 1, nullptr);
    HGDIOBJ previous = ::SelectObject(handle, bitmap);
    ~MemoryDC() { ::SelectObject(handle, previous); ::DeleteObject(bitmap); ::DeleteDC(handle); }
    operator HDC() const { return handle; }
    CPoint Position() const { CPoint p; ::GetCurrentPositionEx(handle, &p); return p; }
    CPoint Origin() const { CPoint p; ::GetViewportOrgEx(handle, &p); return p; }
    int Width(const wchar_t* text) const { SIZE s = {}; ::GetTextExtentPoint32W(handle, text, lstrlenW(text), &s); return s.cx; }
    int Overhang() const { TEXTMETRICW t = {}; ::GetTextMetricsW(handle, &t); return t.tmOverhang; }
};

template<class Call> static bool Throws(Call call) {
    try { call(); } catch (CInvalidArgException* error) { error->Delete(); return true; }
    return false;
}

static int CALLBACK CollectText(HDC, HANDLETABLE*, const ENHMETARECORD* record, int, LPARAM target) {
    auto& positions = *reinterpret_cast<std::vector<CPoint>*>(target);
    if (record->iType == EMR_EXTTEXTOUTW) {
        const auto* text = reinterpret_cast<const EMREXTTEXTOUTW*>(record);
        positions.push_back(CPoint(text->emrtext.ptlReference.x, text->emrtext.ptlReference.y));
    } else if (record->iType == 108) {
        // EMR_SMALLTEXTOUT, which Windows writes for short text
        positions.push_back(CPoint(static_cast<int>(record->dParm[0]), static_cast<int>(record->dParm[1])));
    }
    return 1;
}

static int CALLBACK CountViewport(HDC, HANDLETABLE*, METARECORD* record, int, LPARAM target) {
    if (record->rdFunction == META_SETVIEWPORTORG || record->rdFunction == META_SETVIEWPORTEXT) ++*reinterpret_cast<int*>(target);
    return 1;
}

static void AttributeDC() {
    MemoryDC device;
    MetaFile dc;
    CHECK(!dc.m_hDC && !dc.m_hAttribDC);
    CHECK(dc.IsKindOf(RUNTIME_CLASS(CDC)) && dc.IsKindOf(RUNTIME_CLASS(CMetaFileDC)));
    CHECK(dc.Create());
    CHECK(dc.m_hDC && !dc.m_hAttribDC && CDC::FromHandle(dc.m_hDC) == &dc);
    dc.SetAttribDC(dc.m_hDC);
    CHECK(!dc.m_hAttribDC);
    dc.SetAttribDC(device);
    CHECK(dc.m_hAttribDC == device);
    dc.SetAttribDC(dc.m_hDC);
    CHECK(dc.m_hAttribDC == device);
    const HDC output = dc.m_hDC;
    dc.SetOutputDC(nullptr);
    dc.ReleaseOutputDC();
    CHECK(dc.m_hDC == output);

    // The viewport belongs to the attribute DC and is not recorded.
    CHECK(dc.SetViewportOrg(5, 6) == CPoint(0, 0));
    CHECK(dc.OffsetViewportOrg(2, 3) == CPoint(5, 6) && device.Origin() == CPoint(7, 9));
    dc.SetMapMode(MM_ANISOTROPIC);
    CHECK(::GetMapMode(device) == MM_ANISOTROPIC);
    dc.SetWindowExt(100, 100);
    dc.SetViewportExt(200, 300);
    CHECK(dc.ScaleViewportExt(1, 2, 1, 3) == CSize(200, 300) && dc.GetViewportExt() == CSize(100, 100));
    dc.SetMapMode(MM_TEXT);
    dc.SetViewportOrg(0, 0);

    ::IntersectClipRect(device, 0, 0, 150, 100);
    CRect box;
    CHECK(dc.GetClipBox(box) == SIMPLEREGION && box == CRect(0, 0, 150, 100));
    CHECK(dc.PtVisible(1, 1) && !dc.PtVisible(-10, 1) && !dc.PtVisible(CPoint(160, 5)));
    CHECK(dc.RectVisible(CRect(0, 0, 5, 5)) && dc.RectVisible(CRect(-10, -10, -5, -5)));

    HMETAFILE file = dc.Close();
    CHECK(file && !dc.m_hDC && !dc.m_hAttribDC);
    int viewports = 0;
    ::EnumMetaFile(nullptr, file, CountViewport, reinterpret_cast<LPARAM>(&viewports));
    CHECK(viewports == 0);
    ::DeleteMetaFile(file);
    CHECK(!dc.Close() && !dc.CloseEnhanced());
}

static void WithoutAttributeDC() {
    MetaFile dc;
    CHECK(dc.Create());
    dc.SetViewportOrg(5, 6);
    dc.SetViewportExt(10, 20);
    CRect box(7, 7, 7, 7);
    CHECK(dc.GetClipBox(box) == ERROR && box == CRect(7, 7, 7, 7) && !dc.PtVisible(1, 1) && dc.RectVisible(box));
    CHECK(dc.TextOut(1, 2, L"text", 4));
    CHECK(Throws([&] { dc.TabbedTextOut(1, 2, L"a\tb", 3, 0, nullptr, 0); }));
    HMETAFILE file = dc.Close();
    int viewports = 0;
    ::EnumMetaFile(nullptr, file, CountViewport, reinterpret_cast<LPARAM>(&viewports));
    CHECK(viewports == 2);
    ::DeleteMetaFile(file);
}

static void Text() {
    MemoryDC device;
    MetaFile dc;
    CHECK(dc.CreateEnhanced(nullptr, nullptr, nullptr, nullptr));
    dc.SetAttribDC(device);
    int widths[] = {5, 6, 7};
    CRect rect(0, 0, 200, 100);

    // Only text at the current position moves it.
    dc.MoveTo(100, 50);
    CHECK(device.Position() == CPoint(100, 50));
    CHECK(dc.TextOut(3, 4, L"abc", 3) && dc.ExtTextOut(3, 5, 0, nullptr, L"abc", 3, nullptr));
    dc.DrawText(L"abc", 3, rect, DT_LEFT);
    CHECK(device.Position() == CPoint(100, 50));

    dc.SetTextAlign(TA_UPDATECP);
    CHECK(::GetTextAlign(device) == TA_UPDATECP);
    CHECK(dc.TextOut(3, 6, L"abc", 3) && device.Position() == CPoint(100 + device.Width(L"abc") - device.Overhang(), 50));
    dc.MoveTo(100, 50);
    CHECK(dc.ExtTextOut(3, 7, 0, nullptr, L"abc", 3, widths) && device.Position() == CPoint(118, 50));
    CHECK(Throws([&] { dc.ExtTextOut(3, 7, 0, nullptr, L"abc", 3, nullptr); }));

    // Measured in one line, although the text would need more.
    dc.MoveTo(100, 50);
    CRect measured(0, 0, 10, 100);
    const int height = ::DrawTextW(device, L"abc def ghi", 11, measured, DT_SINGLELINE | DT_CALCRECT);
    rect = CRect(0, 0, 10, 100);
    CHECK(dc.DrawText(L"abc def ghi", 11, rect, DT_WORDBREAK) == height);
    CHECK(device.Position() == CPoint(100 + measured.Width(), 50) && rect == CRect(0, 0, 10, 100));
    dc.MoveTo(100, 50);
    wchar_t text[] = L"abc def ghi";
    CHECK(dc.DrawTextEx(text, 11, rect, DT_WORDBREAK, nullptr) == height && device.Position().x == 100 + measured.Width());

    // The direction depends on the alignment.
    dc.MoveTo(100, 50);
    dc.AdjustCP(7);
    CHECK(device.Position() == CPoint(107, 50));
    dc.SetTextAlign(TA_RIGHT | TA_UPDATECP);
    dc.AdjustCP(7);
    CHECK(device.Position() == CPoint(100, 50));
    dc.SetTextAlign(TA_CENTER | TA_UPDATECP);
    dc.AdjustCP(7);
    CHECK(device.Position() == CPoint(100, 50));
    dc.SetTextAlign(TA_LEFT);

    CHECK(Throws([&] { dc.TextOut(0, 0, nullptr, 0); }) && Throws([&] { dc.ExtTextOut(0, 0, 0, nullptr, nullptr, 0, nullptr); }));
    CHECK(Throws([&] { dc.DrawText(nullptr, 0, rect, 0); }) && Throws([&] { dc.DrawText(L"a", 1, static_cast<LPRECT>(nullptr), 0); }));
    CHECK(Throws([&] { dc.TabbedTextOut(0, 0, nullptr, 0, 0, nullptr, 0); }));
    ::DeleteEnhMetaFile(dc.CloseEnhanced());
}

static std::vector<CPoint> TabbedPositions(HDC device, int count, int* stops, int origin, CSize& size) {
    MetaFile dc;
    dc.CreateEnhanced(nullptr, nullptr, nullptr, nullptr);
    dc.SetAttribDC(device);
    size = dc.TabbedTextOut(7, 2, L"a\tb\tc", 5, count, stops, origin);
    HENHMETAFILE file = dc.CloseEnhanced();
    std::vector<CPoint> positions;
    ::EnumEnhMetaFile(nullptr, file, CollectText, &positions, nullptr);
    ::DeleteEnhMetaFile(file);
    return positions;
}

static void Tabs() {
    MemoryDC device;
    CSize size;
    TEXTMETRICW metrics = {};
    ::GetTextMetricsW(device, &metrics);
    const int regular = 8 * metrics.tmAveCharWidth;
    int stops[] = {300, 200, 900};

    std::vector<CPoint> found = TabbedPositions(device, 0, nullptr, 0, size);
    CHECK(found.size() == 3 && found[0] == CPoint(7, 2) && found[1] == CPoint(regular, 2) && found[2] == CPoint(2 * regular, 2));
    CHECK(size == CSize(2 * regular + device.Width(L"c") - 7, 0));
    found = TabbedPositions(device, 1, stops, 0, size);
    CHECK(found.size() == 3 && found[1] == CPoint(300, 2) && found[2] == CPoint(600, 2));
    found = TabbedPositions(device, 1, stops, 50, size);
    CHECK(found.size() == 3 && found[1] == CPoint(350, 2) && found[2] == CPoint(650, 2));
    found = TabbedPositions(device, 3, stops, 50, size);
    CHECK(found.size() == 3 && found[1] == CPoint(350, 2) && found[2] == CPoint(950, 2));
    // Regular distances after the last stop.
    found = TabbedPositions(device, 2, stops, 0, size);
    const int end = 300 + device.Width(L"b");
    CHECK(found.size() == 3 && found[1] == CPoint(300, 2) && found[2] == CPoint((end / regular + 1) * regular, 2));

    MetaFile dc;
    dc.Create();
    dc.SetAttribDC(device);
    CHECK(dc.TabbedTextOut(7, 2, L"", 0, 0, nullptr, 0) == CSize(0, 0));
    ::DeleteMetaFile(dc.Close());
}

static void Escapes() {
    MemoryDC device;
    MetaFile dc;
    dc.Create();
    CHECK(dc.Escape(MFCOMMENT, 4, "abcd", nullptr) > 0);
    dc.SetAttribDC(device);
    CHECK(dc.Escape(MFCOMMENT, 4, "abcd", nullptr) > 0);
    int escape = PASSTHROUGH;
    const char* input = reinterpret_cast<const char*>(&escape);
    CHECK(dc.Escape(QUERYESCSUPPORT, sizeof(escape), input, nullptr) == ::Escape(device, QUERYESCSUPPORT, sizeof(escape), input, nullptr));
    ::DeleteMetaFile(dc.Close());
}

static void Files() {
    wchar_t folder[MAX_PATH], name[MAX_PATH];
    ::GetTempPathW(MAX_PATH, folder);
    ::GetTempFileNameW(folder, L"mfd", 0, name);
    ::DeleteFileW(name);
    MemoryDC device;
    HDC output;
    {
        MetaFile dc;
        CHECK(dc.Create(name));
        output = dc.m_hDC;
        dc.SetAttribDC(device);
        dc.TextOut(1, 1, L"text", 4);
    }
    CHECK(::GetObjectType(output) == 0 && ::GetObjectType(device) == OBJ_MEMDC);
    CHECK(::GetFileAttributesW(name) != INVALID_FILE_ATTRIBUTES);
    ::DeleteFileW(name);

    MetaFile dc;
    CDC reference;
    reference.Attach(::CreateCompatibleDC(nullptr));
    CHECK(dc.CreateEnhanced(&reference, name, CRect(0, 0, 1000, 1000), L"Program\0Picture\0"));
    dc.LineTo(20, 20);
    HENHMETAFILE file = dc.CloseEnhanced();
    CHECK(file && !dc.m_hDC && ::GetFileAttributesW(name) != INVALID_FILE_ATTRIBUTES);
    wchar_t description[40] = {};
    CHECK(::GetEnhMetaFileDescriptionW(file, 40, description) > 0 && !lstrcmpW(description, L"Program"));
    ::DeleteEnhMetaFile(file);
    ::DeleteFileW(name);
    CHECK(!dc.Create(L"Q:\\no such folder\\picture.wmf") && !dc.m_hDC);
}

// CDC changes its state in both DCs and asks the attribute DC.
static void TwoDCs() {
    MemoryDC output, device;
    CDC dc;
    dc.m_hDC = output;
    dc.m_hAttribDC = device;
    dc.MoveTo(10, 11);
    CHECK(output.Position() == CPoint(10, 11) && device.Position() == CPoint(10, 11));
    CHECK(dc.LineTo(20, 21) && output.Position() == CPoint(20, 21) && device.Position() == CPoint(20, 21));
    POINT points[] = {{1, 2}, {3, 4}, {5, 6}};
    CHECK(dc.PolylineTo(points, 3) && device.Position() == CPoint(5, 6));
    dc.SetBkMode(TRANSPARENT);
    CHECK(::GetBkMode(output) == TRANSPARENT && dc.GetBkMode() == TRANSPARENT);
    dc.SetROP2(R2_NOT);
    CHECK(::GetROP2(output) == R2_NOT && dc.GetROP2() == R2_NOT);
    dc.SetTextAlign(TA_RIGHT);
    CHECK(::GetTextAlign(output) == TA_RIGHT && dc.GetTextAlign() == TA_RIGHT);
    dc.SetPolyFillMode(WINDING);
    CHECK(::GetPolyFillMode(output) == WINDING && dc.GetPolyFillMode() == WINDING);
    CPen pen(PS_SOLID, 1, RGB(1, 2, 3));
    CPen* previous = dc.SelectObject(&pen);
    CHECK(previous && ::GetCurrentObject(output, OBJ_PEN) == pen.m_hObject && dc.GetCurrentPen() == &pen);
    dc.SelectObject(previous);
    CRgn region;
    region.CreateRectRgn(5, 5, 90, 90);
    CRect box;
    CHECK(dc.SelectClipRgn(&region) == SIMPLEREGION && ::GetClipBox(device, box) == SIMPLEREGION && box == CRect(5, 5, 90, 90));
    CHECK(dc.IntersectClipRect(0, 0, 50, 50) == SIMPLEREGION && ::GetClipBox(device, box) && box == CRect(5, 5, 50, 50));
    CHECK(dc.OffsetClipRgn(3, 4) == SIMPLEREGION && ::GetClipBox(output, box) && box == CRect(8, 9, 53, 54));
    dc.SelectClipRgn(nullptr);

    // Sizes depend on the extents only.
    dc.SetMapMode(MM_ANISOTROPIC);
    dc.SetWindowExt(25, 30);
    dc.SetViewportExt(50, -90);
    dc.SetViewportOrg(17, 33);
    CSize size(100, 100);
    dc.DPtoLP(&size);
    CHECK(size == CSize(50, 33));
    dc.LPtoDP(&size);
    CHECK(size == CSize(100, 99));
    dc.SetMapMode(MM_LOMETRIC);
    size = CSize(100, 200);
    dc.HIMETRICtoLP(&size);
    CHECK(abs(size.cx - 10) <= 5 && abs(size.cy - 20) <= 5 && dc.GetMapMode() == MM_LOMETRIC);
    dc.m_hDC = dc.m_hAttribDC = nullptr;
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0));
    AttributeDC();
    WithoutAttributeDC();
    Text();
    Tabs();
    Escapes();
    Files();
    TwoDCs();
    printf("metafile DC: %d checks, %d failed\n", g_checks, g_failed);
    ::TerminateProcess(::GetCurrentProcess(), g_failed != 0);
}
