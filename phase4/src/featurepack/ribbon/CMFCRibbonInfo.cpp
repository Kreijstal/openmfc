// The description of a ribbon: a tree of records that is read from and written to
// the XML files of the ribbon designer.

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RibbonInfo.h"
#include "detail/RibbonSerialization.h"

#include <climits>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <memory>
#include <new>

#include <msxml6.h>

extern "C" int __cdecl _purecall(void);

// The members and virtual functions have the order of the public header. Functions
// which are pure there are defined here, because the exported constructors of the
// abstract classes create such objects.
class CMFCRibbonInfo {
public:
    enum XImages { e_ImagesSmall, e_ImagesLarge, e_ImagesCount };
    enum XElementType {
        e_TypeUnknown = -1,
        e_TypeButton, e_TypeButton_Check, e_TypeButton_Color, e_TypeButton_Undo, e_TypeButton_Gallery,
        e_TypeButton_LinkCtrl, e_TypeButton_Application, e_TypeButton_MainPanel, e_TypeButton_Launch,
        e_TypeLabel, e_TypeEdit, e_TypeComboBox, e_TypeComboBox_Font, e_TypeSlider, e_TypeProgress,
        e_TypeSeparator, e_TypeGroup,
        e_TypePanel, e_TypeCategory, e_TypeContext, e_TypeCategoryMain, e_TypeQAT, e_TypeRibbonBar,
        e_TypeCount
    };

    class XInfoError {
    public:
        enum XError { e_ErrorNone, e_ErrorFile, e_ErrorInvalidRoot, e_ErrorInvalidHeader, e_ErrorInvalidRibbon };

        void Empty() { SetError(e_ErrorNone); }
        void SetError(XError error, const CString& description = CString(), long line = -1, long linePos = -1) {
            m_Error = error;
            m_strDescription = description;
            m_nLine = line;
            m_nLinePos = linePos;
        }

        XError m_Error = e_ErrorNone;
        CString m_strDescription;
        long m_nLine = -1;
        long m_nLinePos = -1;
    };

    class XRibbonInfoParserCollection;

    class XRibbonInfoParser {
    public:
        XRibbonInfoParser() {}
        virtual ~XRibbonInfoParser() {}

        virtual BOOL Add(const CString&, XRibbonInfoParser**) { return _purecall(); }

        virtual BOOL Read(const CString&, XRibbonInfoParser**) { return _purecall(); }
        virtual BOOL ReadCollection(const CString&, XRibbonInfoParserCollection**) { return _purecall(); }

        virtual BOOL ReadString(const CString&, CString&) { return _purecall(); }
        virtual BOOL ReadColor(const CString& name, COLORREF& value);
        virtual BOOL ReadBool(const CString& name, BOOL& value);
        virtual BOOL ReadSize(const CString& name, CSize& value);
        virtual BOOL ReadInt(const CString& name, int& value);
        virtual BOOL ReadUInt(const CString& name, UINT& value);
        virtual BOOL ReadValue(CString&) { return _purecall(); }

        virtual BOOL WriteString(const CString&, const CString&, const CString& = CString()) { return _purecall(); }
        virtual BOOL WriteColor(const CString& name, COLORREF value, COLORREF defaultValue);
        virtual BOOL WriteBool(const CString& name, BOOL value, BOOL defaultValue);
        virtual BOOL WriteSize(const CString& name, const CSize& value, const CSize& defaultValue);
        virtual BOOL WriteInt(const CString& name, int value, int defaultValue);
        virtual BOOL WriteUInt(const CString& name, UINT value, UINT defaultValue);

    private:
        bool ReadText(const CString& name, CString& text);
    };

    class XRibbonInfoParserCollection {
    public:
        XRibbonInfoParserCollection() {}
        virtual ~XRibbonInfoParserCollection() {}
        virtual UINT GetCount() const { return _purecall(); }
        virtual XRibbonInfoParser* GetItem(UINT) { _purecall(); return nullptr; }
    };

    class XRibbonInfoParserRoot {
    public:
        XRibbonInfoParserRoot() {}
        virtual ~XRibbonInfoParserRoot() {}
        virtual BOOL GetRoot(const CString&, XRibbonInfoParser**) { return _purecall(); }
        virtual BOOL Load(LPBYTE, UINT) { return _purecall(); }
        virtual BOOL Save(LPBYTE*, UINT&) { return _purecall(); }
    };

    class XID {
    public:
        BOOL IsEmpty() const { return m_Name.IsEmpty() && m_Value == 0; }
        BOOL Read(XRibbonInfoParser& parser);
        BOOL Write(XRibbonInfoParser& parser);

        CString m_Name;
        UINT m_Value = 0;
    };

    class XImage {
    public:
        BOOL IsEmpty() const { return m_ID.IsEmpty() || !m_Image.IsValid(); }
        BOOL Read(XRibbonInfoParser& parser);
        BOOL Write(XRibbonInfoParser& parser);

        XID m_ID;
        XID m_ID_HDPI;
        CMFCToolBarImages m_Image;
    };
    typedef CArray<XImage*, XImage*> XArrayImages;

    class XBase {
    public:
        explicit XBase(XElementType type) : m_ElementType(type) {}
        virtual ~XBase() {}

        static XBase* CreateFromType(XElementType type);
        static XBase* CreateFromTag(XRibbonInfoParser& parser);

        virtual BOOL Read(XRibbonInfoParser&) { return _purecall(); }
        virtual BOOL Write(XRibbonInfoParser& parser);

        XElementType GetElementType() const { return m_ElementType; }

    private:
        XElementType m_ElementType;
    };

    class XElement : public XBase {
    public:
        explicit XElement(XElementType type) : XBase(type) {}
        static XElement* CreateFromType(XElementType type);
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;

        XID m_ID;
        CString m_strText;
        CString m_strToolTip;
        CString m_strDescription;
        CString m_strKeys;
        CString m_strMenuKeys;
        BOOL m_bIsOnPaletteTop = FALSE;
        BOOL m_bIsAlwaysLarge = FALSE;
    };

    // An array of records that belong to the owner of the array.
    template<class Record>
    class Records : public CArray<Record*, Record*> {
    public:
        ~Records() override { DeleteAll(); }
        void DeleteAll() {
            for (INT_PTR i = 0; i < this->GetSize(); ++i) delete this->GetAt(i);
            this->RemoveAll();
        }
    };
    typedef Records<XElement> XArrayElement;

    class XElementSeparator : public XElement {
    public:
        XElementSeparator() : XElement(e_TypeSeparator) {}
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;

        BOOL m_bIsHoriz = FALSE;
    };

    class XElementGroup : public XElement {
    public:
        XElementGroup() : XElement(e_TypeGroup) {}
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;

        XImage m_Images;
        XArrayElement m_arButtons;
    };

    class XElementButton : public XElement {
    public:
        explicit XElementButton(XElementType type = e_TypeButton) : XElement(type) {}
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;

        int m_nSmallImageIndex = -1;
        int m_nLargeImageIndex = -1;
        BOOL m_bIsDefaultCommand = TRUE;
        BOOL m_bIsAlwaysShowDescription = FALSE;
        XArrayElement m_arSubItems;
    };

    // Buttons without properties of their own.
    class XElementLabel : public XElementButton {
    public:
        XElementLabel() : XElementButton(e_TypeLabel) {}
    };
    class XElementButtonCheck : public XElementButton {
    public:
        XElementButtonCheck() : XElementButton(e_TypeButton_Check) {}
    };
    class XElementButtonLaunch : public XElementButton {
    public:
        XElementButtonLaunch() : XElementButton(e_TypeButton_Launch) {}
    };
    class XElementButtonMainPanel : public XElementButton {
    public:
        XElementButtonMainPanel() : XElementButton(e_TypeButton_MainPanel) {}
    };

    class XElementButtonLinkCtrl : public XElementButton {
    public:
        XElementButtonLinkCtrl() : XElementButton(e_TypeButton_LinkCtrl) {}
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;

        CString m_strLink;
    };

    class XElementEdit : public XElementButton {
    public:
        explicit XElementEdit(XElementType type = e_TypeEdit) : XElementButton(type) {}
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;

        int m_nWidth = 0;
        int m_nWidthFloaty = 0;
        BOOL m_bHasSpinButtons = FALSE;
        int m_nMin = INT_MAX;
        int m_nMax = INT_MAX;
        CString m_strValue;
    };

    class XElementComboBox : public XElementEdit {
    public:
        explicit XElementComboBox(XElementType type = e_TypeComboBox) : XElementEdit(type) { m_nWidth = 108; }
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;

        BOOL m_bHasEditBox = FALSE;
        BOOL m_bHasDropDownList = TRUE;
        BOOL m_bResizeDropDownList = TRUE;
        CStringArray m_arItems;
        CString m_strValue;  // in addition to the value of the edit box
    };

    class XElementFontComboBox : public XElementComboBox {
    public:
        XElementFontComboBox() : XElementComboBox(e_TypeComboBox_Font) { m_bHasEditBox = TRUE; }
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;

        static constexpr int kAllFonts = DEVICE_FONTTYPE | RASTER_FONTTYPE | TRUETYPE_FONTTYPE;
        int m_nFontType = kAllFonts;
        BYTE m_nCharSet = DEFAULT_CHARSET;
        BYTE m_nPitchAndFamily = 0;
    };

    class XElementButtonGallery : public XElementButton {
    public:
        class XGalleryGroup {
        public:
            BOOL Read(XRibbonInfoParser& parser);
            BOOL Write(XRibbonInfoParser& parser);

            CString m_strName;
            int m_nItems = 0;
        };

        explicit XElementButtonGallery(XElementType type = e_TypeButton_Gallery) : XElementButton(type) {}
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;

        BOOL m_bIsButtonMode = TRUE;
        BOOL m_bEnableMenuResize = FALSE;
        BOOL m_bMenuResizeVertical = FALSE;
        int m_nIconsInRow = -1;
        CSize m_sizeIcon{0, 0};
        XImage m_Images;
        Records<XGalleryGroup> m_arGroups;
    };

    class XElementButtonColor : public XElementButtonGallery {
    public:
        XElementButtonColor() : XElementButtonGallery(e_TypeButton_Color) {
            m_nIconsInRow = 5;
            m_sizeIcon = CSize(22, 22);
        }
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;

        COLORREF m_clrColor = 0;
        BOOL m_bSimpleButtonLook = FALSE;
        CString m_strAutomaticBtnLabel;
        CString m_strAutomaticBtnToolTip;
        COLORREF m_clrAutomaticBtnColor = 0;
        BOOL m_bAutomaticBtnOnTop = TRUE;
        BOOL m_bAutomaticBtnBorder = FALSE;
        CString m_strOtherBtnLabel;
        CString m_strOtherBtnToolTip;
    };

    class XElementButtonUndo : public XElementButtonGallery {
    public:
        XElementButtonUndo() : XElementButtonGallery(e_TypeButton_Undo) {}
    };

    class XElementButtonApplication : public XElementButton {
    public:
        XElementButtonApplication() : XElementButton(e_TypeButton_Application) {}
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;

        XImage m_Image;
    };

    class XElementSlider : public XElement {
    public:
        XElementSlider() : XElement(e_TypeSlider) {}
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;

        DWORD m_dwStyle = 0;
        int m_nWidth = 100;
        int m_nMin = 0;
        int m_nMax = 100;
        int m_nPos = 0;
        BOOL m_bZoomButtons = FALSE;
    };

    class XElementProgressBar : public XElement {
    public:
        XElementProgressBar() : XElement(e_TypeProgress) {}
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;

        int m_nWidth = 100;
        int m_nHeight = 22;
        int m_nMin = 0;
        int m_nMax = 100;
        int m_nPos = 0;
        BOOL m_bInfinite = FALSE;
    };

    class XPanel : public XBase {
    public:
        static constexpr XElementType kType = e_TypePanel;
        XPanel() : XBase(kType) {}
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;

        CString m_strName;
        CString m_strKeys;
        int m_nImageIndex = -1;
        BOOL m_bJustifyColumns = FALSE;
        BOOL m_bCenterColumnVert = FALSE;
        XElementButtonLaunch m_btnLaunch;
        XArrayElement m_arElements;
    };

    class XCategory : public XBase {
    public:
        static constexpr XElementType kType = e_TypeCategory;
        XCategory() : XBase(kType) {}
        ~XCategory() override { m_arPanels.DeleteAll(); }
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;

        CString m_strName;
        CString m_strKeys;
        XImage m_SmallImages;
        XImage m_LargeImages;
        Records<XPanel> m_arPanels;
        XArrayElement m_arElements;
    };

    class XContext : public XBase {
    public:
        static constexpr XElementType kType = e_TypeContext;
        XContext() : XBase(kType) {}
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;

        XID m_ID;
        CString m_strText;
        int m_Color = 0;  // AFX_RibbonCategoryColor
        Records<XCategory> m_arCategories;
    };

    class XCategoryMain : public XBase {
    public:
        static constexpr int kRecentListWidth = 300;
        XCategoryMain() : XBase(e_TypeCategoryMain) {}
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;

