// Unit 0x7F09E480-0x7F09F98C: the settings of the generic particles, the keys
// that create them, and the first affectors, as in OpenToshi.

#include <new>
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TParticleAffector.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleInit.h"
#include "toshi/TParticleMaterial.h"
#include "toshi/TParticleModel.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TRandom.h"

TRandom lbl_800CCCB0;

// From RGBA to the ARGB of the GameCube's vertex colours.
TUINT32 TGenericParticlesSettings::ConvertColourToSKUColour(TUINT32 a_uiColour)
{
    return (a_uiColour << 8) | (a_uiColour >> 24);
}

void TGenericParticlesSettings::Create()
{
    if (m_pPositionInit)
        m_pPositionInit->Create();
    if (m_pVelocityInit)
        m_pVelocityInit->Create();
    if (m_pLifeLostInit)
        m_pLifeLostInit->Create();
    if (m_pMassInit)
        m_pMassInit->Create();
    if (m_pSizeInit)
        m_pSizeInit->Create();
    if (m_pUVInit)
        m_pUVInit->Create();
    if (m_pColourInit)
        m_pColourInit->Create();
    for (TParticleAffector *pAffector = m_pAffectors; pAffector != TNULL; pAffector = pAffector->m_pNext)
        pAffector->Create();
    if (m_pKeys78)
        m_pKeys78->Link();
    if (m_pColourKeys)
        m_pColourKeys->Link();
    if (m_pMassKeys)
        m_pMassKeys->Link();
    if (m_pKeys84)
        m_pKeys84->Link();
    if (m_pSizeKeys)
        m_pSizeKeys->Link();
    if (m_pUVKeys)
        m_pUVKeys->Link();
    if (m_pEventKeys)
        m_pEventKeys->Link();
    m_uiBuffers = 0x3F3;
    if (m_pRibbonSettings && m_pRibbonSettings->m_uiForwardDir != 0)
        m_uiBuffers = 0x7F3;
    if (HasFlag(FLAGS_ROTATIONS)) {
        if (m_pQuadSettings)
            m_pQuadSettings->Init();
        if (m_pBillboardSettings)
            m_pBillboardSettings->Init();
    }
    TParticleSystem *pSystem = TParticleSystem::GetSingleton();
    m_iMaterial = pSystem->m_pMaterialManager->FindMaterial(m_szMaterial);
    if (m_szModel) {
        m_iModel = pSystem->m_pModelManager->FindModel(m_szModel);
        m_iMaterial = -1;
    }
}

void TGenericParticlesSettings::InitParticles(TGenericParticles *a_pParticles, TINT a_iStartParticle, TINT a_iEndParticle, TBOOL a_bInitLife)
{
    if (a_iStartParticle == a_iEndParticle)
        return;
    TParticleInit::sm_pCurParticles = a_pParticles;
    if (m_pPositionInit && HasBuffer(TGenericParticles::FLAGS_POSITION) == TTRUE)
        m_pPositionInit->Init(&a_pParticles->m_avPosition, a_iStartParticle, a_iEndParticle);
    if (m_pVelocityInit && HasBuffer(TGenericParticles::FLAGS_VELOCITY) == TTRUE)
        m_pVelocityInit->Init(&a_pParticles->m_avVelocity, a_iStartParticle, a_iEndParticle);
    if (m_pLifeLostInit && a_bInitLife == TTRUE && HasBuffer(TGenericParticles::FLAGS_LIFE) == TTRUE) {
        m_pLifeLostInit->Init(&a_pParticles->m_afLifeLostPerSec, a_iStartParticle, a_iEndParticle);
        for (TINT i = a_iStartParticle; i < a_iEndParticle; i++)
            a_pParticles->m_afLife[i] = 0.0f;
    }
    if (m_pSizeInit && HasBuffer(TGenericParticles::FLAGS_SIZE) == TTRUE) {
        m_pSizeInit->Init(&a_pParticles->m_afSize, a_iStartParticle, a_iEndParticle);
        if (m_pSizeKeys) {
            for (TINT i = a_iStartParticle; i < a_iEndParticle; i++)
                a_pParticles->m_apCurSizeKey[i] = 0;
        }
    }
    if (m_pMassInit && HasBuffer(TGenericParticles::FLAGS_MASS) == TTRUE)
        m_pMassInit->Init(&a_pParticles->m_afMass, a_iStartParticle, a_iEndParticle);
    if (m_pUVInit && HasBuffer(TGenericParticles::FLAGS_UVINDEX) == TTRUE)
        m_pUVInit->Init(&a_pParticles->m_aiUVIndex, a_iStartParticle, a_iEndParticle);
    if (m_pColourInit && HasBuffer(TGenericParticles::FLAGS_COLOUR) == TTRUE) {
        m_pColourInit->Init(&a_pParticles->m_auiColour, a_iStartParticle, a_iEndParticle);
        if (m_pColourKeys) {
            for (TINT i = a_iStartParticle; i < a_iEndParticle; i++)
                a_pParticles->m_apCurColourKey[i] = 0;
        }
    }
    if (m_pEventKeys) {
        for (TINT i = a_iStartParticle; i < a_iEndParticle; i++)
            a_pParticles->m_auiEventIndex[i] = 0;
    }
    TParticleInit::sm_pCurParticles = TNULL;
}

