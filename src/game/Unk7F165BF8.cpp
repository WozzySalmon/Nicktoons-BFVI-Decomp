// Unit 0x7F165BF8-0x7F166FE4: APlayerBehaviour, the behaviour of the companion.
#include <new>
#include "toshi/TMemory.h"
#include "game/AAIHint.h"
#include "game/AAINetwork.h"
#include "game/AAISchedule.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerEntity.h"
#include "game/ASandMonster.h"
#include "game/AStaticCVars.h"
#include "game/TUnk7F0BE9A4.h"
#include "game/TUnk8013558C.h"
#include "game/TUnk80135134.h"
#include "game/TUnk80135580.h"

class ARockMonster {
public:
    static TClass ms_oClass;
};

extern const TFLOAT g_fOnGroundTime __asm__("lbl_80136B44");
extern TUnk80135580 *lbl_80135580;

// game/Unk7F14A068.cpp
TINT fn_7F14A768(ABaseEntity *a_pEntity);
TFLOAT fn_7F14A924(const TVector4 &a_rcPosition);

// The data of the packets 5 to 7: a hit.
struct TUnk7F1660A8Hit {
    TINT m_eType;                                       // 0x00
    TVector4 m_vPosition __attribute__((aligned(16)));  // 0x10
    TINT m_iUnk20;                                      // 0x20
    TINT m_iUnk24;                                      // 0x24
    TVector4 m_vDirection __attribute__((aligned(16))); // 0x30
};

// The data of the packet 0x20: another hit.
struct TUnk7F1660A8Hit2 {
    TVector4 m_vPosition;                               // 0x00
    TINT m_iUnk10;                                      // 0x10
    TINT m_iUnk14;                                      // 0x14
    TVector4 m_vDirection __attribute__((aligned(16))); // 0x20
    TFLOAT m_fUnk30;                                    // 0x30
};

// Is it on the screen, playing? (bits 9 to 11 of the flags)
static inline TBOOL IsPlaying(ABaseEntity *a_pEntity)
{
    return (a_pEntity->GetFlags() & 0xE00) == 0x800;
}

APlayerBehaviour::APlayerBehaviour(ABaseEntity *a_pEntity)
    : AAIBehaviour(a_pEntity), m_pSchedule(TNULL), m_eAttacker(ATTACKER_None), m_pAttacker(TNULL), m_eForced(FORCED_None),
      m_vFollowedPosition(TVector4::VEC_ZERO)
{
    m_iUnk1100 = 0;
    m_pHint = TNULL;
}

APlayerBehaviour::~APlayerBehaviour()
{
}

void APlayerBehaviour::Unk7F0C4B90()
{
    m_pSchedule = GetPlayer()->GetSchedule();
    TUnk7F14A068 *pTeleport = &m_oTeleport;
    if (pTeleport->m_bActive)
        pTeleport->Unk7F14A220();
    AAIBehaviour::Unk7F0C4B90();
}

void APlayerBehaviour::Unk7F0C4B8C(TFLOAT a_fDeltaTime)
{
    m_fTeleportTimer = !IsPlaying(GetEntity()) ? m_fTeleportTimer - a_fDeltaTime : lbl_80135580->m_fUnkEC;
    AAIBehaviour::Unk7F0C4B8C(a_fDeltaTime);
}

void APlayerBehaviour::UpdateEnvironment()
{
    if (lbl_80135134->m_iUnk04 == 1) {
        m_uiUnk10 &= ~1;
        return;
    }
    if (!IsPlaying(GetPlayer())) {
        m_uiUnk10 |= 1;
        SetSelectedEnemy(TNULL);
        return;
    }

    APlayerEntity *pPlayer = lbl_8013558C->Unk7F10E0E8(GetEntity()->GetPosition(), TTRUE);
    if (pPlayer == TNULL) {
        m_uiUnk10 &= ~1;
        return;
    }

    // Follows the player when it's neither too near nor too far.
    TVector4 vPosition = GetEntity()->GetPosition();
    TVector4 vGoal;
    TBOOL bFollow = TFALSE;
    if (GetAttackPoint(pPlayer, &vGoal, 4.5f) && vGoal.IsEqual(m_vFollowedPosition) != TTRUE) {
        TUnk80135580 *pSettings = lbl_80135580;
        TFLOAT fDistanceSq = TVector4::DistanceSq(vGoal, vPosition);
        TFLOAT fFar = pSettings->m_fUnk11C;
        if (!(fDistanceSq > fFar * fFar)) {
            TFLOAT fNear = pSettings->m_fUnk118 + pSettings->m_fUnk114;
            bFollow = fDistanceSq > fNear * fNear;
        }
    }
    if (bFollow)
        m_uiUnk10 |= 1;
    else
        m_uiUnk10 &= ~1;
}

