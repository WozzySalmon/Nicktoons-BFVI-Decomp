#ifndef GAME_ABOUNCEMATCOMPONENT_H
#define GAME_ABOUNCEMATCOMPONENT_H

#include "game/AEntityComponent.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TModel.h"

class AProp;

// Squashes a mat when something lands on it, and sends what is on it a packet
// (0x28 bytes). Code in game/ABounceMatComponent.cpp.
class ABounceMatComponent : public AEntityComponent {
public:
    typedef T2DynamicVector<ABaseEntity *> Entities;

    ABounceMatComponent(ABaseEntity *a_pOwner);
    virtual ~ABounceMatComponent();
    virtual void Tick(TFLOAT a_fDeltaTime);
    // Finds the mat in the model.
    virtual void FindAnimations();

    // A player is on it.
    void AddEntity(ABaseEntity *a_pEntity);

    TINT m_iAnimBounce;    // 0xC
    Entities m_oEntities;  // 0x10
};

#endif