        CString m_strName;
        XImage m_SmallImages;
        XImage m_LargeImages;
        XArrayElement m_arElements;
        BOOL m_bRecentListEnable = FALSE;
        CString m_strRecentListLabel;
        int m_nRecentListWidth = kRecentListWidth;
    };

    class XQAT : public XBase {
    public:
        class XQATItem {
        public:
            BOOL Read(XRibbonInfoParser& parser);
            BOOL Write(XRibbonInfoParser& parser);

            XID m_ID;
            BOOL m_bVisible = TRUE;
        };

        XQAT() : XBase(e_TypeQAT) {}
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;
        INT_PTR AddItem(const XQATItem& item) { return m_arItems.Add(item); }

        CArray<XQATItem, XQATItem> m_arItems;
        BOOL m_bOnTop = TRUE;
    };

    class XRibbonBar : public XBase {
    public:
        XRibbonBar() : XBase(e_TypeRibbonBar) {}
        ~XRibbonBar() override {
            delete m_btnMain;
            delete m_MainCategory;
            m_arCategories.DeleteAll();
            m_arContexts.DeleteAll();
        }
        BOOL Read(XRibbonInfoParser& parser) override;
        BOOL Write(XRibbonInfoParser& parser) override;

        BOOL m_bToolTip = TRUE;
        BOOL m_bToolTipDescr = TRUE;
        BOOL m_bKeyTips = TRUE;
        BOOL m_bPrintPreview = TRUE;
        BOOL m_bDrawUsingFont = FALSE;
        XImage m_Images;
        XCategoryMain* m_MainCategory = nullptr;
        XQAT m_QAT;
        XElementGroup m_TabElements;
        Records<XCategory> m_arCategories;
        Records<XContext> m_arContexts;
        XElementButtonApplication* m_btnMain = nullptr;
    };

    CMFCRibbonInfo() { m_RibbonBar.m_Images.m_Image.SetImageSize(m_sizeImage[e_ImagesSmall]); }
    virtual ~CMFCRibbonInfo() {}

    static LPCWSTR ElementNameFromType(XElementType type);
    static XElementType ElementTypeFromName(const CString& name);

    virtual BOOL Read(IStream* stream);
    virtual BOOL Read(LPBYTE buffer, UINT size);
    virtual BOOL Write(IStream* stream);
    virtual BOOL Write(LPBYTE* buffer, UINT& size);

    void GetArrayImages(XArrayImages& images);

    virtual BOOL Read(XRibbonInfoParser& parser);
    virtual BOOL Write(XRibbonInfoParser& parser);
    void AddElementImages(XElement& element, XArrayImages& images);

private:
    CSize m_sizeImage[e_ImagesCount] = {CSize(16, 16), CSize(32, 32)};
    XRibbonBar m_RibbonBar;
    DWORD m_dwVersion = 1;
    XInfoError m_Error;
};

namespace {
using RI = CMFCRibbonInfo;
using Parser = RI::XRibbonInfoParser;
using Collection = RI::XRibbonInfoParserCollection;

// Other files use the plain structures.
namespace records = openmfc::ribbon_info;
static_assert(sizeof(RI) == sizeof(records::RI_CMFCRibbonInfo));
static_assert(sizeof(RI::XRibbonBar) == sizeof(records::RI_XRibbonBar));
static_assert(sizeof(RI::XQAT) == sizeof(records::RI_XQAT));
static_assert(sizeof(RI::XQAT::XQATItem) == sizeof(records::RI_XQATItem));
static_assert(sizeof(RI::XCategoryMain) == sizeof(records::RI_XCategoryMain));
static_assert(sizeof(RI::XContext) == sizeof(records::RI_XContext));
static_assert(sizeof(RI::XCategory) == sizeof(records::RI_XCategory));
static_assert(sizeof(RI::XPanel) == sizeof(records::RI_XPanel));
static_assert(sizeof(RI::XElementGroup) == sizeof(records::RI_XElementGroup));
static_assert(sizeof(RI::XElementSeparator) == sizeof(records::RI_XElementSeparator));
static_assert(sizeof(RI::XElementSlider) == sizeof(records::RI_XElementSlider));
static_assert(sizeof(RI::XElementProgressBar) == sizeof(records::RI_XElementProgressBar));
static_assert(sizeof(RI::XElementButton) == sizeof(records::RI_XElementButton));
static_assert(sizeof(RI::XElementButtonLinkCtrl) == sizeof(records::RI_XElementButtonLinkCtrl));
static_assert(sizeof(RI::XElementButtonApplication) == sizeof(records::RI_XElementButtonApplication));
static_assert(sizeof(RI::XElementButtonGallery) == sizeof(records::RI_XElementButtonGallery));
static_assert(sizeof(RI::XElementButtonGallery::XGalleryGroup) == sizeof(records::RI_XGalleryGroup));
static_assert(sizeof(RI::XElementButtonColor) == sizeof(records::RI_XElementButtonColor));
static_assert(sizeof(RI::XElementEdit) == sizeof(records::RI_XElementEdit));
static_assert(sizeof(RI::XElementComboBox) == sizeof(records::RI_XElementComboBox));
static_assert(sizeof(RI::XElementFontComboBox) == sizeof(records::RI_XElementFontComboBox));
static_assert(sizeof(RI::XInfoError) == sizeof(records::RI_XInfoError));

template<class Record>
RI::XBase* Create() { return new Record; }

struct Kind {
    LPCWSTR name;
    RI::XBase* (*create)();
};
const Kind kKinds[] = {
    {L"Button", Create<RI::XElementButton>},
    {L"Button_Check", Create<RI::XElementButtonCheck>},
    {L"Button_Color", Create<RI::XElementButtonColor>},
    {L"Button_Undo", Create<RI::XElementButtonUndo>},
    {L"Button_Gallery", Create<RI::XElementButtonGallery>},
    {L"Button_LinkCtrl", Create<RI::XElementButtonLinkCtrl>},
    {L"Button_Main", Create<RI::XElementButtonApplication>},
    {L"Button_Main_Panel", Create<RI::XElementButtonMainPanel>},
    {L"Button_Launch", Create<RI::XElementButtonLaunch>},
    {L"Label", Create<RI::XElementLabel>},
    {L"Edit", Create<RI::XElementEdit>},
    {L"ComboBox", Create<RI::XElementComboBox>},
    {L"ComboBox_Font", Create<RI::XElementFontComboBox>},
    {L"Slider", Create<RI::XElementSlider>},
    {L"Progress", Create<RI::XElementProgressBar>},
    {L"Separator", Create<RI::XElementSeparator>},
    {L"Group", Create<RI::XElementGroup>},
    {L"Panel", Create<RI::XPanel>},
    {L"Category", Create<RI::XCategory>},
    {L"Context", Create<RI::XContext>},
    {L"Category_Main", Create<RI::XCategoryMain>},
    {L"QAT", Create<RI::XQAT>},
    {L"RibbonBar", Create<RI::XRibbonBar>},
};
static_assert(_countof(kKinds) == RI::e_TypeCount);

const Kind* FindKind(RI::XElementType type) {
    return type >= 0 && type < RI::e_TypeCount ? &kKinds[type] : nullptr;
}

// A parser may report failure and still return a node. Only the node counts.
std::unique_ptr<Parser> OpenNode(Parser& parser, LPCWSTR name) {
    Parser* node = nullptr;
    parser.Read(name, &node);
    return std::unique_ptr<Parser>(node);
}

std::unique_ptr<Parser> AddNode(Parser& parser, LPCWSTR name) {
    Parser* node = nullptr;
    parser.Add(name, &node);
    return std::unique_ptr<Parser>(node);
}

template<class Part>
void ReadPart(Parser& parser, LPCWSTR name, Part& part) {
    if (auto node = OpenNode(parser, name)) part.Read(*node);
}

template<class Part>
BOOL WritePart(Parser& parser, LPCWSTR name, Part& part) {
    auto node = AddNode(parser, name);
    return node && part.Write(*node);
}

template<class Part>
void WriteUnlessEmpty(Parser& parser, LPCWSTR name, Part& part) {
    if (!part.IsEmpty()) WritePart(parser, name, part);
}

// Calls a function for each node <item> in the node <list>.
template<class Function>
void ForEachNode(Parser& parser, LPCWSTR list, LPCWSTR item, Function function) {
    auto node = OpenNode(parser, list);
    if (!node) return;
    Collection* found = nullptr;
    node->ReadCollection(item, &found);
    const std::unique_ptr<Collection> collection(found);
    if (!collection) return;
    for (UINT i = 0; i < collection->GetCount(); ++i)
        if (Parser* child = collection->GetItem(i)) function(*child);
}

template<class Record>
void ReadRecords(Parser& parser, LPCWSTR list, LPCWSTR item, RI::Records<Record>& records) {
    ForEachNode(parser, list, item, [&](Parser& node) {
        // The file decides about the type. It may be a wrong one.
        if (auto* record = RI::XBase::CreateFromTag(node)) records.Add(static_cast<Record*>(record));
    });
}

// Writes all records, even after a failure.
template<class Record>
BOOL WriteRecords(Parser& parser, LPCWSTR list, LPCWSTR item, RI::Records<Record>& records) {
    if (records.IsEmpty()) return TRUE;
    auto node = AddNode(parser, list);
    if (!node) return FALSE;
    BOOL written = TRUE;
    for (INT_PTR i = 0; i < records.GetSize(); ++i)
        if (records[i] && !WritePart(*node, item, *records[i])) written = FALSE;
    return written;
}

bool SameSize(const CSize& a, const CSize& b) { return a.cx == b.cx && a.cy == b.cy; }

// Splits a list at commas, without blank items, and returns their number.
template<int N>
int ParseNumbers(const CString& text, int (&numbers)[N]) {
    int count = 0;
    for (int start = 0; start < text.GetLength();) {
        int end = text.Find(L',', start);
        if (end < 0) end = text.GetLength();
        CString item = text.Mid(start, end - start);
        if (!item.Trim().IsEmpty()) {
            if (count < N) numbers[count] = _wtoi(item);
            ++count;
        }
        start = end + 1;
    }
    return count;
}

int Clamp(int value, int low, int high) { return std::min(high, std::max(low, value)); }
}

// Values

bool Parser::ReadText(const CString& name, CString& text) {
    if (!ReadString(name, text) || text.IsEmpty()) return false;
    text.TrimLeft();
    text.TrimRight();
    return true;
}

BOOL Parser::ReadBool(const CString& name, BOOL& value) {
    CString text;
    if (!ReadText(name, text)) return FALSE;
    value = text == L"TRUE";
    return TRUE;
}

BOOL Parser::ReadInt(const CString& name, int& value) {
    CString text;
    if (!ReadText(name, text)) return FALSE;
    value = _wtoi(text);
    return TRUE;
}

BOOL Parser::ReadUInt(const CString& name, UINT& value) {
    int number = 0;
    if (!ReadInt(name, number)) return FALSE;
    value = static_cast<UINT>(number);
    return TRUE;
}

BOOL Parser::ReadColor(const CString& name, COLORREF& value) {
    CString text;
    int parts[3] = {};
    if (!ReadText(name, text)) return FALSE;
    switch (ParseNumbers(text, parts)) {
    case 0:
    case 1:
        value = static_cast<COLORREF>(parts[0]);
        return TRUE;
    case 3:
        value = RGB(parts[0], parts[1], parts[2]);
        return TRUE;
    }
    return FALSE;
}

BOOL Parser::ReadSize(const CString& name, CSize& value) {
    CString text;
    int parts[2] = {};
    if (!ReadText(name, text) || ParseNumbers(text, parts) != 2) return FALSE;
    value = CSize(parts[0], parts[1]);
    return TRUE;
}

// Values are written even if they are the default.

BOOL Parser::WriteBool(const CString& name, BOOL value, BOOL) {
    return WriteString(name, value ? L"TRUE" : L"FALSE");
}

BOOL Parser::WriteInt(const CString& name, int value, int) {
    CString text;
    text.Format(L"%d", value);
    return WriteString(name, text);
}

BOOL Parser::WriteUInt(const CString& name, UINT value, UINT) {
    CString text;
    text.Format(L"%u", value);
    return WriteString(name, text);
}

BOOL Parser::WriteColor(const CString& name, COLORREF value, COLORREF) {
    CString text;
    text.Format(L"%d, %d, %d", GetRValue(value), GetGValue(value), GetBValue(value));
    return WriteString(name, text);
}

BOOL Parser::WriteSize(const CString& name, const CSize& value, const CSize&) {
    CString text;
    text.Format(L"%d, %d", static_cast<int>(value.cx), static_cast<int>(value.cy));
    return WriteString(name, text);
}

// Records

LPCWSTR RI::ElementNameFromType(XElementType type) {
    const auto* kind = FindKind(type);
    return kind ? kind->name : nullptr;
}

