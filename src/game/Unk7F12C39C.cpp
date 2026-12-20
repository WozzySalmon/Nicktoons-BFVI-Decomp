// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropTurretBase: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AVisibleEntity : public TObject {
public:
    virtual ~AVisibleEntity();
    static TClass ms_oClass;
};

class APropTurretBase : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropTurretBase() {};

    TUINT8 m_aUnk[0x13c];
};

TDEFINE_CLASS_EXTERN(APropTurretBase, AVisibleEntity, 0x10000, 16);
