// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGreatCarapace: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

class AVisibleEntity;
class TUnkCarapacePart;

struct AEntityIOPacket {
    TINT m_iUnk0;
    void *m_pUnk4;
};

class AVisibleEntity : public TObject {
public:
    static TClass ms_oClass;
    virtual ~AVisibleEntity();
    virtual void Unk7F0CC0A4(TFLOAT a_fUnk) __asm__("fn_7F0CC0A4");
    virtual void Unk7F0CC204(TINT a_iUnk) __asm__("fn_7F0CC204");
    virtual void Unk7F0CBEE0() __asm__("fn_7F0CBEE0");
    virtual void Unk7F0C27F4() __asm__("PostCreate__11ABaseEntity");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0C27F8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F0C23A4(void *a_pArg) __asm__("fn_7F0C23A4");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0CC2B0(TBOOL a_bFlag) __asm__("fn_7F0CC2B0");
    virtual void Unk7F0C2838(const TVector4 &a_rcVec) __asm__("fn_7F0C2838");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C289C(const class TMatrix44 &a_rcMatrix) __asm__("fn_7F0C289C");
    virtual void Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual void Unk7F0C2928() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void Unk7F0C2938(void *a_pCaller, const AEntityIOPacket &a_rPacket) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
};


class TUnkCarapacePart {
public:
    TUINT8 m_aUnk00[0x10];
    TVector4 m_vUnk10;
    TVector4 m_vUnk20;
    TUINT8 m_aUnk30[0x50];
    TUINT32 m_uiFlags80;
    TUINT8 m_aUnk84[0x8C - 0x84];
    TINT m_iUnk8C;
};

class AGreatCarapace : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    struct TStage {
        union {
            TUINT32 m_iUnk0;
            AVisibleEntity *m_pEntity;
        };
        TFLOAT m_fUnk4;
        TFLOAT m_fUnk8;
        TUINT8 m_aUnkC[0x10 - 0xC];
        TUINT32 m_uiFlags10;
        TUINT8 m_aUnk14[0xE0 - 0x14];
        TUINT32 m_uiFlagsE0;
        TUINT8 m_aUnkE4[0x1B0 - 0xE4];
        TUINT32 m_uiFlags1B0;
        TUINT8 m_aUnk1B4[0x280 - 0x1B4];
    };

    AGreatCarapace() __asm__("fn_7F0E9064");
    ~AGreatCarapace();

    TUINT8 m_aUnk04[0x10 - 0x04];
    TUINT8 m_aUnk10[0x10];
    TVector4 m_vUnk20;
    TUINT8 m_aUnk30[0x10];
    TVector4 m_vUnk40;
    TVector4 m_vUnk50;
    TUINT8 m_aUnk60[0x8];
    TFLOAT m_fUnk68;
    TUINT8 m_aUnk6C[0x4];
    TUINT32 *m_pUnk70;
    TUINT8 m_aUnk74[0x134 - 0x74];
    TINT m_iUnk134;
    TUINT8 m_aUnk138[0x194 - 0x138];
    TUnkCarapacePart *m_pUnk194;
    TUINT8 m_aUnk198[0x6B0 - 0x198];
    TStage m_aStages[7];
    TUINT8 m_aUnk1830[0x1880 - 0x1830];
    TUINT8 m_aUnk1880[0x1A80 - 0x1880];

    TUnkCarapacePart *Unk7F0ECEE8();
    const TCHAR *Unk7F0ECEF0();
    void Unk7F0EA6F0();
    void Unk7F0ECC64();
    TBOOL Unk7F0EC328();
    TBOOL Unk7F0EC364();
    TStage *Unk7F0EC6D0();
    TBOOL Unk7F0EC700(TINT a_iUnk);
    void Unk7F0EB68C(void *a_pCaller, AEntityIOPacket *a_pPacket);
    void Unk7F0EC67C(TStage *a_pStage);
    void Unk7F0EC19C() __asm__("fn_7F0EC19C");
};


extern const TCHAR *lbl_80135574;

