// Toolbar button appearance, command labels and custom image editing.
#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCToolBarButtonCustomizeSupport.h"
#include "detail/CMFCImageEditorSupport.h"
#include "detail/FeatureDialogTemplate.h"
#include <algorithm>
#include <memory>
#include "detail/MessageMapEntries.h"

extern "C" void MS_ABI impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(void*, int, void*);
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void*, int, void*);
extern "C" int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT, UINT, UINT);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void* MS_ABI impl__GetCmdMgr__YAPEAVCCommandManager__XZ();
extern "C" void MS_ABI impl__EnableMenuItemImage_CCommandManager__QEAAXIHH_Z(void*, UINT, BOOL, int);
extern "C" BOOL MS_ABI impl__UpdateImage_CMFCToolBarImages__QEAAHHPEAUHBITMAP_____Z(CMFCToolBarImages*, int, HBITMAP);
extern "C" CUserToolsManager* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
extern "C" BOOL impl__m_bDisableLabelsEdit_CMFCToolBar__2HA;
extern "C" CMFCToolBarImages impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" openmfc::detail::ButtonIndexMap impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A;

namespace {
enum : WORD {
    ButtonProperties = 16132,
    ButtonText = 16500, Image = 16505, Text = 16506, ImageText = 16507, ImageList = 16508,
    AddImage = 16509, EditImage = 16510, UserImage = 16529, DefaultImage = 16530,
    DefaultArea = 16531, Description = 16603,
    ImageRequired = 16001, TextRequired = 16002, CannotCreateImage = 16003
};

const openmfc::detail::FeatureDialogTemplate& ButtonTemplate() {
    static const auto dialog = [] {
        openmfc::detail::FeatureDialogTemplate t(L"Button appearance", 226, 186);
        t.Add(Image, L"BUTTON", L"&Image only", 8, 8, 65, 12, BS_AUTORADIOBUTTON | WS_GROUP | WS_TABSTOP);
        t.Add(Text, L"BUTTON", L"&Text only", 78, 8, 60, 12, BS_AUTORADIOBUTTON);
        t.Add(ImageText, L"BUTTON", L"Image and te&xt", 141, 8, 77, 12, BS_AUTORADIOBUTTON);
        t.Add(0xffff, L"STATIC", L"&Label", 8, 28, 38, 12, WS_GROUP);
        t.Add(ButtonText, L"EDIT", L"", 47, 26, 171, 14, ES_AUTOHSCROLL | WS_TABSTOP, WS_EX_CLIENTEDGE);
        t.Add(Description, L"STATIC", L"", 8, 45, 210, 19, SS_NOPREFIX);
        t.Add(DefaultImage, L"BUTTON", L"&Default image", 8, 65, 73, 14, BS_AUTORADIOBUTTON | WS_GROUP | WS_TABSTOP);
        t.Add(DefaultArea, L"STATIC", L"", 82, 65, 16, 16, SS_OWNERDRAW);
        t.Add(UserImage, L"BUTTON", L"&Custom image", 110, 65, 104, 14, BS_AUTORADIOBUTTON);
        t.Add(ImageList, L"BUTTON", L"", 8, 84, 150, 70, BS_OWNERDRAW | WS_GROUP | WS_TABSTOP, WS_EX_CLIENTEDGE);
        t.Add(AddImage, L"BUTTON", L"&New...", 164, 84, 54, 15, WS_TABSTOP);
        t.Add(EditImage, L"BUTTON", L"&Edit...", 164, 104, 54, 15, WS_TABSTOP);
        t.Add(IDOK, L"BUTTON", L"OK", 107, 163, 53, 15, BS_DEFPUSHBUTTON | WS_TABSTOP);
        t.Add(IDCANCEL, L"BUTTON", L"Cancel", 165, 163, 53, 15, WS_TABSTOP);
        return t;
    }();
    return dialog;
}

int CommandImage(UINT command) {
    return impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A.Lookup(command);
}

struct ImageAccess : CMFCToolBarImages {
    static BOOL ReadOnly(const CMFCToolBarImages* images) {
        return images->*(&ImageAccess::m_bReadOnly);
    }
};
}

