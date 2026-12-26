// Unit 0x7F142298-0x7F1424D4: AWildBoarBehaviour.
#include <new>
#include "game/AEntityIOPacket.h"
#include "game/APlayerEntity.h"
#include "game/AWildBoar.h"
#include "game/AWildBoarBehaviour.h"
#include "game/AAttackMessage.h"

AWildBoarBehaviour::AWildBoarBehaviour(ABaseEntity *a_pEntity)
    : AEnemyBehaviour(a_pEntity)
{
}

AWildBoarBehaviour::~AWildBoarBehaviour() {}

void AWildBoarBehaviour::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    switch (a_rPacket.m_iMessage) {
    case AEntityIOPacket::MESSAGE_PlayerAttack:
    case AEntityIOPacket::MESSAGE_PropAttack:
        JustBeenAttacked(a_pEntity);
        ((ACharEntity *)m_pOwner)->SetRecoil(ACharEntity::RECOIL_1, ((AAttackMessage *)a_rPacket.m_pData)->m_vDirection);
        ((ACharEntity *)m_pOwner)->GetSchedule()->StartSchedule(BASESCHEDULE_Recoil);
        break;
    }
}

void AWildBoarBehaviour::SelectSchedule()
{
    if (TVector4::VEC_ZERO.IsEqual(GetEnemyOwner()->GetPathPoint()))
        m_pSchedule->StartSchedule(BASESCHEDULE_Flee);
    else
        m_pSchedule->StartSchedule(BASESCHEDULE_Patrol);
}

ABaseEntity *AWildBoarBehaviour::SelectEnemy() { return ((AWildBoar *)m_pOwner)->GetClosestPlayer(); }

TBOOL AWildBoarBehaviour::IsEnemy(ABaseEntity *a_pEntity)
{
    if (a_pEntity == TNULL)
        return TFALSE;
    return a_pEntity->IsA(&APlayerEntity::ms_oClass);
}

TINT AWildBoarBehaviour::GetIdleType() { return 0; }
TINT AWildBoarBehaviour::GetAttackType() { return 0; }
TINT AWildBoarBehaviour::GetAttackedType() { return 0; }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AWildBoarBehaviour_Stripped()
{
    return -1.0f;
}
