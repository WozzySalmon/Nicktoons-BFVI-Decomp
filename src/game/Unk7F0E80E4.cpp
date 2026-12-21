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
    TUINT8 m_aUnk24[0x24];
    TFLOAT m_fUnk48;
    TUINT8 m_aUnk4C[0x1C];
    TINT m_iUnk68;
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
