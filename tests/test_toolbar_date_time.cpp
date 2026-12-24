// CMFCToolBarDateTimeCtrl in a toolbar and without a window. Runs against either library.
#include <afxwin.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <afxtoolbardatetimectrl.h>

#include <cstdio>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

class App : public CWinAppEx {
public:
    using CWinAppEx::SetRegistryKey;
} app;

class Frame : public CFrameWndEx {};

class Bar : public CMFCToolBar {
public:
    using CMFCToolBar::InsertButton;
    static void Customize(BOOL on) { CMFCToolBar::SetCustomizeMode(on); }
    void OnUpdateCmdUI(CFrameWnd*, BOOL) override {}   // the commands have no handlers
};

class DateBox : public CMFCToolBarDateTimeCtrl {
public:
    DateBox() = default;
    DateBox(UINT id, int width = 0, DWORD style = 0) : CMFCToolBarDateTimeCtrl(id, 0, style, width) {}
    using CMFCToolBarDateTimeCtrl::AdjustRect;
    using CMFCToolBarDateTimeCtrl::m_bHorz;
    using CMFCToolBarDateTimeCtrl::m_dwStyle;
    using CMFCToolBarDateTimeCtrl::m_dwTimeStatus;
    using CMFCToolBarDateTimeCtrl::m_iWidth;
    using CMFCToolBarDateTimeCtrl::m_rect;
    using CMFCToolBarDateTimeCtrl::m_sizeText;
    using CMFCToolBarDateTimeCtrl::m_time;

    BOOL editable = TRUE;
    BOOL IsEditable() const override { return editable; }
    CRect Bounds() {
        CRect bounds;
        ::GetWindowRect(GetHwnd(), bounds);
        GetDateTimeCtrl()->GetParent()->ScreenToClient(bounds);
        return bounds;
    }
    int Year() const {
        SYSTEMTIME time{};
        return GetTime(&time) == GDT_VALID ? time.wYear : 0;
    }
};

template<class Exception, class Call> bool Throws(Call call) {
    try {
        call();
    } catch (Exception* error) {
        error->Delete();
        return true;
    }
    return false;
}

SYSTEMTIME Day(int year, int month, int day) {
    SYSTEMTIME time{};
    time.wYear = WORD(year);
    time.wMonth = WORD(month);
    time.wDay = WORD(day);
    time.wHour = 12;
    FILETIME file;
    ::SystemTimeToFileTime(&time, &file);   // for the day of the week
    ::FileTimeToSystemTime(&file, &time);
    return time;
}

void CheckWithoutWindow(CWnd& window) {
    DateBox plain, box(5, 33, DTS_SHOWNONE);
    CHECK(plain.m_iWidth == 100 && plain.m_dwStyle == (WS_CHILD | WS_VISIBLE) && plain.m_bHorz && !plain.m_dwTimeStatus);
    const CTimeSpan age = CTime::GetCurrentTime() - plain.m_time;
    CHECK(age.GetTotalSeconds() >= 0 && age.GetTotalSeconds() < 60);
    CHECK(box.m_iWidth == 33 && box.m_dwStyle == (WS_CHILD | WS_VISIBLE | DTS_SHOWNONE));
    CHECK(!box.GetHwnd() && !box.GetDateTimeCtrl() && box.HaveHotBorder() && box.CanBeStretched());
    CHECK(!box.OnClick(&window) && !box.NotifyCommand(int(DTN_DATETIMECHANGE)));
    box.OnSize(70);
    CHECK(box.m_iWidth == 70 && box.m_rect == CRect(0, 0, 70, 0));

    box.m_time = CTime(1000000000);
    box.m_dwTimeStatus = GDT_NONE;
    box.m_strText = L"Label";
    DateBox copy(8);
    copy.CopyFrom(box);
    CHECK(copy.m_nID == 5 && copy.m_strText == L"Label" && copy.m_iWidth == 70 && copy.m_dwStyle == box.m_dwStyle);
    CHECK(copy.m_dwTimeStatus == GDT_VALID && copy.m_time != box.m_time);   // the copy keeps its time

    CClientDC dc(&window);
    CHECK(CSize(box.OnCalculateSize(&dc, CSize(23, 40), TRUE)) == CSize(70, 40));
    box.m_bTextBelow = TRUE;
    CSize size = box.OnCalculateSize(&dc, CSize(23, 40), TRUE);
    CHECK(size.cx == 70 && box.m_sizeText.cy > 0 && size.cy == 40 + box.m_sizeText.cy);
    size = box.OnCalculateSize(&dc, CSize(23, 40), FALSE);
    CHECK(size.cx == 23 && !box.m_bHorz && box.m_sizeText == CSize(0, 0));
    box.SetVisible(FALSE);
    CHECK(CSize(box.OnCalculateSize(&dc, CSize(23, 40), TRUE)) == CSize(0, 0) && !box.m_bHorz);
}

