#include "CMFCCustomizeButtonSupport.h"

using openmfc::detail::cmfccustomizebutton::CZButton;

static_assert(offsetof(CZButton, m_nCommandID) == 0x128);
static_assert(offsetof(CZButton, m_str138) == 0x138);
static_assert(offsetof(CZButton, m_pToolbar) == 0x140);
static_assert(offsetof(CZButton, m_bIsPipeStyle) == 0x150);
static_assert(offsetof(CZButton, m_invisibleButtons) == 0x160);
static_assert(sizeof(CZButton) == 0x198);
