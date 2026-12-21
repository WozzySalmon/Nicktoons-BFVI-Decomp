// Stub written by tools/gen_class_stubs.py: only the registration of
// class AParrot: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

struct TUnk7F143C88Data {
    TUINT8 m_aUnk0[4];
    TFLOAT m_fUnk4;
    TFLOAT m_fUnk8;
    TFLOAT m_fUnkC;
};

struct TUnk7F143C88Model {
    TUINT8 m_aUnk0[0x14];
    TUnk7F143C88Data *m_pUnk14;
};

class AVisibleEntity : public TObject {
public:
    virtual ~AVisibleEntity();
    virtual void Unk7F143C88(TFLOAT a_fDelta) __asm__("fn_7F0CC0A4");
    virtual void Unk7F135488(TINT a_iArg) __asm__("fn_7F0CC204");
    virtual void UnkSlot5() __asm__("fn_7F0CBEE0");
    virtual void Unk7F13509C() __asm__("PostCreate__11ABaseEntity");
    virtual void UnkSlot7() __asm__("Destroy__11ABaseEntity");
    virtual void UnkSlot8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F134E44(void *a_pArg) __asm__("fn_7F0C23A4");
    virtual void UnkSlot10() __asm__("fn_7F0C27FC");
    virtual void UnkSlot11(TINT a_iArg) __asm__("fn_7F0CC2B0");
    virtual void UnkSlot12(const TVector4 &a_rcVec) __asm__("fn_7F0C2838");
    virtual void UnkSlot13() __asm__("fn_7F0C2870");
    virtual void UnkSlot14() __asm__("fn_7F0C289C");
    virtual void UnkSlot15() __asm__("fn_7F0CC3F0");
    virtual void UnkSlot16() __asm__("fn_7F0CC3F8");
    virtual void UnkSlot17() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void UnkSlot18() __asm__("fn_7F0CC400");
    virtual void Unk7F13511C() __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void UnkSlot20() __asm__("fn_7F0C293C");
    virtual void UnkSlot21() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void UnkSlot22() __asm__("fn_7F0CC1B8");
    virtual void *UnkSlot23() __asm__("Unk7F0C2974__11ABaseEntity");
    virtual void UnkSlot24() __asm__("fn_7F0C297C");
    virtual void UnkSlot25() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void UnkSlot26() __asm__("fn_7F0C2284");
    virtual void UnkSlot27() __asm__("fn_7F0C29C4");
    virtual TBOOL Unk7F135524() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void UnkSlot29() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual TFLOAT Unk7F13554C() __asm__("fn_7F0C29A0");
    virtual void UnkSlot31() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void UnkSlot32() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual void UnkSlot33() __asm__("fn_7F0C22DC");
    virtual void UnkSlot34() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void UnkSlot35() __asm__("OnEnterState__11ABaseEntityi");
    virtual void UnkSlot36() __asm__("fn_7F0CC408");
    virtual TINT Unk7F135080() __asm__("Unk7F0CB464__5AProp");

    TUINT8 m_aUnk04[0x3c];         // 0x04..0x3f
    TVector4 m_vUnk40;             // 0x40..0x4f
    TUINT8 m_aUnk50[0x20];         // 0x50..0x6f
    TUINT32 *m_pUnk70;             // 0x70
    TUINT8 m_aUnk74[4];            // 0x74..0x77
    TUnk7F143C88Model *m_pUnk78;   // 0x78
    TUINT8 m_aUnk7C[0x120 - 0x7c]; // 0x7c..0x11f
};

class TUnk7F0CB4CCBase {
public:
    void *m_pUnk0;
};

class TUnk7F0CB4CC : public TUnk7F0CB4CCBase {
public:
    virtual ~TUnk7F0CB4CC();
    virtual void Unk7F134E44(void *a_pArg) __asm__("fn_7F0CB868");
    virtual void Unk7F13509C() __asm__("fn_7F0CB8DC");
    virtual void UnkSlot3() __asm__("fn_7F0CBAC4");
    virtual void UnkSlot4() __asm__("fn_7F0CBC24");
    virtual void UnkTUnk7F0CBD18() __asm__("fn_7F0CBD18");
};

class AProp : public AVisibleEntity, public TUnk7F0CB4CC {
public:
    static TClass ms_oClass;

