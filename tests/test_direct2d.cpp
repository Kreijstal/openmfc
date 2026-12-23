// Independent x64 client of the Direct2D classes. Stand-in COM objects record what the
// library asks of them; at the end a real target draws into a bitmap.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <afxrendertarget.h>

#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <type_traits>
#include <utility>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n%s\n", __LINE__, #test, calls.c_str()); std::exit(1); } } while (0)

HRESULT result = S_OK;      // what the stand-in objects return
std::string calls;           // what they were asked to do
std::map<const void*, std::string> names;

template <class... T> std::string Format(const char* format, T... args) {
    char text[512];
    std::snprintf(text, sizeof text, format, args...);
    return text;
}
std::string Name(const void* object) {
    if (!object) return "null";
    auto found = names.find(object);
    return found == names.end() ? "?" : found->second;
}
std::string Floats(const void* data, size_t bytes) {
    if (!data) return "null";
    std::string text = "{";
    for (size_t i = 0; i < bytes / 4; ++i) {
        float value = static_cast<const float*>(data)[i];
        int whole = static_cast<const int*>(data)[i];
        text += (i ? " " : "") + (whole && whole > -1000 && whole < 100000 ? Format("#%d", whole) : Format("%g", value));
    }
    return text + "}";
}
std::string Text(float value) { return Format("%g", value); }
std::string Text(unsigned long long value) { return Format("%llu", value); }
std::string Text(UINT32 value) { return Format("%u", value); }
std::string Text(int value) { return Format("%d", value); }
std::string Text(long value) { return Format("%lx", value); }
std::string Text(const IUnknown* object) { return Name(object); }
std::string Text(const wchar_t* text) { return text ? Format("'%ls'", text) : "null"; }
std::string Text(const void* data) { return data ? "data" : "null"; }
std::string Text(const D2D1_LAYER_PARAMETERS* p) { return p ? Floats(&p->contentBounds, 16) + Name(p->geometricMask) + Format("%g", p->opacity) : "null"; }
std::string Text(const DWRITE_GLYPH_RUN* p) { return p ? Format("glyphs %g %u", p->fontEmSize, p->glyphCount) : "null"; }
template <class T> std::enable_if_t<std::is_class_v<T> && !std::is_base_of_v<IUnknown, T>, std::string> Text(const T* data) { return Floats(data, sizeof(T)); }
template <class T> std::enable_if_t<!std::is_class_v<T> && !std::is_same_v<T, wchar_t> && !std::is_same_v<T, void>, std::string> Text(T* out) { return out ? "out" : "null"; }
template <class T> std::enable_if_t<std::is_class_v<T>, std::string> Text(const T& data) { return Floats(&data, sizeof(T)); }
template <class T> std::enable_if_t<std::is_enum_v<T>, std::string> Text(T value) { return Format("%d", int(value)); }

template <class T> void Fill(T* out) {
    if (!out) return;
    if constexpr (std::is_floating_point_v<T>) *out = 1.5f;
    else if constexpr (std::is_class_v<T>) for (size_t i = 0; i < sizeof(T) / 4; ++i) reinterpret_cast<float*>(out)[i] = i + 1.5f;
    else *out = static_cast<T>(2);
}

// Implements IUnknown and the factory function for every stand-in.
template <class Interface> struct Fake : Interface {
    ULONG references = 1;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void** out) override { Say("QueryInterface"); *out = nullptr; return E_NOINTERFACE; }
    ULONG STDMETHODCALLTYPE AddRef() override { Say("AddRef"); return ++references; }
    ULONG STDMETHODCALLTYPE Release() override { Say("Release"); return --references; }
    void Say(const char* what) const { calls += Name(this) + "." + what + ";"; }
    template <class... T> void Log(const char* method, const T&... args) const {
        std::string line;
        ((line += (line.empty() ? "" : ", ") + Text(args)), ...);
        calls += Name(this) + "." + method + "(" + line + ");";
    }
};
template <class Interface> struct Resource : Fake<Interface> {
    void STDMETHODCALLTYPE GetFactory(ID2D1Factory** out) const override { this->Say("GetFactory"); *out = nullptr; }
};
// For objects that the library only passes on.
struct Opaque : Fake<IUnknown> {};
template <class T> T* Pass(const char* name) {
    auto* object = new Opaque;
    names[object] = name;
    return reinterpret_cast<T*>(static_cast<IUnknown*>(object));
}
struct Target; struct Sink; struct MeshObject; struct Layer;
void Make(ID2D1BitmapRenderTarget** out); void Make(ID2D1GeometrySink** out); void Make(ID2D1Mesh** out); void Make(ID2D1Layer** out);
template <class T> void Make(T** out) { if (out && SUCCEEDED(result)) *out = Pass<T>("made"); }