TBOOL APlayerBehaviour::Unk7F165F00()
{
    TUnk7F14A068 *pTeleport = &m_oTeleport;
    if (pTeleport->m_bActive) {
        if (pTeleport->Unk7F14A23C())
            m_pSchedule->StartSchedule(BASESCHEDULE_Idle);
        else if (pTeleport->m_bFound)
            GetPlayer()->Unk84(m_oTeleport.m_vPosition);
        else
            m_fScheduleTimer = 1.0f;
        return TTRUE;
    }

    if (m_fTeleportTimer > 0.0f)
        return TFALSE;
    return fn_7F14A768(GetPlayer()) == 1;
}

TBOOL APlayerBehaviour::Unk7F165FE4()
{
    if (AAINetwork::IsSingletonCreated()) {
        m_fTeleportTimer = lbl_80135580->m_fUnkEC;
        APlayerEntity *pPlayer = lbl_8013558C->Unk7F10E0E8(GetEntity()->GetPosition(), TTRUE);
        if (pPlayer != TNULL) {
            m_oTeleport.Unk7F14A0F8(pPlayer->GetPosition(), 100, fn_7F14A924(pPlayer->GetPosition()), pPlayer, GetPlayer());
            return TTRUE;
        }
    }
    return TFALSE;
}

TFLOAT APlayerBehaviour::Unk7F16609C()
{
    return lbl_80135580->m_fUnkE8;
}

void APlayerBehaviour::Unk7F0C4B9C(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    switch (a_rPacket.m_iUnk0) {
    case 5:
    case 6:
    case 7: {
        TUnk7F1660A8Hit *pHit = (TUnk7F1660A8Hit *)a_rPacket.m_pUnk4;
        if (!GetPlayer()->Unk94(pHit->m_eType))
            break;
        if (pHit->m_eType == 0x15) {
            GetPlayer()->Unk7F108814(1);
        } else if (pHit->m_eType == 0x16) {
            GetPlayer()->Unk7F108814(0);
        } else {
            GetPlayer()->Unk7F108814(0);
            if (GetPlayer()->Unk86() && a_rPacket.m_iUnk0 == 6 && Unk7F166EC8(a_pEntity)) {
                FaceEntity(a_pEntity, TTRUE);
                if (!pHit->m_vDirection.IsNormalised(0.05f)) {
                    pHit->m_vDirection = GetEntity()->GetPosition() - pHit->m_vPosition;
                    pHit->m_vDirection.NormaliseXZ();
                }
                GetPlayer()->Unk7F0C33F0(pHit->m_iUnk24, pHit->m_vDirection);
                m_pSchedule->StartSchedule(BASESCHEDULE_Block);
            } else {
                JustBeenAttacked(a_pEntity);
                if (pHit->m_eType == 0x25 && GetPlayer()->GetMotor()->Unk7F0BF3E0(g_fOnGroundTime))
                    break;
                GetPlayer()->Unk7F0C33F0(pHit->m_iUnk24, pHit->m_vDirection);
                m_pSchedule->StartSchedule(BASESCHEDULE_Recoil);
            }
        }
        break;
    }
    case 0x20: {
        TUnk7F1660A8Hit2 *pHit = (TUnk7F1660A8Hit2 *)a_rPacket.m_pUnk4;
        if (GetPlayer()->GetMotor()->Unk7F0BF3E0(g_fOnGroundTime)) {
            GetPlayer()->Unk7F108890(1, pHit->m_fUnk30);
        } else if (GetPlayer()->Unk86()) {
            FaceEntity(a_pEntity, TTRUE);
            if (!pHit->m_vDirection.IsNormalised(0.05f)) {
                pHit->m_vDirection = GetEntity()->GetPosition() - pHit->m_vPosition;
                pHit->m_vDirection.NormaliseXZ();
            }
            GetPlayer()->Unk7F0C33F0(pHit->m_iUnk14, pHit->m_vDirection);
            m_pSchedule->StartSchedule(BASESCHEDULE_Block);
        } else {
            JustBeenAttacked(a_pEntity);
            GetPlayer()->Unk7F0C33F0(pHit->m_iUnk14, pHit->m_vDirection);
            m_pSchedule->StartSchedule(BASESCHEDULE_Recoil);
        }
        break;
    }
    case 0x22:
        if (IsPlaying(GetEntity()))
            m_pSchedule->StartSchedule(0x15);
        break;
    }
}

void APlayerBehaviour::BeenAttackedTimedout()
{
    AAIBehaviour::BeenAttackedTimedout();
    m_eAttacker = ATTACKER_None;
    m_pAttacker = TNULL;
}

