// Unit 0x7F09427C-0x7F09E480: TGenericParticles (include/toshi/TGenericParticles.h),
// as in OpenToshi.
#include <new>
#include "toshi/TGenericParticles.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TMath.h"
#include "toshi/TScheduler.h"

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

TFLOAT TGenericParticles::GetSizeFixed(TGenericParticles *a_pParticles, TINT a_iParticle)
{
    return a_pParticles->m_afSize[a_iParticle];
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
