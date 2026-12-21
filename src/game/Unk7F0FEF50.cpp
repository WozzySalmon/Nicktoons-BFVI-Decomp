// Stub written by tools/gen_class_stubs.py: only the registration of
// class APlayerEntity: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ACharEntity {
public:
    static TClass ms_oClass;
};

class APlayerEntity {
    TDECLARE_CLASS();

public:
    TUINT8 m_aUnk00[0x208];
    TINT m_iUnk208;
    TUINT8 m_aUnk20C[0x2d0];

    TINT Unk7F10C128();
    TINT Unk7F10C130();
    TINT Unk7F10C138();
    TINT Unk7F10C140();
    TINT Unk7F10C148();
    TINT Unk7F10C150();
    TINT Unk7F10C158();
    TINT Unk7F10BA9C();
    void Unk7F104BF4();
    void Unk7F10C1A0();
};

TDEFINE_CLASS_NORUNTIME(APlayerEntity, ACharEntity, 0x0, 1);

TINT APlayerEntity::Unk7F10C128() { return -1; }
TINT APlayerEntity::Unk7F10C130() { return m_iUnk208; }
TINT APlayerEntity::Unk7F10C138() { return 0; }
TINT APlayerEntity::Unk7F10C140() { return 0; }
TINT APlayerEntity::Unk7F10C148() { return -1; }
TINT APlayerEntity::Unk7F10C150() { return 0; }
TINT APlayerEntity::Unk7F10C158() { return -1; }
TINT APlayerEntity::Unk7F10BA9C() { return 0x34; }
void APlayerEntity::Unk7F104BF4() {}
void APlayerEntity::Unk7F10C1A0() {}