struct Target : Resource<ID2D1BitmapRenderTarget> {
    HRESULT STDMETHODCALLTYPE CreateBitmap(D2D1_SIZE_U size, const void *srcData, UINT32 pitch, const D2D1_BITMAP_PROPERTIES *bitmapProperties, ID2D1Bitmap **bitmap) override { Log("CreateBitmap", size, srcData, pitch, bitmapProperties, bitmap); Make(bitmap); return result; }
    HRESULT STDMETHODCALLTYPE CreateBitmapFromWicBitmap(IWICBitmapSource *wicBitmapSource, const D2D1_BITMAP_PROPERTIES *bitmapProperties, ID2D1Bitmap **bitmap) override { Log("CreateBitmapFromWicBitmap", wicBitmapSource, bitmapProperties, bitmap); Make(bitmap); return result; }
    HRESULT STDMETHODCALLTYPE CreateSharedBitmap(REFIID riid, void *data, const D2D1_BITMAP_PROPERTIES *bitmapProperties, ID2D1Bitmap **bitmap) override { Log("CreateSharedBitmap", riid, data, bitmapProperties, bitmap); Make(bitmap); return result; }
    HRESULT STDMETHODCALLTYPE CreateBitmapBrush(ID2D1Bitmap *bitmap, const D2D1_BITMAP_BRUSH_PROPERTIES *bitmapBrushProperties, const D2D1_BRUSH_PROPERTIES *brushProperties, ID2D1BitmapBrush **bitmapBrush) override { Log("CreateBitmapBrush", bitmap, bitmapBrushProperties, brushProperties, bitmapBrush); Make(bitmapBrush); return result; }
    HRESULT STDMETHODCALLTYPE CreateSolidColorBrush(const D2D1_COLOR_F *color, const D2D1_BRUSH_PROPERTIES *brushProperties, ID2D1SolidColorBrush **solidColorBrush) override { Log("CreateSolidColorBrush", color, brushProperties, solidColorBrush); Make(solidColorBrush); return result; }
    HRESULT STDMETHODCALLTYPE CreateGradientStopCollection(const D2D1_GRADIENT_STOP *gradientStops, UINT32 gradientStopsCount, D2D1_GAMMA colorInterpolationGamma, D2D1_EXTEND_MODE extendMode, ID2D1GradientStopCollection **gradientStopCollection) override { Log("CreateGradientStopCollection", gradientStops, gradientStopsCount, colorInterpolationGamma, extendMode, gradientStopCollection); Make(gradientStopCollection); return result; }
    HRESULT STDMETHODCALLTYPE CreateLinearGradientBrush(const D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES *linearGradientBrushProperties, const D2D1_BRUSH_PROPERTIES *brushProperties, ID2D1GradientStopCollection *gradientStopCollection, ID2D1LinearGradientBrush **linearGradientBrush) override { Log("CreateLinearGradientBrush", linearGradientBrushProperties, brushProperties, gradientStopCollection, linearGradientBrush); Make(linearGradientBrush); return result; }
    HRESULT STDMETHODCALLTYPE CreateRadialGradientBrush(const D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES *radialGradientBrushProperties, const D2D1_BRUSH_PROPERTIES *brushProperties, ID2D1GradientStopCollection *gradientStopCollection, ID2D1RadialGradientBrush **radialGradientBrush) override { Log("CreateRadialGradientBrush", radialGradientBrushProperties, brushProperties, gradientStopCollection, radialGradientBrush); Make(radialGradientBrush); return result; }
    HRESULT STDMETHODCALLTYPE CreateCompatibleRenderTarget(const D2D1_SIZE_F *desiredSize, const D2D1_SIZE_U *desiredPixelSize, const D2D1_PIXEL_FORMAT *desiredFormat, D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS options, ID2D1BitmapRenderTarget **bitmapRenderTarget) override { Log("CreateCompatibleRenderTarget", desiredSize, desiredPixelSize, desiredFormat, options, bitmapRenderTarget); Make(bitmapRenderTarget); return result; }
    HRESULT STDMETHODCALLTYPE CreateLayer(const D2D1_SIZE_F *size, ID2D1Layer **layer) override { Log("CreateLayer", size, layer); Make(layer); return result; }
    HRESULT STDMETHODCALLTYPE CreateMesh(ID2D1Mesh **mesh) override { Log("CreateMesh", mesh); Make(mesh); return result; }
    void STDMETHODCALLTYPE DrawLine(D2D1_POINT_2F point0, D2D1_POINT_2F point1, ID2D1Brush *brush, FLOAT strokeWidth, ID2D1StrokeStyle *strokeStyle) override { Log("DrawLine", point0, point1, brush, strokeWidth, strokeStyle); }
    void STDMETHODCALLTYPE DrawRectangle(const D2D1_RECT_F *rect, ID2D1Brush *brush, FLOAT strokeWidth, ID2D1StrokeStyle *strokeStyle) override { Log("DrawRectangle", rect, brush, strokeWidth, strokeStyle); }
    void STDMETHODCALLTYPE FillRectangle(const D2D1_RECT_F *rect, ID2D1Brush *brush) override { Log("FillRectangle", rect, brush); }
    void STDMETHODCALLTYPE DrawRoundedRectangle(const D2D1_ROUNDED_RECT *roundedRect, ID2D1Brush *brush, FLOAT strokeWidth, ID2D1StrokeStyle *strokeStyle) override { Log("DrawRoundedRectangle", roundedRect, brush, strokeWidth, strokeStyle); }
    void STDMETHODCALLTYPE FillRoundedRectangle(const D2D1_ROUNDED_RECT *roundedRect, ID2D1Brush *brush) override { Log("FillRoundedRectangle", roundedRect, brush); }
    void STDMETHODCALLTYPE DrawEllipse(const D2D1_ELLIPSE *ellipse, ID2D1Brush *brush, FLOAT strokeWidth, ID2D1StrokeStyle *strokeStyle) override { Log("DrawEllipse", ellipse, brush, strokeWidth, strokeStyle); }
    void STDMETHODCALLTYPE FillEllipse(const D2D1_ELLIPSE *ellipse, ID2D1Brush *brush) override { Log("FillEllipse", ellipse, brush); }
    void STDMETHODCALLTYPE DrawGeometry(ID2D1Geometry *geometry, ID2D1Brush *brush, FLOAT strokeWidth, ID2D1StrokeStyle *strokeStyle) override { Log("DrawGeometry", geometry, brush, strokeWidth, strokeStyle); }
    void STDMETHODCALLTYPE FillGeometry(ID2D1Geometry *geometry, ID2D1Brush *brush, ID2D1Brush *opacityBrush) override { Log("FillGeometry", geometry, brush, opacityBrush); }
    void STDMETHODCALLTYPE FillMesh(ID2D1Mesh *mesh, ID2D1Brush *brush) override { Log("FillMesh", mesh, brush); }
    void STDMETHODCALLTYPE FillOpacityMask(ID2D1Bitmap *opacityMask, ID2D1Brush *brush, D2D1_OPACITY_MASK_CONTENT content, const D2D1_RECT_F *destinationRectangle, const D2D1_RECT_F *sourceRectangle) override { Log("FillOpacityMask", opacityMask, brush, content, destinationRectangle, sourceRectangle); }
    void STDMETHODCALLTYPE DrawBitmap(ID2D1Bitmap *bitmap, const D2D1_RECT_F *destinationRectangle, FLOAT opacity, D2D1_BITMAP_INTERPOLATION_MODE interpolationMode, const D2D1_RECT_F *sourceRectangle) override { Log("DrawBitmap", bitmap, destinationRectangle, opacity, interpolationMode, sourceRectangle); }
    void STDMETHODCALLTYPE DrawText(const WCHAR *string, UINT32 stringLength, IDWriteTextFormat *textFormat, const D2D1_RECT_F *layoutRect, ID2D1Brush *defaultFillBrush, D2D1_DRAW_TEXT_OPTIONS options, DWRITE_MEASURING_MODE measuringMode) override { Log("DrawText", string, stringLength, textFormat, layoutRect, defaultFillBrush, options, measuringMode); }
    void STDMETHODCALLTYPE DrawTextLayout(D2D1_POINT_2F origin, IDWriteTextLayout *textLayout, ID2D1Brush *defaultFillBrush, D2D1_DRAW_TEXT_OPTIONS options) override { Log("DrawTextLayout", origin, textLayout, defaultFillBrush, options); }
    void STDMETHODCALLTYPE DrawGlyphRun(D2D1_POINT_2F baselineOrigin, const DWRITE_GLYPH_RUN *glyphRun, ID2D1Brush *foregroundBrush, DWRITE_MEASURING_MODE measuringMode) override { Log("DrawGlyphRun", baselineOrigin, glyphRun, foregroundBrush, measuringMode); }
    void STDMETHODCALLTYPE SetTransform(const D2D1_MATRIX_3X2_F *transform) override { Log("SetTransform", transform); }
    void STDMETHODCALLTYPE GetTransform(D2D1_MATRIX_3X2_F *transform) const override { Log("GetTransform", transform); Fill(transform); }
    void STDMETHODCALLTYPE SetAntialiasMode(D2D1_ANTIALIAS_MODE antialiasMode) override { Log("SetAntialiasMode", antialiasMode); }
    D2D1_ANTIALIAS_MODE STDMETHODCALLTYPE GetAntialiasMode() const override { Log("GetAntialiasMode"); return D2D1_ANTIALIAS_MODE_ALIASED; }
    void STDMETHODCALLTYPE SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE textAntialiasMode) override { Log("SetTextAntialiasMode", textAntialiasMode); }
    D2D1_TEXT_ANTIALIAS_MODE STDMETHODCALLTYPE GetTextAntialiasMode() const override { Log("GetTextAntialiasMode"); return D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE; }
    void STDMETHODCALLTYPE SetTextRenderingParams(IDWriteRenderingParams *textRenderingParams) override { Log("SetTextRenderingParams", textRenderingParams); }
    void STDMETHODCALLTYPE GetTextRenderingParams(IDWriteRenderingParams **textRenderingParams) const override { Log("GetTextRenderingParams", textRenderingParams); Make(textRenderingParams); }
    void STDMETHODCALLTYPE SetTags(D2D1_TAG tag1, D2D1_TAG tag2) override { Log("SetTags", tag1, tag2); }
    void STDMETHODCALLTYPE GetTags(D2D1_TAG *tag1, D2D1_TAG *tag2) const override { Log("GetTags", tag1, tag2); if (tag1) *tag1 = 71; if (tag2) *tag2 = 72; }
    void STDMETHODCALLTYPE PushLayer(const D2D1_LAYER_PARAMETERS *layerParameters, ID2D1Layer *layer) override { Log("PushLayer", layerParameters, layer); }
    void STDMETHODCALLTYPE PopLayer() override { Log("PopLayer"); }
    HRESULT STDMETHODCALLTYPE Flush(D2D1_TAG *tag1, D2D1_TAG *tag2) override { Log("Flush", tag1, tag2); if (tag1) *tag1 = 71; if (tag2) *tag2 = 72; return result; }
    void STDMETHODCALLTYPE SaveDrawingState(ID2D1DrawingStateBlock *drawingStateBlock) const override { Log("SaveDrawingState", drawingStateBlock); }
    void STDMETHODCALLTYPE RestoreDrawingState(ID2D1DrawingStateBlock *drawingStateBlock) override { Log("RestoreDrawingState", drawingStateBlock); }
    void STDMETHODCALLTYPE PushAxisAlignedClip(const D2D1_RECT_F *clipRect, D2D1_ANTIALIAS_MODE antialiasMode) override { Log("PushAxisAlignedClip", clipRect, antialiasMode); }
    void STDMETHODCALLTYPE PopAxisAlignedClip() override { Log("PopAxisAlignedClip"); }
    void STDMETHODCALLTYPE Clear(const D2D1_COLOR_F *clearColor) override { Log("Clear", clearColor); }
    void STDMETHODCALLTYPE BeginDraw() override { Log("BeginDraw"); }
    HRESULT STDMETHODCALLTYPE EndDraw(D2D1_TAG *tag1, D2D1_TAG *tag2) override { Log("EndDraw", tag1, tag2); if (tag1) *tag1 = 71; if (tag2) *tag2 = 72; return result; }
    D2D1_PIXEL_FORMAT STDMETHODCALLTYPE GetPixelFormat() const override { Log("GetPixelFormat"); return {DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE}; }
    void STDMETHODCALLTYPE SetDpi(FLOAT dpiX, FLOAT dpiY) override { Log("SetDpi", dpiX, dpiY); }
    void STDMETHODCALLTYPE GetDpi(FLOAT *dpiX, FLOAT *dpiY) const override { Log("GetDpi", dpiX, dpiY); Fill(dpiX); Fill(dpiY); }
    D2D1_SIZE_F STDMETHODCALLTYPE GetSize() const override { Log("GetSize"); return {11, 12}; }
    D2D1_SIZE_U STDMETHODCALLTYPE GetPixelSize() const override { Log("GetPixelSize"); return {21, 22}; }
    UINT32 STDMETHODCALLTYPE GetMaximumBitmapSize() const override { Log("GetMaximumBitmapSize"); return 4096; }
    BOOL STDMETHODCALLTYPE IsSupported(const D2D1_RENDER_TARGET_PROPERTIES *renderTargetProperties) const override { Log("IsSupported", renderTargetProperties); return TRUE; }
    HRESULT STDMETHODCALLTYPE GetBitmap(ID2D1Bitmap **bitmap) override { Log("GetBitmap", bitmap); Make(bitmap); return result; }
};
struct Path : Resource<ID2D1PathGeometry> {
    HRESULT STDMETHODCALLTYPE GetBounds(const D2D1_MATRIX_3X2_F *worldTransform, D2D1_RECT_F *bounds) const override { Log("GetBounds", worldTransform, bounds); Fill(bounds); return result; }
    HRESULT STDMETHODCALLTYPE GetWidenedBounds(FLOAT strokeWidth, ID2D1StrokeStyle *strokeStyle, const D2D1_MATRIX_3X2_F *worldTransform, FLOAT flatteningTolerance, D2D1_RECT_F *bounds) const override { Log("GetWidenedBounds", strokeWidth, strokeStyle, worldTransform, flatteningTolerance, bounds); Fill(bounds); return result; }
    HRESULT STDMETHODCALLTYPE StrokeContainsPoint(D2D1_POINT_2F point, FLOAT strokeWidth, ID2D1StrokeStyle *strokeStyle, const D2D1_MATRIX_3X2_F *worldTransform, FLOAT flatteningTolerance, BOOL *contains) const override { Log("StrokeContainsPoint", point, strokeWidth, strokeStyle, worldTransform, flatteningTolerance, contains); Fill(contains); return result; }
    HRESULT STDMETHODCALLTYPE FillContainsPoint(D2D1_POINT_2F point, const D2D1_MATRIX_3X2_F *worldTransform, FLOAT flatteningTolerance, BOOL *contains) const override { Log("FillContainsPoint", point, worldTransform, flatteningTolerance, contains); Fill(contains); return result; }
    HRESULT STDMETHODCALLTYPE CompareWithGeometry(ID2D1Geometry *inputGeometry, const D2D1_MATRIX_3X2_F *inputGeometryTransform, FLOAT flatteningTolerance, D2D1_GEOMETRY_RELATION *relation) const override { Log("CompareWithGeometry", inputGeometry, inputGeometryTransform, flatteningTolerance, relation); Fill(relation); return result; }
    HRESULT STDMETHODCALLTYPE Simplify(D2D1_GEOMETRY_SIMPLIFICATION_OPTION simplificationOption, const D2D1_MATRIX_3X2_F *worldTransform, FLOAT flatteningTolerance, ID2D1SimplifiedGeometrySink *geometrySink) const override { Log("Simplify", simplificationOption, worldTransform, flatteningTolerance, geometrySink); return result; }
    HRESULT STDMETHODCALLTYPE Tessellate(const D2D1_MATRIX_3X2_F *worldTransform, FLOAT flatteningTolerance, ID2D1TessellationSink *tessellationSink) const override { Log("Tessellate", worldTransform, flatteningTolerance, tessellationSink); return result; }
    HRESULT STDMETHODCALLTYPE CombineWithGeometry(ID2D1Geometry *inputGeometry, D2D1_COMBINE_MODE combineMode, const D2D1_MATRIX_3X2_F *inputGeometryTransform, FLOAT flatteningTolerance, ID2D1SimplifiedGeometrySink *geometrySink) const override { Log("CombineWithGeometry", inputGeometry, combineMode, inputGeometryTransform, flatteningTolerance, geometrySink); return result; }
    HRESULT STDMETHODCALLTYPE Outline(const D2D1_MATRIX_3X2_F *worldTransform, FLOAT flatteningTolerance, ID2D1SimplifiedGeometrySink *geometrySink) const override { Log("Outline", worldTransform, flatteningTolerance, geometrySink); return result; }
    HRESULT STDMETHODCALLTYPE ComputeArea(const D2D1_MATRIX_3X2_F *worldTransform, FLOAT flatteningTolerance, FLOAT *area) const override { Log("ComputeArea", worldTransform, flatteningTolerance, area); Fill(area); return result; }
    HRESULT STDMETHODCALLTYPE ComputeLength(const D2D1_MATRIX_3X2_F *worldTransform, FLOAT flatteningTolerance, FLOAT *length) const override { Log("ComputeLength", worldTransform, flatteningTolerance, length); Fill(length); return result; }
    HRESULT STDMETHODCALLTYPE ComputePointAtLength(FLOAT length, const D2D1_MATRIX_3X2_F *worldTransform, FLOAT flatteningTolerance, D2D1_POINT_2F *point, D2D1_POINT_2F *unitTangentVector) const override { Log("ComputePointAtLength", length, worldTransform, flatteningTolerance, point, unitTangentVector); Fill(point); Fill(unitTangentVector); return result; }
    HRESULT STDMETHODCALLTYPE Widen(FLOAT strokeWidth, ID2D1StrokeStyle *strokeStyle, const D2D1_MATRIX_3X2_F *worldTransform, FLOAT flatteningTolerance, ID2D1SimplifiedGeometrySink *geometrySink) const override { Log("Widen", strokeWidth, strokeStyle, worldTransform, flatteningTolerance, geometrySink); return result; }
    HRESULT STDMETHODCALLTYPE Open(ID2D1GeometrySink **geometrySink) override { Log("Open", geometrySink); Make(geometrySink); return result; }
    HRESULT STDMETHODCALLTYPE Stream(ID2D1GeometrySink *geometrySink) const override { Log("Stream", geometrySink); return result; }
    HRESULT STDMETHODCALLTYPE GetSegmentCount(UINT32 *count) const override { Log("GetSegmentCount", count); Fill(count); return result; }
    HRESULT STDMETHODCALLTYPE GetFigureCount(UINT32 *count) const override { Log("GetFigureCount", count); Fill(count); return result; }
};
struct Sink : Fake<ID2D1GeometrySink> {
    void STDMETHODCALLTYPE SetFillMode(D2D1_FILL_MODE fillMode) override { Log("SetFillMode", fillMode); }
    void STDMETHODCALLTYPE SetSegmentFlags(D2D1_PATH_SEGMENT vertexFlags) override { Log("SetSegmentFlags", vertexFlags); }
    void STDMETHODCALLTYPE BeginFigure(D2D1_POINT_2F startPoint, D2D1_FIGURE_BEGIN figureBegin) override { Log("BeginFigure", startPoint, figureBegin); }
    void STDMETHODCALLTYPE AddLines(const D2D1_POINT_2F *points, UINT32 pointsCount) override { Log("AddLines", points, pointsCount); }
    void STDMETHODCALLTYPE AddBeziers(const D2D1_BEZIER_SEGMENT *beziers, UINT32 beziersCount) override { Log("AddBeziers", beziers, beziersCount); }
    void STDMETHODCALLTYPE EndFigure(D2D1_FIGURE_END figureEnd) override { Log("EndFigure", figureEnd); }
    HRESULT STDMETHODCALLTYPE Close() override { Log("Close"); return result; }
    void STDMETHODCALLTYPE AddLine(D2D1_POINT_2F point) override { Log("AddLine", point); }
    void STDMETHODCALLTYPE AddBezier(const D2D1_BEZIER_SEGMENT *bezier) override { Log("AddBezier", bezier); }
    void STDMETHODCALLTYPE AddQuadraticBezier(const D2D1_QUADRATIC_BEZIER_SEGMENT *bezier) override { Log("AddQuadraticBezier", bezier); }
    void STDMETHODCALLTYPE AddQuadraticBeziers(const D2D1_QUADRATIC_BEZIER_SEGMENT *beziers, UINT32 beziersCount) override { Log("AddQuadraticBeziers", beziers, beziersCount); }
    void STDMETHODCALLTYPE AddArc(const D2D1_ARC_SEGMENT *arc) override { Log("AddArc", arc); }
};
struct MeshObject : Resource<ID2D1Mesh> {
    HRESULT STDMETHODCALLTYPE Open(ID2D1TessellationSink **tessellationSink) override { Log("Open", tessellationSink); Make(tessellationSink); return result; }
};
struct Layer : Resource<ID2D1Layer> {
    D2D1_SIZE_F STDMETHODCALLTYPE GetSize() const override { Log("GetSize"); return {11, 12}; }
};
template <class T> T* New(const char* name) { auto* object = new T; names[object] = name; return object; }
#define MAKE(Interface, Class) void Make(Interface** out) { if (out && SUCCEEDED(result)) *out = New<Class>("made"); }
MAKE(ID2D1BitmapRenderTarget, Target)
MAKE(ID2D1GeometrySink, Sink)
MAKE(ID2D1Mesh, MeshObject)
MAKE(ID2D1Layer, Layer)


