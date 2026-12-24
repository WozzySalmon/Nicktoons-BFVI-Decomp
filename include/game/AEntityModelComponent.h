#ifndef GAME_AENTITYMODELCOMPONENT_H
#define GAME_AENTITYMODELCOMPONENT_H

#include "game/AEntityComponent.h"

class AModelInstance;
class TMatrix44;

// An entity's model (OpenToshi's), 0x14 bytes: made from the entity's mesh
// name, ticked and moved with the entity. Code in game/AEntityModelComponent.cpp.
class AEntityModelComponent : public AEntityComponent {
public:
    AEntityModelComponent(ABaseEntity *a_pEntity, const TCHAR *a_szModelName);
    virtual ~AEntityModelComponent();
    virtual void Tick(TFLOAT a_fDeltaTime); // OpenToshi's Tick

    void SetTransform(const TMatrix44 &a_rcMatrix);

    AModelInstance *m_pModelInstance; // 0x0C
    TBOOL m_bModelLoaded;             // 0x10: when the instance was made
};

#endif