void APlayerBehaviour::JustBeenAttacked(ABaseEntity *a_pAttacker)
{
    AAIBehaviour::JustBeenAttacked(a_pAttacker);
    if (a_pAttacker->IsFlagged(0x20)) {
        if (Unk7F166EC8(a_pAttacker))
            m_eAttacker = ATTACKER_Other;
        else
            m_eAttacker = ATTACKER_Monster;
        m_pAttacker = a_pAttacker;
    }
}

TBOOL APlayerBehaviour::Unk7F1665A4(TVector4 &a_rvPosition, APlayerEntity *a_pPlayer)
{
    if (a_pPlayer == TNULL)
        a_pPlayer = lbl_8013558C->Unk7F10E0E8(GetEntity()->GetPosition(), TTRUE);
    if (a_pPlayer == TNULL)
        return TFALSE;

    GetAttackPoint(a_pPlayer, &m_vFollowedPosition, 4.5f);
    a_rvPosition = lbl_8013558C->Unk7F10EA28(a_pPlayer, GetPlayer());
    return !TVector4::VEC_ZERO.IsEqual(a_rvPosition);
}

TBOOL APlayerBehaviour::Unk7F16667C()
{
    TVector4 vPosition = GetEntity()->GetPosition();
    APlayerEntity *apPlayers[4];
    lbl_8013558C->Unk7F10E480(apPlayers);

    APlayerEntity *pClosest = TNULL;
    TBOOL bNear = TFALSE;
    TFLOAT fClosest = 3.4028235e38f;
    TFLOAT fNear = lbl_80135580->m_fUnk120;
    fNear *= fNear;
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = apPlayers[i];
        if (pPlayer != TNULL && pPlayer != GetEntity()) {
            TFLOAT fDistanceSq = TVector4::DistanceSq(vPosition, pPlayer->GetPosition());
            if (!(fClosest <= fDistanceSq) && pPlayer->m_iUnk120) {
                pClosest = pPlayer;
                fClosest = fDistanceSq;
            }
            if (!(fDistanceSq >= fNear))
                bNear = TTRUE;
        }
    }

    if (pClosest != TNULL) {
        TVector4 vGoal;
        GetAttackPoint(pClosest, &vGoal, 4.5f);
        if (vGoal.IsEqual(m_vFollowedPosition))
            return TFALSE;
    }
    return bNear;
}

// Stand-ins for functions the linker removed (TSTRIPPED). Only their
// constants, 0.0f here and -1.0f at the end, are left.
static TSTRIPPED TFLOAT APlayerBehaviour_Stripped1()
{
    return 0.0f;
}

void APlayerBehaviour::SelectSchedule()
{
    if (GetPlayer()->Unk82() == 1) {
        GetPlayer()->GetSchedule()->StartSchedule(BASESCHEDULE_Idle);
        return;
    }
    if (GetPlayer()->m_iUnk4B0 || lbl_80135134->m_iUnk04 == 1)
        return;
    if (Unk7F166B04() || Unk7F166D5C() || Unk7F165F00())
        return;
    if (m_fScheduleTimer > 0.0f)
        return;
    if (GetPlayer()->Unk7F1088E4())
        return;

    TINT eSchedule = BASESCHEDULE_Idle;
    UpdateEnvironment();
    if (IsFlagged(FLAG_BeenAttacked) && m_pAttacker != TNULL) {
        if (!IsKnownEnemy(m_pAttacker))
            AddToEnemyList(m_pAttacker);
        SetSelectedEnemy(m_pAttacker);
        if (m_eAttacker == ATTACKER_Monster)
            eSchedule = BASESCHEDULE_Flee;
        else if (GetPlayer()->Unk85() == 1 && Unk7F166EC8(m_pAttacker) && Unk7F166E88(m_pAttacker->GetPosition()))
            eSchedule = BASESCHEDULE_Attack;
        else if (Unk7F16667C() == TTRUE)
            eSchedule = BASESCHEDULE_GotoLeader;
    } else {
        if (IsUnk10Flagged(1))
            eSchedule = BASESCHEDULE_GotoLeader;
    }
    GetPlayer()->GetSchedule()->StartSchedule(eSchedule);
}

void APlayerBehaviour::OnScheduleFinished(TINT a_eSchedule, TINT a_iResult)
{
    if (m_eForced != FORCED_None) {
        GetPlayer()->Unk7F0FF9CC(4);
        m_eForced = FORCED_None;
    }
    if (a_eSchedule == BASESCHEDULE_Attack) {
        m_fAttackedTimer = 0.0f;
        m_uiFlags &= ~FLAG_BeenAttacked;
        SetSelectedEnemy(TNULL);
        ClearEnemyList();
    }
    AAIBehaviour::OnScheduleFinished(a_eSchedule, a_iResult);
}