OPENMFC_BEGIN_MESSAGE_MAP(CMFCToolBarButtonCustomizeDialog, CDialog)
    ON_WM_PAINT()
    ON_MESSAGE(WM_DRAWITEM, &CMFCToolBarButtonCustomizeDialog::OnDrawImages)
    ON_COMMAND(Image, &CMFCToolBarButtonCustomizeDialog::OnImage)
    ON_COMMAND(Text, &CMFCToolBarButtonCustomizeDialog::OnText)
    ON_COMMAND(ImageText, &CMFCToolBarButtonCustomizeDialog::OnImageText)
    ON_COMMAND(UserImage, &CMFCToolBarButtonCustomizeDialog::OnUserImage)
    ON_COMMAND(DefaultImage, &CMFCToolBarButtonCustomizeDialog::OnDefaultImage)
    ON_COMMAND(AddImage, &CMFCToolBarButtonCustomizeDialog::OnAddImage)
    ON_COMMAND(EditImage, &CMFCToolBarButtonCustomizeDialog::OnEditImage)
    ON_COMMAND(ImageList, &CMFCToolBarButtonCustomizeDialog::OnImageList)
END_MESSAGE_MAP()

CMFCToolBarButtonCustomizeDialog::CMFCToolBarButtonCustomizeDialog(
    CMFCToolBarButton* button, CMFCToolBarImages* images, CWnd* parent, int firstImage, BOOL menuMode)
    : CDialog(ButtonProperties, parent), m_pButton(button), m_pImages(images),
      m_iStartImage(firstImage), m_bMenuMode(menuMode), m_pUserTool(nullptr) {
    if (!button) impl__AfxThrowInvalidArgException__YAXXZ();
    if (auto* tools = impl__afxUserToolsManager__3PEAVCUserToolsManager__EA)
        m_pUserTool = tools->FindTool(button->m_nID);
    m_bUserButton = button->m_bUserButton || (!m_pUserTool && CommandImage(button->m_nID) < 0);
    m_iSelImage = button->GetImage();
    m_bImage = button->m_bImage && (!menuMode || !OpenMfcMenuItemWithoutImage(button->m_nID));
    m_bText = menuMode || button->m_bTextBelow || button->m_bText;
    ButtonTemplate().Fallback(*this);
}

CMFCToolBarButtonCustomizeDialog::~CMFCToolBarButtonCustomizeDialog() {
    m_wndButtonList.RemoveButtons();
    while (!m_Buttons.IsEmpty()) delete m_Buttons.RemoveHead();
}

void CMFCToolBarButtonCustomizeDialog::DoDataExchange(CDataExchange* exchange) {
    CDialog::DoDataExchange(exchange);
    auto bind = [&](int id, CWnd& window) {
        impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, id, &window);
    };
    bind(DefaultImage, m_wndDefautImageBtn);
    bind(UserImage, m_wndUserImageBtn);
    bind(DefaultArea, m_wndDefaultImageArea);
    bind(ButtonText, m_wndButtonText);
    bind(AddImage, m_wndAddImage);
    bind(ImageList, m_wndButtonList);
    bind(EditImage, m_wndEditImage);
    auto text = [&](int id, CString& value) {
        impl__DDX_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
            exchange, id, &value);
    };
    text(ButtonText, m_strButtonText);
    text(Description, m_strButtonDescr);
}

