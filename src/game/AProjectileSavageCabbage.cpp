// AProjectileSavageCabbage, the ball that the savage cabbage spits, with a
// shadow under it.
// A copy of the table of AShadowGroundFunctor is here too.
#pragma implementation "AShadowGroundFunctor.h"

#include <new>
#include "toshi/TTextureNames.h"
#include "game/ABaseEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/AProjectileSavageCabbage.h"
#include "game/AModelInstance.h"
#include "game/APlayerEntity.h"
#include "game/ASavageCabbage.h"
#include "game/ACollisionManager2.h"
#include "game/AAttackMessage.h"
#include "game/AEntityHash.h"
#include "toshi/TMath.h"
#include "game/AModelFactory.h"

extern const TFLOAT g_fEpsilon;
extern const TFLOAT g_fHalfPi;
extern "C" TFLOAT tanf(TFLOAT a_fValue); // tan

TMatrix44 g_mCabbageProjectileTurnX(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);
TMatrix44 g_mCabbageProjectileTurnY(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);
TMatrix44 g_mCabbageProjectileTurnXBack(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);
TMatrix44 g_mCabbageProjectileTurnXY(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);

static inline TFLOAT DegToRad(TFLOAT a_fDeg) { return a_fDeg * 0.017453294f; }

// After the class: the copy of its table comes before the class's.
#include "game/AShadowGroundFunctor.h"

TDEFINE_CLASS(AProjectileSavageCabbage, AGenericProjectile, 0x10000, 16);

// How far the shadow leans at most.
static const TFLOAT s_fMaxShadowSlope = DegToRad(50.0f);

AProjectileSavageCabbage::AProjectileSavageCabbage()
    : AGenericProjectile(17, new AProjectileSphereCollision(this, 0.279f, -0x93, 0)), m_fBlastRadius(2.0f), m_pModel(TNULL), m_pShadow(TNULL),
      m_vShadow(TVector4::VEC_ZERO)
{
    m_pModel = AModelFactory::ms_pSingleton->CreateInstance("seedped.trb", 1);
    m_pModel->SetVisible(TFALSE);
    m_pShadow = AModelFactory::ms_pSingleton->CreateInstance("data/common/Fx_Shadow.trb", 1);
    SetScale(m_pShadow, 1.5f);
    m_pShadow->SetVisible(TFALSE);
}

AProjectileSavageCabbage::~AProjectileSavageCabbage()
{
    AModelFactory::ms_pSingleton->DestroyInstance(m_pModel);
    AModelFactory::ms_pSingleton->DestroyInstance(m_pShadow);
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
    m_pModel->SetMatrix(oTransform * g_mCabbageProjectileTurnXY);
}

void AProjectileSavageCabbage::OnHitWorld(AProjectileHit *a_pHit)
{
    Deactivate(TTRUE);
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(GetPosition(), m_fBlastRadius, &uiCount, TNULL, TTRUE, 500, 0, TTRUE);
    ASavageCabbage *pOwner = (ASavageCabbage *)m_pOwner;
    AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_TrapAttack, TNULL);
    for (TUINT32 i = 0; i < uiCount; i++) {
        const ASavageCabbage::Spit &rcSpit = pOwner->m_oSpit;
        ASimpleAttackMessage oHit(GetPosition(), 0, rcSpit.m_iRecoil, TVector4::VEC_ZERO, rcSpit.m_fBindTime);
        oPacket.m_pData = &oHit;
        pResults[i].m_pEntity->HandleEntityIO(m_pOwner, oPacket);
        APlayerEntity *pPlayer = (APlayerEntity *)pResults[i].m_pEntity;
        if ((pPlayer->GetFlags() & AEntityFlags::FLAG_Player) && pPlayer->m_pEntry)
            pOwner->Catch(pPlayer);
    }
}

void AProjectileSavageCabbage::OnHitPlayer(AProjectileHit *a_pHit)
{
    Deactivate(TTRUE);
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(GetPosition(), m_fBlastRadius, &uiCount, TNULL, TTRUE, 500, 0, TTRUE);
    ASavageCabbage *pOwner = (ASavageCabbage *)m_pOwner;
    AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_TrapAttack, TNULL);
    for (TUINT32 i = 0; i < uiCount; i++) {
        const ASavageCabbage::Spit &rcSpit = pOwner->m_oSpit;
        ASimpleAttackMessage oHit(GetPosition(), 0, rcSpit.m_iRecoil, TVector4::VEC_ZERO, rcSpit.m_fBindTime);
        oPacket.m_pData = &oHit;
        pResults[i].m_pEntity->HandleEntityIO(m_pOwner, oPacket);
        APlayerEntity *pPlayer = (APlayerEntity *)pResults[i].m_pEntity;
        if ((pPlayer->GetFlags() & AEntityFlags::FLAG_Player) && pPlayer->m_pEntry)
            pOwner->Catch(pPlayer);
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
            AShadowGroundFunctor oFunctor;
            ACollisionRayHits oHits;
            TFLOAT fDistance = 30.0f;
            ACollisionObject *pGround = ACollisionManager2::GetSingleton()->CollideRay(vPosition + TVector4::VEC_NEGY * 0.1f, TVector4::VEC_POSY, fDistance,
                                                                             &oHits, TNULL, &oFunctor, 0, -0xB1, 4);
            if (!PlaceShadow(pGround, fDistance))
                m_pShadow->SetVisible(TFALSE);
        }
    }
}

TBOOL AProjectileSavageCabbage::PlaceShadow(ACollisionObject *a_pGround, TFLOAT a_fDistance)
{
    if (a_pGround) {
        TVector4 vNormal = TVector4::VEC_NEGY;
        if (a_pGround->m_iType == 0)
            vNormal = TVector4::VEC_NEGY;
        TMatrix44 oTransform = TMatrix44::IDENTITY;
        oTransform.SetTranslation(GetPosition());
        vNormal.ClampLengthXZ(vNormal.y * tanf(g_fHalfPi - s_fMaxShadowSlope));
        vNormal.Normalise();
        oTransform.LookAtDirection(vNormal, TVector4::VEC_NEGY);
        oTransform.RotateX2(-g_fHalfPi);
        m_pShadow->SetMatrix(oTransform);
        TVector4 vPosition = m_vShadow + TVector4::VEC_POSY * (a_fDistance - 0.1f);
        vPosition.y += -0.02f;
        m_pShadow->SetPosition(vPosition);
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
