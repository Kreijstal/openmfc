#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxctl.h>
#include <afxcmn.h>
#include <olectl.h>
#include <atlcom.h>
#include <cstdarg>
#include <cstdio>
inline bool quiet = false;
inline int indent_ = 0;
inline void Log(const char* f, ...) { if (quiet) return; va_list a; va_start(a, f); CStringA t; t.FormatV(f, a); va_end(a); printf("  %s\n", t.GetString()); }
inline CStringA R(LPCRECT r) { CStringA t("null"); if (r) t.Format("%ld,%ld,%ld,%ld", r->left, r->top, r->right, r->bottom); return t; }
#define RS(r) R((LPCRECT)(r)).GetString()
inline CStringA V(const VARIANT* v) {
    CStringA t; if (!v) return "null";
    switch (v->vt) {
    case VT_EMPTY: return "empty";
    case VT_I2: t.Format("i2:%d", v->iVal); break; case VT_I4: t.Format("i4:%ld", v->lVal); break; case VT_UI4: t.Format("ui4:%lx", v->ulVal); break;
    case VT_INT: t.Format("int:%d", v->intVal); break; case VT_UI1: t.Format("ui1:%d", v->bVal); break;
    case VT_R4: t.Format("r4:%g", v->fltVal); break; case VT_R8: t.Format("r8:%g", v->dblVal); break; case VT_DATE: t.Format("date:%g", v->date); break;
    case VT_CY: t.Format("cy:%lld", v->cyVal.int64); break;
    case VT_BOOL: t.Format("bool:%d", v->boolVal); break; case VT_ERROR: t.Format("err:%lx", v->scode); break;
    case VT_BSTR: t.Format("bstr:%s'%ls'", v->bstrVal ? "" : "null", v->bstrVal ? v->bstrVal : L""); break;
    case VT_DISPATCH: t.Format("disp:%d", v->pdispVal != nullptr); break; case VT_UNKNOWN: t.Format("unk:%d", v->punkVal != nullptr); break;
    case VT_BYREF | VT_I2: t.Format("&i2:%d", *v->piVal); break; case VT_BYREF | VT_I4: t.Format("&i4:%ld", *v->plVal); break;
    case VT_BYREF | VT_BOOL: t.Format("&bool:%d", *v->pboolVal); break;
    case VT_BYREF | VT_BSTR: t.Format("&bstr:'%ls'", *v->pbstrVal ? *v->pbstrVal : L"(null)"); break;
    case VT_BYREF | VT_R8: t.Format("&r8:%g", *v->pdblVal); break;
    default: t.Format("vt%x", v->vt);
    } return t;
}
#define VS(v) V(v).GetString()
template <class... I> struct Obj : I... { LONG refs = 1; ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; } ULONG STDMETHODCALLTYPE Release() override { return --refs; } };

