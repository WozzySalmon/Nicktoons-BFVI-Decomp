// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectile: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProjectile : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectile() {};

    TUINT8 m_aUnk[0x4];
};

TDEFINE_CLASS_NORUNTIME(AProjectile, TObject, 0x0, 1);
