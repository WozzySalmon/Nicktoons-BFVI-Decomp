// Unit 0x7F11C888-0x7F11E940: APropCatapult.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/T2GUITextureSectionManager.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "toshi/TQuaternion.h"
#include "toshi/TStringManager.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"
#include "game/ACamera.h"
#include "game/AEntityComponents.h"
#include "game/AEntityModelComponent.h"
#include "game/AEntityParams.h"
#include "game/AModelFactory.h"
#include "game/AModelInstance.h"
#include "game/AProjectileCoconutNuke.h"
#include "game/AProjectileManager.h"
#include "game/APropCatapult.h"
#include "game/ARenderer.h"
#include "game/TUnk7F07A048.h"
#include "game/TUnk7F07DB04.h"
#include "game/TUnk7F082750.h"
#include "game/TUnk7F0CFlags.h"
#include "game/TUnk80135134.h"
#include "game/TUnk80135250.h"
#include "game/TUnk80135760.h"

static inline TFLOAT DegToRad(TFLOAT a_fDeg) { return a_fDeg * 0.017453294f; }

static const TCHAR *s_aszAmmoNodes[APropCatapult::NUM_AMMO] = { "locator_coconuke02", "locator_coconuke03", "locator_coconuke04" };

// The data of packet 20.
struct UseData {
    UseData(TINT a_iUse) : m_iUse(a_iUse) {}

    TINT m_iUse; // 0x0: 0 for fire, 5 when a player gets in, 6 when they get out
};

// Whether a player has the first crosshair.
static TBOOL s_bCrosshairUsed = TFALSE;

TDEFINE_CLASS(APropCatapult, AProp, 0x10000, 16);

static inline TUINT32 MakeColour(TUINT32 a_uiR, TUINT32 a_uiG, TUINT32 a_uiB, TUINT32 a_uiA)
{
    return (a_uiR << 24) | (a_uiG << 16) | (a_uiB << 8) | a_uiA;
}

// The crosshairs' colours: the first is yellow, the second green.
static TUINT32 s_auiCrosshairColours[2] = { MakeColour(0xF9, 0xC6, 0x3F, 0xFF), MakeColour(0x19, 0x9B, 0x3F, 0xFF) };

APropCatapult::APropCatapult()
    : m_fHorizontalRange(-1.0f), m_fHorizontalSpeed(-1.0f), m_fVerticalSpeed(-1.0f), m_fVerticalRangeMin(-1.0f), m_fVerticalRangeMax(-1.0f),
      m_iPlayerNode(-1), m_iCoconukeNode(-1), m_pBaseModel(TNULL), m_pAmmoModel(TNULL), m_bDestroyable(TFALSE), m_bHasExplosion(TFALSE),
      m_pUser(TNULL), m_bHasAmmo(TTRUE), m_bOwnNodes(TTRUE), m_fNoUseTime(0.0f), m_fTurn(0.0f), m_fTilt(0.0f), m_fHorizontalAngle(0.0f),
      m_fVerticalAngle(0.0f), m_fFireSpeed(-1.0f), m_fReload(0.0f), m_fReloadSpeed(-1.0f), m_vTarget(0.0f, 0.0f, 0.0f, 1.0f),
      m_iCrosshair(-1), m_pIcon(TNULL)
{
    SetState(STATE_Free);
    for (TINT i = 0; i < NUM_AMMO; i++) {
        m_apModels[i] = TNULL;
        m_aiNodes[i] = -1;
    }
    TUnk7F18BD34 *pRoot = lbl_80135760->GetRootElement();
    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection("bg1");
    m_oCrosshair.Unk7F18DC94(32.0f, 32.0f);
    m_oCrosshair.SetColour(s_auiCrosshairColours[0]);
    m_oCrosshair.Hide();
    m_oCrosshair.SetAnchors(0, 4);
    m_oCrosshair.Unk7F18DCA0(pSection, TFALSE);
    pRoot->AddChildHead(&m_oCrosshair);
}

