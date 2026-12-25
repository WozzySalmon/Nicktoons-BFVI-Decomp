// Unit 0x7F1188B0-0x7F118F90: AWanda, Wanda, one of the two fairies.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/AFairy.h"
#include "game/AGenericProjectile.h"
#include "game/APlayerEntity.h"
#include "game/AProjectileManager.h"
#include "game/ACollisionObject.h"
#include "game/AAttackMessage.h"
#include "toshi/TMathConstants.h"


class AWanda : public AFairy {
    TDECLARE_CLASS();

public:
    AWanda();
    virtual ~AWanda();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("Tick__6AWandaf");
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName() __asm__("GetModelName__6AWanda");
    virtual TBOOL CanAttack();

    TFLOAT m_fNoAttackTime; // 0x160
};

TDEFINE_CLASS(AWanda, AFairy, 0x10000, 16);

AWanda::AWanda() : AFairy(g_fPi), m_fNoAttackTime(-1.0f)
{
    AProjectileManager::GetSingleton()->InitPool(PROJECTILETYPE_WandaStar, 10);
}

AWanda::~AWanda() {}

const TCHAR *AWanda::GetModelName()
{
    return "wanda.trb";
}

TBOOL AWanda::CanAttack()
{
    return (GetState() == STATE_Orbit || GetState() == STATE_Follow) && m_fNoAttackTime < 0.0f;
}

void AWanda::OnEnterState(TINT a_iState)
{
    if (a_iState == STATE_Attack) {
        TVector4 vTarget;
        if (m_pPlayer->m_pTarget)
            vTarget = m_pPlayer->m_pTarget->GetCollisionObject()->GetCenter();
        else
            vTarget = m_pPlayer->GetPosition() + m_pPlayer->GetAimDirection() * GetFairyData()->m_fSpecialRange;
        TVector4 vDirection = vTarget - GetPosition();
        vDirection.Normalise();
        TVector4 vFacing = vDirection;
        vFacing.NormaliseXZ();
        TMatrix44 oMatrix;
        oMatrix.LookAtDirection(vFacing, TVector4::VEC_NEGY);
        oMatrix.SetTranslation(GetPosition());
        SetMatrix(oMatrix);
        AGenericProjectile *pStar = (AGenericProjectile *)AProjectileManager::GetSingleton()->CreateProjectile(PROJECTILETYPE_WandaStar);
        if (pStar) {
            pStar->SetPosition(GetPosition());
            pStar->SetVelocity(vDirection * GetFairyData()->m_fStarSpeed);
            // It slows down.
            TVector4 vAcceleration = vDirection;
            vAcceleration.NormaliseXZ();
            vAcceleration.Negate3(vAcceleration);
            vAcceleration.Multiply(GetFairyData()->m_fStarDeceleration);
            vAcceleration.y = GetFairyData()->m_fStarGravity;
            pStar->SetAcceleration(vAcceleration);
            pStar->m_iAttackType = AAttackMessage::ATTACK_WandaStar;
            pStar->m_iDamage = GetFairyData()->m_iStarDamage;
            pStar->m_iRecoil = GetFairyData()->m_iStarRecoil;
            pStar->m_fLifetime = GetFairyData()->m_fStarLifetime;
            pStar->Activate(m_pPlayer);
        }
    }
    AFairy::OnEnterState(a_iState);
}

void AWanda::Tick(TFLOAT a_fDeltaTime)
{
    if (GetState() == STATE_Attack) {
        if ((GetFlags() & AEntityFlags::LOD_Mask) != AEntityFlags::LOD_High) {
            // It isn't animated from this far.
            m_fNoAttackTime = GetStateComponent()->GetStateLength(STATE_Attack) - GetTimeInState();
            SetState(STATE_Follow);
        } else if (HasStateTimedOut() == TTRUE) {
            SetState(STATE_Follow);
        }
    }
    if (m_fNoAttackTime > 0.0f)
        m_fNoAttackTime -= a_fDeltaTime;
    AFairy::Tick(a_fDeltaTime);
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AWanda_Stripped() { return -1.0f; }