RI::XElementType RI::ElementTypeFromName(const CString& name) {
    for (int type = 0; type < e_TypeCount; ++type)
        if (name.CompareNoCase(kKinds[type].name) == 0) return static_cast<XElementType>(type);
    return e_TypeUnknown;
}

RI::XBase* RI::XBase::CreateFromType(XElementType type) {
    const auto* kind = FindKind(type);
    return kind ? kind->create() : nullptr;
}

RI::XElement* RI::XElement::CreateFromType(XElementType type) {
    return type <= e_TypeGroup ? static_cast<XElement*>(XBase::CreateFromType(type)) : nullptr;
}

RI::XBase* RI::XBase::CreateFromTag(XRibbonInfoParser& parser) {
    CString name;
    parser.ReadString(L"ELEMENT_NAME", name);
    auto* record = CreateFromType(ElementTypeFromName(name));
    if (record) record->Read(parser);
    return record;
}

BOOL RI::XBase::Write(XRibbonInfoParser& parser) {
    const auto name = ElementNameFromType(m_ElementType);
    return !name || parser.WriteString(L"ELEMENT_NAME", name);
}

BOOL RI::XID::Read(XRibbonInfoParser& parser) {
    parser.ReadString(L"NAME", m_Name);
    parser.ReadUInt(L"VALUE", m_Value);
    return TRUE;
}

BOOL RI::XID::Write(XRibbonInfoParser& parser) {
    parser.WriteString(L"NAME", m_Name);
    parser.WriteUInt(L"VALUE", m_Value, 0);
    return TRUE;
}

BOOL RI::XImage::Read(XRibbonInfoParser& parser) {
    ReadPart(parser, L"ID", m_ID);
    ReadPart(parser, L"ID_HDPI", m_ID_HDPI);
    return TRUE;
}

BOOL RI::XImage::Write(XRibbonInfoParser& parser) {
    WriteUnlessEmpty(parser, L"ID", m_ID);
    WriteUnlessEmpty(parser, L"ID_HDPI", m_ID_HDPI);
    return TRUE;
}

BOOL RI::XElement::Read(XRibbonInfoParser& parser) {
    ReadPart(parser, L"ID", m_ID);
    parser.ReadString(L"TEXT", m_strText);
    parser.ReadString(L"TOOLTIP", m_strToolTip);
    parser.ReadString(L"DESCRIPTION", m_strDescription);
    parser.ReadString(L"KEYS", m_strKeys);
    parser.ReadString(L"KEYS_MENU", m_strMenuKeys);
    parser.ReadBool(L"PALETTE_TOP", m_bIsOnPaletteTop);
    parser.ReadBool(L"ALWAYS_LARGE", m_bIsAlwaysLarge);
    return TRUE;
}

BOOL RI::XElement::Write(XRibbonInfoParser& parser) {
    if (!XBase::Write(parser)) return FALSE;
    WriteUnlessEmpty(parser, L"ID", m_ID);
    parser.WriteString(L"TEXT", m_strText);
    parser.WriteString(L"TOOLTIP", m_strToolTip);
    parser.WriteString(L"DESCRIPTION", m_strDescription);
    parser.WriteString(L"KEYS", m_strKeys);
    parser.WriteString(L"KEYS_MENU", m_strMenuKeys);
    parser.WriteBool(L"PALETTE_TOP", m_bIsOnPaletteTop, FALSE);
    parser.WriteBool(L"ALWAYS_LARGE", m_bIsAlwaysLarge, FALSE);
    return TRUE;
}

BOOL RI::XElementSeparator::Read(XRibbonInfoParser& parser) {
    parser.ReadBool(L"HORIZ", m_bIsHoriz);
    return TRUE;
}

BOOL RI::XElementSeparator::Write(XRibbonInfoParser& parser) {
    if (!XBase::Write(parser)) return FALSE;
    parser.WriteBool(L"HORIZ", m_bIsHoriz, FALSE);
    return TRUE;
}

BOOL RI::XElementGroup::Read(XRibbonInfoParser& parser) {
    ReadRecords(parser, L"ELEMENTS", L"ELEMENT", m_arButtons);
    ReadPart(parser, L"IMAGE", m_Images);
    return !m_arButtons.IsEmpty();
}

BOOL RI::XElementGroup::Write(XRibbonInfoParser& parser) {
    if (m_arButtons.IsEmpty()) return TRUE;
    if (!XBase::Write(parser)) return FALSE;
    WriteUnlessEmpty(parser, L"IMAGE", m_Images);
    return WriteRecords(parser, L"ELEMENTS", L"ELEMENT", m_arButtons);
}

BOOL RI::XElementButton::Read(XRibbonInfoParser& parser) {
    ReadRecords(parser, L"ELEMENTS", L"ELEMENT", m_arSubItems);
    parser.ReadInt(L"INDEX_SMALL", m_nSmallImageIndex);
    parser.ReadInt(L"INDEX_LARGE", m_nLargeImageIndex);
    parser.ReadBool(L"DEFAULT_COMMAND", m_bIsDefaultCommand);
    parser.ReadBool(L"ALWAYS_DESCRIPTION", m_bIsAlwaysShowDescription);
    return XElement::Read(parser);
}

BOOL RI::XElementButton::Write(XRibbonInfoParser& parser) {
    if (!XElement::Write(parser)) return FALSE;
    parser.WriteInt(L"INDEX_SMALL", m_nSmallImageIndex, -1);
    parser.WriteInt(L"INDEX_LARGE", m_nLargeImageIndex, -1);
    parser.WriteBool(L"DEFAULT_COMMAND", m_bIsDefaultCommand, TRUE);
    if (GetElementType() == e_TypeButton)
        parser.WriteBool(L"ALWAYS_DESCRIPTION", m_bIsAlwaysShowDescription, FALSE);
    return WriteRecords(parser, L"ELEMENTS", L"ELEMENT", m_arSubItems);
}

BOOL RI::XElementButtonLinkCtrl::Read(XRibbonInfoParser& parser) {
    parser.ReadString(L"LINK", m_strLink);
    return XElementButton::Read(parser);
}

BOOL RI::XElementButtonLinkCtrl::Write(XRibbonInfoParser& parser) {
    if (!XElementButton::Write(parser)) return FALSE;
    parser.WriteString(L"LINK", m_strLink);
    return TRUE;
}

BOOL RI::XElementButtonApplication::Read(XRibbonInfoParser& parser) {
    ReadPart(parser, L"IMAGE", m_Image);
    return XElementButton::Read(parser);
}

BOOL RI::XElementButtonApplication::Write(XRibbonInfoParser& parser) {
    if (!XElementButton::Write(parser)) return FALSE;
    WriteUnlessEmpty(parser, L"IMAGE", m_Image);
    return TRUE;
}

BOOL RI::XElementEdit::Read(XRibbonInfoParser& parser) {
    parser.ReadInt(L"WIDTH", m_nWidth);
    parser.ReadInt(L"WIDTH_FLOATY", m_nWidthFloaty);
    parser.ReadBool(L"SPIN_BUTTONS", m_bHasSpinButtons);
    if (m_bHasSpinButtons) {
        parser.ReadInt(L"MIN", m_nMin);
        parser.ReadInt(L"MAX", m_nMax);
    }
    parser.ReadString(L"VALUE", m_strValue);
    return XElementButton::Read(parser);
}

BOOL RI::XElementEdit::Write(XRibbonInfoParser& parser) {
    if (!XElementButton::Write(parser)) return FALSE;
    parser.WriteInt(L"WIDTH", m_nWidth, 0);
    parser.WriteInt(L"WIDTH_FLOATY", m_nWidthFloaty, 0);
    parser.WriteBool(L"SPIN_BUTTONS", m_bHasSpinButtons, FALSE);
    if (m_bHasSpinButtons) {
        parser.WriteInt(L"MIN", m_nMin, INT_MAX);
        parser.WriteInt(L"MAX", m_nMax, INT_MAX);
    }
    parser.WriteString(L"VALUE", m_strValue);
    return TRUE;
}

BOOL RI::XElementComboBox::Read(XRibbonInfoParser& parser) {
    ForEachNode(parser, L"ITEMS", L"ITEM", [&](XRibbonInfoParser& node) {
        CString item;
        if (node.ReadValue(item)) m_arItems.Add(item);
    });
    parser.ReadBool(L"EDIT_BOX", m_bHasEditBox);
    parser.ReadBool(L"DROPDOWN_LIST", m_bHasDropDownList);
    parser.ReadBool(L"DROPDOWN_LIST_RESIZE", m_bResizeDropDownList);
    parser.ReadString(L"VALUE", m_strValue);
    return XElementEdit::Read(parser);
}

BOOL RI::XElementComboBox::Write(XRibbonInfoParser& parser) {
    if (!XElementEdit::Write(parser)) return FALSE;
    parser.WriteBool(L"EDIT_BOX", m_bHasEditBox, FALSE);
    parser.WriteBool(L"DROPDOWN_LIST", m_bHasDropDownList, TRUE);
    parser.WriteBool(L"DROPDOWN_LIST_RESIZE", m_bResizeDropDownList, TRUE);
    parser.WriteString(L"VALUE", m_strValue);
    if (m_arItems.IsEmpty()) return TRUE;
    auto items = AddNode(parser, L"ITEMS");
    if (!items) return FALSE;
    for (INT_PTR i = 0; i < m_arItems.GetSize(); ++i) {
        // The default differs from the item, so that empty items are written too.
        const CString& item = m_arItems[i];
        items->WriteString(L"ITEM", item, item + L"_");
    }
    return TRUE;
}

BOOL RI::XElementFontComboBox::Read(XRibbonInfoParser& parser) {
    int charSet = m_nCharSet;
    int pitchAndFamily = m_nPitchAndFamily;
    parser.ReadInt(L"FONT_TYPE", m_nFontType);
    parser.ReadInt(L"CHAR_SET", charSet);
    parser.ReadInt(L"PITCH_AND_FAMILY", pitchAndFamily);
    m_nCharSet = static_cast<BYTE>(charSet);
    m_nPitchAndFamily = static_cast<BYTE>(pitchAndFamily);
    return XElementComboBox::Read(parser);
}

BOOL RI::XElementFontComboBox::Write(XRibbonInfoParser& parser) {
    if (!XElementComboBox::Write(parser)) return FALSE;
    parser.WriteInt(L"FONT_TYPE", m_nFontType, kAllFonts);
    parser.WriteInt(L"CHAR_SET", m_nCharSet, DEFAULT_CHARSET);
    parser.WriteInt(L"PITCH_AND_FAMILY", m_nPitchAndFamily, 0);
    return TRUE;
}

BOOL RI::XElementButtonGallery::XGalleryGroup::Read(XRibbonInfoParser& parser) {
    parser.ReadString(L"NAME", m_strName);
    parser.ReadInt(L"ITEMS", m_nItems);
    return TRUE;
}

BOOL RI::XElementButtonGallery::XGalleryGroup::Write(XRibbonInfoParser& parser) {
    parser.WriteString(L"NAME", m_strName);
    parser.WriteInt(L"ITEMS", m_nItems, 0);
    return TRUE;
}

BOOL RI::XElementButtonGallery::Read(XRibbonInfoParser& parser) {
    parser.ReadBool(L"BUTTON_MODE", m_bIsButtonMode);
    parser.ReadBool(L"MENU_RESIZE", m_bEnableMenuResize);
    parser.ReadBool(L"MENU_RESIZE_VERTICAL", m_bMenuResizeVertical);
    parser.ReadInt(L"ICONS_IN_ROW", m_nIconsInRow);
    parser.ReadSize(L"SIZE_ICON", m_sizeIcon);
    m_Images.m_Image.SetImageSize(m_sizeIcon);
    ReadPart(parser, L"IMAGE", m_Images);
    ForEachNode(parser, L"GROUPS", L"GROUP", [&](XRibbonInfoParser& node) {
        auto* group = new XGalleryGroup;
        group->Read(node);
        m_arGroups.Add(group);
    });
    return XElementButton::Read(parser);
}

BOOL RI::XElementButtonGallery::Write(XRibbonInfoParser& parser) {
    if (!XElementButton::Write(parser)) return FALSE;
    parser.WriteBool(L"BUTTON_MODE", m_bIsButtonMode, TRUE);
    parser.WriteBool(L"MENU_RESIZE", m_bEnableMenuResize, FALSE);
    parser.WriteBool(L"MENU_RESIZE_VERTICAL", m_bMenuResizeVertical, FALSE);
    parser.WriteInt(L"ICONS_IN_ROW", m_nIconsInRow, -1);
    parser.WriteSize(L"SIZE_ICON", m_sizeIcon, CSize(0, 0));
    WriteUnlessEmpty(parser, L"IMAGE", m_Images);
    WriteRecords(parser, L"GROUPS", L"GROUP", m_arGroups);
    return TRUE;
}

