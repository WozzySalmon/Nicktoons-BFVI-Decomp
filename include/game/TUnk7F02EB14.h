#ifndef GAME_TUNK7F02EB14_H
#define GAME_TUNK7F02EB14_H

#include "toshi/TDList.h"
#include "toshi/TEvent.h"
#include "toshi/TSingleton.h"

class TUnk7F030D20Data;
class TVector2;
class TVector4;

class TUnk7F02EB14 : public TSingleton<TUnk7F02EB14> {
public:
    void Unk7F030B7C(TINT a_iArg1, TINT a_iArg2, TINT a_iArg3) __asm__("fn_7F030B7C");
    // Where a point of the world is on the screen, kept within the margins.
    // The result: 0 on the screen, 1 to 8 for the side or corner it is
    // behind.
    TINT Unk7F0303D8(const TVector4 &a_rcPosition, TVector2 &a_rvScreen, TFLOAT a_fLeft, TFLOAT a_fTop, TFLOAT a_fRight,
                     TFLOAT a_fBottom) __asm__("fn_7F0303D8");
    TUnk7F02EB14();
    virtual ~TUnk7F02EB14();

    TINT m_iUnk04;
    TINT m_iUnk08;
    TUnk7F030D20Data *m_pUnk0C;
    TINT m_iUnk10;
    TFLOAT m_fUnk14;
    TINT m_iUnk18;
    TINT m_iUnk1C;
    TINT m_iUnk20;
    TINT m_iUnk24;
    TINT m_iUnk28;
    TINT m_iUnk2C;
    TINT m_iUnk30;
    TGenericEmitter m_oEmitter;
    TGenericDList m_oList;
    TINT m_iUnk48;
    TINT m_iUnk4C;
    TINT m_iUnk50;
    TINT m_iUnk54;
    TUINT32 m_uiUnk58;
    TINT m_iUnk5C;
    struct TColor16 {
        TUINT32 m_aui[4];
    };
    TColor16 m_oUnk60;
    TINT m_iUnk70;
    TINT m_iUnk74;
    TINT m_iUnk78;

    void *Unk7F030D20();
    void Unk7F02F8B8();
};

#endif
