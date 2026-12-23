// Unit 0x7F09427C-0x7F09E480: TGenericParticles (include/toshi/TGenericParticles.h),
// as in OpenToshi.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TGenericParticles.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TMath.h"
#include "toshi/TParticleAffector.h"
#include "toshi/TModel.h"
#include "toshi/TParticleMaterial.h"
#include "toshi/TParticleMesh.h"
#include "toshi/TParticleModel.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TRandom.h"
#include "toshi/TRenderContext.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TScheduler.h"
#include "toshi/Unk7F17BC10.h"

TVector4 TGenericParticles::s_avQuadRotations[MAX_ROTATIONS * 4];
TVector4 TGenericParticles::s_vRibbonUp;
TVector4 TGenericParticles::s_vBLOffset;
TVector4 TGenericParticles::s_vTLOffset;
TVector4 TGenericParticles::s_vBROffset;
TVector4 TGenericParticles::s_vTROffset;
TINT TGenericParticles::s_iNumRotations = 1;
TFLOAT TGenericParticles::s_fYoungestLife = 0.0f;
TFLOAT TGenericParticles::s_fOldestLife = 0.0f;
TINT TGenericParticles::s_iLightR = 255;
TINT TGenericParticles::s_iLightG = 255;
TINT TGenericParticles::s_iLightB = 255;
TUINT32 TGenericParticles::s_uiConstCol0;
TUINT32 TGenericParticles::s_uiConstCol1;
TFLOAT TGenericParticles::s_fConstSize0;
TFLOAT TGenericParticles::s_fConstSize1;

// This file provides the index constants of the four buffer types.
template TINT TSharedBuffer<TVector4, 32>::ms_iMainIndexShift;
template TINT TSharedBuffer<TVector4, 32>::ms_iSubIndexMask;
template TINT TSharedBuffer<TFLOAT, 32>::ms_iMainIndexShift;
template TINT TSharedBuffer<TFLOAT, 32>::ms_iSubIndexMask;
template TINT TSharedBuffer<TUINT32, 32>::ms_iMainIndexShift;
template TINT TSharedBuffer<TUINT32, 32>::ms_iSubIndexMask;
template TINT TSharedBuffer<TUINT8, 32>::ms_iMainIndexShift;
template TINT TSharedBuffer<TUINT8, 32>::ms_iSubIndexMask;

extern TRandom lbl_800CD230;
extern const TFLOAT lbl_80136CAC; // pi

TGenericParticles::TGenericParticles()
    : m_fnFinished(TNULL), m_pFinishedUserData(TNULL), m_uiFlags(0), m_pSettings(TNULL)
{
    m_oTransform.Identity();
}

TGenericParticles::~TGenericParticles()
{
}

void TGenericParticles::SetSettings(TGenericParticlesSettings *a_pSettings)
{
    SetNumParticles(0);
    m_pSettings = a_pSettings;
    m_uiFlags = a_pSettings->m_uiBuffers;
    m_iMaterial = a_pSettings->m_iMaterial;
    m_fLODDistanceScale = 1.0f / (a_pSettings->m_fLODDistance * a_pSettings->m_fLODDistance);
    m_iMinNumParticles = a_pSettings->m_iMinParticles;
    if (!a_pSettings->m_bDynamicRadius)
        m_oBoundingSphere.w = a_pSettings->m_fRadius;
}

void TGenericParticles::SetTransform(const TMatrix44 &a_rcTransform)
{
    m_oTransform = a_rcTransform;
    if (!m_pSettings->m_bAveragePosition)
        m_oBoundingSphere.AsVector3() = m_oTransform.GetTranslation3();
}

void TGenericParticles::Initialise()
{
    m_iNumRenderingParticles = 0;
    m_fTime = 0.0f;
    TMatrix44::Unk7F293890(m_qPrevRotation, m_oTransform);
    m_vPrevTranslation = m_oTransform.GetTranslation();
    if (m_pSettings->HasFlag(TGenericParticlesSettings::FLAGS_ROTATIONS))
        InitRotations();
    if (m_pSettings->m_eRenderStyle == TGenericParticlesSettings::RENDERSTYLE_MESH) {
        m_fnSetPosition = TNULL;
        m_fnSetUV = TNULL;
        m_fnSetColour = TNULL;
        m_fnSetIndices = TNULL;
        m_fnGetSize = TNULL;
    } else {
        m_fnSetIndices = TParticles::SetQuadIndices;
        if (m_pSettings->m_eRenderStyle == TGenericParticlesSettings::RENDERSTYLE_QUAD) {
            if (m_pSettings->HasFlag(TGenericParticlesSettings::FLAGS_ROTATIONS))
                m_fnSetPosition = SetPositionSizeBlendRotate;
            else
                m_fnSetPosition = SetPositionSizeBlend;
        } else if (m_pSettings->m_eRenderStyle == TGenericParticlesSettings::RENDERSTYLE_BILLBOARDQUAD) {
            m_fnSetPosition = SetPositionSizeBlendRotate;
        } else if (m_pSettings->m_eRenderStyle == TGenericParticlesSettings::RENDERSTYLE_RIBBON) {
            m_fnSetPosition = TNULL;
            m_fnSetIndices = RenderRibbonIndices;
        } else {
            m_fnSetPosition = SetPositionSpark;
        }
        TBOOL bLighting = m_pSettings->HasFlag(TGenericParticlesSettings::FLAGS_LIGHTING);
        if (m_pSettings->m_pColourKeys == TNULL) {
            if (bLighting)
                m_fnSetColour = SetColourFromBufferWithLighting;
            else
                m_fnSetColour = SetColourFromBuffer;
        } else {
            if (bLighting)
                m_fnSetColour = SetColourFromKeyframeWithLighting;
            else
                m_fnSetColour = SetColourFromKeyframe;
        }
        if (m_pSettings->m_pUVKeys == TNULL) {
            if (m_pSettings->m_eRenderStyle == TGenericParticlesSettings::RENDERSTYLE_RIBBON)
                m_fnSetUV = SetConstantUVRibbon;
            else if (m_pSettings->m_eRenderStyle == TGenericParticlesSettings::RENDERSTYLE_SPARKS)
                m_fnSetUV = SetUVFromUVIndexSparks;
            else
                m_fnSetUV = SetUVFromUVIndex;
        } else {
            if (m_pSettings->m_eRenderStyle == TGenericParticlesSettings::RENDERSTYLE_RIBBON)
                m_fnSetUV = SetUVFromUVIndexRibbon;
            else if (m_pSettings->m_eRenderStyle == TGenericParticlesSettings::RENDERSTYLE_SPARKS)
                m_fnSetUV = SetUVFromUVIndexSparks;
            else
                m_fnSetUV = SetUVFromUVIndex;
        }
    }
    if (m_pSettings->m_pSizeKeys == TNULL)
        m_fnGetSize = GetSizeFixed;
    else
        m_fnGetSize = GetSizeKeyframe;
    TParticleKeyframeTimeline::InitState(m_aStates[0]);
    TParticleKeyframeTimeline::InitState(m_aStates[1]);
    TParticleKeyframeTimeline::InitState(m_aStates[2]);
    TParticleKeyframeTimeline::InitState(m_aStates[3]);
}

