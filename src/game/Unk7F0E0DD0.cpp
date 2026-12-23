// Unit 0x7F0E0DD0-0x7F0E0EC8: AVolcanicGruntMeleeSchedule.

#include <new>
#include "game/TGruntMissileData.h"

class TUnk7F0DA93C {
public:
    TGruntMissileEntity *m_pEntity;
    TUINT32 m_uUnk04;
    virtual ~TUnk7F0DA93C();
};

class TUnk7F0DB938 : public TUnk7F0DA93C {
public:
    TUnk7F0DB938();
    virtual ~TUnk7F0DB938();
    TUINT8 m_aUnk0C[0x34];
    AEnemyBehaviour *m_pUnk40;
    TUINT8 m_aUnk44[0x8];
};

class AVolcanicGruntMeleeSchedule : public TUnk7F0DB938 {
public:
    AVolcanicGruntMeleeSchedule();
    virtual ~AVolcanicGruntMeleeSchedule();
    virtual void UnkSlot01() __asm__("Unk7F0C4B8C__11AAISchedulef");
    virtual void UnkSlot02() __asm__("Unk7F0C4B90__11AAISchedule");
    virtual void UnkSlot03() __asm__("fn_7F0D4328");
    virtual void UnkSlot04() __asm__("Unk7F0C4B9C__12TUnk7F0C4B38");
    virtual void Unk7F0E0EA8();
    virtual void UnkSlot06() __asm__("fn_7F0D41F4");
    virtual void UnkSlot07() __asm__("CanScheduleInterrupt__11AAISchedulei");
    virtual void UnkSlot08() __asm__("UnkSlot08__12TUnk7F0DA93Ci");
    virtual void UnkSlot09() __asm__("UnkSlot09__12TUnk7F0DA93Cif");
    virtual void UnkSlot10() __asm__("fn_7F0D3E94");
    virtual void UnkSlot11() __asm__("UnkSlot11__12TUnk7F0DA93Cii");
    virtual TFLOAT Unk7F0E0E3C();
    virtual TFLOAT Unk7F0E0E80();
    virtual TFLOAT Unk7F0E0E94();
    virtual void UnkSlot15() __asm__("UnkSlot15__12TUnk7F0DA93CiP8TVector4");

    void fn_7F0DBA10() __asm__("fn_7F0DBA10");
    TFLOAT fn_7F0D41C4() __asm__("fn_7F0D41C4");
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

AVolcanicGruntMeleeSchedule::AVolcanicGruntMeleeSchedule()
{
}

AVolcanicGruntMeleeSchedule::~AVolcanicGruntMeleeSchedule()
{
}

TFLOAT AVolcanicGruntMeleeSchedule::Unk7F0E0E3C()
{
    if (m_pUnk40->m_iUnk24 == 0)
        return m_pEntity->m_pTypeData->m_pData->m_f94;
    return fn_7F0D41C4();
}

TFLOAT AVolcanicGruntMeleeSchedule::Unk7F0E0E80() { return m_pEntity->m_pTypeData->m_pData->m_f30; }

TFLOAT AVolcanicGruntMeleeSchedule::Unk7F0E0E94() { return m_pEntity->m_pTypeData->m_pData->m_f34; }

void AVolcanicGruntMeleeSchedule::Unk7F0E0EA8()
{
    fn_7F0DBA10();
}

TFLOAT AVolcanicGruntMeleeSchedule::UnkStripped() { return -1.0f; }
