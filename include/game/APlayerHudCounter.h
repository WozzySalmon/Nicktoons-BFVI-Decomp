#ifndef GAME_APLAYERHUDCOUNTER_H
#define GAME_APLAYERHUDCOUNTER_H

#include "game/AAnimatedValueSettings.h"
#include "game/AGUIPicture.h"
#include "toshi/T2Array.h"

struct T2GUITextureSection;

// What a player has left, as up to six pictures and two more (0xB38 bytes).
// Code in game/APlayerHudCounter.cpp.
class APlayerHudCounter : public T2GUIElement {
public:
    enum {
        NUM_PICTURES = 6
    };

    APlayerHudCounter();
    virtual ~APlayerHudCounter();

    void Init();
    void ResetFades();
    void ResetFade(AGUIPolygon *a_pPicture);
    // Shows the first ones; new ones grow.
    void SetNumber(TINT a_iNumber);
    AAnimatedValueSettings GetScaling();
    void Unk7F0797AC();
    // For the player on the right.
    void Mirror();
    void ShowSection(AGUIPolygon *a_pPicture, T2GUITextureSection *a_pSection);

    // Code in game/APlayerHudCounterData.cpp.
    static const TCHAR *GetPicture(TINT a_iIndex);
    static void GetPosition(TINT a_iIndex, TFLOAT &a_rfX, TFLOAT &a_rfY);
    static const TCHAR *GetExtra1Picture();
    static const TCHAR *GetExtra2Picture();

    TINT m_iNumber;                                   // 0x54
    T2Array<AGUIPolygon, NUM_PICTURES> m_aPictures;  // 0x58
    AGUIPolygon m_oExtra1;                           // 0x880
    AGUIPolygon m_oExtra2;                           // 0x9DC
};

#endif
