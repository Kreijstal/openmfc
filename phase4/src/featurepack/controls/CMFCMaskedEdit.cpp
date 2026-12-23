// CMFCMaskedEdit: an edit control that checks what is typed against a mask.
//
// The input template shows '_' for each position the user can fill in (a slot) and
// literal characters elsewhere. The mask has the kind of character for every slot.
// Adjacent slots form a group. Without a mask only the list of valid characters counts.

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <algorithm>
#include <climits>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <memory>
#include <new>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

extern "C" int   MS_ABI impl__GetWindowTextW_CWnd__QEBAHPEA_WH_Z(const CWnd* pThis, wchar_t* lpszStringBuf, int nMaxCount);
extern "C" void  MS_ABI impl__AfxThrowOleException__YAXJ_Z(LONG sc);
extern "C" void  MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" int   MS_ABI impl__UTF8ToString_CMFCControlContainer__SAHPEBDAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(const char* pszUTF8, CString* pStrResult, int cbUTF8);
extern "C" void* MS_ABI impl___0CTagManager__QEAA_PEB_W_Z(void* pThis, const wchar_t* lpszBuffer);
extern "C" void  MS_ABI impl___1CTagManager__UEAA_XZ(void* pThis);
extern "C" int   MS_ABI impl__ExcludeTag_CTagManager__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(void* pThis, const wchar_t* lpszTag, CString* pStrValue, int bIsCharsList);
extern "C" int   MS_ABI impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(void* pTagManager, const wchar_t* lpszTag, int* pValue);
extern "C" int   MS_ABI impl__IsMaskedChar_CMFCMaskedEdit__MEBAH_W0_Z(const void* pThis, wchar_t chChar, wchar_t chMaskChar);

namespace {

constexpr wchar_t kSlot = L'_';

// Positions [begin, end) of adjacent slots.
struct Group {
    int begin = -1;
    int end = 0;
    bool Exists() const { return begin >= 0; }
    bool Contains(int first, int last) const { return first >= begin && last <= end; }
};

// Sets a member for as long as a function runs.
class FlagScope {
public:
    explicit FlagScope(BOOL& flag) : flag_(flag), previous_(flag) { flag = TRUE; }
    ~FlagScope() { flag_ = previous_; }
    FlagScope(const FlagScope&) = delete;
    FlagScope& operator=(const FlagScope&) = delete;

private:
    BOOL& flag_;
    BOOL previous_;
};

void Beep() { ::MessageBeep(static_cast<UINT>(-1)); }
bool KeyIsDown(int key) { return ::GetKeyState(key) < 0; }

// The members follow the public class declaration.
class MaskedEdit : public CEdit {
public:
    void EnableMask(const wchar_t* mask, const wchar_t* inputTemplate, wchar_t placeholder, const wchar_t* valid) {
        if (!mask || !inputTemplate) impl__AfxThrowInvalidArgException__YAXXZ();
        m_mask = mask;
        m_template = inputTemplate;
        m_placeholder = placeholder;
        m_text = m_template;
        SetValidChars(valid);
    }

    void DisableMask() {
        m_mask.Empty();
        m_template.Empty();
    }

    void SetValidChars(const wchar_t* valid) { m_valid = valid ? valid : L""; }

    bool HasMask() const { return !m_mask.IsEmpty(); }

    BOOL CheckChar(wchar_t value, int position) const {
        if (!HasMask()) return IsValid(value);
        return IsSlot(position) && MatchesMask(value, position) && IsValid(value);
    }

