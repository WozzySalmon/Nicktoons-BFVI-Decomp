#include <new>
#include "toshi/TObject.h"

class TUnk7F082750 {
public:
    TUINT8 m_aUnk[0x8c];
    TINT m_iUnk8C;
};

class TUnk7F0C23A4;

void fn_7F0C8D90(TUnk7F0C23A4 *a_pObj, TINT *a_pOut, const char *a_szName) __asm__("Unk7F0C8D90__12TUnk7F069E78PiPCc");

class AInvisibleEntity : public TObject {
public:
    AInvisibleEntity() __asm__("fn_7F0C95A4");
    virtual ~AInvisibleEntity();

    virtual void Unk7F0C210C(TFLOAT a_fValue) __asm__("fn_7F0C210C");
    virtual void Unk7F0C27F0() __asm__("OnLODChanging__11ABaseEntityi");
    virtual void Unk7F0C211C() __asm__("fn_7F0C211C");
    virtual void Unk7F0C27F4() __asm__("PostCreate__11ABaseEntity");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0C27F8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F0C23A4(TUnk7F0C23A4 *a_pReader) __asm__("fn_7F0C23A4");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0C2808() __asm__("fn_7F0C2808");
    virtual void Unk7F0C9724() __asm__("fn_7F0C9724");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C97F4() __asm__("fn_7F0C97F4");
    virtual void Unk7F0C2918() __asm__("GetModelComponent__11ABaseEntity");
    virtual void Unk7F0C2920() __asm__("Unk7F0C2920__11ABaseEntity");
    virtual void Unk7F0C2928() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void Unk7F0C2930() __asm__("Unk7F0C2930__11ABaseEntity");
    virtual void Unk7F0C2938() __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void Unk7F0C293C() __asm__("fn_7F0C293C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0C2970() __asm__("PreRenderUpdate__11ABaseEntity");
    virtual TUnk7F082750 *Unk7F0C9A40() __asm__("Unk7F0C9A40__16AInvisibleEntity");
    virtual void Unk7F0C297C() __asm__("fn_7F0C297C");
    virtual void Unk7F0C2988() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Unk7F0C9684() __asm__("fn_7F0C9684");
    virtual void Unk7F0C29C4() __asm__("fn_7F0C29C4");
    virtual void Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Unk7F0C29A0() __asm__("fn_7F0C29A0");
    virtual void Unk7F0C29AC() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void Unk7F0C29B4() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual void Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void Unk7F0C29BC() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void Unk7F0C29C0() __asm__("OnEnterState__11ABaseEntityi");

    static TClass ms_oClass;

    TUINT8 m_aUnk[0x68];
    TFLOAT m_fUnk6C;
    TUINT32 *m_pUnk70;
    TUINT8 m_aUnk74[0x1c];
    TUnk7F082750 *m_pUnk90;
    TUINT8 m_aUnk94[0xc];
};

class APropClimbable : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropClimbable();
    virtual ~APropClimbable();

    virtual void Unk7F0C210C(TFLOAT a_fValue);
    virtual void Unk7F0C27F4();
    virtual void Unk7F0C23A4(TUnk7F0C23A4 *a_pReader);
    virtual void Unk7F0C2938();

    TINT m_iType;
    TUINT8 m_aUnkA4[0xc];
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

TClass *APropClimbable::GetClass() const { return &ms_oClass; }
TObject *APropClimbable::CreateTObject() { return (TObject *)new APropClimbable(); }
TObject *APropClimbable::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropClimbable(); }
void APropClimbable::InitialiseClass() {}
void APropClimbable::DeinitialiseClass() {}
TClass APropClimbable::ms_oClass("APropClimbable", &AInvisibleEntity::ms_oClass, APropClimbable::CreateTObject, APropClimbable::CreateTObjectInPlace,
                       APropClimbable::InitialiseClass, APropClimbable::DeinitialiseClass, 0x10000,
                       sizeof(APropClimbable), 16);

APropClimbable::APropClimbable() {
    m_iType = 0;
    *m_pUnk70 |= 0x4000;
}

APropClimbable::~APropClimbable() {}

void APropClimbable::Unk7F0C23A4(TUnk7F0C23A4 *a_pReader) {
    AInvisibleEntity::Unk7F0C23A4(a_pReader);
    m_iType = 0;
    fn_7F0C8D90(a_pReader, &m_iType, "Type");
}

void APropClimbable::Unk7F0C27F4() {
    Unk7F0C9A40()->m_iUnk8C = -1;
}

void APropClimbable::Unk7F0C210C(TFLOAT a_fValue) {
    AInvisibleEntity::Unk7F0C210C(a_fValue);
}

void APropClimbable::Unk7F0C2938() {}

TFLOAT APropClimbable::UnkStripped() { return -1.0f; }
