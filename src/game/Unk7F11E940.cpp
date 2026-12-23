// Unit 0x7F11E940-0x7F11EDF4: ACounter, which sets off its targets once enough
// different entities have triggered it.
#include <new>
#include "toshi/TObject.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/ABaseEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F0CB7D4.h"

extern T2GlobalAllocator lbl_80136388;

class ACounter : public ABaseEntity, public TUnk7F0CB7D4 {
    TDECLARE_CLASS();

public:
    ACounter();
    virtual ~ACounter();
    virtual void Unk7F0C27F4();
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void Unk7F0EE25C(void *a_pArg1, TUnkEvent *a_pEvent);

    TUINT8 m_aUnk98[0x8];
    TINT m_iUnkA0;                  // 0xA0
    TINT m_iCount;                  // 0xA4: how many it takes
    TINT m_iNumTriggers;            // 0xA8
    TBOOL m_bActive;                // 0xAC
    // The entities that triggered it. The elements are 4 bytes but not TINT
    // (those vectors have their own functions in game/Unk7F065C84.cpp); TUINT
    // is a guess.
    T2DynamicVector<TUINT> m_oSeen;  // 0xB0
    TUINT8 m_aUnkC8[0x8];
};

TClass *ACounter::GetClass() const { return &ms_oClass; }
TObject *ACounter::CreateTObject() { return (TObject *)(ABaseEntity *)new ACounter(); }
TObject *ACounter::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)(ABaseEntity *)new (a_pPtr) ACounter(); }
void ACounter::InitialiseClass() {}
void ACounter::DeinitialiseClass() {}

ACounter::ACounter()
    : m_iUnkA0(-1), m_iCount(0), m_iNumTriggers(0), m_bActive(TFALSE), m_oSeen(&lbl_80136388, 5, 5)
{
}

ACounter::~ACounter() {}

void ACounter::Unk7F0C27F4()
{
    TUnk7F0CB7D4::Unk7F0C27F4();
}

void ACounter::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    ABaseEntity::Unk7F0C23A4(a_pProperties);
    TUnk7F0CB7D4::Unk7F0C23A4(a_pProperties);
    a_pProperties->Unk7F0C8D90(&m_iCount, "Count");
}

void ACounter::Unk7F0EE25C(void *a_pArg1, TUnkEvent *a_pEvent)
{
    ABaseEntity *pEntity = (ABaseEntity *)a_pArg1;
    switch (((AEntityIOPacket *)a_pEvent)->m_iUnk0) {
    case 16:
        m_bActive = TTRUE;
        break;
    case 1:
        if (m_bActive == TTRUE) {
            for (TINT i = 0; i < m_oSeen.Size(); i++) {
                if (m_oSeen.At(i) == pEntity->m_iUnk0E)
                    return;
            }
            m_oSeen.PushBack(pEntity->m_iUnk0E);
            m_iNumTriggers++;
            if (m_iNumTriggers >= m_iCount)
                Unk7F0CBAC4(this);
        }
        break;
    }
}

TClass ACounter::ms_oClass("ACounter", &ABaseEntity::ms_oClass, ACounter::CreateTObject, ACounter::CreateTObjectInPlace,
                       ACounter::InitialiseClass, ACounter::DeinitialiseClass, 0x0,
                       sizeof(ACounter), 16);