// The calls since the last question.
std::string Calls() { return std::exchange(calls, std::string()); }
#define CALLS(action, expected) do { calls.clear(); action; CHECK(calls == expected); calls.clear(); } while (0)

// Resources that report which virtual functions the library calls.
template <class Base> struct Watched : Base {
    template <class... A> Watched(CRenderTarget* parent, const char* text, A... args) : Base(parent, args...), label(text) {}
    HRESULT Create(CRenderTarget*) override { calls += label + " Create;"; return create; }
    void Destroy() override { calls += label + " Destroy;"; Base::Destroy(); }
    HRESULT Again(CRenderTarget* target) { return CD2DResource::ReCreate(target); }
    std::string label;
    HRESULT create = E_FAIL;
};
struct BrushBase : CD2DBrush { BrushBase(CRenderTarget* parent) : CD2DBrush(parent, nullptr, FALSE) {} };
struct BitmapBase : CD2DBitmap { BitmapBase(CRenderTarget* parent) : CD2DBitmap(parent, FALSE) {} };
struct GeometryBase : CD2DGeometry { GeometryBase(CRenderTarget* parent) : CD2DGeometry(parent, FALSE) {} };
struct MeshBase : CD2DMesh { MeshBase(CRenderTarget* parent) : CD2DMesh(parent, FALSE) {} };
using Brush = Watched<BrushBase>; using Bitmap = Watched<BitmapBase>; using Geometry = Watched<GeometryBase>; using Mesh = Watched<MeshBase>;
struct RenderTarget : CRenderTarget {
    using CRenderTarget::VerifyResource;
    using CRenderTarget::m_lstResources;
    using CRenderTarget::m_pTextFormatDefault;
};
const D2D1_MATRIX_3X2_F matrix = {1.5f, 2.5f, 3.5f, 4.5f, 5.5f, 6.5f};
#define MATRIX "{1.5 2.5 3.5 4.5 5.5 6.5}"
const D2D1_RECT_F rectangle = {1.5f, 2.5f, 3.5f, 4.5f};
#define RECTANGLE "{1.5 2.5 3.5 4.5}"