BOOL RI::XElementButtonColor::Read(XRibbonInfoParser& parser) {
    parser.ReadColor(L"COLOR", m_clrColor);
    parser.ReadBool(L"SIMPLE_LOOK", m_bSimpleButtonLook);
    if (auto automatic = OpenNode(parser, L"AUTOMATIC_BTN")) {
        automatic->ReadString(L"LABEL", m_strAutomaticBtnLabel);
        automatic->ReadString(L"TOOLTIP", m_strAutomaticBtnToolTip);
        automatic->ReadColor(L"COLOR", m_clrAutomaticBtnColor);
        automatic->ReadBool(L"PALETTE_TOP", m_bAutomaticBtnOnTop);
        automatic->ReadBool(L"BORDER", m_bAutomaticBtnBorder);
    }
    if (auto other = OpenNode(parser, L"OTHER_BTN")) {
        other->ReadString(L"LABEL", m_strOtherBtnLabel);
        other->ReadString(L"TOOLTIP", m_strOtherBtnToolTip);
    }
    return XElementButtonGallery::Read(parser);
}

BOOL RI::XElementButtonColor::Write(XRibbonInfoParser& parser) {
    if (!XElementButtonGallery::Write(parser)) return FALSE;
    parser.WriteColor(L"COLOR", m_clrColor, 0);
    parser.WriteBool(L"SIMPLE_LOOK", m_bSimpleButtonLook, FALSE);
    if (auto automatic = AddNode(parser, L"AUTOMATIC_BTN")) {
        automatic->WriteString(L"LABEL", m_strAutomaticBtnLabel);
        automatic->WriteString(L"TOOLTIP", m_strAutomaticBtnToolTip);
        automatic->WriteColor(L"COLOR", m_clrAutomaticBtnColor, 0);
        automatic->WriteBool(L"PALETTE_TOP", m_bAutomaticBtnOnTop, TRUE);
        automatic->WriteBool(L"BORDER", m_bAutomaticBtnBorder, FALSE);
    }
    if (auto other = AddNode(parser, L"OTHER_BTN")) {
        other->WriteString(L"LABEL", m_strOtherBtnLabel);
        other->WriteString(L"TOOLTIP", m_strOtherBtnToolTip);
    }
    return TRUE;
}

BOOL RI::XElementSlider::Read(XRibbonInfoParser& parser) {
    int style = static_cast<int>(m_dwStyle);
    parser.ReadInt(L"STYLE", style);
    m_dwStyle = static_cast<DWORD>(style);
    parser.ReadInt(L"WIDTH", m_nWidth);
    parser.ReadInt(L"MIN", m_nMin);
    parser.ReadInt(L"MAX", m_nMax);
    parser.ReadInt(L"POS", m_nPos);
    m_nPos = Clamp(m_nPos, m_nMin, m_nMax);
    parser.ReadBool(L"ZOOM_BUTTONS", m_bZoomButtons);
    return XElement::Read(parser);
}

BOOL RI::XElementSlider::Write(XRibbonInfoParser& parser) {
    if (!XElement::Write(parser)) return FALSE;
    parser.WriteUInt(L"STYLE", m_dwStyle, 0);
    parser.WriteInt(L"WIDTH", m_nWidth, 100);
    parser.WriteInt(L"MIN", m_nMin, 0);
    parser.WriteInt(L"MAX", m_nMax, 100);
    parser.WriteInt(L"POS", m_nPos, m_nMin);
    parser.WriteBool(L"ZOOM_BUTTONS", m_bZoomButtons, FALSE);
    return TRUE;
}

BOOL RI::XElementProgressBar::Read(XRibbonInfoParser& parser) {
    parser.ReadInt(L"WIDTH", m_nWidth);
    parser.ReadInt(L"HEIGHT", m_nHeight);
    parser.ReadInt(L"MIN", m_nMin);
    parser.ReadInt(L"MAX", m_nMax);
    parser.ReadInt(L"POS", m_nPos);
    m_nPos = Clamp(m_nPos, m_nMin, m_nMax);
    parser.ReadBool(L"INFINITE", m_bInfinite);
    return XElement::Read(parser);
}

BOOL RI::XElementProgressBar::Write(XRibbonInfoParser& parser) {
    if (!XElement::Write(parser)) return FALSE;
    parser.WriteInt(L"WIDTH", m_nWidth, 100);
    parser.WriteInt(L"HEIGHT", m_nHeight, 22);
    parser.WriteInt(L"MIN", m_nMin, 0);
    parser.WriteInt(L"MAX", m_nMax, 100);
    parser.WriteInt(L"POS", m_nPos, m_nMin);
    parser.WriteBool(L"INFINITE", m_bInfinite, FALSE);
    return TRUE;
}

BOOL RI::XPanel::Read(XRibbonInfoParser& parser) {
    ReadRecords(parser, L"ELEMENTS", L"ELEMENT", m_arElements);
    ReadPart(parser, L"BUTTON_LAUNCH", m_btnLaunch);
    parser.ReadBool(L"JUSTIFY_COLUMNS", m_bJustifyColumns);
    parser.ReadBool(L"CENTER_COLUMN_VERT", m_bCenterColumnVert);
    parser.ReadInt(L"INDEX", m_nImageIndex);
    parser.ReadString(L"NAME", m_strName);
    parser.ReadString(L"KEYS", m_strKeys);
    return TRUE;
}

BOOL RI::XPanel::Write(XRibbonInfoParser& parser) {
    if (!XBase::Write(parser)) return FALSE;
    parser.WriteString(L"NAME", m_strName);
    parser.WriteString(L"KEYS", m_strKeys);
    parser.WriteInt(L"INDEX", m_nImageIndex, -1);
    parser.WriteBool(L"JUSTIFY_COLUMNS", m_bJustifyColumns, FALSE);
    parser.WriteBool(L"CENTER_COLUMN_VERT", m_bCenterColumnVert, FALSE);
    // A name without a value is not enough here.
    if (m_btnLaunch.m_ID.m_Value) WritePart(parser, L"BUTTON_LAUNCH", m_btnLaunch);
    return WriteRecords(parser, L"ELEMENTS", L"ELEMENT", m_arElements);
}

BOOL RI::XCategory::Read(XRibbonInfoParser& parser) {
    ReadRecords(parser, L"PANELS", L"PANEL", m_arPanels);
    ReadRecords(parser, L"ELEMENTS", L"ELEMENT", m_arElements);
    parser.ReadString(L"NAME", m_strName);
    parser.ReadString(L"KEYS", m_strKeys);
    ReadPart(parser, L"IMAGE_SMALL", m_SmallImages);
    ReadPart(parser, L"IMAGE_LARGE", m_LargeImages);
    return TRUE;
}

BOOL RI::XCategory::Write(XRibbonInfoParser& parser) {
    if (!XBase::Write(parser)) return FALSE;
    parser.WriteString(L"NAME", m_strName);
    parser.WriteString(L"KEYS", m_strKeys);
    WriteUnlessEmpty(parser, L"IMAGE_SMALL", m_SmallImages);
    WriteUnlessEmpty(parser, L"IMAGE_LARGE", m_LargeImages);
    return WriteRecords(parser, L"PANELS", L"PANEL", m_arPanels) &&
           WriteRecords(parser, L"ELEMENTS", L"ELEMENT", m_arElements);
}

BOOL RI::XContext::Read(XRibbonInfoParser& parser) {
    ReadRecords(parser, L"CATEGORIES", L"CATEGORY", m_arCategories);
    ReadPart(parser, L"ID", m_ID);
    parser.ReadString(L"TEXT", m_strText);
    parser.ReadInt(L"COLOR", m_Color);
    return TRUE;
}

BOOL RI::XContext::Write(XRibbonInfoParser& parser) {
    if (!XBase::Write(parser)) return FALSE;
    WriteUnlessEmpty(parser, L"ID", m_ID);
    parser.WriteString(L"TEXT", m_strText);
    parser.WriteInt(L"COLOR", m_Color, 0);
    return WriteRecords(parser, L"CATEGORIES", L"CATEGORY", m_arCategories);
}

BOOL RI::XCategoryMain::Read(XRibbonInfoParser& parser) {
    ReadRecords(parser, L"ELEMENTS", L"ELEMENT", m_arElements);
    if (auto recent = OpenNode(parser, L"RECENT_FILE_LIST")) {
        recent->ReadBool(L"ENABLE", m_bRecentListEnable);
        recent->ReadString(L"LABEL", m_strRecentListLabel);
        recent->ReadInt(L"WIDTH", m_nRecentListWidth);
    }
    parser.ReadString(L"NAME", m_strName);
    ReadPart(parser, L"IMAGE_SMALL", m_SmallImages);
    ReadPart(parser, L"IMAGE_LARGE", m_LargeImages);
    return TRUE;
}

BOOL RI::XCategoryMain::Write(XRibbonInfoParser& parser) {
    if (m_arElements.IsEmpty() && !m_bRecentListEnable) return TRUE;
    if (!XBase::Write(parser)) return FALSE;
    parser.WriteString(L"NAME", m_strName);
    WriteUnlessEmpty(parser, L"IMAGE_SMALL", m_SmallImages);
    WriteUnlessEmpty(parser, L"IMAGE_LARGE", m_LargeImages);
    if (!WriteRecords(parser, L"ELEMENTS", L"ELEMENT", m_arElements)) return FALSE;
    if (auto recent = AddNode(parser, L"RECENT_FILE_LIST")) {
        recent->WriteBool(L"ENABLE", m_bRecentListEnable, FALSE);
        recent->WriteString(L"LABEL", m_strRecentListLabel);
        recent->WriteInt(L"WIDTH", m_nRecentListWidth, kRecentListWidth);
    }
    return TRUE;
}

BOOL RI::XQAT::XQATItem::Read(XRibbonInfoParser& parser) {
    ReadPart(parser, L"ID", m_ID);
    parser.ReadBool(L"VISIBLE", m_bVisible);
    return TRUE;
}

BOOL RI::XQAT::XQATItem::Write(XRibbonInfoParser& parser) {
    WriteUnlessEmpty(parser, L"ID", m_ID);
    parser.WriteBool(L"VISIBLE", m_bVisible, TRUE);
    return TRUE;
}

BOOL RI::XQAT::Read(XRibbonInfoParser& parser) {
    ForEachNode(parser, L"ITEMS", L"ITEM", [&](XRibbonInfoParser& node) {
        XQATItem item;
        item.Read(node);
        AddItem(item);
    });
    parser.ReadBool(L"QAT_TOP", m_bOnTop);
    return TRUE;
}

BOOL RI::XQAT::Write(XRibbonInfoParser& parser) {
    if (!XBase::Write(parser)) return FALSE;
    parser.WriteBool(L"QAT_TOP", m_bOnTop, TRUE);
    if (m_arItems.IsEmpty()) return TRUE;
    if (auto items = AddNode(parser, L"ITEMS"))
        for (INT_PTR i = 0; i < m_arItems.GetSize(); ++i) WritePart(*items, L"ITEM", m_arItems[i]);
    return TRUE;
}

BOOL RI::XRibbonBar::Read(XRibbonInfoParser& parser) {
    if (auto button = OpenNode(parser, L"BUTTON_MAIN")) {
        m_btnMain = new XElementButtonApplication;
        m_btnMain->Read(*button);
    }
    if (auto category = OpenNode(parser, L"CATEGORY_MAIN")) {
        m_MainCategory = new XCategoryMain;
        m_MainCategory->Read(*category);
    }
    ReadPart(parser, L"QAT_ELEMENTS", m_QAT);
    ReadPart(parser, L"TAB_ELEMENTS", m_TabElements);
    ReadRecords(parser, L"CONTEXTS", L"CONTEXT", m_arContexts);
    ReadRecords(parser, L"CATEGORIES", L"CATEGORY", m_arCategories);
    parser.ReadBool(L"ENABLE_TOOLTIPS", m_bToolTip);
    parser.ReadBool(L"ENABLE_TOOLTIPS_DESCRIPTION", m_bToolTipDescr);
    parser.ReadBool(L"ENABLE_KEYS", m_bKeyTips);
    parser.ReadBool(L"ENABLE_PRINTPREVIEW", m_bPrintPreview);
    parser.ReadBool(L"ENABLE_DRAWUSINGFONT", m_bDrawUsingFont);
    ReadPart(parser, L"IMAGE", m_Images);
    return TRUE;
}

BOOL RI::XRibbonBar::Write(XRibbonInfoParser& parser) {
    if (!XBase::Write(parser)) return FALSE;
    parser.WriteBool(L"ENABLE_TOOLTIPS", m_bToolTip, TRUE);
    parser.WriteBool(L"ENABLE_TOOLTIPS_DESCRIPTION", m_bToolTipDescr, TRUE);
    parser.WriteBool(L"ENABLE_KEYS", m_bKeyTips, TRUE);
    parser.WriteBool(L"ENABLE_PRINTPREVIEW", m_bPrintPreview, TRUE);
    parser.WriteBool(L"ENABLE_DRAWUSINGFONT", m_bDrawUsingFont, FALSE);
    WriteUnlessEmpty(parser, L"IMAGE", m_Images);
    if (m_btnMain) WritePart(parser, L"BUTTON_MAIN", *m_btnMain);
    if (m_MainCategory) WritePart(parser, L"CATEGORY_MAIN", *m_MainCategory);
    if (!m_QAT.m_bOnTop || !m_QAT.m_arItems.IsEmpty()) WritePart(parser, L"QAT_ELEMENTS", m_QAT);
    if (!m_TabElements.m_arButtons.IsEmpty()) WritePart(parser, L"TAB_ELEMENTS", m_TabElements);
    return WriteRecords(parser, L"CATEGORIES", L"CATEGORY", m_arCategories) &&
           WriteRecords(parser, L"CONTEXTS", L"CONTEXT", m_arContexts);
}