    // Takes the text over if all of it fits. With literals the text has the form of the
    // template, otherwise it only has the characters for the slots. A short text is filled up.
    BOOL SetValue(const wchar_t* source, BOOL withLiterals) {
        if (!source) impl__AfxThrowInvalidArgException__YAXXZ();
        const CString text(source);     // may be the buffer of m_text
        const int length = text.GetLength();
        if (!HasMask()) {
            for (int i = 0; i < length; ++i)
                if (!IsValid(text[i])) return FALSE;
            m_text = text;
            return TRUE;
        }

        const int size = m_template.GetLength();
        int slots = size;
        if (!withLiterals) slots = static_cast<int>(std::count(m_template.GetString(), m_template.GetString() + size, kSlot));
        if (length > slots) return FALSE;

        // Only the slots at the same index count here, also for a text without literals.
        for (int i = 0; i < length; ++i)
            if (IsSlot(i) && text[i] != m_placeholder && !IsValid(text[i])) return FALSE;

        CString result;
        for (int i = 0; i < size; ++i) result += IsSlot(i) ? m_placeholder : m_template[i];
        int target = 0;
        for (int i = 0; i < length; ++i, ++target) {
            if (!withLiterals)
                while (!IsSlot(target)) ++target;
            if (!IsSlot(target)) {
                if (text[i] != m_template[target]) return FALSE;
            } else {
                if (text[i] != m_placeholder && !MatchesMask(text[i], target)) return FALSE;
                result.SetAt(target, text[i]);
            }
        }
        m_text = result;
        return TRUE;
    }

    CString MaskedValue(BOOL withPlaceholders) const {
        if (!HasMask()) return m_text;
        CString result;
        for (int i = 0; i < m_template.GetLength(); ++i)
            if (IsSlot(i) && (withPlaceholders || At(m_text, i) != m_placeholder)) result += At(m_text, i);
        return result;
    }

    // The group at a position. The position after a group belongs to it. From a literal the
    // search goes on in the given direction.
    Group GroupAt(int position, BOOL forward) const {
        if (!HasMask()) return {0, m_text.GetLength()};
        const int size = m_template.GetLength();
        if (position < 0 || position > size + (forward ? 0 : 1)) impl__AfxThrowOleException__YAXJ_Z(E_INVALIDARG);
        int slot = position;
        if (forward) {
            if (slot > 0 && IsSlot(slot - 1)) --slot;
            while (slot < size && !IsSlot(slot)) ++slot;
            if (slot == size) return {};
        } else {
            slot = std::min(slot, size);
            while (slot >= 0 && !IsSlot(slot)) --slot;
            if (slot < 0) return {};
        }
        Group group{slot, slot + 1};
        while (group.begin > 0 && IsSlot(group.begin - 1)) --group.begin;
        while (IsSlot(group.end)) ++group.end;
        return group;
    }

    // Reads the text back after the control itself changed it.
    BOOL DoUpdate(BOOL restore, int begin, int end) {
        if (m_pasting) return FALSE;
        const FlagScope pasting(m_pasting);
        if (SetValue(WindowText(), TRUE)) return TRUE;
        if (restore) {
            SetText(m_text);
            SetSel(begin, end);
        }
        Beep();
        return FALSE;
    }

    void OnPrintableChar(UINT key) {
        wchar_t value = static_cast<wchar_t>(key);
        const LONG_PTR style = ::GetWindowLongPtrW(m_hWnd, GWL_STYLE);
        if (style & ES_UPPERCASE) value = static_cast<wchar_t>(std::towupper(value));
        else if (style & ES_LOWERCASE) value = static_cast<wchar_t>(std::towlower(value));
        int begin, end;
        GetSel(begin, end);
        if (!HasMask()) {
            if (!CheckChar(value, begin)) return Beep();
            DefaultAndUpdate();
            return;
        }
        Group group = GroupAt(begin, TRUE);
        if (!group.Contains(begin, end)) return Refuse(group);

        if (begin != end) {
            if (!CheckChar(value, begin)) return Beep();
            const int runEnd = RunEnd(begin, group);
            if (end > runEnd) return Refuse({begin, runEnd});
            CString text;
            text += value;
            text += Shifted(end, runEnd, end - begin - 1);
            Replace(begin, text);
            SetSel(begin, begin);
            SetSel(begin + 1, begin + 1);
            return;
        }

        if (begin == group.end) {
            group = GroupAfter(group);
            if (!group.Exists()) return Beep();
            begin = group.begin;
            SetSel(begin, begin);
        }
        if (!CheckChar(value, begin)) return Beep();
        CString text;
        text += value;
        Replace(begin, text);
        ++begin;
        SetSel(begin, begin);
        if (begin == group.end) {
            const Group next = GroupAfter(group);
            if (next.Exists()) SetSel(next.begin, next.begin);
        }
    }