TFLOAT TGenericParticles::GetSizeFixed(TGenericParticles *a_pParticles, TINT a_iParticle)
{
    return a_pParticles->m_afSize[a_iParticle];
}

TFLOAT TGenericParticles::GetSizeKeyframe(TGenericParticles *a_pParticles, TINT a_iParticle)
{
    TParticleKeyframe *pKey = (TParticleKeyframe *)a_pParticles->m_apCurSizeKey[a_iParticle];
    if (pKey == TNULL)
        return a_pParticles->m_afSize[a_iParticle];
    return pKey->GetSize(a_pParticles, a_iParticle);
}

TINT TGenericParticles::GetVertsPerNumParticles(TINT a_iNumParticles)
{
    if (m_pSettings->m_eRenderStyle == TGenericParticlesSettings::RENDERSTYLE_RIBBON)
        return a_iNumParticles * 2;
    return a_iNumParticles * 4;
}

void TGenericParticles::Deinitialise()
{
    SetNumParticles(0);
    m_avPosition.SetSize(0);
    m_avVelocity.SetSize(0);
    m_avForward.SetSize(0);
    m_afLife.SetSize(0);
    m_afLifeLostPerSec.SetSize(0);
    m_afMass.SetSize(0);
    m_afSize.SetSize(0);
    m_aiUVIndex.SetSize(0);
    m_auiColour.SetSize(0);
    m_apCurColourKey.SetSize(0);
    m_apCurSizeKey.SetSize(0);
    m_auiEventIndex.SetSize(0);
    m_uiFlags = 0;
    m_pSettings = TNULL;
    m_iMaterial = -1;
    TParticles::Deinitialise();
    if (m_fnFinished) {
        m_fnFinished(this, m_pFinishedUserData);
        m_fnFinished = TNULL;
        m_pFinishedUserData = TNULL;
    }
}

void TGenericParticles::SetNumRenderingParticles(TINT a_iNumParticles)
{
    TINT iOldNumParticles = m_iNumRenderingParticles;
    m_iNumRenderingParticles = a_iNumParticles;
    InitParticles(iOldNumParticles, a_iNumParticles, 0.0f, TFALSE, -1.0f);
}

void TGenericParticles::SetNumParticles(TINT a_iNumParticles)
{
    TINT iOldNumParticles = m_iNumParticles;
    if (iOldNumParticles == a_iNumParticles)
        return;
    TParticles::SetNumParticles(a_iNumParticles);
    if (HasFlag(FLAGS_POSITION)) {
        if (!m_avPosition.SetSize(m_iNumParticles))
            m_iNumParticles = (TUINT16)m_avPosition.GetSize();
    }
    if (HasFlag(FLAGS_VELOCITY)) {
        if (!m_avVelocity.SetSize(m_iNumParticles))
            m_iNumParticles = (TUINT16)m_avVelocity.GetSize();
    }
    if (HasFlag(FLAGS_LIFE)) {
        if (!m_afLife.SetSize(m_iNumParticles))
            m_iNumParticles = (TUINT16)m_afLife.GetSize();
        if (!m_afLifeLostPerSec.SetSize(m_iNumParticles))
            m_iNumParticles = (TUINT16)m_afLifeLostPerSec.GetSize();
    }
    if (HasFlag(FLAGS_MASS)) {
        if (!m_afMass.SetSize(m_iNumParticles))
            m_iNumParticles = (TUINT16)m_afMass.GetSize();
    }
    if (HasFlag(FLAGS_SIZE)) {
        if (!m_afSize.SetSize(m_iNumParticles))
            m_iNumParticles = (TUINT16)m_afSize.GetSize();
        if (m_pSettings && m_pSettings->m_pSizeKeys) {
            if (!m_apCurSizeKey.SetSize(m_iNumParticles))
                m_iNumParticles = (TUINT16)m_apCurSizeKey.GetSize();
        }
    }
    if (HasFlag(FLAGS_UVINDEX)) {
        if (!m_aiUVIndex.SetSize(m_iNumParticles))
            m_iNumParticles = (TUINT16)m_aiUVIndex.GetSize();
    }
    if (HasFlag(FLAGS_COLOUR)) {
        if (!m_auiColour.SetSize(m_iNumParticles))
            m_iNumParticles = (TUINT16)m_auiColour.GetSize();
        if (m_pSettings && m_pSettings->m_pColourKeys) {
            if (!m_apCurColourKey.SetSize(m_iNumParticles))
                m_iNumParticles = (TUINT16)m_apCurColourKey.GetSize();
        }
    }
    if (HasFlag(FLAGS_FORWARD)) {
        if (!m_avForward.SetSize(m_iNumParticles))
            m_iNumParticles = (TUINT16)m_avForward.GetSize();
    }
    if (m_iNumParticles > 0 && m_pSettings->m_pEventKeys) {
        if (!m_auiEventIndex.SetSize(m_iNumParticles))
            m_iNumParticles = (TUINT16)m_auiEventIndex.GetSize();
    }
    if (m_iNumRenderingParticles > m_iNumParticles)
        m_iNumRenderingParticles = m_iNumParticles;
    InitParticles(iOldNumParticles, m_iNumParticles, TKernelInterface::GetSingleton()->m_pScheduler->m_DeltaTime, TTRUE, -1.0f);
    m_iNumRenderingParticles = m_iNumParticles;
}