struct EvSink final : Obj<IDispatch> {
    const char* name = "sink"; IID iid{}; bool only = false; HRESULT hr = S_OK; void (*hook)(DISPID, DISPPARAMS*) = nullptr;
    STDMETHODIMP QueryInterface(REFIID r, void** o) override { *o = nullptr; if (only && r != iid && r != IID_IUnknown && r != IID_IDispatch) return E_NOINTERFACE; *o = (IDispatch*)this; AddRef(); return S_OK; }
    STDMETHODIMP GetTypeInfoCount(UINT* c) override { *c = 0; return S_OK; } STDMETHODIMP GetTypeInfo(UINT, LCID, ITypeInfo**) override { return E_NOTIMPL; }
    STDMETHODIMP GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) override { return E_NOTIMPL; }
    STDMETHODIMP Invoke(DISPID id, REFIID r, LCID l, WORD f, DISPPARAMS* p, VARIANT* res, EXCEPINFO* ei, UINT* ae) override {
        CStringA t; for (UINT i = p->cArgs; i-- > 0;) { t += " "; t += V(&p->rgvarg[i]); }
        Log("%s.event %ld null%d lcid%lu f%d n%d res%d ei%d ae%d:%s", name, id, r == IID_NULL, l, f, p->cNamedArgs, res != nullptr, ei != nullptr, ae != nullptr, t.GetString());
        if (hook) hook(id, p); return hr; }
};
struct Adv final : Obj<IAdviseSink> {
    const char* name = "adv";
    STDMETHODIMP QueryInterface(REFIID r, void** o) override { *o = nullptr; if (r != IID_IUnknown && r != IID_IAdviseSink) return E_NOINTERFACE; *o = this; AddRef(); return S_OK; }
    STDMETHODIMP_(void) OnDataChange(FORMATETC* f, STGMEDIUM* m) override { Log("%s.data cf%s asp%lu ty%lu med%lu", name, f->cfFormat > 100 ? "+" : "std", f->dwAspect, f->tymed, m->tymed); }
    STDMETHODIMP_(void) OnViewChange(DWORD a, LONG i) override { Log("%s.view %lu %ld", name, a, i); }
    STDMETHODIMP_(void) OnRename(IMoniker* m) override { Log("%s.rename %d", name, m != nullptr); }
    STDMETHODIMP_(void) OnSave() override { Log("%s.save", name); } STDMETHODIMP_(void) OnClose() override { Log("%s.close", name); }
};
struct Notify final : Obj<IPropertyNotifySink> {
    const char* name = "notify"; HRESULT edit = S_OK; HRESULT changed = S_OK;
    STDMETHODIMP QueryInterface(REFIID r, void** o) override { *o = nullptr; if (r != IID_IUnknown && r != IID_IPropertyNotifySink) return E_NOINTERFACE; *o = this; AddRef(); return S_OK; }
    STDMETHODIMP OnChanged(DISPID d) override { Log("%s.changed %ld", name, d); return changed; } STDMETHODIMP OnRequestEdit(DISPID d) override { Log("%s.edit %ld", name, d); return edit; }
};
struct Frm final : Obj<IOleInPlaceFrame> {
    const char* name; HWND window = nullptr; HRESULT insert = S_OK; LONG widths[6]{1, 0, 1, 0, 1, 0}; CComPtr<IOleInPlaceActiveObject> act; explicit Frm(const char* n) : name(n) {}
    STDMETHODIMP QueryInterface(REFIID, void** o) override { *o = nullptr; return E_NOINTERFACE; }
    STDMETHODIMP GetWindow(HWND* w) override { *w = window; return S_OK; } STDMETHODIMP ContextSensitiveHelp(BOOL b) override { Log("%s.csh %d", name, b); return S_OK; }
    STDMETHODIMP GetBorder(LPRECT r) override { Log("%s.getborder", name); *r = {0, 0, 400, 300}; return S_OK; } STDMETHODIMP RequestBorderSpace(LPCBORDERWIDTHS) override { Log("%s.reqborder", name); return S_OK; }
    STDMETHODIMP SetBorderSpace(LPCBORDERWIDTHS b) override { Log("%s.setborder %s", name, RS(b)); return S_OK; }
    STDMETHODIMP SetActiveObject(IOleInPlaceActiveObject* o, LPCOLESTR s) override { Log("%s.setactive %d '%ls'", name, o != nullptr, s ? s : L"(null)"); act = o; return S_OK; }
    STDMETHODIMP InsertMenus(HMENU m, LPOLEMENUGROUPWIDTHS w) override { Log("%s.insertmenus %d", name, m != nullptr); if (FAILED(insert)) return insert; AppendMenuW(m, MF_POPUP, (UINT_PTR)CreatePopupMenu(), L"F1"); AppendMenuW(m, MF_POPUP, (UINT_PTR)CreatePopupMenu(), L"F2"); w->width[0] = 1; w->width[2] = 1; w->width[4] = 0; return S_OK; }
    STDMETHODIMP SetMenu(HMENU m, HOLEMENU h, HWND w) override { CStringA t; if (m) for (int i = 0; i < GetMenuItemCount(m); ++i) { char b[64]; GetMenuStringA(m, i, b, 64, MF_BYPOSITION); t += b; t += "|"; } Log("%s.setmenu %d %d %d %s", name, m != nullptr, h != nullptr, w != nullptr, t.GetString()); return S_OK; }
    STDMETHODIMP RemoveMenus(HMENU m) override { Log("%s.removemenus %d n%d", name, m != nullptr, m ? GetMenuItemCount(m) : -1); return S_OK; }
    STDMETHODIMP SetStatusText(LPCOLESTR s) override { Log("%s.status '%ls'", name, s ? s : L"(null)"); return S_OK; }
    STDMETHODIMP EnableModeless(BOOL b) override { Log("%s.modeless %d", name, b); return S_OK; }
    STDMETHODIMP TranslateAccelerator(LPMSG, WORD) override { Log("%s.accel", name); return S_FALSE; }
};
// the site: every interface can be switched off
struct Site final : Obj<IOleClientSite, IOleInPlaceSiteWindowless, IOleControlSite, IDispatch, ISimpleFrameSite, IOleContainer> {
    int level = 3; bool control = true, ambients = true, simple = false, container = false, logq = false, logamb = false; HWND window = nullptr; HDC dc = nullptr; HRGN rgn = nullptr;
    Frm frame{"frame"}, doc{"doc"}; HRESULT can = S_OK, canwl = S_OK, ui = S_OK, activate = S_OK, request = S_OK, cap = S_FALSE, foc = S_FALSE, def = S_FALSE, accel = S_FALSE, props = E_NOTIMPL, save = S_OK, ctxhr = S_OK, undo = S_OK, scroll = S_OK, posrect = S_OK, setcap = S_OK, setfoc = S_OK, lock = S_OK, ext = S_OK, xform = S_OK, adjust = S_OK, simplehr = S_OK, defpass = 0;
    BOOL noredraw = FALSE; RECT pos{10, 12, 110, 72}, clip{5, 6, 105, 66}; CComVariant amb[40]; bool hasamb[40]{}; IDispatch* extended = nullptr; float scale = 1; IFontDisp* font = nullptr; bool nodoc = false, noframe = false;
    void Amb(DISPID id, const CComVariant& v) { amb[id + 740 - 0] = v; hasamb[id + 740] = true; }
    STDMETHODIMP QueryInterface(REFIID r, void** o) override { *o = nullptr; const char* n = "?";
        if (r == IID_IUnknown || r == IID_IOleClientSite) { *o = (IOleClientSite*)this; n = "client"; }
        else if (r == IID_IOleInPlaceSite || r == IID_IOleWindow) { n = "ip"; if (level >= 1) *o = (IOleInPlaceSiteWindowless*)this; }
        else if (r == IID_IOleInPlaceSiteEx) { n = "ipex"; if (level >= 2) *o = (IOleInPlaceSiteWindowless*)this; }
        else if (r == IID_IOleInPlaceSiteWindowless) { n = "ipwl"; if (level >= 3) *o = (IOleInPlaceSiteWindowless*)this; }
        else if (r == IID_IOleControlSite) { n = "ctlsite"; if (control) *o = (IOleControlSite*)this; }
        else if (r == IID_IDispatch) { n = "disp"; if (ambients) *o = (IDispatch*)this; }
        else if (r == IID_ISimpleFrameSite) { n = "simple"; if (simple) *o = (ISimpleFrameSite*)this; }
        if (logq) { if (*n == '?') { LPOLESTR s; StringFromIID(r, &s); Log("site.QI %ls", s); CoTaskMemFree(s); } else Log("site.QI %s %d", n, *o != nullptr); }
        if (!*o) return E_NOINTERFACE; AddRef(); return S_OK; }
    // client site
    STDMETHODIMP SaveObject() override { Log("site.save"); return save; } STDMETHODIMP GetMoniker(DWORD, DWORD, IMoniker** m) override { *m = nullptr; Log("site.moniker"); return E_NOTIMPL; }
    STDMETHODIMP GetContainer(IOleContainer** c) override { *c = nullptr; Log("site.getcontainer"); if (!container) return E_NOINTERFACE; *c = this; AddRef(); return S_OK; }
    STDMETHODIMP ShowObject() override { Log("site.show"); return S_OK; } STDMETHODIMP OnShowWindow(BOOL b) override { Log("site.showwindow %d", b); return S_OK; } STDMETHODIMP RequestNewObjectLayout() override { Log("site.layout"); return S_OK; }
    // container
    STDMETHODIMP ParseDisplayName(IBindCtx*, LPOLESTR, ULONG*, IMoniker**) override { return E_NOTIMPL; } STDMETHODIMP EnumObjects(DWORD, IEnumUnknown**) override { return E_NOTIMPL; } STDMETHODIMP LockContainer(BOOL) override { return S_OK; }
    // in place
    STDMETHODIMP GetWindow(HWND* w) override { *w = window; return window ? S_OK : E_FAIL; } STDMETHODIMP ContextSensitiveHelp(BOOL) override { return S_OK; }
    STDMETHODIMP CanInPlaceActivate() override { Log("site.can"); return can; } STDMETHODIMP OnInPlaceActivate() override { Log("site.activate"); return activate; } STDMETHODIMP OnUIActivate() override { Log("site.uiactivate"); return ui; }
    STDMETHODIMP GetWindowContext(IOleInPlaceFrame** f, IOleInPlaceUIWindow** d, LPRECT p, LPRECT c, LPOLEINPLACEFRAMEINFO i) override { Log("site.context cb%u f%d d%d", i->cb, *f != nullptr, *d != nullptr); if (FAILED(ctxhr)) return ctxhr; *f = nullptr; *d = nullptr; if (!noframe) { frame.AddRef(); *f = &frame; } if (!nodoc) { doc.AddRef(); *d = &doc; } *p = pos; *c = clip; return S_OK; }
    STDMETHODIMP Scroll(SIZE s) override { Log("site.scroll %ld,%ld", s.cx, s.cy); return S_OK; } STDMETHODIMP OnUIDeactivate(BOOL b) override { Log("site.uideactivate %d", b); return S_OK; } STDMETHODIMP OnInPlaceDeactivate() override { Log("site.deactivate"); return S_OK; }
    STDMETHODIMP DiscardUndoState() override { Log("site.discard"); return undo; } STDMETHODIMP DeactivateAndUndo() override { Log("site.undo"); return undo; } STDMETHODIMP OnPosRectChange(LPCRECT r) override { Log("site.posrect %s", RS(r)); return posrect; }
    STDMETHODIMP OnInPlaceActivateEx(BOOL* n, DWORD f) override { Log("site.activateex %d %lu", n != nullptr, f); if (n) *n = noredraw; return activate; } STDMETHODIMP OnInPlaceDeactivateEx(BOOL b) override { Log("site.deactivateex %d", b); return S_OK; } STDMETHODIMP RequestUIActivate() override { Log("site.request"); return request; }
    STDMETHODIMP CanWindowlessActivate() override { Log("site.canwl"); return canwl; } STDMETHODIMP GetCapture() override { Log("site.getcapture"); return cap; } STDMETHODIMP SetCapture(BOOL b) override { Log("site.setcapture %d", b); return setcap; }
    STDMETHODIMP GetFocus() override { Log("site.getfocus"); return foc; } STDMETHODIMP SetFocus(BOOL b) override { Log("site.setfocus %d", b); return setfoc; }
    STDMETHODIMP GetDC(LPCRECT r, DWORD f, HDC* o) override { Log("site.getdc %s %lu", RS(r), f); *o = dc; return dc ? S_OK : E_FAIL; } STDMETHODIMP ReleaseDC(HDC d) override { Log("site.releasedc %d", d == dc); return S_OK; }
    STDMETHODIMP InvalidateRect(LPCRECT r, BOOL e) override { Log("site.invalidate %s %d", RS(r), e); return S_OK; }
    STDMETHODIMP InvalidateRgn(HRGN h, BOOL e) override { RECT b{}; if (h) ::GetRgnBox(h, &b); Log("site.invalrgn %s %d", h ? RS(&b) : "null", e); return S_OK; }
    STDMETHODIMP ScrollRect(INT x, INT y, LPCRECT s, LPCRECT c) override { Log("site.scrollrect %d,%d %s %s", x, y, RS(s), RS(c)); return scroll; } STDMETHODIMP AdjustRect(LPRECT r) override { Log("site.adjust %s", RS(r)); r->right -= 1; return adjust; }
    STDMETHODIMP OnDefWindowMessage(UINT m, WPARAM w, LPARAM l, LRESULT* r) override { Log("site.def %x %llx %llx r%d", m, (long long)w, (long long)l, r != nullptr); if (r) *r = 77; return def; }
    // control site
    STDMETHODIMP OnControlInfoChanged() override { Log("site.infochanged"); return S_OK; } STDMETHODIMP LockInPlaceActive(BOOL b) override { Log("site.lock %d", b); return lock; }
    STDMETHODIMP GetExtendedControl(IDispatch** o) override { Log("site.extended"); *o = extended; return ext; }
    STDMETHODIMP TransformCoords(POINTL* h, POINTF* c, DWORD f) override { Log("site.transform %ld,%ld %g,%g %lx", h->x, h->y, f & XFORMCOORDS_CONTAINERTOHIMETRIC ? c->x : 0., f & XFORMCOORDS_CONTAINERTOHIMETRIC ? c->y : 0., f); if (FAILED(xform)) return xform; if (f & XFORMCOORDS_HIMETRICTOCONTAINER) { c->x = h->x * scale; c->y = h->y * scale; } else { h->x = (long)(c->x / scale); h->y = (long)(c->y / scale); } return xform; }
    STDMETHODIMP TranslateAccelerator(MSG* m, DWORD mod) override { Log("site.accel %x mod%lu", m->message, mod); return accel; } STDMETHODIMP OnFocus(BOOL b) override { Log("site.onfocus %d", b); return S_OK; } STDMETHODIMP ShowPropertyFrame() override { Log("site.propframe"); return props; }
    // simple frame
    STDMETHODIMP PreMessageFilter(HWND, UINT m, WPARAM, LPARAM, LRESULT* r, DWORD* c) override { Log("site.pre %x", m); *c = 5; *r = 55; return simplehr; } STDMETHODIMP PostMessageFilter(HWND, UINT m, WPARAM, LPARAM, LRESULT* r, DWORD c) override { Log("site.post %x r%lld c%lu", m, (long long)*r, c); return S_OK; }
    // ambients
    STDMETHODIMP GetTypeInfoCount(UINT* c) override { *c = 0; return S_OK; } STDMETHODIMP GetTypeInfo(UINT, LCID, ITypeInfo**) override { return E_NOTIMPL; } STDMETHODIMP GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) override { return E_NOTIMPL; }
    STDMETHODIMP Invoke(DISPID id, REFIID, LCID l, WORD f, DISPPARAMS* p, VARIANT* res, EXCEPINFO* ei, UINT* ae) override {
        if (logamb) Log("site.ambient %ld lcid%lu f%d args%d,%d res%d ei%d ae%d", id, l, f, p ? p->cArgs : -1, p ? p->cNamedArgs : -1, res != nullptr, ei != nullptr, ae != nullptr);
        int i = id + 740; if (i < 0 || i >= 40 || !hasamb[i]) return DISP_E_MEMBERNOTFOUND; return VariantCopy(res, &amb[i]); }
};
inline HWND Host(int x = 30, int y = 40, int w = 300, int h = 300) { return ::CreateWindowW(L"STATIC", L"", WS_POPUP | WS_VISIBLE, x, y, w, h, nullptr, nullptr, nullptr, nullptr); }
extern const IID EVID, PRID; extern const CLSID CTID, PG1, PG2;
template <class F> void Guard(const char* n, F f) {
    try { f(); }
    catch (COleDispatchException* e) { Log("%s: DispEx code%d sc%lx help%lu '%ls' src'%ls' hf%d", n, e->m_wCode, (long)e->m_scError, e->m_dwHelpContext, e->m_strDescription.GetString(), e->m_strSource.GetString(), !e->m_strHelpFile.IsEmpty()); e->Delete(); }
    catch (COleException* e) { Log("%s: OleEx %lx", n, e->m_sc); e->Delete(); }
    catch (CArchiveException* e) { Log("%s: ArEx %d", n, e->m_cause); e->Delete(); }
    catch (CException* e) { Log("%s: Ex %s", n, e->GetRuntimeClass()->m_lpszClassName); e->Delete(); }
}
template <class F> void Crash(const char* n, F f);
// The control: logs overridables, "deep" also the noisy ones.
struct Ctl : COleControl {
    DECLARE_DYNCREATE(Ctl)
    static inline DWORD defflags = 0; static inline LONG count = 0; DWORD flags; bool sub = false, log = true, deep = false, logmsg = false, stock = true; DWORD misc = 0x20191; ULONG pages = 0; LPCWSTR wclass = nullptr; BOOL dpx = TRUE; long vals[3]{1, 2, 3}; CString str{L"init"}; HMENU ipmenu = nullptr; BOOL dataret = FALSE; const char* id = "";
    Ctl() : flags(defflags) { ++count; InitializeIIDs(&PRID, &EVID); } ~Ctl() override { --count; Log("~Ctl"); }
#define L(...) do { if (log) Log(__VA_ARGS__); } while (0)
    HRESULT GetClassID(LPCLSID c) override { *c = CTID; return S_OK; } UINT GetUserTypeNameID() override { return 101; } DWORD GetMiscStatus() override { return misc; } DWORD GetControlFlags() override { return flags; } BOOL IsSubclassedControl() override { return sub; }
    BOOL PreCreateWindow(CREATESTRUCT& cs) override { if (wclass) cs.lpszClass = wclass; BOOL b = COleControl::PreCreateWindow(cs); if (deep) L("precreate style%lx ex%lx %d,%d,%d,%d parent%d menu%d", cs.style, cs.dwExStyle, cs.x, cs.y, cs.cx, cs.cy, cs.hwndParent != nullptr, cs.hMenu != nullptr); return b; }
    void DoPropExchange(CPropExchange* p) override { L("DoPropExchange loading%d v%lx async%d", p->IsLoading(), p->GetVersion(), p->IsAsynchronous()); ExchangeVersion(p, 0x00020001); COleControl::DoPropExchange(p); PX_Long(p, L"Val", vals[0], 42); PX_String(p, L"Str", str, L"def"); }
    void OnResetState() override { L("OnResetState"); COleControl::OnResetState(); }
    void OnDraw(CDC* dc, const CRect& b, const CRect& i) override { L("OnDraw %s inv %s opt%d", RS(&b), RS(&i), IsOptimizedDraw()); if (deep && log) Log("vp %d,%d", dc->GetViewportOrg().x, dc->GetViewportOrg().y); dc->Rectangle(b); }
    void OnDrawMetafile(CDC* dc, const CRect& b) override { L("OnDrawMetafile %s", RS(&b)); COleControl::OnDrawMetafile(dc, b); }
    void DisplayError(SCODE s, LPCTSTR t, LPCTSTR src, LPCTSTR h, UINT n) override { L("DisplayError %lx '%ls' src%d help%d %u", s, t, src && *src, h && *h, n); }
    void OnSetClientSite() override { L("OnSetClientSite %d", m_pClientSite != nullptr); COleControl::OnSetClientSite(); }
    BOOL OnSetExtent(LPSIZEL s) override { L("OnSetExtent %ld,%ld", s->cx, s->cy); return COleControl::OnSetExtent(s); }
    void OnClose(DWORD o) override { L("OnClose %lu", o); COleControl::OnClose(o); }
    BOOL OnSetObjectRects(LPCRECT p, LPCRECT c) override { L("OnSetObjectRects %s | %s", RS(p), RS(c)); BOOL b = COleControl::OnSetObjectRects(p, c); return b; }
    void OnEventAdvise(BOOL b) override { L("OnEventAdvise %d", b); COleControl::OnEventAdvise(b); }
    void OnClick(USHORT b) override { L("OnClick %d", b); COleControl::OnClick(b); }
    void OnKeyDownEvent(USHORT c, USHORT s) override { L("OnKeyDownEvent %d %d", c, s); } void OnKeyUpEvent(USHORT c, USHORT s) override { L("OnKeyUpEvent %d %d", c, s); } void OnKeyPressEvent(USHORT c) override { L("OnKeyPressEvent %d", c); }
#define CH(n) void n() override { L(#n); COleControl::n(); }
    CH(OnAppearanceChanged) CH(OnBackColorChanged) CH(OnBorderStyleChanged) CH(OnEnabledChanged) CH(OnTextChanged) CH(OnFontChanged) CH(OnForeColorChanged)
    void OnGetControlInfo(LPCONTROLINFO i) override { L("OnGetControlInfo cb%lu ac%d n%d f%lx", i->cb, i->hAccel != nullptr, i->cAccel, i->dwFlags); COleControl::OnGetControlInfo(i); } void OnMnemonic(LPMSG m) override { L("OnMnemonic %d", m != nullptr); COleControl::OnMnemonic(m); }
    void OnAmbientPropertyChange(DISPID d) override { L("OnAmbientPropertyChange %ld", d); COleControl::OnAmbientPropertyChange(d); } void OnFreezeEvents(BOOL b) override { L("OnFreezeEvents %d c%lu", b, m_cEventsFrozen); COleControl::OnFreezeEvents(b); }
    HMENU OnGetInPlaceMenu() override { HMENU m = COleControl::OnGetInPlaceMenu(); L("OnGetInPlaceMenu %d", m != nullptr); return ipmenu; } void OnShowToolBars() override { L("OnShowToolBars"); COleControl::OnShowToolBars(); } void OnHideToolBars() override { L("OnHideToolBars"); COleControl::OnHideToolBars(); }
    BOOL OnGetViewExtent(DWORD a, LONG i, DVTARGETDEVICE* t, LPSIZEL s) override { BOOL b = COleControl::OnGetViewExtent(a, i, t, s); if (deep) L("OnGetViewExtent %lu %ld = %d", a, i, b); return b; }
    BOOL OnRenderGlobalData(LPFORMATETC f, HGLOBAL* h) override { L("OnRenderGlobalData cf%d h%d", f->cfFormat < 100 ? f->cfFormat : -1, *h != nullptr); return COleControl::OnRenderGlobalData(f, h); } BOOL OnRenderFileData(LPFORMATETC f, CFile* p) override { L("OnRenderFileData cf%d", f->cfFormat < 100 ? f->cfFormat : -1); return COleControl::OnRenderFileData(f, p); }
    BOOL OnRenderData(LPFORMATETC f, LPSTGMEDIUM m) override { L("OnRenderData cf%d ty%lu m%lu", f->cfFormat < 100 ? f->cfFormat : -1, f->tymed, m->tymed); return COleControl::OnRenderData(f, m); } BOOL OnSetData(LPFORMATETC f, LPSTGMEDIUM m, BOOL r) override { L("OnSetData cf%d %d", f->cfFormat < 100 ? f->cfFormat : -1, r); return COleControl::OnSetData(f, m, r); }
    BOOL OnDoVerb(LONG v, LPMSG m, HWND h, LPCRECT r) override { L("OnDoVerb %ld msg%d par%d %s", v, m != nullptr, h != nullptr, RS(r)); return COleControl::OnDoVerb(v, m, h, r); } BOOL OnEdit(LPMSG m, HWND h, LPCRECT r) override { L("OnEdit"); return COleControl::OnEdit(m, h, r); }
    void ReparentControlWindow(HWND a, HWND b) override { L("Reparent %d %d", a != nullptr, b != nullptr); COleControl::ReparentControlWindow(a, b); }
    BOOL OnWindowlessMessage(UINT m, WPARAM w, LPARAM l, LRESULT* r) override { L("OnWindowlessMessage %x %llx %d,%d", m, (long long)w, (short)LOWORD(l), (short)HIWORD(l)); return COleControl::OnWindowlessMessage(m, w, l, r); }
    BOOL CreateControlWindow(HWND h, const CRect& p, LPCRECT c) override { L("CreateControlWindow %s | %s", RS(&p), RS(c)); return COleControl::CreateControlWindow(h, p, c); }
    HRESULT OnOpen(BOOL t, LPMSG m) override { L("OnOpen %d", t); return COleControl::OnOpen(t, m); } void ResizeFrameWindow(int x, int y) override { L("ResizeFrameWindow"); COleControl::ResizeFrameWindow(x, y); } void OnFrameClose() override { L("OnFrameClose"); COleControl::OnFrameClose(); } HRESULT OnHide() override { L("OnHide"); return COleControl::OnHide(); }
    HRESULT OnActivateInPlace(BOOL u, LPMSG m) override { L("OnActivateInPlace %d %d", u, m != nullptr); HRESULT h = COleControl::OnActivateInPlace(u, m); L("OnActivateInPlace = %lx", h); return h; } void AddFrameLevelUI() override { L("AddFrameLevelUI"); COleControl::AddFrameLevelUI(); } void RemoveFrameLevelUI() override { L("RemoveFrameLevelUI"); COleControl::RemoveFrameLevelUI(); }
    BOOL BuildSharedMenu() override { BOOL b = COleControl::BuildSharedMenu(); L("BuildSharedMenu %d", b); return b; } void DestroySharedMenu() override { L("DestroySharedMenu"); COleControl::DestroySharedMenu(); }
    LPCLSID GetPropPageIDs(ULONG& n) override { static CLSID p[2]; p[0] = PG1; p[1] = PG2; n = pages; if (!pages) { LPCLSID x = COleControl::GetPropPageIDs(n); if (deep) L("base pages %d %lu", x != nullptr, n); return x; } return p; }
    void SetInitialDataFormats() override { L("SetInitialDataFormats"); COleControl::SetInitialDataFormats(); } void OnReflectorDestroyed() override { L("OnReflectorDestroyed"); COleControl::OnReflectorDestroyed(); }
    void OnFinalRelease() override { L("OnFinalRelease"); COleControl::OnFinalRelease(); }
    LRESULT DefWindowProc(UINT m, WPARAM w, LPARAM l) override { LRESULT r = COleControl::DefWindowProc(m, w, l); if (logmsg) L("def %x %llx %llx = %llx", m, (long long)w, (long long)l, (long long)r); return r; }
    long GetVal() { return vals[0]; } void SetVal(long v) { if (!BoundPropertyRequestEdit(1)) SetNotPermitted(); vals[0] = v; SetModifiedFlag(); BoundPropertyChanged(1); }
    void Show(const char* t = "state") const { Log("%s: ip%d ui%d pend%d open%d ex%d wl%d nored%d chg%d mod%d init%d uidead%d auto%d refl%d hwnd%d pos %s off %ld,%ld ext %ld,%ld trk%d frm%d doc%d site%d ctl%d opt%d btn%d dbl%d frz%lu", t, m_bInPlaceActive, m_bUIActive, m_bPendingUIActivation, m_bOpen, m_bInPlaceSiteEx, m_bInPlaceSiteWndless, m_bNoRedraw, m_bChangingExtent, m_bModified, m_bInitialized, m_bUIDead, m_bAutoClip, m_bMsgReflect, m_hWnd != nullptr, RS(&m_rcPos), m_ptOffset.x, m_ptOffset.y, m_cxExtent, m_cyExtent, m_pRectTracker != nullptr, m_pInPlaceFrame != nullptr, m_pInPlaceDoc != nullptr, m_pInPlaceSite != nullptr, m_pControlSite != nullptr, m_bOptimizedDraw, m_iButtonState, m_iDblClkState, m_cEventsFrozen); }
    void Props(const char* t = "props") const { Log("%s: back%lx fore%lx text'%ls' app%d border%d en%d ready%ld auto%d count%d vbx%d simple%d verl%lx track%u last%u font%d prev%d dp%d %lu", t, m_clrBackColor, m_clrForeColor, m_strText.GetString(), m_sAppearance, m_sBorderStyle, m_bEnabled, m_lReadyState, m_bAutoMenuEnable, m_bCountOnAmbients, m_bConvertVBX, m_bSimpleFrame, m_dwVersionLoaded, m_nIDTracking, m_nIDLastMessage, m_font.m_pFont != nullptr, m_hFontPrev != nullptr, m_bDataPathPropertiesLoaded, m_dwDataPathVersionToReport); }
    static auto B_i() { return COleControl::GetThisInterfaceMap(); } static auto B_e() { return COleControl::GetThisEventMap(); } static auto B_c() { return COleControl::GetThisConnectionMap(); } static auto B_d() { return COleControl::GetThisDispatchMap(); } static auto B_m() { return COleControl::GetThisMessageMap(); }
    IUnknown* Unk() { return GetInterface(&IID_IUnknown); }
    friend struct T;
    DECLARE_DISPATCH_MAP()
    DECLARE_EVENT_MAP()
    DECLARE_MESSAGE_MAP()
};
#undef L
#define HR(x) do { HRESULT h_ = (x); Log("%s = %lx", #x, h_); } while (0)
#define SHOW(x) Log("%s = %lld", #x, (long long)(x))
#define SEC(n) printf("[%s]\n", n)
inline void Pump(int ms = 0) { MSG m; DWORD e = GetTickCount() + ms; do { while (::PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) { ::TranslateMessage(&m); ::DispatchMessageW(&m); } if (ms) Sleep(5); } while (ms && GetTickCount() < e); }
