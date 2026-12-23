// The description of a ribbon and its XML form. Runs against either library.
#include <afxwin.h>
#include <afxribboninfo.h>

#include <algorithm>
#include <climits>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>
#include <cstring>
#include <cstdio>
#include <dbghelp.h>
namespace diag {
inline LONG CALLBACK Report(EXCEPTION_POINTERS* info) {
    if (info->ExceptionRecord->ExceptionCode != 0xc0000005) return 0;
    void* frames[40]; const int count = ::CaptureStackBackTrace(0, 40, frames, nullptr);
    std::printf("DIAG crash at %p kind %llx address %llx\n", info->ExceptionRecord->ExceptionAddress, (unsigned long long)info->ExceptionRecord->ExceptionInformation[0], (unsigned long long)info->ExceptionRecord->ExceptionInformation[1]);
    for (int i = 0; i < count; ++i) { HMODULE m = nullptr; char name[MAX_PATH] = ""; ::GetModuleHandleExA(6, (LPCSTR)frames[i], &m); ::GetModuleFileNameA(m, name, MAX_PATH); const char* s = std::strrchr(name, '\\'); std::printf("DIAG   %s+%llx\n", s ? s + 1 : name, (unsigned long long)((char*)frames[i] - (char*)m)); }
    std::fflush(stdout); return 0;
}
struct Install { Install() { ::AddVectoredExceptionHandler(1, Report); } }; inline Install install;
}


namespace {
#define CHECK_(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)
#define CHECK(...) do { std::printf("DIAG line %d\n", __LINE__); CHECK_((__VA_ARGS__)); } while (0)

using Info = CMFCRibbonInfo;
using Parser = Info::XRibbonInfoParser;
using Text = std::wstring;

// A tree of nodes in memory which has the interface of the XML parser.
struct Node {
    Text name, text;
    std::vector<std::unique_ptr<Node>> children;

    Node* Find(LPCWSTR child) {
        for (auto& node : children) if (node->name == child) return node.get();
        return nullptr;
    }
    Node* Add(LPCWSTR child, LPCWSTR value = L"") {
        children.emplace_back(new Node{child, value});
        return children.back().get();
    }
    Text Xml() const {
        Text result = L"<" + name + L">" + text;
        for (auto& node : children) result += node->Xml();
        return result + L"</" + name + L">";
    }
};

std::unique_ptr<Node> ParseNode(const wchar_t*& at) {
    std::unique_ptr<Node> node(new Node);
    for (++at; *at != L'>'; ++at) node->name += *at;
    ++at;
    while (at[0] != L'<' || at[1] != L'/') {
        if (*at == L'<') node->children.push_back(ParseNode(at));
        else node->text += *at++;
    }
    while (*at++ != L'>') {}
    return node;
}

std::unique_ptr<Node> Tree(const Text& content) {
    const Text text = L"<r>" + content + L"</r>";
    const wchar_t* at = text.c_str();
    return ParseNode(at);
}

int calls, failAt = -1, alive;
bool Fails() { return calls++ == failAt; }

struct Memory : Parser {
    Node* node;
    explicit Memory(Node* n) : node(n) { ++alive; }
    ~Memory() override { --alive; }

    struct Collection : Info::XRibbonInfoParserCollection {
        std::vector<std::unique_ptr<Memory>> items;
        UINT GetCount() const override { return static_cast<UINT>(items.size()); }
        Parser* GetItem(UINT index) override { return items[index].get(); }
    };

