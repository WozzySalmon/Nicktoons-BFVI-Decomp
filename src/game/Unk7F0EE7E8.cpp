// Stub written by tools/gen_class_stubs.py: only the registration of
// class AVortexMonster: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"

class AVisibleEntity {
public:
    static TClass ms_oClass;
};

class AVortexMonster {
    TDECLARE_CLASS();

public:
    AVortexMonster() __asm__("fn_7F0EE858");

    TUINT8 m_aUnk[0xdfc];
};

TClass *AVortexMonster::GetClass() const { return &ms_oClass; }
TObject *AVortexMonster::CreateTObject() { return (TObject *)new AVortexMonster(); }
TObject *AVortexMonster::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AVortexMonster(); }
void AVortexMonster::InitialiseClass() {}
void AVortexMonster::DeinitialiseClass() {}
TClass AVortexMonster::ms_oClass("AVortexMonster", &AVisibleEntity::ms_oClass, AVortexMonster::CreateTObject, AVortexMonster::CreateTObjectInPlace,
                       AVortexMonster::InitialiseClass, AVortexMonster::DeinitialiseClass, 0x10000,
                       sizeof(AVortexMonster), 16);
