// Registers class APropCheckpoint.
#include <new>
#include "toshi/TObject.h"
#include "game/APlayerEntity.h"
#include "game/APropCheckpoint.h"
#include "game/AEntityFlags.h"

TClass *APropCheckpoint::GetClass() const { return &ms_oClass; }
TObject *APropCheckpoint::CreateTObject() { return (TObject *)new APropCheckpoint(); }
TObject *APropCheckpoint::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropCheckpoint(); }
void APropCheckpoint::InitialiseClass() {}
void APropCheckpoint::DeinitialiseClass() {}
TClass APropCheckpoint::ms_oClass("APropCheckpoint", &AInvisibleEntity::ms_oClass, APropCheckpoint::CreateTObject, APropCheckpoint::CreateTObjectInPlace,
                       APropCheckpoint::InitialiseClass, APropCheckpoint::DeinitialiseClass, 0x10000,
                       sizeof(APropCheckpoint), 16);

APropCheckpoint::APropCheckpoint()
{
    m_iReached = 0;
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Asleep;
}

APropCheckpoint::~APropCheckpoint() {}

void APropCheckpoint::ProcessParams(AEntityParams *a_pProperties)
{
    AInvisibleEntity::ProcessParams(a_pProperties);
}

void APropCheckpoint::PostCreate() {}

void APropCheckpoint::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    TObject *pObject = (TObject *)a_pEntity;
    if (a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_Touched && pObject->IsA(&APlayerEntity::ms_oClass) &&
        static_cast<APlayerEntity *>(pObject)->m_bHuman != 0)
    {
        if (m_iReached == 0)
            m_iReached = DoLevelEvent();
    }
    else if (a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_Trigger)
    {
        if (m_iReached == 0)
            m_iReached = DoLevelEvent();
    }
    else if (a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_EventStarted || a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_EventDone)
    {
        m_iReached = 1;
    }
    else if (a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_Reset)
    {
        m_iReached = 0;
    }
}

TFLOAT APropCheckpoint::UnkStripped() { return -1.0f; }
