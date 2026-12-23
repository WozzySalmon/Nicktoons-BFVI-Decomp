// Unit 0x7F0A7938-0x7F0A7C28: TUnk7F0A7A5C, one game's progress in a save file.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"
#include "game/TUnk7F00A754.h"
#include "game/SaveLoad.h"
#include "game/TUnk7F005200.h"
#include "game/TUnk7F0A42D4.h"
#include "game/TUnk7F0A7C60.h"

TUnk7F0A7938::TUnk7F0A7938()
{
    Unk7F0A7968();
}

void TUnk7F0A7938::Unk7F0A7968()
{
    m_fUnk0 = -1.0f;
    m_iUnk4 = 0;
    m_iUnk6 = 0;
    m_iUnk8 = 0;
}

TBOOL TUnk7F0A7938::Unk7F0A798C()
{
    if (!(m_fUnk0 >= 0.0f) && m_fUnk0 != -1.0f)
        return TFALSE;
    if (m_iUnk4 < 0)
        return TFALSE;
    return m_iUnk6 >= 0;
}

TUnk7F0A79E0::TUnk7F0A79E0()
{
    Unk7F0A7A10();
}

void TUnk7F0A79E0::Unk7F0A7A10()
{
    m_iUnk4 = -1;
    m_iUnk0 = -1;
    m_iUnk8 = 0;
    m_iUnkC = 0;
    m_iUnk10 = 0;
    m_iUnk14 = 0;
    m_iUnk18 = 0;
}

TBOOL TUnk7F0A79E0::Unk7F0A7A38()
{
    if (m_iUnk4 < 0)
        return TFALSE;
    return m_iUnk0 >= 0;
}

TUnk7F0A7A5C::TUnk7F0A7A5C()
{
    Unk7F0A7AB4();
}

void TUnk7F0A7A5C::Unk7F0A7AB4()
{
    Unk7F0A7A10();
    for (TINT i = 0; i < 9; i++)
        m_aoUnkE8[i].Unk7F0A7968();
    for (TINT i = 0; i < 13; i++)
        m_auiUnkD8[i] = 0;
    m_uiUnk154 = 0;
    TUtil::MemClear(m_aiUnk1C, sizeof(m_aiUnk1C));
    TUtil::MemClear(m_aUnkCC, sizeof(m_aUnkCC));
    m_iUnkD4 = 0;
}

TBOOL TUnk7F0A7A5C::Unk7F0A7B44()
{
    if (!Unk7F0A7A38())
        return TFALSE;

    for (TINT i = 0; i < 22; i++) {
        for (TINT j = 0; j < 2; j++) {
            if (m_aiUnk1C[i * 2 + j] < 0)
                return TFALSE;
        }
    }

    if (m_iUnkD4 < 0)
        return TFALSE;

    for (TINT i = 0; i < 13; i++) {
        if (m_auiUnkD8[i] > 4)
            return TFALSE;
    }

    for (TINT i = 0; i < 9; i++) {
        if (!m_aoUnkE8[i].Unk7F0A798C())
            return TFALSE;
    }

    return m_uiUnk154 <= 0x3F;
}