    BOOL Add(const CString& name, Parser** value) override {
        if (Fails()) return FALSE;
        *value = new Memory(node->Add(name));
        return TRUE;
    }
    BOOL Read(const CString& name, Parser** value) override {
        Node* child = Fails() ? nullptr : node->Find(name);
        if (child) *value = new Memory(child);
        return child != nullptr;
    }
    BOOL ReadCollection(const CString& name, Info::XRibbonInfoParserCollection** value) override {
        if (Fails()) return FALSE;
        auto* collection = new Collection;
        for (auto& child : node->children)
            if (child->name == name.GetString()) collection->items.emplace_back(new Memory(child.get()));
        *value = collection;
        return TRUE;
    }
    BOOL ReadString(const CString& name, CString& value) override {
        Node* child = Fails() ? nullptr : node->Find(name);
        if (child) value = child->text.c_str();
        return child != nullptr;
    }
    BOOL ReadValue(CString& value) override {
        value = node->text.c_str();
        return !Fails();
    }
    BOOL WriteString(const CString& name, const CString& value, const CString& defaultValue) override {
        if (Fails()) return FALSE;
        if (value != defaultValue) node->Add(name, value);
        return TRUE;
    }
};

template<class Record>
Text Written(Record& record, BOOL result = TRUE) {
    Node node{L"r"};
    calls = 0;
    {
        Memory parser(&node);
        CHECK(record.Write(parser) == result);
    }
    CHECK(alive == 0);
    const Text xml = node.Xml();
    return xml.substr(3, xml.size() - 7);
}

template<class Record>
BOOL ReadFrom(Record& record, const Text& content) {
    auto node = Tree(content);
    BOOL result;
    calls = 0;
    {
        Memory parser(node.get());
        result = record.Read(parser);
    }
    CHECK(alive == 0);
    return result;
}

Text Tag(LPCWSTR name, const Text& content) { return Text(L"<") + name + L">" + content + L"</" + name + L">"; }
Text Named(LPCWSTR name, const Text& content = L"") { return Tag(L"ELEMENT_NAME", name) + content; }
Text Item(LPCWSTR name, const Text& content = L"") { return Tag(L"ELEMENT", Named(name, content)); }

const LPCWSTR names[] = {
    L"Button", L"Button_Check", L"Button_Color", L"Button_Undo", L"Button_Gallery", L"Button_LinkCtrl", L"Button_Main",
    L"Button_Main_Panel", L"Button_Launch", L"Label", L"Edit", L"ComboBox", L"ComboBox_Font", L"Slider", L"Progress",
    L"Separator", L"Group", L"Panel", L"Category", L"Context", L"Category_Main", L"QAT", L"RibbonBar"};

const Text flags = L"<PALETTE_TOP>FALSE</PALETTE_TOP><ALWAYS_LARGE>FALSE</ALWAYS_LARGE>";
const Text button = flags + L"<INDEX_SMALL>-1</INDEX_SMALL><INDEX_LARGE>-1</INDEX_LARGE><DEFAULT_COMMAND>TRUE</DEFAULT_COMMAND>";
const Text barFlags = L"<ENABLE_TOOLTIPS>TRUE</ENABLE_TOOLTIPS><ENABLE_TOOLTIPS_DESCRIPTION>TRUE</ENABLE_TOOLTIPS_DESCRIPTION>"
    L"<ENABLE_KEYS>TRUE</ENABLE_KEYS><ENABLE_PRINTPREVIEW>TRUE</ENABLE_PRINTPREVIEW>"
    L"<ENABLE_DRAWUSINGFONT>FALSE</ENABLE_DRAWUSINGFONT>";

void TestTypes() {
    const Text gallery = L"<BUTTON_MODE>TRUE</BUTTON_MODE><MENU_RESIZE>FALSE</MENU_RESIZE><MENU_RESIZE_VERTICAL>FALSE</MENU_RESIZE_VERTICAL>";
    const Text edit = L"<WIDTH_FLOATY>0</WIDTH_FLOATY><SPIN_BUTTONS>FALSE</SPIN_BUTTONS>";
    const Text lists = L"<DROPDOWN_LIST>TRUE</DROPDOWN_LIST><DROPDOWN_LIST_RESIZE>TRUE</DROPDOWN_LIST_RESIZE>";
    const Text defaults[] = {
        button + L"<ALWAYS_DESCRIPTION>FALSE</ALWAYS_DESCRIPTION>", button,
        button + gallery + L"<ICONS_IN_ROW>5</ICONS_IN_ROW><SIZE_ICON>22, 22</SIZE_ICON><COLOR>0, 0, 0</COLOR>"
            L"<SIMPLE_LOOK>FALSE</SIMPLE_LOOK><AUTOMATIC_BTN><COLOR>0, 0, 0</COLOR><PALETTE_TOP>TRUE</PALETTE_TOP>"
            L"<BORDER>FALSE</BORDER></AUTOMATIC_BTN><OTHER_BTN></OTHER_BTN>",
        button + gallery + L"<ICONS_IN_ROW>-1</ICONS_IN_ROW><SIZE_ICON>0, 0</SIZE_ICON>",
        button + gallery + L"<ICONS_IN_ROW>-1</ICONS_IN_ROW><SIZE_ICON>0, 0</SIZE_ICON>",
        button, button, button, button, button,
        button + L"<WIDTH>0</WIDTH>" + edit,
        button + L"<WIDTH>108</WIDTH>" + edit + L"<EDIT_BOX>FALSE</EDIT_BOX>" + lists,
        button + L"<WIDTH>108</WIDTH>" + edit + L"<EDIT_BOX>TRUE</EDIT_BOX>" + lists +
            L"<FONT_TYPE>7</FONT_TYPE><CHAR_SET>1</CHAR_SET><PITCH_AND_FAMILY>0</PITCH_AND_FAMILY>",
        flags + L"<STYLE>0</STYLE><WIDTH>100</WIDTH><MIN>0</MIN><MAX>100</MAX><POS>0</POS><ZOOM_BUTTONS>FALSE</ZOOM_BUTTONS>",
        flags + L"<WIDTH>100</WIDTH><HEIGHT>22</HEIGHT><MIN>0</MIN><MAX>100</MAX><POS>0</POS><INFINITE>FALSE</INFINITE>",
        L"<HORIZ>FALSE</HORIZ>", L"",
        L"<INDEX>-1</INDEX><JUSTIFY_COLUMNS>FALSE</JUSTIFY_COLUMNS><CENTER_COLUMN_VERT>FALSE</CENTER_COLUMN_VERT>",
        L"", L"<COLOR>0</COLOR>", L"", L"<QAT_TOP>TRUE</QAT_TOP>", barFlags};
    for (int i = 0; i < _countof(names); ++i) {
        const auto type = static_cast<Info::XElementType>(i);
        CHECK(!wcscmp(Info::ElementNameFromType(type), names[i]) && Info::ElementTypeFromName(names[i]) == type);
        std::unique_ptr<Info::XBase> record(Info::XBase::CreateFromType(type));
        CHECK(record && record->GetElementType() == type);
        std::unique_ptr<Info::XElement> element(Info::XElement::CreateFromType(type));
        CHECK((element != nullptr) == (type <= Info::e_TypeGroup));
        // A group and a main category without contents write nothing.
        const bool nothing = type == Info::e_TypeGroup || type == Info::e_TypeCategoryMain;
        CHECK(Written(*record) == (nothing ? Text() : Named(names[i], defaults[i])));
        // Nothing to read is no error, except for a group.
        CHECK(ReadFrom(*record, L"") == (type != Info::e_TypeGroup));
        CHECK(ReadFrom(*record, L"<OTHER>1</OTHER>") == (type != Info::e_TypeGroup));
        CHECK(Written(*record) == (nothing ? Text() : Named(names[i], defaults[i])));
    }
    CHECK(!Info::ElementNameFromType(Info::e_TypeUnknown));
    CHECK(!Info::XBase::CreateFromType(Info::e_TypeUnknown) && !Info::XElement::CreateFromType(Info::e_TypeUnknown));
    CHECK(Info::ElementTypeFromName(L"BUTTON_check") == Info::e_TypeButton_Check);
    CHECK(Info::ElementTypeFromName(L"") == Info::e_TypeUnknown && Info::ElementTypeFromName(L"Button ") == Info::e_TypeUnknown);
}

// Every property has a value other than its default.
Text Full(LPCWSTR id) {
    const Text value(id);
    const Text element = Tag(L"ID", Tag(L"NAME", L"ID_" + value) + Tag(L"VALUE", value)) + Tag(L"TEXT", L"text " + value) +
        L"<TOOLTIP>tip</TOOLTIP><DESCRIPTION>description</DESCRIPTION><KEYS>k</KEYS><KEYS_MENU>m</KEYS_MENU>"
        L"<PALETTE_TOP>TRUE</PALETTE_TOP><ALWAYS_LARGE>TRUE</ALWAYS_LARGE>";
    const Text start = element + L"<INDEX_SMALL>3</INDEX_SMALL><INDEX_LARGE>4</INDEX_LARGE><DEFAULT_COMMAND>FALSE</DEFAULT_COMMAND>";
    const Text children = Tag(L"ELEMENTS", Item(L"Button", button + L"<ALWAYS_DESCRIPTION>FALSE</ALWAYS_DESCRIPTION>") +
        Item(L"Separator", L"<HORIZ>TRUE</HORIZ>"));
    const Text common = start + children;
    const Text gallery = L"<BUTTON_MODE>FALSE</BUTTON_MODE><MENU_RESIZE>TRUE</MENU_RESIZE><MENU_RESIZE_VERTICAL>TRUE</MENU_RESIZE_VERTICAL>"
        L"<ICONS_IN_ROW>6</ICONS_IN_ROW><SIZE_ICON>17, 19</SIZE_ICON><GROUPS><GROUP><NAME>first</NAME><ITEMS>2</ITEMS></GROUP>"
        L"<GROUP><ITEMS>-1</ITEMS></GROUP></GROUPS>";
    const Text edit = L"<WIDTH>70</WIDTH><WIDTH_FLOATY>71</WIDTH_FLOATY><SPIN_BUTTONS>TRUE</SPIN_BUTTONS><MIN>-5</MIN><MAX>5</MAX>";
    const Text combo = L"<EDIT_BOX>TRUE</EDIT_BOX><DROPDOWN_LIST>FALSE</DROPDOWN_LIST><DROPDOWN_LIST_RESIZE>FALSE</DROPDOWN_LIST_RESIZE>"
        L"<VALUE>v</VALUE><ITEMS><ITEM>one</ITEM><ITEM></ITEM><ITEM> three </ITEM></ITEMS>";
    return Tag(L"ELEMENTS",
        Item(L"Button", start + L"<ALWAYS_DESCRIPTION>TRUE</ALWAYS_DESCRIPTION>" + children) + Item(L"Button_Check", common) +
        Item(L"Button_Color", common + gallery + L"<COLOR>1, 2, 3</COLOR><SIMPLE_LOOK>TRUE</SIMPLE_LOOK><AUTOMATIC_BTN><LABEL>a</LABEL>"
            L"<TOOLTIP>b</TOOLTIP><COLOR>255, 0, 7</COLOR><PALETTE_TOP>FALSE</PALETTE_TOP><BORDER>TRUE</BORDER></AUTOMATIC_BTN>"
            L"<OTHER_BTN><LABEL>c</LABEL><TOOLTIP>d</TOOLTIP></OTHER_BTN>") +
        Item(L"Button_Undo", common + gallery) + Item(L"Button_Gallery", common + gallery) +
        Item(L"Button_LinkCtrl", common + L"<LINK>http://localhost/</LINK>") + Item(L"Button_Main", common) +
        Item(L"Button_Main_Panel", common) + Item(L"Button_Launch", common) + Item(L"Label", common) +
        Item(L"Edit", common + edit + L"<VALUE>v</VALUE>") + Item(L"ComboBox", common + edit + L"<VALUE>v</VALUE>" + combo) +
        Item(L"ComboBox_Font", common + edit + L"<VALUE>v</VALUE>" + combo +
            L"<FONT_TYPE>4</FONT_TYPE><CHAR_SET>200</CHAR_SET><PITCH_AND_FAMILY>34</PITCH_AND_FAMILY>") +
        Item(L"Slider", element + L"<STYLE>9</STYLE><WIDTH>80</WIDTH><MIN>-9</MIN><MAX>9</MAX><POS>8</POS><ZOOM_BUTTONS>TRUE</ZOOM_BUTTONS>") +
        Item(L"Progress", element + L"<WIDTH>80</WIDTH><HEIGHT>9</HEIGHT><MIN>-9</MIN><MAX>9</MAX><POS>-8</POS><INFINITE>TRUE</INFINITE>") +
        Item(L"Separator", L"<HORIZ>TRUE</HORIZ>") + Item(L"Group", children));
}

Text Document() {
    const Text launch = Tag(L"BUTTON_LAUNCH", Named(L"Button_Launch", L"<ID><VALUE>7</VALUE></ID>" + button));
    const Text panel = Tag(L"PANEL", Named(L"Panel", L"<NAME>panel</NAME><KEYS>p</KEYS><INDEX>2</INDEX><JUSTIFY_COLUMNS>TRUE</JUSTIFY_COLUMNS>"
        L"<CENTER_COLUMN_VERT>TRUE</CENTER_COLUMN_VERT>" + launch + Full(L"100")));
    const Text category = Tag(L"CATEGORY", Named(L"Category", L"<NAME>category</NAME><KEYS>c</KEYS>" +
        Tag(L"PANELS", panel + panel) + Full(L"200")));
    Text bar = barFlags;
    bar.replace(bar.find(L"TRUE"), 4, L"FALSE");
    return Named(L"RibbonBar", bar + Tag(L"BUTTON_MAIN", Named(L"Button_Main", button + Full(L"300"))) +
        Tag(L"CATEGORY_MAIN", Named(L"Category_Main", L"<NAME>main</NAME>" + Full(L"400") +
            L"<RECENT_FILE_LIST><ENABLE>TRUE</ENABLE><LABEL>recent</LABEL><WIDTH>250</WIDTH></RECENT_FILE_LIST>")) +
        Tag(L"QAT_ELEMENTS", Named(L"QAT", L"<QAT_TOP>FALSE</QAT_TOP><ITEMS><ITEM><ID><NAME>ID_A</NAME><VALUE>1</VALUE></ID>"
            L"<VISIBLE>FALSE</VISIBLE></ITEM><ITEM><VISIBLE>TRUE</VISIBLE></ITEM></ITEMS>")) +
        Tag(L"TAB_ELEMENTS", Named(L"Group", Full(L"500"))) + Tag(L"CATEGORIES", category + category) +
        Tag(L"CONTEXTS", Tag(L"CONTEXT", Named(L"Context", L"<ID><VALUE>8</VALUE></ID><TEXT>context</TEXT><COLOR>5</COLOR>" +
            Tag(L"CATEGORIES", category)))));
}

void TestRoundTrip() {
    Info::XRibbonBar bar;
    const Text document = Document();
    CHECK(ReadFrom(bar, document) && Written(bar) == document);

    // The lists grow when a second document is read, and the main parts are replaced.
    CHECK(ReadFrom(bar, document));
    CHECK(bar.m_arCategories.GetSize() == 4 && bar.m_arContexts.GetSize() == 2 && bar.m_QAT.m_arItems.GetSize() == 4);
    CHECK(bar.m_TabElements.m_arButtons.GetSize() == 34 && bar.m_btnMain->m_arSubItems.GetSize() == 17);
    CHECK(bar.m_MainCategory->m_arElements.GetSize() == 17);

    // Every order of the nodes gives the same description.
    auto node = Tree(document);
    struct Reverse {
        static void All(Node& node) {
            if (node.children.size() > 1 && node.children[0]->name != node.children[1]->name)
                std::reverse(node.children.begin(), node.children.end());
            for (auto& child : node.children) All(*child);
        }
    };
    Reverse::All(*node);
    Info::XRibbonBar reversed;
    {
        Memory parser(node.get());
        CHECK(reversed.Read(parser));
    }
    CHECK(Written(reversed) == document);
}

void TestValues() {
    struct { LPCWSTR text; BOOL parsed, flag; int number; BOOL color; COLORREF rgb; BOOL size; int cx, cy; } cases[] = {
        {L"", FALSE}, {L" ", TRUE, FALSE, 0, TRUE, 0}, {L" TRUE ", TRUE, TRUE, 0, TRUE, 0}, {L"true", TRUE, FALSE, 0, TRUE, 0},
        {L"1", TRUE, FALSE, 1, TRUE, 1}, {L" -12abc", TRUE, FALSE, -12, TRUE, COLORREF(-12)}, {L"0x10", TRUE, FALSE, 0, TRUE, 0},
        {L"99999999999", TRUE, FALSE, INT_MAX, TRUE, INT_MAX}, {L"-99999999999", TRUE, FALSE, INT_MIN, TRUE, COLORREF(INT_MIN)},
        {L"1,2", TRUE, FALSE, 1, FALSE, 0, TRUE, 1, 2}, {L"a, b", TRUE, FALSE, 0, FALSE, 0, TRUE, 0, 0},
        {L"1, 2, 3", TRUE, FALSE, 1, TRUE, RGB(1, 2, 3)}, {L"300,-1,3", TRUE, FALSE, 300, TRUE, RGB(44, 255, 3)},
        {L"1,2,3,4", TRUE, FALSE, 1}, {L"5, , 6,", TRUE, FALSE, 5, FALSE, 0, TRUE, 5, 6}, {L", 4", TRUE, FALSE, 0, TRUE, 4}, {L",", TRUE, FALSE, 0, TRUE, 0}};
    for (auto& test : cases) {
        Node node{L"r"};
        node.Add(L"n", test.text);
        Memory memory(&node);
        Parser& parser = memory;
        BOOL flag = 77;
        int number = 77;
        UINT value = 77;
        COLORREF color = 77;
        CSize size(77, 78);
        CHECK(parser.ReadBool(L"n", flag) == test.parsed && flag == (test.parsed ? test.flag : 77));
        CHECK(parser.ReadInt(L"n", number) == test.parsed && number == (test.parsed ? test.number : 77));
        CHECK(parser.ReadUInt(L"n", value) == test.parsed && value == static_cast<UINT>(test.parsed ? test.number : 77));
        CHECK(parser.ReadColor(L"n", color) == test.color && color == (test.color ? test.rgb : 77));
        CHECK(parser.ReadSize(L"n", size) == test.size && size == (test.size ? CSize(test.cx, test.cy) : CSize(77, 78)));
        CHECK(!parser.ReadInt(L"m", number) && !parser.ReadBool(L"m", flag) && !parser.ReadColor(L"m", color));
    }
    Node node{L"r"};
    Memory memory(&node);
    Parser& parser = memory;
    // The default does not matter.
    CHECK(parser.WriteBool(L"b", 5, 5) && parser.WriteInt(L"i", INT_MIN, INT_MIN) && parser.WriteUInt(L"u", UINT_MAX, 0));
    CHECK(parser.WriteColor(L"c", 0x12345678, 0) && parser.WriteSize(L"s", CSize(-1, 2), CSize(-1, 2)));
    CHECK(node.Xml() == L"<r><b>TRUE</b><i>-2147483648</i><u>4294967295</u><c>120, 86, 52</c><s>-1, 2</s></r>");
}

void TestOddDocuments() {
    Info::XElementSlider slider;
    CHECK(ReadFrom(slider, L"<POS>500</POS>") && slider.m_nPos == 100);
    CHECK(ReadFrom(slider, L"<MIN>50</MIN><MAX>20</MAX><POS>30</POS>") && slider.m_nMin == 50 && slider.m_nMax == 20 && slider.m_nPos == 20);
    Info::XElementProgressBar progress;
    CHECK(ReadFrom(progress, L"<MIN>50</MIN>") && progress.m_nPos == 50);
    // The range counts only together with spin buttons.
    Info::XElementEdit edit;
    CHECK(ReadFrom(edit, L"<MIN>1</MIN><MAX>2</MAX>") && edit.m_nMin == INT_MAX && edit.m_nMax == INT_MAX);
    CHECK(ReadFrom(edit, L"<MIN>5</MIN><MAX>2</MAX><SPIN_BUTTONS>TRUE</SPIN_BUTTONS>") && edit.m_nMin == 5 && edit.m_nMax == 2);
    Info::XElementFontComboBox font;
    CHECK(ReadFrom(font, L"<CHAR_SET>300</CHAR_SET><PITCH_AND_FAMILY>-1</PITCH_AND_FAMILY><VALUE>x</VALUE>"));
    CHECK(font.m_nCharSet == 44 && font.m_nPitchAndFamily == 255 && font.m_strValue == L"x" && font.XElementEdit::m_strValue == L"x");
    // Unusable numbers keep the old ones, and only the first node of a name is used.
    Info::XElementButtonColor color;
    CHECK(ReadFrom(color, L"<SIZE_ICON>3</SIZE_ICON><COLOR>1,2</COLOR><TEXT>a</TEXT><TEXT>b</TEXT><ID><VALUE></VALUE></ID><ID><VALUE>7</VALUE></ID>"));
    CHECK(color.m_sizeIcon == CSize(22, 22) && color.m_clrColor == 0 && color.m_strText == L"a" && color.m_ID.IsEmpty());
    CHECK(CSize(color.m_Images.m_Image.GetImageSize()) == CSize(22, 22));

    // Unknown elements are skipped. A nested group may be empty, but not the group itself.
    Info::XElementGroup group;
    CHECK(!ReadFrom(group, L"<ELEMENTS>" + Item(L"Unknown") + L"<ELEMENT></ELEMENT></ELEMENTS>"));
    CHECK(ReadFrom(group, L"<ELEMENTS>" + Item(L"Group") + Item(L"button") + L"</ELEMENTS>") && group.m_arButtons.GetSize() == 2);
    Info::XPanel panel;
    CHECK(ReadFrom(panel, L"<BUTTON_LAUNCH><ELEMENT_NAME>Edit</ELEMENT_NAME><TEXT>t</TEXT></BUTTON_LAUNCH>"));
    CHECK(panel.m_btnLaunch.m_strText == L"t" && panel.m_btnLaunch.GetElementType() == Info::e_TypeButton_Launch);
    // The button is written only with a number.
    panel.m_btnLaunch.m_ID.m_Name = L"ID";
    CHECK(Written(panel).find(L"BUTTON_LAUNCH") == Text::npos);
    panel.m_btnLaunch.m_ID.m_Value = 1;
    CHECK(Written(panel).find(L"BUTTON_LAUNCH") != Text::npos);

    Info::XCategoryMain main;
    main.m_strName = L"name";
    CHECK(Written(main).empty());
    main.m_bRecentListEnable = TRUE;
    CHECK(Written(main) == Named(L"Category_Main", L"<NAME>name</NAME><RECENT_FILE_LIST><ENABLE>TRUE</ENABLE><WIDTH>300</WIDTH></RECENT_FILE_LIST>"));

    Info::XRibbonBar bar;
    CHECK(Written(bar) == Named(L"RibbonBar", barFlags));
    bar.m_QAT.m_bOnTop = FALSE;
    bar.m_MainCategory = new Info::XCategoryMain;
    CHECK(Written(bar) == Named(L"RibbonBar", barFlags + L"<CATEGORY_MAIN></CATEGORY_MAIN>" +
        Tag(L"QAT_ELEMENTS", Named(L"QAT", L"<QAT_TOP>FALSE</QAT_TOP>"))));

    Info::XQAT qat;
    Info::XQAT::XQATItem item;
    CHECK(item.m_bVisible && qat.AddItem(item) == 0 && qat.AddItem(item) == 1);
}

// Properties may fail. Only the name of a record and its lists count.
void TestFailures() {
    Info::XElementButton parent;
    parent.m_arSubItems.Add(new Info::XElementSeparator);
    parent.m_arSubItems.Add(new Info::XElementSeparator);
    CHECK(!Written(parent).empty() && calls == 19);
    enum { Name = 0, List = 12, First = 13, FirstName = 14, Second = 16, SecondName = 17 };
    for (failAt = 0; failAt < 19; ++failAt) {
        const bool stops = failAt == Name || failAt == List;
        const bool fails = stops || failAt == First || failAt == FirstName || failAt == Second || failAt == SecondName;
        const Text xml = Written(parent, !fails);
        CHECK((xml.find(L"HORIZ") == Text::npos) == stops);
        if (stops) CHECK(calls == failAt + 1);
    }
    failAt = 2;
    Info::XQAT qat;
    qat.AddItem(Info::XQAT::XQATItem());
    CHECK(Written(qat) == Named(L"QAT", L"<QAT_TOP>TRUE</QAT_TOP>"));
    failAt = -1;
}

int order;
struct Spy : Info::XElementButton {
    int number;
    explicit Spy(int n) : XElementButton(Info::e_TypeLabel), number(n) {}
    ~Spy() override { order = order * 10 + number; }
    BOOL Write(Parser&) override { order = order * 10 + number; return number != 1; }
};

void TestVirtualCalls() {
    order = 0;
    {
        Info::XCategory category;
        auto* panel = new Info::XPanel;
        category.m_arPanels.Add(panel);
        panel->m_arElements.Add(new Spy(2));
        panel->m_arElements.Add(new Spy(3));
        category.m_arElements.Add(new Spy(4));
        CHECK(!Written(category).empty() && order == 234);
        order = 0;
    }
    CHECK(order == 234);
    order = 0;
    Info::XElementGroup group;
    group.m_arButtons.Add(new Spy(1));
    group.m_arButtons.Add(new Spy(2));
    CHECK(Written(group, FALSE) == Named(L"Group", L"<ELEMENTS><ELEMENT></ELEMENT><ELEMENT></ELEMENT></ELEMENTS>") && order == 12);
}

void SetImage(Info::XImage& image, UINT id) {
    image.m_ID.m_Value = id;
    CBitmap bitmap;
    CHECK(bitmap.CreateBitmap(32, 16, 1, 32, nullptr));
    image.m_Image.SetImageSize(CSize(16, 16));
    CHECK(image.m_Image.AddImage(static_cast<HBITMAP>(bitmap), TRUE) >= 0);
}

struct Tested : Info {
    using Info::AddElementImages;
    BOOL ReadNode(Node& node) { Memory parser(&node); return Info::Read(parser); }
    BOOL WriteNode(Node& node) { Memory parser(&node); return Info::Write(parser); }

