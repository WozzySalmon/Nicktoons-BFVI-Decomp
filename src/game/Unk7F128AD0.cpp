#include <new>
#include "game/APropTrigger.h"

TClass *APropTrigger::GetClass() const { return &ms_oClass; }
TObject *APropTrigger::CreateTObject() { return (TObject *)new APropTrigger(); }
TObject *APropTrigger::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTrigger(); }
void APropTrigger::InitialiseClass() {}
void APropTrigger::DeinitialiseClass() {}
TClass APropTrigger::ms_oClass("APropTrigger", &AInvisibleEntity::ms_oClass, APropTrigger::CreateTObject, APropTrigger::CreateTObjectInPlace,
                       APropTrigger::InitialiseClass, APropTrigger::DeinitialiseClass, 0x10000,
                       sizeof(APropTrigger), 16);

void APropTrigger::Unk7F0C210C(TFLOAT a_fDelta)
{
    AInvisibleEntity::Unk7F0C210C(a_fDelta);
    if (m_iUnkB0 != 0) {
        m_fUnkC0 -= a_fDelta;
        if (!(m_fUnkC0 >= 0.0f)) {
            if (m_iUnk124 == 8 || m_iUnk124 == 9) {
                Unk7F128E28(m_iUnk124);
                m_iUnk124 = 0;
            } else {
                Unk7F128DD8();
            }
            m_iUnkB0 = 0;
            m_pFlags->m_uFlags &= ~0x100;
        }
    }
}