void TGenericParticles::InitParticles(TINT a_iStart, TINT a_iEnd, TFLOAT a_fTimeOffset, TBOOL a_bInitLife, TFLOAT a_fBlend)
{
    if (a_iStart >= a_iEnd)
        return;
    m_pSettings->InitParticles(this, a_iStart, a_iEnd, a_bInitLife);
    if (!HasFlag(FLAGS_TRANSWITHXFORM | FLAGS_TRANSROTWITHXFORM)) {
        // The particles are emitted in world space.
        TINT iNumParticles = a_iEnd - a_iStart;
        TFLOAT fStep = 1.0f / iNumParticles;
        if (iNumParticles > 1 || !(a_fBlend < 0.0f)) {
            // Spread between the last transform and this one.
            TQuaternion qRotation;
            TMatrix44::Unk7F293890(qRotation, m_oTransform);
            TFLOAT fBlend = a_fBlend;
            for (TINT i = a_iStart; i < a_iEnd; i++) {
                if (!(a_fBlend >= 0.0f))
                    fBlend = (i - a_iStart) * fStep;
                TMatrix44 oMatrix;
                TQuaternion qBlend;
                qBlend.Nlerp(m_qPrevRotation, qRotation, fBlend);
                oMatrix.SetFromQuaternion(qBlend);
                TVector4 &rTranslation = oMatrix.GetTranslation();
                rTranslation.Lerp4(m_vPrevTranslation, m_oTransform.GetTranslation(), fBlend);
                rTranslation.w = 1.0f;
                TMatrix44::TransformVector(m_avPosition[i], oMatrix, m_avPosition[i]);
                TMatrix44::RotateVector(m_avVelocity[i], oMatrix, m_avVelocity[i]);
            }
        } else {
            for (TINT i = a_iStart; i < a_iEnd; i++) {
                TMatrix44::TransformVector(m_avPosition[i], m_oTransform, m_avPosition[i]);
                TMatrix44::RotateVector(m_avVelocity[i], m_oTransform, m_avVelocity[i]);
            }
        }
        if (a_fTimeOffset > 0.0f || !a_bInitLife) {
            for (TINT i = a_iStart; i < a_iEnd; i++) {
                TFLOAT fTime;
                if (!a_bInitLife) {
                    // The time the particle lived.
                    fTime = m_afLife[i] / m_afLifeLostPerSec[i];
                } else {
                    TFLOAT fBlend;
                    if (!(a_fBlend < 0.0f))
                        fBlend = a_fBlend;
                    else
                        fBlend = (i - a_iStart) * fStep;
                    fTime = a_fTimeOffset * fBlend;
                    m_afLife[i] += m_afLifeLostPerSec[i] * fTime;
                }
                if (m_pSettings->m_pColourKeys)
                    m_pSettings->m_pColourKeys->UpdateParticles(this, i, i + 1);
                if (m_pSettings->m_pUVKeys)
                    m_pSettings->m_pUVKeys->UpdateParticles(this, i, i + 1);
                if (m_pSettings->m_pMassKeys)
                    m_pSettings->m_pMassKeys->UpdateParticles(this, i, i + 1);
                if (m_pSettings->m_pSizeKeys)
                    m_pSettings->m_pSizeKeys->UpdateParticles(this, i, i + 1);
                if (m_pSettings->m_pEventKeys)
                    m_pSettings->m_pEventKeys->UpdateEvents(this, i, i + 1);
                // The particle moves for the time it already lived.
                for (TParticleAffector *pAffector = m_pSettings->m_pAffectors; pAffector != TNULL; pAffector = pAffector->m_pNext)
                    pAffector->m_fnUpdate(this, i, i + 1, fTime, pAffector->m_pData);
            }
        }
    } else if (HasFlag(FLAGS_TRANSWITHXFORM) == TTRUE) {
        // In the emitter's space, but without its rotation.
        for (TINT i = a_iStart; i < a_iEnd; i++) {
            TMatrix44::RotateVector(m_avPosition[i], m_oTransform, m_avPosition[i]);
            TMatrix44::RotateVector(m_avVelocity[i], m_oTransform, m_avVelocity[i]);
        }
    }
    if (m_pSettings->m_pRibbonSettings && m_pSettings->m_pRibbonSettings->m_uiForwardDir != 0) {
        const TVector4 &rForward = m_oTransform.AsBasisVector4((BASISVECTOR)(m_pSettings->m_pRibbonSettings->m_uiForwardDir - 1));
        for (TINT i = a_iStart; i < a_iEnd; i++)
            m_avForward[i] = rForward;
    }
}

void TGenericParticles::Render()
{
    TParticleSystem *pSystem = TParticleSystem::GetSingleton();
    TMatrix44 oModelView = pSystem->GetModelView();
    if (HasFlag(FLAGS_TRANSROTWITHXFORM)) {
        TMatrix44 oMatrix;
        oMatrix.Multiply(oModelView, m_oTransform);
        pSystem->SetModelView(oMatrix);
    } else if (HasFlag(FLAGS_TRANSWITHXFORM)) {
        TMatrix44 oMatrix = oModelView;
        oMatrix.Translate(m_oTransform.GetTranslation());
        pSystem->SetModelView(oMatrix);
    }
    if (m_pSettings->m_eRenderStyle == TGenericParticlesSettings::RENDERSTYLE_QUAD) {
        if (m_pSettings->m_pQuadSettings->m_bFacing) {
            s_vBLOffset.Set(-0.5f, 0.0f, -0.5f, 1.0f);
            s_vTLOffset.Set(-0.5f, 0.0f, 0.5f, 1.0f);
            s_vBROffset.Set(0.5f, 0.0f, -0.5f, 1.0f);
            s_vTROffset.Set(0.5f, 0.0f, 0.5f, 1.0f);
        } else {
            s_vBLOffset = TParticleSystem::s_pCreatingSystem->m_aOffsets[0];
            s_vTLOffset = TParticleSystem::s_pCreatingSystem->m_aOffsets[2];
            s_vBROffset = TParticleSystem::s_pCreatingSystem->m_aOffsets[1];
            s_vTROffset = TParticleSystem::s_pCreatingSystem->m_aOffsets[3];
        }
    }
    TFLOAT fDeltaTime = 0.0f;
    TUINT32 uiCol0 = m_pSettings->m_pConstColour->m_uiStart;
    TFLOAT fSize0 = *(TFLOAT *)&m_pSettings->m_pConstSize->m_uiStart;
    TUINT32 uiCol1 = m_pSettings->m_pConstColour->m_uiEnd;
    TFLOAT fSize1 = *(TFLOAT *)&m_pSettings->m_pConstSize->m_uiEnd;
    s_uiConstCol0 = uiCol0;
    s_fConstSize0 = fSize0;
    s_uiConstCol1 = uiCol1;
    s_fConstSize1 = fSize1;
    TVector2 *pUVs = (TVector2 *)m_afConstantUVs;
    pUVs[0].Set(0.0f, 0.0f);
    pUVs[1].Set(0.0f, 1.0f);
    pUVs[2].Set(1.0f, 0.0f);
    pUVs[3].Set(1.0f, 1.0f);
    if (m_pSettings->HasFlag(TGenericParticlesSettings::FLAGS_ROTATIONS)) {
        if (pSystem->m_bUpdated)
            fDeltaTime = TKernelInterface::GetSingleton()->m_pScheduler->m_DeltaTime;
        UpdateRotations(fDeltaTime);
    }
    if (m_pSettings->HasFlag(TGenericParticlesSettings::FLAGS_LIGHTING))
        UpdateLighting();
    if (m_pSettings->m_eRenderStyle == TGenericParticlesSettings::RENDERSTYLE_RIBBON)
        RenderVertsRibbon(m_fnSetPosition, m_fnSetUV, m_fnSetColour, m_fnSetIndices, this);
    else if (m_pSettings->m_eRenderStyle == TGenericParticlesSettings::RENDERSTYLE_MESH)
        RenderVertsMesh();
    else
        RenderVerts(m_fnSetPosition, m_fnSetUV, m_fnSetColour, m_fnSetIndices, this);
    if (HasFlag(FLAGS_TRANSWITHXFORM | FLAGS_TRANSROTWITHXFORM))
        pSystem->SetModelView(oModelView);
}

