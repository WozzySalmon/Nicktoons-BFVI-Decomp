// AEntityStateComponent, OpenToshi's component with the lengths of an entity's
// states.
#include <new>
#include "game/ABaseEntity.h"
#include "game/AEntityComponents.h"
#include "game/AEntityData.h"
#include "toshi/TMemory.h"

AEntityStateComponent::AEntityStateComponent(ABaseEntity *a_pEntity) : AEntityComponent(a_pEntity)
{
    m_pStateData = AEntityData::ms_pSingleton->GetStateData(a_pEntity->m_pTypeData->m_strName.GetBuffer());
}

AEntityStateComponent::~AEntityStateComponent() {}

TFLOAT AEntityStateComponent::GetStateLength(TINT a_iState)
{
    Header *pHeader = (Header *)m_pStateData->GetSymbolAddress("Main");
    return pHeader->m_pData[a_iState].m_fLength;
}

TFLOAT AEntityStateComponent::GetStateAnimBlendTime(TINT a_iCurState, TINT a_iNewState)
{
    Header *pHeader = (Header *)m_pStateData->GetSymbolAddress("Main");
    if (a_iCurState == -1)
        return pHeader->m_pData[0].m_fDefaultBlendTime;
    StateData &rState = pHeader->m_pData[a_iCurState];
    for (TINT i = 0; i < rState.m_iNumBlendTimes; i++) {
        if (rState.m_pBlendTimes[i].m_iNewState == a_iNewState)
            return rState.m_pBlendTimes[i].m_fTime;
    }
    return rState.m_fDefaultBlendTime;
}
