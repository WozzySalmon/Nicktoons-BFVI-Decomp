// Unit 0x7F127964-0x7F128080: APropSwitchPressure, a switch that goes down
// while something stands on it, or slams it (OpenToshi's
// Entities/APropSwitchPressure.cpp is a later version).
#include <new>
#include "toshi/TObject.h"
#include "game/AEntityIOPacket.h"
#include "game/APropDoor.h"
#include "game/AEntityParams.h"

class APropSwitchPressure : public AProp {
    TDECLARE_CLASS();

public:
    // m_eState, by OpenToshi's names.
    enum {
        STATE_Pressing = 0,
        STATE_Pressed = 1,
        STATE_Releasing = 2,
        STATE_Idle = 3,
        STATE_Deactivating = 4,
    };

    APropSwitchPressure();
    virtual ~APropSwitchPressure();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual void TriggerAllTargets(ABaseEntity *a_pEntity);

    void Unk7F127CE0() __asm__("fn_7F127CE0");
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TINT m_eState;               // 0x140
    TBOOL m_bTriggered;          // 0x144
    TBOOL m_bTriggerOnce;        // 0x148
    TBOOL m_bTriggerOnRelease;   // 0x14C
    TBOOL m_bStateDependent;     // 0x150: doors open when it is pressed and close when it is released
    TINT m_iPressAnim;           // 0x154
    TINT m_iReleaseAnim;         // 0x158
    TFLOAT m_fDeactivationDelay; // 0x15C
    TFLOAT m_fDeactivationTimer; // 0x160
    TFLOAT m_fPressTimer;        // 0x164: runs out when nothing touches it any more
    TBOOL m_bSlam;               // 0x168: only a slam works
};

TClass *APropSwitchPressure::GetClass() const { return &ms_oClass; }
TObject *APropSwitchPressure::CreateTObject() { return (TObject *)new APropSwitchPressure(); }
TObject *APropSwitchPressure::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropSwitchPressure(); }
void APropSwitchPressure::InitialiseClass() {}
void APropSwitchPressure::DeinitialiseClass() {}
TClass APropSwitchPressure::ms_oClass("APropSwitchPressure", &AProp::ms_oClass, APropSwitchPressure::CreateTObject, APropSwitchPressure::CreateTObjectInPlace,
                       APropSwitchPressure::InitialiseClass, APropSwitchPressure::DeinitialiseClass, 0x10000,
                       sizeof(APropSwitchPressure), 16);

APropSwitchPressure::APropSwitchPressure()
    : m_eState(STATE_Idle), m_bTriggered(TFALSE), m_bTriggerOnce(TFALSE), m_bTriggerOnRelease(TTRUE),
      m_bStateDependent(TTRUE), m_iPressAnim(-1), m_iReleaseAnim(-1), m_fDeactivationDelay(3.0f),
      m_fDeactivationTimer(0.0f), m_fPressTimer(0.0f), m_bSlam(TFALSE)
{

}

APropSwitchPressure::~APropSwitchPressure() {}

void APropSwitchPressure::ProcessParams(AEntityParams *a_pProperties)
{
    AProp::ProcessParams(a_pProperties);
    a_pProperties->GetBoolValue(&m_bTriggerOnce, "TriggerOnce");
    a_pProperties->GetValue(&m_fDeactivationDelay, "DeactivationDelay");
    a_pProperties->GetBoolValue(&m_bTriggerOnRelease, "TriggerOnRelease");
    a_pProperties->GetBoolValue(&m_bStateDependent, "StateDependent");
    a_pProperties->GetBoolValue(&m_bSlam, "Slam");
    if (m_bSlam)
        m_pFlags->m_uFlags |= AEntityFlags::FLAG_Boss;
    m_iPressAnim = CreateManualAnimation("anim_press");
    m_iReleaseAnim = CreateManualAnimation("anim_release");
}

void APropSwitchPressure::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);
    m_fPressTimer -= a_fDeltaTime;
    if (m_fPressTimer < 0.0f) {
        if (m_eState == STATE_Pressed) {
            m_eState = STATE_Deactivating;
            m_fDeactivationTimer = m_fDeactivationDelay;
        } else if (m_eState == STATE_Deactivating) {
            m_fDeactivationTimer -= a_fDeltaTime;
            if (m_fDeactivationTimer < 0.0f) {
                AddManualAnimation(m_iReleaseAnim, 0.0f, 0.15f, 1.0f, 1.0f);
                m_eState = STATE_Releasing;
            }
        }
    }
    if (m_eState == STATE_Pressing) {
        if (IsManualAnimationFinished(m_iPressAnim)) {
            m_eState = STATE_Pressed;
            TriggerAllTargets(this);
            m_bTriggered = TTRUE;
        }
    } else if (m_eState == STATE_Releasing) {
        if (IsManualAnimationFinished(m_iReleaseAnim)) {
            m_eState = STATE_Idle;
            if (m_bTriggerOnRelease)
                TriggerAllTargets(this);
        }
    }
    Unk7F127CE0();
}

void APropSwitchPressure::Unk7F127CE0() {}

void APropSwitchPressure::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_PlayerAttack) {
        // An attack; 14 is a slam.
        if (*(TINT *)a_rcPacket.m_pData == 14 && m_eState == STATE_Idle) {
            m_fPressTimer = 0.2f;
            if (HasUnlockEvent()) {
                DoLevelEvent();
            } else {
                AddManualAnimation(m_iPressAnim, 0.0f, 0.15f, 1.0f, 1.0f);
                m_eState = STATE_Pressing;
            }
        }
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Touched) {
        if (!m_bSlam) {
            m_fPressTimer = 0.2f;
            if (m_eState == STATE_Idle) {
                if (HasUnlockEvent()) {
                    DoLevelEvent();
                } else {
                    AddManualAnimation(m_iPressAnim, 0.0f, 0.15f, 1.0f, 1.0f);
                    m_eState = STATE_Pressing;
                }
            }
        }
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_EventStarted || a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_EventDone) {
        if (m_eState == STATE_Idle) {
            m_fPressTimer = 0.2f;
            AddManualAnimation(m_iPressAnim, 0.0f, 0.15f, 1.0f, 1.0f);
            m_eState = STATE_Pressing;
            DeleteLevelEvent();
        }
    }
}

void APropSwitchPressure::TriggerAllTargets(ABaseEntity *a_pEntity)
{
    if (m_bTriggered && m_bTriggerOnce)
        return;
    List::Iterator it = m_oList.Begin();
    for (TINT i = 0; i < (TINT)m_oList.Size(); i++) {
        if (!m_bStateDependent) {
            it->m_pEntity->HandleEntityIO(a_pEntity, AEntityIOPacket::ms_oTrigger);
        } else if (it->m_pEntity->IsA(&APropDoor::ms_oClass)) {
            ABaseEntity *pDoor = it->m_pEntity;
            if (m_eState == STATE_Pressed)
                pDoor->HandleEntityIO(a_pEntity, AEntityIOPacket::ms_oOpen);
            else if (m_eState == STATE_Idle)
                pDoor->HandleEntityIO(a_pEntity, AEntityIOPacket::ms_oClose);
        }
        it++;
    }
}

TFLOAT APropSwitchPressure::UnkStripped() { return -1.0f; }
