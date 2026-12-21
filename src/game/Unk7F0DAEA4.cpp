// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASandGruntMelee: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASandGrunt {
public:
    static TClass ms_oClass;
};

class TUnk7F0DB4E8 {
public:
    TUINT8 m_aUnk00[4];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TUINT8 m_aUnk0C[4];
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TINT m_iUnk20;
    TUINT8 m_aUnk24[0x18];
    TFLOAT m_fUnk3C;
    TUINT8 m_aUnk40[8];
    TFLOAT m_fUnk48;
};

class TUnk7F0DAE78 {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0DB4E8 *m_pUnk14;
};

class ASandGruntMelee : public TObject {
    TDECLARE_CLASS();

public:
    ASandGruntMelee() __asm__("fn_7F0DAF14");

    virtual TINT Unk7F0DB4E8();
    virtual TINT Unk7F0DB4F8();
    virtual TFLOAT Unk7F0DB508();
    virtual TFLOAT Unk7F0DB518();
    virtual TFLOAT Unk7F0DB528();
    virtual TINT Unk7F0DB538();
    virtual TFLOAT Unk7F0DB548();
    virtual TFLOAT Unk7F0DB558();
    virtual TFLOAT Unk7F0DB568();
    virtual TINT Unk7F0DB614();

    TUINT8 m_aUnk0C[0x78 - 4];
    TUnk7F0DAE78 *m_pUnk78;
    TUINT8 m_aUnk7C[0x230 - 0x7C];
};

TClass *ASandGruntMelee::GetClass() const { return &ms_oClass; }
TObject *ASandGruntMelee::CreateTObject() { return (TObject *)new ASandGruntMelee(); }
TObject *ASandGruntMelee::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASandGruntMelee(); }
void ASandGruntMelee::InitialiseClass() {}
void ASandGruntMelee::DeinitialiseClass() {}
TClass ASandGruntMelee::ms_oClass("ASandGruntMelee", &ASandGrunt::ms_oClass, ASandGruntMelee::CreateTObject, ASandGruntMelee::CreateTObjectInPlace,
                       ASandGruntMelee::InitialiseClass, ASandGruntMelee::DeinitialiseClass, 0x10000,
                       sizeof(ASandGruntMelee), 16);

TINT ASandGruntMelee::Unk7F0DB4E8() { return m_pUnk78->m_pUnk14->m_iUnk04; }
TINT ASandGruntMelee::Unk7F0DB4F8() { return m_pUnk78->m_pUnk14->m_iUnk08; }
TFLOAT ASandGruntMelee::Unk7F0DB508() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT ASandGruntMelee::Unk7F0DB518() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TFLOAT ASandGruntMelee::Unk7F0DB528() { return m_pUnk78->m_pUnk14->m_fUnk10; }
TINT ASandGruntMelee::Unk7F0DB538() { return m_pUnk78->m_pUnk14->m_iUnk20; }
TFLOAT ASandGruntMelee::Unk7F0DB548() { return m_pUnk78->m_pUnk14->m_fUnk48; }
TFLOAT ASandGruntMelee::Unk7F0DB558() { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TFLOAT ASandGruntMelee::Unk7F0DB568()
{
    return m_pUnk78->m_pUnk14->m_fUnk3C * m_pUnk78->m_pUnk14->m_fUnk3C;
}
inline TINT ASandGruntMelee::Unk7F0DB614() { return 0; }
