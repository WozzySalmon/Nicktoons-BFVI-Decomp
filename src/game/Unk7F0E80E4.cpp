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

class AOozeTurfGrunt : public ATurfGruntMelee {
    TDECLARE_CLASS();

public:
    virtual ~AOozeTurfGrunt() {};

    TUINT8 m_aUnk[0x20c];
};

TDEFINE_CLASS_EXTERN(AOozeTurfGrunt, ATurfGruntMelee, 0x10000, 16);
