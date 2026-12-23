#ifndef GAME_TUNK7F033410_H
#define GAME_TUNK7F033410_H

#include "game/TUnkSingletonBase.h"
#include "toshi/TTRB.h"
#include "toshi/TVector4.h"

// The world's own light, from a TRB file (0x170 bytes), kept in lbl_80135150.
// Code in game/Unk7F033410.cpp.
class TUnk7F033410 {
public:
    // The file's "Main" symbol.
    struct Main {
        TFLOAT *m_pBackground; // 0x0: the sky's red, green, blue
        TFLOAT *m_pColour; // 0x4: red, green, blue
    };

    TUnk7F033410();
    ~TUnk7F033410();

    void Reset();
    void Load(const TCHAR *a_szPath);
    void Unload();
    void SetDirection(const TVector4 &a_rcDirection);
    void SetColour(TUINT32 a_uiColour);

    static TUnk7F033410 *ms_pSingleton __asm__("lbl_80135150");

    TTRB m_oTRB;           // 0x0
    Main *m_pMain;         // 0x140
    TVector4 m_vDirection; // 0x150
    TUINT32 m_uiColour;    // 0x160
};

#endif