    void OnBackspace() {
        int begin, end;
        if (!HasMask()) return DefaultAndUpdate();
        GetSel(begin, end);
        const Group group = GroupAt(begin, TRUE);
        if (!group.Contains(begin, end)) return Refuse(group);
        if (begin != end) return Remove(begin, end, group);
        if (begin > group.begin) return RemoveOne(begin - 1, group);
        const Group previous = GroupBefore(group);
        if (!previous.Exists()) return Beep();
        SetSel(previous.end, previous.end);
    }

    void OnDelete() {
        int begin, end;
        if (!HasMask()) return DefaultAndUpdate();
        GetSel(begin, end);
        const Group group = GroupAt(begin, TRUE);
        if (!group.Contains(begin, end)) return Refuse(group);
        if (begin != end) return Remove(begin, end, group);
        if (begin == group.end) return Beep();
        RemoveOne(begin, group);
    }

    void OnChar(UINT key) {
        if (std::iswprint(static_cast<wint_t>(key)) && !KeyIsDown(VK_CONTROL)) return OnPrintableChar(key);
        // With a mask OnKeyDown has done the work for Backspace.
        if (key == VK_BACK && HasMask()) return;
        DefaultAndUpdate();
    }

    void OnKeyDown(UINT key) {
        const bool shift = KeyIsDown(VK_SHIFT), control = KeyIsDown(VK_CONTROL);
        if (HasMask() && m_template.Find(kSlot) < 0) return Beep();     // nothing to edit
        switch (key) {
        case VK_HOME:
        case VK_END:
            return MoveToEdge(key == VK_HOME);
        case VK_LEFT:
        case VK_UP:
            return shift ? ExtendLeft() : control ? SelectPrevious() : MoveLeft();
        case VK_RIGHT:
        case VK_DOWN:
            return shift ? ExtendRight() : control ? SelectNext() : MoveRight();
        case VK_BACK:
            return OnBackspace();
        case VK_DELETE:
            if (!shift) return OnDelete();
            break;
        case VK_INSERT:
            // The control must not start to overwrite.
            if (HasMask() && !shift && !control) return;
            break;
        }
        Default();
    }

    void OnLButtonUp() {
        if (m_selectByGroup) {
            int begin, end;
            GetSel(begin, end);
            Group group = GroupAt(begin, TRUE);
            if (!group.Exists()) group = GroupAt(begin, FALSE);
            const int first = std::min(std::max(begin, group.begin), group.end);
            const int last = std::min(std::max(end, group.begin), group.end);
            if (first != begin || last != end) SetSel(first, last);
        }
        Default();
    }

    void OnSetFocus() {
        if (!m_selectByGroup) return SetSel(0, -1);
        const Group group = GroupAt(0, TRUE);
        SetSel(group.begin, group.end);
    }

    BOOL OnUpdate() {
        const CString text = WindowText();
        if (m_pasting || text == m_text) return FALSE;
        const bool accepted = SetValue(text, TRUE) != FALSE;
        SetText(m_text);
        if (accepted) OnSetFocus();
        else Beep();
        return FALSE;
    }

    void OnRemove() {
        int begin, end;
        GetSel(begin, end);
        const FlagScope pasting(m_pasting);
        Default();
        if (!SetValue(WindowText(), TRUE)) Beep();
        ShowText(begin);
    }

    void OnPaste() {
        int begin, end;
        GetSel(begin, end);
        const FlagScope pasting(m_pasting);
        Default();
        int unused, caret;
        GetSel(unused, caret);
        const CString pasted = WindowText().Mid(begin, std::max(caret - begin, 0));

        // The pasted text takes the place of as many characters of the old value, whatever
        // was selected. Without a mask it is inserted.
        const bool withLiterals = !HasMask() || !m_setMaskedOnly;
        const CString old = withLiterals ? m_text : MaskedValue(TRUE);
        int position = begin;
        if (!withLiterals) position = static_cast<int>(std::count(m_template.GetString(), m_template.GetString() + std::min(begin, m_template.GetLength()), kSlot));
        CString text = old.Left(position) + pasted;
        text += old.Mid(HasMask() ? position + pasted.GetLength() : position);
        if (!SetValue(text, withLiterals)) Beep();
        ShowText(begin);
    }

