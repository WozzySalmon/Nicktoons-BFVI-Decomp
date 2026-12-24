#ifndef GAME_TUNK7F067E14_H
#define GAME_TUNK7F067E14_H

#include "game/TUnk7F067F80.h"

// The moving line under a chosen text button (0x104 bytes). Code in
// game/Unk7F067E14.cpp.
class TUnk7F067E14 : public TUnk7F067F80 {
public:
    TUnk7F067E14();
    virtual ~TUnk7F067E14();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void SetElement(T2GUIElement *a_pElement);

    T2GUIElement *m_pElement; // 0x100: it is as wide as this
};

#endif
