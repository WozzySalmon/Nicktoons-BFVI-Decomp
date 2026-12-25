// Unit 0x7F145D7C-0x7F1462A8: AAIHint, a place that tells enemies what to do.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/AAIHint.h"
#include "game/AEntityIOPacket.h"
#include "game/AInvisibleEntity.h"
#include "game/ARandom.h"
#include "game/AEntityParams.h"
#include "game/AEntityFlags.h"
#include "game/AWaypointData.h"

void ABaseEntity_SetHash(AAIHint *a_pHint, TINT a_iOn) __asm__("SetHash__11ABaseEntityi");

TDEFINE_CLASS(AAIHint, AInvisibleEntity, 0x0, 16);

AAIHint::AAIHint()
    : m_uiFlags(0), m_pPath(TNULL)
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Asleep;
}

AAIHint::~AAIHint() {}

void AAIHint::PostCreate() {}

void AAIHint::ProcessParams(AEntityParams *a_pProps)
{
    AInvisibleEntity::ProcessParams(a_pProps);

    TINT iCondition;
    a_pProps->GetInt(&iCondition, "Condition");
    switch (iCondition) {
    case 1:
        m_uiFlags |= Flag_Condition1;
        break;
    case 2:
        m_uiFlags |= Flag_Condition2;
        break;
    }

    TINT iAffects;
    a_pProps->GetInt(&iAffects, "Affects");
    switch (iAffects) {
    case 0:
        m_uiFlags |= Flag_Affects0;
        break;
    case 1:
        m_uiFlags |= Flag_Affects1;
        break;
    }

    const TCHAR *szValue;
    if (a_pProps->GetValue(&szValue, "FacePlayer"))
        m_uiFlags |= Flag_FacePlayer;
    else if (a_pProps->GetValue(&szValue, "FaceRandom"))
        m_uiFlags |= Flag_FaceRandom;
    else if (a_pProps->GetValue(&m_fFaceAngle, "FaceAngle"))
        m_uiFlags |= Flag_FaceAngle;

    if (a_pProps->GetValue(&szValue, "ScheduleIdle")) {
        m_uiFlags |= Flag_ScheduleIdle;
    } else if (a_pProps->GetValue(&szValue, "HintAnimation")) {
        m_strAnimation = szValue;
        a_pProps->GetFloat(&m_fRepeatDelay, "RepeatDelay");
        TBOOL bRepeat;
        a_pProps->GetBool(&bRepeat, "RepeatAnimation");
        if (bRepeat)
            m_uiFlags |= Flag_RepeatAnimation;
        m_uiFlags |= Flag_Animation;
    }

    TBOOL bUseOnce;
    a_pProps->GetBool(&bUseOnce, "UseOnce");
    if (bUseOnce)
        m_uiFlags |= Flag_UseOnce;

    if (a_pProps->m_iPairCount > 0)
        m_pPath = &g_pWaypointData->m_pFile->m_pPaths[a_pProps->m_pPairs[0].m_iPath];
}

const TCHAR *AAIHint::GetAnimation() const
{
    return m_strAnimation.m_pBuffer;
}

void AAIHint::ClearHash()
{
    ABaseEntity_SetHash(this, 0);
}

void AAIHint::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_Touched) {
        AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_Hint, TNULL);
        ((AInvisibleEntity *)a_pEntity)->HandleEntityIO((ABaseEntity *)(TObject *)this, oPacket);
    }
}

// Its own position, or that of a random point of its path.
const TVector4 &AAIHint::GetPosition()
{
    if (m_pPath == TNULL)
        return ABaseEntity::GetPosition();
    return m_pPath->GetPoint(ARandom::GetSingleton()->m_oRandom.GetInt(m_pPath->m_iCount)).m_pNode->m_vPosition;
}
