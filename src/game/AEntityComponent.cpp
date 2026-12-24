// Unit 0x7F0C4B38-0x7F0C4BA0: the base of an entity's components
// (include/game/AEntityComponent.h).
#include <new>
#include "toshi/TMemory.h"
#include "game/AEntityComponent.h"

AEntityComponent::AEntityComponent(ABaseEntity *a_pOwner)
{
    m_pOwner = a_pOwner;
    m_bEnabled = 1;
}

AEntityComponent::~AEntityComponent() {}
void AEntityComponent::Tick(TFLOAT a_fDeltaTime) {}
void AEntityComponent::ResetComponent() {}
TUINT32 AEntityComponent::IsEnabled() const { return m_bEnabled; }
void AEntityComponent::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket) {}