void CheckWithoutTarget() {
    RenderTarget target;
    CHECK(!target.IsValid() && target.EndDraw() == E_FAIL && !target.Destroy());
    CHECK(int(target.GetAntialiasMode()) == -1 && int(target.GetTextAntialiasMode()) == -1);
    CHECK(!target.GetMaximumBitmapSize() && !target.GetPixelFormat().format && !target.IsSupported(D2D1::RenderTargetProperties()));
    CHECK(target.GetSize().IsNull() && target.GetPixelSize().IsNull() && target.GetDpi().IsNull());
    D2D1_TAG first = 1, second = 2;
    target.GetTags(&first, &second);
    target.Flush(&first, &second);
    CHECK(first == 1 && second == 2);
    target.SetTransform(matrix);
    target.PopLayer();
    Brush brush(&target, "brush");
    CALLS(target.FillRectangle(rectangle, &brush), "");
    CBitmapRenderTarget bitmap;
    CHECK(!target.CreateCompatibleRenderTarget(bitmap));
}

void CheckTarget(RenderTarget& target) {
    CALLS(target.BeginDraw(), "target.BeginDraw();");
    CALLS(target.EndDraw(), "target.EndDraw(null, null);");
    CALLS(target.Clear(D2D1::ColorF(0.5f, 0.25f, 0.75f, 0.5f)), "target.Clear({0.5 0.25 0.75 0.5});");
    CALLS(target.SetDpi(CD2DSizeF(95.5f, 97.5f)), "target.SetDpi(95.5, 97.5);");
    CALLS(target.SetTags(5, 6), "target.SetTags(5, 6);");
    CALLS(target.Flush(), "target.Flush(null, null);");
    CALLS(target.SetTransform(matrix), "target.SetTransform(" MATRIX ");");
    CALLS(target.SetTransform(&matrix), "target.SetTransform(" MATRIX ");");
    CALLS(target.SetTransform(static_cast<D2D1_MATRIX_3X2_F*>(nullptr)), "target.SetTransform(null);");
    CALLS(target.PushAxisAlignedClip(rectangle, D2D1_ANTIALIAS_MODE_ALIASED), "target.PushAxisAlignedClip(" RECTANGLE ", 1);");
    CALLS(target.PopAxisAlignedClip(), "target.PopAxisAlignedClip();");
    CALLS(target.SetAntialiasMode(D2D1_ANTIALIAS_MODE_ALIASED), "target.SetAntialiasMode(1);");
    CALLS(target.SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE), "target.SetTextAntialiasMode(2);");
    auto* rendering = Pass<IDWriteRenderingParams>("rendering");
    CALLS(target.SetTextRenderingParams(rendering), "target.SetTextRenderingParams(rendering);");
    CALLS(target.SetTextRenderingParams(), "target.SetTextRenderingParams(null);");
    CALLS(target.GetTextRenderingParams(&rendering), "target.GetTextRenderingParams(out);");
    CHECK(Name(rendering) == "made");
    auto* block = Pass<ID2D1DrawingStateBlock>("block");
    CALLS(target.SaveDrawingState(*block), "target.SaveDrawingState(block);");
    CALLS(target.RestoreDrawingState(*block), "target.RestoreDrawingState(block);");
    D2D1_TAG first = 0, second = 0;
    target.GetTags(&first, &second);
    CHECK(first == 71 && second == 72);
    D2D1_MATRIX_3X2_F read{};
    target.GetTransform(&read);
    CHECK(Text(read) == MATRIX);
    CHECK(target.GetAntialiasMode() == D2D1_ANTIALIAS_MODE_ALIASED && target.GetTextAntialiasMode() == D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    CHECK(target.GetMaximumBitmapSize() == 4096 && target.GetPixelFormat().alphaMode == D2D1_ALPHA_MODE_IGNORE);
    CHECK(target.GetSize().height == 12 && target.GetPixelSize().height == 22 && target.GetDpi().height == 1.5f);
    CHECK(target.IsSupported(D2D1::RenderTargetProperties()));
    result = E_OUTOFMEMORY;
    CHECK(target.EndDraw() == E_OUTOFMEMORY);
    result = S_OK;
    CHECK(Text(CRenderTarget::COLORREF_TO_D2DCOLOR(RGB(255, 51, 102), 51)) == "{1 0.2 0.4 0.2}");
    CHECK(CRenderTarget::COLORREF_TO_D2DCOLOR(0, 510).a == 2);
    // A target keeps its interface until it is detached.
    ID2D1RenderTarget* kept = target.GetRenderTarget();
    target.Attach(New<Target>("second"));
    CHECK(target.GetRenderTarget() == kept);
}

