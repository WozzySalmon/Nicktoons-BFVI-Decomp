// Stub written by tools/gen_class_stubs.py: only the registration of
// class AOozeTurfGrunt: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ATurfGruntMelee : public TObject {
public:
    virtual ~ATurfGruntMelee();
    static TClass ms_oClass;
};

class TUnk7F0E8AE8Config {
public:
    TUINT8 m_aUnk00[0x4];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TUINT8 m_aUnk0C[0x4];
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TINT m_iUnk20;
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TFLOAT m_fUnk30;
    TFLOAT m_fUnk34;
    TUINT8 m_aUnk38[0x8];
    TINT m_iUnk40;
    TINT m_iUnk44;
    TFLOAT m_fUnk48;
    TINT m_iUnk4C;
    TUINT8 m_aUnk50[0x18];
    TINT m_iUnk68;
    TINT m_iUnk6C;
    TINT m_iUnk70;
};

class TUnk7F0E8AE8Owner {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0E8AE8Config *m_pUnk14;
};

class AOozeTurfGrunt : public ATurfGruntMelee {
    TDECLARE_CLASS();

public:
    virtual ~AOozeTurfGrunt() {};

    TINT Unk7F0E8AE8();
    TINT Unk7F0E8AF8();
    TFLOAT Unk7F0E8B08();
    TFLOAT Unk7F0E8B18();
    TFLOAT Unk7F0E8B28();
    TINT Unk7F0E8B38();
    TFLOAT Unk7F0E8B48();
    TFLOAT Unk7F0E8B58();
    TINT Unk7F0E8C44();

    TUINT8 m_aUnk04[0x74];
    TUnk7F0E8AE8Owner *m_pUnk78;
    TUINT8 m_aUnk7C[0x194];
};

TDEFINE_CLASS_EXTERN(AOozeTurfGrunt, ATurfGruntMelee, 0x10000, 16);

class TUnk7F0E80E4 {
public:
    AOozeTurfGrunt *m_pOwner;
    TINT Unk7F0E8150();
    TINT Unk7F0E8164();
    TINT Unk7F0E8178();
    TINT Unk7F0E818C();
    TINT Unk7F0E81A0();
    TFLOAT Unk7F0E82CC();
    TFLOAT Unk7F0E82E0();
    TFLOAT Unk7F0E82F4();
    TINT Unk7F0E8308();
    TFLOAT Unk7F0E8458();
    TFLOAT Unk7F0E846C();
};

TINT AOozeTurfGrunt::Unk7F0E8AE8() { return m_pUnk78->m_pUnk14->m_iUnk04; }
TINT AOozeTurfGrunt::Unk7F0E8AF8() { return m_pUnk78->m_pUnk14->m_iUnk08; }
TFLOAT AOozeTurfGrunt::Unk7F0E8B08() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT AOozeTurfGrunt::Unk7F0E8B18() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TFLOAT AOozeTurfGrunt::Unk7F0E8B28() { return m_pUnk78->m_pUnk14->m_fUnk10; }
TINT AOozeTurfGrunt::Unk7F0E8B38() { return m_pUnk78->m_pUnk14->m_iUnk20; }
TFLOAT AOozeTurfGrunt::Unk7F0E8B48() { return m_pUnk78->m_pUnk14->m_fUnk48; }
TFLOAT AOozeTurfGrunt::Unk7F0E8B58() { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TINT AOozeTurfGrunt::Unk7F0E8C44() { return 0xe; }
TINT TUnk7F0E80E4::Unk7F0E8150() { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk68; }
TINT TUnk7F0E80E4::Unk7F0E8164() { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk6C; }
TINT TUnk7F0E80E4::Unk7F0E8178() { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk70; }
TINT TUnk7F0E80E4::Unk7F0E818C() { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk40; }
TINT TUnk7F0E80E4::Unk7F0E81A0() { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk44; }
TFLOAT TUnk7F0E80E4::Unk7F0E82CC() { return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk24; }
TFLOAT TUnk7F0E80E4::Unk7F0E82E0() { return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk28; }
TFLOAT TUnk7F0E80E4::Unk7F0E82F4() { return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk2C; }
TINT TUnk7F0E80E4::Unk7F0E8308() { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk4C; }
TFLOAT TUnk7F0E80E4::Unk7F0E8458() { return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk30; }
TFLOAT TUnk7F0E80E4::Unk7F0E846C() { return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk34; }
