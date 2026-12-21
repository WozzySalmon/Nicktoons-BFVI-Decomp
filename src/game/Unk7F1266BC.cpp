// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropQuicksand: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

struct TUnk7F1269CMsg {
    TINT m_iType;
    void *m_pData;

    TUnk7F1269CMsg(TINT a_iType, void *a_pData)
        : m_iType(a_iType)
        , m_pData(a_pData)
    {
    }
};

struct TUnk7F0CFlags {
    TUINT32 m_uFlags;
};

class TUnk7F0CB7D4Base {
public:
    void *m_pUnk0;
};

class TUnk7F0CB7D4 : public TUnk7F0CB7D4Base {
public:
    virtual ~TUnk7F0CB7D4();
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
    virtual void Slot19(AInvisibleEntity *a_pEntity, const TUnk7F1269CMsg &a_rMsg) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");

    TUINT8 m_aUnk04[0x3c];
    TVector4 m_vUnk40;
    TVector4 m_vUnk50;
    TUINT8 m_aUnk60[0x0c];
    TFLOAT m_fUnk6C;
    TUnk7F0CFlags *m_pUnk70;
    TUINT8 m_aUnk74[0x2c];
};

class ASandMonster : public AInvisibleEntity {
public:
    static TClass ms_oClass;

    TFLOAT Unk7F0D7D38() const;
    void Unk7F0D8BD4();
};

class ARockMonster : public AInvisibleEntity {
public:
    static TClass ms_oClass;

    TFLOAT Unk7F0DEF90();
    void Unk7F0DEFA0() __asm__("fn_7F0DEFA0");
};

class APropQuicksand : public AInvisibleEntity, public TUnk7F0CB7D4 {
    TDECLARE_CLASS();

public:
    APropQuicksand() __asm__("fn_7F12672C");
    virtual ~APropQuicksand();
    virtual void Slot19(AInvisibleEntity *a_pEntity, const TUnk7F1269CMsg &a_rMsg) __asm__("HandleEntityIO__14APropQuicksandP11ABaseEntityRC15AEntityIOPacket");

    TINT Unk7F1268FC(AInvisibleEntity *a_pEntity, TFLOAT a_fScale) __asm__("fn_7F1268FC");

    TUINT8 m_aUnkA8[8];
    TINT m_iUnkB0;
    TFLOAT m_fUnkB4;
    TFLOAT m_fUnkB8;
    TUINT8 m_aUnkBC[4];
};

TClass *APropQuicksand::GetClass() const { return &ms_oClass; }
TObject *APropQuicksand::CreateTObject() { return (TObject *)new APropQuicksand(); }
TObject *APropQuicksand::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropQuicksand(); }
void APropQuicksand::InitialiseClass() {}
void APropQuicksand::DeinitialiseClass() {}
TClass APropQuicksand::ms_oClass("APropQuicksand", &AInvisibleEntity::ms_oClass, APropQuicksand::CreateTObject, APropQuicksand::CreateTObjectInPlace,
                       APropQuicksand::InitialiseClass, APropQuicksand::DeinitialiseClass, 0x10000,
                       sizeof(APropQuicksand), 16);

void APropQuicksand::Slot19(AInvisibleEntity *a_pEntity, const TUnk7F1269CMsg &a_rMsg)
{
    if (a_rMsg.m_iType != 3) {
        return;
    }
    if ((a_pEntity->m_pUnk70->m_uFlags & 0x10) != 0) {
        a_pEntity->Slot19(this, TUnk7F1269CMsg(0x11, TNULL));
        a_pEntity->Slot19(this, TUnk7F1269CMsg(0x12, TNULL));
        a_pEntity->Slot19(this, TUnk7F1269CMsg(0x1b, TNULL));
        return;
    }
    if (m_iUnkB0 != 0) {
        return;
    }
    TClass *pSandClass = &ASandMonster::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pSandClass)) {
        TFLOAT fScale = ((ASandMonster *)a_pEntity)->Unk7F0D7D38();
        if (Unk7F1268FC(a_pEntity, fScale) == 1) {
            ((ASandMonster *)a_pEntity)->Unk7F0D8BD4();
        }
    } else {
        TClass *pRockClass = &ARockMonster::ms_oClass;
        if (a_pEntity->GetClass()->IsA(pRockClass)) {
            TFLOAT fScale = ((ARockMonster *)a_pEntity)->Unk7F0DEF90();
            if (Unk7F1268FC(a_pEntity, fScale) == 1) {
                ((ARockMonster *)a_pEntity)->Unk7F0DEFA0();
            }
        }
    }
}
