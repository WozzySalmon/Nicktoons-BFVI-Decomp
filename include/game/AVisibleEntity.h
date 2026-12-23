#ifndef GAME_AVISIBLEENTITY_H
#define GAME_AVISIBLEENTITY_H

#include "game/ABaseEntity.h"
#include "game/AEntityComponents.h"

// An entity with a model (0x120 bytes).
class AVisibleEntity : public ABaseEntity {
    TDECLARE_CLASS();

public:
    AVisibleEntity() __asm__("fn_7F0CBD9C");
    virtual ~AVisibleEntity();

    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F0CC0A4");
    virtual void OnLODChanging(TINT a_iUnk) __asm__("fn_7F0CC204");
    virtual void Create() __asm__("fn_7F0CBEE0");
    virtual void SetVisible(TBOOL a_bVisible) __asm__("fn_7F0CC2B0");
    virtual AEntityModelComponent *GetModelComponent() __asm__("fn_7F0CC3F0");
    virtual AEntityPoseController *GetPoseController() __asm__("fn_7F0CC3F8");
    virtual AEntityStateComponent *GetStateComponent() __asm__("fn_7F0CC400");
    virtual void PreRenderUpdate() __asm__("fn_7F0CC1B8");
    virtual AFXBreakpointComponent *Unk7F0CC408() __asm__("fn_7F0CC408");
    virtual const TCHAR *GetModelName() = 0;

    void Unk7F0CBF2C() __asm__("fn_7F0CBF2C");
    void Unk7F0CBFA4() __asm__("fn_7F0CBFA4");
    void Unk7F0CC010() __asm__("fn_7F0CC010");
    void Unk7F0CC058() __asm__("fn_7F0CC058");

    AEntityModelComponent *m_pModelComponent; // 0x90
    AEntityPoseController *m_pUnk94;                   // 0x94
    AEntityStateComponent *m_pUnk98;                   // 0x98
    AFXBreakpointComponent m_oUnk9C;                    // 0x9C
    // Set while the model still has to be shown or hidden.
    TBOOL m_bVisibilityChanged;               // 0x118
};

#endif
