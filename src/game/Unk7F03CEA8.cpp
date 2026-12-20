// Stub written by tools/gen_class_stubs.py: only the registration of
// class AConfirmationState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ABaseMenuState : public TObject {
public:
    virtual ~ABaseMenuState();
    static TClass ms_oClass;
};

class AConfirmationState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AConfirmationState();

    TUINT8 m_aUnk[0x15e4];
};

TDEFINE_CLASS_EXTERN(AConfirmationState, ABaseMenuState, 0x10000, 4);

AConfirmationState::~AConfirmationState() {}