// The whole description

namespace {
// Records of a wrong type can come from a file.
template<class Record, class Function>
void ForEachRecord(RI::Records<Record>& records, Function function) {
    for (INT_PTR i = 0; i < records.GetSize(); ++i)
        if (records[i] && records[i]->GetElementType() == Record::kType) function(*records[i]);
}

template<class Function>
void ForEachCategory(RI::XRibbonBar& bar, Function function) {
    ForEachRecord(bar.m_arCategories, function);
    ForEachRecord(bar.m_arContexts, [&](RI::XContext& context) {
        ForEachRecord(context.m_arCategories, function);
    });
}
}

BOOL RI::Read(XRibbonInfoParser& parser) {
    m_Error.Empty();

    BOOL valid = FALSE;
    if (auto header = OpenNode(parser, L"HEADER")) {
        UINT version = m_dwVersion;
        valid = header->ReadUInt(L"VERSION", version);
        m_dwVersion = version;
        auto sizes = valid ? OpenNode(*header, L"SIZES") : nullptr;
        if (sizes) {
            sizes->ReadSize(L"IMAGE_SMALL", m_sizeImage[e_ImagesSmall]);
            sizes->ReadSize(L"IMAGE_LARGE", m_sizeImage[e_ImagesLarge]);
        }
    }
    if (!valid) {
        m_Error.SetError(XInfoError::e_ErrorInvalidHeader);
        return FALSE;
    }

    {
        auto bar = OpenNode(parser, L"RIBBON_BAR");
        valid = bar && m_RibbonBar.Read(*bar);
    }
    if (!valid) {
        m_Error.SetError(XInfoError::e_ErrorInvalidRibbon);
        return FALSE;
    }

    const CSize smallSize = m_sizeImage[e_ImagesSmall];
    const CSize largeSize = m_sizeImage[e_ImagesLarge];
    m_RibbonBar.m_Images.m_Image.SetImageSize(smallSize);
    if (auto* main = m_RibbonBar.m_MainCategory) {
        main->m_SmallImages.m_Image.SetImageSize(smallSize);
        main->m_LargeImages.m_Image.SetImageSize(largeSize);
    }
    ForEachCategory(m_RibbonBar, [&](XCategory& category) {
        category.m_SmallImages.m_Image.SetImageSize(smallSize);
        category.m_LargeImages.m_Image.SetImageSize(largeSize);
        ForEachRecord(category.m_arPanels, [&](XPanel& panel) {
            for (INT_PTR i = 0; i < panel.m_arElements.GetSize(); ++i) {
                auto* element = panel.m_arElements[i];
                if (element && element->GetElementType() == e_TypeGroup)
                    static_cast<XElementGroup*>(element)->m_Images.m_Image.SetImageSize(smallSize);
            }
        });
    });
    return TRUE;
}

BOOL RI::Write(XRibbonInfoParser& parser) {
    {
        auto header = AddNode(parser, L"HEADER");
        if (!header || !header->WriteUInt(L"VERSION", m_dwVersion, 0)) return FALSE;
        const CSize smallDefault(16, 16), largeDefault(32, 32);
        if (!SameSize(m_sizeImage[e_ImagesSmall], smallDefault) || !SameSize(m_sizeImage[e_ImagesLarge], largeDefault)) {
            if (auto sizes = AddNode(*header, L"SIZES")) {
                sizes->WriteSize(L"IMAGE_SMALL", m_sizeImage[e_ImagesSmall], smallDefault);
                sizes->WriteSize(L"IMAGE_LARGE", m_sizeImage[e_ImagesLarge], largeDefault);
            }
        }
    }
    auto bar = AddNode(parser, L"RIBBON_BAR");
    return !bar || m_RibbonBar.Write(*bar);
}

void RI::GetArrayImages(XArrayImages& images) {
    images.RemoveAll();
    images.Add(&m_RibbonBar.m_Images);
    if (m_RibbonBar.m_btnMain) images.Add(&m_RibbonBar.m_btnMain->m_Image);
    if (auto* main = m_RibbonBar.m_MainCategory) {
        images.Add(&main->m_SmallImages);
        images.Add(&main->m_LargeImages);
    }
    const auto addElements = [&](XArrayElement& elements) {
        for (INT_PTR i = 0; i < elements.GetSize(); ++i)
            if (elements[i]) AddElementImages(*elements[i], images);
    };
    addElements(m_RibbonBar.m_TabElements.m_arButtons);
    ForEachCategory(m_RibbonBar, [&](XCategory& category) {
        images.Add(&category.m_SmallImages);
        images.Add(&category.m_LargeImages);
        ForEachRecord(category.m_arPanels, [&](XPanel& panel) { addElements(panel.m_arElements); });
    });
}

void RI::AddElementImages(XElement& element, XArrayImages& images) {
    XArrayElement* children = nullptr;
    switch (element.GetElementType()) {
    case e_TypeGroup: {
        auto& group = static_cast<XElementGroup&>(element);
        images.Add(&group.m_Images);
        children = &group.m_arButtons;
        break;
    }
    case e_TypeButton_Gallery:
        images.Add(&static_cast<XElementButtonGallery&>(element).m_Images);
        [[fallthrough]];
    case e_TypeButton:
    case e_TypeButton_Color:
        children = &static_cast<XElementButton&>(element).m_arSubItems;
        break;
    default:
        return;
    }
    for (INT_PTR i = 0; i < children->GetSize(); ++i)
        if (auto* child = children->GetAt(i)) AddElementImages(*child, images);
}

// XML documents

namespace {
template<class T>
class ComPointer {
public:
    ComPointer() = default;
    ~ComPointer() { Reset(); }
    ComPointer(const ComPointer&) = delete;
    ComPointer& operator=(const ComPointer&) = delete;

    void Reset() {
        if (pointer_) pointer_->Release();
        pointer_ = nullptr;
    }
    T** Receive() {
        Reset();
        return &pointer_;
    }
    T* Get() const { return pointer_; }
    T* operator->() const { return pointer_; }
    explicit operator bool() const { return pointer_ != nullptr; }

private:
    T* pointer_ = nullptr;
};

class BString {
public:
    BString() = default;
    explicit BString(const CString& text) : text_(::SysAllocStringLen(text, text.GetLength())) {}
    ~BString() { ::SysFreeString(text_); }
    BString(const BString&) = delete;
    BString& operator=(const BString&) = delete;

    BSTR* Receive() { return &text_; }
    operator BSTR() const { return text_; }
    CString Text() const { return text_ ? CString(text_, ::SysStringLen(text_)) : CString(); }

private:
    BSTR text_ = nullptr;
};

class XmlCollection;

class XmlParser : public Parser {
public:
    explicit XmlParser(IXMLDOMNode* node) : node_(node) { node_->AddRef(); }
    ~XmlParser() override { node_->Release(); }

    BOOL Add(const CString& name, Parser** value) override {
        if (!value) return FALSE;
        ComPointer<IXMLDOMElement> element;
        if (!Append(name, element)) return FALSE;
        *value = new XmlParser(element.Get());
        return TRUE;
    }

    BOOL Read(const CString& name, Parser** value) override {
        ComPointer<IXMLDOMNode> child;
        if (!value || !Find(name, child)) return FALSE;
        *value = new XmlParser(child.Get());
        return TRUE;
    }

    BOOL ReadCollection(const CString& name, Collection** value) override;

    BOOL ReadString(const CString& name, CString& value) override {
        ComPointer<IXMLDOMNode> child;
        return Find(name, child) && GetText(child.Get(), value);
    }

    BOOL ReadValue(CString& value) override { return GetText(node_, value); }

    BOOL WriteString(const CString& name, const CString& value, const CString& defaultValue) override {
        if (value == defaultValue) return TRUE;
        ComPointer<IXMLDOMDocument> document;
        ComPointer<IXMLDOMElement> element;
        ComPointer<IXMLDOMText> text;
        return Append(name, element) && element->get_ownerDocument(document.Receive()) == S_OK &&
               document->createTextNode(BString(value), text.Receive()) == S_OK &&
               element->appendChild(text.Get(), nullptr) == S_OK;
    }

private:
    bool Find(const CString& name, ComPointer<IXMLDOMNode>& child) {
        return node_->selectSingleNode(BString(name), child.Receive()) == S_OK && child;
    }

    bool Append(const CString& name, ComPointer<IXMLDOMElement>& element) {
        ComPointer<IXMLDOMDocument> document;
        return node_->get_ownerDocument(document.Receive()) == S_OK && document &&
               document->createElement(BString(name), element.Receive()) == S_OK && element &&
               node_->appendChild(element.Get(), nullptr) == S_OK;
    }

    static BOOL GetText(IXMLDOMNode* node, CString& value) {
        BString text;
        if (FAILED(node->get_text(text.Receive()))) return FALSE;
        value = text.Text();
        return TRUE;
    }

    IXMLDOMNode* node_;
};

class XmlCollection : public Collection {
public:
    explicit XmlCollection(IXMLDOMNodeList* nodes) {
        long count = 0;
        if (!nodes || nodes->get_length(&count) != S_OK) return;
        for (long i = 0; i < count; ++i) {
            ComPointer<IXMLDOMNode> node;
            if (nodes->get_item(i, node.Receive()) == S_OK && node) items_.Add(new XmlParser(node.Get()));
        }
    }
    ~XmlCollection() override {
        for (INT_PTR i = 0; i < items_.GetSize(); ++i) delete items_[i];
    }
    UINT GetCount() const override { return static_cast<UINT>(items_.GetSize()); }
    Parser* GetItem(UINT index) override { return index < GetCount() ? items_[index] : nullptr; }

private:
    CArray<Parser*, Parser*> items_;
};

BOOL XmlParser::ReadCollection(const CString& name, Collection** value) {
    ComPointer<IXMLDOMNodeList> nodes;
    if (!value || node_->selectNodes(BString(name), nodes.Receive()) != S_OK || !nodes) return FALSE;
    *value = new XmlCollection(nodes.Get());
    return TRUE;
}

class StreamVariant : public VARIANT {
public:
    explicit StreamVariant(IStream* stream) {
        ::VariantInit(this);
        vt = VT_UNKNOWN;
        punkVal = stream;
    }
};

class XmlDocument {
public:
    XmlDocument() : initialized_(SUCCEEDED(::CoInitialize(nullptr))) {
        if (FAILED(::CoCreateInstance(__uuidof(DOMDocument60), nullptr, CLSCTX_INPROC_SERVER,
                                      IID_PPV_ARGS(document_.Receive())))) return;
        document_->put_async(VARIANT_FALSE);
        document_->put_validateOnParse(VARIANT_FALSE);
        document_->put_resolveExternals(VARIANT_FALSE);
        document_->put_preserveWhiteSpace(VARIANT_TRUE);
    }
    ~XmlDocument() {
        document_.Reset();
        if (initialized_) ::CoUninitialize();
    }
    XmlDocument(const XmlDocument&) = delete;
    XmlDocument& operator=(const XmlDocument&) = delete;

    bool Load(IStream* stream) {
        VARIANT_BOOL loaded = VARIANT_FALSE;
        return document_ && document_->load(StreamVariant(stream), &loaded) == S_OK && loaded;
    }

    // Why Load failed.
    void Describe(RI::XInfoError& error) {
        BString reason;
        long line = -1, position = -1;
        ComPointer<IXMLDOMParseError> parseError;
        if (document_ && document_->get_parseError(parseError.Receive()) == S_OK && parseError) {
            parseError->get_reason(reason.Receive());
            parseError->get_line(&line);
            parseError->get_linepos(&position);
        }
        error.SetError(RI::XInfoError::e_ErrorFile, reason.Text(), line, position);
    }

    std::unique_ptr<Parser> Root() {
        ComPointer<IXMLDOMElement> root;
        if (!document_ || document_->get_documentElement(root.Receive()) != S_OK || !root) return nullptr;
        return std::make_unique<XmlParser>(root.Get());
    }

    std::unique_ptr<Parser> CreateRoot(LPCWSTR name) {
        ComPointer<IXMLDOMProcessingInstruction> declaration;
        ComPointer<IXMLDOMElement> root;
        if (!document_ ||
            FAILED(document_->createProcessingInstruction(
                BString(L"xml"), BString(L"version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\""),
                declaration.Receive())) ||
            FAILED(document_->appendChild(declaration.Get(), nullptr)) ||
            FAILED(document_->createElement(BString(name), root.Receive())) ||
            FAILED(document_->appendChild(root.Get(), nullptr))) return nullptr;
        return std::make_unique<XmlParser>(root.Get());
    }

