#ifndef GAME_AMODELFXBREAKPOINTCOMPONENT_H
#define GAME_AMODELFXBREAKPOINTCOMPONENT_H

#include "game/AEntityComponents.h"

class ATRBResource;

// Like AFXBreakpointComponent, for an entity that has its model itself (the
// parts of the savage cabbage): 0x80 bytes. It keeps its data with
// ATRBResourceFactory. Code in game/AModelFXBreakpointComponent.cpp.
class AModelFXBreakpointComponent : public AEntityComponent {
public:
    typedef AFXBreakpointComponent::FX FX;
    typedef AFXBreakpointComponent::Data Data;
    typedef AFXBreakpointComponent::AttachedFX AttachedFX;

    enum {
        MAX_ACTIVE_FX = 5,
        MAX_ATTACHED_FX = 10
    };

    AModelFXBreakpointComponent(ABaseEntity *a_pEntity);
    virtual ~AModelFXBreakpointComponent();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void SetVisible(TBOOL a_bVisible);

    void Initialize(const TCHAR *a_szModelName, AEntityModelComponent *a_pModel);
    void TriggerBreakpoint(FX *a_pFX);
    void UpdateBoneAttachedFX();
    // Turns a_rMatrix to the ground under it.
    void ComputeDecalMatrix(TMatrix44 &a_rMatrix);

    ATRBResource *m_pResource;               // 0xC
    AEntityModelComponent *m_pModel;         // 0x10
    AFXCompositionInstance *m_pCompositions; // 0x14: one for each FX
    Data *m_pData;                           // 0x18
    FX *m_apActiveFX[MAX_ACTIVE_FX];         // 0x1C
    AttachedFX m_aAttached[MAX_ATTACHED_FX]; // 0x30
};

#endif