    int OnSetText(const wchar_t* text) {
        if (m_pasting || m_settingText || !text) return static_cast<int>(Default());
        const CString requested(text);
        if (!SetValue(requested, !m_setMaskedOnly)) return FALSE;
        const FlagScope setting(m_settingText);
        if (m_text == requested) return static_cast<int>(Default());
        return ::SetWindowTextW(m_hWnd, m_text);
    }

    // Returns bytes, as documented for GetWindowText.
    int OnGetText(int capacity, wchar_t* buffer) {
        if (m_pasting) return static_cast<int>(Default());
        if (!buffer || capacity <= 0) return 0;
        const CString text = VisibleText();
        const int length = text.GetLength();
        // The terminator is left out if there is no room for it.
        std::wmemcpy(buffer, text.GetString(), std::min(capacity, length + 1));
        return std::min(capacity, length) * static_cast<int>(sizeof(wchar_t));
    }

    UINT OnGetTextLength() {
        return m_pasting ? static_cast<UINT>(Default()) : static_cast<UINT>(VisibleText().GetLength());
    }

    int OnCreate() {
        if (Default() == -1) return -1;
        SetText(m_text);
        return 0;
    }

    void ReadProperties(void* properties) {
        CString mask, inputTemplate, value;
        ReadTag(properties, L"MFCMaskedEdit_Mask", mask);
        const bool hasTemplate = ReadTag(properties, L"MFCMaskedEdit_InputTemplate", inputTemplate);
        if (mask.IsEmpty() || (hasTemplate && inputTemplate.GetLength() != mask.GetLength())) {
            DisableMask();
        } else {
            wchar_t placeholder = kSlot;
            // A single character is ignored, as in MFC.
            if (ReadTag(properties, L"MFCMaskedEdit_DefaultChar", value) && value.GetLength() > 1) placeholder = value[0];
            EnableMask(mask, inputTemplate, placeholder, nullptr);
        }
        if (ReadTag(properties, L"MFCMaskedEdit_ValidChars", value)) SetValidChars(value);
        int enable;
        if (impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(properties, L"MFCMaskedEdit_SelectByGroup", &enable))
            m_selectByGroup = enable;
    }

    void SetText(const wchar_t* text) {
        if (!m_hWnd) impl__AfxThrowInvalidArgException__YAXXZ();
        ::SetWindowTextW(m_hWnd, text);
    }

    // What the control answers. While m_pasting is set that is the text it shows.
    // CWnd::GetWindowText expects a number of characters from WM_GETTEXT and does not work here.
    CString WindowText() const {
        CString text;
        if (!m_hWnd) return text;
        const int length = ::GetWindowTextLengthW(m_hWnd);
        wchar_t* const buffer = text.GetBuffer(length + 1);
        *buffer = 0;
        ::GetWindowTextW(m_hWnd, buffer, length + 1);
        text.ReleaseBuffer();
        return text;
    }

private:
    static wchar_t At(const CString& text, int position) {
        if (position < 0 || position > text.GetLength()) impl__AfxThrowOleException__YAXJ_Z(E_INVALIDARG);
        return text.GetString()[position];
    }

    // Values with significant blanks are quoted.
    static bool ReadTag(void* properties, const wchar_t* tag, CString& value) {
        const bool found = impl__ExcludeTag_CTagManager__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
            properties, tag, &value, FALSE) != FALSE;
        value.Trim();
        if (value.GetLength() > 1 && value[0] == L'"') value = value.Mid(1, value.GetLength() - 2);
        return found;
    }

