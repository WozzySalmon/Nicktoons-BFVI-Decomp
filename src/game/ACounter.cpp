// Unit 0x7F11E940-0x7F11EDF4: ACounter, which sets off its targets once enough
// different entities have triggered it.
#include <new>
#include "toshi/TObject.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/ABaseEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityParams.h"
#include "game/ATriggerUtil.h"

extern T2GlobalAllocator g_oGlobalAllocator;

class ACounter : public ABaseEntity, public ATriggerUtil {
    TDECLARE_CLASS();

public:
    ACounter();
    virtual ~ACounter();
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);

    TINT m_iUnusedA0;                  // 0xA0
    TINT m_iCount;                  // 0xA4: how many it takes
    TINT m_iNumTriggers;            // 0xA8
    TBOOL m_bActive;                // 0xAC
    // The entities that triggered it. The elements are 4 bytes but not TINT
    // (those vectors have their own functions in game/AFullScreenPicture.cpp); TUINT
    // is a guess.
    T2DynamicVector<TUINT> m_oSeen;  // 0xB0
};

TClass *ACounter::GetClass() const { return &ms_oClass; }
TObject *ACounter::CreateTObject() { return (TObject *)(ABaseEntity *)new ACounter(); }
TObject *ACounter::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)(ABaseEntity *)new (a_pPtr) ACounter(); }
void ACounter::InitialiseClass() {}
void ACounter::DeinitialiseClass() {}

ACounter::ACounter()
    : m_iUnusedA0(-1), m_iCount(0), m_iNumTriggers(0), m_bActive(TFALSE), m_oSeen(&g_oGlobalAllocator, 5, 5)
{
}

ACounter::~ACounter() {}

void ACounter::PostCreate()
{
    ATriggerUtil::PostCreate();
}

void ACounter::ProcessParams(AEntityParams *a_pProperties)
{
    ABaseEntity::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);
    a_pProperties->GetValue(&m_iCount, "Count");
}

void ACounter::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    switch (a_rcPacket.m_iMessage) {
    case AEntityIOPacket::MESSAGE_TurnOn:
        m_bActive = TTRUE;
        break;
    case AEntityIOPacket::MESSAGE_Trigger:
        if (m_bActive == TTRUE) {
            for (TINT i = 0; i < m_oSeen.Size(); i++) {
                if (m_oSeen.At(i) == a_pCaller->m_iEntityID)
                    return;
            }
            m_oSeen.PushBack(a_pCaller->m_iEntityID);
            m_iNumTriggers++;
            if (m_iNumTriggers >= m_iCount)
                TriggerAllTargets(this);
        }
        break;
    }
}

TClass ACounter::ms_oClass("ACounter", &ABaseEntity::ms_oClass, ACounter::CreateTObject, ACounter::CreateTObjectInPlace,
                       ACounter::InitialiseClass, ACounter::DeinitialiseClass, 0x0,
                       sizeof(ACounter), 16);
