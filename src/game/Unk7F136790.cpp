// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropGenerator: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProp {
public:
    static TClass ms_oClass;
    virtual TClass *GetClass() const;
    void Unk7F0CB134(TINT a_iAnim, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4) __asm__("fn_7F0CB134");

    TUINT8 m_aUnk[0x13c];
};

class APropGenerator : public AProp {
    TDECLARE_CLASS();

public:
    APropGenerator() __asm__("fn_7F136800");

    void Unk7F137350(TINT a_iState) __asm__("fn_7F137350");
    TBOOL Unk7F1374F0() __asm__("fn_7F1374F0");
    TBOOL Unk7F1374F8() __asm__("fn_7F1374F8");
    TBOOL Unk7F13750C() __asm__("fn_7F13750C");

    TINT m_iUnk140;   // 0x140
    TINT m_iUnk144;   // 0x144
    TINT m_iUnk148;   // 0x148
    TINT m_iUnk14C;   // 0x14c
    TINT m_iUnk150;   // 0x150
    TINT m_iUnk154;   // 0x154
    TINT m_iUnk158;   // 0x158
    TINT m_iUnk15C;   // 0x15c
    TINT m_iUnk160;   // 0x160
    TINT m_iUnk164;   // 0x164
    TFLOAT m_fUnk168; // 0x168
    TFLOAT m_fUnk16C; // 0x16c
    TFLOAT m_fUnk170; // 0x170
    TFLOAT m_fUnk174; // 0x174
    TINT m_iUnk178;   // 0x178
    TUINT8 m_aUnk17C[0x340 - 0x17c];
};

TClass *APropGenerator::GetClass() const { return &ms_oClass; }
TObject *APropGenerator::CreateTObject() { return (TObject *)new APropGenerator(); }
TObject *APropGenerator::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropGenerator(); }
void APropGenerator::InitialiseClass() {}
void APropGenerator::DeinitialiseClass() {}
TClass APropGenerator::ms_oClass("APropGenerator", &AProp::ms_oClass, APropGenerator::CreateTObject, APropGenerator::CreateTObjectInPlace,
                       APropGenerator::InitialiseClass, APropGenerator::DeinitialiseClass, 0x10000,
                       sizeof(APropGenerator), 16);

void APropGenerator::Unk7F137350(TINT a_iState)
{
    switch (a_iState) {
    case 0:
        Unk7F0CB134(m_iUnk14C, 0.0f, 0.15f, 1.0f, 1.0f);
        break;
    case 1:
        Unk7F0CB134(m_iUnk150, 0.0f, 0.15f, 1.0f, 1.0f);
        break;
    case 2:
        Unk7F0CB134(m_iUnk154, 0.0f, 0.15f, 1.0f, 1.0f);
        break;
    case 3:
        Unk7F0CB134(m_iUnk158, 0.0f, 0.15f, 1.0f, 1.0f);
        break;
    }
    m_iUnk148 = a_iState;
}

TBOOL APropGenerator::Unk7F1374F0()
{
    return 1;
}

TBOOL APropGenerator::Unk7F1374F8()
{
    return !(m_iUnk148 - 1);
}

TBOOL APropGenerator::Unk7F13750C()
{
    return !(m_iUnk148 - 1);
}