void TGenericParticles::InitRotations()
{
    TINT iNumRotations;
    if (m_pSettings->m_eRenderStyle == TGenericParticlesSettings::RENDERSTYLE_BILLBOARDQUAD)
        iNumRotations = m_pSettings->m_pBillboardSettings->m_iNumRotations;
    else
        iNumRotations = m_pSettings->m_pQuadSettings->m_iNumRotations;
    for (TINT i = 0; i < iNumRotations; i++)
        m_afRotations[i] = lbl_800CD230.GetFloatSigned() * lbl_80136CAC;
}

// The smallest power of 2 that isn't less than a_iValue, from a float's
// exponent.
static inline TINT NextPowerOf2(TINT a_iValue)
{
    TFLOAT fValue = (a_iValue << 1) - 1;
    return 1 << ((*(TINT *)&fValue >> 23) - 0x7F);
}

// The corners of a rotated quad with the sides a_rA and a_rB; negates a_rB.
static inline void SetQuadRotation(TINT a_iRotation, TVector4 &a_rA, TVector4 &a_rB)
{
    TGenericParticles::s_avQuadRotations[a_iRotation * 4 + 0].Substract(a_rB, a_rA);
    TGenericParticles::s_avQuadRotations[a_iRotation * 4 + 1].Add(a_rB, a_rA);
    TGenericParticles::s_avQuadRotations[a_iRotation * 4 + 3].Substract(a_rA, a_rB);
    a_rB.Set(-a_rB.x, -a_rB.y, -a_rB.z, -a_rB.w);
    TGenericParticles::s_avQuadRotations[a_iRotation * 4 + 2].Substract(a_rB, a_rA);
}

void TGenericParticles::UpdateRotations(TFLOAT a_fDeltaTime)
{
    const TMatrix44 &rViewModel = TRenderInterface::ms_pSingleton->GetCurrentContext()->GetViewModelMatrix();
    if (m_pSettings->m_eRenderStyle == TGenericParticlesSettings::RENDERSTYLE_BILLBOARDQUAD) {
        TBillboardQuadRenderSettings *pBillboard = m_pSettings->m_pBillboardSettings;
        s_iNumRotations = pBillboard->m_iNumRotations;
        if (s_iNumRotations > m_iNumRenderingParticles)
            s_iNumRotations = m_iNumRenderingParticles;
        TBOOL bLocal = pBillboard->m_uiFlags & 1;
        TVector4 vUp(pBillboard->m_vUp.x, pBillboard->m_vUp.y, pBillboard->m_vUp.z, 1.0f);
        TVector4 vForward(pBillboard->m_vForward.x, pBillboard->m_vForward.y, pBillboard->m_vForward.z, 1.0f);
        TMatrix44 oBasis = TMatrix44::IDENTITY;
        oBasis.AsBasisVector4(BASISVECTOR_RIGHT) = vUp;
        oBasis.AsBasisVector4(BASISVECTOR_UP).CrossProduct(vUp, vForward);
        oBasis.AsBasisVector4(BASISVECTOR_FORWARD) = vForward;
        if (bLocal) {
            vUp.Set(1.0f, 0.0f, 0.0f, 1.0f);
            vForward.Set(0.0f, 0.0f, 1.0f, 1.0f);
        }
        for (TINT i = 0; i < s_iNumRotations; i++) {
            m_afRotations[i] += a_fDeltaTime;
            TFLOAT fTime = m_afRotations[i];
            TFLOAT fAngleX = fTime * pBillboard->m_afRotationsX[i];
            TFLOAT fAngleY = fTime * pBillboard->m_afRotationsY[i];
            TFLOAT fAngleZ = fTime * pBillboard->m_afRotationsZ[i];
            TVector4 vA, vB;
            vA = vUp;
            vB = vForward;
            vA.RotateX(fAngleX);
            vA.RotateY(fAngleY);
            vA.RotateZ(fAngleZ);
            vB.RotateX(fAngleX);
            vB.RotateY(fAngleY);
            vB.RotateZ(fAngleZ);
            if (bLocal) {
                oBasis.RotateVector(vB);
                oBasis.RotateVector(vA);
            }
            SetQuadRotation(i, vA, vB);
        }
    } else {
        TQuadRenderSettings *pQuad = m_pSettings->m_pQuadSettings;
        s_iNumRotations = pQuad->m_iNumRotations;
        if (s_iNumRotations > m_iNumRenderingParticles)
            s_iNumRotations = m_iNumRenderingParticles;
        if (pQuad->m_bFacing) {
            for (TINT i = 0; i < s_iNumRotations; i++) {
                m_afRotations[i] += pQuad->m_afRotations[i] * a_fDeltaTime;
                TFLOAT fSin, fCos;
                TMath::SinCos(m_afRotations[i], fSin, fCos);
                fCos *= 0.5f;
                fSin *= 0.5f;
                // In the XZ plane.
                TVector4 vA(fCos, 0.0f, -fSin, 1.0f);
                TVector4 vB(fSin, 0.0f, fCos, 1.0f);
                SetQuadRotation(i, vA, vB);
            }
        } else {
            for (TINT i = 0; i < s_iNumRotations; i++) {
                m_afRotations[i] += pQuad->m_afRotations[i] * a_fDeltaTime;
                TFLOAT fSin, fCos;
                TMath::SinCos(m_afRotations[i], fSin, fCos);
                fCos *= 0.5f;
                fSin *= 0.5f;
                // In the view plane.
                TVector4 vA(fCos, fSin, 0.0f, 1.0f);
                TVector4 vB(-fSin, fCos, 0.0f, 1.0f);
                TMatrix44::RotateVector(vA, rViewModel, vA);
                TMatrix44::RotateVector(vB, rViewModel, vB);
                SetQuadRotation(i, vA, vB);
            }
        }
    }
    s_iNumRotations = NextPowerOf2(s_iNumRotations);
}

