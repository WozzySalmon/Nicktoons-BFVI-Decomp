// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATimmy: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APlayerEntity {
public:
    static TClass ms_oClass;
};

struct TUnk7F114A70Data {
    TUINT8 m_aUnk00[4];
    TINT m_iUnk04;
    TUINT8 m_aUnk08[4];
    TFLOAT m_fUnk0C;
};

struct TUnk7F114A70Holder {
    TUINT8 m_aUnk00[0x14];
    TUnk7F114A70Data *m_pUnk14;
};

extern TINT lbl_80063B78[] __asm__("lbl_80063B78");
extern TINT lbl_80063C5C[] __asm__("lbl_80063C5C");

class ATimmy {
    TDECLARE_CLASS();

public:
    ATimmy() __asm__("fn_7F114AE0");
    TINT UnkD84() __asm__("fn_7F114D84");
    TFLOAT UnkD94() __asm__("fn_7F114D94");
    TINT *UnkE04() __asm__("fn_7F114E04");
    TINT *UnkE10() __asm__("fn_7F114E10");
    TINT Unk533C() __asm__("fn_7F11533C");
    TINT Unk58D4() __asm__("fn_7F1158D4");
    TINT Unk58DC() __asm__("fn_7F1158DC");
    TINT Unk58E4() __asm__("fn_7F1158E4");
    TINT Unk58EC() __asm__("fn_7F1158EC");
    TINT Unk58F4() __asm__("fn_7F1158F4");

    TUINT8 m_aUnk04[0x78];
    TUnk7F114A70Holder *m_pUnk78;
    TUINT8 m_aUnk7C[0x480];
};

TClass *ATimmy::GetClass() const { return &ms_oClass; }
TObject *ATimmy::CreateTObject() { return (TObject *)new ATimmy(); }
TObject *ATimmy::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATimmy(); }
void ATimmy::InitialiseClass() {}
void ATimmy::DeinitialiseClass() {}
TClass ATimmy::ms_oClass("ATimmy", &APlayerEntity::ms_oClass, ATimmy::CreateTObject, ATimmy::CreateTObjectInPlace,
                       ATimmy::InitialiseClass, ATimmy::DeinitialiseClass, 0x10000,
                       sizeof(ATimmy), 16);

TINT ATimmy::UnkD84() { return m_pUnk78->m_pUnk14->m_iUnk04; }
TFLOAT ATimmy::UnkD94() { return m_pUnk78->m_pUnk14->m_fUnk0C; }
TINT *ATimmy::UnkE04() { return lbl_80063B78; }
TINT *ATimmy::UnkE10() { return lbl_80063C5C; }
TINT ATimmy::Unk533C() { return 0x17; }
TINT ATimmy::Unk58D4() { return 5; }
TINT ATimmy::Unk58DC() { return 1; }
TINT ATimmy::Unk58E4() { return 0; }
TINT ATimmy::Unk58EC() { return -1; }
TINT ATimmy::Unk58F4() { return 0; }
