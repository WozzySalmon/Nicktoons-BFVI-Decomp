// Stub written by tools/gen_class_stubs.py: only the registration of
// class AEnemyWrapper: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still
// the original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

struct AEntityIOPacket;

class ABaseEntity : public TObject {
public:
    ABaseEntity() __asm__("fn_7F0C1E34");
    virtual ~ABaseEntity();
    virtual void UnkSlot4() __asm__("fn_7F0C210C");
    virtual void OnLODChanging(TINT a_iLOD) __asm__("OnLODChanging__11ABaseEntityi");
    virtual void UnkSlot6() __asm__("fn_7F0C211C");
    virtual void PostCreate() __asm__("PostCreate__11ABaseEntity");
    virtual void Destroy() __asm__("Destroy__11ABaseEntity");
    virtual void OnDataLoad() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F0E79B4(void *a_pUnk) = 0;
    virtual void UnkSlot11() __asm__("fn_7F0C27FC");
    virtual void UnkSlot12() __asm__("fn_7F0C2808");
    virtual void UnkSlot13() __asm__("fn_7F0C2838");
    virtual void UnkSlot14() __asm__("fn_7F0C2870");
    virtual void UnkSlot15() __asm__("fn_7F0C289C");
    virtual void *GetModelComponent() __asm__("GetModelComponent__11ABaseEntity");
    virtual void UnkSlot17() __asm__("fn_7F0C2920");
    virtual void UnkSlot18() __asm__("fn_7F0C2928");
    virtual void UnkSlot19() __asm__("fn_7F0C2930");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket)
        __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void UnkSlot21() __asm__("fn_7F0C293C");
    virtual void OnTouched(void *a_pUnk1, void *a_pUnk2, void *a_pUnk3) __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void PreRenderUpdate() __asm__("PreRenderUpdate__11ABaseEntity");
    virtual void UnkSlot24() __asm__("fn_7F0C2974");
    virtual void UnkSlot25() __asm__("fn_7F0C297C");
    virtual void UnkSlot26() __asm__("fn_7F0C2988");
    virtual void UnkSlot27() __asm__("fn_7F0C2284");
    virtual void UnkSlot28() __asm__("fn_7F0C29C4");
    virtual void UnkSlot29() __asm__("fn_7F0C2990");
    virtual void UnkSlot30() __asm__("fn_7F0C2998");
    virtual void UnkSlot31() __asm__("fn_7F0C29A0");
    virtual void UnkSlot32() __asm__("fn_7F0C29AC");
    virtual void UnkSlot33() __asm__("fn_7F0C29B4");
    virtual void UnkSlot34() __asm__("fn_7F0C22DC");
    virtual void OnLeaveState(TINT a_iState) __asm__("OnLeaveState__11ABaseEntityi");
    virtual void OnEnterState(TINT a_iState) __asm__("OnEnterState__11ABaseEntityi");
    void Unk7F0C2134(TINT a_iUnk) __asm__("fn_7F0C2134");
    static TClass ms_oClass;

    TUINT8 m_aUnk04[0x6c];
    TUINT32 *m_pUnk70;
    TUINT8 m_aUnk74[0x1c];
};

class AEnemyWrapper : public ABaseEntity {
    TDECLARE_CLASS();

public:
    virtual ~AEnemyWrapper();
    virtual void Unk7F0E79B4(void *a_pUnk) __asm__("fn_7F0E79B4");

    AEnemyWrapper();

    TINT m_iUnk90;
    TINT m_iUnk94;
    TINT m_iUnk98;
    TINT m_iUnk9C;
    TINT m_iUnkA0;
    TUINT8 m_aUnkA4[0xc];
};

TClass *AEnemyWrapper::GetClass() const { return &ms_oClass; }
TObject *AEnemyWrapper::CreateTObject() { return (TObject *)new AEnemyWrapper(); }
TObject *AEnemyWrapper::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AEnemyWrapper(); }
void AEnemyWrapper::InitialiseClass() {}
void AEnemyWrapper::DeinitialiseClass() {}
TClass AEnemyWrapper::ms_oClass("AEnemyWrapper", &ABaseEntity::ms_oClass, AEnemyWrapper::CreateTObject, AEnemyWrapper::CreateTObjectInPlace,
                       AEnemyWrapper::InitialiseClass, AEnemyWrapper::DeinitialiseClass, 0x10000,
                       sizeof(AEnemyWrapper), 16);