void TQuadRenderSettings::Init()
{
    TRandom oRandom;
    for (TINT i = 0; i < m_iNumRotations; i++)
        m_afRotations[i] = TMath::Lerp(m_fMinRotation, m_fMaxRotation, oRandom.GetFloat());
}

void TBillboardQuadRenderSettings::Init()
{
    TRandom oRandom;
    for (TINT i = 0; i < m_iNumRotations; i++) {
        m_afRotationsX[i] = TMath::Lerp(m_fMinX, m_fMaxX, oRandom.GetFloat());
        m_afRotationsY[i] = TMath::Lerp(m_fMinY, m_fMaxY, oRandom.GetFloat());
        m_afRotationsZ[i] = TMath::Lerp(m_fMinZ, m_fMaxZ, oRandom.GetFloat());
    }
}

void TKeyframeParticles::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = Start;
    a_pKey->m_fnUpdate = Update;
    a_pKey->m_fnUpdateParticle = UpdateParticle;
}

void TKeyframeParticles::Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey) {}

void TKeyframeParticles::UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle) {}

void TKeyframeParticles::Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState)
{
    TParticleKeyframe::ParticleSystemData *pData = (TParticleKeyframe::ParticleSystemData *)a_pKey->m_pData;
    TParticleEffectInstance::System *pSystem = (TParticleEffectInstance::System *)a_pState;
    TFLOAT fFrom = 0.0f;
    if (pSystem->m_pParticles == TNULL) {
        if (!(pData->m_fNumParticles <= 0.0f)) {
            TGenericParticles *pParticles = TParticleSystem::GetSingleton()->CreateParticles(TParticleSystem::PARTICLES_GENERIC);
            if (pParticles) {
                TParticleEffectSystem *pEffectSystem = TParticleEffectInstance::s_pActiveEffectSys;
                pParticles->SetSettings(pData->m_pSettings);
                pParticles->m_uiFlags |= TGenericParticles::FLAGS_REEMIT | TGenericParticles::FLAGS_KEEPALIVE;
                if (pEffectSystem->HasFlag(TParticleEffectSystem::FLAGS_TRANSWITHXFORM))
                    pParticles->m_uiFlags |= TGenericParticles::FLAGS_TRANSWITHXFORM;
                else if (pEffectSystem->HasFlag(TParticleEffectSystem::FLAGS_TRANSROTWITHXFORM))
                    pParticles->m_uiFlags |= TGenericParticles::FLAGS_TRANSROTWITHXFORM;
                pParticles->SetTransform(TParticleEffectInstance::s_mFinalTransform);
                pParticles->m_fnFinished = (TGenericParticles::t_FinishedCallback)TParticleEffectInstance::GenericParticleFinished;
                pParticles->m_pFinishedUserData = TParticleEffectInstance::s_pActiveEffectInstance;
                pParticles->Initialise();
                pSystem->m_pParticles = pParticles;
            } else {
                TParticleSystem::GetSingleton()->m_pEffectManager->StopStealableEffectInstance();
            }
        }
        if (pSystem->m_pParticles == TNULL)
            return;
    }
    if (pData->m_pPrevKey != TNULL)
        fFrom = ((TParticleKeyframe::ParticleSystemData *)a_pKey->m_pPrev->m_pData)->m_fNumParticles;
    TMath::Clip(a_fT, 0.0f, 1.0f);
    TINT16 iNumParticles = TMath::Lerp(fFrom, pData->m_fNumParticles, a_fT) * pData->m_pSettings->m_iNumParticles;
    if (!(pData->m_fNumParticles <= 0.0f))
        iNumParticles = TMath::Max(iNumParticles, (TINT16)1);
    pSystem->m_pParticles->SetTransform(TParticleEffectInstance::s_mFinalTransform);
    pSystem->m_pParticles->SetNumParticles((TUINT16)iNumParticles);
}

