#ifndef GAME_AUSEPROMPT_H
#define GAME_AUSEPROMPT_H

#include "toshi/T2DList.h"
#include "game/AButtonSign.h"

class ABaseEntity;

// A button's picture below an entity that a player can use (0x218 bytes).
// Code in game/Unk7F07A048.cpp.
class AUsePrompt : public T2DList<AUsePrompt>::Node {
public:
    AUsePrompt() ;
    virtual ~AUsePrompt();

    void Hide();
    // Shows it, with the button of a kind of use.
    void Show(TINT a_iKind) TSTRIPPED;
    // Puts it on the screen where the entity is, if that can be seen.
    void Update(TFLOAT a_fDeltaTime);

    ABaseEntity *m_pOwner;   // 0x8
    AButtonSign m_oElement; // 0xC
};

#endif
