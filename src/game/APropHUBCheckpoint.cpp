// Unit 0x7F120690-0x7F1208D4: APropHUBCheckpoint, a checkpoint in the base camp.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/APropCheckpoint.h"
#include "game/AGameEventManager.h"

class APropHUBCheckpoint : public APropCheckpoint {
    TDECLARE_CLASS();

public:
    APropHUBCheckpoint();
    virtual ~APropHUBCheckpoint();

    virtual TBOOL DoLevelEvent();
};

extern AGameEventManager *lbl_801352C8 __asm__("lbl_801352C8");

TClass *APropHUBCheckpoint::GetClass() const { return &ms_oClass; }
TObject *APropHUBCheckpoint::CreateTObject() { return (TObject *)new APropHUBCheckpoint(); }
TObject *APropHUBCheckpoint::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropHUBCheckpoint(); }
void APropHUBCheckpoint::InitialiseClass() {}
void APropHUBCheckpoint::DeinitialiseClass() {}
// The original registers AInvisibleEntity as the parent, not APropCheckpoint.
TClass APropHUBCheckpoint::ms_oClass("APropHUBCheckpoint", &AInvisibleEntity::ms_oClass, APropHUBCheckpoint::CreateTObject, APropHUBCheckpoint::CreateTObjectInPlace,
                       APropHUBCheckpoint::InitialiseClass, APropHUBCheckpoint::DeinitialiseClass, 0x10000,
                       sizeof(APropHUBCheckpoint), 16);

APropHUBCheckpoint::APropHUBCheckpoint() {}

APropHUBCheckpoint::~APropHUBCheckpoint() {}

TBOOL APropHUBCheckpoint::DoLevelEvent()
{
    if (m_pUnlockEvent) {
        if (lbl_801352C8->DoEvent(*m_pUnlockEvent, 1)) {
            delete m_pUnlockEvent;
            m_pUnlockEvent = TNULL;
            return TTRUE;
        }
        return TFALSE;
    }
    return TTRUE;
}
