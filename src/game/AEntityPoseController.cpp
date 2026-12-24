// AEntityPoseController, OpenToshi's component that plays the animations of an
// entity's states.
#include <new>
#include "game/ABaseEntity.h"
#include "game/AEntityComponents.h"
#include "game/AEntityData.h"
#include "game/AModelInstance.h"
#include "game/AAnimationPoseList.h"
#include "toshi/TMemory.h"
#include "toshi/TModelAnimInterface.h"

AEntityPoseController::AEntityPoseController(ABaseEntity *a_pEntity, AAnimationPoseList *a_pPoseInformation)
    : AEntityComponent(a_pEntity), m_iCurrentState(-1), m_iCurrentPose(-1), m_iCurrentAnim(-1), m_pPoseInformation(a_pPoseInformation), m_bNoBlend(TFALSE)
{
    m_pPoseMap = AEntityData::ms_pSingleton->GetPoseMapData(a_pEntity->m_pTypeData->m_strName.GetBuffer());
}

AEntityPoseController::~AEntityPoseController() {}

void AEntityPoseController::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iCurrentState != m_pOwner->GetState()) {
        SetPoseForState(m_iCurrentState, m_pOwner->GetState());
        m_iCurrentState = m_pOwner->GetState();
        m_bNoBlend = TFALSE;
    }
}

void AEntityPoseController::SetPoseForState(TINT a_iCurState, TINT a_iNewState)
{
    TINT iID;
    TFLOAT fMult;
    TINT eType = GetPoseForState(a_iNewState, iID, fMult);
    TModelAnimInterface *pAnimInterface = m_pOwner->GetModelComponent()->m_pModelInstance->m_pAnimInterface;

    if (eType == POSETYPE_None) {
        pAnimInterface->SetInvalidPose();
        m_iCurrentPose = -1;
        m_iCurrentAnim = -1;
    } else if (eType == POSETYPE_Pose) {
        AAnimationPose *pPose = m_pPoseInformation->GetPose(iID);
        if (!pPose) {
            pAnimInterface->SetInvalidPose();
            m_iCurrentPose = -1;
            m_iCurrentAnim = -1;
        } else {
            if (m_iCurrentPose != iID) {
                TFLOAT fBlendTime;
                if (m_bNoBlend)
                    fBlendTime = 0.0f;
                else
                    fBlendTime = m_pOwner->GetStateComponent()->GetStateAnimBlendTime(a_iCurState, a_iNewState);
                pAnimInterface->SetPose(pPose, fBlendTime, fMult);
            }
            m_iCurrentAnim = -1;
            m_iCurrentPose = iID;
        }
    } else if (eType == POSETYPE_Anim) {
        if (iID >= 0 && m_iCurrentAnim != iID) {
            TFLOAT fBlendTime;
            if (m_bNoBlend)
                fBlendTime = 0.0f;
            else
                fBlendTime = m_pOwner->GetStateComponent()->GetStateAnimBlendTime(a_iCurState, a_iNewState);
            pAnimInterface->StopAllAnims(fBlendTime);
            pAnimInterface->AddAnim(iID, fBlendTime, 1.0f, fMult);
        } else if (iID < 0)
            pAnimInterface->SetInvalidPose();
        m_iCurrentPose = -1;
        m_iCurrentAnim = iID;
    }
}

TINT AEntityPoseController::GetPoseForState(TINT a_iState, TINT &a_rOutID, TFLOAT &a_rOutMult)
{
    PoseMap *pPoseMap = (PoseMap *)m_pPoseMap->GetSymbolAddress("Main");
    a_rOutID = -1;
    a_rOutMult = 1.0f;
    if (a_iState >= pPoseMap->m_iNumStates)
        return POSETYPE_None;
    a_rOutID = pPoseMap->m_pStates[a_iState].m_iPose;
    a_rOutMult = pPoseMap->m_pStates[a_iState].m_fMult;
    if (a_rOutID < 0) {
        const TCHAR *szAnimName = pPoseMap->m_pStates[a_iState].m_szAnimName;
        if (!szAnimName)
            pPoseMap->m_pStates[a_iState].m_iAnim = -1;
        else if (pPoseMap->m_pStates[a_iState].m_iAnim < 0)
            pPoseMap->m_pStates[a_iState].m_iAnim = m_pOwner->GetModelComponent()->m_pModelInstance->m_pAnimInterface->GetAnimID(szAnimName);
        a_rOutID = pPoseMap->m_pStates[a_iState].m_iAnim;
        return POSETYPE_Anim;
    }
    return POSETYPE_Pose;
}

TFLOAT AEntityPoseController::GetPoseLength(TINT a_iState)
{
    TINT iID;
    TFLOAT fMult;
    TINT eType = GetPoseForState(a_iState, iID, fMult);
    TModelAnimInterface *pAnimInterface = m_pOwner->GetModelComponent()->m_pModelInstance->m_pAnimInterface;
    if (eType != POSETYPE_None) {
        if (eType == POSETYPE_Pose) {
            AAnimationPose *pPose = m_pPoseInformation->GetPose(iID);
            if (pPose)
                return pAnimInterface->GetPoseLength(pPose) / fMult;
        } else if (eType == POSETYPE_Anim && iID >= 0)
            return pAnimInterface->GetAnimationLength(iID) / fMult;
    }
    return 0.0f;
}

void AEntityPoseController::SetStateDirty()
{
    m_iCurrentState = -1;
    m_iCurrentAnim = -1;
    m_iCurrentPose = -1;
}
