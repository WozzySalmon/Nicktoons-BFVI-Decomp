// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropCheckpoint: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TUnk7F069E78;

class APlayerEntity : public TObject {
public:
    static TClass ms_oClass;

    TUINT8 m_aUnk[0x11c];
    TINT m_iUnk120;
};

class AInvisibleEntity : public TObject {
public:
    AInvisibleEntity() __asm__("fn_7F0C95A4");
    virtual ~AInvisibleEntity();
    static TClass ms_oClass;

    virtual void Unk03() __asm__("fn_7F0C210C");
    virtual void Unk04() __asm__("OnLODChanging__11ABaseEntityi");
    virtual void Unk05() __asm__("fn_7F0C211C");
    virtual void Unk7F11EF08() __asm__("PostCreate__11ABaseEntity");
    virtual void Unk07() __asm__("Destroy__11ABaseEntity");
    virtual void Unk08() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F11EEE8(TUnk7F069E78 *a_pProperties) __asm__("fn_7F0C23A4");
    virtual void Unk10() __asm__("fn_7F0C27FC");
    virtual void Unk11() __asm__("fn_7F0C2808");
    virtual void Unk12() __asm__("fn_7F0C9724");
    virtual void Unk13() __asm__("fn_7F0C2870");
    virtual void Unk14() __asm__("fn_7F0C97F4");
    virtual void Unk15() __asm__("GetModelComponent__11ABaseEntity");
    virtual void Unk16() __asm__("Unk7F0C2920__11ABaseEntity");
    virtual void Unk17() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void Unk18() __asm__("Unk7F0C2930__11ABaseEntity");
    virtual void Unk7F11EF0C(TObject *a_pObject, TINT *a_piState) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void Unk20() __asm__("fn_7F0C293C");
    virtual void Unk21() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk22() __asm__("PreRenderUpdate__11ABaseEntity");
    virtual void Unk23() __asm__("Unk7F0C9A40__16AInvisibleEntity");
    virtual void Unk24() __asm__("fn_7F0C297C");
    virtual void Unk25() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Unk26() __asm__("fn_7F0C9684");
    virtual void Unk27() __asm__("fn_7F0C29C4");
    virtual void Unk28() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Unk29() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Unk30() __asm__("fn_7F0C29A0");
    virtual void Unk31() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void Unk32() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual TBOOL Unk33() __asm__("fn_7F0C22DC");
    virtual void Unk34() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void Unk35() __asm__("OnEnterState__11ABaseEntityi");

    TUINT8 m_aUnk04[0x6c];
    TUINT32 *m_pUnk70;
    TUINT8 m_aUnk74[0x2c];
};

class APropCheckpoint : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropCheckpoint();

    APropCheckpoint();
    virtual void Unk7F11EF08();
    virtual void Unk7F11EEE8(TUnk7F069E78 *a_pProperties);
    virtual void Unk7F11EF0C(TObject *a_pObject, TINT *a_piState);

    TINT m_iUnkA0;
    TUINT8 m_aUnkA4[0xc];
};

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
    m_iUnkA0 = 0;
    *m_pUnk70 |= 0x4000;
}

APropCheckpoint::~APropCheckpoint() {}

void APropCheckpoint::Unk7F11EF08() {}

void APropCheckpoint::Unk7F11EEE8(TUnk7F069E78 *a_pProperties)
{
    AInvisibleEntity::Unk7F11EEE8(a_pProperties);
}

void APropCheckpoint::Unk7F11EF0C(TObject *a_pObject, TINT *a_piState)
{
    if (*a_piState == 3 && a_pObject->IsA(&APlayerEntity::ms_oClass) &&
        static_cast<APlayerEntity *>(a_pObject)->m_iUnk120 != 0)
    {
        if (m_iUnkA0 == 0)
            m_iUnkA0 = Unk33();
    }
    else if (*a_piState == 1)
    {
        if (m_iUnkA0 == 0)
            m_iUnkA0 = Unk33();
    }
    else if (*a_piState == 8 || *a_piState == 9)
    {
        m_iUnkA0 = 1;
    }
    else if (*a_piState == 10)
    {
        m_iUnkA0 = 0;
    }
}
