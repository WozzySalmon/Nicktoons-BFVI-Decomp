// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASandGrunt: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemy : public TObject {
public:
    virtual ~AEnemy();
    static TClass ms_oClass;
};

class ASandGrunt : public AEnemy {
    TDECLARE_CLASS();

public:
    virtual ~ASandGrunt();

    TUINT8 m_aUnk[0x21c];
};

TDEFINE_CLASS_NORUNTIME(ASandGrunt, AEnemy, 0x10000, 1);

ASandGrunt::~ASandGrunt() {}