TClass *AGreatCarapace::GetClass() const { return &ms_oClass; }
TObject *AGreatCarapace::CreateTObject() { return (TObject *)new AGreatCarapace(); }
TObject *AGreatCarapace::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGreatCarapace(); }
void AGreatCarapace::InitialiseClass() {}
void AGreatCarapace::DeinitialiseClass() {}
TClass AGreatCarapace::ms_oClass("AGreatCarapace", &AVisibleEntity::ms_oClass, AGreatCarapace::CreateTObject, AGreatCarapace::CreateTObjectInPlace,
                       AGreatCarapace::InitialiseClass, AGreatCarapace::DeinitialiseClass, 0x10000,
                       sizeof(AGreatCarapace), 16);

struct TUnk7F0E8CA4Inner {
    TUINT8 m_aUnk00[0x24];
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TUINT8 m_aUnk30[0x10];
    TUINT32 m_iUnk40;
    TUINT32 m_iUnk44;
    TUINT8 m_aUnk48[4];
    TUINT32 m_iUnk4C;
    TFLOAT m_fUnk50;
    TFLOAT m_fUnk54;
    TFLOAT m_fUnk58;
    TFLOAT m_fUnk5C;
    TFLOAT m_fUnk60;
    TFLOAT m_fUnk64;
    TUINT32 m_iUnk68;
    TUINT32 m_iUnk6C;
    TUINT32 m_iUnk70;
    TUINT8 m_aUnk74[0x80 - 0x74];
    TFLOAT m_fUnk80;
    TFLOAT m_fUnk84;
    TFLOAT m_fUnk88;
    TFLOAT m_fUnk8C;
    TFLOAT m_fUnk90;
};

struct TUnk7F0E8CA4Mid2 {
    TUINT8 m_aUnk[0x14];
    TUnk7F0E8CA4Inner *m_pUnk14;
};

struct TUnk7F0E8CA4Mid1 {
    TUINT8 m_aUnk[0x78];
    TUnk7F0E8CA4Mid2 *m_pUnk78;
};

class TUnk7F0DD94C {
public:
    TUnk7F0E8CA4Mid1 *m_pUnk0;
    TINT m_iUnk04;
    TUINT8 m_aUnk08[0x24 - 0x08];
    TINT m_iUnk24;

    TBOOL fn_7F0DDA94(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk) __asm__("fn_7F0DDA94");
    TBOOL fn_7F0DDB00(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk) __asm__("fn_7F0DDB00");
    TFLOAT fn_7F0DDB6C() __asm__("fn_7F0DDB6C");
};

class TUnk7F0E8CA4 : public TUnk7F0DD94C {
public:
    TUINT8 m_aUnk[0xEC];

    TUINT32 Unk7F0E8D10() const;
    TUINT32 Unk7F0E8D24() const;
    TUINT32 Unk7F0E8D38() const;
    TUINT32 Unk7F0E8D4C() const;
    TUINT32 Unk7F0E8D60() const;
    TBOOL Unk7F0E8D74(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk);
    TBOOL Unk7F0E8DE0(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk);
    TFLOAT Unk7F0E8E4C();
    TFLOAT Unk7F0E8E8C() const;
    TFLOAT Unk7F0E8EA0() const;
    TFLOAT Unk7F0E8EB4() const;
    TUINT32 Unk7F0E8EC8() const;
    void Unk7F0E8EDC(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3, TFLOAT *a_pUnk4, TFLOAT *a_pUnk5, TFLOAT *a_pUnk6);
};

TUINT32 TUnk7F0E8CA4::Unk7F0E8D10() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_iUnk68; }
TUINT32 TUnk7F0E8CA4::Unk7F0E8D24() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_iUnk6C; }
TUINT32 TUnk7F0E8CA4::Unk7F0E8D38() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_iUnk70; }
TUINT32 TUnk7F0E8CA4::Unk7F0E8D4C() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_iUnk40; }
TUINT32 TUnk7F0E8CA4::Unk7F0E8D60() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_iUnk44; }

TBOOL TUnk7F0E8CA4::Unk7F0E8D74(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk)
{
    if (a_iUnk == -1)
        a_iUnk = m_iUnk24;
    if (a_iUnk == 0) {
        *a_pUnk1 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk80;
        *a_pUnk2 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk84;
        return TTRUE;
    }
    return TUnk7F0DD94C::fn_7F0DDA94(a_pUnk1, a_pUnk2, a_iUnk);
}

