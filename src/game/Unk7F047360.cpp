// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AAudioSettingsMenuState and InGameOptionsTrySavingState: the TClass object, GetClass, the functions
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

class AAudioSettingsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AAudioSettingsMenuState();

    AAudioSettingsMenuState() __asm__("fn_7F0474C0");

    TUINT8 m_aUnk[0x15fc];
};

class InGameOptionsTrySavingState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    virtual ~InGameOptionsTrySavingState() {};

    TUINT8 m_aUnk[0x2d4];
};

TClass *AAudioSettingsMenuState::GetClass() const { return &ms_oClass; }
TObject *AAudioSettingsMenuState::CreateTObject() { return (TObject *)new AAudioSettingsMenuState(); }
TObject *AAudioSettingsMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAudioSettingsMenuState(); }
void AAudioSettingsMenuState::InitialiseClass() {}
void AAudioSettingsMenuState::DeinitialiseClass() {}
TClass AAudioSettingsMenuState::ms_oClass("AAudioSettingsMenuState", &ABaseMenuState::ms_oClass, AAudioSettingsMenuState::CreateTObject, AAudioSettingsMenuState::CreateTObjectInPlace,
                       AAudioSettingsMenuState::InitialiseClass, AAudioSettingsMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AAudioSettingsMenuState), 4);

AAudioSettingsMenuState::~AAudioSettingsMenuState() {}

TDEFINE_CLASS_NORUNTIME(InGameOptionsTrySavingState, SaveLoadSKU, 0x10000, 1);
