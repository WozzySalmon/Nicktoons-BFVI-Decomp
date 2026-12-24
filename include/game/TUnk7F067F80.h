#ifndef GAME_TUNK7F067F80_H
#define GAME_TUNK7F067F80_H

#include "game/T2GUIElement.h"
#include "game/T2GUIPolygon.h"
#include "toshi/T2Vector.h"

struct T2GUITextureSection;

// A picture that changes with time (0x100 bytes). Code in
// game/Unk7F067F80.cpp.
class TUnk7F067F80 : public T2GUIElement {
public:
    TUnk7F067F80();
    virtual ~TUnk7F067F80();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void AddSection(T2GUITextureSection *a_pSection);
    void ShowCurrentSection();
    void SetDelay(TFLOAT a_fDelay);
    void SetFixedSize(TFLOAT a_fWidth, TFLOAT a_fHeight);

    T2Vector<T2GUITextureSection *, 10> m_oSections; // 0x54
    T2GUIPolygon m_oPicture;                         // 0x80
    TINT m_iCurrent;                                 // 0xE8
    TFLOAT m_fDelay;                                 // 0xEC: how long each is shown
    TFLOAT m_fTime;                                  // 0xF0: until the next one
    TFLOAT m_fFixedWidth;                            // 0xF4
    TFLOAT m_fFixedHeight;                           // 0xF8
    TBOOL m_bFixedSize;                              // 0xFC: else each has its own size
};

#endif
