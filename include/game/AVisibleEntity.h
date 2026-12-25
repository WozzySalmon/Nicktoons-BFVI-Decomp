#ifndef GAME_AVISIBLEENTITY_H
#define GAME_AVISIBLEENTITY_H

#include "game/ABaseEntity.h"
#include "game/AEntityComponents.h"

// An entity with a model (0x120 bytes).
class AVisibleEntity : public ABaseEntity {
    TDECLARE_CLASS();

public:
    AVisibleEntity();
    virtual ~AVisibleEntity();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLODChanging(TINT a_iLOD);
    virtual void Create();
    virtual void SetVisible(TBOOL a_bVisible);
    virtual AEntityModelComponent *GetModelComponent();
    virtual AEntityPoseController *GetPoseController();
    virtual AEntityStateComponent *GetStateComponent();
    virtual void PreRenderUpdate();
    virtual AFXBreakpointComponent *GetFXBreakpointComponent();
    virtual const TCHAR *GetModelName() = 0;

    void CreatePoseController();
    void CreateModelComponent();
    void CreateStateComponent();
    void CreateFXBreakpointComponent();

    AEntityModelComponent *m_pModelComponent; // 0x90
    AEntityPoseController *m_pPoseController;                   // 0x94
    AEntityStateComponent *m_pStateComponent;                   // 0x98
    AFXBreakpointComponent m_oFXBreakpoints;                    // 0x9C
    // Set while the model still has to be shown or hidden.
    TBOOL m_bVisibilityChanged;               // 0x118
};

#endif
