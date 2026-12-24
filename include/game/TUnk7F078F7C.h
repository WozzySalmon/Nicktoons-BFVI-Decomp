#ifndef GAME_TUNK7F078F7C_H
#define GAME_TUNK7F078F7C_H

#include "game/TUnk7F0676F4.h"
#include "game/TUnk7F0703CC.h"
#include "toshi/T2Array.h"

struct T2GUITextureSection;

// What a player has left, as up to six pictures and two more (0xB38 bytes).
// Code in game/Unk7F078F7C.cpp.
class TUnk7F078F7C : public T2GUIElement {
public:
    enum {
        NUM_PICTURES = 6
    };

    TUnk7F078F7C();
    virtual ~TUnk7F078F7C();

    void Init();
    void ResetFades();
    void ResetFade(TUnk7F0701C0 *a_pPicture);
    // Shows the first ones; new ones grow.
    void SetNumber(TINT a_iNumber);
    TUnk7F0676F4 GetScaling();
    void Unk7F0797AC();
    // For the player on the right.
    void Mirror();
    void ShowSection(TUnk7F0701C0 *a_pPicture, T2GUITextureSection *a_pSection);

    // Code in game/Unk7F079A38.cpp.
    static const TCHAR *GetPicture(TINT a_iIndex);
    static void GetPosition(TINT a_iIndex, TFLOAT &a_rfX, TFLOAT &a_rfY);
    static const TCHAR *GetExtra1Picture();
    static const TCHAR *GetExtra2Picture();

    TINT m_iNumber;                                   // 0x54
    T2Array<TUnk7F0701C0, NUM_PICTURES> m_aPictures;  // 0x58
    TUnk7F0701C0 m_oExtra1;                           // 0x880
    TUnk7F0701C0 m_oExtra2;                           // 0x9DC
};

#endif
