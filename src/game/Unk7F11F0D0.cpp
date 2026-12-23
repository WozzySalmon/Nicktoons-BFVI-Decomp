#include <new>
#include "toshi/TObject.h"
#include "game/APropClimbable.h"
#include "game/TUnk7F082750.h"
#include "game/TUnk7F0CFlags.h"

class TUnk7F069E78;

void fn_7F0C8D90(TUnk7F069E78 *a_pObj, TINT *a_pOut, const char *a_szName) __asm__("Unk7F0C8D90__12TUnk7F069E78PiPCc");

TClass *APropClimbable::GetClass() const { return &ms_oClass; }
TObject *APropClimbable::CreateTObject() { return (TObject *)new APropClimbable(); }
TObject *APropClimbable::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropClimbable(); }
void APropClimbable::InitialiseClass() {}
void APropClimbable::DeinitialiseClass() {}
TClass APropClimbable::ms_oClass("APropClimbable", &AInvisibleEntity::ms_oClass, APropClimbable::CreateTObject, APropClimbable::CreateTObjectInPlace,
                       APropClimbable::InitialiseClass, APropClimbable::DeinitialiseClass, 0x10000,
                       sizeof(APropClimbable), 16);

APropClimbable::APropClimbable() {
    m_iType = 0;
    m_pFlags->m_uFlags |= 0x4000;
}

APropClimbable::~APropClimbable() {}

void APropClimbable::Unk7F0C23A4(TUnk7F069E78 *a_pReader) {
    AInvisibleEntity::Unk7F0C23A4(a_pReader);
    m_iType = 0;
    fn_7F0C8D90(a_pReader, &m_iType, "Type");
}

void APropClimbable::Unk7F0C27F4() {
    Unk7F0C2974()->m_iUnk8C = -1;
}

void APropClimbable::Unk7F0C210C(TFLOAT a_fValue) {
    AInvisibleEntity::Unk7F0C210C(a_fValue);
}

void APropClimbable::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket) {}

TFLOAT APropClimbable::UnkStripped() { return -1.0f; }
