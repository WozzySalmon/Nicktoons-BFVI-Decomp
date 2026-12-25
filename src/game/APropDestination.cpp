// Unit 0x7F136474-0x7F136790: APropDestination, a level's end point.
#include <new>
#include "toshi/TObject.h"
#include "game/AGameCamera.h"
#include "game/AInvisibleEntity.h"
#include "game/APlayerEntity.h"
#include "game/AEntityFlags.h"
#include "game/ACameraManager.h"

class APropDestination : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropDestination();
    virtual ~APropDestination();

    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);

    TINT GetPlayerNumber(ABaseEntity *a_pEntity);

    TBOOL m_bReached; // 0xA0
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

void MovePlayersTo_(const TVector4 *a_pPosition) __asm__("MovePlayersTo__FRC8TVector4");

TClass *APropDestination::GetClass() const { return &ms_oClass; }
TObject *APropDestination::CreateTObject() { return (TObject *)new APropDestination(); }
TObject *APropDestination::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropDestination(); }
void APropDestination::InitialiseClass() {}
void APropDestination::DeinitialiseClass() {}
TClass APropDestination::ms_oClass("APropDestination", &AInvisibleEntity::ms_oClass, APropDestination::CreateTObject, APropDestination::CreateTObjectInPlace,
                       APropDestination::InitialiseClass, APropDestination::DeinitialiseClass, 0x10000,
                       sizeof(APropDestination), 16);

APropDestination::APropDestination()
    : m_bReached(TFALSE)
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Asleep;
}

APropDestination::~APropDestination() {}

void APropDestination::ProcessParams(AEntityParams *a_pProperties)
{
    AInvisibleEntity::ProcessParams(a_pProperties);
}

void APropDestination::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (m_bReached == TTRUE)
        return;
    if ((a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_Touched && GetPlayerNumber(a_pEntity) == TTRUE) || a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_Trigger) {
        MovePlayersTo_(&GetPosition());
        if (TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->IsA(&AGameCamera::ms_oClass))
            ((AGameCamera *)TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera())->m_bReset = TTRUE;
        m_bReached = TTRUE;
    }
}

// The number of the player a_pEntity is, or 0.
TINT APropDestination::GetPlayerNumber(ABaseEntity *a_pEntity)
{
    TINT iPlayer = 0;
    TObject *pObject = (TObject *)a_pEntity;
    if (pObject->IsA(&APlayerEntity::ms_oClass) == TTRUE)
        iPlayer = ((APlayerEntity *)pObject)->m_bHuman;
    return iPlayer;
}

TFLOAT APropDestination::UnkStripped() { return -1.0f; }
