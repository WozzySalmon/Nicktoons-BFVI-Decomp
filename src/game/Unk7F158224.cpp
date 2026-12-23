// Unit 0x7F158224-0x7F158A78: AProjectileGroundEruption, a line of eruptions
// that runs along the ground.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "game/ABaseEntity.h"
#include "game/AGenericProjectile.h"
#include "game/TUnk7F07DB04.h"
#include "game/AFXCompositionInstance.h"
#include "game/TUnk7F0CFlags.h"
#include "game/TUnk7F15C758.h"
#include "game/TUnk8013558C.h"

class ATurfGruntMelee : public ABaseEntity {
public:
    // How far its eruption reaches.
    TFLOAT Unk7F0DD5F8();
};

inline TBOOL IsFlag4(const ABaseEntity *a_pEntity)
{
    TBOOL bFlag = TTRUE;
    if (!(((TUnk7F0CFlags *)a_pEntity->m_pFlags)->m_uFlags & 4))
        bFlag = TFALSE;
    return bFlag;
}

class AProjectileGroundEruption : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    enum { NUM_EFFECTS = 5 };

    AProjectileGroundEruption(const TCHAR *a_szEffect = "FXC_TurfGruntMelee", TINT a_iType = 5);
    virtual ~AProjectileGroundEruption();
    virtual void Unk03(void *a_pOwner);
    virtual void Unk05(TINT a_iUnk);
    virtual void Unk04(TFLOAT a_fDeltaTime);
    virtual void Unk08(void *a_pHit);

    TBOOL FollowGround(TFLOAT a_fDeltaTime);
    void Erupt();
    void Stop(TINT a_iUnk);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    AFXCompositionInstance m_aEffects[NUM_EFFECTS]; // 0x2E0
    TINT m_iEffect;                       // 0x6F0: the last one started
    TFLOAT m_fTimeLeft;                   // 0x6F4
    TFLOAT m_fDistance;                   // 0x6F8: since the last eruption
    TBOOL m_bStopped;                     // 0x6FC
    TUINT8 m_aUnk700[0x10];
};

extern TUnk7F07DB04 *lbl_80135258 __asm__("lbl_80135258");
extern TUnk8013558C *lbl_8013558C __asm__("lbl_8013558C");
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
    : AGenericProjectile(a_iType, new TUnk7F15C758(this, 0.279f, -0x93, 0)), m_iEffect(0), m_fDistance(0.0f), m_bStopped(TFALSE)
{
    for (TINT i = 0; i < NUM_EFFECTS; i++)
        m_aEffects[i].Initialize(a_szEffect);
}

AProjectileGroundEruption::~AProjectileGroundEruption() {}

void AProjectileGroundEruption::Unk03(void *a_pOwner)
{
    AGenericProjectile::Unk03(a_pOwner);
    m_bUnk04 |= 1;
    m_fDistance = 1.0f;
    m_bStopped = TFALSE;
    m_iEffect = 0;
}

void AProjectileGroundEruption::Unk05(TINT a_iUnk)
{
    if (a_iUnk) {
        APlayerEntity *apPlayers[4];
        ATurfGruntMelee *pOwner = (ATurfGruntMelee *)m_pUnk08;
        lbl_8013558C->Unk7F10E480(apPlayers);
        TFLOAT fRange = pOwner->Unk7F0DD5F8();
        TFLOAT fRangeSq = fRange * fRange;
        for (TINT i = 0; i < 4; i++) {
            if (apPlayers[i] != TNULL && IsFlag4((ABaseEntity *)apPlayers[i])) {
                if (!(TVector4::DistanceSq(m_vUnk20, ((ABaseEntity *)apPlayers[i])->m_oMatrix.GetTranslation()) > fRangeSq))
                    Unk7F15D4B8(apPlayers[i]);
            }
        }
    }
    AGenericProjectile::Unk05(a_iUnk);
}

void AProjectileGroundEruption::Unk04(TFLOAT a_fDeltaTime)
{
    AGenericProjectile::Unk04(a_fDeltaTime);
    TBOOL bFinished = m_aEffects[m_iEffect].IsPlaying();
    if ((m_bUnk04 & 1) || bFinished)
        m_bUnk04 |= 1;
    else
        m_bUnk04 &= ~1;
    for (TINT i = 0; i < NUM_EFFECTS; i++)
        m_aEffects[i].Update(a_fDeltaTime);
    if (!m_bStopped) {
        if (!(m_fTimeLeft >= 0.0f)) {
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
    TUnk7F07DB04 *pWorld = lbl_80135258;
    TFLOAT fDistance = fMaxDistance;
    TVector4 vNormal;
    TFLOAT fUnk;
    if (pWorld->Unk7F07C420(GetPosition(), s_vHalfSize, TVector4::VEC_POSY, 0.0f, fDistance, vNormal, &fUnk,
                                  ((ABaseEntity *)m_pUnk08)->Unk7F0EE788(), 0, 0, 64, 39) &&
        !(vNormal.y > -lbl_80136C44)) {
        TVector4 vVelocity = m_vUnk30;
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
    if (!(m_fDistance <= 1.0f)) {
        TMatrix44 oMatrix;
        GetMatrix(oMatrix);
        m_iEffect++;
        if (m_iEffect >= NUM_EFFECTS)
            m_iEffect = 0;
        m_aEffects[m_iEffect].TriggerEffect(oMatrix);
        m_fDistance -= 1.0f;
    }
}

void AProjectileGroundEruption::Unk08(void *a_pHit)
{
    AGenericProjectile::Unk7F15D494(a_pHit);
    if (!m_bStopped)
        Stop(1);
}

void AProjectileGroundEruption::Stop(TINT a_iUnk)
{
    m_bStopped = TTRUE;
    m_vUnk30 = TVector4::VEC_ZERO;
    m_vUnk40 = TVector4::VEC_ZERO;
    Unk05(a_iUnk);
}

TFLOAT AProjectileGroundEruption::UnkStripped() { return -1.0f; }