void CheckWindow(Bar& bar, DateBox& box) {
    CDateTimeCtrl* control = box.GetDateTimeCtrl();
    CHECK(control && control->GetParent() == &bar && control->GetDlgCtrlID() == int(box.m_nID) && !box.HaveHotBorder());
    CHECK(control->IsKindOf(RUNTIME_CLASS(CDateTimeCtrl)));

    // The button gets the height of the control and 3 pixels around it.
    const int height = afxGlobalData.GetTextHeight() + 6;
    box.m_sizeText = CSize(0, 0);
    box.m_rect = CRect(10, 5, 110, 5 + height + 20);
    box.OnMove();
    CHECK(box.Bounds() == CRect(13, 15, 107, 15 + height) && box.m_rect == CRect(10, 12, 110, 18 + height));
    box.OnMove();
    CHECK(box.Bounds() == CRect(13, 15, 107, 15 + height));
    box.OnSize(80);
    CHECK(box.Bounds() == CRect(13, 12, 87, 12 + height) && box.m_rect == CRect(10, 9, 90, 15 + height));

    box.OnShow(FALSE);
    CHECK(!box.IsWindowVisible() && box.HaveHotBorder() && !box.OnClick(&bar));
    box.m_rect = CRect(0, 0, 100, height);
    box.AdjustRect();
    CHECK(box.m_rect == CRect(0, 0, 100, height));
    box.OnShow(TRUE);
    CHECK(box.IsWindowVisible() && box.OnClick(&bar) && box.Bounds() == CRect(3, 0, 97, height));
    box.m_bHorz = FALSE;
    box.OnShow(TRUE);
    CHECK(!box.IsWindowVisible());
    CClientDC dc(&bar);
    box.OnCalculateSize(&dc, CSize(23, 40), TRUE);
    CHECK(box.IsWindowVisible());
    box.OnCalculateSize(&dc, CSize(23, 40), FALSE);
    CHECK(!box.IsWindowVisible());
    box.OnCalculateSize(&dc, CSize(23, 40), TRUE);

    box.SetStyle(TBBS_DISABLED);
    CHECK(!control->IsWindowEnabled());
    box.SetStyle(0);
    CHECK(control->IsWindowEnabled());
    Bar::Customize(TRUE);
    box.editable = FALSE;
    box.SetStyle(0);
    CHECK(!control->IsWindowEnabled());
    box.editable = TRUE;
    box.SetStyle(TBBS_DISABLED);
    CHECK(control->IsWindowEnabled());
    Bar::Customize(FALSE);
    box.SetStyle(0);

    CToolTipCtrl tips;
    CHECK(tips.Create(&bar));
    CString tip = L"Tip";
    CHECK(box.OnUpdateToolTip(&bar, 0, tips, tip) && tips.GetToolCount() == 1);
    CHECK(box.OnCtlColor(&dc, CTLCOLOR_STATIC) == static_cast<HBRUSH>(afxGlobalData.brWindow.m_hObject));
    CHECK(dc.GetTextColor() == afxGlobalData.clrWindowText && dc.GetBkColor() == afxGlobalData.clrWindow);

    box.m_strText = L"Label";
    box.m_bTextBelow = TRUE;
    dc.SetTextColor(1);
    box.OnDraw(&dc, box.m_rect, nullptr, FALSE);
    CHECK(dc.GetTextColor() == 1);
    box.OnDraw(&dc, box.m_rect, nullptr);
    CHECK(dc.GetTextColor() == afxGlobalData.clrBtnText);
    box.m_nStyle = TBBS_DISABLED;
    box.OnDraw(&dc, box.m_rect, nullptr);
    CHECK(dc.GetTextColor() == afxGlobalData.clrGrayedText);
    box.m_nStyle = 0;
    box.m_bTextBelow = FALSE;
    CDC memory;
    CHECK(memory.CreateCompatibleDC(nullptr));
    CHECK(DateBox(9).OnDrawOnCustomizeList(&memory, CRect(5, 0, 205, 22), FALSE) == 200);
}

