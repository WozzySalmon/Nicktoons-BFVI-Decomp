// Unit 0x7F0DA858-0x7F0DA93C: the sand grunt's behaviour (TUnk7F0DA858).

#include <new>
#include "game/TUnk7F0DA858.h"

TUnk7F0DA858::TUnk7F0DA858() : AEnemyBehaviour() {}

TUnk7F0DA858::~TUnk7F0DA858() {}

TINT TUnk7F0DA858::UnkSlot33()
{
    if (m_pOwner->m_iUnk1F4 == 0)
        return Unk7F0D0734();
    return 0x1F;
}

TINT TUnk7F0DA858::UnkSlot34()
{
    if (m_pOwner->m_iUnk1F4 == 0)
        return Unk7F0D0A70();
    return 0x19;
}

TFLOAT TUnk7F0DA858::UnkStripped() { return -1.0f; }