AEnemyWrapper::AEnemyWrapper()
{
    m_iUnk98 = -1;
    m_iUnk94 = 0;
    m_iUnk90 = -1;
    m_iUnk9C = 0;
    m_iUnkA0 = -1;
    *m_pUnk70 |= 0x80;
    Unk7F0C2134(0);
    *m_pUnk70 |= 0x4000;
}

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
    TFLOAT m_fUnk50;
    TFLOAT m_fUnk54;
    TFLOAT m_fUnk58;
    TFLOAT m_fUnk5C;
    TFLOAT m_fUnk60;
    TFLOAT m_fUnk64;
    TINT m_iUnk68;
    TINT m_iUnk6C;
    TINT m_iUnk70;
    TUINT8 m_aUnk74[0x10];
    TFLOAT m_fUnk84;
    TFLOAT m_fUnk88;
    TFLOAT m_fUnk8C;
    TFLOAT m_fUnk90;
    TFLOAT m_fUnk94;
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

class TUnk7F0CF19CBase {
public:
    TUnk7F0E6F68Entity *m_pEntity;
    TINT m_iUnk04;

    virtual ~TUnk7F0CF19CBase();
    virtual void UnkSlot2() __asm__("fn_7F0CF3C8");
    virtual void UnkSlot3() __asm__("fn_7F0CF254");
    virtual void UnkSlot4() __asm__("fn_7F0D2AA0");
    virtual void UnkSlot5() __asm__("fn_7F0CFDD0");
    virtual void UnkSlot6() __asm__("fn_7F0D0220");
    virtual void UnkSlot7() __asm__("fn_7F0D02F0");
    virtual void UnkSlot8() __asm__("fn_7F0D04EC");
    virtual void UnkSlot9() __asm__("fn_7F0CF904");
    virtual void UnkSlot10() __asm__("fn_7F0D0038");
    virtual void UnkSlot11() __asm__("fn_7F0D2ACC");
    virtual void UnkSlot12() __asm__("fn_7F0D17C8");
    virtual void UnkSlot13() __asm__("fn_7F15F604");
    virtual void UnkSlot14() __asm__("fn_7F15FD00");
    virtual void UnkSlot15() __asm__("fn_7F15EF58");
    virtual void UnkSlot16() __asm__("fn_7F15FE18");
    virtual void UnkSlot17() __asm__("fn_7F0CFCE4");
    virtual void UnkSlot18() __asm__("fn_7F0D00C8");
    virtual void UnkSlot19() __asm__("fn_7F15EFB8");
    virtual void UnkSlot20() __asm__("fn_7F0D2B0C");
    virtual TFLOAT GetLOSMemoryTime() __asm__("fn_7F15FE2C");
    virtual TFLOAT GetAttackedTimeOut() __asm__("fn_7F15FE38");
    virtual TFLOAT GetBeenAttackedTime() __asm__("fn_7F15FE44");
    virtual void UnkSlot24() __asm__("fn_7F0D132C");
    virtual void UnkSlot25() __asm__("fn_7F0D0D40");
    virtual TBOOL Unk7F0E7038(TFLOAT *a_pf1, TFLOAT *a_pf2, TINT a_iIndex) __asm__("fn_7F15F8C4");
    virtual TBOOL Unk7F0E70A4(TFLOAT *a_pf1, TFLOAT *a_pf2, TINT a_iIndex) __asm__("fn_7F15F8DC");
    virtual TFLOAT Unk7F0E7110() __asm__("fn_7F15F8F4");
    virtual void UnkSlot29() __asm__("fn_7F15F760");
    virtual void UnkSlot30() __asm__("fn_7F0D2230");
    virtual void UnkSlot31() __asm__("fn_7F0D0E74");
    virtual TINT GetSelectEnemyType() __asm__("fn_7F0D2B04");
    virtual void UnkSlot33() __asm__("fn_7F0D0F08");
    virtual void UnkSlot34() __asm__("fn_7F0D0734");
    virtual void UnkSlot35() __asm__("fn_7F0D0A70");
    virtual void UnkSlot36() __asm__("fn_7F0D0C30");
    virtual TINT Unk7F0E6FD4() = 0;
    virtual TINT Unk7F0E6FE8() = 0;
    virtual TINT Unk7F0E6FFC() = 0;
    virtual void Unk7F0E71A0(TFLOAT *a_p0, TFLOAT *a_p1, TFLOAT *a_p2, TFLOAT *a_p3,
                             TFLOAT *a_p4, TFLOAT *a_p5) __asm__("fn_7F0D26DC");
    virtual TINT GetMaxMobSquadSize() __asm__("fn_7F0D2B14");
    virtual void UnkSlot42() __asm__("fn_7F0D06F8");
    virtual TINT Unk7F0E718C() __asm__("fn_7F0D2B1C");
};