APropCatapult::~APropCatapult()
{
    m_oCrosshair.RemoveSelf();
    AModelFactory::ms_pSingleton->DestroyInstance(m_pBaseModel);
    m_pBaseModel = TNULL;
    AModelFactory::ms_pSingleton->DestroyInstance(m_pAmmoModel);
    m_pAmmoModel = TNULL;
    for (TINT i = 0; i < NUM_AMMO; i++) {
        AModelFactory::ms_pSingleton->DestroyInstance(m_apModels[i]);
        m_apModels[i] = TNULL;
    }
}

void APropCatapult::ProcessParams(AEntityParams *a_pParams)
{
    AProp::ProcessParams(a_pParams);
    Unk7F0CBF2C();
    Unk7F0CC010();
    AModelInstance *pInstance = GetModelComponent()->m_pModelInstance;
    m_iPlayerNode = pInstance->GetNode("locator_player");
    m_iCoconukeNode = pInstance->GetNode("locator_coconuke");
    a_pParams->Unk7F0C8E44(&m_fHorizontalRange, "HorizontalRange");
    if (m_fHorizontalRange == -1.0f)
        m_fHorizontalRange = GetHorizontalRange();
    m_fHorizontalRange = DegToRad(m_fHorizontalRange);
    a_pParams->Unk7F0C8E44(&m_fHorizontalSpeed, "HorizontalSpeed");
    if (m_fHorizontalSpeed == -1.0f)
        m_fHorizontalSpeed = GetHorizontalSpeed();
    m_fHorizontalSpeed = DegToRad(m_fHorizontalSpeed);
    a_pParams->Unk7F0C8E44(&m_fVerticalRangeMin, "VerticalRangeMin");
    if (m_fVerticalRangeMin == -1.0f)
        m_fVerticalRangeMin = GetVerticalRangeMin();
    m_fVerticalRangeMin = -DegToRad(m_fVerticalRangeMin);
    a_pParams->Unk7F0C8E44(&m_fVerticalRangeMax, "VerticalRangeMax");
    if (m_fVerticalRangeMax == -1.0f)
        m_fVerticalRangeMax = GetVerticalRangeMax();
    m_fVerticalRangeMax = DegToRad(m_fVerticalRangeMax);
    a_pParams->Unk7F0C8E44(&m_fVerticalSpeed, "VerticalSpeed");
    if (m_fVerticalSpeed == -1.0f)
        m_fVerticalSpeed = GetVerticalSpeed();
    m_fVerticalSpeed = DegToRad(m_fVerticalSpeed);
    a_pParams->Unk7F0C8E44(&m_fFireSpeed, "FireSpeed");
    if (m_fFireSpeed == -1.0f)
        m_fFireSpeed = GetFireSpeed();
    a_pParams->Unk7F0C8E44(&m_fGravity, "Gravity");
    if (m_fGravity == -1.0f)
        m_fGravity = GetGravity();
    a_pParams->Unk7F0C8E44(&m_fCollisionRadius, "CocoNukeCollisionRadius");
    if (m_fCollisionRadius == -1.0f)
        m_fCollisionRadius = GetCollisionRadius();
    a_pParams->Unk7F0C8E44(&m_fReloadSpeed, "ReloadSpeed");
    if (m_fReloadSpeed == -1.0f)
        m_fReloadSpeed = GetReloadSpeed();
    const TCHAR *szBaseMesh = TNULL;
    a_pParams->Unk7F0C910C(&szBaseMesh, "BaseMesh");
    m_pBaseModel = AModelFactory::ms_pSingleton->CreateInstance(szBaseMesh, TTRUE);
    m_pBaseModel->SetMatrix(TMatrix44::IDENTITY);
    for (TINT i = 0; i < NUM_AMMO; i++) {
        m_apModels[i] = AModelFactory::ms_pSingleton->CreateInstance(GetAmmoModel(), TTRUE);
        m_apModels[i]->SetMatrix(TMatrix44::IDENTITY);
    }
    m_pAmmoModel = AModelFactory::ms_pSingleton->CreateInstance(GetAmmoModel(), TTRUE);
    m_pAmmoModel->SetMatrix(TMatrix44::IDENTITY);
    const TCHAR *szExplosion;
    a_pParams->Unk7F0C910C(&szExplosion, "ExplosionFX");
    a_pParams->Unk7F0C8EF8(&m_bDestroyable, "DestroyableByEnemy");
    if (TStringManager::String8Length(szExplosion) != 0) {
        m_oExplosionFX.Initialize(szExplosion);
        m_bHasExplosion = TTRUE;
    }
}

