// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASandMonster: the TClass object, GetClass, the functions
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

struct TUnk7F0D7CD8Data {
    TUINT8 m_aUnk00[0x04];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TUINT8 m_aUnk0C[0x0C];
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TINT m_iUnk2C;
};

struct TUnk7F0D7CD8Mid {
    TUINT8 m_aUnk00[0x14];
    TUnk7F0D7CD8Data *m_pUnk14;
};

class ASandMonster {
    TDECLARE_CLASS();

public:
    ASandMonster() __asm__("fn_7F0D791C");

    TINT Unk7F0D7CD8() const;
    TINT Unk7F0D7CE8() const;
    TFLOAT Unk7F0D7CF8() const;
    TFLOAT Unk7F0D7D08() const;
    TFLOAT Unk7F0D7D18() const;
    TINT Unk7F0D7D28() const;
    TFLOAT Unk7F0D7D38() const;
    void Unk7F0D8BD4();
    TINT Unk7F0D937C() const;
    TINT Unk7F0D9384() const;

    TUINT8 m_aUnk04[0x78];
    TUnk7F0D7CD8Mid *m_pUnk78;
    TUINT8 m_aUnk7C[0x284];
    TINT m_iUnk300;
    TUINT8 m_aUnk304[0x18];
};

TClass *ASandMonster::GetClass() const { return &ms_oClass; }
TObject *ASandMonster::CreateTObject() { return (TObject *)new ASandMonster(); }
TObject *ASandMonster::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASandMonster(); }
void ASandMonster::InitialiseClass() {}
void ASandMonster::DeinitialiseClass() {}
TClass ASandMonster::ms_oClass("ASandMonster", &ASandGrunt::ms_oClass, ASandMonster::CreateTObject, ASandMonster::CreateTObjectInPlace,
                       ASandMonster::InitialiseClass, ASandMonster::DeinitialiseClass, 0x10000,
                       sizeof(ASandMonster), 16);

TINT ASandMonster::Unk7F0D7CD8() const { return m_pUnk78->m_pUnk14->m_iUnk04; }
TINT ASandMonster::Unk7F0D7CE8() const { return m_pUnk78->m_pUnk14->m_iUnk08; }
TFLOAT ASandMonster::Unk7F0D7CF8() const { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TFLOAT ASandMonster::Unk7F0D7D08() const { return m_pUnk78->m_pUnk14->m_fUnk20; }
TFLOAT ASandMonster::Unk7F0D7D18() const { return m_pUnk78->m_pUnk14->m_fUnk18; }
TINT ASandMonster::Unk7F0D7D28() const { return m_pUnk78->m_pUnk14->m_iUnk2C; }
TFLOAT ASandMonster::Unk7F0D7D38() const { return m_pUnk78->m_pUnk14->m_fUnk28; }
void ASandMonster::Unk7F0D8BD4() {}
TINT ASandMonster::Unk7F0D937C() const { return 2; }
TINT ASandMonster::Unk7F0D9384() const { return m_iUnk300; }