class TUnk7F0CF19C : public TUnk7F0CF19CBase {
public:
    TUnk7F0CF19C() __asm__("fn_7F0CF19C");
    virtual ~TUnk7F0CF19C();

    TUINT8 m_aUnk0C[0x18];
    TINT m_iUnk24;
    TUINT8 m_aUnk28[0xc8];
};

class ADamnBirdBehaviour : public TUnk7F0CF19C {
public:
    ADamnBirdBehaviour();
    virtual ~ADamnBirdBehaviour();

    virtual TINT Unk7F0E6FD4();
    virtual TINT Unk7F0E6FE8();
    virtual TINT Unk7F0E6FFC();
    virtual TINT GetSelectEnemyType();
    virtual TINT GetMaxMobSquadSize();
    virtual TFLOAT GetLOSMemoryTime();
    virtual TFLOAT GetAttackedTimeOut();
    virtual TFLOAT GetBeenAttackedTime();
    virtual TINT Unk7F0E718C();
    virtual TBOOL Unk7F0E7038(TFLOAT *a_pf1, TFLOAT *a_pf2, TINT a_iIndex);
    virtual TBOOL Unk7F0E70A4(TFLOAT *a_pf1, TFLOAT *a_pf2, TINT a_iIndex);
    virtual TFLOAT Unk7F0E7110();
    virtual void Unk7F0E71A0(TFLOAT *a_p0, TFLOAT *a_p1, TFLOAT *a_p2, TFLOAT *a_p3,
                             TFLOAT *a_p4, TFLOAT *a_p5);
};

ADamnBirdBehaviour::ADamnBirdBehaviour() {}

ADamnBirdBehaviour::~ADamnBirdBehaviour() {}

TINT ADamnBirdBehaviour::Unk7F0E6FD4() { return m_pEntity->m_pTypeData->m_pEnemyData->m_iUnk68; }
TINT ADamnBirdBehaviour::Unk7F0E6FE8() { return m_pEntity->m_pTypeData->m_pEnemyData->m_iUnk6C; }
TINT ADamnBirdBehaviour::Unk7F0E6FFC() { return m_pEntity->m_pTypeData->m_pEnemyData->m_iUnk70; }
TINT ADamnBirdBehaviour::GetSelectEnemyType() { return m_pEntity->m_pTypeData->m_pEnemyData->m_iUnk40; }
TINT ADamnBirdBehaviour::GetMaxMobSquadSize() { return m_pEntity->m_pTypeData->m_pEnemyData->m_iMaxMobSquadSize; }
TFLOAT ADamnBirdBehaviour::GetLOSMemoryTime() { return m_pEntity->m_pTypeData->m_pEnemyData->m_fLOSMemoryTime; }
TFLOAT ADamnBirdBehaviour::GetAttackedTimeOut() { return m_pEntity->m_pTypeData->m_pEnemyData->m_fAttackedTimeOut; }
TFLOAT ADamnBirdBehaviour::GetBeenAttackedTime() { return m_pEntity->m_pTypeData->m_pEnemyData->m_fBeenAttackedTime; }
TINT ADamnBirdBehaviour::Unk7F0E718C() { return m_pEntity->m_pTypeData->m_pEnemyData->m_iUnk4C; }

TBOOL ADamnBirdBehaviour::Unk7F0E7038(TFLOAT *a_pf1, TFLOAT *a_pf2, TINT a_iIndex)
{
    if (a_iIndex == -1)
        a_iIndex = m_iUnk24;

    if (a_iIndex == 0) {
        *a_pf1 = m_pEntity->m_pTypeData->m_pEnemyData->m_fUnk84;
        *a_pf2 = m_pEntity->m_pTypeData->m_pEnemyData->m_fUnk88;
        return TTRUE;
    }
    return TUnk7F0CF19CBase::Unk7F0E7038(a_pf1, a_pf2, a_iIndex);
}

TBOOL ADamnBirdBehaviour::Unk7F0E70A4(TFLOAT *a_pf1, TFLOAT *a_pf2, TINT a_iIndex)
{
    if (a_iIndex == -1)
        a_iIndex = m_iUnk24;

    if (a_iIndex == 0) {
        *a_pf1 = m_pEntity->m_pTypeData->m_pEnemyData->m_fUnk8C;
        *a_pf2 = m_pEntity->m_pTypeData->m_pEnemyData->m_fUnk90;
        return TTRUE;
    }
    return TUnk7F0CF19CBase::Unk7F0E70A4(a_pf1, a_pf2, a_iIndex);
}

