#ifndef GAME_TUNK7F166FE4_H
#define GAME_TUNK7F166FE4_H

#include "game/AEntityComponent.h"

// Squashes a mat when something lands on it (0x28 bytes). Code at 0x7F166FE4,
// not written yet.
class TUnk7F166FE4 : public AEntityComponent {
public:
    TUnk7F166FE4(ABaseEntity *a_pOwner) __asm__("fn_7F166FE4");
    virtual ~TUnk7F166FE4();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F167250");
    // Finds the mat in the model.
    virtual void Unk7F1670D8() __asm__("fn_7F1670D8");

    void Unk7F167114(ABaseEntity *a_pEntity) __asm__("fn_7F167114");

    TUINT8 m_aUnk0C[0x1C];
};

#endif
