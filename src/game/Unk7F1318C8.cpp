// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropTeleportBlocker: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TUnkProperties;

class AInvisibleEntity : public TObject {
public:
    AInvisibleEntity() __asm__("fn_7F0C95A4");
    virtual ~AInvisibleEntity();

    virtual void Unk7F0C210C() __asm__("fn_7F0C210C");
    virtual void Unk7F0C27F0() __asm__("OnLODChanging__11ABaseEntityi");
    virtual void Unk7F0C211C() __asm__("fn_7F0C211C");
    virtual void Unk7F0C27F4() __asm__("PostCreate__11ABaseEntity");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0C27F8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F1319B4(TUnkProperties *a_pProperties) __asm__("fn_7F0C23A4");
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
    virtual void Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void Unk7F0C29BC() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void Unk7F0C29C0() __asm__("OnEnterState__11ABaseEntityi");

    static TClass ms_oClass;
};

class APropTeleportBlocker : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropTeleportBlocker();

    APropTeleportBlocker() __asm__("fn_7F131938");

    virtual void Unk7F1319B4(TUnkProperties *a_pProperties);

    TUINT8 m_aUnk[0x9c];
    TINT m_iPreventTeleportIn;
    TINT m_iPreventTeleportOut;
    TUINT8 m_aUnk2[8];
};

TBOOL fn_7F0C8EF8(TUnkProperties *a_pProperties, TINT *a_pValue, const char *a_pName) __asm__("Unk7F0C8EF8__12TUnk7F069E78PiPCc");

TClass *APropTeleportBlocker::GetClass() const { return &ms_oClass; }
TObject *APropTeleportBlocker::CreateTObject() { return (TObject *)new APropTeleportBlocker(); }
TObject *APropTeleportBlocker::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTeleportBlocker(); }
void APropTeleportBlocker::InitialiseClass() {}
void APropTeleportBlocker::DeinitialiseClass() {}
TClass APropTeleportBlocker::ms_oClass("APropTeleportBlocker", &AInvisibleEntity::ms_oClass, APropTeleportBlocker::CreateTObject, APropTeleportBlocker::CreateTObjectInPlace,
                       APropTeleportBlocker::InitialiseClass, APropTeleportBlocker::DeinitialiseClass, 0x0,
                       sizeof(APropTeleportBlocker), 16);

APropTeleportBlocker::APropTeleportBlocker()
    : m_iPreventTeleportIn(1)
    , m_iPreventTeleportOut(0)
{
}

APropTeleportBlocker::~APropTeleportBlocker() {}

void APropTeleportBlocker::Unk7F1319B4(TUnkProperties *a_pProperties)
{
    AInvisibleEntity::Unk7F1319B4(a_pProperties);
    fn_7F0C8EF8(a_pProperties, &m_iPreventTeleportIn, "PreventTeleportIn");
    fn_7F0C8EF8(a_pProperties, &m_iPreventTeleportOut, "PreventTeleportOut");
}
