#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AEntityIOPacket.h"
#include "game/APropDoor.h"
#include "game/AEntityParams.h"

TClass *APropDoor::GetClass() const { return &ms_oClass; }
TObject *APropDoor::CreateTObject() { return (TObject *)new APropDoor(); }
TObject *APropDoor::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropDoor(); }
void APropDoor::InitialiseClass() {}
void APropDoor::DeinitialiseClass() {}
TClass APropDoor::ms_oClass("APropDoor", &AProp::ms_oClass, APropDoor::CreateTObject, APropDoor::CreateTObjectInPlace,
                       APropDoor::InitialiseClass, APropDoor::DeinitialiseClass, 0x10000,
                       sizeof(APropDoor), 16);

APropDoor::APropDoor()
{
    m_iAnimOpen = -1;
    m_iAnimClose = -1;
    m_bStartOpen = TFALSE;
    m_eState = State_Closed;
}

APropDoor::~APropDoor() {}

void APropDoor::ProcessParams(AEntityParams *a_pProperties)
{
    AProp::ProcessParams(a_pProperties);
    a_pProperties->GetBoolValue(&m_bStartOpen, "StartOpen");
    m_iAnimOpen = CreateManualAnimation("anim_open");
    m_iAnimClose = CreateManualAnimation("anim_close");
    if (m_bStartOpen != TFALSE) {
        AddManualAnimation(m_iAnimOpen, -1.0f, 0.15f, 1.0f, 1.0f);
        m_eState = State_Open;
    } else {
        AddManualAnimation(m_iAnimClose, -1.0f, 0.15f, 1.0f, 1.0f);
        m_eState = State_Closed;
    }
}

void APropDoor::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);
    if (m_eState == State_Opening) {
        if (IsManualAnimationFinished(m_iAnimOpen) == TFALSE)
            m_eState = State_Open;
    } else if (m_eState == State_Closing) {
        if (IsManualAnimationFinished(m_iAnimClose) == TFALSE)
            m_eState = State_Closed;
    }
    Unk7F1203C4();
}

void APropDoor::Unk7F1203C4() {}

void APropDoor::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_Trigger) {
        if (m_eState == State_Closed)
            Open();
        else if (m_eState == State_Open)
            Close();
    } else if (a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_Open && m_eState == State_Closed) {
        Open();
    } else if (a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_Close && m_eState == State_Open) {
        Close();
    } else if (a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_Reset) {
        if (m_eState == State_Closed) {
            KillManualAllAnimations();
            AddManualAnimation(m_iAnimClose, 0.0f, 0.15f, 1.0f, 0.0f);
            m_eState = State_Open;
        } else if (m_eState == State_Open) {
            KillManualAllAnimations();
            AddManualAnimation(m_iAnimOpen, 0.0f, 0.15f, 1.0f, 0.0f);
            m_eState = State_Closed;
        }
    }
}

void APropDoor::Open()
{
    KillManualAllAnimations();
    AddManualAnimation(m_iAnimOpen, 0.0f, 0.0f, 1.0f, 1.0f);
    m_eState = State_Opening;
}

void APropDoor::Close()
{
    KillManualAllAnimations();
    AddManualAnimation(m_iAnimClose, 0.0f, 0.0f, 1.0f, 1.0f);
    m_eState = State_Closing;
}

TFLOAT APropDoor::UnkStripped() { return -1.0f; }