void APropCatapult::PostCreate()
{
    AProp::PostCreate();
    m_oStartMatrix = m_oMatrix;
    m_pBaseModel->SetMatrix(m_oStartMatrix);
    m_pBaseModel->SetVisible(TFALSE);
    TINT iPivot = m_pBaseModel->GetNode("locator_pivot_top");
    m_pBaseModel->GetBoneMatrix(iPivot, &m_oStartMatrix);
    GetModelComponent()->SetTransform(GetTransform());

    AModelInstance *pInstance = GetModelComponent()->m_pModelInstance;
    TBOOL bFound = TTRUE;
    for (TINT i = 0; i < NUM_AMMO; i++) {
        m_aiNodes[i] = pInstance->GetNode(s_aszAmmoNodes[i]);
        if (m_aiNodes[i] == -1) {
            bFound = TFALSE;
            break;
        }
    }
    if (!bFound) {
        for (TINT j = 0; j < NUM_AMMO; j++) {
            m_aiNodes[j] = m_pBaseModel->GetNode(s_aszAmmoNodes[j]);
            m_bOwnNodes = TFALSE;
        }
    }
    TMatrix44 oMatrix;
    pInstance->GetBoneMatrix(m_iCoconukeNode, &oMatrix);
    m_pAmmoModel->Unk7F0268FC(oMatrix.GetTranslation());
    m_pAmmoModel->SetVisible(TFALSE);
    if (m_bOwnNodes)
        pInstance = GetModelComponent()->m_pModelInstance;
    else
        pInstance = m_pBaseModel;
    for (TINT k = 0; k < NUM_AMMO; k++) {
        m_apModels[k]->SetVisible(TTRUE);
        pInstance->GetBoneMatrix(m_aiNodes[k], &oMatrix);
        m_apModels[k]->Unk7F0268FC(oMatrix.GetTranslation());
    }
    InitAmmo();
    GetCollisionObject()->m_uiFlags80 &= ~TUnk7F082750::FLAG_ORIENTED;
}

void APropCatapult::InitAmmo()
{
    AProjectileManager::GetSingleton()->InitPool(PROJECTILETYPE_CoconutNuke, 16);
}

void APropCatapult::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);
    if (GetState() == STATE_Fire && GetTimeInState() >= GetPoseController()->GetPoseLength(STATE_Fire)) {
        SetState(STATE_Loaded);
        if (m_pUser)
            m_pAmmoModel->SetVisible(TTRUE);
        NextAmmo();
    }
    UpdateAim(a_fDeltaTime);
    UpdateAmmo(a_fDeltaTime);
    if (m_pUser)
        MoveUser();
    if (m_fNoUseTime > 0.0f)
        m_fNoUseTime -= a_fDeltaTime;
    m_oExplosionFX.Update(a_fDeltaTime);
    UpdateCrosshair(a_fDeltaTime);
    ShowIcon(GetState() == STATE_Free && (GetFlags() & 0xE00) == 0x800 && IsFlagged(0x4));
}

void APropCatapult::SetPosition(const TVector4 &a_rcPosition)
{
    AProp::SetPosition(a_rcPosition);
    m_pBaseModel->Unk7F0268FC(a_rcPosition);
}

void APropCatapult::SetVisible(TBOOL a_bVisible)
{
    AProp::SetVisible(a_bVisible);
    m_pBaseModel->SetVisible(a_bVisible);
    for (TINT i = 0; i < NUM_AMMO; i++)
        m_apModels[i]->SetVisible(a_bVisible);
}

