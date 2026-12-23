#ifndef GAME_APLAYERENTITY_H
#define GAME_APLAYERENTITY_H

#include "game/ACharEntity.h"
#include "toshi/TVector4.h"

struct TUnk7F116E94Params;

// A player (or the companion). Its real class hierarchy, with the slots in
// order, is in game/Unk7F0FEF50.cpp.
class TUnk7F10E30CEntry;

class APlayerEntity : public ACharEntity {
public:
    struct TUnk95 {
        TUINT8 m_aUnk00[0x68];
        TINT m_iUnk68;
        TINT m_iUnk6C;
        TUINT8 m_aUnk70[0x24];
        TINT m_iUnk94; // 0x94 to 0xA0: in these the wind doesn't move it
        TINT m_iUnk98;
        TINT m_iUnk9C;
        TINT m_iUnkA0;
    };

    struct TUnk101 {
        TINT m_aiUnk00[9];
    };

    void Unk7F0FF9CC(TINT a_iState) __asm__("Unk7F0FF9CC__13APlayerEntity");
    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    void ProcessParams(TUnk7F116E94Params *a_pParams) __asm__("fn_7F0C23A4");
    void Unk7F0C3E38(void *a_pArg1, void *a_pArg2) __asm__("HandleTaskFinished__11ACharEntityii");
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
    TBOOL Unk7F10B16C(APlayerEntity *a_pOther, TINT a_iUnk) __asm__("fn_7F10B16C");
    TVector4 *Unk7F10B95C() __asm__("fn_7F10B95C");
    void Unk7F10BAA4(TINT a_iUnk) __asm__("fn_7F10BAA4");
    TVector4 Unk7F10BC6C() __asm__("fn_7F10BC6C");
    TFLOAT Unk7F10BCCC() __asm__("fn_7F10BCCC");
    static TClass ms_oClass;

    virtual TINT Unk80();
    virtual void Unk81(TUnk7F10E30CEntry *a_pEntry, TBOOL a_bUnk);
    virtual TINT Unk82(); // m_iUnk208
    virtual TBOOL Unk83();
    // Teleports there.
    virtual void Unk84(const TVector4 &a_rcPosition);
    virtual TINT Unk85();
    virtual TINT Unk86();
    virtual void Unk87(TBOOL a_bUnk);
    virtual void Unk88();
    // Whether the wind can't move it in this state.
    virtual TBOOL Unk89(TINT a_iState);
    virtual TINT Unk90();
    virtual void Unk91();
    // The texture section of its icon (TUnk7F0785C0).
    virtual const TCHAR *Unk92();
    virtual void Unk93();
    // Can it be hit (by a_iType) now?
    virtual TBOOL Unk94(TINT a_iType);
    // The numbers of its states.
    virtual const TUnk95 *Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk100();
    // More numbers of states.
    virtual const TUnk101 *Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    // Whether it can't be caught in this state.
    virtual TBOOL Unk130(TINT a_iState);
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    // A direction: where it aims.
    virtual TVector4 Unk134();

    // Is it in one of the two states where enemies see it all the time?
    TBOOL IsInUnk68State() TSTRIPPED;
    TBOOL IsInUnk94State() TSTRIPPED;
    TBOOL IsInUnk101State() TSTRIPPED;
    TBOOL IsInUnk98State() TSTRIPPED;
    void Unk7F10B9E8() __asm__("fn_7F10B9E8");
    void Unk7F10B058() __asm__("fn_7F10B058");
    // Something else moves it from now on (APropWalkTo).
    void StartMoved(TBOOL a_bWalk) TSTRIPPED;
    void StopMoved() TSTRIPPED;

    void Unk7F108890(TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F108890");

    TUINT8 m_aUnk170[0x4];
    TINT m_iUnk174;             // 0x174
    TUINT8 m_aUnk178[0x38];
    TUnk7F10E30CEntry *m_pEntry; // 0x1B0: its entry of the score display
    ABaseEntity *m_pUnk1B4;      // 0x1B4: its target
    TObject *m_pUnk1B8;          // 0x1B8: the prop it is in (a catapult)
    TUINT m_uiFlags1BC;          // 0x1BC: 0x1000 for the light ones in the wind?
    TUINT8 m_aUnk1C0[0x10];
    TVector4 m_vUnk1D0;          // 0x1D0: a direction
    ABaseEntity *m_pClimbable;   // 0x1E0: what it climbs
    TUINT8 m_aUnk1E4[0xC];
    TVector4 m_vRespawnPoint;   // 0x1F0
    TINT m_iUnk200;             // 0x200: its icon is hidden while it is set
    TUINT8 m_aUnk204[0x2AC];
    TINT m_iUnk4B0; // 0x4B0: something else moves it (APropWalkTo)
    TINT m_iUnk4B4; // 0x4B4: walking, not running
    TUINT8 m_aUnk4B8[0x18];
    TVector4 m_vUnk4D0; // 0x4D0
};

inline void APlayerEntity::StartMoved(TBOOL a_bWalk)
{
    m_iUnk4B0 = 1;
    m_iUnk4B4 = a_bWalk;
}

inline void APlayerEntity::StopMoved()
{
    m_iUnk4B0 = 0;
    m_iUnk4B4 = 0;
}

inline TBOOL APlayerEntity::IsInUnk68State()
{
    const TUnk95 *pStates = Unk95();
    TINT iState = m_iUnk0C;
    TBOOL bIn = TFALSE;
    if (pStates->m_iUnk68 == iState || pStates->m_iUnk6C == iState)
        bIn = TTRUE;
    return bIn;
}

inline TBOOL APlayerEntity::IsInUnk98State()
{
    TINT iState = m_iUnk0C;
    return iState == Unk95()->m_iUnk98;
}

inline TBOOL APlayerEntity::IsInUnk94State()
{
    TINT iState = m_iUnk0C;
    const TUnk95 *pStates = Unk95();
    if (pStates->m_iUnk94 == iState || pStates->m_iUnk98 == iState || pStates->m_iUnk9C == iState || pStates->m_iUnkA0 == iState)
        return TTRUE;
    return TFALSE;
}

inline TBOOL APlayerEntity::IsInUnk101State()
{
    TINT iState = m_iUnk0C;
    const TUnk101 *pStates = Unk101();
    if (pStates->m_aiUnk00[0] == iState || pStates->m_aiUnk00[1] == iState || pStates->m_aiUnk00[2] == iState ||
        pStates->m_aiUnk00[3] == iState || pStates->m_aiUnk00[4] == iState || pStates->m_aiUnk00[5] == iState ||
        pStates->m_aiUnk00[6] == iState || pStates->m_aiUnk00[7] == iState || pStates->m_aiUnk00[8] == iState)
        return TTRUE;
    return TFALSE;
}

#endif