void TGenericParticles::UpdateLighting()
{
    TRenderInterface *pRender = TRenderInterface::ms_pSingleton;
    TRenderContext *pContext = pRender->GetCurrentContext();
    const TVector4 &rAmbient = pContext->m_AmbientColor;
    TVector4 vLight;
    vLight.Multiply(pRender->m_LightColour.AsBasisVector4(BASISVECTOR_RIGHT), m_pSettings->m_fLightScale);
    vLight.Add(rAmbient);
    vLight.Multiply(vLight, 255.0f);
    TMath::Clip(vLight.x, 0.0f, 255.0f);
    TMath::Clip(vLight.y, 0.0f, 255.0f);
    TMath::Clip(vLight.z, 0.0f, 255.0f);
    s_iLightR = vLight.x;
    s_iLightG = vLight.y;
    s_iLightB = vLight.z;
}

// The larger of two values (TMath::Max's, but not by reference).
static inline TFLOAT MaxValue(TFLOAT a_fA, TFLOAT a_fB)
{
    if (!(a_fA >= a_fB))
        a_fA = a_fB;
    return a_fA;
}

TBOOL TGenericParticles::Update(TFLOAT a_fDeltaTime)
{
    TBOOL bDead = TTRUE;
    m_fTime += a_fDeltaTime;
    if (m_pSettings->m_pColourKeys)
        m_pSettings->m_pColourKeys->UpdateParticles(this, 0, m_iNumRenderingParticles);
    if (m_pSettings->m_pUVKeys)
        m_pSettings->m_pUVKeys->UpdateParticles(this, 0, m_iNumRenderingParticles);
    if (m_pSettings->m_pMassKeys)
        m_pSettings->m_pMassKeys->UpdateParticles(this, 0, m_iNumRenderingParticles);
    if (m_pSettings->m_pSizeKeys)
        m_pSettings->m_pSizeKeys->UpdateParticles(this, 0, m_iNumRenderingParticles);
    if (m_pSettings->m_pEventKeys)
        m_pSettings->m_pEventKeys->UpdateEvents(this, 0, m_iNumRenderingParticles);
    for (TParticleAffector *pAffector = m_pSettings->m_pAffectors; pAffector != TNULL; pAffector = pAffector->m_pNext)
        pAffector->m_fnUpdate(this, 0, m_iNumRenderingParticles, a_fDeltaTime, pAffector->m_pData);
    TINT iNumParticles = HasFlag(FLAGS_REEMIT) ? m_iNumParticles : m_iNumRenderingParticles;
    for (TINT i = 0; i < iNumParticles; i++)
        m_afLife[i] += m_afLifeLostPerSec[i] * a_fDeltaTime;
    for (TINT i = 0; i < iNumParticles; i++) {
        if (!(m_afLife[i] <= 1.0f)) {
            if (!HasFlag(FLAGS_REEMIT))
                continue;
            // Emitted again, with the time it's been dead.
            InitParticles(i, i + 1, (m_afLife[i] - 1.0f) / m_afLifeLostPerSec[i], TTRUE, -1.0f);
        }
        bDead = TFALSE;
    }
    if (!HasFlag(FLAGS_REEMIT)) {
        for (TINT i = iNumParticles; i < m_iNumParticles; i++) {
            m_afLife[i] += m_afLifeLostPerSec[i] * a_fDeltaTime;
            if (!(m_afLife[i] > 1.0f))
                bDead = TFALSE;
        }
    }
    if (HasFlag(FLAGS_KEEPALIVE))
        bDead = TFALSE;
    TBOOL bAlive = !bDead;
    if (m_iNumRenderingParticles > 0) {
        if (m_pSettings->m_bAveragePosition == TTRUE) {
            TVector4 vSum(0.0f, 0.0f, 0.0f, 0.0f);
            for (TINT i = 0; i < m_iNumRenderingParticles; i++)
                vSum.Add(vSum, m_avPosition[i]);
            TFLOAT fScale = 1.0f / m_iNumRenderingParticles;
            m_oBoundingSphere.AsVector3().Multiply(vSum.AsVector3(), fScale);
        }
        if (m_pSettings->m_bDynamicRadius == TTRUE) {
            TVector4 vMin(0.0f, 0.0f, 0.0f, 0.0f);
            TVector4 vMax(0.0f, 0.0f, 0.0f, 0.0f);
            TVector4 vDiff;
            for (TINT i = 0; i < m_iNumRenderingParticles; i++) {
                vDiff.Substract(m_avPosition[i], m_oBoundingSphere);
                if (!(vDiff.x >= vMin.x))
                    vMin.x = vDiff.x;
                else if (!(vDiff.x <= vMax.x))
                    vMax.x = vDiff.x;
                if (!(vDiff.y >= vMin.y))
                    vMin.y = vDiff.y;
                else if (!(vDiff.y <= vMax.y))
                    vMax.y = vDiff.y;
                if (!(vDiff.z >= vMin.z))
                    vMin.z = vDiff.z;
                else if (!(vDiff.z <= vMax.z))
                    vMax.z = vDiff.z;
            }
            vMin.Abs4();
            vMax.Abs4();
            vDiff.x = MaxValue(vMax.x, vMin.x);
            vDiff.y = MaxValue(vMax.y, vMin.y);
            vDiff.z = MaxValue(vMax.z, vMin.z);
            m_oBoundingSphere.w = vDiff.Magnitude();
        }
    }
    TMatrix44::Unk7F293890(m_qPrevRotation, m_oTransform);
    m_vPrevTranslation = m_oTransform.GetTranslation();
    return bAlive;
}

// Writes the four corners of a quad, given relative to a_rcPosition.
static inline void SetQuadPositions(TParticleMesh *a_pMesh, TINT a_iVertIndex, const TVector4 &a_rcPosition, const TVector4 &a_rcBL, const TVector4 &a_rcTL, const TVector4 &a_rcBR, const TVector4 &a_rcTR)
{
    a_pMesh->SetPosition(a_iVertIndex, a_rcBL, a_rcPosition);
    a_pMesh->SetPosition(a_iVertIndex + 1, a_rcTL, a_rcPosition);
    a_pMesh->SetPosition(a_iVertIndex + 2, a_rcBR, a_rcPosition);
    a_pMesh->SetPosition(a_iVertIndex + 3, a_rcTR, a_rcPosition);
}

