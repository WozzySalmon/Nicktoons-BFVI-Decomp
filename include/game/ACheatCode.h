#ifndef GAME_ACHEATCODE_H
#define GAME_ACHEATCODE_H

#include "game/AGUITable.h"
#include "game/AGUIText.h"
#include "game/AGUIFrame.h"
#include "toshi/T2Array.h"

// The code on the cheat screen, and the name of the cheat it is for (0x1258
// bytes). Code in game/Unk7F05E8C0.cpp.
class ACheatCode : public T2GUIElement {
public:
    enum {
        NUM_DIGITS = 5,
        NUM_CHEATS = 5
    };

    struct Digit {
        TINT m_iValue;        // 0x0
        AGUIText m_oText; // 0x4
        TWCHAR m_awText[2];   // 0x178
    };

    struct Line {
        AGUIText m_oText; // 0x0
        TWCHAR m_awText[2];   // 0x174
    };

    ACheatCode();
    virtual ~ACheatCode();

    void RemoveAll();
    void Init();
    void SetDigitText(TINT a_iDigit, const TWCHAR *a_wszText);
    void SetDigitsPosition(TFLOAT a_fX, TFLOAT a_fY);
    void SetLinesPosition(TFLOAT a_fX, TFLOAT a_fY);
    void AddDigit(TINT a_iValue);
    void RemoveDigit();
    // Looks for a cheat with this code.
    void CheckCode();
    void UpdateName();
    void ShowName(TINT a_iCheat);

    T2Array<Digit, NUM_DIGITS> m_aDigits; // 0x54
    T2Array<Line, NUM_DIGITS> m_aLines;   // 0x7C0: under the digits
    AGUITable m_oDigits;               // 0xF18
    AGUITable m_oLines;                // 0xF8C
    AGUIFrame m_oBox;                  // 0x1000
    AGUIText m_oName;                 // 0x10D8
    TINT m_iNumDigits;                    // 0x124C: how many are entered
    TBOOL m_bFound;                       // 0x1250
    TINT m_iCheat;                        // 0x1254
};

#endif
