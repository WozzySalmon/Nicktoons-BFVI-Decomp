// APropTramp: a mat that players bounce on once it is switched on.
#include <new>
#include "game/ABounceMatComponent.h"
#include "game/AEntityFlags.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityParams.h"
#include "game/AEntityTouch.h"
#include "game/AProp.h"
#include "toshi/TStringManager.h"

class APropTramp : public AProp {
    TDECLARE_CLASS();

public:
    APropTramp();
    virtual ~APropTramp();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rcPacket);

    void Activate();

    enum State {
        STATE_Off,
        STATE_Activating,
        STATE_On
    };

    TINT m_iState;                   // 0x140
    TINT m_iAnimIdleOff;             // 0x144
    TINT m_iAnimIdleOn;              // 0x148
    TINT m_iAnimActivate;            // 0x14c
    ABounceMatComponent *m_pBounceMat;         // 0x150
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

TClass *APropTramp::GetClass() const { return &ms_oClass; }
TObject *APropTramp::CreateTObject() { return (TObject *)new APropTramp(); }
TObject *APropTramp::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTramp(); }
void APropTramp::InitialiseClass() {}
void APropTramp::DeinitialiseClass() {}
TClass APropTramp::ms_oClass("APropTramp", &AProp::ms_oClass, APropTramp::CreateTObject, APropTramp::CreateTObjectInPlace,
                       APropTramp::InitialiseClass, APropTramp::DeinitialiseClass, 0x10000,
                       sizeof(APropTramp), 16);

APropTramp::APropTramp()
    : AProp(), m_iState(STATE_Off), m_iAnimIdleOff(-1), m_iAnimIdleOn(-1), m_iAnimActivate(-1)
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_BounceMat;
    m_pBounceMat = new ABounceMatComponent(this);
}

APropTramp::~APropTramp()
{
    delete m_pBounceMat;
}

void APropTramp::ProcessParams(AEntityParams *a_pProperties)
{
    AProp::ProcessParams(a_pProperties);

    TBOOL bTrampolineOn = TFALSE;
    a_pProperties->GetBoolValue(&bTrampolineOn, "TrampolineOn");
    m_iState = (bTrampolineOn == TTRUE) ? STATE_On : STATE_Off;

    m_pBounceMat->FindAnimations();
    m_iAnimIdleOff = CreateManualAnimation("anim_idleoff");
    m_iAnimIdleOn = CreateManualAnimation("anim_idleon");
    m_iAnimActivate = CreateManualAnimation("anim_activate");
    AddManualAnimation(m_iState == STATE_Off ? m_iAnimIdleOff : m_iAnimIdleOn, 0.0f, 0.15f, 1.0f, 1.0f);
}

void APropTramp::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Touched) {
        // A character touches it.
        const AEntityTouch *pTouch = (const AEntityTouch *)a_rcPacket.m_pData;
        if (TStringManager::String8CompareNoCase(pTouch->m_szGroup, "mat") == 0 && m_iState == STATE_On)
            m_pBounceMat->AddEntity(a_pEntity);
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Trigger) {
        Activate();
    }
}

void APropTramp::Activate()
{
    if (m_iState == STATE_Off) {
        AddManualAnimation(m_iAnimActivate, 0.0f, 0.15f, 1.0f, 1.0f);
        m_iState = STATE_Activating;
    }
}

void APropTramp::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);
    m_pBounceMat->Tick(a_fDeltaTime);
    if (m_iState == STATE_Activating) {
        if (IsManualAnimationFinished(m_iAnimActivate)) {
            AddManualAnimation(m_iAnimIdleOn, 0.0f, 0.15f, 1.0f, 1.0f);
            m_iState = STATE_On;
        }
    }
}

TFLOAT APropTramp::UnkStripped() { return -1.0f; }