TBOOL TUnk7F0E8CA4::Unk7F0E8DE0(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk)
{
    if (a_iUnk == -1)
        a_iUnk = m_iUnk24;
    if (a_iUnk == 0) {
        *a_pUnk1 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk88;
        *a_pUnk2 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk8C;
        return TTRUE;
    }
    return TUnk7F0DD94C::fn_7F0DDB00(a_pUnk1, a_pUnk2, a_iUnk);
}

TFLOAT TUnk7F0E8CA4::Unk7F0E8E4C()
{
    if (m_iUnk24 == 0)
        return m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk90;
    return TUnk7F0DD94C::fn_7F0DDB6C();
}

TFLOAT TUnk7F0E8CA4::Unk7F0E8E8C() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk24; }
TFLOAT TUnk7F0E8CA4::Unk7F0E8EA0() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk28; }
TFLOAT TUnk7F0E8CA4::Unk7F0E8EB4() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk2C; }
TUINT32 TUnk7F0E8CA4::Unk7F0E8EC8() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_iUnk4C; }

void TUnk7F0E8CA4::Unk7F0E8EDC(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3, TFLOAT *a_pUnk4, TFLOAT *a_pUnk5, TFLOAT *a_pUnk6)
{
    *a_pUnk1 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk50;
    *a_pUnk2 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk60;
    *a_pUnk3 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk54;
    *a_pUnk4 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk64;
    *a_pUnk5 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk58;
    *a_pUnk6 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk5C;
}

TUnkCarapacePart *AGreatCarapace::Unk7F0ECEE8() { return m_pUnk194; }
const TCHAR *AGreatCarapace::Unk7F0ECEF0() { return lbl_80135574; }

void AGreatCarapace::Unk7F0EB68C(void *a_pCaller, AEntityIOPacket *a_pPacket)
{
    TINT iUnk = a_pPacket->m_iUnk0;
    if (iUnk == 0xA) {
        Unk7F0EC19C();
    } else if (iUnk == 1) {
        Unk7F0CC2B0(TTRUE);
        m_iUnk134 = iUnk;
    }
}

void AGreatCarapace::Unk7F0EC67C(TStage *a_pStage)
{
    AEntityIOPacket oPacket;
    oPacket.m_iUnk0 = 6;
    oPacket.m_pUnk4 = &m_aUnk1880[0];
    a_pStage->m_pEntity->Unk7F0C2938(this, oPacket);
}
class TUnk7F0E8F68 {
public:
    TUINT8 m_aUnk0[8];

    void Unk7F0E8FD4();
    void UnkBase() __asm__("fn_7F0DDD28");
};

void TUnk7F0E8F68::Unk7F0E8FD4() { UnkBase(); }

void AGreatCarapace::Unk7F0EA6F0() {}
void AGreatCarapace::Unk7F0ECC64() {}

TBOOL AGreatCarapace::Unk7F0EC328()
{
    for (TINT i = 0; i < 7; i++) {
        if (m_aStages[i].m_fUnk4 <= 0.0f)
            continue;
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AGreatCarapace::Unk7F0EC364()
{
    for (TINT i = 0; i < 7; i++) {
        if ((m_aStages[i].m_uiFlags10 & 1) == 0 ||
            (m_aStages[i].m_uiFlagsE0 & 1) == 0 ||
            (m_aStages[i].m_uiFlags1B0 & 1) == 0)
            return TTRUE;
    }
    return TFALSE;
}

AGreatCarapace::TStage *AGreatCarapace::Unk7F0EC6D0()
{
    for (TINT i = 0; i < 7; i++) {
        if (m_aStages[i].m_iUnk0 == 0)
            return &m_aStages[i];
    }
    return TNULL;
}

TBOOL AGreatCarapace::Unk7F0EC700(TINT a_iUnk)
{
    for (TINT i = 0; i < 7; i++) {
        if ((TINT)m_aStages[i].m_iUnk0 == a_iUnk)
            return TTRUE;
    }
    return TFALSE;
}