    bool IsSlot(int position) const { return At(m_template, position) == kSlot; }
    bool IsValid(wchar_t value) const { return m_valid.IsEmpty() || std::wcschr(m_valid.GetString(), value); }
    bool MatchesMask(wchar_t value, int position) const {
        return openmfc::detail::Virtual<91>(impl__IsMaskedChar_CMFCMaskedEdit__MEBAH_W0_Z)(this, value, At(m_mask, position)) != FALSE;
    }

    Group GroupAfter(const Group& group) const {
        const int next = group.end + 1;
        return !HasMask() || next > m_template.GetLength() ? Group{} : GroupAt(next, TRUE);
    }
    Group GroupBefore(const Group& group) const {
        return !HasMask() || group.begin <= 0 ? Group{} : GroupAt(group.begin - 1, FALSE);
    }

    // Characters move only between slots with the same mask character.
    int RunEnd(int position, const Group& group) const {
        int end = position + 1;
        while (end < group.end && At(m_mask, end) == At(m_mask, position)) ++end;
        return end;
    }

    CString Shifted(int from, int runEnd, int fill) const {
        CString text = m_text.Mid(from, runEnd - from);
        while (fill-- > 0) text += m_placeholder;
        return text;
    }

    void Replace(int begin, const CString& text) {
        SetSel(begin, begin + text.GetLength());
        ReplaceSel(text, TRUE);
        for (int i = 0; i < text.GetLength(); ++i) m_text.SetAt(begin + i, text[i]);
    }

    void Remove(int begin, int end, const Group& group) {
        const int runEnd = RunEnd(begin, group);
        if (end > runEnd) return Refuse({begin, runEnd});
        Replace(begin, Shifted(end, runEnd, end - begin));
        SetSel(begin, begin);
    }

    void RemoveOne(int position, const Group& group) {
        // As many characters as follow the run have to fit their own slots.
        const int count = group.end - RunEnd(position, group);
        for (int i = position; i < position + count; ++i)
            if (At(m_text, i) != m_placeholder && !MatchesMask(At(m_text, i), i)) return Beep();
        Remove(position, position + 1, group);
    }

    void Refuse(const Group& select) {
        SetSel(select.begin, select.end);
        Beep();
    }

    void DefaultAndUpdate() {
        int begin, end;
        GetSel(begin, end);
        Default();
        DoUpdate(TRUE, begin, end);
    }

    // After the control changed its text: shows the value again.
    void ShowText(int position) {
        SetText(m_text);
        if (m_selectByGroup) position = GroupAt(position, TRUE).begin;
        SetSel(position, position);
    }

    void MoveToEdge(bool home) {
        int begin, end;
        GetSel(begin, end);
        Group group = GroupAt(home ? begin : end, !home);
        if (!group.Exists()) group = GroupAt(home ? begin : end, home);
        const int position = home ? group.begin : group.end;
        SetSel(position, position);
    }

    void MoveLeft() {
        int begin, end;
        GetSel(begin, end);
        const Group group = GroupAt(begin, FALSE);
        int position;
        if (!group.Exists()) position = GroupAt(begin, TRUE).begin;
        else if (begin > group.end) position = group.end;
        else if (begin > group.begin) position = begin - 1;
        else if (begin != end) position = begin;
        else {
            const Group previous = GroupBefore(group);
            if (!previous.Exists()) return Beep();
            position = previous.end;
        }
        SetSel(position, position);
    }

    void MoveRight() {
        int begin, end;
        GetSel(begin, end);
        const Group group = GroupAt(end, TRUE);
        int position;
        if (!group.Exists()) position = GroupAt(end, FALSE).end;
        else if (end < group.begin) position = group.begin;
        else if (end < group.end) position = end + 1;
        else if (begin != end) position = end;
        else {
            const Group next = GroupAfter(group);
            if (!next.Exists()) return Beep();
            position = next.begin;
        }
        SetSel(position, position);
    }

    void ExtendLeft() {
        int begin, end;
        GetSel(begin, end);
        int position = begin - 1;
        if (m_selectByGroup) {
            const Group group = GroupAt(begin, FALSE);
            if (!group.Exists()) position = GroupAt(begin, TRUE).begin;
            else position = std::max(group.begin, std::min(group.end, position));
        }
        SetSel(position, end);
    }