void CheckDrawing(RenderTarget& target) {
    Brush brush(&target, "brush"), opacity(&target, "opacity");
    Bitmap bitmap(&target, "bitmap");
    Geometry geometry(&target, "geometry");
    Mesh mesh(&target, "mesh");
    CD2DLayer layer(&target, FALSE);
    auto* style = Pass<ID2D1StrokeStyle>("style");
    const CD2DRectF source(5.5f, 6.5f, 7.5f, 8.5f);
    DWRITE_GLYPH_RUN run{};
    run.fontEmSize = 9.5f;
    run.glyphCount = 3;

    // A resource is created when it is used. Nothing is drawn if that fails.
    CALLS(target.FillRectangle(rectangle, &brush), "brush Create;");
    CALLS(target.DrawBitmap(&bitmap, rectangle), "bitmap Create;");
    CALLS(target.FillMesh(&mesh, &brush), "mesh Create;");
    CALLS(target.FillOpacityMask(&bitmap, &brush, D2D1_OPACITY_MASK_CONTENT_GRAPHICS, rectangle, source), "brush Create;");
    CALLS(target.DrawGlyphRun(CD2DPointF(1.5f, 2.5f), run, &brush), "brush Create;");
    CHECK(!target.VerifyResource(nullptr) && !target.VerifyResource(&brush));
    brush.create = S_FALSE;
    CHECK(target.VerifyResource(&brush));
    brush.create = E_FAIL;
    calls.clear();

    brush.Attach(Pass<ID2D1Brush>("iBrush"));
    CHECK(target.VerifyResource(&brush) && calls.empty());
    geometry.Attach(New<Path>("iGeometry"));
    CALLS(target.FillGeometry(&geometry, &brush), "target.FillGeometry(iGeometry, iBrush, null);");
    CALLS(target.FillGeometry(&geometry, &brush, &opacity), "opacity Create;target.FillGeometry(iGeometry, iBrush, null);");
    opacity.Attach(Pass<ID2D1Brush>("iOpacity"));
    CALLS(target.FillGeometry(&geometry, &brush, &opacity), "target.FillGeometry(iGeometry, iBrush, iOpacity);");
    CALLS(target.DrawGeometry(&geometry, &brush, 2.5f, style), "target.DrawGeometry(iGeometry, iBrush, 2.5, style);");
    CALLS(target.DrawGeometry(&geometry, nullptr), "");
    bitmap.Attach(Pass<ID2D1Bitmap>("iBitmap"));
    CALLS(target.DrawBitmap(&bitmap, rectangle), "target.DrawBitmap(iBitmap, " RECTANGLE ", 1, 1, null);");
    CALLS(target.DrawBitmap(&bitmap, rectangle, 0.5f, D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR, &source),
          "target.DrawBitmap(iBitmap, " RECTANGLE ", 0.5, 0, {5.5 6.5 7.5 8.5});");
    CALLS(target.DrawBitmap(nullptr, rectangle), "");
    CALLS(target.FillOpacityMask(&bitmap, &brush, D2D1_OPACITY_MASK_CONTENT_TEXT_NATURAL, rectangle, source),
          "target.FillOpacityMask(iBitmap, iBrush, 1, " RECTANGLE ", {5.5 6.5 7.5 8.5});");
    mesh.Attach(New<MeshObject>("iMesh"));
    CALLS(target.FillMesh(&mesh, &brush), "target.FillMesh(iMesh, iBrush);");
    CALLS(target.DrawGlyphRun(CD2DPointF(1.5f, 2.5f), run, &brush, DWRITE_MEASURING_MODE_GDI_NATURAL),
          "target.DrawGlyphRun({1.5 2.5}, glyphs 9.5 3, iBrush, 2);");
    CALLS(target.DrawLine(CD2DPointF(1.5f, 2.5f), CD2DPointF(3.5f, 4.5f), &brush, 2.5f, style),
          "target.DrawLine({1.5 2.5}, {3.5 4.5}, iBrush, 2.5, style);");
    CALLS(target.DrawRectangle(rectangle, &brush), "target.DrawRectangle(" RECTANGLE ", iBrush, 1, null);");
    CALLS(target.FillRectangle(rectangle, &brush), "target.FillRectangle(" RECTANGLE ", iBrush);");
    const CD2DEllipse ellipse(CD2DPointF(1.5f, 2.5f), CD2DSizeF(3.5f, 4.5f));
    CALLS(target.DrawEllipse(ellipse, &brush), "target.DrawEllipse(" RECTANGLE ", iBrush, 1, null);");
    CALLS(target.FillEllipse(ellipse, &brush), "target.FillEllipse(" RECTANGLE ", iBrush);");
    const CD2DRoundedRect rounded(rectangle, CD2DSizeF(5.5f, 6.5f));
    CALLS(target.DrawRoundedRectangle(rounded, &brush), "target.DrawRoundedRectangle(" MATRIX ", iBrush, 1, null);");
    CALLS(target.FillRoundedRectangle(rounded, &brush), "target.FillRoundedRectangle(" MATRIX ", iBrush);");
    const D2D1_LAYER_PARAMETERS parameters = D2D1::LayerParameters(rectangle);
    // Layers are not created on demand.
    CALLS(target.PushLayer(parameters, layer), "target.PushLayer(" RECTANGLE "null1, null);");
    layer.Attach(New<Layer>("iLayer"));
    CALLS(target.PushLayer(parameters, layer), "target.PushLayer(" RECTANGLE "null1, iLayer);");
    CALLS(target.PopLayer(), "target.PopLayer();");

    // Recreating calls the virtual functions and keeps the parent.
    CALLS(CHECK(brush.Again(nullptr) == E_FAIL), "brush Destroy;iBrush.Release;brush Create;");
    CHECK(target.VerifyResource(&opacity) && !target.VerifyResource(&brush));
}

