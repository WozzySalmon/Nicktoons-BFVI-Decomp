// Unit 0x7F12F718-0x7F12FE58: APropLever, a lever that a character pulls.
#include <new>
#include "game/AEntityIOPacket.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/AProp.h"
#include "game/AEntityParams.h"
#include "game/AUsePromptManager.h"
#include "toshi/TModelAnimInterface.h"

class APropLever : public AProp {
    TDECLARE_CLASS();

public:
    APropLever();
    virtual ~APropLever();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket);
    virtual TINT IsInteractable();
    virtual TINT GetInteractionPriority();
    virtual TFLOAT GetInteractionRadius();

    void Pull();
    // Whether it can be aimed at.
    void SetTargetable(TBOOL a_bTargetable);
    // Removed by the linker; their 0.0f and -1.0f are left.
    TFLOAT UnkStripped0() TSTRIPPED;
    TFLOAT UnkStripped() TSTRIPPED;

    // Its type's data.
    struct Data {
        const TCHAR *m_szName; // 0x0: the type's name, like "APropLever"; not read
        TFLOAT m_fInteractionRadius;     // 0x4
        TFLOAT m_fDistance; // 0x8: how far from it the character stands
    };

    // Where the character has to go, and the way to look (packet 19).
    struct PullPlace {
        TVector4 m_avPositionAndForward[2];
    };

    TBOOL m_bTriggerOnce;      // 0x140
    TINT m_iPulls;             // 0x144
    TINT16 m_iIdleAnim;        // 0x148
    TINT16 m_iPullAnim;        // 0x14A
    TBOOL m_bPulling;          // 0x14C
    TBOOL m_bPulledByEvent;           // 0x150: set by packets 8 and 9
    AUsePrompt *m_pTarget;   // 0x154
};

TClass *APropLever::GetClass() const { return &ms_oClass; }
TObject *APropLever::CreateTObject() { return (TObject *)new APropLever(); }
TObject *APropLever::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropLever(); }
void APropLever::InitialiseClass() {}
void APropLever::DeinitialiseClass() {}
TClass APropLever::ms_oClass("APropLever", &AProp::ms_oClass, APropLever::CreateTObject, APropLever::CreateTObjectInPlace,
                       APropLever::InitialiseClass, APropLever::DeinitialiseClass, 0x0,
                       sizeof(APropLever), 16);

APropLever::APropLever()
    : m_bTriggerOnce(TFALSE), m_iPulls(0), m_iIdleAnim(-1), m_iPullAnim(-1), m_bPulling(TFALSE), m_bPulledByEvent(TFALSE), m_pTarget(TNULL)
{
}

APropLever::~APropLever() {}

TFLOAT APropLever::UnkStripped0() { return 0.0f; }

void APropLever::ProcessParams(AEntityParams *a_pProperties)
{
    AProp::ProcessParams(a_pProperties);
    a_pProperties->GetBoolValue(&m_bTriggerOnce, "TriggerOnce");
    m_iIdleAnim = GetModelComponent()->m_pModelInstance->m_pAnimInterface->GetAnimID("ANIM_Lever_IDLE");
    m_iPullAnim = GetModelComponent()->m_pModelInstance->m_pAnimInterface->GetAnimID("ANIM_Lever_PULL");
    AddManualAnimation(m_iIdleAnim, 0.0f, 0.15f, 1.0f, 1.0f);
}

void APropLever::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);
    if (m_bPulling == TTRUE && IsManualAnimationFinished(m_iPullAnim)) {
        m_bPulling = TFALSE;
        AddManualAnimation(m_iIdleAnim, 0.0f, 0.15f, 1.0f, 1.0f);
    }
    SetTargetable((GetFlags() & AEntityFlags::LOD_Mask) == AEntityFlags::LOD_High && !m_bPulling && (!m_bTriggerOnce || !m_iPulls));
}

void APropLever::Pull()
{
    TriggerAllTargets(this);
    m_bPulling = TTRUE;
    AddManualAnimation(m_iPullAnim, 0.0f, 0.15f, 1.0f, 1.0f);
}

void APropLever::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket)
{
    switch (a_rPacket.m_iMessage) {
    case AEntityIOPacket::MESSAGE_Trigger:
        if (!m_bPulling) {
            m_iPulls++;
            if (!m_bPulledByEvent && HasUnlockEvent())
                DoLevelEvent();
            else
                Pull();
        }
        break;
    case AEntityIOPacket::MESSAGE_Use:
        if (!m_bPulling && (!m_bTriggerOnce || !m_iPulls)) {
            PullPlace oPlace;
            oPlace.m_avPositionAndForward[1] = GetTransform().AsBasisVector4(BASISVECTOR_FORWARD);
            oPlace.m_avPositionAndForward[0] = GetPosition() - oPlace.m_avPositionAndForward[1] * ((Data *)GetTypeData())->m_fDistance;
            AEntityIOPacket oPacket;
            oPacket.m_iMessage = AEntityIOPacket::MESSAGE_PullLever;
            oPacket.m_pData = &oPlace;
            a_pCaller->HandleEntityIO(this, oPacket);
        }
        break;
    case AEntityIOPacket::MESSAGE_EventDone:
        if (m_bPulledByEvent)
            break;
        // fall through
    case AEntityIOPacket::MESSAGE_EventStarted:
        Pull();
        m_bPulledByEvent = TTRUE;
        break;
    case AEntityIOPacket::MESSAGE_Reset:
        if (m_bPulling == TTRUE) {
            m_bPulling = TFALSE;
            AddManualAnimation(m_iIdleAnim, 0.0f, 0.15f, 1.0f, 1.0f);
        } else if (m_bPulledByEvent) {
            m_bPulledByEvent = TFALSE;
            SendReset(this);
        }
        break;
    }
}

TFLOAT APropLever::GetInteractionRadius() { return ((Data *)GetTypeData())->m_fInteractionRadius; }

void APropLever::SetTargetable(TBOOL a_bTargetable)
{
    if (a_bTargetable) {
        if (m_pTarget == TNULL) {
            m_pTarget = AUsePromptManager::ms_pSingleton->AddPicture(0);
            m_pTarget->m_pOwner = this;
        }
    } else {
        if (m_pTarget != TNULL) {
            AUsePromptManager::ms_pSingleton->RemovePicture(m_pTarget);
            m_pTarget = TNULL;
        }
    }
}

TFLOAT APropLever::UnkStripped() { return -1.0f; }

inline TINT APropLever::IsInteractable() { return 1; }
inline TINT APropLever::GetInteractionPriority() { return PRIORITY_Normal; }
