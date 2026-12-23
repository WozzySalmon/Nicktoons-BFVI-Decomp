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

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime) __asm__("fn_7F0CC0A4");
    virtual void Unk7F0C27F0(TINT a_iUnk) __asm__("fn_7F0CC204");
    virtual void Unk7F0C211C() __asm__("fn_7F0CBEE0");
    virtual void Unk7F0C2808(TBOOL a_bVisible) __asm__("fn_7F0CC2B0");
    virtual AEntityModelComponent *Unk7F0C2918() __asm__("fn_7F0CC3F0");
    virtual TUnk7F162148 *Unk7F0C2920() __asm__("fn_7F0CC3F8");
    virtual TUnk7F162610 *Unk7F0C2930() __asm__("fn_7F0CC400");
    virtual void Unk7F0C2970() __asm__("fn_7F0CC1B8");
    virtual TUnk7F162774 *Unk7F0CC408() __asm__("fn_7F0CC408");
    virtual const TCHAR *GetModelName() = 0;

    void Unk7F0CBF2C() __asm__("fn_7F0CBF2C");
    void Unk7F0CBFA4() __asm__("fn_7F0CBFA4");
    void Unk7F0CC010() __asm__("fn_7F0CC010");
    void Unk7F0CC058() __asm__("fn_7F0CC058");

    AEntityModelComponent *m_pModelComponent; // 0x90
    TUnk7F162148 *m_pUnk94;                   // 0x94
    TUnk7F162610 *m_pUnk98;                   // 0x98
    TUnk7F162774 m_oUnk9C;                    // 0x9C
    // Set while the model still has to be shown or hidden.
    TBOOL m_bVisibilityChanged;               // 0x118
    TUINT8 m_aUnk11C[4];
};

#endif
