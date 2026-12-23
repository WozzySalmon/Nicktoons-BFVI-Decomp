#ifndef GAME_APLAYERENTITY_H
#define GAME_APLAYERENTITY_H

#include "game/ACharEntity.h"

struct TUnk7F116E94Params;
class TVector4;

// A player (or the companion). Its real class hierarchy, with the slots in
// order, is in game/Unk7F0FEF50.cpp.
class APlayerEntity : public ACharEntity {
public:
    struct TUnk95 {
        TUINT8 m_aUnk00[0x68];
        TINT m_iUnk68;
        TINT m_iUnk6C;
    };

    void Unk7F0FF9CC(TINT a_iState) __asm__("Unk7F0FF9CC__13APlayerEntity");
    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    void Unk7F0C23A4(TUnk7F116E94Params *a_pParams) __asm__("fn_7F0C23A4");
    void Unk7F0C3E38(void *a_pArg1, void *a_pArg2) __asm__("fn_7F0C3E38");
    TBOOL Unk7F0C471C() __asm__("fn_7F0C471C");
    void Unk7F0FF3DC() __asm__("fn_7F0FF3DC");
    void Unk7F0FF464() __asm__("fn_7F0FF464");
    void Unk7F0FF594() __asm__("fn_7F0FF594");
    void Unk7F0FFA80() __asm__("fn_7F0FFA80");
    void Unk7F101138() __asm__("fn_7F101138");
    void Unk7F101590(TFLOAT a_fDelta) __asm__("fn_7F101590");
    void Unk7F1019BC() __asm__("fn_7F1019BC");
    void Unk7F104BF8() __asm__("fn_7F104BF8");
    TBOOL Unk7F106240() __asm__("fn_7F106240");
    void Unk7F108814(TINT a_iUnk) __asm__("fn_7F108814");
    TBOOL Unk7F1088E4() __asm__("fn_7F1088E4");
    void Unk7F109D0C() __asm__("fn_7F109D0C");
    void Unk7F109DA8() __asm__("fn_7F109DA8");
    TBOOL Unk7F109F9C() __asm__("fn_7F109F9C");
    TINT Unk7F10A0DC(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4) __asm__("fn_7F10A0DC");
    TVector4 *Unk7F10B95C() __asm__("fn_7F10B95C");
    void Unk7F10BAA4(TINT a_iUnk) __asm__("fn_7F10BAA4");
    TVector4 Unk7F10BC6C() __asm__("fn_7F10BC6C");
    TFLOAT Unk7F10BCCC() __asm__("fn_7F10BCCC");
    static TClass ms_oClass;

    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual TINT Unk80();
    virtual void Unk81();
    virtual TINT Unk82(); // m_iUnk208
    virtual void Unk83();
    // Teleports there.
    virtual void Unk84(const TVector4 &a_rcPosition);
    virtual TINT Unk85();
    virtual TINT Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk90();
    virtual void Unk91();
    // The texture section of its icon (TUnk7F0785C0).
    virtual const TCHAR *Unk92();
    virtual void Unk93();
    // Can it be hit (by a_iType) now?
    virtual TBOOL Unk94(TINT a_iType);
    // The numbers of its states.
    virtual const TUnk95 *Unk95();

    // Is it in one of the two states where enemies see it all the time?
    TBOOL IsInUnk68State() TSTRIPPED;

    void Unk7F108890(TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F108890");

    TUINT8 m_aUnk170[0x90];
    TINT m_iUnk200;             // 0x200: its icon is hidden while it is set
    TUINT8 m_aUnk204[0x2AC];
    TINT m_iUnk4B0; // 0x4B0
};

inline TBOOL APlayerEntity::IsInUnk68State()
{
    const TUnk95 *pStates = Unk95();
    TINT iState = m_iUnk0C;
    TBOOL bIn = TFALSE;
    if (pStates->m_iUnk68 == iState || pStates->m_iUnk6C == iState)
        bIn = TTRUE;
    return bIn;
}

#endif
