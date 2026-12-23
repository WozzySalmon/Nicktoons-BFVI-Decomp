// Unit 0x7F127964-0x7F128080: APropSwitchPressure, a switch that goes down
// while something stands on it, or slams it (OpenToshi's
// Entities/APropSwitchPressure.cpp is a later version).
#include <new>
#include "toshi/TObject.h"
#include "game/AEntityIOPacket.h"
#include "game/APropDoor.h"
#include "game/TUnk7F069E78.h"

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

    APropSwitchPressure() __asm__("fn_7F1279D4");
    virtual ~APropSwitchPressure();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime) __asm__("fn_7F127B78");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties) __asm__("fn_7F127AA0");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F127CE4");
    virtual void Unk7F0CBAC4(ABaseEntity *a_pEntity) __asm__("fn_7F127E50");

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
    : m_bTriggered(TFALSE), m_bTriggerOnce(TFALSE), m_bTriggerOnRelease(TTRUE), m_iPressAnim(-1), m_fDeactivationTimer(0.0f)
{
    m_eState = STATE_Idle;
    m_bStateDependent = TTRUE;
    m_iReleaseAnim = -1;
    m_fDeactivationDelay = 3.0f;
    m_fPressTimer = 0.0f;
    m_bSlam = TFALSE;

}

APropSwitchPressure::~APropSwitchPressure() {}

void APropSwitchPressure::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    AProp::Unk7F0C23A4(a_pProperties);
    a_pProperties->Unk7F0C8EF8(&m_bTriggerOnce, "TriggerOnce");
    a_pProperties->Unk7F0C8E44(&m_fDeactivationDelay, "DeactivationDelay");
    a_pProperties->Unk7F0C8EF8(&m_bTriggerOnRelease, "TriggerOnRelease");
    a_pProperties->Unk7F0C8EF8(&m_bStateDependent, "StateDependent");
    a_pProperties->Unk7F0C8EF8(&m_bSlam, "Slam");
    if (m_bSlam)
        m_pFlags->m_uFlags |= 0x40;
    m_iPressAnim = Unk7F0CB0E4("anim_press");
    m_iReleaseAnim = Unk7F0CB0E4("anim_release");
}

void APropSwitchPressure::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    AProp::Unk7F0C210C(a_fDeltaTime);
    m_fPressTimer -= a_fDeltaTime;
    if (m_fPressTimer < 0.0f) {
        if (m_eState == STATE_Pressed) {
            m_eState = STATE_Deactivating;
            m_fDeactivationTimer = m_fDeactivationDelay;
        } else if (m_eState == STATE_Deactivating) {
            m_fDeactivationTimer -= a_fDeltaTime;
            if (m_fDeactivationTimer < 0.0f) {
                Unk7F0CB134(m_iReleaseAnim, 0.0f, 0.15f, 1.0f, 1.0f);
                m_eState = STATE_Releasing;
            }
        }
    }
    if (m_eState == STATE_Pressing) {
        if (Unk7F0CB23C(m_iPressAnim)) {
            m_eState = STATE_Pressed;
            Unk7F0CBAC4(this);
            m_bTriggered = TTRUE;
        }
    } else if (m_eState == STATE_Releasing) {
        if (Unk7F0CB23C(m_iReleaseAnim)) {
            m_eState = STATE_Idle;
            if (m_bTriggerOnRelease)
                Unk7F0CBAC4(this);
        }
    }
    Unk7F127CE0();
}

void APropSwitchPressure::Unk7F127CE0() {}

void APropSwitchPressure::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iUnk0 == 5) {
        // An attack; 14 is a slam.
        if (*(TINT *)a_rcPacket.m_pUnk4 == 14 && m_eState == STATE_Idle) {
            m_fPressTimer = 0.2f;
            if (HasUnlockEvent()) {
                Unk7F0C22DC();
            } else {
                Unk7F0CB134(m_iPressAnim, 0.0f, 0.15f, 1.0f, 1.0f);
                m_eState = STATE_Pressing;
            }
        }
    } else if (a_rcPacket.m_iUnk0 == 3) {
        if (!m_bSlam) {
            m_fPressTimer = 0.2f;
            if (m_eState == STATE_Idle) {
                if (HasUnlockEvent()) {
                    Unk7F0C22DC();
                } else {
                    Unk7F0CB134(m_iPressAnim, 0.0f, 0.15f, 1.0f, 1.0f);
                    m_eState = STATE_Pressing;
                }
            }
        }
    } else if (a_rcPacket.m_iUnk0 == 8 || a_rcPacket.m_iUnk0 == 9) {
        if (m_eState == STATE_Idle) {
            m_fPressTimer = 0.2f;
            Unk7F0CB134(m_iPressAnim, 0.0f, 0.15f, 1.0f, 1.0f);
            m_eState = STATE_Pressing;
            Unk7F0C2360();
        }
    }
}

void APropSwitchPressure::Unk7F0CBAC4(ABaseEntity *a_pEntity)
{
    if (m_bTriggered && m_bTriggerOnce)
        return;
    List::Iterator it = m_oList.Begin();
    for (TINT i = 0; i < (TINT)m_oList.Size(); i++) {
        if (!m_bStateDependent) {
            it->m_pEntity->HandleEntityIO(a_pEntity, AEntityIOPacket::ms_oPacket1);
        } else if (it->m_pEntity->IsA(&APropDoor::ms_oClass)) {
            ABaseEntity *pDoor = it->m_pEntity;
            if (m_eState == STATE_Pressed)
                pDoor->HandleEntityIO(a_pEntity, AEntityIOPacket::ms_oPacket12);
            else if (m_eState == STATE_Idle)
                pDoor->HandleEntityIO(a_pEntity, AEntityIOPacket::ms_oPacket13);
        }
        it++;
    }
}

TFLOAT APropSwitchPressure::UnkStripped() { return -1.0f; }
