// Unit 0x7F0C4B38-0x7F0C4BA0: the base of an entity's components
// (include/game/TUnk7F0C4B38.h).
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F0C4B38.h"

TUnk7F0C4B38::TUnk7F0C4B38(void *a_pOwner)
{
    m_pOwner = a_pOwner;
    m_uiUnk04 = 1;
}

TUnk7F0C4B38::~TUnk7F0C4B38() {}
void TUnk7F0C4B38::Unk7F0C4B8C(TFLOAT a_fDeltaTime) {}
void TUnk7F0C4B38::Unk7F0C4B90() {}
TUINT32 TUnk7F0C4B38::Unk7F0C4B94() const { return m_uiUnk04; }
void TUnk7F0C4B38::Unk7F0C4B9C(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket) {}