void APlayerBehaviour::Unk7F166AFC(TINT a_eForced)
{
    m_eForced = a_eForced;
}

TBOOL APlayerBehaviour::Unk7F166B04()
{
    switch (m_eForced) {
    case 0:
        GetPlayer()->GetSchedule()->StartSchedule(0xE);
        return TTRUE;
    case 1:
        GetPlayer()->GetSchedule()->StartSchedule(0x12);
        return TTRUE;
    case 2:
        GetPlayer()->GetSchedule()->StartSchedule(0x13);
        return TTRUE;
    case 3:
        GetPlayer()->GetSchedule()->StartSchedule(0x15);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL APlayerBehaviour::IsEnemy(ABaseEntity *a_pEntity)
{
    return a_pEntity->IsFlagged(0x20);
}

APlayerEntity *APlayerBehaviour::GetPlayer()
{
    return (APlayerEntity *)m_pOwner;
}

void APlayerBehaviour::Unk7F166C30(TVector4 &a_rvPosition, TVector4 &a_rvFacing)
{
    a_rvPosition = m_vHintPosition;
    a_rvFacing = m_vHintFacing;
}

void APlayerBehaviour::Unk7F166C7C(const TVector4 &a_rcPosition, const TVector4 &a_rcFacing)
{
    m_vHintFacing = a_rcFacing;
    m_vHintPosition = a_rcPosition;
}

TBOOL APlayerBehaviour::Unk7F166CC8(AAIHint *a_pHint)
{
    // The same flag twice, as in the original.
    if (a_pHint->IsFlagged(AAIHint::Flag_Condition1) || a_pHint->IsFlagged(AAIHint::Flag_Condition1)) {
        APlayerEntity *pPlayer = lbl_8013558C->Unk7F10E0E8(GetEntity()->GetPosition(), TTRUE);
        if (pPlayer == TNULL)
            return TFALSE;
        if (pPlayer->m_pHint != a_pHint)
            return TFALSE;
    }
    return TTRUE;
}

TBOOL APlayerBehaviour::Unk7F166D5C()
{
    AAIHint *pHint = ((ACharEntity *)m_pOwner)->m_pHint;
    if (pHint != TNULL && (pHint->m_uiFlags & AAIHint::Flag_Affects0)) {
        if (!Unk7F166CC8(pHint))
            return TFALSE;
        Unk7F166C7C(pHint->GetPosition(), pHint->GetTransform().AsBasisVector4(BASISVECTOR_FORWARD));
        m_pHint = pHint;
        m_pSchedule->StartSchedule(0x14);
        return TTRUE;
    }
    return TFALSE;
}

TINT APlayerBehaviour::ChooseAttack(const TVector4 &a_rcPosition, TBOOL a_bSet, TBOOL a_bChooseRange)
{
    if (a_bSet)
        m_iAttackType = 0;
    return 0;
}

TBOOL APlayerBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType != 0)
        return TFALSE;
    *a_pMin = 0.0f;
    *a_pMax = 1.0f;
    return TTRUE;
}

TFLOAT APlayerBehaviour::GetAttackRangeOptimal()
{
    return 0.8f;
}

TBOOL APlayerBehaviour::Unk7F166E50(const TVector4 &a_rcPosition, TINT a_iAttackType)
{
    if (a_iAttackType != 0)
        return TFALSE;
    return WithinAttackRange(a_rcPosition, 0);
}

TBOOL APlayerBehaviour::Unk7F166E88(const TVector4 &a_rcPosition)
{
    return TVector4::DistanceSq(GetEntity()->GetPosition(), a_rcPosition) <= 3.5f * 3.5f;
}

TBOOL APlayerBehaviour::Unk7F166EC8(ABaseEntity *a_pEntity)
{
    if (a_pEntity == TNULL)
        return TFALSE;
    return !a_pEntity->IsA(&ARockMonster::ms_oClass) && !a_pEntity->IsA(&ASandMonster::ms_oClass);
}

TBOOL APlayerBehaviour::Unk7F166F64()
{
    if (m_pSelectedEnemy == TNULL)
        return TFALSE;
    return Unk7F166E50(m_pSelectedEnemy->GetPosition(), 0);
}

TUINT32 APlayerBehaviour::Unk7F0C4B94() const
{
    TBOOL bEnabled = TFALSE;
    if (!AStaticCVars::cvDisablePlayerAI.GetBool() && m_uiUnk04)
        bEnabled = TTRUE;
    return bEnabled;
}

static TSTRIPPED TFLOAT APlayerBehaviour_Stripped2()
{
    return -1.0f;
}
