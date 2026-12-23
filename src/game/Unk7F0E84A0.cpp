// Unit 0x7F0E84A0-0x7F0E8CA4: AOozeTurfGrunt.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/AOozeTurfGrunt.h"
#include "game/AOozeTurfGruntBehaviour.h"
#include "game/AProjectileGroundEruption.h"
#include "game/AProjectileManager.h"
#include "game/TUnk7F0BE9A4.h"
#include "toshi/TMemory.h"

TDEFINE_CLASS(AOozeTurfGrunt, ATurfGruntMelee, 0x10000, 16);

void AOozeTurfGrunt::Unk7F0C211C()
{
    ATurfGruntMelee::Unk7F0C211C();
    m_iHandNode = Unk7F0C2918()->m_pModelInstance->GetNode("CB_HandR");
}

void AOozeTurfGrunt::Unk7F0C27F8()
{
    ATurfGruntMelee::Unk7F0C27F8();
    Unk7F0C2284(*GetData()->m_pvHalfSize);
}

void AOozeTurfGrunt::CreateBehaviour() { m_pBehaviour = new AOozeTurfGruntBehaviour(this); }

void AOozeTurfGrunt::CreateSchedule() { m_pSchedule = new AOozeTurfGruntSchedule(this); }

// NonMatching: the original passes the arguments of the first CrossProduct in
// another order (6 instructions).
void AOozeTurfGrunt::Attack()
{
    CheckMeleeCollision(6, 39, 0.0f, GetData()->m_fMeleeMinDot, GetData()->m_fMeleeRange, GetHalfSize().y * 2.0f, 0.0f,
                        GetData()->m_iAttackDamage, GetData()->m_iAttackRecoil);
    AProjectileGroundEruption *pProjectile =
        (AProjectileGroundEruption *)AProjectileManager::GetSingleton()->CreateProjectile(PROJECTILETYPE_OozeGroundEruption);
    if (pProjectile) {
        TMatrix44 oMatrix;
        Unk7F0C2918()->m_pModelInstance->GetBoneMatrix(m_iHandNode, &oMatrix);
        TVector4 vPosition = oMatrix.GetTranslation();
        pProjectile->SetPosition(vPosition);
        pProjectile->Unk03(this);
        pProjectile->m_uiUnk64 |= 3;
        ((AEnemyBehaviour *)GetBehaviour())->FaceEnemyPredictedPosition(0.5f, TFALSE, TNULL);
        TVector4 vTarget = ((AEnemyBehaviour *)GetBehaviour())->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL);
        TVector4 vDirection = vTarget - vPosition;
        vDirection.NormaliseXZ();
        TFLOAT fDistance = TVector4::Distance(vTarget, vPosition);
        if (fDistance > GetData()->m_fAttackRangeMax)
            fDistance = GetData()->m_fAttackRangeMax;
        else if (fDistance < GetData()->m_fAttackRangeMin)
            fDistance = GetData()->m_fAttackRangeMin;
        vTarget = GetPosition() + vDirection * fDistance;
        // Along the ground.
        TVector4 vVelocity = vDirection;
        TVector4 vNormal = GetMotor()->m_vGroundNormal;
        TVector4 vRight;
        vRight.CrossProduct(vNormal, vVelocity);
        vVelocity.CrossProduct(vRight, vNormal);
        vVelocity.Normalise();
        vVelocity.Multiply(GetData()->m_fEruptionSpeed);
        TFLOAT fTime = fDistance / GetData()->m_fEruptionSpeed;
        pProjectile->SetPosition(vPosition);
        pProjectile->m_vTarget = vTarget;
        pProjectile->m_fTimeLeft = fTime + 0.02f;
        pProjectile->SetVelocity(vVelocity);
        pProjectile->SetUnk40(TVector4::VEC_ZERO);
        pProjectile->m_iUnk54 = 39;
        pProjectile->m_iUnk58 = GetData()->m_iAttackDamage;
        pProjectile->m_iUnk5C = GetData()->m_iAttackRecoil;
    }
}

const TCHAR *AOozeTurfGrunt::GetModelName() { return GetData()->m_szModelName; }
TINT AOozeTurfGrunt::GetMaxLife() { return GetData()->m_iMaxLife; }
TFLOAT AOozeTurfGrunt::GetWalkSpeed() { return GetData()->m_fWalkSpeed; }
TFLOAT AOozeTurfGrunt::GetRunSpeed() { return GetData()->m_fRunSpeed; }
TFLOAT AOozeTurfGrunt::GetVisualRange() { return GetData()->m_fVisualRange; }
TINT AOozeTurfGrunt::GetMaxTasks() { return GetData()->m_iMaxTasks; }
TFLOAT AOozeTurfGrunt::GetWidthScale() { return GetData()->m_fWidthScale; }
TFLOAT AOozeTurfGrunt::GetRecoilFactor() { return GetData()->m_fRecoilFactor; }
TFLOAT AOozeTurfGrunt::GetLeaderRange() { return GetData()->m_fLeaderRange * GetData()->m_fLeaderRange; }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AOozeTurfGrunt_Stripped()
{
    return -1.0f;
}

inline TINT AOozeTurfGrunt::GetSquad() { return 14; }
