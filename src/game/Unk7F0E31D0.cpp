// Registers class ACrustyArmoured.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "game/AEnemy.h"
#include "game/TUnkRootData.h"
#include "game/TUnk7F0DDC88Base.h"
#include "game/AModelInstance.h"

class TUnk7F0E5474 {
public:
    TUINT8 m_aUnk00[0x04];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TUINT8 m_aUnk0C[0x08];
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
    TINT m_iUnk24;
    TUINT8 m_aUnk28[0x20];
    TFLOAT m_fUnk48;
    TUINT8 m_aUnk4C[0x58];
    TFLOAT m_fUnkA4;
    TFLOAT m_fUnkA8;
    TUINT8 m_aUnkAC[0x2C];
    TFLOAT m_fUnkD8;
    TFLOAT m_fUnkDC;
    TFLOAT m_fUnkE0;
    TFLOAT m_fUnkE4;
    TFLOAT m_fUnkE8;
    TFLOAT m_fUnkEC;
    TUINT8 m_aUnkF0[0x28];
    TINT m_iUnk118;
    TINT m_iUnk11C;
    TFLOAT m_fUnk120;
};

class TUnk7F0E5470 {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0E5474 *m_pUnk14;
};

class TUnk7F0E31D0Data {
public:
    TUINT8 m_aUnk00[0x24];
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TUINT8 m_aUnk30[0x10];
    TINT m_iUnk40;
    TINT m_iUnk44;
    TUINT8 m_aUnk48[0x4];
    TINT m_iUnk4C;
    TUINT8 m_aUnk50[0x18];
    TINT m_iUnk68;
    TINT m_iUnk6C;
    TINT m_iUnk70;
};

class TUnk7F0E31D0Type {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0E31D0Data *m_pData;
};

class TUnk7F0E31D0Entity {
public:
    TUINT8 m_aUnk00[0x78];
    TUnk7F0E31D0Type *m_pType;
};

class TUnk7F15ED1C {
public:
    TUnk7F0E31D0Entity *m_pOwner;
    TUINT32 m_uUnk04;
    virtual ~TUnk7F15ED1C();
};

class AEnemyBehaviour : public TUnk7F15ED1C {
public:
    AEnemyBehaviour() __asm__("__15AEnemyBehaviourP11ABaseEntity");
    virtual ~AEnemyBehaviour();
    TUINT8 m_aUnk0C[0x18];
    TINT m_iUnk24;
    TUINT8 m_aUnk28[0xc8];
};

