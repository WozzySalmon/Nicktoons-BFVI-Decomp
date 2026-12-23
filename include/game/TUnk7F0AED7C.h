#ifndef GAME_TUNK7F0AED7C_H
#define GAME_TUNK7F0AED7C_H

#include "game/TUnk7F18DF4C.h"
#include "toshi/T2SList.h"
#include "toshi/TTRB.h"

// The subtitles. Code in game/Unk7F0AE88C.cpp.

struct TUnk7F0AE88CItem {
    TINT m_iUnk00;
    TINT m_iUnk04;
    TINT m_iUnk08;
};

struct TUnk7F0AE88CData {
    TINT m_iCount;
    TINT m_iUnk04;
    TUnk7F0AE88CItem m_aItems[1];
};

// The subtitles of one voice or film (0x94 bytes).
class TUnk7F0AE88C : public T2GenericSList::Node {
public:
    void Unk7F0AF398() __asm__("fn_7F0AF398");
    void Unk7F0AEA48(TFLOAT a_fValue) __asm__("fn_7F0AEA48");
    TBOOL Unk7F0AEC4C(TFLOAT a_fDelta) __asm__("fn_7F0AEC4C");
    void Unk7F0AEAAC(TFLOAT a_fValue) __asm__("fn_7F0AEAAC");
    void Unk7F0AE94C() __asm__("fn_7F0AE94C");
    void Unk7F0AEC94() __asm__("fn_7F0AEC94");
    void Unk7F0AE9B8(TUnk7F0AE88CData *a_pData) __asm__("fn_7F0AE9B8");

    TUnk7F18DF4C &GetText() TSTRIPPED;

    TUnk7F0AE88CData *m_pUnk04;
    TINT m_iUnk08;
    TFLOAT m_fUnk0C;
    TINT m_iUnk10;
    TUnk7F18DF4C m_oUnk14; // 0x14: the text
    TFLOAT m_fUnk90;
};

inline TUnk7F18DF4C &TUnk7F0AE88C::GetText() { return m_oUnk14; }

// The object at lbl_801354F8 (0x160 bytes).
class TUnk7F0AED7C {
public:
    virtual ~TUnk7F0AED7C();

    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F0AEF6C");
    void *Unk7F0AF160(const TCHAR *a_szName) __asm__("fn_7F0AF160");
    // Starts the subtitles with this name; a_iMask has a bit for each setting
    // they are shown with.
    TUnk7F0AE88C *Unk7F0AF184(const TCHAR *a_szName, TINT a_iMask, TFLOAT a_fUnk, TINT a_iUnk) __asm__("fn_7F0AF184");
    // Ends them.
    void Unk7F0AF280(TUnk7F0AE88C *a_pSubtitles) __asm__("fn_7F0AF280");
    void *Unk7F0AF360(TUINT32 a_uiSize) __asm__("fn_7F0AF360");
    static void *Unk7F0AF374(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData) __asm__("fn_7F0AF374");

    // Whether there are any now.
    TBOOL HasSubtitles() const { return !m_oUnk04.IsEmpty() || !m_oUnk08.IsEmpty(); }

    TINT m_iUnk00;
    T2GenericSList m_oUnk04; // the lists that are used
    T2GenericSList m_oUnk08;
    T2GenericSList m_oUnk0C; // the free ones
    TINT m_iUnk10;
    TTRB m_oTRB;
    TUINT8 *m_pUnk154;
    TUINT8 *m_pUnk158;
};

extern TUnk7F0AED7C *lbl_801354F8 __asm__("lbl_801354F8");

#endif