    AProp() __asm__("__5AProp");
    virtual ~AProp();
    virtual void Unk7F143C88(TFLOAT a_fDelta) __asm__("Unk7F0CB0C4__5APropf");
    virtual void UnkSlot5() __asm__("Unk7F0CAA60__5AProp");
    virtual void Unk7F13509C() __asm__("Unk7F0CAAF0__5AProp");
    virtual void Unk7F134E44(void *a_pArg) __asm__("fn_7F0CAA80");
    virtual void UnkSlot12(const TVector4 &a_rcVec) __asm__("fn_7F0CAD70");
    virtual void UnkSlot14() __asm__("fn_7F0CAF30");
    virtual void *UnkSlot23() __asm__("Unk7F0CB45C__5AProp");
    virtual void UnkSlot26() __asm__("Unk7F0CACCC__5APropG8TVector4");
    virtual void UnkSlot27() __asm__("fn_7F0CAEA8");
    virtual void UnkSlot32() __asm__("Unk7F0CB46C__5AProp");
    virtual TINT Unk7F135080() __asm__("Unk7F0CB464__5AProp");
    virtual void UnkSlot38() __asm__("fn_7F0CAB14");

    void Unk7F0CB134(TINT a_iAnim, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4) __asm__("fn_7F0CB134");
    TBOOL Unk7F0CB23C(TINT a_iAnim) __asm__("fn_7F0CB23C");
    void Unk7F0C2134(TINT a_iArg) __asm__("fn_7F0C2134");

    TUINT8 m_aUnk128[0x18]; // 0x128..0x13f
};

class AParrot : public AProp {
    TDECLARE_CLASS();

public:
    AParrot() __asm__("fn_7F1439BC");
    virtual void Unk7F143C88(TFLOAT a_fDelta);

    TFLOAT Unk7F143F28() __asm__("fn_7F143F28");
    void Unk7F143E94(TFLOAT a_fDelta) __asm__("fn_7F143E94");

    TINT m_iUnk140;         // 0x140
    TFLOAT m_fUnk144;       // 0x144
    TUINT8 m_aUnk148[8];    // 0x148..0x14f
    TVector4 m_vUnk150;     // 0x150..0x15f
    TINT m_iUnk160;         // 0x160
    TINT m_iUnk164;         // 0x164
    TINT m_iUnk168;         // 0x168
    TINT m_iUnk16c;         // 0x16c
};

TClass *AParrot::GetClass() const { return &ms_oClass; }
TObject *AParrot::CreateTObject() { return (TObject *)new AParrot(); }
TObject *AParrot::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AParrot(); }
void AParrot::InitialiseClass() {}
void AParrot::DeinitialiseClass() {}
TClass AParrot::ms_oClass("AParrot", &AProp::ms_oClass, AParrot::CreateTObject, AParrot::CreateTObjectInPlace,
                       AParrot::InitialiseClass, AParrot::DeinitialiseClass, 0x10000,
                       sizeof(AParrot), 16);

void AParrot::Unk7F143C88(TFLOAT a_fDelta)
{
    AProp::Unk7F143C88(a_fDelta);

    switch (m_iUnk160) {
    case 1:
        if (Unk7F0CB23C(m_iUnk164)) {
            m_iUnk160 = 2;
            Unk7F0CB134(m_iUnk168, 0.0f, 0.15f, 1.0f, 1.0f);
            m_fUnk144 = m_pUnk78->m_pUnk14->m_fUnk4;
        }
        break;
    case 2:
        if (Unk7F0CB23C(m_iUnk168)) {
            Unk7F0CB134(m_iUnk168, 0.0f, 0.15f, 1.0f, 1.0f);
        }
        {
            TVector4 vPos = m_vUnk40;
            TVector4 vVelocity = m_vUnk150 * Unk7F143F28();
            TVector4 vDelta = vVelocity * a_fDelta;
            vPos.Add(vDelta);
            UnkSlot12(vPos);
            Unk7F143E94(a_fDelta);
            if ((*m_pUnk70 & 0xE00) != 0x800) {
                m_iUnk160 = 0;
                UnkSlot11(0);
                AProp::Unk7F0C2134(0);
            }
        }
        break;
    }
}
