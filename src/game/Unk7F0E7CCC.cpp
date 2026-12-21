// Stub written by tools/gen_class_stubs.py: only the registration of
// class AOozeSandGrunt: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASandGruntMissile : public TObject {
public:
    virtual ~ASandGruntMissile();
    static TClass ms_oClass;
};

class TUnk7F0E7CCCInner {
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
    TUINT8 m_aUnk24[0x18];
    TFLOAT m_fUnk3C;
    TUINT8 m_aUnk40[0x8];
    TFLOAT m_fUnk48;
};

class TUnk7F0E7CCCNode {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0E7CCCInner *m_pUnk14;
};

class AOozeSandGrunt : public ASandGruntMissile {
    TDECLARE_CLASS();

public:
    virtual ~AOozeSandGrunt() {};

    TINT Unk7F0E7F20();
    TINT Unk7F0E7F30();
    TFLOAT Unk7F0E7F40();
    TFLOAT Unk7F0E7F50();
    TFLOAT Unk7F0E7F60();
    TINT Unk7F0E7F70();
    TFLOAT Unk7F0E7F80();
    TFLOAT Unk7F0E7F90();
    TINT Unk7F0E7FA0();
    TINT Unk7F0E8084();

    TUINT8 m_aUnk04[0x74];
    TUnk7F0E7CCCNode *m_pUnk78;
    TUINT8 m_aUnk7C[0x1b4];
};

TDEFINE_CLASS_EXTERN(AOozeSandGrunt, ASandGruntMissile, 0x10000, 16);

TINT AOozeSandGrunt::Unk7F0E7F20() { return m_pUnk78->m_pUnk14->m_iUnk04; }
TINT AOozeSandGrunt::Unk7F0E7F30() { return m_pUnk78->m_pUnk14->m_iUnk08; }
TFLOAT AOozeSandGrunt::Unk7F0E7F40() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT AOozeSandGrunt::Unk7F0E7F50() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TFLOAT AOozeSandGrunt::Unk7F0E7F60() { return m_pUnk78->m_pUnk14->m_fUnk10; }
TINT AOozeSandGrunt::Unk7F0E7F70() { return m_pUnk78->m_pUnk14->m_iUnk20; }
TFLOAT AOozeSandGrunt::Unk7F0E7F80() { return m_pUnk78->m_pUnk14->m_fUnk48; }
TFLOAT AOozeSandGrunt::Unk7F0E7F90() { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TINT AOozeSandGrunt::Unk7F0E7FA0() { return 0x12; }
TINT AOozeSandGrunt::Unk7F0E8084() { return 0xd; }
