#include <new>
#include "toshi/TObject.h"

class TUnk7F0CFlags {
public:
    TUINT32 m_uFlags;
};

class AInvisibleEntity : public TObject {
public:
    static TClass ms_oClass;

    AInvisibleEntity() __asm__("fn_7F0C95A4");
    virtual ~AInvisibleEntity();

    virtual void Unk7F0C210C(TFLOAT a_fDelta) __asm__("fn_7F0C210C");
    virtual void Unk7F0C27F0() __asm__("OnLODChanging__11ABaseEntityi");
    virtual void Unk7F0C211C() __asm__("fn_7F0C211C");
    virtual void Unk7F0C27F4() __asm__("PostCreate__11ABaseEntity");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0C27F8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F0C23A4(void *a_pProps) __asm__("fn_7F0C23A4");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0C2808() __asm__("fn_7F0C2808");
    virtual void Unk7F0C9724() __asm__("fn_7F0C9724");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C97F4() __asm__("fn_7F0C97F4");
    virtual void Unk7F0C2918() __asm__("GetModelComponent__11ABaseEntity");
    virtual void Unk7F0C2920() __asm__("Unk7F0C2920__11ABaseEntity");
    virtual void Unk7F0C2928() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void Unk7F0C2930() __asm__("Unk7F0C2930__11ABaseEntity");
    virtual void Unk7F0C2938(void *a_pSender, void *a_pEvent) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void Unk7F0C293C() __asm__("fn_7F0C293C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0C2970() __asm__("PreRenderUpdate__11ABaseEntity");
    virtual void Unk7F0C9A40() __asm__("Unk7F0C9A40__16AInvisibleEntity");
    virtual void Unk7F0C297C() __asm__("fn_7F0C297C");
    virtual void Unk7F0C2988() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Unk7F0C9684() __asm__("fn_7F0C9684");
    virtual void Unk7F0C29C4() __asm__("fn_7F0C29C4");
    virtual void Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Unk7F0C29A0() __asm__("fn_7F0C29A0");
    virtual void Unk7F0C29AC() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void Unk7F0C29B4() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual TBOOL Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void Unk7F0C29BC() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void Unk7F0C29C0() __asm__("OnEnterState__11ABaseEntityi");

    TUINT8 m_aUnk04[0x6c];
    TUnk7F0CFlags *m_pUnk70;
    TUINT8 m_aUnk74[0x2c];
};

class TUnk7F0CB7D4 {
public:
    void *m_pUnk0;

    virtual ~TUnk7F0CB7D4();
    virtual void Unk7F0C23A4(void *a_pProps) __asm__("fn_7F0CB868");
    virtual void Unk7F0C27F4() __asm__("fn_7F0CB8DC");
    virtual void Unk7F0CBAC4(void *a_pTrigger) __asm__("fn_7F0CBAC4");
    virtual void Unk7F0CBC24(void *a_pTrigger) __asm__("fn_7F0CBC24");
    virtual TBOOL Unk7F0CBD18() __asm__("fn_7F0CBD18");
};

class APropTrigger : public AInvisibleEntity, public TUnk7F0CB7D4 {
    TDECLARE_CLASS();

public:
    APropTrigger() __asm__("fn_7F128B40");
    virtual ~APropTrigger();

    virtual void Unk7F0C210C(TFLOAT a_fDelta);
    virtual TBOOL Unk7F129278(void *a_pObject);
    virtual void Unk7F128DD8() __asm__("fn_7F128DD8");
    virtual void Unk7F128EF8();

    void Unk7F128E28(TINT a_iUnk) __asm__("fn_7F128E28");

    TUINT8 m_aUnkA8[8];
    TINT m_iUnkB0;
    TUINT8 m_aUnkB4[0x0c];
    TFLOAT m_fUnkC0;
    TUINT8 m_aUnkC4[0x60];
    TINT m_iUnk124;
    TUINT8 m_aUnk128[8];
};

TClass *APropTrigger::GetClass() const { return &ms_oClass; }
TObject *APropTrigger::CreateTObject() { return (TObject *)new APropTrigger(); }
TObject *APropTrigger::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTrigger(); }
void APropTrigger::InitialiseClass() {}
void APropTrigger::DeinitialiseClass() {}
TClass APropTrigger::ms_oClass("APropTrigger", &AInvisibleEntity::ms_oClass, APropTrigger::CreateTObject, APropTrigger::CreateTObjectInPlace,
                       APropTrigger::InitialiseClass, APropTrigger::DeinitialiseClass, 0x10000,
                       sizeof(APropTrigger), 16);

void APropTrigger::Unk7F0C210C(TFLOAT a_fDelta)
{
    AInvisibleEntity::Unk7F0C210C(a_fDelta);
    if (m_iUnkB0 != 0) {
        m_fUnkC0 -= a_fDelta;
        if (!(m_fUnkC0 >= 0.0f)) {
            if (m_iUnk124 == 8 || m_iUnk124 == 9) {
                Unk7F128E28(m_iUnk124);
                m_iUnk124 = 0;
            } else {
                Unk7F128DD8();
            }
            m_iUnkB0 = 0;
            m_pUnk70->m_uFlags &= ~0x100;
        }
    }
}
