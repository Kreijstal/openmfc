// Manage the six independent image wells used for checked and unchecked states.
#define OPENMFC_APPCORE_IMPL
#include "CMFCButtonSupport.h"

extern "C" HINSTANCE MS_ABI impl__AfxGetResourceHandle__YAPEAUHINSTANCE____XZ();
extern "C" BOOL MS_ABI impl__MapBmpTo3dColors_CMFCToolBarImages__KAHAEAPEAUHBITMAP____HKK_Z(
    HBITMAP*, BOOL, COLORREF, COLORREF);

namespace openmfc::detail::button {

void Refresh(const CMFCButton& button) {
    if (HWND hwnd = button.GetSafeHwnd()) ::InvalidateRect(hwnd, nullptr, FALSE);
}

CString Caption(const CMFCButton& button) {
    CString text;
    if (HWND hwnd = button.GetSafeHwnd()) {
        const int length = ::GetWindowTextLengthW(hwnd);
        text.ReleaseBuffer(::GetWindowTextW(hwnd, text.GetBuffer(length), length + 1));
    }
    return text;
}

void DestroyToolTip(CMFCButton& button) {
    if (CToolTipCtrl* tip = button.m_pToolTip) {
        button.m_pToolTip = nullptr;
        if (HWND hwnd = tip->GetSafeHwnd()) ::DestroyWindow(hwnd);
        delete tip;
    }
}

void SetBitmaps(CMFCButton& button, HBITMAP image, BOOL destroy, HBITMAP hot,
                BOOL mapColors, BOOL checked, HBITMAP disabled) {
    button.ClearImages(checked);
    HBITMAP handles[] = {image, hot, disabled};
    for (int i = 0; i < 3; ++i) {
        BITMAP bitmap{};
        if (!handles[i] || !::GetObjectW(handles[i], sizeof(bitmap), &bitmap)) continue;
        auto& well = button.m_images[(checked ? 3 : 0) + i];
        if (!i) button.m_sizeImage = CSize(bitmap.bmWidth, bitmap.bmHeight);
        well.SetImageSize({bitmap.bmWidth, bitmap.bmHeight});
        // Mapping can replace and delete the supplied handle. Keep callers'
        // handles intact even when they share one image across several states.
        HBITMAP copy = nullptr;
        if (mapColors && bitmap.bmBitsPixel < 32) {
            copy = static_cast<HBITMAP>(::CopyImage(handles[i], IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION));
            if (copy) impl__MapBmpTo3dColors_CMFCToolBarImages__KAHAEAPEAUHBITMAP____HKK_Z(
                &copy, FALSE, CLR_INVALID, CLR_INVALID);
        }
        well.AddImage(copy ? copy : handles[i], TRUE);
        if (copy) ::DeleteObject(copy);
    }
    if (destroy) {
        if (image) ::DeleteObject(image);
        if (hot && hot != image) ::DeleteObject(hot);
        if (disabled && disabled != image && disabled != hot) ::DeleteObject(disabled);
    }
    Refresh(button);
}

void SetIcons(CMFCButton& button, HICON image, BOOL destroy, HICON hot,
              BOOL checked, HICON disabled, BOOL alphaBlend) {
    button.ClearImages(checked);
    HICON handles[] = {image, hot, disabled};
    for (int i = 0; i < 3; ++i) {
        ICONINFO icon{};
        if (!handles[i] || !::GetIconInfo(handles[i], &icon)) continue;
        BITMAP bitmap{};
        if (::GetObjectW(icon.hbmColor ? icon.hbmColor : icon.hbmMask, sizeof(bitmap), &bitmap)) {
            if (!icon.hbmColor) bitmap.bmHeight /= 2;
            auto& well = button.m_images[(checked ? 3 : 0) + i];
            if (!i) button.m_sizeImage = CSize(bitmap.bmWidth, bitmap.bmHeight);
            well.SetImageSize({bitmap.bmWidth, bitmap.bmHeight});
            well.AddIcon(handles[i], alphaBlend);
        }
        if (icon.hbmColor) ::DeleteObject(icon.hbmColor);
        if (icon.hbmMask) ::DeleteObject(icon.hbmMask);
    }
    if (destroy) {
        if (image) ::DestroyIcon(image);
        if (hot && hot != image) ::DestroyIcon(hot);
        if (disabled && disabled != image && disabled != hot) ::DestroyIcon(disabled);
    }
    Refresh(button);
}

void SetResources(CMFCButton& button, UINT image, UINT hot, BOOL checked, UINT disabled) {
    const auto module = impl__AfxGetResourceHandle__YAPEAUHINSTANCE____XZ();
    auto load = [module](UINT id) {
        return id ? static_cast<HBITMAP>(::LoadImageW(module, MAKEINTRESOURCEW(id), IMAGE_BITMAP,
                                                      0, 0, LR_CREATEDIBSECTION)) : nullptr;
    };
    if (HBITMAP normal = load(image)) {
        SetBitmaps(button, normal, TRUE, load(hot), TRUE, checked, load(disabled));
    } else {
        auto icon = [module](UINT id) {
            return id ? static_cast<HICON>(::LoadImageW(module, MAKEINTRESOURCEW(id), IMAGE_ICON, 0, 0, 0)) : nullptr;
        };
        SetIcons(button, icon(image), TRUE, icon(hot), checked, icon(disabled), TRUE);
    }
}

} // namespace openmfc::detail::button
