#ifndef GAME_ASOUNDBANKFSB_H
#define GAME_ASOUNDBANKFSB_H

#include "game/ASoundBank.h"

// The sound banks loaded from .fsb files. Code in game/Unk7F020990.cpp.

// Loads the whole file (0x5C bytes).
class ASoundBankFile : public ASoundBank {
public:
    ASoundBankFile(TINT a_iBank, const TCHAR *a_szPath);
    virtual TINT LoadSounds(const TCHAR *a_szPath);
    virtual TINT UnloadSounds();
    virtual void Unk7F020064();
    virtual ~ASoundBankFile();

    TINT m_iUnk58; // 0x58: the FMOD file while it loads
};

// Streams its sounds from the file (0x58 bytes).
class ASoundBankStream : public ASoundBank {
public:
    ASoundBankStream(TINT a_iBank, const TCHAR *a_szPath);
    virtual TINT LoadSounds(const TCHAR *a_szPath);
    virtual TINT UnloadSounds();
    virtual void Unk7F020064() __asm__("fn_7F020FAC");
    virtual ~ASoundBankStream();
};

#endif