void CheckText(RenderTarget& target) {
    Brush brush(&target, "brush");
    CALLS(target.DrawText(L"abc", rectangle, &brush), "brush Create;");
    CHECK(!target.m_pTextFormatDefault);
    brush.Attach(Pass<ID2D1Brush>("iBrush"));
    CD2DTextFormat format(&target, L"Arial", 9.5f, DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, L"", nullptr, FALSE);
    names[format.Get()] = "iFormat";
    CALLS(target.DrawText(L"abc", rectangle, &brush, &format, D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_GDI_NATURAL),
          "target.DrawText('abc', 3, iFormat, " RECTANGLE ", iBrush, 2, 2);");
    CD2DTextFormat invalid(&target, L"Arial", -1, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, L"", nullptr, FALSE);
    CHECK(!invalid.IsValid());
    CALLS(target.DrawText(L"abc", rectangle, &brush, &invalid), "");
    CD2DTextLayout layout(&target, L"text", format, CD2DSizeF(10, 10), FALSE);
    names[layout.Get()] = "iLayout";
    CALLS(target.DrawTextLayout(CD2DPointF(1.5f, 2.5f), &layout, &brush, D2D1_DRAW_TEXT_OPTIONS_CLIP), "target.DrawTextLayout({1.5 2.5}, iLayout, iBrush, 2);");
    CALLS(target.DrawTextLayout(CD2DPointF(1.5f, 2.5f), nullptr, &brush), "");

    // The default format has the face and size of the menu font.
    const INT_PTR resources = target.m_lstResources.GetCount();
    target.DrawText(L"abc", rectangle, &brush);
    target.DrawText(L"abc", rectangle, &brush);
    CD2DTextFormat* standard = target.m_pTextFormatDefault;
    CHECK(standard && standard->IsValid() && target.m_lstResources.GetCount() == resources + 1);
    NONCLIENTMETRICS metrics = {sizeof(metrics)};
    CHECK(::SystemParametersInfo(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0));
    CHECK(standard->GetFontFamilyName() == metrics.lfMenuFont.lfFaceName);
    CHECK(standard->Get()->GetFontSize() == std::abs(metrics.lfMenuFont.lfHeight));
    CHECK(standard->Get()->GetFontWeight() == DWRITE_FONT_WEIGHT_NORMAL);
}