void APropCatapult::UpdateAim(TFLOAT a_fDeltaTime)
{
    m_fVerticalAngle -= m_fTilt * m_fVerticalSpeed * a_fDeltaTime;
    m_fHorizontalAngle += m_fTurn * m_fHorizontalSpeed * a_fDeltaTime;
    TFLOAT fHalfRange = m_fHorizontalRange * 0.5f;
    if (m_fHorizontalAngle > fHalfRange)
        m_fHorizontalAngle = fHalfRange;
    else if (m_fHorizontalAngle < -fHalfRange)
        m_fHorizontalAngle = -fHalfRange;
    if (m_fVerticalAngle > m_fVerticalRangeMax)
        m_fVerticalAngle = m_fVerticalRangeMax;
    else if (m_fVerticalAngle < m_fVerticalRangeMin)
        m_fVerticalAngle = m_fVerticalRangeMin;
    TMatrix44 oMatrix = m_oStartMatrix;
    oMatrix.Unk7F2932B8(m_fHorizontalAngle);
    oMatrix.Unk7F293218(m_fVerticalAngle);
    SetMatrix(oMatrix);
}

void APropCatapult::MoveUser()
{
    TMatrix44 oMatrix;
    GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iPlayerNode, &oMatrix);
    TVector4 vPosition = oMatrix.GetTranslation();
    m_pUser->SetMatrix(oMatrix);
    m_pUser->SetPosition(vPosition);
}

static inline void SetRotation(TMatrix44 &a_rMatrix, const TQuaternion &a_rcRotation) { a_rMatrix.SetFromQuaternion(a_rcRotation); }

void APropCatapult::UpdateAmmo(TFLOAT a_fDeltaTime)
{
    if (m_fReload > 0.0f) {
        m_fReload -= 1.0f / m_fReloadSpeed * a_fDeltaTime;
        if (m_fReload < 0.0f) {
            if (m_bHasAmmo)
                m_apModels[2]->SetVisible(TTRUE);
            m_fReload = 0.0f;
        }
    }
    AModelInstance *pInstance;
    if (m_bOwnNodes)
        pInstance = GetModelComponent()->m_pModelInstance;
    else
        pInstance = m_pBaseModel;
    // FRAMEGAP: the original's frame has two unused 16-byte slots before oNext
    // that no instruction touches; the rest matches.
    TMatrix44 oNext;
    TMatrix44 oMatrix;
    for (TINT i = 0; i < NUM_AMMO; i++) {
        pInstance->GetBoneMatrix(m_aiNodes[i], &oMatrix);
        if (m_fReload > 0.0f) {
            TVector4 vPosition = oMatrix.GetTranslation();
            TQuaternion qStart;
            TMatrix44::Unk7F293890(qStart, oMatrix);
            TQuaternion qRotation = qStart;
            if (i < NUM_AMMO - 1) {
                pInstance->GetBoneMatrix(m_aiNodes[i + 1], &oNext);
                TVector4 vNext = oNext.GetTranslation();
                vPosition.Lerp4(vNext, m_fReload);
                TQuaternion qNext;
                TMatrix44::Unk7F293890(qNext, oNext);
                TQuaternion::Slerp(qRotation, qStart, qNext, m_fReload);
            }
            SetRotation(oMatrix, qRotation);
            oMatrix.SetTranslation(vPosition);
        }
        m_apModels[i]->SetMatrix(oMatrix);
    }
    if (m_pUser) {
        GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iCoconukeNode, &oMatrix);
        m_pAmmoModel->Unk7F0268FC(oMatrix.GetTranslation());
    }
}

void APropCatapult::PreRenderUpdate()
{
    AProp::PreRenderUpdate();
    if (!IsFlagged(0x4)) {
        m_pBaseModel->SetVisible(TFALSE);
        for (TINT i = 0; i < NUM_AMMO; i++)
            m_apModels[i]->SetVisible(TFALSE);
    } else if ((GetFlags() & 0xE00) != 0x800) {
        m_pBaseModel->SetVisible(TFALSE);
    } else {
        m_pBaseModel->SetVisible(TTRUE);
    }
}