void TParticleAffector::Create()
{
    switch (m_pData->m_eType) {
    case TYPE_PHYSICS:
        m_fnUpdate = TParticleAffectorPhysics::Update;
        break;
    case TYPE_DRAG:
        m_fnUpdate = TParticleAffectorDrag::Update;
        break;
    case TYPE_CAPPEDSPEEDDRAG:
        m_fnUpdate = TParticleAffectorCappedSpeedDrag::Update;
        break;
    case TYPE_FORCE:
        m_fnUpdate = TParticleAffectorForce::Update;
        break;
    case TYPE_RANDOMFORCE:
        m_fnUpdate = TParticleAffectorRandomForce::Update;
        break;
    case TYPE_VELOCITYROTATE:
        m_fnUpdate = TParticleAffectorVelocityRotate::Update;
        break;
    case TYPE_PUSHPULL:
        m_fnUpdate = TParticleAffectorPushPull::Update;
        break;
    case TYPE_ROTATEAROUNDEMITTERX:
        m_fnUpdate = TParticleAffectorRotateAroundEmitter::UpdateX;
        break;
    case TYPE_ROTATEAROUNDEMITTERY:
        m_fnUpdate = TParticleAffectorRotateAroundEmitter::UpdateY;
        break;
    case TYPE_ROTATEAROUNDEMITTERZ:
        m_fnUpdate = TParticleAffectorRotateAroundEmitter::UpdateZ;
        break;
    case TYPE_CUSTOM:
        m_fnUpdate = TParticleAffectorRotateAroundEmitter::UpdateCustom;
        break;
    }
}

extern "C" TFLOAT fn_7F1E897C(TFLOAT a_fValue); // sqrtf

void TParticleAffectorCappedSpeedDrag::Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    TFLOAT fScale = 1.0f - a_pData->m_afValues[0] * a_fDeltaTime;
    if (!(a_pData->m_afValues[1] <= 0.0f)) {
        TFLOAT fMinSpeedSq = a_pData->m_afValues[1] * a_pData->m_afValues[1];
        for (TINT i = a_iStart; i < a_iEnd; i++) {
            TVector4 &rVelocity = a_pParticles->m_avVelocity[i];
            TFLOAT fSpeed = rVelocity.MagnitudeSq();
            if (!(fSpeed <= fMinSpeedSq)) {
                fSpeed = fn_7F1E897C(fSpeed);
                TFLOAT fNewSpeed = TMath::Max(fSpeed * fScale, a_pData->m_afValues[1]);
                rVelocity.Multiply(fNewSpeed / fSpeed);
            }
        }
    } else {
        for (TINT i = a_iStart; i < a_iEnd; i++)
            a_pParticles->m_avVelocity[i].Multiply(fScale);
    }
}