    bool Save(IStream* stream) { return document_->save(StreamVariant(stream)) == S_OK; }

private:
    bool initialized_;
    ComPointer<IXMLDOMDocument> document_;
};

// Reads or writes the tree through the virtual function for parsers.
BOOL ReadDocument(RI& info, RI::XInfoError& error, IStream* stream) {
    XmlDocument document;
    if (!document.Load(stream)) {
        document.Describe(error);
        return FALSE;
    }
    auto root = document.Root();
    return root && info.Read(*root);
}

BOOL WriteDocument(RI& info, IStream* stream) {
    XmlDocument document;
    {
        auto root = document.CreateRoot(L"AFX_RIBBON");
        if (!root || !info.Write(*root)) return FALSE;
    }
    return document.Save(stream);
}
}

BOOL RI::Read(IStream* stream) {
    m_Error.Empty();
    return stream && ReadDocument(*this, m_Error, stream);
}

BOOL RI::Read(LPBYTE buffer, UINT size) {
    m_Error.Empty();
    if (!buffer || !size) return FALSE;
    ComPointer<IStream> stream;
    if (FAILED(::CreateStreamOnHGlobal(nullptr, TRUE, stream.Receive())) ||
        FAILED(stream->Write(buffer, size, nullptr)) ||
        FAILED(stream->Seek({}, STREAM_SEEK_SET, nullptr))) return FALSE;
    return ReadDocument(*this, m_Error, stream.Get());
}

BOOL RI::Write(IStream* stream) {
    m_Error.Empty();
    return stream && WriteDocument(*this, stream);
}

BOOL RI::Write(LPBYTE* buffer, UINT& size) {
    m_Error.Empty();
    if (!buffer) return FALSE;
    *buffer = nullptr;
    size = 0;
    ComPointer<IStream> stream;
    STATSTG state{};
    if (FAILED(::CreateStreamOnHGlobal(nullptr, TRUE, stream.Receive())) || !WriteDocument(*this, stream.Get()) ||
        FAILED(stream->Stat(&state, STATFLAG_NONAME)) || FAILED(stream->Seek({}, STREAM_SEEK_SET, nullptr))) return FALSE;
    // The caller releases it with delete[].
    std::unique_ptr<BYTE[]> data(new BYTE[state.cbSize.LowPart]);
    if (FAILED(stream->Read(data.get(), state.cbSize.LowPart, nullptr))) return FALSE;
    size = state.cbSize.LowPart;
    *buffer = data.release();
    return TRUE;
}

// Exports

// Symbol: ??0CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI;
}

// Symbol: ??0XBase@CMFCRibbonInfo@@IEAA@W4XElementType@1@@Z
extern "C" void* MS_ABI impl___0XBase_CMFCRibbonInfo__IEAA_W4XElementType_1__Z(
    void* pThis, int type) {
    return new (pThis) RI::XBase(static_cast<RI::XElementType>(type));
}

// Symbol: ??0XCategory@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XCategory_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XCategory;
}

// Symbol: ??0XCategoryMain@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XCategoryMain_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XCategoryMain;
}

// Symbol: ??0XContext@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XContext_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XContext;
}

// Symbol: ??0XElement@CMFCRibbonInfo@@IEAA@W4XElementType@1@@Z
extern "C" void* MS_ABI impl___0XElement_CMFCRibbonInfo__IEAA_W4XElementType_1__Z(
    void* pThis, int type) {
    return new (pThis) RI::XElement(static_cast<RI::XElementType>(type));
}

// Symbol: ??0XElementButton@CMFCRibbonInfo@@IEAA@W4XElementType@1@@Z
extern "C" void* MS_ABI impl___0XElementButton_CMFCRibbonInfo__IEAA_W4XElementType_1__Z(
    void* pThis, int type) {
    return new (pThis) RI::XElementButton(static_cast<RI::XElementType>(type));
}

// Symbol: ??0XElementButton@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XElementButton_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XElementButton;
}

// Symbol: ??0XElementButtonApplication@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XElementButtonApplication_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XElementButtonApplication;
}

// Symbol: ??0XElementButtonCheck@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XElementButtonCheck_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XElementButtonCheck;
}

// Symbol: ??0XElementButtonColor@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XElementButtonColor_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XElementButtonColor;
}

// Symbol: ??0XElementButtonGallery@CMFCRibbonInfo@@IEAA@W4XElementType@1@@Z
extern "C" void* MS_ABI impl___0XElementButtonGallery_CMFCRibbonInfo__IEAA_W4XElementType_1__Z(
    void* pThis, int type) {
    return new (pThis) RI::XElementButtonGallery(static_cast<RI::XElementType>(type));
}

// Symbol: ??0XElementButtonGallery@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XElementButtonGallery_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XElementButtonGallery;
}

// Symbol: ??0XID@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XID_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XID;
}

// Symbol: ??0XImage@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XImage_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XImage;
}

// Symbol: ??0XInfoError@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XInfoError_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XInfoError;
}

// Symbol: ??0XPanel@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XPanel_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XPanel;
}

// Symbol: ??0XQAT@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XQAT_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XQAT;
}

// Symbol: ??0XQATItem@XQAT@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XQATItem_XQAT_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XQAT::XQATItem;
}

// Symbol: ??0XRibbonBar@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XRibbonBar_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XRibbonBar;
}

// Symbol: ??0XRibbonInfoParser@CMFCRibbonInfo@@IEAA@XZ
extern "C" void* MS_ABI impl___0XRibbonInfoParser_CMFCRibbonInfo__IEAA_XZ(void* pThis) {
    return new (pThis) RI::XRibbonInfoParser;
}

// Symbol: ??0XRibbonInfoParserCollection@CMFCRibbonInfo@@IEAA@XZ
extern "C" void* MS_ABI impl___0XRibbonInfoParserCollection_CMFCRibbonInfo__IEAA_XZ(void* pThis) {
    return new (pThis) RI::XRibbonInfoParserCollection;
}

// Symbol: ??0XRibbonInfoParserRoot@CMFCRibbonInfo@@IEAA@XZ
extern "C" void* MS_ABI impl___0XRibbonInfoParserRoot_CMFCRibbonInfo__IEAA_XZ(void* pThis) {
    return new (pThis) RI::XRibbonInfoParserRoot;
}

// Symbol: ??1CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI*>(pThis)->RI::~CMFCRibbonInfo();
}

// Symbol: ?AddElementImages@CMFCRibbonInfo@@IEAAXAEAVXElement@1@AEAV?$CArray@PEAVXImage@CMFCRibbonInfo@@PEAV12@@@@Z
extern "C" void MS_ABI impl__AddElementImages_CMFCRibbonInfo__IEAAXAEAVXElement_1_AEAV__CArray_PEAVXImage_CMFCRibbonInfo__PEAV12____Z(
    void* pThis, void* pElement, void* pImages) {
    static_cast<RI*>(pThis)->AddElementImages(*static_cast<RI::XElement*>(pElement), *static_cast<RI::XArrayImages*>(pImages));
}

// Symbol: ?ElementNameFromType@CMFCRibbonInfo@@SAPEB_WW4XElementType@1@@Z
extern "C" const wchar_t* MS_ABI impl__ElementNameFromType_CMFCRibbonInfo__SAPEB_WW4XElementType_1__Z(int type) {
    return RI::ElementNameFromType(static_cast<RI::XElementType>(type));
}

// Symbol: ?ElementTypeFromName@CMFCRibbonInfo@@SA?AW4XElementType@1@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" unsigned int MS_ABI impl__ElementTypeFromName_CMFCRibbonInfo__SA_AW4XElementType_1_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CString* pName) {
    return RI::ElementTypeFromName(*pName);
}

// Symbol: ?GetArrayImages@CMFCRibbonInfo@@QEAAXAEAV?$CArray@PEAVXImage@CMFCRibbonInfo@@PEAV12@@@@Z
extern "C" void MS_ABI impl__GetArrayImages_CMFCRibbonInfo__QEAAXAEAV__CArray_PEAVXImage_CMFCRibbonInfo__PEAV12____Z(
    void* pThis, void* pArray) {
    static_cast<RI*>(pThis)->GetArrayImages(*static_cast<RI::XArrayImages*>(pArray));
}

// Symbol: ?Read@CMFCRibbonInfo@@MEAAHAEAVXRibbonInfoParser@1@@Z
extern "C" int MS_ABI impl__Read_CMFCRibbonInfo__MEAAHAEAVXRibbonInfoParser_1__Z(void* pThis, void* pParser) {
    return static_cast<RI*>(pThis)->RI::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@CMFCRibbonInfo@@UEAAHPEAEI@Z
extern "C" int MS_ABI impl__Read_CMFCRibbonInfo__UEAAHPEAEI_Z(
    void* pThis, unsigned char* pData, unsigned int cb) {
    return static_cast<RI*>(pThis)->RI::Read(pData, cb);
}

// Symbol: ?Read@CMFCRibbonInfo@@UEAAHPEAUIStream@@@Z
extern "C" int MS_ABI impl__Read_CMFCRibbonInfo__UEAAHPEAUIStream___Z(void* pThis, IStream* pStream) {
    return static_cast<RI*>(pThis)->RI::Read(pStream);
}

// Symbol: ?Write@CMFCRibbonInfo@@MEAAHAEAVXRibbonInfoParser@1@@Z
extern "C" int MS_ABI impl__Write_CMFCRibbonInfo__MEAAHAEAVXRibbonInfoParser_1__Z(void* pThis, void* pParser) {
    return static_cast<RI*>(pThis)->RI::Write(*static_cast<Parser*>(pParser));
}

// Symbol: ?Write@CMFCRibbonInfo@@UEAAHPEAPEAEAEAI@Z
extern "C" int MS_ABI impl__Write_CMFCRibbonInfo__UEAAHPEAPEAEAEAI_Z(
    void* pThis, unsigned char** ppData, unsigned int* pcData) {
    return static_cast<RI*>(pThis)->RI::Write(ppData, *pcData);
}

// Symbol: ?Write@CMFCRibbonInfo@@UEAAHPEAUIStream@@@Z
extern "C" int MS_ABI impl__Write_CMFCRibbonInfo__UEAAHPEAUIStream___Z(void* pThis, IStream* pStream) {
    return static_cast<RI*>(pThis)->RI::Write(pStream);
}

// Symbol: ??1XRibbonInfoParserCollection@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XRibbonInfoParserCollection_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XRibbonInfoParserCollection*>(pThis)->RI::XRibbonInfoParserCollection::~XRibbonInfoParserCollection();
}

// Symbol: ??1XRibbonInfoParserRoot@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XRibbonInfoParserRoot_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XRibbonInfoParserRoot*>(pThis)->RI::XRibbonInfoParserRoot::~XRibbonInfoParserRoot();
}

// Symbol: ??0XElementButtonLaunch@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XElementButtonLaunch_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XElementButtonLaunch;
}

// Symbol: ??0XElementButtonLinkCtrl@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XElementButtonLinkCtrl_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XElementButtonLinkCtrl;
}

// Symbol: ??0XElementButtonMainPanel@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XElementButtonMainPanel_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XElementButtonMainPanel;
}

// Symbol: ??0XElementButtonUndo@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XElementButtonUndo_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XElementButtonUndo;
}

// Symbol: ??0XElementComboBox@CMFCRibbonInfo@@IEAA@W4XElementType@1@@Z
extern "C" void* MS_ABI impl___0XElementComboBox_CMFCRibbonInfo__IEAA_W4XElementType_1__Z(
    void* pThis, int type) {
    return new (pThis) RI::XElementComboBox(static_cast<RI::XElementType>(type));
}

// Symbol: ??0XElementComboBox@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XElementComboBox_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XElementComboBox;
}

// Symbol: ??0XElementEdit@CMFCRibbonInfo@@IEAA@W4XElementType@1@@Z
extern "C" void* MS_ABI impl___0XElementEdit_CMFCRibbonInfo__IEAA_W4XElementType_1__Z(
    void* pThis, int type) {
    return new (pThis) RI::XElementEdit(static_cast<RI::XElementType>(type));
}

// Symbol: ??0XElementEdit@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XElementEdit_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XElementEdit;
}

// Symbol: ??0XElementFontComboBox@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XElementFontComboBox_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XElementFontComboBox;
}

// Symbol: ??0XElementGroup@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XElementGroup_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XElementGroup;
}

// Symbol: ??0XElementLabel@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XElementLabel_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XElementLabel;
}

// Symbol: ??0XElementSeparator@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XElementSeparator_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XElementSeparator;
}

// Symbol: ??0XElementProgressBar@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XElementProgressBar_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XElementProgressBar;
}

// Symbol: ??1XElementProgressBar@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XElementProgressBar_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XElementProgressBar*>(pThis)->RI::XElementProgressBar::~XElementProgressBar();
}