    BOOL Read(Parser& parser) override { ++reads; return allow && Info::Read(parser); }
    BOOL Write(Parser& parser) override { ++writes; return allow && Info::Write(parser); }
    using Info::Read;
    using Info::Write;
    int reads = 0, writes = 0;
    bool allow = true;
};

void TestImages() {
    // An image is written if it has an ID and pictures.
    Info::XElementButtonApplication application;
    application.m_Image.m_ID.m_Value = 5;
    CHECK(Written(application) == Named(L"Button_Main", button));
    SetImage(application.m_Image, 5);
    application.m_Image.m_ID_HDPI.m_Name = L"BIG";
    CHECK(Written(application) == Named(L"Button_Main", button +
        L"<IMAGE><ID><VALUE>5</VALUE></ID><ID_HDPI><NAME>BIG</NAME><VALUE>0</VALUE></ID_HDPI></IMAGE>"));
    application.m_Image.m_ID.m_Value = 0;
    CHECK(Written(application) == Named(L"Button_Main", button));

    Tested info;
    CArray<Info::XImage*, Info::XImage*> images;
    images.Add(nullptr);
    info.GetArrayImages(images);
    CHECK(images.GetSize() == 1 && images[0] == &info.GetRibbonBar().m_Images);
    CHECK(CSize(images[0]->m_Image.GetImageSize()) == CSize(16, 16));

    auto& bar = info.GetRibbonBar();
    CHECK(ReadFrom(bar, Document()));
    info.GetArrayImages(images);
    // The bar, its button and both images of the main category, the gallery and the group
    // between the tabs, and for each of three categories two images and those in two panels.
    CHECK(images.GetSize() == 4 + 2 + 3 * (2 + 2 * 2));
    CHECK(images[1] == &bar.m_btnMain->m_Image && images[3] == &bar.m_MainCategory->m_LargeImages);
    CHECK(images[6] == &bar.m_arCategories[0]->m_SmallImages && images[18] == &bar.m_arContexts[0]->m_arCategories[0]->m_SmallImages);

    // Only some of the buttons are searched.
    for (int i = 0; i <= Info::e_TypeComboBox_Font; ++i) {
        const auto type = static_cast<Info::XElementType>(i);
        std::unique_ptr<Info::XElement> element(Info::XElement::CreateFromType(type));
        static_cast<Info::XElementButton&>(*element).m_arSubItems.Add(new Info::XElementButtonGallery);
        images.RemoveAll();
        info.AddElementImages(*element, images);
        CHECK(images.GetSize() == (type == Info::e_TypeButton_Gallery ? 2 : type == Info::e_TypeButton || type == Info::e_TypeButton_Color ? 1 : 0));
    }
}

void TestInfo() {
    Tested info;
    CHECK(info.GetVersion() == 1 && info.GetError().GetError() == Info::XInfoError::e_ErrorNone);
    const auto fails = [&](const Text& xml, Info::XInfoError::XError error) {
        auto node = Tree(xml);
        return !info.ReadNode(*node) && info.GetError().GetError() == error && info.GetError().GetLine() == -1 &&
               info.GetError().GetDescription().IsEmpty();
    };
    const auto noHeader = Info::XInfoError::e_ErrorInvalidHeader, noRibbon = Info::XInfoError::e_ErrorInvalidRibbon;
    CHECK(fails(L"", noHeader) && fails(L"<HEADER></HEADER><RIBBON_BAR></RIBBON_BAR>", noHeader));
    CHECK(fails(L"<HEADER><VERSION></VERSION></HEADER><RIBBON_BAR></RIBBON_BAR>", noHeader));
    CHECK(info.GetVersion() == 1 && fails(L"<HEADER><VERSION>7</VERSION></HEADER>", noRibbon) && info.GetVersion() == 7);

    const Text group = Item(L"Group");
    const Text category = Tag(L"CATEGORY", Named(L"Category", Tag(L"PANELS", Tag(L"PANEL", Named(L"Panel", Tag(L"ELEMENTS", group))))));
    auto node = Tree(L"<HEADER><SIZES><IMAGE_LARGE>40, 41</IMAGE_LARGE><IMAGE_SMALL>20, 21</IMAGE_SMALL></SIZES><VERSION>2</VERSION></HEADER>" +
        Tag(L"RIBBON_BAR", L"<BUTTON_MAIN></BUTTON_MAIN><CATEGORY_MAIN></CATEGORY_MAIN>" + Tag(L"TAB_ELEMENTS", Tag(L"ELEMENTS", group)) +
            Tag(L"CATEGORIES", category) + Tag(L"CONTEXTS", Tag(L"CONTEXT", Named(L"Context", Tag(L"CATEGORIES", category))))));
    CHECK(info.ReadNode(*node) && info.GetError().GetError() == Info::XInfoError::e_ErrorNone && info.GetVersion() == 2);
    const CSize smallSize(20, 21), largeSize(40, 41);
    CHECK(info.GetImageSize(Info::e_ImagesSmall) == smallSize && info.GetImageSize(Info::e_ImagesLarge) == largeSize);
    auto& bar = info.GetRibbonBar();
    const auto size = [](Info::XImage& image) { return CSize(image.m_Image.GetImageSize()); };
    CHECK(size(bar.m_Images) == smallSize && size(bar.m_MainCategory->m_SmallImages) == smallSize && size(bar.m_MainCategory->m_LargeImages) == largeSize);
    for (auto* item : {bar.m_arCategories[0], bar.m_arContexts[0]->m_arCategories[0]}) {
        CHECK(size(item->m_SmallImages) == smallSize && size(item->m_LargeImages) == largeSize);
        CHECK(size(static_cast<Info::XElementGroup*>(item->m_arPanels[0]->m_arElements[0])->m_Images) == smallSize);
    }
    const CSize untouched = Info::XImage().m_Image.GetImageSize();
    CHECK(size(bar.m_btnMain->m_Image) == untouched && size(static_cast<Info::XElementGroup*>(bar.m_TabElements.m_arButtons[0])->m_Images) == untouched);

    Tested written;
    Node plain{L"r"}, sized{L"r"};
    CHECK(written.WriteNode(plain) && plain.children[0]->Xml() == L"<HEADER><VERSION>1</VERSION></HEADER>");
    written.GetImageSize(Info::e_ImagesSmall) = CSize(9, 8);
    CHECK(written.WriteNode(sized) && sized.children[0]->Xml() ==
        L"<HEADER><VERSION>1</VERSION><SIZES><IMAGE_SMALL>9, 8</IMAGE_SMALL><IMAGE_LARGE>32, 32</IMAGE_LARGE></SIZES></HEADER>");

    Info::XInfoError error;
    error.SetError(Info::XInfoError::e_ErrorFile, L"text", 3, 4);
    CHECK(error.GetDescription() == L"text" && error.GetLine() == 3 && error.GetLinePos() == 4);
    error.Empty();
    CHECK(error.GetError() == Info::XInfoError::e_ErrorNone && error.GetDescription().IsEmpty() && error.GetLine() == -1 && error.GetLinePos() == -1);
}

// Real XML files.
std::string Save(Tested& info) {
    LPBYTE data = nullptr;
    UINT size = 0;
    CHECK(info.Write(&data, size) && data && size);
    std::string result(reinterpret_cast<char*>(data), size);
    delete[] data;
    return result;
}

BOOL Load(Tested& info, const std::string& xml) {
    return info.Read(reinterpret_cast<LPBYTE>(const_cast<char*>(xml.data())), static_cast<UINT>(xml.size()));
}

BOOL WriteBuffer(Tested& info, LPBYTE& d, UINT& n) { return info.Write(&d, n); }
BOOL TryWrite(Tested& info, LPBYTE& d, UINT& n, bool& crashed) { __try { return WriteBuffer(info, d, n); } __except (1) { crashed = true; return -1; } }
void TestFiles() {
    Tested info;
    const Text document = Document();
    CHECK(ReadFrom(info.GetRibbonBar(), document));
    auto& main = *info.GetRibbonBar().m_btnMain;
    main.m_strText = L" a & <b> \"'\t]]>\x20ac\n";
    for (int size : {0, 1, 2, 3}) {
        Tested sized;
        if (size) { CHECK(ReadFrom(sized.GetRibbonBar(), document)); sized.GetRibbonBar().m_btnMain->m_strText = CString(L'x', size == 1 ? 10 : size == 2 ? 3000 : 400000); }
        IStream* s = nullptr; ::CreateStreamOnHGlobal(nullptr, TRUE, &s); const BOOL ok = sized.Write(s); STATSTG st{}; s->Stat(&st, STATFLAG_NONAME); s->Release();
        std::printf("DIAG stream %d ok %d bytes %d\n", size, ok, (int)st.cbSize.QuadPart);
        LPBYTE d = nullptr; UINT n = 0; BOOL r = -1; bool crashed = false;
        r = TryWrite(sized, d, n, crashed);
        std::printf("DIAG buffer %d result %d crashed %d data %p bytes %u\n", size, r, crashed, d, n);
    }
    const std::string xml = Save(info);
    CHECK(info.writes == 1);
    const std::string start = "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>";
    CHECK(xml.compare(0, start.size(), start) == 0 && xml.find("<AFX_RIBBON><HEADER><VERSION>1</VERSION></HEADER><RIBBON_BAR>") != std::string::npos);

    Tested copy;
    CHECK(Load(copy, xml) && copy.reads == 1 && Written(copy.GetRibbonBar()) == Written(info.GetRibbonBar()));
    CHECK(copy.GetRibbonBar().m_btnMain->m_strText == main.m_strText && Save(copy) == xml);

    IStream* stream = nullptr;
    CHECK(SUCCEEDED(::CreateStreamOnHGlobal(nullptr, TRUE, &stream)));
    CHECK(info.Write(stream) && info.writes == 2);
    LARGE_INTEGER zero{};
    CHECK(SUCCEEDED(stream->Seek(zero, STREAM_SEEK_SET, nullptr)));
    Tested streamed;
    CHECK(streamed.Read(stream) && Written(streamed.GetRibbonBar()) == Written(info.GetRibbonBar()));
    CHECK(stream->Release() == 0);

    // Text keeps its blanks. Comments and other children do not matter.
    const auto text = [](const char* content) {
        Tested parsed;
        CHECK(Load(parsed, std::string("<AFX_RIBBON>\n<HEADER> <VERSION> 1 </VERSION> </HEADER>\n<RIBBON_BAR><BUTTON_MAIN>") + content +
            "</BUTTON_MAIN></RIBBON_BAR></AFX_RIBBON>"));
        return parsed.GetRibbonBar().m_btnMain->m_strText;
    };
    CHECK(text("<TEXT> a b </TEXT>") == L" a b " && text("<TEXT>   </TEXT>") == L"   " && text("<TEXT/>").IsEmpty());
    CHECK(text("<TEXT>a<!-- c -->b</TEXT>") == L"ab" && text("<TEXT><![CDATA[<q>]]></TEXT>") == L"<q>" && text("<x><TEXT>a</TEXT></x>").IsEmpty());
    CHECK(text("<text>a</text>").IsEmpty() && text("<TEXT a='1'>a</TEXT><TEXT>b</TEXT>") == L"a");

    Tested broken;
    CHECK(!Load(broken, "<AFX_RIBBON>") && broken.reads == 0 && broken.GetError().GetError() == Info::XInfoError::e_ErrorFile);
    CHECK(!broken.GetError().GetDescription().IsEmpty());
    LPBYTE data = nullptr;
    UINT size = 7;
    CHECK(!broken.Read(data, 5) && broken.GetError().GetError() == Info::XInfoError::e_ErrorNone);
    CHECK(!broken.Read(static_cast<IStream*>(nullptr)) && !broken.Write(static_cast<IStream*>(nullptr)));
    CHECK(!broken.Write(static_cast<LPBYTE*>(nullptr), size) && size == 7 && broken.writes == 0);
    // The name of the root is not checked.
    CHECK(!Load(broken, "<OTHER/>") && broken.reads == 1 && broken.GetError().GetError() == Info::XInfoError::e_ErrorInvalidHeader);
    broken.allow = false;
    data = reinterpret_cast<LPBYTE>(5);
    CHECK(!Load(broken, xml) && broken.reads == 2 && broken.GetError().GetError() == Info::XInfoError::e_ErrorNone);
    CHECK(!broken.Write(&data, size) && !data && !size && broken.writes == 1);
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0));
    TestTypes();
    TestRoundTrip();
    TestValues();
    TestOddDocuments();
    TestFailures();
    TestVirtualCalls();
    TestImages();
    TestInfo();
    TestFiles();
    std::puts("Ribbon description tests passed.");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
