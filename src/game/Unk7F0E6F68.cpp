// Registers class AEnemyWrapper.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"

class ABaseEntity : public TObject {
public:
    virtual ~ABaseEntity();
    static TClass ms_oClass;
};

class AEnemyWrapper : public ABaseEntity {
    TDECLARE_CLASS();

public:
    virtual ~AEnemyWrapper();

    AEnemyWrapper() __asm__("fn_7F0E7900");

    TUINT8 m_aUnk[0xac];
};

TClass *AEnemyWrapper::GetClass() const { return &ms_oClass; }
TObject *AEnemyWrapper::CreateTObject() { return (TObject *)new AEnemyWrapper(); }
TObject *AEnemyWrapper::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AEnemyWrapper(); }
void AEnemyWrapper::InitialiseClass() {}
void AEnemyWrapper::DeinitialiseClass() {}
TClass AEnemyWrapper::ms_oClass("AEnemyWrapper", &ABaseEntity::ms_oClass, AEnemyWrapper::CreateTObject, AEnemyWrapper::CreateTObjectInPlace,
                       AEnemyWrapper::InitialiseClass, AEnemyWrapper::DeinitialiseClass, 0x10000,
                       sizeof(AEnemyWrapper), 16);

AEnemyWrapper::~AEnemyWrapper() {}

class AEnemyData {
public:
    TUINT8 m_aUnk00[0x24];
    TFLOAT m_fLOSMemoryTime;
    TFLOAT m_fAttackedTimeOut;
    TFLOAT m_fBeenAttackedTime;
    TUINT8 m_aUnk30[0x10];
    TINT m_iUnk40;
    TINT m_iMaxMobSquadSize;
    TUINT8 m_aUnk48[0x4];
    TINT m_iUnk4C;
    TUINT8 m_aUnk50[0x18];
    TINT m_iUnk68;
    TINT m_iUnk6C;
    TINT m_iUnk70;
};

class AEnemyTypeData {
public:
    TUINT8 m_aUnk00[0x14];
    AEnemyData *m_pEnemyData;
};

class TUnk7F0E6F68Entity {
public:
    TUINT8 m_aUnk00[0x78];
    AEnemyTypeData *m_pTypeData;
};

class ADamnBirdBehaviour {
public:
    TUnk7F0E6F68Entity *m_pEntity;
    TUINT8 m_aUnk04[0xec];

    TINT Unk7F0E6FD4();
    TINT Unk7F0E6FE8();
    TINT Unk7F0E6FFC();
    TINT GetSelectEnemyType();
    TINT GetMaxMobSquadSize();
    TFLOAT GetLOSMemoryTime();
    TFLOAT GetAttackedTimeOut();
    TFLOAT GetBeenAttackedTime();
    TINT Unk7F0E718C();
};

TINT ADamnBirdBehaviour::Unk7F0E6FD4() { return m_pEntity->m_pTypeData->m_pEnemyData->m_iUnk68; }
TINT ADamnBirdBehaviour::Unk7F0E6FE8() { return m_pEntity->m_pTypeData->m_pEnemyData->m_iUnk6C; }
TINT ADamnBirdBehaviour::Unk7F0E6FFC() { return m_pEntity->m_pTypeData->m_pEnemyData->m_iUnk70; }
TINT ADamnBirdBehaviour::GetSelectEnemyType() { return m_pEntity->m_pTypeData->m_pEnemyData->m_iUnk40; }
TINT ADamnBirdBehaviour::GetMaxMobSquadSize() { return m_pEntity->m_pTypeData->m_pEnemyData->m_iMaxMobSquadSize; }
TFLOAT ADamnBirdBehaviour::GetLOSMemoryTime() { return m_pEntity->m_pTypeData->m_pEnemyData->m_fLOSMemoryTime; }
TFLOAT ADamnBirdBehaviour::GetAttackedTimeOut() { return m_pEntity->m_pTypeData->m_pEnemyData->m_fAttackedTimeOut; }
TFLOAT ADamnBirdBehaviour::GetBeenAttackedTime() { return m_pEntity->m_pTypeData->m_pEnemyData->m_fBeenAttackedTime; }
TINT ADamnBirdBehaviour::Unk7F0E718C() { return m_pEntity->m_pTypeData->m_pEnemyData->m_iUnk4C; }

class TUnk7F0E7804 {
public:
    TINT Unk7F0E7870(TINT a_iIndex);
};

TINT fn_7F0D429C(void *a_pSelf, TINT a_iIndex) __asm__("fn_7F0D429C");

TINT TUnk7F0E7804::Unk7F0E7870(TINT a_iIndex)
{
    return fn_7F0D429C(this, a_iIndex);
}