class TUnk7F0E31D0 : public AEnemyBehaviour {
public:
    TUnk7F0E31D0(TUnk7F0E31D0Entity *a_pOwner);
    virtual ~TUnk7F0E31D0();
    virtual void UnkSlot01() __asm__("Unk7F0C4B8C__15AEnemyBehaviourf");
    virtual void UnkSlot02() __asm__("Unk7F0C4B90__15AEnemyBehaviour");
    virtual void UnkSlot03() __asm__("Unk7F0C4B94__C15AEnemyBehaviour");
    virtual void UnkSlot04() __asm__("Unk7F0C4B9C__15AEnemyBehaviourP11ABaseEntityRC15AEntityIOPacket");
    virtual void UnkSlot05() __asm__("OnScheduleStarted__15AEnemyBehaviouri");
    virtual void UnkSlot06() __asm__("OnScheduleFinished__15AEnemyBehaviourii");
    virtual void UnkSlot07() __asm__("SelectSchedule__15AEnemyBehaviour");
    virtual void UnkSlot08() __asm__("UpdateEnvironment__15AEnemyBehaviour");
    virtual void UnkSlot09() __asm__("OnDeath__15AEnemyBehaviour");
    virtual void UnkSlot10() __asm__("SetSelectedEnemy__15AEnemyBehaviourP11ABaseEntity");
    virtual void UnkSlot11() __asm__("IsEnemy__15AEnemyBehaviourP11ABaseEntity");
    virtual void UnkSlot12() __asm__("fn_7F0E32A0");
    virtual void UnkSlot13() __asm__("EntityGroundPosition__12AAIBehaviourP8TVector4fP12TUnk7F082750i");
    virtual void UnkSlot14() __asm__("UpdateMemory__12AAIBehaviourf");
    virtual void UnkSlot15() __asm__("CustomizedUpdateEnvironment__12AAIBehaviouri");
    virtual void UnkSlot16() __asm__("OnEnemyInSight__15AEnemyBehaviourPQ212AAIBehaviour5Enemy");
    virtual void UnkSlot17() __asm__("JustBeenAttacked__15AEnemyBehaviourP11ABaseEntity");
    virtual void UnkSlot18() __asm__("BeenAttackedTimedout__12AAIBehaviour");
    virtual void UnkSlot19() __asm__("GetLOSCollisionFunctor__15AEnemyBehaviour");
    virtual TFLOAT Unk7F0E34DC();
    virtual TFLOAT Unk7F0E34F0();
    virtual TFLOAT Unk7F0E3504();
    virtual void UnkSlot23() __asm__("CalculateEnemyThreat__15AEnemyBehaviourPQ212AAIBehaviour5Enemyff");
    virtual void UnkSlot24() __asm__("AddedNewEnemy__15AEnemyBehaviourPQ212AAIBehaviour5Enemy");
    virtual void UnkSlot25() __asm__("fn_7F0E332C");
    virtual void UnkSlot26() __asm__("fn_7F0E33D4");
    virtual void UnkSlot27() __asm__("fn_7F0E347C");
    virtual void UnkSlot28() __asm__("GetAttackTypeForRanges__12AAIBehaviouri");
    virtual void UnkSlot29() __asm__("GetAttackPoint__15AEnemyBehaviourP11ABaseEntityP8TVector4f");
    virtual void UnkSlot30() __asm__("Unk7F0D0E74__15AEnemyBehaviourP11ABaseEntityi");
    virtual TINT Unk7F0E3278();
    virtual void UnkSlot32() __asm__("SelectEnemy__15AEnemyBehaviour");
    virtual void UnkSlot33() __asm__("SelectIdleSchedule__15AEnemyBehaviour");
    virtual void UnkSlot34() __asm__("SelectAttackSchedule__15AEnemyBehaviour");
    virtual void UnkSlot35() __asm__("SelectAttackedSchedule__15AEnemyBehaviour");
    virtual TINT Unk7F0E323C();
    virtual TINT Unk7F0E3250();
    virtual TINT Unk7F0E3264();
    virtual void UnkSlot39() __asm__("fn_7F0E352C");
    virtual TINT Unk7F0E328C();
    virtual void UnkSlot41() __asm__("GetSituation__15AEnemyBehaviour");
    virtual TINT Unk7F0E3518();
};

class TUnk7F0E35B8 : public TUnk7F0DDC88Base {
public:
    TUnk7F0E35B8();
    virtual ~TUnk7F0E35B8();
    virtual void UnkSlot01() __asm__("Unk7F0C4B8C__11AAISchedulef");
    virtual void UnkSlot02() __asm__("Unk7F0C4B90__11AAISchedule");
    virtual void UnkSlot03() __asm__("fn_7F0D4328");
    virtual void UnkSlot04() __asm__("Unk7F0C4B9C__12TUnk7F0C4B38");
    virtual void Unk7F0E3624();
    virtual void UnkSlot06() __asm__("fn_7F0D41F4");
    virtual void UnkSlot07() __asm__("CanScheduleInterrupt__11AAISchedulei");
    virtual void UnkSlot08() __asm__("fn_7F0D2F14");
    virtual void UnkSlot09() __asm__("fn_7F0E3644");
    virtual void UnkSlot10() __asm__("fn_7F0D3E94");
    virtual void UnkSlot11() __asm__("fn_7F0D3F6C");
    virtual void UnkSlot12() __asm__("fn_7F0D41C4");
    virtual void UnkSlot13() __asm__("fn_7F0D41D4");
    virtual void UnkSlot14() __asm__("fn_7F0D41E4");
    virtual void UnkSlot15() __asm__("fn_7F0D4188");

    void fn_7F0D429C() __asm__("fn_7F0D429C");

    TUINT8 m_aUnk0C[0x40];
};

class ACrustyArmouredBase {
public:
    virtual TClass *GetClass() const;
};

