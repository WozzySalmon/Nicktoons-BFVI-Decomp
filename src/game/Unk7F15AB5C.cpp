// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileSeedPod: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AGenericProjectile : public TObject {
public:
    virtual ~AGenericProjectile();
    static TClass ms_oClass;
};

class AProjectileSeedPod : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileSeedPod();

    TUINT8 m_aUnk[0x2ec];
};

TDEFINE_CLASS_EXTERN(AProjectileSeedPod, AGenericProjectile, 0x10000, 16);

AProjectileSeedPod::~AProjectileSeedPod() {}
