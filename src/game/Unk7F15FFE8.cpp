// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAIBaseSchedules: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AAIBaseSchedules : public TObject {
    TDECLARE_CLASS();
};

TClass *AAIBaseSchedules::GetClass() const { return &ms_oClass; }
TObject *AAIBaseSchedules::CreateTObject() { return (TObject *)new AAIBaseSchedules(); }
TObject *AAIBaseSchedules::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAIBaseSchedules(); }
void AAIBaseSchedules::DeinitialiseClass() {}
TClass AAIBaseSchedules::ms_oClass("AAIBaseSchedules", &TObject::ms_oClass, AAIBaseSchedules::CreateTObject, AAIBaseSchedules::CreateTObjectInPlace,
                       AAIBaseSchedules::InitialiseClass, AAIBaseSchedules::DeinitialiseClass, 0x10000,
                       sizeof(AAIBaseSchedules), 4);

struct TScheduleStorage {
    TINT m_iStart;
    TUINT8 m_aData[0xA0];

    TScheduleStorage() : m_iStart(-1) {}
};

TScheduleStorage s_aSchedules __asm__("lbl_800CF9EC");