class ACrustyArmoured : public ACrustyArmouredBase {
    TDECLARE_CLASS();

public:
    ACrustyArmoured() __asm__("fn_7F0E3714");

    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    void Unk7F0CC1B8() __asm__("fn_7F0CC1B8");
    void Unk7F0E5384() __asm__("fn_7F0E5384");
    void Unk7F0E50F0() __asm__("fn_7F0E50F0");

    TUINT8 m_aUnk04[0xC];
    TMatrix44 m_oMatrix;
    TUINT8 m_aUnk50[0x28];
    TUnk7F0E5470 *m_pUnk78;
    TUINT8 m_aUnk7C[0xA8];
    TINT m_iUnk124;
    TUINT8 m_aUnk128[0xC8];
    TINT m_iUnk1F0;
    TUINT8 m_aUnk1F4[0x8];
    TINT m_iUnk1FC;
    TUINT8 *m_pUnk200;
    TUINT8 m_aUnk204[0x2C];
    AModelInstance *m_pUnk230;
    TUINT8 m_aUnk234[0xC];
    TFLOAT m_fUnk240;
    TUINT8 m_aUnk244[0x4];
    TINT m_iUnk248;
    TFLOAT m_fUnk24C;

    TINT Unk7F0E5470();
    TINT Unk7F0E5480();
    TFLOAT Unk7F0E5490();
    TFLOAT Unk7F0E54A0();
    TFLOAT Unk7F0E54B0();
    TINT Unk7F0E54C0();
    TFLOAT Unk7F0E54D0();
    TFLOAT Unk7F0E54E0();
    TFLOAT Unk7F0E54F0();
    TFLOAT Unk7F0E5500();
    TFLOAT Unk7F0E5510();
    TFLOAT Unk7F0E5520();
    TFLOAT Unk7F0E5530();
    TFLOAT Unk7F0E5540();
    TINT Unk7F0E5550();
    TINT Unk7F0E5560();
    TFLOAT Unk7F0E5570();
    TFLOAT Unk7F0E55E8();
    TFLOAT Unk7F0E55F8();
    TINT Unk7F0E57B4();
    TFLOAT Unk7F0E57BC();

    void Unk7F0E4FE8();
    void Unk7F0E5000();
    void Unk7F0E4650(TINT a_iDelta);
    void Unk7F0E3F20();
    void Unk7F0E53D0();
};

extern TFLOAT lbl_8005DB70[];
extern void *lbl_8013556C;
extern TINT lbl_80135570;

TClass *ACrustyArmoured::GetClass() const { return &ms_oClass; }
TObject *ACrustyArmoured::CreateTObject() { return (TObject *)new ACrustyArmoured(); }
TObject *ACrustyArmoured::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACrustyArmoured(); }
void ACrustyArmoured::InitialiseClass() {}
void ACrustyArmoured::DeinitialiseClass() {}
TClass ACrustyArmoured::ms_oClass("ACrustyArmoured", &AEnemy::ms_oClass, ACrustyArmoured::CreateTObject, ACrustyArmoured::CreateTObjectInPlace,
                       ACrustyArmoured::InitialiseClass, ACrustyArmoured::DeinitialiseClass, 0x10000,
                       sizeof(ACrustyArmoured), 16);

TUnk7F0E31D0::TUnk7F0E31D0(TUnk7F0E31D0Entity *) : AEnemyBehaviour() {}
TUnk7F0E31D0::~TUnk7F0E31D0() {}
TUnk7F0E35B8::TUnk7F0E35B8() {}
TUnk7F0E35B8::~TUnk7F0E35B8() {}
void TUnk7F0E35B8::Unk7F0E3624() { fn_7F0D429C(); }

void ACrustyArmoured::Unk7F0E4FE8()
{
    m_iUnk248 = 0;
    m_fUnk24C = 0.0f;
}

void ACrustyArmoured::Unk7F0E5000()
{
    SetState(0x14);
}

void ACrustyArmoured::Unk7F0E4650(TINT a_iDelta)
{
    if (m_iUnk1FC != 0)
        m_iUnk1F0 -= a_iDelta;
    else
        m_iUnk124 -= a_iDelta;
}

void ACrustyArmoured::Unk7F0E3F20()
{
    Unk7F0CC1B8();
    m_pUnk230->SetMatrix(m_oMatrix);
}