// Symbol: ?Read@XElementProgressBar@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XElementProgressBar_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* parser) {
    return static_cast<RI::XElementProgressBar*>(pThis)->RI::XElementProgressBar::Read(*static_cast<Parser*>(parser));
}

// Symbol: ??0XElementSlider@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XElementSlider_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XElementSlider;
}

// Symbol: ??0XGalleryGroup@XElementButtonGallery@CMFCRibbonInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0XGalleryGroup_XElementButtonGallery_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    return new (pThis) RI::XElementButtonGallery::XGalleryGroup;
}

// Symbol: ??1XBase@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XBase_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XBase*>(pThis)->RI::XBase::~XBase();
}

// Symbol: ??1XCategory@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XCategory_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XCategory*>(pThis)->RI::XCategory::~XCategory();
}

// Symbol: ??1XCategoryMain@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XCategoryMain_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XCategoryMain*>(pThis)->RI::XCategoryMain::~XCategoryMain();
}

// Symbol: ??1XContext@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XContext_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XContext*>(pThis)->RI::XContext::~XContext();
}

// Symbol: ??1XElement@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XElement_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XElement*>(pThis)->RI::XElement::~XElement();
}

// Symbol: ??1XElementButton@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XElementButton_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XElementButton*>(pThis)->RI::XElementButton::~XElementButton();
}

// Symbol: ??1XElementButtonApplication@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XElementButtonApplication_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XElementButtonApplication*>(pThis)->RI::XElementButtonApplication::~XElementButtonApplication();
}

// Symbol: ??1XElementButtonCheck@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XElementButtonCheck_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XElementButtonCheck*>(pThis)->RI::XElementButtonCheck::~XElementButtonCheck();
}

// Symbol: ??1XElementButtonColor@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XElementButtonColor_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XElementButtonColor*>(pThis)->RI::XElementButtonColor::~XElementButtonColor();
}

// Symbol: ??1XElementButtonGallery@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XElementButtonGallery_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XElementButtonGallery*>(pThis)->RI::XElementButtonGallery::~XElementButtonGallery();
}

// Symbol: ??1XElementButtonLaunch@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XElementButtonLaunch_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XElementButtonLaunch*>(pThis)->RI::XElementButtonLaunch::~XElementButtonLaunch();
}

// Symbol: ??1XElementButtonLinkCtrl@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XElementButtonLinkCtrl_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XElementButtonLinkCtrl*>(pThis)->RI::XElementButtonLinkCtrl::~XElementButtonLinkCtrl();
}

// Symbol: ??1XElementButtonMainPanel@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XElementButtonMainPanel_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XElementButtonMainPanel*>(pThis)->RI::XElementButtonMainPanel::~XElementButtonMainPanel();
}

// Symbol: ??1XElementButtonUndo@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XElementButtonUndo_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XElementButtonUndo*>(pThis)->RI::XElementButtonUndo::~XElementButtonUndo();
}

// Symbol: ??1XElementComboBox@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XElementComboBox_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XElementComboBox*>(pThis)->RI::XElementComboBox::~XElementComboBox();
}

// Symbol: ??1XElementEdit@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XElementEdit_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XElementEdit*>(pThis)->RI::XElementEdit::~XElementEdit();
}

// Symbol: ??1XElementFontComboBox@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XElementFontComboBox_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XElementFontComboBox*>(pThis)->RI::XElementFontComboBox::~XElementFontComboBox();
}

// Symbol: ??1XElementGroup@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XElementGroup_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XElementGroup*>(pThis)->RI::XElementGroup::~XElementGroup();
}

// Symbol: ??1XElementLabel@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XElementLabel_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XElementLabel*>(pThis)->RI::XElementLabel::~XElementLabel();
}

// Symbol: ??1XElementSeparator@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XElementSeparator_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XElementSeparator*>(pThis)->RI::XElementSeparator::~XElementSeparator();
}

// Symbol: ??1XElementSlider@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XElementSlider_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XElementSlider*>(pThis)->RI::XElementSlider::~XElementSlider();
}

// Symbol: ??1XGalleryGroup@XElementButtonGallery@CMFCRibbonInfo@@QEAA@XZ
extern "C" void MS_ABI impl___1XGalleryGroup_XElementButtonGallery_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    static_cast<RI::XElementButtonGallery::XGalleryGroup*>(pThis)->RI::XElementButtonGallery::XGalleryGroup::~XGalleryGroup();
}

// Symbol: ??1XID@CMFCRibbonInfo@@QEAA@XZ
extern "C" void MS_ABI impl___1XID_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    static_cast<RI::XID*>(pThis)->RI::XID::~XID();
}

// Symbol: ??1XImage@CMFCRibbonInfo@@QEAA@XZ
extern "C" void MS_ABI impl___1XImage_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    static_cast<RI::XImage*>(pThis)->RI::XImage::~XImage();
}

// Symbol: ??1XInfoError@CMFCRibbonInfo@@QEAA@XZ
extern "C" void MS_ABI impl___1XInfoError_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    static_cast<RI::XInfoError*>(pThis)->RI::XInfoError::~XInfoError();
}

// Symbol: ??1XPanel@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XPanel_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XPanel*>(pThis)->RI::XPanel::~XPanel();
}

// Symbol: ??1XQAT@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XQAT_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XQAT*>(pThis)->RI::XQAT::~XQAT();
}

// Symbol: ??1XQATItem@XQAT@CMFCRibbonInfo@@QEAA@XZ
extern "C" void MS_ABI impl___1XQATItem_XQAT_CMFCRibbonInfo__QEAA_XZ(void* pThis) {
    static_cast<RI::XQAT::XQATItem*>(pThis)->RI::XQAT::XQATItem::~XQATItem();
}

// Symbol: ??1XRibbonBar@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XRibbonBar_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XRibbonBar*>(pThis)->RI::XRibbonBar::~XRibbonBar();
}

// Symbol: ??1XRibbonInfoParser@CMFCRibbonInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1XRibbonInfoParser_CMFCRibbonInfo__UEAA_XZ(void* pThis) {
    static_cast<RI::XRibbonInfoParser*>(pThis)->RI::XRibbonInfoParser::~XRibbonInfoParser();
}

// Symbol: ?AddItem@XQAT@CMFCRibbonInfo@@QEAA_JAEBVXQATItem@12@@Z
extern "C" long long MS_ABI impl__AddItem_XQAT_CMFCRibbonInfo__QEAA_JAEBVXQATItem_12__Z(
    void* pThis, const void* pItem) {
    return static_cast<RI::XQAT*>(pThis)->AddItem(*static_cast<const RI::XQAT::XQATItem*>(pItem));
}

// Symbol: ?CreateFromTag@XBase@CMFCRibbonInfo@@SAPEAV12@AEAVXRibbonInfoParser@2@@Z
extern "C" void* MS_ABI impl__CreateFromTag_XBase_CMFCRibbonInfo__SAPEAV12_AEAVXRibbonInfoParser_2__Z(void* pParser) {
    return RI::XBase::CreateFromTag(*static_cast<Parser*>(pParser));
}

// Symbol: ?CreateFromType@XBase@CMFCRibbonInfo@@SAPEAV12@W4XElementType@2@@Z
extern "C" void* MS_ABI impl__CreateFromType_XBase_CMFCRibbonInfo__SAPEAV12_W4XElementType_2__Z(int type) {
    return RI::XBase::CreateFromType(static_cast<RI::XElementType>(type));
}

// Symbol: ?CreateFromType@XElement@CMFCRibbonInfo@@SAPEAV12@W4XElementType@2@@Z
extern "C" void* MS_ABI impl__CreateFromType_XElement_CMFCRibbonInfo__SAPEAV12_W4XElementType_2__Z(int type) {
    return RI::XElement::CreateFromType(static_cast<RI::XElementType>(type));
}

// Symbol: ?Empty@XInfoError@CMFCRibbonInfo@@QEAAXXZ
extern "C" void MS_ABI impl__Empty_XInfoError_CMFCRibbonInfo__QEAAXXZ(void* pThis) {
    static_cast<RI::XInfoError*>(pThis)->Empty();
}

// Symbol: ?Read@XCategory@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XCategory_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XCategory*>(pThis)->RI::XCategory::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XCategoryMain@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XCategoryMain_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XCategoryMain*>(pThis)->RI::XCategoryMain::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XContext@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XContext_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XContext*>(pThis)->RI::XContext::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XElement@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XElement_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElement*>(pThis)->RI::XElement::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XElementButton@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XElementButton_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElementButton*>(pThis)->RI::XElementButton::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XElementButtonApplication@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XElementButtonApplication_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElementButtonApplication*>(pThis)->RI::XElementButtonApplication::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XElementButtonCheck@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XElementButtonCheck_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElementButtonCheck*>(pThis)->RI::XElementButtonCheck::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XElementButtonColor@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XElementButtonColor_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElementButtonColor*>(pThis)->RI::XElementButtonColor::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XElementButtonGallery@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XElementButtonGallery_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElementButtonGallery*>(pThis)->RI::XElementButtonGallery::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XElementButtonLaunch@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XElementButtonLaunch_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElementButtonLaunch*>(pThis)->RI::XElementButtonLaunch::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XElementButtonLinkCtrl@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XElementButtonLinkCtrl_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElementButtonLinkCtrl*>(pThis)->RI::XElementButtonLinkCtrl::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XElementButtonMainPanel@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XElementButtonMainPanel_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElementButtonMainPanel*>(pThis)->RI::XElementButtonMainPanel::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XElementButtonUndo@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XElementButtonUndo_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElementButtonUndo*>(pThis)->RI::XElementButtonUndo::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XElementComboBox@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XElementComboBox_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElementComboBox*>(pThis)->RI::XElementComboBox::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XElementEdit@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XElementEdit_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElementEdit*>(pThis)->RI::XElementEdit::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XElementFontComboBox@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XElementFontComboBox_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElementFontComboBox*>(pThis)->RI::XElementFontComboBox::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XElementGroup@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XElementGroup_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElementGroup*>(pThis)->RI::XElementGroup::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XElementLabel@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XElementLabel_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElementLabel*>(pThis)->RI::XElementLabel::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XElementSeparator@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XElementSeparator_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElementSeparator*>(pThis)->RI::XElementSeparator::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XElementSlider@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XElementSlider_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElementSlider*>(pThis)->RI::XElementSlider::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XGalleryGroup@XElementButtonGallery@CMFCRibbonInfo@@QEAAHAEAVXRibbonInfoParser@3@@Z
extern "C" int MS_ABI impl__Read_XGalleryGroup_XElementButtonGallery_CMFCRibbonInfo__QEAAHAEAVXRibbonInfoParser_3__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElementButtonGallery::XGalleryGroup*>(pThis)->RI::XElementButtonGallery::XGalleryGroup::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XID@CMFCRibbonInfo@@QEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XID_CMFCRibbonInfo__QEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XID*>(pThis)->RI::XID::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XImage@CMFCRibbonInfo@@QEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XImage_CMFCRibbonInfo__QEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XImage*>(pThis)->RI::XImage::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XPanel@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XPanel_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XPanel*>(pThis)->RI::XPanel::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XQAT@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XQAT_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XQAT*>(pThis)->RI::XQAT::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XQATItem@XQAT@CMFCRibbonInfo@@QEAAHAEAVXRibbonInfoParser@3@@Z
extern "C" int MS_ABI impl__Read_XQATItem_XQAT_CMFCRibbonInfo__QEAAHAEAVXRibbonInfoParser_3__Z(void* pThis, void* pParser) {
    return static_cast<RI::XQAT::XQATItem*>(pThis)->RI::XQAT::XQATItem::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?Read@XRibbonBar@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Read_XRibbonBar_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XRibbonBar*>(pThis)->RI::XRibbonBar::Read(*static_cast<Parser*>(pParser));
}

// Symbol: ?ReadBool@XRibbonInfoParser@CMFCRibbonInfo@@UEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAH@Z
extern "C" int MS_ABI impl__ReadBool_XRibbonInfoParser_CMFCRibbonInfo__UEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAH_Z(
    void* pThis, const CString* pName, int* pValue) {
    return static_cast<RI::XRibbonInfoParser*>(pThis)->RI::XRibbonInfoParser::ReadBool(*pName, *pValue);
}

// Symbol: ?ReadColor@XRibbonInfoParser@CMFCRibbonInfo@@UEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAK@Z
extern "C" int MS_ABI impl__ReadColor_XRibbonInfoParser_CMFCRibbonInfo__UEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAK_Z(
    void* pThis, const CString* pName, unsigned long* pValue) {
    return static_cast<RI::XRibbonInfoParser*>(pThis)->RI::XRibbonInfoParser::ReadColor(*pName, *pValue);
}

// Symbol: ?ReadInt@XRibbonInfoParser@CMFCRibbonInfo@@UEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAH@Z
extern "C" int MS_ABI impl__ReadInt_XRibbonInfoParser_CMFCRibbonInfo__UEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAH_Z(
    void* pThis, const CString* pName, int* pValue) {
    return static_cast<RI::XRibbonInfoParser*>(pThis)->RI::XRibbonInfoParser::ReadInt(*pName, *pValue);
}

