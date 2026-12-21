#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"

class AGreatCarapaceHead;

struct TUnkEventData {
    TINT m_iUnk0;
};

struct TUnkEvent {
    TINT m_iUnk0;
    TUnkEventData *m_pUnk4;
};

struct TUnkFlagEntry {
    TINT m_iFlags;
    TINT m_iUnk4;
    TINT m_iUnk8;
};

struct TUnkEffectData {
    TUINT8 m_aPad00[0x10];
    TVector4 m_oVec10;
    TVector4 m_oVec20;
    TUINT8 m_aPad30[0x50];
    TINT m_iFlags80;
    TINT m_iUnk84;
    TUINT32 m_uiUnk88;
    TINT m_iUnk8C;
    TUINT8 m_aPad90[0x30];
};

class TUnkEffectBase : public TUnkEffectData {
public:
    virtual ~TUnkEffectBase();
};

class TUnkEffect : public TUnkEffectBase {
public:
    TUnkEffect(AGreatCarapaceHead *a_pOwner, TINT a_iUnk, TINT a_iFlags) __asm__("fn_7F082750");

    TUINT8 m_aPadC4[0xc];
};

class ABaseEntity : public TObject {
    TDECLARE_CLASS();

public:
    ABaseEntity() __asm__("fn_7F0C1E34");
    virtual ~ABaseEntity();

    virtual void Unk7F0C210C(TFLOAT a_fValue) __asm__("fn_7F0C210C");
    virtual void Unk7F0C27F0() __asm__("OnLODChanging__11ABaseEntityi");
    virtual void Unk7F0C211C() __asm__("fn_7F0C211C");
    virtual void Unk7F0C27F4() __asm__("PostCreate__11ABaseEntity");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0C27F8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F0C23A4(void *a_pArg) __asm__("fn_7F0C23A4");
    virtual TFLOAT Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0C2808(TBOOL a_bValue) __asm__("fn_7F0C2808");
    virtual void Unk7F0EE530(const TVector4 &a_rVec) __asm__("fn_7F0C2838");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0EE29C(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0C289C");
    virtual TINT Unk7F0C2918() __asm__("GetModelComponent__11ABaseEntity");
    virtual TINT Unk7F0C2920() __asm__("Unk7F0C2920__11ABaseEntity");
    virtual TINT Unk7F0C2928() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual TINT Unk7F0C2930() __asm__("Unk7F0C2930__11ABaseEntity");
    virtual void Unk7F0EE25C(void *a_pArg1, TUnkEvent *a_pEvent) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual TVector4 Unk7F0C293C() __asm__("fn_7F0C293C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0C2970() __asm__("PreRenderUpdate__11ABaseEntity");
    virtual TUnkEffect *Unk7F0EE788() __asm__("Unk7F0C2974__11ABaseEntity");
    virtual TFLOAT Unk7F0C297C() __asm__("fn_7F0C297C");
    virtual TINT Unk7F0C2988() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Unk7F0EE484(TVector4 a_oVec) __asm__("fn_7F0C2284");
    virtual TVector4 Unk7F0EE668() __asm__("fn_7F0C29C4");
    virtual TINT Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual TINT Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual TFLOAT Unk7F0C29A0() __asm__("fn_7F0C29A0");
    virtual TINT Unk7F0C29AC() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual TINT Unk7F0C29B4() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual TBOOL Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void Unk7F0C29BC() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void Unk7F0C29C0() __asm__("OnEnterState__11ABaseEntityi");

    TUINT32 m_uiNode04;
    TUINT32 m_uiNode08;
    TINT16 m_iUnk0C;
    TINT16 m_iUnk0E;
    TMatrix44 m_oMatrix;
    TVector4 m_oVec50;
    TINT m_iUnk60;
    TINT m_iUnk64;
    TFLOAT m_fUnk68;
    TFLOAT m_fUnk6C;
    TUnkFlagEntry *m_pFlags;
    void *m_pUnk74;
    void *m_pUnk78;
    void *m_pUnk7C;
    TINT m_iUnk80;
    TUINT8 m_aUnk84[0xc];
};

class AGreatCarapaceHead : public ABaseEntity {
    TDECLARE_CLASS();

public:
    AGreatCarapaceHead() __asm__("fn_7F0EE074");
    virtual ~AGreatCarapaceHead();

    virtual void Unk7F0EE530(const TVector4 &a_rVec);
    virtual void Unk7F0EE29C(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0EE29C");
    virtual void Unk7F0EE25C(void *a_pArg1, TUnkEvent *a_pEvent);
    virtual TUnkEffect *Unk7F0EE788();
    virtual void Unk7F0EE484(TVector4 a_oVec);
    virtual TVector4 Unk7F0EE668();

    void Unk7F0EE1A0(ABaseEntity *a_pOwner);

    ABaseEntity *m_pOwner90;
    TUnkEffect *m_pEffect94;
    TUINT8 m_aUnk98[8];
};

TFLOAT Unk7F1724A4(TVector4 *a_pVec) __asm__("Magnitude__C8TVector4");
void Unk7F0EBBA8(void *a_pOwner, void *a_pArg) __asm__("fn_7F0EBBA8");

TClass *AGreatCarapaceHead::GetClass() const { return &ms_oClass; }
TObject *AGreatCarapaceHead::CreateTObject() { return (TObject *)new AGreatCarapaceHead(); }
TObject *AGreatCarapaceHead::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGreatCarapaceHead(); }
void AGreatCarapaceHead::InitialiseClass() {}
void AGreatCarapaceHead::DeinitialiseClass() {}
TClass AGreatCarapaceHead::ms_oClass("AGreatCarapaceHead", &ABaseEntity::ms_oClass, AGreatCarapaceHead::CreateTObject, AGreatCarapaceHead::CreateTObjectInPlace,
                       AGreatCarapaceHead::InitialiseClass, AGreatCarapaceHead::DeinitialiseClass, 0x10000,
                       sizeof(AGreatCarapaceHead), 16);

AGreatCarapaceHead::~AGreatCarapaceHead() {
    if (m_pEffect94 != TNULL) {
        delete m_pEffect94;
    }
}

void AGreatCarapaceHead::Unk7F0EE25C(void *a_pArg1, TUnkEvent *a_pEvent) {
    if (a_pEvent->m_iUnk0 == 5 && a_pEvent->m_pUnk4->m_iUnk0 == 0x10) {
        Unk7F0EBBA8(m_pOwner90, a_pArg1);
    }
}

TUnkEffect *AGreatCarapaceHead::Unk7F0EE788() {
    return m_pEffect94;
}
