// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAutosaveState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class SaveLoadSKU : public TObject {
public:
    virtual ~SaveLoadSKU();
    static TClass ms_oClass;
};

class AAutosaveState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    virtual ~AAutosaveState() {};

    TUINT8 m_aUnk[0x2d0];
};

TDEFINE_CLASS_NORUNTIME(AAutosaveState, SaveLoadSKU, 0x10000, 1);