void CheckTimes(Bar& bar, DateBox& box) {
    SYSTEMTIME day = Day(2003, 4, 5);
    CHECK(box.SetTime(&day) && box.Year() == 2003 && box.m_time.GetYear() == 2003 && box.m_time.GetHour() == 12);
    CHECK(box.SetTime(COleDateTime(2004, 5, 6, 7, 8, 9)) && box.m_time == CTime(2004, 5, 6, 7, 8, 9));
    CTime time(2005, 6, 7, 8, 9, 10);
    CHECK(box.SetTime(&time) && box.m_time == time && box.Year() == 2005);
    time = CTime(-100000000);   // not a local time
    CHECK(!box.SetTime(&time) && box.Year() == 2005);

    // A button keeps its time in a CTime.
    day = Day(1950, 1, 1);
    CHECK(Throws<COleException>([&] { box.SetTime(&day); }) && box.Year() == 1950 && box.m_time.GetYear() == 2005);

    // Changes in the control come to the button with a notification.
    day = Day(2006, 1, 2);
    box.GetDateTimeCtrl()->SetTime(&day);
    CHECK(box.m_time.GetYear() == 2005);
    CHECK(box.NotifyCommand(0) && box.m_time.GetYear() == 2005);
    CHECK(box.NotifyCommand(int(DTN_DATETIMECHANGE)) && box.m_time.GetYear() == 2006);

    auto& same = *new DateBox(box.m_nID, 90);
    auto& none = *new DateBox(72, 90, DTS_SHOWNONE);
    bar.InsertButton(&same);
    bar.InsertButton(&none);
    bar.AdjustLayout();
    day = Day(2007, 1, 2);
    CHECK(box.SetTime(&day) && same.Year() == 2007 && same.m_time.GetYear() != 2007 && none.Year() != 2007);

    const UINT id = box.m_nID;
    CHECK(DateBox::GetByCmd(id) == &box && DateBox::GetByCmd(72) == &none && !DateBox::GetByCmd(9999));
    day = Day(2008, 1, 2);
    CHECK(DateBox::SetTimeAll(id, &day) && box.Year() == 2008 && same.Year() == 2008);
    CHECK(DateBox::SetTimeAll(id, COleDateTime(2009, 1, 2, 3, 4, 5)) && box.Year() == 2009 && same.Year() == 2009);
    time = CTime(2010, 1, 2, 3, 4, 5);
    CHECK(DateBox::SetTimeAll(id, &time) && box.Year() == 2010 && same.Year() == 2010);
    COleDateTime date;
    time = CTime(5);
    CHECK(DateBox::GetTimeAll(id, &day) == GDT_VALID && day.wYear == 2010 && day.wSecond == 5);
    CHECK(DateBox::GetTimeAll(id, date) && date.GetStatus() == COleDateTime::valid && date.GetYear() == 2010);
    CHECK(DateBox::GetTimeAll(id, time) == GDT_VALID && time == CTime(2010, 1, 2, 3, 4, 5));
    CHECK(!DateBox::SetTimeAll(9999, &day) && !DateBox::GetTimeAll(9999, date) && date.GetYear() == 2010);
    CHECK(DateBox::GetTimeAll(9999, &day) == GDT_NONE && DateBox::GetTimeAll(9999, time) == GDT_NONE);

    date.SetStatus(COleDateTime::null);
    CHECK(none.SetTime(date) && none.m_dwTimeStatus == GDT_NONE && !none.Year());
    none.OnChangeParentWnd(nullptr);
    none.OnChangeParentWnd(&bar);
    // On real Windows Microsoft's new control shows a date again.
    CHECK(none.GetHwnd() && none.SetTime(date) && !none.Year());
    date = COleDateTime(5.0);
    CHECK(DateBox::GetTimeAll(72, date) && date.GetStatus() == COleDateTime::null);
    CHECK(DateBox::GetTimeAll(72, time) == GDT_NONE && time.GetYear() == 2010);

    bar.InsertButton(new CMFCToolBarButton(77, 0));
    CHECK(Throws<CInvalidArgException>([] { DateBox::GetByCmd(77); }));
    CHECK(Throws<CInvalidArgException>([&] { DateBox::SetTimeAll(77, &day); }));

    DateBox page(id);   // for the customization dialog
    page.OnAddToCustomizePage();
    CHECK(page.m_iWidth == box.m_iWidth && !page.GetHwnd());
}