void TGenericParticles::SetPosition(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles)
{
    TGenericParticles *pParticles = static_cast<TGenericParticles *>(a_pParticles);
    TVector4 vBL, vBR, vTL, vTR;
    vBL.Multiply(s_vBLOffset, 3.0f);
    vTL.Multiply(s_vTLOffset, 3.0f);
    vBR.Multiply(s_vBROffset, 3.0f);
    vTR.Multiply(s_vTROffset, 3.0f);
    SetQuadPositions(a_pMesh, a_iVertIndex, pParticles->m_avPosition[a_iParticle], vBL, vTL, vBR, vTR);
}

void TGenericParticles::SetPositionSizeBlend(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles)
{
    TGenericParticles *pParticles = static_cast<TGenericParticles *>(a_pParticles);
    TFLOAT fSize = pParticles->m_fnGetSize(pParticles, a_iParticle);
    TVector4 vBL, vBR, vTL, vTR;
    vBL.Multiply(s_vBLOffset, fSize);
    vTL.Multiply(s_vTLOffset, fSize);
    vBR.Multiply(s_vBROffset, fSize);
    vTR.Multiply(s_vTROffset, fSize);
    SetQuadPositions(a_pMesh, a_iVertIndex, pParticles->m_avPosition[a_iParticle], vBL, vTL, vBR, vTR);
}

void TGenericParticles::SetPositionSizeBlendRotate(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles)
{
    TGenericParticles *pParticles = static_cast<TGenericParticles *>(a_pParticles);
    // The number of rotations is a power of 2.
    TINT iRotation = a_iParticle & (s_iNumRotations - 1);
    TFLOAT fSize = pParticles->m_fnGetSize(pParticles, a_iParticle);
    TVector4 vBL, vBR, vTL, vTR;
    vBL.Multiply(s_avQuadRotations[iRotation * 4 + 2], fSize);
    vTL.Multiply(s_avQuadRotations[iRotation * 4 + 0], fSize);
    vBR.Multiply(s_avQuadRotations[iRotation * 4 + 3], fSize);
    vTR.Multiply(s_avQuadRotations[iRotation * 4 + 1], fSize);
    SetQuadPositions(a_pMesh, a_iVertIndex, pParticles->m_avPosition[a_iParticle], vBL, vTL, vBR, vTR);
}

void TGenericParticles::SetPositionSpark(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles)
{
    TGenericParticles *pParticles = static_cast<TGenericParticles *>(a_pParticles);
    TFLOAT fSize = pParticles->m_fnGetSize(pParticles, a_iParticle);
    TVector4 vDir, vSide, vLeft, vFront, vBack, vRight;
    const TVector4 &rPosition = pParticles->m_avPosition[a_iParticle];
    const TVector4 &rVelocity = pParticles->m_avVelocity[a_iParticle];
    TSparkRenderSettings *pSpark = pParticles->m_pSettings->m_pSparkSettings;
    TFLOAT fWidth = fSize * pSpark->m_fWidth;
    TFLOAT fLength = fSize * pSpark->m_fLength;
    TFLOAT fTailLength = -fSize * pSpark->m_fTailLength;
    vDir = rVelocity;
    vDir.Normalise();
    vSide.Multiply(vDir, fWidth);
    vSide.CrossProduct(vSide, TVector4::VEC_NEGY);
    vLeft = vSide;
    vRight.Negate3(vSide);
    vFront.Multiply(vDir, fLength);
    vBack.Multiply(vDir, fTailLength);
    SetQuadPositions(a_pMesh, a_iVertIndex, rPosition, vLeft, vFront, vBack, vRight);
}

void TGenericParticles::SetPositionRibbon(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles, const TVector4 *a_pUp)
{
    TGenericParticles *pParticles = static_cast<TGenericParticles *>(a_pParticles);
    TFLOAT fSize = pParticles->m_afSize[a_iParticle];
    const TVector4 &rPosition = pParticles->m_avPosition[a_iParticle];
    TVector4 vOffset;
    vOffset.Multiply(*a_pUp, fSize);
    a_pMesh->SetPosition(a_iVertIndex, vOffset, rPosition);
    vOffset.Negate3(vOffset);
    a_pMesh->SetPosition(a_iVertIndex + 1, vOffset, rPosition);
}

void TGenericParticles::SetConstantUVRibbon(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles)
{
    TGenericParticles *pParticles = static_cast<TGenericParticles *>(a_pParticles);
    TFLOAT fLife = pParticles->m_afLife[a_iParticle];
    a_pMesh->SetUV(a_iVertIndex, 0.0f, fLife);
    a_pMesh->SetUV(a_iVertIndex + 1, 1.0f, fLife);
}

// The part of the texture that a particle shows.
static inline const TVector4 &GetParticleUVRect(TGenericParticles *a_pParticles, TINT a_iParticle)
{
    return TParticleSystem::GetSingleton()->m_pMaterialManager->GetMaterial(a_pParticles->m_iMaterial).GetUVRect(a_pParticles->m_aiUVIndex[a_iParticle]);
}

void TGenericParticles::SetUVFromUVIndex(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles)
{
    TGenericParticles *pParticles = static_cast<TGenericParticles *>(a_pParticles);
    const TVector4 &rRect = GetParticleUVRect(pParticles, a_iParticle);
    a_pMesh->SetUV(a_iVertIndex, rRect.x, rRect.y);
    a_pMesh->SetUV(a_iVertIndex + 1, rRect.x, rRect.w);
    a_pMesh->SetUV(a_iVertIndex + 2, rRect.z, rRect.y);
    a_pMesh->SetUV(a_iVertIndex + 3, rRect.z, rRect.w);
}

void TGenericParticles::SetUVFromUVIndexRibbon(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles)
{
    TGenericParticles *pParticles = static_cast<TGenericParticles *>(a_pParticles);
    const TVector4 &rRect = GetParticleUVRect(pParticles, a_iParticle);
    a_pMesh->SetUV(a_iVertIndex, rRect.x, rRect.w);
    a_pMesh->SetUV(a_iVertIndex + 1, rRect.z, rRect.w);
}

