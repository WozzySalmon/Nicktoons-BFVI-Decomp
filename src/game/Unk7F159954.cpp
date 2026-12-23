// AProjectileSavageCabbage, the ball that the savage cabbage spits, with a
// shadow under it.
// A copy of the table of TUnk7F0909E0 is here too.
#pragma implementation "TUnk7F0909E0.h"

#include <new>
#include "toshi/TTextureNames.h"
#include "game/ABaseEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/AGenericProjectile.h"
#include "game/AModelInstance.h"
#include "game/APlayerEntity.h"
#include "game/ASavageCabbage.h"
#include "game/TUnk7F07DB04.h"
#include "game/AAttackMessage.h"
#include "game/TUnk80135530.h"
#include "toshi/TMath.h"
#include "toshi/TModelManager.h"

extern TModelManager *lbl_80135124 __asm__("lbl_80135124");
extern const TFLOAT g_fEpsilon __asm__("lbl_80136CD4");
extern const TFLOAT g_fHalfPi __asm__("lbl_80136CB0");
extern "C" TFLOAT fn_7F1E8EE8(TFLOAT a_fValue); // tan

TMatrix44 lbl_800CF6C0(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);
TMatrix44 lbl_800CF700(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);
TMatrix44 lbl_800CF740(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);
TMatrix44 lbl_800CF780(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);

class AProjectileSavageCabbage : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileSavageCabbage();
    virtual ~AProjectileSavageCabbage();

    virtual void Activate(ABaseEntity *a_pOwner);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Deactivate(TBOOL a_bExplode);
    virtual void OnHitWorld(TUnk7F15C448Result *a_pHit);
    virtual void OnHitPlayer(TUnk7F15C448Result *a_pHit);

    // Puts the model where the projectile is.
    void UpdateModel();
    // Looks for the ground under it, and puts the shadow there.
    void UpdateShadow();
    TBOOL PlaceShadow(TUnk7F082750 *a_pGround, TFLOAT a_fDistance);

    TFLOAT m_fBlastRadius;     // 0x2E0
    AModelInstance *m_pModel;  // 0x2E4
    AModelInstance *m_pShadow; // 0x2E8
    TVector4 m_vShadow;        // 0x2F0: where the shadow was last put
};

static inline TFLOAT DegToRad(TFLOAT a_fDeg) { return a_fDeg * 0.017453294f; }

// After the class: the copy of its table comes before the class's.
#include "game/TUnk7F0909E0.h"

TDEFINE_CLASS(AProjectileSavageCabbage, AGenericProjectile, 0x10000, 16);

// How far the shadow leans at most.
static const TFLOAT s_fMaxShadowSlope = DegToRad(50.0f);

AProjectileSavageCabbage::AProjectileSavageCabbage()
    : AGenericProjectile(17, new TUnk7F15C758(this, 0.279f, -0x93, 0)), m_fBlastRadius(2.0f), m_pModel(TNULL), m_pShadow(TNULL),
      m_vShadow(TVector4::VEC_ZERO)
{
    m_pModel = lbl_80135124->CreateModelInstance("seedped.trb", 1);
    m_pModel->SetVisible(TFALSE);
    m_pShadow = lbl_80135124->CreateModelInstance("data/common/Fx_Shadow.trb", 1);
    m_pShadow->SetScale(1.5f);
    m_pShadow->SetVisible(TFALSE);
}

AProjectileSavageCabbage::~AProjectileSavageCabbage()
{
    lbl_80135124->DestroyModelInstance(m_pModel);
    lbl_80135124->DestroyModelInstance(m_pShadow);
    m_pModel = TNULL;
}

void AProjectileSavageCabbage::Activate(ABaseEntity *a_pOwner)
{
    AGenericProjectile::Activate(a_pOwner);
    m_pModel->SetVisible(TTRUE);
    m_pModel->Update(0.1f);
    UpdateModel();
    m_pShadow->SetVisible(TTRUE);
}

void AProjectileSavageCabbage::Deactivate(TBOOL a_bExplode)
{
    m_pModel->SetVisible(TFALSE);
    m_pShadow->SetVisible(TFALSE);
    AGenericProjectile::Deactivate(a_bExplode);
}

void AProjectileSavageCabbage::Tick(TFLOAT a_fDeltaTime)
{
    AGenericProjectile::Tick(a_fDeltaTime);
    UpdateModel();
    UpdateShadow();
}

void AProjectileSavageCabbage::UpdateModel()
{
    TMatrix44 oTransform;
    GetMatrix(oTransform);
    m_pModel->SetMatrix(oTransform * lbl_800CF780);
}