    void ExtendRight() {
        int begin, end;
        GetSel(begin, end);
        int position = end + 1;
        if (m_selectByGroup) {
            const Group group = GroupAt(end, TRUE);
            if (!group.Exists()) position = GroupAt(end, FALSE).end;
            else position = std::max(group.begin, std::min(group.end, position));
        }
        SetSel(begin, position);
    }

    // Next to an edge of the text there may be no other group, then the same one is selected.
    void SelectPrevious() {
        int begin, end;
        GetSel(begin, end);
        Select(begin > 1 ? GroupAt(begin - 1, FALSE) : GroupAt(begin, TRUE), begin, end);
    }

    void SelectNext() {
        int begin, end;
        GetSel(begin, end);
        Select(end < m_text.GetLength() - 1 ? GroupAt(end + 1, TRUE) : GroupAt(end, FALSE), begin, end);
    }

    void Select(const Group& group, int begin, int end) {
        if (!group.Exists() || (group.begin == begin && group.end == end)) return Beep();
        SetSel(group.begin, group.end);
    }

    CString VisibleText() const { return m_getMaskedOnly ? MaskedValue(TRUE) : m_text; }

    CString m_text;                 // m_str of the public class
    CString m_mask;
    CString m_template;
    wchar_t m_placeholder = 0;
    CString m_valid;
    BOOL m_getMaskedOnly = TRUE;
    BOOL m_setMaskedOnly = FALSE;
    BOOL m_selectByGroup = TRUE;
    BOOL m_keyInProgress = FALSE;
    BOOL m_pasting = FALSE;
    BOOL m_settingText = FALSE;
};
static_assert(sizeof(MaskedEdit) == 0x128, "size of the public class");

MaskedEdit* Self(void* object) { return static_cast<MaskedEdit*>(object); }
const MaskedEdit* Self(const void* object) { return static_cast<const MaskedEdit*>(object); }

}  // namespace

// Symbol: ??0CMFCMaskedEdit@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCMaskedEdit__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCMaskedEdit);
    return new (pThis) MaskedEdit;
}

// Symbol: ??1CMFCMaskedEdit@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCMaskedEdit__UEAA_XZ(void* pThis) {
    Self(pThis)->MaskedEdit::~MaskedEdit();
}

// Symbol: ?EnableMask@CMFCMaskedEdit@@QEAAXPEB_W0_W0@Z
extern "C" void MS_ABI impl__EnableMask_CMFCMaskedEdit__QEAAXPEB_W0_W0_Z(void* pThis, const wchar_t* lpszMask, const wchar_t* lpszInputTemplate, wchar_t chMaskInputTemplate, const wchar_t* lpszValid) {
    Self(pThis)->EnableMask(lpszMask, lpszInputTemplate, chMaskInputTemplate, lpszValid);
}

// Symbol: ?DisableMask@CMFCMaskedEdit@@QEAAXXZ
extern "C" void MS_ABI impl__DisableMask_CMFCMaskedEdit__QEAAXXZ(void* pThis) {
    Self(pThis)->DisableMask();
}

// Symbol: ?SetValidChars@CMFCMaskedEdit@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetValidChars_CMFCMaskedEdit__QEAAXPEB_W_Z(void* pThis, const wchar_t* lpszValid) {
    Self(pThis)->SetValidChars(lpszValid);
}

// Symbol: ?IsMaskedChar@CMFCMaskedEdit@@MEBAH_W0@Z
extern "C" int MS_ABI impl__IsMaskedChar_CMFCMaskedEdit__MEBAH_W0_Z(const void* pThis, wchar_t chChar, wchar_t chMaskChar) {
    switch (chMaskChar) {
    case L'D': return std::iswdigit(chChar) != 0;
    case L'd': return std::iswdigit(chChar) || std::iswspace(chChar);
    case L'+': return chChar == L'+' || chChar == L'-' || std::iswspace(chChar);
    case L'C': return std::iswalpha(chChar) != 0;
    case L'c': return std::iswalpha(chChar) || std::iswspace(chChar);
    case L'A': return std::iswalnum(chChar) != 0;
    case L'a': return std::iswalnum(chChar) || std::iswspace(chChar);
    case L'*': return std::iswprint(chChar) != 0;
    }
    return FALSE;
}

