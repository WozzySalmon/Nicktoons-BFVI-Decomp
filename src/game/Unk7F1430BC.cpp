// Unk7F1430BC
#include <new>
#include "toshi/TObject.h"
#include "game/AProp.h"

class APropHunting {
    TDECLARE_CLASS();

public:
    APropHunting() __asm__("fn_7F14312C");

    TUINT8 m_aUnk[0x23c];
};

TClass APropHunting::ms_oClass("APropHunting", &AProp::ms_oClass, APropHunting::CreateTObject, APropHunting::CreateTObjectInPlace,
                       APropHunting::InitialiseClass, APropHunting::DeinitialiseClass, 0x10000,
                       sizeof(APropHunting), 16);

TClass *APropHunting::GetClass() const { return &ms_oClass; }

TObject *APropHunting::CreateTObject() { return (TObject *)new APropHunting(); }

TObject *APropHunting::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropHunting(); }

void APropHunting::InitialiseClass() {}

void APropHunting::DeinitialiseClass() {}
