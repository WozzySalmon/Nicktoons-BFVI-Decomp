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

class AOozeSandGrunt : public ASandGruntMissile {
    TDECLARE_CLASS();

public:
    virtual ~AOozeSandGrunt() {};

    TUINT8 m_aUnk[0x22c];
};

TDEFINE_CLASS_EXTERN(AOozeSandGrunt, ASandGruntMissile, 0x10000, 16);
