// Unit 0x7F156D28-0x7F157910: AProjectileCrustyBoomerang, the claw that the
// armoured crabs throw.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AAIBehaviour.h"
#include "game/ACrustyArmoured.h"
#include "game/AEnemyBehaviour.h"
#include "game/AProjectileCrustyBoomerang.h"
#include "toshi/TMemory.h"

extern const TFLOAT g_fPi __asm__("lbl_80136CAC");
extern const TFLOAT g_fHalfPi __asm__("lbl_80136CB0");
extern const TFLOAT g_fTwoPi __asm__("lbl_80136CB4");
extern const TFLOAT g_fMaxFloat __asm__("lbl_80136CD0");

TDEFINE_CLASS(AProjectileCrustyBoomerang, AGenericProjectile, 0x10000, 16);

AProjectileCrustyBoomerang::AProjectileCrustyBoomerang()
    : AGenericProjectile(3, new AProjectileSphereCollision(this, 0.279f, -0x93, 0)), m_fBest(0.0f)
{
}

AProjectileCrustyBoomerang::~AProjectileCrustyBoomerang() {}

void AProjectileCrustyBoomerang::SetOwner(ABaseEntity *a_pOwner)
{
    AGenericProjectile::Activate(a_pOwner);
}

// Plans the way: to one side of the target, around it and back on the other.
void AProjectileCrustyBoomerang::Launch()
{
    m_vStart = GetPosition();
    ACrustyArmoured *pOwner = (ACrustyArmoured *)m_pOwner;
    AEnemyBehaviour *pBehaviour = (AEnemyBehaviour *)pOwner->GetBehaviour();
    if (pBehaviour->GetSelectedEnemy())
        m_vTarget = pBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL);
    else
        m_vTarget = pOwner->GetPosition() + pOwner->GetTransform().AsBasisVector4(BASISVECTOR_FORWARD) * 7.0f;
    TFLOAT fDistance = TVector4::DistanceXZ(m_vTarget, m_vPosition);
    TVector4 vHalfWay = m_vTarget - m_vStart;
    vHalfWay.NormaliseXZ();
    vHalfWay *= fDistance * 0.5f;
    SetState(STATE_Out);
    TVector4 vSide = vHalfWay * pOwner->GetBoomerangSide();
    vSide.RotateY(g_fHalfPi);
    m_vOutPoint = m_vTarget - vHalfWay + vSide;
    m_vOutPoint.y = m_vStart.y;
    m_vOutPoint.y -= pOwner->GetBoomerangHeight();
    vSide.RotateY(g_fPi);
    m_vBackPoint = m_vTarget - vHalfWay + vSide;
    m_vBackPoint.y = m_vStart.y;
    TVector4 vVelocity = m_vOutPoint - m_vStart;
    vVelocity.Normalise();
    m_vFacing = vVelocity;
    vVelocity.Multiply(pOwner->GetBoomerangMaxSpeed());
    SetVelocity(vVelocity);
}

void AProjectileCrustyBoomerang::Stop()
{
    SetState(STATE_None);
    AGenericProjectile::Deactivate(1);
}

void AProjectileCrustyBoomerang::Tick(TFLOAT a_fDeltaTime)
{
    AGenericProjectile::Tick(a_fDeltaTime);
    ACrustyArmoured *pOwner = (ACrustyArmoured *)m_pOwner;
    m_vFacing.RotateY(a_fDeltaTime * g_fTwoPi * pOwner->GetBoomerangSpin());
    switch (m_eState) {
    case STATE_None:
        break;
    case STATE_Out: {
        TFLOAT fDistance = TVector4::DistanceSq(m_vPosition, m_vOutPoint);
        if (fDistance > m_fBest) {
            // It has passed the point.
            SetState(STATE_Turn);
        } else {
            TVector4 vVelocity = GetVelocity();
            vVelocity.Normalise();
            vVelocity.Multiply(GetSpeed());
            SetVelocity(vVelocity);
            m_fBest = fDistance;
        }
        break;
    }
    case STATE_Turn: {
        TVector4 vVelocity = GetVelocity();
        vVelocity.RotateY(-pOwner->GetBoomerangMaxSpeed() * pOwner->GetBoomerangSide() * a_fDeltaTime);
        SetVelocity(vVelocity);
        TVector4 vDirection = m_vTarget - GetPosition();
        vDirection.y = m_vStart.y - GetPosition().y;
        vDirection.Normalise();
        TFLOAT fAngle = vDirection.GetAngleBetweenVector(GetVelocity());
        if (fAngle > m_fBest) {
            // It faces the target again.
            vDirection.Multiply(GetVelocity().Magnitude());
            SetVelocity(vDirection);
            SetState(STATE_Back);
        } else {
            m_fBest = fAngle;
        }
        break;
    }
    case STATE_Back:
        if (TVector4::DistanceSq(m_vPosition, m_vOutPoint) > 0.5f)
            SetState(STATE_Curve);
        break;
    case STATE_Curve: {
        TVector4 vVelocity = GetVelocity();
        vVelocity.RotateY(-pOwner->GetBoomerangTurnSpeed() * a_fDeltaTime);
        vVelocity.Normalise();
        vVelocity.Multiply(GetSpeed());
        SetVelocity(vVelocity);
        break;
    }
    }
}

void AProjectileCrustyBoomerang::OnHitWorld(AProjectileHit *a_pHit)
{
    DamageAround(a_pHit->m_vPosition);
    Stop();
}

void AProjectileCrustyBoomerang::OnHitPlayer(AProjectileHit *a_pHit)
{
    AGenericProjectile::HitEntity(a_pHit);
    Stop();
}

void AProjectileCrustyBoomerang::SetState(TINT a_eState)
{
    switch (a_eState) {
    case STATE_Out:
    case STATE_Turn:
        m_fBest = g_fMaxFloat;
        break;
    }
    m_eState = a_eState;
}

// Slower the higher it is.
TFLOAT AProjectileCrustyBoomerang::GetSpeed()
{
    ACrustyArmoured *pOwner = (ACrustyArmoured *)m_pOwner;
    TFLOAT fRange = pOwner->GetBoomerangMaxSpeed() - pOwner->GetBoomerangMinSpeed();
    TFLOAT fHeight = m_vStart.y - m_vPosition.y;
    TFLOAT fSpeed = pOwner->GetBoomerangMaxSpeed() - fRange * (fHeight / (pOwner->GetBoomerangHeight() - 0.05f));
    if (fSpeed > pOwner->GetBoomerangMaxSpeed())
        fSpeed = pOwner->GetBoomerangMaxSpeed();
    else if (fSpeed < pOwner->GetBoomerangMinSpeed())
        fSpeed = pOwner->GetBoomerangMinSpeed();
    return fSpeed;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AProjectileCrustyBoomerang_Stripped()
{
    return -1.0f;
}
