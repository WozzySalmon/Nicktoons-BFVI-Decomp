// Unit 0x7F158224-0x7F158A78: AProjectileGroundEruption, a line of eruptions
// that runs along the ground.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "game/ABaseEntity.h"
#include "game/AProjectileGroundEruption.h"
#include "game/ATurfGruntMelee.h"
#include "game/ACollisionManager2.h"
#include "game/TUnk7F0CFlags.h"
#include "game/APlayerManager.h"

inline TBOOL IsFlag4(const ABaseEntity *a_pEntity)
{
    TBOOL bFlag = TTRUE;
    if (!(((TUnk7F0CFlags *)a_pEntity->m_pFlags)->m_uFlags & 4))
        bFlag = TFALSE;
    return bFlag;
}

extern ACollisionManager2 *lbl_80135258 __asm__("lbl_80135258");
extern APlayerManager *lbl_8013558C __asm__("lbl_8013558C");
extern TFLOAT lbl_80136C44 __asm__("lbl_80136C44");

TClass *AProjectileGroundEruption::GetClass() const { return &ms_oClass; }
TObject *AProjectileGroundEruption::CreateTObject() { return (TObject *)new AProjectileGroundEruption(); }
TObject *AProjectileGroundEruption::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileGroundEruption(); }
void AProjectileGroundEruption::InitialiseClass() {}
void AProjectileGroundEruption::DeinitialiseClass() {}
TClass AProjectileGroundEruption::ms_oClass("AProjectileGroundEruption", &AGenericProjectile::ms_oClass, AProjectileGroundEruption::CreateTObject, AProjectileGroundEruption::CreateTObjectInPlace,
                       AProjectileGroundEruption::InitialiseClass, AProjectileGroundEruption::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileGroundEruption), 16);

AProjectileGroundEruption::AProjectileGroundEruption(const TCHAR *a_szEffect, TINT a_iType)
    : AGenericProjectile(a_iType, new AProjectileSphereCollision(this, 0.279f, -0x93, 0)), m_iEffect(0), m_fDistance(0.0f), m_bStopped(TFALSE)
{
    for (TINT i = 0; i < NUM_EFFECTS; i++)
        m_aEffects[i].Initialize(a_szEffect);
}

AProjectileGroundEruption::~AProjectileGroundEruption() {}

void AProjectileGroundEruption::Activate(ABaseEntity *a_pOwner)
{
    AGenericProjectile::Activate(a_pOwner);
    m_uiFlags |= 1;
    m_fDistance = 1.0f;
    m_bStopped = TFALSE;
    m_iEffect = 0;
}

void AProjectileGroundEruption::Deactivate(TBOOL a_bExplode)
{
    if (a_bExplode) {
        APlayerEntity *apPlayers[4];
        ATurfGruntMelee *pOwner = (ATurfGruntMelee *)m_pOwner;
        lbl_8013558C->GetCharacters(apPlayers);
        TFLOAT fRange = pOwner->Unk7F0DD5F8();
        TFLOAT fRangeSq = fRange * fRange;
        for (TINT i = 0; i < 4; i++) {
            if (apPlayers[i] != TNULL && IsFlag4((ABaseEntity *)apPlayers[i])) {
                if (TVector4::DistanceSq(m_vPosition, ((ABaseEntity *)apPlayers[i])->m_oMatrix.GetTranslation()) <= fRangeSq)
                    Damage((ABaseEntity *)apPlayers[i]);
            }
        }
    }
    AGenericProjectile::Deactivate(a_bExplode);
}

void AProjectileGroundEruption::Tick(TFLOAT a_fDeltaTime)
{
    AGenericProjectile::Tick(a_fDeltaTime);
    TBOOL bFinished = m_aEffects[m_iEffect].IsPlaying();
    if ((m_uiFlags & 1) || bFinished)
        m_uiFlags |= 1;
    else
        m_uiFlags &= ~1;
    for (TINT i = 0; i < NUM_EFFECTS; i++)
        m_aEffects[i].Update(a_fDeltaTime);
    if (!m_bStopped) {
        if (m_fTimeLeft < 0.0f) {
            Stop(1);
        } else if (!FollowGround(a_fDeltaTime)) {
            Stop(0);
        } else {
            Erupt();
            m_fTimeLeft -= a_fDeltaTime;
        }
    }
}

// Turns along the ground below it; TFALSE where there is none.
TBOOL AProjectileGroundEruption::FollowGround(TFLOAT a_fDeltaTime)
{
    const TFLOAT fMaxDistance = 0.1f;
    static TVector4 s_vHalfSize(0.279f, 0.279f, 0.279f);
    ACollisionManager2 *pWorld = lbl_80135258;
    TFLOAT fDistance = fMaxDistance;
    TVector4 vNormal;
    TFLOAT fUnk;
    if (pWorld->CollideSweptAABB(GetPosition(), s_vHalfSize, TVector4::VEC_POSY, fDistance, vNormal, 0.0f, fUnk,
                                  (m_pOwner)->GetCollisionObject(), 0, 0, 64, 39) &&
        vNormal.y <= -lbl_80136C44) {
        TVector4 vVelocity = m_vVelocity;
        TFLOAT fSpeed = vVelocity.Magnitude();
        m_fDistance += fSpeed * a_fDeltaTime;
        TVector4 vRight;
        vRight.CrossProduct(vNormal, vVelocity);
        vVelocity.CrossProduct(vRight, vNormal);
        vVelocity.Normalise();
        vVelocity.Multiply(fSpeed);
        SetVelocity(vVelocity);
        return TTRUE;
    }
    return TFALSE;
}

// Starts the next effect if it has moved far enough.
void AProjectileGroundEruption::Erupt()
{
    if (m_fDistance > 1.0f) {
        TMatrix44 oMatrix;
        GetMatrix(oMatrix);
        m_iEffect++;
        if (m_iEffect >= NUM_EFFECTS)
            m_iEffect = 0;
        m_aEffects[m_iEffect].TriggerEffect(oMatrix);
        m_fDistance -= 1.0f;
    }
}

void AProjectileGroundEruption::OnHitPlayer(AProjectileHit *a_pHit)
{
    AGenericProjectile::HitEntity(a_pHit);
    if (!m_bStopped)
        Stop(1);
}

void AProjectileGroundEruption::Stop(TBOOL a_bExplode)
{
    m_bStopped = TTRUE;
    m_vVelocity = TVector4::VEC_ZERO;
    m_vAcceleration = TVector4::VEC_ZERO;
    Deactivate(a_bExplode);
}

TFLOAT AProjectileGroundEruption::UnkStripped() { return -1.0f; }
