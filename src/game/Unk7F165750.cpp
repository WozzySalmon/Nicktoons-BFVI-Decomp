// TUnk7F165750, which way a player goes.
#include <new>
#include "game/APlayerEntity.h"
#include "game/TUnk7F10E30CEntry.h"
#include "game/TUnk7F165750.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TMemory.h"
#include "toshi/TScheduler.h"

TUnk7F165750::TUnk7F165750() : m_fTimer(0.5f), m_vAverage(TVector4::VEC_ZERO), m_vDirection(TVector4::VEC_ZERO)
{
    for (TINT i = 0; i < NUM_SAMPLES; i++) {
        Sample *pSample = new Sample;
        pSample->m_vPosition = TVector4::VEC_ZERO;
        pSample->m_fTime = TKernelInterface::GetSingleton()->m_pScheduler->m_TotalTime;
        m_oSamples.PushBack(pSample);
    }
}

TUnk7F165750::~TUnk7F165750()
{
    m_oSamples.DeleteAll();
}

void TUnk7F165750::Update(TFLOAT a_fDeltaTime)
{
    if (!m_pOwner->m_pPlayer)
        return;
    m_fTimer -= a_fDeltaTime;
    if (m_fTimer > 0.0f)
        return;
    AVisibleEntity *pPlayer = m_pOwner->m_pPlayer;
    m_fTimer = 0.5f;
    TINT iCount = 0;
    Sample *pSample = static_cast<Sample *>(m_oSamples.PopBack());
    pSample->m_vPosition = pPlayer->GetPosition();
    pSample->m_fTime = TKernelInterface::GetSingleton()->m_pScheduler->m_TotalTime;
    pSample->InsertAfter(m_oSamples.End());

    T2SList<Sample>::Iterator it = m_oSamples.Begin();
    T2SList<Sample>::Iterator itLast = m_oSamples.Begin();
    T2SList<Sample>::Iterator itEnd = m_oSamples.End();
    it++;
    m_vAverage = TVector4::VEC_ZERO;
    TFLOAT fWeight = 1.0f;
    while (it != itEnd) {
        TVector4 vStep;
        vStep = itLast->m_vPosition - it->m_vPosition;
        if (vStep.MagnitudeSq() > 0.01f) {
            iCount++;
            m_vAverage += (itLast->m_vPosition - it->m_vPosition) * fWeight;
        }
        it++;
        itLast++;
    }
    if (iCount) {
        m_vAverage /= (TFLOAT)iCount;
        if (m_vAverage.MagnitudeSqXZ() > 0.01f) {
            m_vDirection = m_vAverage;
            m_vDirection.y = 0.0f;
        }
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT TUnk7F165750_Stripped()
{
    return -1.0f;
}