void CheckArchive(DateBox& box) {
    const CTime time(2011, 2, 3, 4, 5, 6);
    CHECK(box.SetTime(&time));
    CMemFile file;
    {
        CArchive archive(&file, CArchive::store);
        box.Serialize(archive);
        DateBox none(9, 44, DTS_SHOWNONE);
        none.m_dwTimeStatus = GDT_NONE;
        none.Serialize(archive);
        // Older programs wrote 32 bits.
        none.CMFCToolBarButton::Serialize(archive);
        archive << 45 << DWORD(WS_CHILD) << DWORD(GDT_VALID) << DWORD(1000000);
    }
    file.SeekToBegin();
    CArchive archive(&file, CArchive::load);
    DateBox loaded, none, old;
    loaded.Serialize(archive);
    none.Serialize(archive);
    old.Serialize(archive);
    CHECK(loaded.m_nID == box.m_nID && loaded.m_iWidth == box.m_iWidth && loaded.m_rect.Width() == box.m_iWidth);
    CHECK(loaded.m_time == time && loaded.m_dwTimeStatus == GDT_VALID && loaded.m_dwStyle == box.m_dwStyle);
    CHECK(none.m_nID == 9 && none.m_iWidth == 44 && none.m_dwTimeStatus == GDT_NONE && (none.m_dwStyle & DTS_SHOWNONE));
    CHECK(old.m_iWidth == 45 && old.m_time.GetTime() == 1000000);

    // The control shows a loaded time.
    const CTime later(2020, 1, 1, 0, 0, 0);
    CHECK(box.SetTime(&later) && box.Year() == 2020);
    file.SeekToBegin();
    CArchive again(&file, CArchive::load);
    box.Serialize(again);
    CHECK(box.Year() == 2011 && box.m_time == time);
}

void CheckMenuAndDrag(DateBox& box) {
    // A menu item has the tooltip of the command as its text.
    CMFCToolBarMenuButton item;
    item.m_strText = L"old";
    CHECK(box.ExportToMenuButton(item) && item.m_strText == L"old");   // there is no such string

    COleDataSource source;
    CHECK(box.PrepareDrag(source));
    COleDataObject data;
    data.Attach(static_cast<IDataObject*>(source.GetInterface(&IID_IDataObject)), FALSE);
    CMFCToolBarButton* dragged = CMFCToolBarButton::CreateFromOleData(&data);
    CHECK(dragged && dragged->IsKindOf(RUNTIME_CLASS(CMFCToolBarDateTimeCtrl)) && dragged->m_nID == box.m_nID && !dragged->GetHwnd());
    delete dragged;
}

void CheckParents(Frame& frame, Bar& bar, DateBox& box) {
    const CTime time(2012, 1, 2, 3, 4, 5);
    CHECK(box.SetTime(&time));
    const HWND first = box.GetHwnd();
    box.OnChangeParentWnd(&bar);
    CHECK(box.GetHwnd() == first);
    Bar second;
    CHECK(second.Create(&frame, AFX_DEFAULT_TOOLBAR_STYLE, 502));
    box.OnChangeParentWnd(&second);
    CHECK(!::IsWindow(first) && box.GetDateTimeCtrl()->GetParent() == &second && box.Year() == 2012);
    box.OnChangeParentWnd(nullptr);
    CHECK(!box.GetDateTimeCtrl() && box.m_time == time);
    box.OnChangeParentWnd(&bar);
    CHECK(box.GetHwnd() && box.Year() == 2012);
    second.DestroyWindow();
}
}  // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_WIN95_CLASSES | ICC_DATE_CLASSES};
    CHECK(::InitCommonControlsEx(&controls));
    app.SetRegistryKey(L"OpenMFC toolbar date and time tests");

    auto& frame = *new Frame;
    CHECK(frame.Create(nullptr, L"Date and time", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(20, 20, 620, 420)));
    app.m_pMainWnd = &frame;
    ::SetCursorPos(1000, 700);   // away from the toolbar
    CheckWithoutWindow(frame);

    Bar bar;
    CHECK(bar.Create(&frame, AFX_DEFAULT_TOOLBAR_STYLE, 501));
    auto& box = *new DateBox(71, 100);
    bar.InsertButton(&box);
    bar.AdjustLayout();
    CheckWindow(bar, box);
    CheckTimes(bar, box);
    CheckArchive(box);
    CheckMenuAndDrag(box);
    CheckParents(frame, bar, box);
    bar.DestroyWindow();
    std::puts("Toolbar date and time tests passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