// Symbol: ?CheckChar@CMFCMaskedEdit@@AEAAH_WH@Z
extern "C" int MS_ABI impl__CheckChar_CMFCMaskedEdit__AEAAH_WH_Z(void* pThis, wchar_t chChar, int nPos) {
    return Self(pThis)->CheckChar(chChar, nPos);
}

// Symbol: ?SetValue@CMFCMaskedEdit@@IEAAHPEB_WH@Z
extern "C" int MS_ABI impl__SetValue_CMFCMaskedEdit__IEAAHPEB_WH_Z(void* pThis, const wchar_t* lpszString, int bWithDelimiters) {
    return Self(pThis)->SetValue(lpszString, bWithDelimiters);
}

// Symbol: ?GetMaskedValue@CMFCMaskedEdit@@IEBA?BV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" CString* MS_ABI impl__GetMaskedValue_CMFCMaskedEdit__IEBA_BV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(const void* pThis, CString* pResult, int bWithSpaces) {
    return new (pResult) CString(Self(pThis)->MaskedValue(bWithSpaces));
}

// Symbol: ?SetWindowTextW@CMFCMaskedEdit@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetWindowTextW_CMFCMaskedEdit__QEAAXPEB_W_Z(void* pThis, const wchar_t* lpszString) {
    Self(pThis)->SetText(lpszString);
}

// Symbol: ?GetWindowTextW@CMFCMaskedEdit@@QEBAHPEA_WH@Z
extern "C" int MS_ABI impl__GetWindowTextW_CMFCMaskedEdit__QEBAHPEA_WH_Z(const void* pThis, wchar_t* lpszStringBuf, int nMaxCount) {
    return impl__GetWindowTextW_CWnd__QEBAHPEA_WH_Z(Self(pThis), lpszStringBuf, nMaxCount);
}

// Symbol: ?GetWindowTextW@CMFCMaskedEdit@@QEBAXAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__GetWindowTextW_CMFCMaskedEdit__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(const void* pThis, CString* rString) {
    if (rString) *rString = Self(pThis)->WindowText();
}

// Symbol: ?OnCreate@CMFCMaskedEdit@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCMaskedEdit__IEAAHPEAUtagCREATESTRUCTW___Z(void* pThis, CREATESTRUCTW* lpCreateStruct) {
    return Self(pThis)->OnCreate();
}

// Symbol: ?GetGroupBounds@CMFCMaskedEdit@@AEAAXAEAH0HH@Z
extern "C" void MS_ABI impl__GetGroupBounds_CMFCMaskedEdit__AEAAXAEAH0HH_Z(void* pThis, int* pnBegin, int* pnEnd, int nStartPos, int bForward) {
    const Group group = Self(pThis)->GroupAt(nStartPos, bForward);
    *pnBegin = group.begin;
    *pnEnd = group.end;
}

// Symbol: ?DoUpdate@CMFCMaskedEdit@@AEAAHHHH@Z
extern "C" int MS_ABI impl__DoUpdate_CMFCMaskedEdit__AEAAHHHH_Z(void* pThis, int bRestoreLastGood, int nBeginOld, int nEndOld) {
    return Self(pThis)->DoUpdate(bRestoreLastGood, nBeginOld, nEndOld);
}

// Symbol: ?OnChar@CMFCMaskedEdit@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnChar_CMFCMaskedEdit__IEAAXIII_Z(void* pThis, unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags) {
    Self(pThis)->OnChar(nChar);
}

// Symbol: ?OnCharPrintchar@CMFCMaskedEdit@@AEAAXIII@Z
extern "C" void MS_ABI impl__OnCharPrintchar_CMFCMaskedEdit__AEAAXIII_Z(void* pThis, unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags) {
    Self(pThis)->OnPrintableChar(nChar);
}

