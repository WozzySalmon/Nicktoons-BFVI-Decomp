// AAttackMessage, what a hit does to an entity.
#include <new>
#include "game/AAttackMessage.h"

AAttackMessage::AAttackMessage(TINT a_eType, const TVector4 &a_rcPosition, TINT a_iDamage, TINT a_iRecoil, const TVector4 &a_rcDirection, TINT a_iDamageBoost)
    : m_eType(a_eType), m_vPosition(a_rcPosition), m_iDamage(a_iDamage), m_iRecoil(a_iRecoil), m_vDirection(a_rcDirection), m_iDamageBoost(a_iDamageBoost)
{
}