BOOL CMFCToolBarButtonCustomizeDialog::OnInitDialog() {
    CDialog::OnInitDialog();
    if (auto* main = AfxGetMainWnd(); main && (::GetWindowLongW(main->m_hWnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL))
        ::SetWindowLongW(m_hWnd, GWL_EXSTYLE, ::GetWindowLongW(m_hWnd, GWL_EXSTYLE) | WS_EX_LAYOUTRTL);
    if (m_pImages) {
        m_wndButtonList.SetImages(m_pImages);
        RebuildImageList();
        m_wndButtonList.SelectButton(m_iSelImage);
    } else if (m_iSelImage < 0) {
        ::EnableWindow(::GetDlgItem(m_hWnd, Image), FALSE);
        ::EnableWindow(::GetDlgItem(m_hWnd, ImageText), FALSE);
    }
    ::CheckDlgButton(m_hWnd, m_bUserButton && !m_pButton->m_bLocked ? UserImage : DefaultImage, BST_CHECKED);
    if (!m_bImage && !m_bText) impl__AfxThrowInvalidArgException__YAXXZ();
    ::CheckDlgButton(m_hWnd, m_bImage ? (m_bText ? ImageText : Image) : Text, BST_CHECKED);
    const CString& label = m_pButton->m_strText;
    const int tab = label.Find(L'\t');
    m_strButtonText = tab >= 0 ? label.Left(tab) : label;
    if (tab >= 0) m_strAccel = label.Mid(tab + 1);
    if (auto* frame = GetParentFrame()) frame->GetMessageString(m_pButton->m_nID, m_strButtonDescr);
    if (m_bMenuMode || m_pButton->m_bTextBelow) ::EnableWindow(::GetDlgItem(m_hWnd, Image), FALSE);
    const HWND area = m_wndDefaultImageArea.m_hWnd;
    ::GetClientRect(area, m_rectDefaultImage);
    ::MapWindowPoints(area, m_hWnd, reinterpret_cast<POINT*>(&m_rectDefaultImage), 2);
    auto size = impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A.GetImageSize();
    m_rectDefaultImage.right = m_rectDefaultImage.left + std::min<int>(16, size.cx);
    m_rectDefaultImage.bottom = m_rectDefaultImage.top + std::min<int>(16, size.cy);
    ::ShowWindow(area, SW_HIDE);
    EnableControls();
    UpdateData(FALSE);
    return TRUE;
}

void CMFCToolBarButtonCustomizeDialog::EnableControls() {
    const BOOL select = m_bImage && m_pImages && !m_pButton->m_bLocked;
    const BOOL edit = select && m_bUserButton && !ImageAccess::ReadOnly(m_pImages);
    ::EnableWindow(m_wndButtonText.m_hWnd, m_bText && (!m_bMenuMode || !m_pUserTool)
                                      && !impl__m_bDisableLabelsEdit_CMFCToolBar__2HA);
    ::EnableWindow(m_wndButtonList.m_hWnd, select && m_bUserButton);
    ::EnableWindow(m_wndAddImage.m_hWnd, edit);
    ::EnableWindow(m_wndEditImage.m_hWnd, edit && m_iSelImage >= 0);
    ::EnableWindow(m_wndUserImageBtn.m_hWnd, select);
    ::EnableWindow(m_wndDefautImageBtn.m_hWnd, m_pUserTool ||
                   (m_bImage && !m_pButton->m_bLocked && CommandImage(m_pButton->m_nID) >= 0));
    ::InvalidateRect(m_hWnd, m_rectDefaultImage, TRUE);
}

void CMFCToolBarButtonCustomizeDialog::RebuildImageList() {
    m_wndButtonList.RemoveButtons();
    while (!m_Buttons.IsEmpty()) delete m_Buttons.RemoveHead();
    if (!m_pImages) return;
    for (int i = m_iStartImage; i < m_pImages->GetCount(); ++i) {
        auto choice = std::make_unique<CMFCToolBarButton>();
        choice->SetImage(i);
        m_Buttons.AddTail(choice.get());
        m_wndButtonList.AddButton(choice.release());
    }
    if (m_wndButtonList.m_hWnd) ::InvalidateRect(m_wndButtonList.m_hWnd, nullptr, TRUE);
}

void CMFCToolBarButtonCustomizeDialog::OnImage() {
    m_bImage = TRUE;
    m_bText = FALSE;
    EnableControls();
}

void CMFCToolBarButtonCustomizeDialog::OnText() {
    m_bImage = FALSE;
    m_bText = TRUE;
    EnableControls();
}

void CMFCToolBarButtonCustomizeDialog::OnImageText() {
    m_bImage = m_bText = TRUE;
    EnableControls();
}

void CMFCToolBarButtonCustomizeDialog::OnDefaultImage() {
    m_iSelImage = m_pButton->GetImage();
    m_bUserButton = FALSE;
    ::CheckDlgButton(m_hWnd, UserImage, BST_UNCHECKED);
    EnableControls();
}

void CMFCToolBarButtonCustomizeDialog::OnUserImage() {
    m_iSelImage = -1;
    m_bUserButton = TRUE;
    ::CheckDlgButton(m_hWnd, DefaultImage, BST_UNCHECKED);
    EnableControls();
    m_wndButtonList.SelectButton(nullptr);
}

void CMFCToolBarButtonCustomizeDialog::OnImageList() {
    auto* button = m_wndButtonList.m_pSelButton;
    m_iSelImage = button ? button->GetImage() : -1;
    ::EnableWindow(m_wndEditImage.m_hWnd, m_iSelImage >= 0 && m_pImages && !ImageAccess::ReadOnly(m_pImages));
}

BOOL CMFCToolBarButtonCustomizeDialog::EditBitmap(CBitmap& bitmap, int image) {
    if (!m_pImages) impl__AfxThrowInvalidArgException__YAXXZ();
    auto size = m_pImages->GetImageSize();
    CClientDC client(&m_wndButtonList);
    if (size.cx <= 0 || size.cy <= 0 ||
        !bitmap.Attach(::CreateCompatibleBitmap(client.GetSafeHdc(), size.cx, size.cy))) {
        if (image < 0) impl__AfxMessageBox__YAHIII_Z(CannotCreateImage, 0, UINT_MAX);
        return FALSE;
    }
    CDC memory;
    if (!memory.Attach(::CreateCompatibleDC(client.GetSafeHdc()))) return FALSE;
    HDC dc = memory.GetSafeHdc();
    HGDIOBJ old = ::SelectObject(dc, bitmap.GetSafeHandle());
    RECT bounds{0, 0, size.cx, size.cy};
    BOOL ready = TRUE;
    if (image < 0) {
        ::FillRect(dc, &bounds, ::GetSysColorBrush(COLOR_BTNFACE));
    } else {
        const COLORREF background = RGB(192, 192, 192);
        ::SetBkColor(dc, background);
        ::ExtTextOutW(dc, 0, 0, ETO_OPAQUE, &bounds, nullptr, 0, nullptr);
        const COLORREF original = m_pImages->SetTransparentColor(background);
        tagAFXDrawState state{};
        ready = m_pImages->PrepareDrawImage(state);
        if (ready) {
            ready = m_pImages->Draw(&memory, 0, 0, image);
            m_pImages->EndDrawImage(state);
        }
        m_pImages->SetTransparentColor(original);
    }
    ::SelectObject(dc, old);
    BITMAP data{};
    ::GetObjectW(m_pImages->GetImageWell(), sizeof(data), &data);
    return ready && OpenMfcEditToolbarImage(this, bitmap, data.bmBitsPixel);
}

void CMFCToolBarButtonCustomizeDialog::OnAddImage() {
    CBitmap bitmap;
    if (!EditBitmap(bitmap, -1)) return;
    const int index = m_pImages->AddImage(static_cast<HBITMAP>(bitmap.GetSafeHandle()));
    if (index < 0) {
        impl__AfxMessageBox__YAHIII_Z(CannotCreateImage, 0, UINT_MAX);
        return;
    }
    RebuildImageList();
    m_wndButtonList.SelectButton(index);
}

void CMFCToolBarButtonCustomizeDialog::OnEditImage() {
    if (m_iSelImage < 0) impl__AfxThrowInvalidArgException__YAXXZ();
    CBitmap bitmap;
    if (!EditBitmap(bitmap, m_iSelImage)) return;
    impl__UpdateImage_CMFCToolBarImages__QEAAHHPEAUHBITMAP_____Z(
        m_pImages, m_iSelImage, static_cast<HBITMAP>(bitmap.GetSafeHandle()));
    ::InvalidateRect(m_wndButtonList.m_hWnd, nullptr, TRUE);
}

void CMFCToolBarButtonCustomizeDialog::OnOK() {
    if (!UpdateData(TRUE)) return;
    int image = m_bUserButton ? m_iSelImage : m_pUserTool ? 0 : CommandImage(m_pButton->m_nID);
    if (m_bImage && image < 0) {
        impl__AfxMessageBox__YAHIII_Z(ImageRequired, 0, 0);
        ::SetFocus(m_wndButtonList.m_hWnd);
        return;
    }
    if (m_bText && m_strButtonText.IsEmpty()) {
        impl__AfxMessageBox__YAHIII_Z(TextRequired, 0, 0);
        ::SetFocus(m_wndButtonText.m_hWnd);
        return;
    }
    if (!m_pButton->m_bTextBelow) m_pButton->m_bText = m_bText;
    if (m_bMenuMode)
        impl__EnableMenuItemImage_CCommandManager__QEAAXIHH_Z(
            impl__GetCmdMgr__YAPEAVCCommandManager__XZ(), m_pButton->m_nID, m_bImage, image);
    else m_pButton->m_bImage = m_bImage;
    m_pButton->m_bUserButton = m_bUserButton;
    m_pButton->SetImage(image);
    m_pButton->m_strText = m_strButtonText;
    if (!m_strAccel.IsEmpty()) {
        m_pButton->m_strText += L"\t";
        m_pButton->m_strText += m_strAccel;
    }
    CDialog::OnOK();
}

LRESULT CMFCToolBarButtonCustomizeDialog::OnDrawImages(WPARAM control, LPARAM draw) {
    if (control != ImageList) return FALSE;
    m_wndButtonList.DrawItem(reinterpret_cast<DRAWITEMSTRUCT*>(draw));
    return TRUE;
}

void CMFCToolBarButtonCustomizeDialog::OnPaint() {
    CPaintDC dc(this);
    if (m_pUserTool) {
        m_pUserTool->DrawToolIcon(&dc, m_rectDefaultImage);
    } else if (m_pButton->m_bLocked) {
        BOOL text = m_pButton->m_bText, image = m_pButton->m_bImage;
        m_pButton->m_bText = FALSE;
        m_pButton->m_bImage = TRUE;
        m_pButton->OnDraw(&dc, m_rectDefaultImage, nullptr, TRUE, FALSE, FALSE, FALSE, FALSE);
        m_pButton->m_bText = text;
        m_pButton->m_bImage = image;
    } else if (m_bImage) {
        int image = CommandImage(m_pButton->m_nID);
        auto& images = impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A;
        tagAFXDrawState state{};
        if (image >= 0 && images.PrepareDrawImage(state, m_rectDefaultImage.Size())) {
            images.Draw(&dc, m_rectDefaultImage.left, m_rectDefaultImage.top, image);
            images.EndDrawImage(state);
        }
    }
}

// SDK export adapters
// Symbol: ??0CMFCToolBarButtonCustomizeDialog@@QEAA@PEAVCMFCToolBarButton@@PEAVCMFCToolBarImages@@PEAVCWnd@@HH@Z
extern "C" CMFCToolBarButtonCustomizeDialog* MS_ABI impl___0CMFCToolBarButtonCustomizeDialog__QEAA_PEAVCMFCToolBarButton__PEAVCMFCToolBarImages__PEAVCWnd__HH_Z(
    CMFCToolBarButtonCustomizeDialog* self, CMFCToolBarButton* button, CMFCToolBarImages* images, CWnd* parent, int firstImage, BOOL menuMode) {
    return new (self) CMFCToolBarButtonCustomizeDialog(button, images, parent, firstImage, menuMode);
}
// Symbol: ??1CMFCToolBarButtonCustomizeDialog@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCToolBarButtonCustomizeDialog__UEAA_XZ(
    CMFCToolBarButtonCustomizeDialog* self) {
    self->CMFCToolBarButtonCustomizeDialog::~CMFCToolBarButtonCustomizeDialog();
}
// Symbol: ?DoDataExchange@CMFCToolBarButtonCustomizeDialog@@MEAAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DoDataExchange_CMFCToolBarButtonCustomizeDialog__MEAAXPEAVCDataExchange___Z(
    CMFCToolBarButtonCustomizeDialog* self, CDataExchange* exchange) {
    self->CMFCToolBarButtonCustomizeDialog::DoDataExchange(exchange);
}
// Symbol: ?OnInitDialog@CMFCToolBarButtonCustomizeDialog@@MEAAHXZ
extern "C" BOOL MS_ABI impl__OnInitDialog_CMFCToolBarButtonCustomizeDialog__MEAAHXZ(
    CMFCToolBarButtonCustomizeDialog* self) {
    return self->CMFCToolBarButtonCustomizeDialog::OnInitDialog();
}
// Symbol: ?EnableControls@CMFCToolBarButtonCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__EnableControls_CMFCToolBarButtonCustomizeDialog__IEAAXXZ(
    CMFCToolBarButtonCustomizeDialog* self) {
    self->CMFCToolBarButtonCustomizeDialog::EnableControls();
}
// Symbol: ?OnAddImage@CMFCToolBarButtonCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnAddImage_CMFCToolBarButtonCustomizeDialog__IEAAXXZ(
    CMFCToolBarButtonCustomizeDialog* self) {
    self->CMFCToolBarButtonCustomizeDialog::OnAddImage();
}
// Symbol: ?OnDefaultImage@CMFCToolBarButtonCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnDefaultImage_CMFCToolBarButtonCustomizeDialog__IEAAXXZ(
    CMFCToolBarButtonCustomizeDialog* self) {
    self->CMFCToolBarButtonCustomizeDialog::OnDefaultImage();
}
// Symbol: ?OnEditImage@CMFCToolBarButtonCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditImage_CMFCToolBarButtonCustomizeDialog__IEAAXXZ(
    CMFCToolBarButtonCustomizeDialog* self) {
    self->CMFCToolBarButtonCustomizeDialog::OnEditImage();
}
// Symbol: ?OnImage@CMFCToolBarButtonCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnImage_CMFCToolBarButtonCustomizeDialog__IEAAXXZ(
    CMFCToolBarButtonCustomizeDialog* self) {
    self->CMFCToolBarButtonCustomizeDialog::OnImage();
}
// Symbol: ?OnImageList@CMFCToolBarButtonCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnImageList_CMFCToolBarButtonCustomizeDialog__IEAAXXZ(
    CMFCToolBarButtonCustomizeDialog* self) {
    self->CMFCToolBarButtonCustomizeDialog::OnImageList();
}
// Symbol: ?OnImageText@CMFCToolBarButtonCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnImageText_CMFCToolBarButtonCustomizeDialog__IEAAXXZ(
    CMFCToolBarButtonCustomizeDialog* self) {
    self->CMFCToolBarButtonCustomizeDialog::OnImageText();
}
// Symbol: ?OnOK@CMFCToolBarButtonCustomizeDialog@@MEAAXXZ
extern "C" void MS_ABI impl__OnOK_CMFCToolBarButtonCustomizeDialog__MEAAXXZ(
    CMFCToolBarButtonCustomizeDialog* self) {
    self->CMFCToolBarButtonCustomizeDialog::OnOK();
}
// Symbol: ?OnPaint@CMFCToolBarButtonCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCToolBarButtonCustomizeDialog__IEAAXXZ(
    CMFCToolBarButtonCustomizeDialog* self) {
    self->CMFCToolBarButtonCustomizeDialog::OnPaint();
}
// Symbol: ?OnText@CMFCToolBarButtonCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnText_CMFCToolBarButtonCustomizeDialog__IEAAXXZ(
    CMFCToolBarButtonCustomizeDialog* self) {
    self->CMFCToolBarButtonCustomizeDialog::OnText();
}
// Symbol: ?OnUserImage@CMFCToolBarButtonCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnUserImage_CMFCToolBarButtonCustomizeDialog__IEAAXXZ(
    CMFCToolBarButtonCustomizeDialog* self) {
    self->CMFCToolBarButtonCustomizeDialog::OnUserImage();
}
// Symbol: ?RebuildImageList@CMFCToolBarButtonCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__RebuildImageList_CMFCToolBarButtonCustomizeDialog__IEAAXXZ(
    CMFCToolBarButtonCustomizeDialog* self) {
    self->CMFCToolBarButtonCustomizeDialog::RebuildImageList();
}