void APropCatapult::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (m_bDestroyable && a_rcPacket.m_iUnk0 == 6) {
        Explode();
        return;
    }
    if (a_rcPacket.m_iUnk0 == 10) {
        SetVisible(TTRUE);
        Unk7F0C2134(1);
        m_bHasAmmo = TTRUE;
        return;
    }
    if (!(a_pCaller->GetFlags() & 0x10))
        return;
    if (a_rcPacket.m_iUnk0 == 2 && m_pUser) {
        Release();
        return;
    }
    switch (GetState()) {
        case STATE_Free:
            if (a_rcPacket.m_iUnk0 == 2 && m_bHasAmmo == TTRUE && m_fNoUseTime <= 0.0f) {
                SetState(STATE_Loaded);
                m_pUser = a_pCaller;
                m_vUserStart = a_pCaller->GetPosition();
                UseData oUse(5);
                AEntityIOPacket oPacket(20, &oUse);
                m_pUser->HandleEntityIO(this, oPacket);
                MoveUser();
                m_pAmmoModel->SetVisible(TTRUE);
                if (s_bCrosshairUsed) {
                    m_iCrosshair = 2;
                    m_oCrosshair.SetColour(s_auiCrosshairColours[1]);
                } else {
                    m_iCrosshair = 1;
                    m_oCrosshair.SetColour(s_auiCrosshairColours[0]);
                    s_bCrosshairUsed = TTRUE;
                }
            }
            break;
        case STATE_Loaded:
            if (a_pCaller == m_pUser && a_rcPacket.m_iUnk0 == 20 && ((UseData *)a_rcPacket.m_pUnk4)->m_iUse == 0) {
                SetState(STATE_Fire);
                UseData oUse(0);
                AEntityIOPacket oPacket(20, &oUse);
                m_pUser->HandleEntityIO(this, oPacket);
                Fire();
                m_pAmmoModel->SetVisible(TFALSE);
            }
            break;
    }
}

void APropCatapult::Fire()
{
    TVector4 vVelocity = m_oMatrix.AsBasisVector4(BASISVECTOR_FORWARD) * m_fFireSpeed;
    vVelocity.w = 1.0f;
    AProjectileCoconutNuke *pNuke = (AProjectileCoconutNuke *)AProjectileManager::GetSingleton()->CreateProjectile(PROJECTILETYPE_CoconutNuke);
    if (pNuke) {
        TMatrix44 oMatrix;
        GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iCoconukeNode, &oMatrix);
        pNuke->SetPosition(oMatrix.GetTranslation());
        pNuke->m_uiProjectileFlags &= ~AGenericProjectile::FLAG_Collides;
        pNuke->Fire(m_pUser, m_fCollisionRadius);
        pNuke->SetVelocity(vVelocity);
        pNuke->SetAcceleration(TVector4(0.0f, m_fGravity, 0.0f));
        pNuke->m_uiProjectileFlags |= AGenericProjectile::FLAG_Collides | AGenericProjectile::FLAG_HasLifetime;
        pNuke->StartParticleEffect();
        pNuke->m_iAttackType = 16;
    }
}

void APropCatapult::Release()
{
    SetState(STATE_Free);
    m_pUser->SetMatrix(m_oStartMatrix);
    m_pUser->SetPosition(m_vUserStart);
    UseData oUse(6);
    AEntityIOPacket oPacket(20, &oUse);
    m_pUser->HandleEntityIO(this, oPacket);
    m_oCrosshair.SetVisible(TFALSE);
    if (m_iCrosshair == 1)
        s_bCrosshairUsed = TFALSE;
    m_iCrosshair = 0;
    m_pUser = TNULL;
    m_pAmmoModel->SetVisible(TFALSE);
    m_fNoUseTime = 0.5f;
    m_fTurn = 0.0f;
    m_fTilt = 0.0f;
    m_fHorizontalAngle = 0.0f;
    m_fVerticalAngle = 0.0f;
    m_vTarget.Set(0.0f, 0.0f, 0.0f, 1.0f);
}

