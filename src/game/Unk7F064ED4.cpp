// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ACheckAutosaveMenuState and ACheckAutosave: the TClass object, GetClass, the functions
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

class SaveLoadSKU : public TObject {
public:
    virtual ~SaveLoadSKU();
    static TClass ms_oClass;
};

class ACheckAutosaveMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~ACheckAutosaveMenuState();

    ACheckAutosaveMenuState() __asm__("fn_7F065014");

    TUINT8 m_aUnk[0x15cc];
};

class ACheckAutosave : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    virtual ~ACheckAutosave() {};

    TUINT8 m_aUnk[0x2d4];
};

TClass *ACheckAutosaveMenuState::GetClass() const { return &ms_oClass; }
TObject *ACheckAutosaveMenuState::CreateTObject() { return (TObject *)new ACheckAutosaveMenuState(); }
TObject *ACheckAutosaveMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACheckAutosaveMenuState(); }
void ACheckAutosaveMenuState::InitialiseClass() {}
void ACheckAutosaveMenuState::DeinitialiseClass() {}
TClass ACheckAutosaveMenuState::ms_oClass("ACheckAutosaveMenuState", &ABaseMenuState::ms_oClass, ACheckAutosaveMenuState::CreateTObject, ACheckAutosaveMenuState::CreateTObjectInPlace,
                       ACheckAutosaveMenuState::InitialiseClass, ACheckAutosaveMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ACheckAutosaveMenuState), 4);

ACheckAutosaveMenuState::~ACheckAutosaveMenuState() {}

TDEFINE_CLASS_NORUNTIME(ACheckAutosave, SaveLoadSKU, 0x10000, 1);
