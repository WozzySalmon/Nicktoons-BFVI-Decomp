#ifndef GAME_ACONSOLEVAR_H
#define GAME_ACONSOLEVAR_H

#include "toshi/Defines.h"

// A named variable of the debug console (0xC bytes), as in OpenToshi (de Blob).
// Code in game/AConsoleVar.cpp.
class AConsoleVar {
public:
    enum TYPE {
        TYPE_INT = 0,
        TYPE_FLOAT = 1,
        TYPE_BOOL = 2
    };

    AConsoleVar(const TCHAR *a_szName, TFLOAT a_fValue);
    AConsoleVar(const TCHAR *a_szName, TINT a_iValue);
    // The compiler's bool, not the game's TBOOL (an int): the constructor for
    // a bool is another one.
    AConsoleVar(const TCHAR *a_szName, bool a_bValue);
    ~AConsoleVar();

    TFLOAT GetFloat() const { return m_fValue; }
    TINT GetInt() const { return m_iValue; }
    TBOOL GetBool() const { return m_iValue; }
    void SetBool(TBOOL a_bValue) { m_iValue = a_bValue; }

    TINT m_eType; // 0x0
    union {
        TFLOAT m_fValue;
        TINT m_iValue;
    }; // 0x4
    const TCHAR *m_szName; // 0x8
};

#endif