void APropCatapult::Explode()
{
    if (m_pUser)
        Release();
    SetVisible(TFALSE);
    Unk7F0C2134(0);
    m_pBaseModel->SetVisible(TFALSE);
    // The original leaves out the first one.
    for (TINT i = 1; i < NUM_AMMO; i++)
        m_apModels[i]->SetVisible(TFALSE);
    m_pAmmoModel->SetVisible(TFALSE);
    m_bHasAmmo = TFALSE;
    PlayExplosion();
}

void APropCatapult::PlayExplosion()
{
    TMatrix44 oMatrix = GetTransform();
    TVector4 vPosition = oMatrix.GetTranslation();
    vPosition.y -= GetHalfSize().y;
    oMatrix.SetTranslation(vPosition);
    if (m_bHasExplosion && m_oExplosionFX.IsFinished())
        m_oExplosionFX.TriggerEffect(oMatrix);
}

TVector4 APropCatapult::GetReactionForce(void *a_pUnk, ABaseEntity *a_pEntity)
{
    TVector4 vForce = a_pEntity->GetPosition() - GetPosition();
    vForce.NormaliseXZ();
    return vForce * 4.5f;
}

void APropCatapult::NextAmmo()
{
    m_apModels[0]->SetVisible(TFALSE);
    m_fReload = 1.0f;
    AModelInstance *pFirst = m_apModels[0];
    AModelInstance *pSecond = m_apModels[1];
    AModelInstance *pThird = m_apModels[2];
    m_apModels[0] = pSecond;
    m_apModels[2] = pFirst;
    m_apModels[1] = pThird;
}

void APropCatapult::UpdateCrosshair(TFLOAT a_fDeltaTime)
{
    if (!m_pUser)
        return;
    TVector4 vVelocity = m_oMatrix.AsBasisVector4(BASISVECTOR_FORWARD) * m_fFireSpeed;
    vVelocity.w = 1.0f;
    TVector4 vDirection;
    TMatrix44 oMatrix;
    GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iPlayerNode, &oMatrix);
    TVector4 vPosition = oMatrix.GetTranslation() - oMatrix.AsBasisVector4(BASISVECTOR_UP) * 0.5f +
                         m_oMatrix.AsBasisVector4(BASISVECTOR_FORWARD) * 1.75f;
    TVector4 vAcceleration(0.0f, m_fGravity, 0.0f);
    // The path of the shot, in steps of a tenth of a second.
    for (TINT i = 0; i < 6; i++) {
        vVelocity += vAcceleration * 0.1f;
        TVector4 vOld = vPosition;
        vPosition += vVelocity * 0.1f;
        vDirection = vPosition - vOld;
        TFLOAT fDistance = vDirection.NormaliseMag();
        TFLOAT fStep = 0.0f;
        TVector4 vNormal;
        if (TUnk7F07DB04::GetSingleton()->Unk7F07D674(vOld, m_fCollisionRadius, vDirection, fDistance, &vNormal, 0.0f, &fStep, TNULL,
                                                      GetCollisionObject(), 0x140, 0, 0x27)) {
            vPosition = vOld + vDirection * fDistance;
            break;
        }
    }
    if (m_vTarget.MagnitudeSq() == 0.0f) {
        m_vTarget = vPosition;
    } else {
        vDirection = vPosition - m_vTarget;
        vDirection.ClampLength(a_fDeltaTime * 15.0f);
        m_vTarget += vDirection;
    }
    TVector2 vScreen;
    ARenderer::ms_pSingleton->ProjectToScreen(TUnk80135134::ms_pSingleton->Unk7F029DBC(), m_vTarget, vScreen);
    m_oCrosshair.SetTransform((TINT16)vScreen.x, (TINT16)vScreen.y, 0.0f);
}

void APropCatapult::ShowIcon(TBOOL a_bShow)
{
    if (a_bShow) {
        if (!m_pIcon) {
            m_pIcon = TUnk80135250::ms_pSingleton->Unk7F07A63C(0);
            m_pIcon->m_pOwner = this;
        }
    } else if (m_pIcon) {
        TUnk80135250::ms_pSingleton->Unk7F07A6D0(m_pIcon);
        m_pIcon = TNULL;
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APropCatapult_Stripped() { return -1.0f; }