void TGenericParticles::SetUVFromUVIndexSparks(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles)
{
    TGenericParticles *pParticles = static_cast<TGenericParticles *>(a_pParticles);
    const TVector4 &rRect = GetParticleUVRect(pParticles, a_iParticle);
    // The start is added to the middle, so the middle is past it.
    TFLOAT fMidU = (rRect.x + rRect.z) * 0.5f + rRect.x;
    TFLOAT fMidV = (rRect.y + rRect.w) * 0.5f + rRect.y;
    a_pMesh->SetUV(a_iVertIndex, rRect.x, fMidV);
    a_pMesh->SetUV(a_iVertIndex + 1, fMidU, rRect.y);
    a_pMesh->SetUV(a_iVertIndex + 2, fMidU, rRect.w);
    a_pMesh->SetUV(a_iVertIndex + 3, rRect.z, fMidV);
}

// Gives all vertices of a particle one colour.
static inline void SetVertexColours(TParticleMesh *a_pMesh, TINT a_iVertIndex, TGenericParticles *a_pParticles, TUINT32 a_uiColour)
{
    for (TUINT i = 0; i < (TUINT)a_pParticles->GetVertsPerNumParticles(1); i++)
        a_pMesh->SetColour(a_iVertIndex + i, a_uiColour);
}

// The keyframed colour of a particle (the buffer's if it has no key yet).
static inline TUINT32 GetKeyframeColour(TGenericParticles *a_pParticles, TINT a_iParticle)
{
    TParticleKeyframe *pKey = (TParticleKeyframe *)a_pParticles->m_apCurColourKey[a_iParticle];
    if (pKey == TNULL)
        return a_pParticles->m_auiColour[a_iParticle];
    return pKey->GetColour(a_pParticles, a_iParticle);
}

// The colour with the lighting (the alpha isn't lit).
static inline TUINT32 LightColour(TUINT32 a_uiColour)
{
    TUINT32 uiR = (a_uiColour >> 24) * TGenericParticles::s_iLightR;
    TUINT32 uiG = ((a_uiColour >> 16) & 0xFF) * TGenericParticles::s_iLightG;
    TUINT32 uiB = ((a_uiColour >> 8) & 0xFF) * TGenericParticles::s_iLightB;
    a_uiColour &= 0xFF;
    a_uiColour |= ((uiR >> 8) & 0xFF) << 24 | ((uiG >> 8) & 0xFF) << 16 | ((uiB >> 8) & 0xFF) << 8;
    return a_uiColour;
}

void TGenericParticles::SetColourFromBuffer(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles)
{
    TGenericParticles *pParticles = static_cast<TGenericParticles *>(a_pParticles);
    SetVertexColours(a_pMesh, a_iVertIndex, pParticles, pParticles->m_auiColour[a_iParticle]);
}

void TGenericParticles::SetColourFromKeyframe(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles)
{
    TGenericParticles *pParticles = static_cast<TGenericParticles *>(a_pParticles);
    SetVertexColours(a_pMesh, a_iVertIndex, pParticles, GetKeyframeColour(pParticles, a_iParticle));
}

void TGenericParticles::SetColourFromBufferWithLighting(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles)
{
    TGenericParticles *pParticles = static_cast<TGenericParticles *>(a_pParticles);
    TUINT32 uiColour = pParticles->m_auiColour[a_iParticle];
    uiColour = LightColour(uiColour);
    SetVertexColours(a_pMesh, a_iVertIndex, pParticles, uiColour);
}

void TGenericParticles::SetColourFromKeyframeWithLighting(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles)
{
    TGenericParticles *pParticles = static_cast<TGenericParticles *>(a_pParticles);
    TUINT32 uiColour = GetKeyframeColour(pParticles, a_iParticle);
    uiColour = LightColour(uiColour);
    SetVertexColours(a_pMesh, a_iVertIndex, pParticles, uiColour);
}

// The colour a_iT / 256 of the way from a_uiFrom to a_uiTo.
static inline TUINT32 BlendColour(TUINT32 a_uiFrom, TUINT32 a_uiTo, TINT a_iT)
{
    TUINT32 uiColour = 0;
    for (TINT iShift = 0; iShift < 32; iShift += 8) {
        TINT iFrom = (a_uiFrom >> iShift) & 0xFF;
        TINT iTo = (a_uiTo >> iShift) & 0xFF;
        uiColour |= (iFrom + ((iTo - iFrom) * a_iT >> 8)) << iShift;
    }
    return uiColour;
}

void TGenericParticles::SetConstantColourBlend(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles)
{
    TGenericParticles *pParticles = static_cast<TGenericParticles *>(a_pParticles);
    TINT iT = (TINT)(pParticles->m_afLife[a_iParticle] * 255.0f);
    SetVertexColours(a_pMesh, a_iVertIndex, pParticles, BlendColour(s_uiConstCol0, s_uiConstCol1, iT));
}

void TGenericParticles::SetColourBlend(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles)
{
    TGenericParticles *pParticles = static_cast<TGenericParticles *>(a_pParticles);
    TINT iT = (TINT)(pParticles->m_afLife[a_iParticle] * 255.0f);
    SetVertexColours(a_pMesh, a_iVertIndex, pParticles, BlendColour(pParticles->m_auiColour[a_iParticle], s_uiConstCol1, iT));
}