// Symbol: ?OnCharBackspace@CMFCMaskedEdit@@AEAAXIII@Z
extern "C" void MS_ABI impl__OnCharBackspace_CMFCMaskedEdit__AEAAXIII_Z(void* pThis, unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags) {
    Self(pThis)->OnBackspace();
}

// Symbol: ?OnCharDelete@CMFCMaskedEdit@@AEAAXIII@Z
extern "C" void MS_ABI impl__OnCharDelete_CMFCMaskedEdit__AEAAXIII_Z(void* pThis, unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags) {
    Self(pThis)->OnDelete();
}

// Symbol: ?OnKeyDown@CMFCMaskedEdit@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnKeyDown_CMFCMaskedEdit__IEAAXIII_Z(void* pThis, unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags) {
    Self(pThis)->OnKeyDown(nChar);
}

// Symbol: ?OnLButtonUp@CMFCMaskedEdit@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCMaskedEdit__IEAAXIVCPoint___Z(void* pThis, unsigned int nFlags, long long point) {
    Self(pThis)->OnLButtonUp();
}

// Symbol: ?OnSetFocusR@CMFCMaskedEdit@@IEAAXXZ
extern "C" void MS_ABI impl__OnSetFocusR_CMFCMaskedEdit__IEAAXXZ(void* pThis) {
    Self(pThis)->OnSetFocus();
}

// Symbol: ?OnUpdateR@CMFCMaskedEdit@@IEAAHXZ
extern "C" int MS_ABI impl__OnUpdateR_CMFCMaskedEdit__IEAAHXZ(void* pThis) {
    return Self(pThis)->OnUpdate();
}

// Symbol: ?OnClear@CMFCMaskedEdit@@IEAAXXZ
extern "C" void MS_ABI impl__OnClear_CMFCMaskedEdit__IEAAXXZ(void* pThis) {
    Self(pThis)->OnRemove();
}

// Symbol: ?OnCut@CMFCMaskedEdit@@IEAAXXZ
extern "C" void MS_ABI impl__OnCut_CMFCMaskedEdit__IEAAXXZ(void* pThis) {
    Self(pThis)->OnRemove();
}

// Symbol: ?OnPaste@CMFCMaskedEdit@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaste_CMFCMaskedEdit__IEAAXXZ(void* pThis) {
    Self(pThis)->OnPaste();
}

// Symbol: ?OnSetText@CMFCMaskedEdit@@IEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSetText_CMFCMaskedEdit__IEAAHPEB_W_Z(void* pThis, const wchar_t* lpszText) {
    return Self(pThis)->OnSetText(lpszText);
}

// Symbol: ?OnGetText@CMFCMaskedEdit@@IEAAHHPEA_W@Z
extern "C" int MS_ABI impl__OnGetText_CMFCMaskedEdit__IEAAHHPEA_W_Z(void* pThis, int nMaxChars, wchar_t* lpszText) {
    return Self(pThis)->OnGetText(nMaxChars, lpszText);
}

// Symbol: ?OnGetTextLength@CMFCMaskedEdit@@IEAAIXZ
extern "C" unsigned int MS_ABI impl__OnGetTextLength_CMFCMaskedEdit__IEAAIXZ(void* pThis) {
    return Self(pThis)->OnGetTextLength();
}

// Symbol: ?OnInitControl@CMFCMaskedEdit@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnInitControl_CMFCMaskedEdit__IEAA_J_K_J_Z(void* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (!lParam || wParam > INT_MAX) return 0;
    CString xml;
    impl__UTF8ToString_CMFCControlContainer__SAHPEBDAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
        reinterpret_cast<const char*>(lParam), &xml, static_cast<int>(wParam));
    alignas(CTagManager) BYTE properties[sizeof(CTagManager)]{};
    impl___0CTagManager__QEAA_PEB_W_Z(properties, xml.GetString());
    const std::unique_ptr<void, decltype(&impl___1CTagManager__UEAA_XZ)> release(properties, impl___1CTagManager__UEAA_XZ);
    Self(pThis)->ReadProperties(properties);
    return 0;
}
