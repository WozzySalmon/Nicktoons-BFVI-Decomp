// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickup: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"

class ABaseEntity {
public:
    static TClass ms_oClass;
};

class APickup {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x12c];
};

TDEFINE_CLASS_NORUNTIME(APickup, ABaseEntity, 0x10000, 1);
