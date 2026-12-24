// Unit 0x7F145D7C-0x7F1462A8: AAIHint, a place that tells enemies what to do.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/AAIHint.h"
#include "game/AEntityIOPacket.h"
#include "game/AInvisibleEntity.h"
#include "game/ARandom.h"
#include "game/AEntityParams.h"
#include "game/TUnk7F0CFlags.h"
#include "game/AWaypointData.h"

void fn_7F0C2134(AAIHint *a_pHint, TINT a_iUnk) __asm__("fn_7F0C2134");

TDEFINE_CLASS(AAIHint, AInvisibleEntity, 0x0, 16);

AAIHint::AAIHint()
    : m_uiFlags(0), m_pPath(TNULL)
{
    m_pFlags->m_uFlags |= 0x4000;
}

AAIHint::~AAIHint() {}

void AAIHint::PostCreate() {}

void AAIHint::ProcessParams(AEntityParams *a_pProps)
{
    AInvisibleEntity::ProcessParams(a_pProps);

    TINT iCondition;
    a_pProps->Unk7F0C908C(&iCondition, "Condition");
    switch (iCondition) {
    case 1:
        m_uiFlags |= Flag_Condition1;
        break;
    case 2:
        m_uiFlags |= Flag_Condition2;
        break;
    }

    TINT iAffects;
    a_pProps->Unk7F0C908C(&iAffects, "Affects");
    switch (iAffects) {
    case 0:
        m_uiFlags |= Flag_Affects0;
        break;
    case 1:
        m_uiFlags |= Flag_Affects1;
        break;
    }

    const TCHAR *szValue;
    if (a_pProps->Unk7F0C910C(&szValue, "FacePlayer"))
        m_uiFlags |= Flag_FacePlayer;
    else if (a_pProps->Unk7F0C910C(&szValue, "FaceRandom"))
        m_uiFlags |= Flag_FaceRandom;
    else if (a_pProps->Unk7F0C8E44(&m_fFaceAngle, "FaceAngle"))
        m_uiFlags |= Flag_FaceAngle;

    if (a_pProps->Unk7F0C910C(&szValue, "ScheduleIdle")) {
        m_uiFlags |= Flag_ScheduleIdle;
    } else if (a_pProps->Unk7F0C910C(&szValue, "HintAnimation")) {
        m_strAnimation = szValue;
        a_pProps->Unk7F0C90AC(&m_fRepeatDelay, "RepeatDelay");
        TBOOL bRepeat;
        a_pProps->Unk7F0C90CC(&bRepeat, "RepeatAnimation");
        if (bRepeat)
            m_uiFlags |= Flag_RepeatAnimation;
        m_uiFlags |= Flag_Animation;
    }

    TBOOL bUseOnce;
    a_pProps->Unk7F0C90CC(&bUseOnce, "UseOnce");
    if (bUseOnce)
        m_uiFlags |= Flag_UseOnce;

    if (a_pProps->m_iPairCount > 0)
        m_pPath = &lbl_80135554->m_pUnk08->m_pUnk04[a_pProps->m_pPairs[0].m_iUnk0];
}

const TCHAR *AAIHint::GetAnimation() const
{
    return m_strAnimation.m_pBuffer;
}

void AAIHint::Unk7F1460D4()
{
    fn_7F0C2134(this, 0);
}

void AAIHint::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (a_rPacket.m_iUnk0 == 3) {
        AEntityIOPacket oPacket(33, TNULL);
        ((AInvisibleEntity *)a_pEntity)->HandleEntityIO((ABaseEntity *)(TObject *)this, oPacket);
    }
}

// Its own position, or that of a random point of its path.
const TVector4 &AAIHint::GetPosition()
{
    if (m_pPath == TNULL)
        return ABaseEntity::GetPosition();
    return m_pPath->GetPoint(ARandom::GetSingleton()->m_oRandom.GetInt(m_pPath->m_iCount)).m_pUnk08->m_vUnk30;
}