void CheckBitmapTargets(RenderTarget& target) {
    D2D1_PIXEL_FORMAT format = D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE);
    {
        CBitmapRenderTarget bitmap;
        CALLS(CHECK(target.CreateCompatibleRenderTarget(bitmap)), "target.CreateCompatibleRenderTarget(null, null, null, 0, out);");
        CHECK(bitmap.IsValid() && bitmap.GetRenderTarget() == bitmap.GetBitmapRenderTarget());
    }
    CHECK(Calls() == "made.Release;");
    CBitmapRenderTarget bitmap;
    result = E_FAIL;
    CHECK(!target.CreateCompatibleRenderTarget(bitmap) && !bitmap.IsValid());
    result = S_OK;
    CALLS(CHECK(target.CreateCompatibleRenderTarget(bitmap, CD2DSizeF(0.f, 2.5f), CD2DSizeU(3u, 0u), &format, D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS_GDI_COMPATIBLE)),
          "target.CreateCompatibleRenderTarget({0 2.5}, {#3 0}, {#87 #3}, 1, out);");
    Bitmap contents(&target, "contents");
    CHECK(bitmap.GetBitmap(contents) && Name(contents.Get()) == "made");
    result = E_FAIL;
    ID2D1Bitmap* before = contents.Get();
    CHECK(!bitmap.GetBitmap(contents) && contents.Get() == before);
    result = S_OK;
    CBitmapRenderTarget empty;
    CHECK(!empty.GetBitmap(contents));
}

void CheckGeometry(RenderTarget& target) {
    Geometry geometry(&target, "geometry"), other(&target, "other");
    auto* sink = New<Sink>("sink");
    float value = -1;
    CHECK(!geometry.ComputeArea(matrix, value) && value == -1);
    geometry.Attach(New<Path>("path"));
    CALLS(CHECK(!geometry.CombineWithGeometry(other, D2D1_COMBINE_MODE_XOR, matrix, sink)), "");
    CALLS(CHECK(geometry.CompareWithGeometry(other, matrix) == D2D1_GEOMETRY_RELATION_UNKNOWN), "");
    other.Attach(New<Path>("input"));
    CALLS(CHECK(geometry.CombineWithGeometry(other, D2D1_COMBINE_MODE_XOR, matrix, sink, 0.5f)), "path.CombineWithGeometry(input, 2, " MATRIX ", 0.5, sink);");
    CALLS(CHECK(geometry.CompareWithGeometry(other, matrix, 0.5f) == 2), "path.CompareWithGeometry(input, " MATRIX ", 0.5, out);");
    CALLS(CHECK(geometry.ComputeArea(matrix, value, 0.5f) && value == 1.5f), "path.ComputeArea(" MATRIX ", 0.5, out);");
    CALLS(CHECK(geometry.ComputeLength(matrix, value, 0.5f)), "path.ComputeLength(" MATRIX ", 0.5, out);");
    CD2DPointF point, tangent;
    CALLS(CHECK(geometry.ComputePointAtLength(7.5f, matrix, point, tangent, 0.5f)), "path.ComputePointAtLength(7.5, " MATRIX ", 0.5, {0 0}, {0 0});");
    CHECK(point.y == 2.5f && tangent.x == 1.5f);
    CD2DRectF bounds;
    CALLS(CHECK(geometry.GetBounds(matrix, bounds)), "path.GetBounds(" MATRIX ", {0 0 0 0});");
    CHECK(Text(bounds) == RECTANGLE);
    bounds = CD2DRectF();
    CALLS(CHECK(geometry.GetWidenedBounds(2.5f, nullptr, matrix, bounds, 0.5f)), "path.GetWidenedBounds(2.5, null, " MATRIX ", 0.5, {0 0 0 0});");
    BOOL contains = FALSE;
    CALLS(CHECK(geometry.FillContainsPoint(CD2DPointF(8.5f, 9.5f), matrix, &contains, 0.5f) && contains), "path.FillContainsPoint({8.5 9.5}, " MATRIX ", 0.5, out);");
    CALLS(CHECK(geometry.StrokeContainsPoint(CD2DPointF(8.5f, 9.5f), 2.5f, nullptr, matrix, nullptr, 0.5f)), "path.StrokeContainsPoint({8.5 9.5}, 2.5, null, " MATRIX ", 0.5, null);");
    CALLS(CHECK(geometry.Outline(matrix, sink, 0.5f)), "path.Outline(" MATRIX ", 0.5, sink);");
    CALLS(CHECK(geometry.Simplify(D2D1_GEOMETRY_SIMPLIFICATION_OPTION_LINES, matrix, sink, 0.5f)), "path.Simplify(1, " MATRIX ", 0.5, sink);");
    CALLS(CHECK(geometry.Tessellate(matrix, nullptr, 0.5f)), "path.Tessellate(" MATRIX ", 0.5, null);");
    CALLS(CHECK(geometry.Widen(2.5f, nullptr, matrix, sink, 0.5f)), "path.Widen(2.5, null, " MATRIX ", 0.5, sink);");
    result = E_FAIL;
    CHECK(!geometry.GetBounds(matrix, bounds) && geometry.CompareWithGeometry(other, matrix) == D2D1_GEOMETRY_RELATION_UNKNOWN);
    result = S_OK;
    // Attaching neither releases the previous interface nor adds a reference.
    CALLS(geometry.Attach(New<Path>("next")), "");
    ID2D1Geometry* detached = nullptr;
    CALLS(detached = geometry.Detach(), "");
    CHECK(Name(detached) == "next" && !geometry.IsValid() && !geometry.Detach());
}

void CheckPath(RenderTarget& target) {
    CD2DPathGeometry path(&target, FALSE);
    CHECK(!path.Open() && !path.Stream(nullptr) && path.GetFigureCount() == -1 && path.GetSegmentCount() == -1 && !path.Detach());
    {
        CD2DGeometrySink none(path);
        none.AddLine(CD2DPointF());
        CHECK(!none.IsValid() && !none.Close());
    }
    path.Attach(New<Path>("path"));
    CHECK(static_cast<CD2DGeometry&>(path).Get() && path.GetFigureCount() == 2 && path.GetSegmentCount() == 2);
    CHECK(path.Stream(nullptr) && Name(path.Open()) == "made");
    calls.clear();
    {
        CD2DGeometrySink sink(path);
        CHECK(Calls() == "path.Open(out);" && sink.IsValid());
        CArray<D2D1_BEZIER_SEGMENT, D2D1_BEZIER_SEGMENT> curves;
        CALLS(sink.AddBeziers(curves), "made.AddBeziers(null, 0);");
        const D2D1_BEZIER_SEGMENT curve = {{1.5f, 2.5f}, {3.5f, 4.5f}, {5.5f, 6.5f}};
        curves.Add(curve);
        curves.Add(curve);
        CALLS(sink.AddBeziers(curves), "made.AddBeziers(" MATRIX ", 2);");
        CALLS(sink.AddBezier(curve), "made.AddBezier(" MATRIX ");");
        CArray<D2D1_QUADRATIC_BEZIER_SEGMENT, D2D1_QUADRATIC_BEZIER_SEGMENT> quadratics;
        quadratics.Add({{1.5f, 2.5f}, {3.5f, 4.5f}});
        CALLS(sink.AddQuadraticBeziers(quadratics), "made.AddQuadraticBeziers(" RECTANGLE ", 1);");
        CALLS(sink.AddQuadraticBezier(quadratics[0]), "made.AddQuadraticBezier(" RECTANGLE ");");
        CArray<CD2DPointF, CD2DPointF> points;
        points.SetSize(3);
        points[0] = CD2DPointF(1.5f, 2.5f);
        CALLS(sink.AddLines(points), "made.AddLines({1.5 2.5}, 3);");
        CALLS(sink.AddLine(points[0]), "made.AddLine({1.5 2.5});");
        CALLS(sink.AddArc({{1.5f, 2.5f}, {3.5f, 4.5f}, 5.5f, D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_LARGE}), "made.AddArc({1.5 2.5 3.5 4.5 5.5 #1 #1});");
        CALLS(sink.BeginFigure(points[0], D2D1_FIGURE_BEGIN_HOLLOW), "made.BeginFigure({1.5 2.5}, 1);");
        CALLS(sink.EndFigure(D2D1_FIGURE_END_CLOSED), "made.EndFigure(1);");
        CALLS(sink.SetFillMode(D2D1_FILL_MODE_WINDING), "made.SetFillMode(1);");
        CALLS(sink.SetSegmentFlags(D2D1_PATH_SEGMENT_FORCE_ROUND_LINE_JOIN), "made.SetSegmentFlags(2);");
        result = E_FAIL;
        CHECK(!sink.Close());
        result = S_OK;
        CHECK(sink.Close());
        calls.clear();
    }
    CHECK(Calls() == "made.Close();made.Release;");
    CHECK(path.Create(&target) == E_FAIL);
    CALLS(path.Destroy(), "path.Release;");
    // A real path needs no render target.
    CHECK(SUCCEEDED(path.Create(nullptr)));
    {
        CD2DGeometrySink sink(path);
        sink.BeginFigure(CD2DPointF(0, 0), D2D1_FIGURE_BEGIN_FILLED);
        sink.AddLine(CD2DPointF(10, 0));
        sink.AddLine(CD2DPointF(10, 20));
        sink.EndFigure(D2D1_FIGURE_END_CLOSED);
        CHECK(sink.Close());
    }
    CD2DRectF bounds;
    CHECK(path.GetFigureCount() == 1 && path.GetBounds(D2D1::Matrix3x2F::Identity(), bounds) && bounds.right == 10 && bounds.bottom == 20);
}