// Symbol: ?ReadSize@XRibbonInfoParser@CMFCRibbonInfo@@UEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCSize@@@Z
extern "C" int MS_ABI impl__ReadSize_XRibbonInfoParser_CMFCRibbonInfo__UEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCSize___Z(
    void* pThis, const CString* pName, CSize* pValue) {
    return static_cast<RI::XRibbonInfoParser*>(pThis)->RI::XRibbonInfoParser::ReadSize(*pName, *pValue);
}

// Symbol: ?ReadUInt@XRibbonInfoParser@CMFCRibbonInfo@@UEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAI@Z
extern "C" int MS_ABI impl__ReadUInt_XRibbonInfoParser_CMFCRibbonInfo__UEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAI_Z(
    void* pThis, const CString* pName, unsigned int* pValue) {
    return static_cast<RI::XRibbonInfoParser*>(pThis)->RI::XRibbonInfoParser::ReadUInt(*pName, *pValue);
}

// Symbol: ?SetError@XInfoError@CMFCRibbonInfo@@QEAAXW4XError@12@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@JJ@Z
extern "C" void MS_ABI impl__SetError_XInfoError_CMFCRibbonInfo__QEAAXW4XError_12_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__JJ_Z(
    void* pThis, int error, const CString* pDescription, long nLine, long nLinePos) {
    static_cast<RI::XInfoError*>(pThis)->SetError(static_cast<RI::XInfoError::XError>(error), *pDescription, nLine, nLinePos);
}

// Symbol: ?Write@XBase@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XBase_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* pParser) {
    return static_cast<RI::XBase*>(pThis)->RI::XBase::Write(*static_cast<Parser*>(pParser));
}

// Symbol: ?Write@XCategory@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XCategory_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* pParser) {
    return static_cast<RI::XCategory*>(pThis)->RI::XCategory::Write(*static_cast<Parser*>(pParser));
}

// Symbol: ?Write@XCategoryMain@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XCategoryMain_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* pParser) {
    return static_cast<RI::XCategoryMain*>(pThis)->RI::XCategoryMain::Write(*static_cast<Parser*>(pParser));
}

// Symbol: ?Write@XContext@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XContext_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* pParser) {
    return static_cast<RI::XContext*>(pThis)->RI::XContext::Write(*static_cast<Parser*>(pParser));
}

// Symbol: ?Write@XElement@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XElement_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* pParser) {
    return static_cast<RI::XElement*>(pThis)->RI::XElement::Write(*static_cast<Parser*>(pParser));
}

// Symbol: ?Write@XElementButton@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XElementButton_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* pParser) {
    return static_cast<RI::XElementButton*>(pThis)->RI::XElementButton::Write(*static_cast<Parser*>(pParser));
}

// Symbol: ?Write@XElementButtonApplication@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XElementButtonApplication_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* pParser) {
    return static_cast<RI::XElementButtonApplication*>(pThis)->RI::XElementButtonApplication::Write(*static_cast<Parser*>(pParser));
}

// Symbol: ?Write@XElementButtonCheck@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XElementButtonCheck_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* pParser) {
    return static_cast<RI::XElementButtonCheck*>(pThis)->RI::XElementButtonCheck::Write(*static_cast<Parser*>(pParser));
}

// Symbol: ?Write@XElementButtonColor@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XElementButtonColor_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* pParser) {
    return static_cast<RI::XElementButtonColor*>(pThis)->RI::XElementButtonColor::Write(*static_cast<Parser*>(pParser));
}

// Symbol: ?Write@XElementButtonGallery@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XElementButtonGallery_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* pParser) {
    return static_cast<RI::XElementButtonGallery*>(pThis)->RI::XElementButtonGallery::Write(*static_cast<Parser*>(pParser));
}

// Symbol: ?Write@XElementButtonLaunch@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XElementButtonLaunch_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* pParser) {
    return static_cast<RI::XElementButtonLaunch*>(pThis)->RI::XElementButtonLaunch::Write(*static_cast<Parser*>(pParser));
}

// Symbol: ?Write@XElementButtonLinkCtrl@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XElementButtonLinkCtrl_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* pParser) {
    return static_cast<RI::XElementButtonLinkCtrl*>(pThis)->RI::XElementButtonLinkCtrl::Write(*static_cast<Parser*>(pParser));
}

// Symbol: ?Write@XElementButtonMainPanel@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XElementButtonMainPanel_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* pParser) {
    return static_cast<RI::XElementButtonMainPanel*>(pThis)->RI::XElementButtonMainPanel::Write(*static_cast<Parser*>(pParser));
}

// Symbol: ?Write@XElementButtonUndo@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XElementButtonUndo_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(void* pThis, void* pParser) {
    return static_cast<RI::XElementButtonUndo*>(pThis)->RI::XElementButtonUndo::Write(*static_cast<Parser*>(pParser));
}

// Symbol: ?Write@XElementComboBox@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XElementComboBox_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* pParser) {
    return static_cast<RI::XElementComboBox*>(pThis)->RI::XElementComboBox::Write(*static_cast<Parser*>(pParser));
}

// Symbol: ?WriteBool@XRibbonInfoParser@CMFCRibbonInfo@@UEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HH@Z
extern "C" int MS_ABI impl__WriteBool_XRibbonInfoParser_CMFCRibbonInfo__UEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HH_Z(void* pThis, const CString* name, int value, int defaultValue) {
    return static_cast<RI::XRibbonInfoParser*>(pThis)->RI::XRibbonInfoParser::WriteBool(*name, value, defaultValue);
}

// Symbol: ?WriteColor@XRibbonInfoParser@CMFCRibbonInfo@@UEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@KK@Z
extern "C" int MS_ABI impl__WriteColor_XRibbonInfoParser_CMFCRibbonInfo__UEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__KK_Z(void* pThis, const CString* name, unsigned long value, unsigned long defaultValue) {
    return static_cast<RI::XRibbonInfoParser*>(pThis)->RI::XRibbonInfoParser::WriteColor(*name, value, defaultValue);
}

// Symbol: ?WriteInt@XRibbonInfoParser@CMFCRibbonInfo@@UEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HH@Z
extern "C" int MS_ABI impl__WriteInt_XRibbonInfoParser_CMFCRibbonInfo__UEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HH_Z(void* pThis, const CString* name, int value, int defaultValue) {
    return static_cast<RI::XRibbonInfoParser*>(pThis)->RI::XRibbonInfoParser::WriteInt(*name, value, defaultValue);
}

// Symbol: ?WriteSize@XRibbonInfoParser@CMFCRibbonInfo@@UEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEBVCSize@@1@Z
extern "C" int MS_ABI impl__WriteSize_XRibbonInfoParser_CMFCRibbonInfo__UEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEBVCSize__1_Z(void* pThis, const CString* name, const CSize* value, const CSize* defaultValue) {
    return static_cast<RI::XRibbonInfoParser*>(pThis)->RI::XRibbonInfoParser::WriteSize(*name, *value, *defaultValue);
}

// Symbol: ?WriteUInt@XRibbonInfoParser@CMFCRibbonInfo@@UEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@II@Z
extern "C" int MS_ABI impl__WriteUInt_XRibbonInfoParser_CMFCRibbonInfo__UEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__II_Z(void* pThis, const CString* name, unsigned int value, unsigned int defaultValue) {
    return static_cast<RI::XRibbonInfoParser*>(pThis)->RI::XRibbonInfoParser::WriteUInt(*name, value, defaultValue);
}

// Symbol: ?Write@XID@CMFCRibbonInfo@@QEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XID_CMFCRibbonInfo__QEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* parser) {
    return static_cast<RI::XID*>(pThis)->RI::XID::Write(*static_cast<Parser*>(parser));
}

// Symbol: ?Write@XImage@CMFCRibbonInfo@@QEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XImage_CMFCRibbonInfo__QEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* parser) {
    return static_cast<RI::XImage*>(pThis)->RI::XImage::Write(*static_cast<Parser*>(parser));
}

// Symbol: ?Write@XElementEdit@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XElementEdit_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* parser) {
    return static_cast<RI::XElementEdit*>(pThis)->RI::XElementEdit::Write(*static_cast<Parser*>(parser));
}

// Symbol: ?Write@XElementFontComboBox@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XElementFontComboBox_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* parser) {
    return static_cast<RI::XElementFontComboBox*>(pThis)->RI::XElementFontComboBox::Write(*static_cast<Parser*>(parser));
}

// Symbol: ?Write@XElementGroup@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XElementGroup_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* parser) {
    return static_cast<RI::XElementGroup*>(pThis)->RI::XElementGroup::Write(*static_cast<Parser*>(parser));
}

// Symbol: ?Write@XElementLabel@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XElementLabel_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* parser) {
    return static_cast<RI::XElementLabel*>(pThis)->RI::XElementLabel::Write(*static_cast<Parser*>(parser));
}

// Symbol: ?Write@XElementProgressBar@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XElementProgressBar_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* parser) {
    return static_cast<RI::XElementProgressBar*>(pThis)->RI::XElementProgressBar::Write(*static_cast<Parser*>(parser));
}

// Symbol: ?Write@XElementSeparator@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XElementSeparator_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* parser) {
    return static_cast<RI::XElementSeparator*>(pThis)->RI::XElementSeparator::Write(*static_cast<Parser*>(parser));
}

// Symbol: ?Write@XElementSlider@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XElementSlider_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* parser) {
    return static_cast<RI::XElementSlider*>(pThis)->RI::XElementSlider::Write(*static_cast<Parser*>(parser));
}

// Symbol: ?Write@XGalleryGroup@XElementButtonGallery@CMFCRibbonInfo@@QEAAHAEAVXRibbonInfoParser@3@@Z
extern "C" int MS_ABI impl__Write_XGalleryGroup_XElementButtonGallery_CMFCRibbonInfo__QEAAHAEAVXRibbonInfoParser_3__Z(
    void* pThis, void* parser) {
    return static_cast<RI::XElementButtonGallery::XGalleryGroup*>(pThis)->RI::XElementButtonGallery::XGalleryGroup::Write(*static_cast<Parser*>(parser));
}

// Symbol: ?Write@XPanel@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XPanel_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* parser) {
    return static_cast<RI::XPanel*>(pThis)->RI::XPanel::Write(*static_cast<Parser*>(parser));
}

// Symbol: ?Write@XQATItem@XQAT@CMFCRibbonInfo@@QEAAHAEAVXRibbonInfoParser@3@@Z
extern "C" int MS_ABI impl__Write_XQATItem_XQAT_CMFCRibbonInfo__QEAAHAEAVXRibbonInfoParser_3__Z(
    void* pThis, void* parser) {
    return static_cast<RI::XQAT::XQATItem*>(pThis)->RI::XQAT::XQATItem::Write(*static_cast<Parser*>(parser));
}

// Symbol: ?Write@XQAT@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XQAT_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* parser) {
    return static_cast<RI::XQAT*>(pThis)->RI::XQAT::Write(*static_cast<Parser*>(parser));
}

// Symbol: ?Write@XRibbonBar@CMFCRibbonInfo@@UEAAHAEAVXRibbonInfoParser@2@@Z
extern "C" int MS_ABI impl__Write_XRibbonBar_CMFCRibbonInfo__UEAAHAEAVXRibbonInfoParser_2__Z(
    void* pThis, void* parser) {
    return static_cast<RI::XRibbonBar*>(pThis)->RI::XRibbonBar::Write(*static_cast<Parser*>(parser));
}

void* OpenMfcInitXmlParserCollection(void* storage, IXMLDOMNodeList* list) {
    static_assert(sizeof(XmlCollection) == 0x30);  // CXMLParserCollection
    return new (storage) XmlCollection(list);
}

namespace openmfc::ribbon_info {
void* NewRecord(int type) { return RI::XBase::CreateFromType(static_cast<RI::XElementType>(type)); }

void DestroyRecord(void* record) { delete static_cast<RI::XBase*>(record); }

void Append(RI_Array& items, void* record) {
    if (record) reinterpret_cast<RI::Records<RI::XBase>&>(items).Add(static_cast<RI::XBase*>(record));
}

void AddString(RI_Array& items, const CString& value) { reinterpret_cast<CStringArray&>(items).Add(value); }

void AddGalleryGroup(RI_XElementButtonGallery& gallery, const CString& name, int count) {
    auto* group = new RI::XElementButtonGallery::XGalleryGroup;
    group->m_strName = name;
    group->m_nItems = count;
    reinterpret_cast<RI::XElementButtonGallery&>(gallery).m_arGroups.Add(group);
}

void AddCommand(RI_XQAT& qat, UINT id, BOOL visible) {
    RI::XQAT::XQATItem item;
    item.m_ID.m_Value = id;
    item.m_bVisible = visible;
    reinterpret_cast<RI::XQAT&>(qat).AddItem(item);
}
}
