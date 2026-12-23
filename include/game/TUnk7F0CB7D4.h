#ifndef GAME_TUNK7F0CB7D4_H
#define GAME_TUNK7F0CB7D4_H

#include "toshi/Defines.h"

class ABaseEntity;
class TUnk7F069E78;

// The animation part of a prop: AProp's second parent, at 0x120.
class TUnk7F0CB7D4 {
public:
    TUnk7F0CB7D4() __asm__("fn_7F0CB7D4");

    void *m_pUnk0;
    virtual ~TUnk7F0CB7D4();
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties) __asm__("fn_7F0CB868");
    virtual void Unk7F0C27F4() __asm__("fn_7F0CB8DC");
    virtual void Unk7F0CBAC4(void *a_pUnk) __asm__("fn_7F0CBAC4");
    virtual void Unk7F0CBC24() __asm__("fn_7F0CBC24");
    virtual TBOOL Unk7F0CBD18() __asm__("fn_7F0CBD18");

    // The entity linked to this one at the given place, or TNULL.
    ABaseEntity *Unk7F0CB934(TINT a_iIndex) __asm__("fn_7F0CB934");
};

#endif
