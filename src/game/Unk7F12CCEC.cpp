// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropWater: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

class ABob {
public:
    static TClass ms_oClass;
};

struct TUnk7F12CE9CMsg {
    TINT m_iType;
    void *m_pData;
};

struct TUnk7F12CE9CData {
    void *m_pUnk0;
    TFLOAT m_fUnk4;
    TINT m_iUnk8;
    TINT m_iUnkC;
};

class AInvisibleEntity : public TObject {
public:
    static TClass ms_oClass;

    AInvisibleEntity() __asm__("fn_7F0C95A4");
    virtual ~AInvisibleEntity();

    virtual void Slot3(TFLOAT a_fVal) __asm__("fn_7F0C210C");
    virtual void Slot4() __asm__("OnLODChanging__11ABaseEntityi");
    virtual void Slot5() __asm__("fn_7F0C211C");
    virtual void Slot6() __asm__("PostCreate__11ABaseEntity");
    virtual void Slot7() __asm__("Destroy__11ABaseEntity");
    virtual void Slot8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Slot9(void *a_pUnk) __asm__("fn_7F0C23A4");
    virtual void Slot10() __asm__("fn_7F0C27FC");
    virtual void Slot11() __asm__("fn_7F0C2808");
    virtual void Slot12() __asm__("fn_7F0C9724");
    virtual void Slot13() __asm__("fn_7F0C2870");
    virtual void Slot14() __asm__("fn_7F0C97F4");
    virtual void Slot15() __asm__("GetModelComponent__11ABaseEntity");
    virtual void Slot16() __asm__("Unk7F0C2920__11ABaseEntity");
    virtual void Slot17() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void Slot18() __asm__("Unk7F0C2930__11ABaseEntity");
    virtual void Slot19(AInvisibleEntity *a_pEntity, TUnk7F12CE9CMsg *a_pMsg) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void Slot20() __asm__("fn_7F0C293C");
    virtual void Slot21() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Slot22() __asm__("PreRenderUpdate__11ABaseEntity");
    virtual void Slot23() __asm__("Unk7F0C9A40__16AInvisibleEntity");
    virtual void Slot24() __asm__("fn_7F0C297C");
    virtual void Slot25() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Slot26() __asm__("fn_7F0C9684");
    virtual void Slot27() __asm__("fn_7F0C29C4");
    virtual TINT Slot28() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Slot29() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual TFLOAT Slot30() __asm__("fn_7F0C29A0");
    virtual void Slot31() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void Slot32() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual void Slot33() __asm__("fn_7F0C22DC");
    virtual void Slot34() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void Slot35() __asm__("OnEnterState__11ABaseEntityi");

    TUINT8 m_aUnk04[0x50 - 0x04];
    TVector4 m_vUnk50;
    TUINT8 m_aUnk60[0x6C - 0x60];
    TFLOAT m_fUnk6C;
    TUINT32 *m_pUnk70;
    TUINT8 m_aUnk74[0xA0 - 0x74];
};

class APropWater : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropWater() __asm__("fn_7F12CD5C");
    virtual ~APropWater();
    virtual void Slot3(TFLOAT a_fVal) __asm__("fn_7F12CE7C");
    virtual void Slot6() __asm__("fn_7F12CE40");
    virtual void Slot9(void *a_pUnk) __asm__("fn_7F12CDE0");
    virtual void Slot19(AInvisibleEntity *a_pEntity, TUnk7F12CE9CMsg *a_pMsg) __asm__("fn_7F12CE9C");
    virtual TINT Slot28() __asm__("fn_7F12D034");
    virtual TFLOAT Slot30() __asm__("fn_7F12CF78");

    TINT m_iUnkA0;
    TFLOAT m_fUnkA4;
    TUINT8 m_aUnkA8[8];
};

extern void *lbl_801355A0 __asm__("lbl_801355A0");
extern void *lbl_8013552C __asm__("lbl_8013552C");
extern const TCHAR lbl_80068C50[] __asm__("lbl_80068C50");

extern void fn_7F0C90AC(void *a_pUnk, TFLOAT *a_pOut, const TCHAR *a_szName) __asm__("fn_7F0C90AC");
extern void *fn_7F0C521C(void *a_pUnk, const TCHAR *a_szName) __asm__("fn_7F0C521C");
extern TBOOL fn_7F16DD34(TClass *a_pClass, TClass *a_pBase) __asm__("IsA__C6TClassPC6TClass");
extern TFLOAT fn_7F1724DC(const TVector4 *a_pVec) __asm__("MagnitudeXZ__C8TVector4");

TClass *APropWater::GetClass() const { return &ms_oClass; }
TObject *APropWater::CreateTObject() { return (TObject *)new APropWater(); }
TObject *APropWater::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropWater(); }
void APropWater::InitialiseClass() {}
void APropWater::DeinitialiseClass() {}
TClass APropWater::ms_oClass("APropWater", &AInvisibleEntity::ms_oClass, APropWater::CreateTObject, APropWater::CreateTObjectInPlace,
                       APropWater::InitialiseClass, APropWater::DeinitialiseClass, 0x10000,
                       sizeof(APropWater), 16);

APropWater::APropWater()
    : m_iUnkA0(1)
    , m_fUnkA4(0.0f)
{
}

APropWater::~APropWater()
{
    lbl_801355A0 = TNULL;
}

void APropWater::Slot3(TFLOAT a_fVal)
{
    AInvisibleEntity::Slot3(a_fVal);
}

void APropWater::Slot6()
{
    if (lbl_801355A0 == TNULL) {
        lbl_801355A0 = fn_7F0C521C(lbl_8013552C, lbl_80068C50);
    }
}

void APropWater::Slot9(void *a_pUnk)
{
    TFLOAT fElevation;
    fn_7F0C90AC(a_pUnk, &fElevation, "Elevation");
    m_fUnkA4 = fElevation * 0.017453294f;
    *m_pUnk70 |= 0x200000;
}

void APropWater::Slot19(AInvisibleEntity *a_pEntity, TUnk7F12CE9CMsg *a_pMsg)
{
    if (a_pMsg->m_iType == 2) {
        TClass *pBobClass = &ABob::ms_oClass;
        if (fn_7F16DD34(a_pEntity->GetClass(), pBobClass) != 0 && m_iUnkA0 == 1) {
            TUnk7F12CE9CData oData;
            oData.m_pUnk0 = lbl_801355A0;
            oData.m_iUnkC = 0;
            oData.m_iUnk8 = 0;
            oData.m_fUnk4 = m_fUnkA4;
            TUnk7F12CE9CMsg oMsg;
            oMsg.m_iType = 0x1c;
            oMsg.m_pData = &oData;
            a_pEntity->Slot19(this, &oMsg);
        }
    } else if (a_pMsg->m_iType == 1) {
        m_iUnkA0 ^= 1;
    }
}

TFLOAT APropWater::Slot30()
{
    return fn_7F1724DC(&m_vUnk50);
}

TINT APropWater::Slot28()
{
    return 1;
}