void AProjectileSavageCabbage::OnHitWorld(TUnk7F15C448Result *a_pHit)
{
    Deactivate(TTRUE);
    TUINT32 uiCount;
    TUnk7F0C4B38Result *pResults = lbl_80135530->Unk7F0C6D70(GetPosition(), m_fBlastRadius, &uiCount, TNULL, TTRUE, 500, 0, TTRUE);
    ASavageCabbage *pOwner = (ASavageCabbage *)m_pOwner;
    AEntityIOPacket oPacket(32, TNULL);
    for (TUINT32 i = 0; i < uiCount; i++) {
        const ASavageCabbage::Spit &rcSpit = pOwner->m_oSpit;
        TUnk7F15AC88Hit oHit(GetPosition(), 0, rcSpit.m_iRecoil, TVector4::VEC_ZERO, rcSpit.m_fUnk08);
        oPacket.m_pUnk4 = &oHit;
        pResults[i].m_pEntity->HandleEntityIO(m_pOwner, oPacket);
        APlayerEntity *pPlayer = (APlayerEntity *)pResults[i].m_pEntity;
        if ((pPlayer->GetFlags() & 0x10) && pPlayer->m_pEntry)
            pOwner->Unk7F0F7298(pPlayer);
    }
}

void AProjectileSavageCabbage::OnHitPlayer(TUnk7F15C448Result *a_pHit)
{
    Deactivate(TTRUE);
    TUINT32 uiCount;
    TUnk7F0C4B38Result *pResults = lbl_80135530->Unk7F0C6D70(GetPosition(), m_fBlastRadius, &uiCount, TNULL, TTRUE, 500, 0, TTRUE);
    ASavageCabbage *pOwner = (ASavageCabbage *)m_pOwner;
    AEntityIOPacket oPacket(32, TNULL);
    for (TUINT32 i = 0; i < uiCount; i++) {
        const ASavageCabbage::Spit &rcSpit = pOwner->m_oSpit;
        TUnk7F15AC88Hit oHit(GetPosition(), 0, rcSpit.m_iRecoil, TVector4::VEC_ZERO, rcSpit.m_fUnk08);
        oPacket.m_pUnk4 = &oHit;
        pResults[i].m_pEntity->HandleEntityIO(m_pOwner, oPacket);
        APlayerEntity *pPlayer = (APlayerEntity *)pResults[i].m_pEntity;
        if ((pPlayer->GetFlags() & 0x10) && pPlayer->m_pEntry)
            pOwner->Unk7F0F7298(pPlayer);
    }
}

void AProjectileSavageCabbage::UpdateShadow()
{
    if (m_pModel->IsFlagged(AModelInstance::FLAG_Visible)) {
        TVector4 vPosition = GetPosition();
        if (TMath::Abs(m_vShadow.x - vPosition.x) > g_fEpsilon || TMath::Abs(m_vShadow.z - vPosition.z) > g_fEpsilon ||
            TMath::Abs(m_vShadow.y - vPosition.y) > g_fEpsilon) {
            m_vShadow = vPosition;
            m_pShadow->SetVisible(TTRUE);
            TUnk7F0909E0 oFunctor;
            TUnk7F081930Items oHits;
            TFLOAT fDistance = 30.0f;
            TUnk7F082750 *pGround = TUnk7F07DB04::GetSingleton()->Unk7F07C9F4(vPosition + TVector4::VEC_NEGY * 0.1f, TVector4::VEC_POSY, fDistance,
                                                                             &oHits, TNULL, &oFunctor, 0, -0xB1, 4);
            if (!PlaceShadow(pGround, fDistance))
                m_pShadow->SetVisible(TFALSE);
        }
    }
}

TBOOL AProjectileSavageCabbage::PlaceShadow(TUnk7F082750 *a_pGround, TFLOAT a_fDistance)
{
    if (a_pGround) {
        TVector4 vNormal = TVector4::VEC_NEGY;
        if (a_pGround->m_iType == 0)
            vNormal = TVector4::VEC_NEGY;
        TMatrix44 oTransform = TMatrix44::IDENTITY;
        oTransform.SetTranslation(GetPosition());
        vNormal.ClampLengthXZ(vNormal.y * fn_7F1E8EE8(g_fHalfPi - s_fMaxShadowSlope));
        vNormal.Normalise();
        oTransform.LookAtDirection(vNormal, TVector4::VEC_NEGY);
        oTransform.Unk7F293218(-g_fHalfPi);
        m_pShadow->SetMatrix(oTransform);
        TVector4 vPosition = m_vShadow + TVector4::VEC_POSY * (a_fDistance - 0.1f);
        vPosition.y += -0.02f;
        m_pShadow->Unk7F0268FC(vPosition);
        return TTRUE;
    }
    return TFALSE;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AProjectileSavageCabbage_Stripped()
{
    return -1.0f;
}
