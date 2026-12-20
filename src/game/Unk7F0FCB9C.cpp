// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFairy: the TClass object, GetClass, the functions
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

class AFairy : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~AFairy();

    TUINT8 m_aUnk[0x15c];
};

TDEFINE_CLASS_NORUNTIME(AFairy, AVisibleEntity, 0x10000, 1);

AFairy::~AFairy() {}