TFLOAT ADamnBirdBehaviour::Unk7F0E7110()
{
    if (m_iUnk24 == 0)
        return m_pEntity->m_pTypeData->m_pEnemyData->m_fUnk94;

    return TUnk7F0CF19CBase::Unk7F0E7110();
}

void ADamnBirdBehaviour::Unk7F0E71A0(TFLOAT *a_p0, TFLOAT *a_p1, TFLOAT *a_p2, TFLOAT *a_p3,
                                     TFLOAT *a_p4, TFLOAT *a_p5)
{
    *a_p0 = m_pEntity->m_pTypeData->m_pEnemyData->m_fUnk50;
    *a_p1 = m_pEntity->m_pTypeData->m_pEnemyData->m_fUnk60;
    *a_p2 = m_pEntity->m_pTypeData->m_pEnemyData->m_fUnk54;
    *a_p3 = m_pEntity->m_pTypeData->m_pEnemyData->m_fUnk64;
    *a_p4 = m_pEntity->m_pTypeData->m_pEnemyData->m_fUnk58;
    *a_p5 = m_pEntity->m_pTypeData->m_pEnemyData->m_fUnk5C;
}

class AModelInstance {
public:
    void GetBoneMatrix(TINT a_iBone, TMatrix44 *a_pMatrix) __asm__("fn_7F026A38");
};

extern void *lbl_80135124;
void fn_7F025DB0(void *a_pManager, AModelInstance *a_pModel) __asm__("fn_7F025DB0");

class TUnk7F0E722C {
public:
    void *m_pUnk00;
    AModelInstance *m_pModel;
    TINT m_iUnk08;
    TUINT8 m_aUnk0C[4];
    TVector4 m_vUnk10;
    TVector4 m_vUnk20;
    TINT m_iBone;
    TINT m_iUnk34;
    TINT m_iUnk38;

    virtual ~TUnk7F0E722C();
    void Unk7F0E77A8(TVector4 *a_pOut);
};

TUnk7F0E722C::~TUnk7F0E722C()
{
    fn_7F025DB0(lbl_80135124, m_pModel);
}

void TUnk7F0E722C::Unk7F0E77A8(TVector4 *a_pOut)
{
    TMatrix44 mat;
    m_pModel->GetBoneMatrix(m_iBone, &mat);
    *a_pOut = mat.GetTranslation();
}

class TUnk7F0D2C6CBase {
public:
    TUINT8 m_aUnk00[8];

    virtual ~TUnk7F0D2C6CBase();
    virtual void UnkSlot2() __asm__("fn_7F160544");
    virtual void UnkSlot3() __asm__("fn_7F1604B0");
    virtual void UnkSlot4() __asm__("fn_7F0D4328");
    virtual void UnkSlot5() __asm__("fn_7F0C4B9C");
    virtual TINT Unk7F0E7870(TINT a_iIndex) __asm__("fn_7F0D429C");
    virtual void UnkSlot7() __asm__("fn_7F0D41F4");
    virtual void UnkSlot8() __asm__("fn_7F161390");
    virtual void UnkSlot9() __asm__("fn_7F0D2F14");
    virtual void UnkSlot10() __asm__("fn_7F0D3638");
    virtual void UnkSlot11() __asm__("fn_7F0D3E94");
    virtual void UnkSlot12() __asm__("fn_7F0D3F6C");
    virtual void UnkSlot13() __asm__("fn_7F0D41C4");
    virtual void UnkSlot14() __asm__("fn_7F0D41D4");
    virtual void UnkSlot15() __asm__("fn_7F0D41E4");
    virtual void UnkSlot16() __asm__("fn_7F0D4188");
};

class TUnk7F0D2C6C : public TUnk7F0D2C6CBase {
public:
    TUnk7F0D2C6C() __asm__("fn_7F0D2C6C");
    virtual ~TUnk7F0D2C6C();

    TUINT8 m_aUnk0C[0x34];
    TINT m_iUnk40;
    TUINT8 m_aUnk44[4];
    TINT m_iUnk48;
};

class TUnk7F0E7804 : public TUnk7F0D2C6C {
public:
    TUnk7F0E7804();
    virtual ~TUnk7F0E7804();
    virtual TINT Unk7F0E7870(TINT a_iIndex);
};

TUnk7F0E7804::TUnk7F0E7804() {}

TUnk7F0E7804::~TUnk7F0E7804() {}

TINT TUnk7F0E7804::Unk7F0E7870(TINT a_iIndex)
{
    return TUnk7F0D2C6C::Unk7F0E7870(a_iIndex);
}