// a_fnSetPosition isn't used: the positions are always SetPositionRibbon's.
void TGenericParticles::RenderVertsRibbon(t_SetVertsFn a_fnSetPosition, t_SetVertsFn a_fnSetUV, t_SetVertsFn a_fnSetColour, t_SetIndicesFn a_fnSetIndices, TParticles *a_pParticles)
{
    if (m_iNumRenderingParticles <= 1)
        return;
    TINT iNumVertsLeft = m_iNumRenderingParticles * 4;
    TBOOL bDone = TFALSE;
    TINT iParticle = 0;
    TRibbonRenderSettings *pRibbon = m_pSettings->m_pRibbonSettings;
    if (pRibbon->m_uiUpDir == 0) {
        s_vRibbonUp.x = pRibbon->m_vUp.x;
        s_vRibbonUp.y = pRibbon->m_vUp.y;
        s_vRibbonUp.z = pRibbon->m_vUp.z;
    } else {
        s_vRibbonUp = GetTransform().AsBasisVector4((BASISVECTOR)(pRibbon->m_uiUpDir - 1));
    }
    // The particles sorted by their life, the youngest first.
    TUINT8 auiSorted[201];
    for (TINT i = 0; i < m_iNumRenderingParticles; i++)
        auiSorted[i] = i;
    for (TINT i = 0; i < m_iNumRenderingParticles - 1; i++) {
        TFLOAT fMinLife = m_afLife[auiSorted[i]];
        for (TINT j = i + 1; j < m_iNumRenderingParticles; j++) {
            TFLOAT fLife = m_afLife[auiSorted[j]];
            if (!(fLife >= fMinLife)) {
                TUINT8 uiTemp = auiSorted[i];
                auiSorted[i] = auiSorted[j];
                auiSorted[j] = uiTemp;
                fMinLife = fLife;
            }
        }
    }
    s_fYoungestLife = m_afLife[auiSorted[0]];
    s_fOldestLife = m_afLife[auiSorted[m_iNumRenderingParticles - 1]];
    auiSorted[m_iNumRenderingParticles] = auiSorted[m_iNumRenderingParticles - 1];
    if (pRibbon->m_bAttachToEmitter) {
        // The youngest particle stays at the emitter.
        m_avPosition[auiSorted[0]] = m_oTransform.GetTranslation();
        if (HasFlag(FLAGS_REEMIT))
            m_afLife[auiSorted[0]] = 0.0f;
    }
    while (!bDone) {
        ASysMesh::LockBuffer oLockBuffer;
        TVector4 vUp;
        TINT iMinVerts = GetVertsPerNumParticles(1);
        TParticleMesh *pMesh = TParticleSystem::s_pCreatingSystem->GetMesh(iNumVertsLeft, iMinVerts, m_iMaterial);
        if (pMesh == TNULL) {
            bDone = TTRUE;
            continue;
        }
        TUINT uiNumVerts = pMesh->GetMaxVertices();
        TINT iNumParticles = uiNumVerts / GetVertsPerNumParticles(1);
        if (iNumParticles == 0)
            return;
        if (iNumParticles + iParticle >= m_iNumRenderingParticles) {
            iNumParticles = m_iNumRenderingParticles - iParticle;
            bDone = TTRUE;
        }
        iNumVertsLeft -= GetVertsPerNumParticles(iNumParticles);
        for (TINT i = 0; i < iNumParticles; i++) {
            TUINT8 uiParticle = auiSorted[iParticle];
            if (pRibbon->m_uiForwardDir == 0) {
                if (iParticle + 1 != m_iNumRenderingParticles) {
                    TVector4 vDir;
                    const TVector4 &rPosition = m_avPosition[uiParticle];
                    vDir.Substract(m_avPosition[auiSorted[iParticle + 1]], rPosition);
                    vDir.Normalise();
                    vUp.CrossProduct(vDir, s_vRibbonUp);
                }
            } else {
                vUp = m_avForward[uiParticle];
            }
            a_fnSetColour(pMesh, i << 1, uiParticle, a_pParticles);
            a_fnSetUV(pMesh, i << 1, uiParticle, a_pParticles);
            SetPositionRibbon(pMesh, i << 1, uiParticle, a_pParticles, &vUp);
            iParticle++;
        }
        uiNumVerts = GetVertsPerNumParticles(iNumParticles);
        TINT iNumIndices = a_fnSetIndices(pMesh, iNumParticles, a_pParticles);
        pMesh->Unlock(uiNumVerts, iNumIndices);
        if (bDone)
            return;
        // The next mesh starts with the last particle of this one.
        iParticle--;
    }
}

TINT TGenericParticles::RenderRibbonIndices(TParticleMesh *a_pMesh, TINT a_iNumParticles, TParticles *a_pParticles)
{
    TUINT16 uiVert = 0;
    TUINT16 uiIndex = 0;
    a_pMesh->SetIndex(uiIndex++, 0);
    for (TINT i = 0; i < a_iNumParticles; i++) {
        a_pMesh->SetIndex(uiIndex++, uiVert);
        uiVert++;
        a_pMesh->SetIndex(uiIndex++, uiVert);
        uiVert++;
    }
    a_pMesh->SetIndex(uiIndex++, uiVert - 1);
    return uiIndex;
}

void TGenericParticles::RenderVertsMesh()
{
    if (m_iNumRenderingParticles < 1)
        return;
    if (m_pSettings->m_iModel < 0)
        return;
    TParticleModelManager *pModels = TParticleSystem::GetSingleton()->m_pModelManager;
    TManagedModel *pModel = pModels->m_pModels[m_pSettings->m_iModel].m_pModel;
    TRenderContext *pContext = TRenderInterface::ms_pSingleton->GetCurrentContext();
    TModelLOD &rLOD = pModel->GetModel()->m_LODs[0];
    TINT iNumMeshes = rLOD.iNumMeshes;
    TMatrix44 oModelView = pContext->m_oModelViewMatrix;
    TMatrix44 oMatrix;
    TMatrix44 oParticle = TMatrix44::IDENTITY;
    pContext->m_pCurrentSkeletonInstance = pModels->m_pModels[m_pSettings->m_iModel].m_pInstance->m_pModelInstance->m_pSkeletonInstance;
    for (TINT i = 0; i < m_iNumRenderingParticles; i++) {
        TVector4 &rTranslation = oParticle.AsBasisVector4(BASISVECTOR_TRANSLATION);
        rTranslation = m_avPosition[i];
        if (!(m_avVelocity[i].MagnitudeSq() >= 0.01f)) {
            oParticle = TMatrix44::IDENTITY;
        } else {
            // Forward against the velocity.
            const TVector4 &rVelocity = m_avVelocity[i];
            oParticle.AsBasisVector4(BASISVECTOR_FORWARD).x = -rVelocity.x;
            oParticle.AsBasisVector4(BASISVECTOR_FORWARD).y = -rVelocity.y;
            oParticle.AsBasisVector4(BASISVECTOR_FORWARD).z = -rVelocity.z;
            oParticle.AsBasisVector4(BASISVECTOR_FORWARD).w = rVelocity.w;
            oParticle.AsBasisVector4(BASISVECTOR_FORWARD).Normalise();
            oParticle.AsBasisVector4(BASISVECTOR_RIGHT).CrossProduct(TVector4::VEC_POSZ, oParticle.AsBasisVector4(BASISVECTOR_FORWARD));
            oParticle.AsBasisVector4(BASISVECTOR_UP).CrossProduct(oParticle.AsBasisVector4(BASISVECTOR_RIGHT), oParticle.AsBasisVector4(BASISVECTOR_FORWARD));
        }
        oParticle.AsBasisVector4(BASISVECTOR_RIGHT).w = 0.0f;
        oParticle.AsBasisVector4(BASISVECTOR_UP).w = 0.0f;
        oParticle.AsBasisVector4(BASISVECTOR_FORWARD).w = 0.0f;
        rTranslation.w = 1.0f;
        oMatrix.Multiply(oModelView, oParticle);
        pContext->SetModelViewMatrix(oMatrix);
        for (TINT j = 0; j < iNumMeshes; j++)
            rLOD.ppMeshes[j]->Render();
    }
    pContext->m_pCurrentSkeletonInstance = TNULL;
    pContext->SetModelViewMatrix(oModelView);
}
