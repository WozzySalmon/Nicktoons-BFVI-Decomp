#ifndef GAME_AMEMORYSCREEN_H
#define GAME_AMEMORYSCREEN_H

#include "game/T2GUITextBox.h"
#include "game/TStaticSingleton.h"
#include "toshi/T2Array.h"
#include "toshi/TString16.h"

// Shows how much of a memory pool is used (0x6CC bytes). Nothing makes it: its
// constructor was removed. Code in game/AMemoryScreen.cpp.
class AMemoryScreen : public T2GUIElement, public TStaticSingleton<AMemoryScreen> {
public:
    enum {
        NUM_LINES = 12
    };

    struct Line {
        T2GUITextBox m_oElement; // 0x0
        TString16 m_strText;     // 0x7C
    };

    AMemoryScreen() TSTRIPPED;
    virtual ~AMemoryScreen();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void UpdatePools();
    void UpdateTextWidths();

    static AMemoryScreen *ms_pSingleton __asm__("lbl_801350E8");

    TFLOAT m_fTime;                   // 0x58: until the numbers are updated
    TUINT8 m_aUnk5C[8];
    TBOOL m_bEnabled;                 // 0x64
    TINT m_iPool;                     // 0x68
    T2Array<Line, NUM_LINES> m_aLines; // 0x6C
};

#endif
