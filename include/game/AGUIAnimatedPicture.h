#ifndef GAME_AGUIANIMATEDPICTURE_H
#define GAME_AGUIANIMATEDPICTURE_H

#include "toshi/T2GUIElement.h"
#include "toshi/T2GUIPolygon.h"
#include "toshi/T2Vector.h"

struct T2GUITextureSection;

// A picture that changes with time (0x100 bytes). Code in
// game/AGUIAnimatedPicture.cpp.
class AGUIAnimatedPicture : public T2GUIElement {
public:
    AGUIAnimatedPicture();
    virtual ~AGUIAnimatedPicture();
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