void ACrustyArmoured::Unk7F0E53D0()
{
    Unk7F0E5384();
    Unk7F0E50F0();
}

void Unk7F0E56A0()
{
    if (lbl_8013556C != TNULL) {
        TFree(lbl_8013556C);
        lbl_8013556C = TNULL;
    }
    lbl_80135570 = 0;
}

TINT ACrustyArmoured::Unk7F0E5470() { return m_pUnk78->m_pUnk14->m_iUnk04; }
TINT ACrustyArmoured::Unk7F0E5480() { return m_pUnk78->m_pUnk14->m_iUnk08; }
TFLOAT ACrustyArmoured::Unk7F0E5490() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TFLOAT ACrustyArmoured::Unk7F0E54A0() { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TFLOAT ACrustyArmoured::Unk7F0E54B0() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TINT ACrustyArmoured::Unk7F0E54C0() { return m_pUnk78->m_pUnk14->m_iUnk24; }
TFLOAT ACrustyArmoured::Unk7F0E54D0() { return m_pUnk78->m_pUnk14->m_fUnk48; }
TFLOAT ACrustyArmoured::Unk7F0E54E0() { return m_pUnk78->m_pUnk14->m_fUnk20; }
TFLOAT ACrustyArmoured::Unk7F0E54F0() { return m_pUnk78->m_pUnk14->m_fUnkD8; }
TFLOAT ACrustyArmoured::Unk7F0E5500() { return m_pUnk78->m_pUnk14->m_fUnkDC; }
TFLOAT ACrustyArmoured::Unk7F0E5510() { return m_pUnk78->m_pUnk14->m_fUnkE0; }
TFLOAT ACrustyArmoured::Unk7F0E5520() { return m_pUnk78->m_pUnk14->m_fUnkEC; }
TFLOAT ACrustyArmoured::Unk7F0E5530() { return m_pUnk78->m_pUnk14->m_fUnkE4; }
TFLOAT ACrustyArmoured::Unk7F0E5540() { return m_pUnk78->m_pUnk14->m_fUnkE8; }
TINT ACrustyArmoured::Unk7F0E5550() { return m_pUnk78->m_pUnk14->m_iUnk118; }
TINT ACrustyArmoured::Unk7F0E5560() { return m_pUnk78->m_pUnk14->m_iUnk11C; }
TFLOAT ACrustyArmoured::Unk7F0E5570() { return m_pUnk78->m_pUnk14->m_fUnk120; }
TFLOAT ACrustyArmoured::Unk7F0E55E8() { return m_pUnk78->m_pUnk14->m_fUnkA4; }
TFLOAT ACrustyArmoured::Unk7F0E55F8() { return m_pUnk78->m_pUnk14->m_fUnkA8; }
TINT ACrustyArmoured::Unk7F0E57B4() { return 11; }
TFLOAT ACrustyArmoured::Unk7F0E57BC() { return lbl_8005DB70[0]; }

TINT TUnk7F0E31D0::Unk7F0E323C() { return m_pOwner->m_pType->m_pData->m_iUnk68; }
TINT TUnk7F0E31D0::Unk7F0E3250() { return m_pOwner->m_pType->m_pData->m_iUnk6C; }
TINT TUnk7F0E31D0::Unk7F0E3264() { return m_pOwner->m_pType->m_pData->m_iUnk70; }
TINT TUnk7F0E31D0::Unk7F0E3278() { return m_pOwner->m_pType->m_pData->m_iUnk40; }
TINT TUnk7F0E31D0::Unk7F0E328C() { return m_pOwner->m_pType->m_pData->m_iUnk44; }
TFLOAT TUnk7F0E31D0::Unk7F0E34DC() { return m_pOwner->m_pType->m_pData->m_fUnk24; }
TFLOAT TUnk7F0E31D0::Unk7F0E34F0() { return m_pOwner->m_pType->m_pData->m_fUnk28; }
TFLOAT TUnk7F0E31D0::Unk7F0E3504() { return m_pOwner->m_pType->m_pData->m_fUnk2C; }
TINT TUnk7F0E31D0::Unk7F0E3518() { return m_pOwner->m_pType->m_pData->m_iUnk4C; }