void TParticleAffectorDrag::Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    TFLOAT fDrag = a_pData->m_afValues[0] * a_fDeltaTime;
    TMath::Clip(fDrag, -1.0f, 1.0f);
    TVector4 vScale(fDrag, fDrag, fDrag, 0.0f);
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &rVelocity = a_pParticles->m_avVelocity[i];
        TVector4 vDrag;
        vDrag.Multiply(rVelocity, vScale);
        rVelocity.x -= vDrag.x;
        rVelocity.y -= vDrag.y;
        rVelocity.z -= vDrag.z;
    }
}

void TParticleAffectorForce::Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    TVector4 vForce(a_pData->m_afValues[0], a_pData->m_afValues[1], a_pData->m_afValues[2], 0.0f);
    vForce.Multiply(a_pData->m_afValues[3] * a_fDeltaTime);
    TFLOAT fGravity = a_pData->m_afValues[4] * a_fDeltaTime;
    if (!(vForce.x > 0.01f) && !(vForce.y > 0.01f) && !(vForce.z > 0.01f) && !(vForce.x < -0.01f) && !(vForce.y < -0.01f) && !(vForce.z < -0.01f)) {
        TVector4 vAccel(0.0f, fGravity, 0.0f, 0.0f);
        for (TINT i = a_iStart; i < a_iEnd; i++) {
            TVector4 &rVelocity = a_pParticles->m_avVelocity[i];
            rVelocity.x += vAccel.x;
            rVelocity.y += vAccel.y;
            rVelocity.z += vAccel.z;
        }
    } else {
        for (TINT i = a_iStart; i < a_iEnd; i++) {
            TVector4 &rVelocity = a_pParticles->m_avVelocity[i];
            TVector4 vAccel;
            vAccel.Divide(vForce, a_pParticles->m_afMass[i]);
            vAccel.y += fGravity;
            rVelocity.x += vAccel.x;
            rVelocity.y += vAccel.y;
            rVelocity.z += vAccel.z;
        }
    }
}

void TParticleAffectorPhysics::Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &rVelocity = a_pParticles->m_avVelocity[i];
        TVector4 &rPosition = a_pParticles->m_avPosition[i];
        TVector4 vMove;
        vMove.Multiply(rVelocity, a_fDeltaTime);
        rPosition.Add(vMove);
    }
}

void TParticleAffectorPushPull::Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    TVector4 vTarget(a_pData->m_afValues[0], a_pData->m_afValues[1], a_pData->m_afValues[2], 0.0f);
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &rPosition = a_pParticles->m_avPosition[i];
        TVector4 &rVelocity = a_pParticles->m_avVelocity[i];
        TVector4 vDir;
        vDir.Substract(vTarget, rPosition);
        vDir.Normalise();
        vDir.Multiply(a_pData->m_afValues[3] * a_fDeltaTime);
        TVector4 vAccel;
        vAccel.Divide(vDir, a_pParticles->m_afMass[i]);
        rVelocity.x += vAccel.x;
        rVelocity.y += vAccel.y;
        rVelocity.z += vAccel.z;
    }
}

void TParticleAffectorRandomForce::Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    TFLOAT fMinX = a_pData->m_afValues[0];
    TFLOAT fMinY = a_pData->m_afValues[1];
    TFLOAT fMinZ = a_pData->m_afValues[2];
    TFLOAT fMaxX = a_pData->m_afValues[3];
    TFLOAT fMaxY = a_pData->m_afValues[4];
    TFLOAT fMaxZ = a_pData->m_afValues[5];
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &rVelocity = a_pParticles->m_avVelocity[i];
        TVector4 vForce;
        vForce.x = lbl_800CCCB0.GetFloatMinMax(fMinX, fMaxX);
        vForce.y = lbl_800CCCB0.GetFloatMinMax(fMinY, fMaxY);
        vForce.z = lbl_800CCCB0.GetFloatMinMax(fMinZ, fMaxZ);
        vForce.Multiply(a_fDeltaTime / a_pParticles->m_afMass[i]);
        rVelocity.Add(vForce);
    }
}