template <class Resource, class Interface> void CheckOwned(RenderTarget& target, const char* creation) {
    RenderTarget invalid;
    Resource resource(&target, FALSE);
    CHECK(resource.Create(nullptr) == E_FAIL && resource.Create(&invalid) == E_FAIL);
    result = E_OUTOFMEMORY;
    CHECK(resource.Create(&target) == E_OUTOFMEMORY && !resource.IsValid());
    result = S_OK;
    CALLS(CHECK(resource.Create(&target) == S_OK), creation);
    CALLS(CHECK(resource.IsValid() && resource.Create(&target) == E_FAIL), "");
    CALLS(resource.Destroy(), "made.Release;");
    CALLS(resource.Destroy(), "");
    auto* object = New<Interface>("own");
    resource.Attach(object);
    CHECK(resource.Detach() == object && !resource.IsValid() && calls.empty());
    resource.Attach(object);
}

void CheckLifetime() {
    static int destroyed;
    struct Owned : CD2DMesh {
        Owned(CRenderTarget* parent, BOOL own) : CD2DMesh(parent, own) {}
        ~Owned() { ++destroyed; }
    };
    RenderTarget target;
    target.Attach(New<Target>("target"));
    new Owned(&target, TRUE);
    Owned borrowed(&target, FALSE);
    CHECK(target.m_lstResources.GetCount() == 2);
    { Owned scoped(&target, TRUE); CHECK(target.m_lstResources.GetCount() == 3); }
    CHECK(target.m_lstResources.GetCount() == 2 && destroyed == 1);
    calls.clear();
    CHECK(target.Destroy(FALSE) && calls == "target.Release;" && target.m_lstResources.GetCount() == 2 && !target.Destroy(FALSE));
    CHECK(!target.Destroy() && target.m_lstResources.IsEmpty() && destroyed == 2);
}

void CheckRealTarget() {
    CDCRenderTarget target;
    CHECK(target.Create(D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE), 96, 96)));
    CDC dc;
    dc.CreateCompatibleDC(nullptr);
    BITMAPINFO info = {{sizeof(BITMAPINFOHEADER), 100, -100, 1, 32}};
    void* bits = nullptr;
    HBITMAP memory = ::CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    CHECK(memory);
    HGDIOBJ previous = dc.SelectObject(memory);
    CHECK(target.BindDC(dc, CRect(0, 0, 100, 100)));
    target.BeginDraw();
    target.Clear(D2D1::ColorF(1, 1, 1));
    auto* red = new CD2DSolidColorBrush(&target, RGB(255, 0, 0));
    auto* blue = new CD2DSolidColorBrush(&target, RGB(0, 0, 255));
    auto* path = new CD2DPathGeometry(&target);
    CHECK(SUCCEEDED(path->Create(&target)));
    {
        CD2DGeometrySink sink(*path);
        CArray<CD2DPointF, CD2DPointF> points;
        points.Add(CD2DPointF(50, 10));
        points.Add(CD2DPointF(50, 50));
        points.Add(CD2DPointF(10, 50));
        sink.BeginFigure(CD2DPointF(10, 10), D2D1_FIGURE_BEGIN_FILLED);
        sink.AddLines(points);
        sink.EndFigure(D2D1_FIGURE_END_CLOSED);
        CHECK(sink.Close());
    }
    target.FillGeometry(path, red);
    target.PushAxisAlignedClip(CD2DRectF(60, 60, 80, 80));
    target.FillRectangle(CD2DRectF(0, 0, 100, 100), blue);
    target.PopAxisAlignedClip();
    CBitmapRenderTarget tile;
    CHECK(target.CreateCompatibleRenderTarget(tile, CD2DSizeF(10, 10)));
    tile.BeginDraw();
    tile.Clear(D2D1::ColorF(0, 1, 0));
    CHECK(SUCCEEDED(tile.EndDraw()));
    BitmapBase bitmap(&target);
    CHECK(tile.GetBitmap(bitmap) && bitmap.GetPixelSize().width == 10);
    target.DrawBitmap(&bitmap, CD2DRectF(80, 0, 100, 20));
    CHECK(SUCCEEDED(target.EndDraw()));
    ::GdiFlush();
    auto pixel = [&](int x, int y) { return static_cast<const UINT*>(bits)[y * 100 + x] & 0xffffff; };
    CHECK(pixel(30, 30) == 0xff0000 && pixel(70, 70) == 0x0000ff && pixel(55, 55) == 0xffffff && pixel(90, 10) == 0x00ff00);
    dc.SelectObject(previous);
    ::DeleteObject(memory);
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0));
    CheckWithoutTarget();
    {
        RenderTarget target;
        target.Attach(New<Target>("target"));
        CheckTarget(target);
        CheckDrawing(target);
        CheckText(target);
        CheckBitmapTargets(target);
        CheckGeometry(target);
        CheckPath(target);
        CheckOwned<CD2DLayer, Layer>(target, "target.CreateLayer(null, out);");
        CheckOwned<CD2DMesh, MeshObject>(target, "target.CreateMesh(out);");
    }
    CheckLifetime();
    CheckRealTarget();
    std::puts("Direct2D tests passed");
    std::fflush(stdout);
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
