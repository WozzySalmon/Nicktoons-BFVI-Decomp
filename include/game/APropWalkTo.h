#ifndef GAME_APROPWALKTO_H
#define GAME_APROPWALKTO_H

#include "game/APropTrigger.h"

class APlayerEntity;
struct TUnk80135554Path;
struct TUnk80135554Point;

// A trigger that makes the players walk along paths (0x1D0 bytes). Code in
// game/Unk7F130E24.cpp.
class APropWalkTo : public APropTrigger {
    TDECLARE_CLASS();

public:
    enum { MAX_CHARACTERS = 4 };

    APropWalkTo();
    virtual ~APropWalkTo();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void Unk7F0C27F4();
    virtual TBOOL CanObjectTrigger(TObject *a_pObject);
    virtual void Trigger();

    // The point after a_iPoint on a character's path, or TNULL.
    TUnk80135554Point *GetNextPoint(TINT a_iCharacter, TINT a_iPoint, TINT *a_piNext);
    void FindPlayers();
    void Finish();
    // Works out how long a character needs to its next point.
    void StartPoint(TINT a_iCharacter);
    void MovePlayer(TINT a_iCharacter);

    TBOOL m_bActive;                               // 0x130
    TBOOL m_bWalk;                                 // 0x134
    TINT m_iNumCharacters;                         // 0x138
    TINT m_aiCharacters[MAX_CHARACTERS];           // 0x13C
    APlayerEntity *m_apPlayers[MAX_CHARACTERS];    // 0x14C
    TINT m_aiStarts[MAX_CHARACTERS];               // 0x15C
    TINT m_aiPoints[MAX_CHARACTERS];               // 0x16C
    TINT m_aiNextPoints[MAX_CHARACTERS];           // 0x17C
    TBOOL m_abDone[MAX_CHARACTERS];                // 0x18C
    TUnk80135554Path *m_apPaths[MAX_CHARACTERS];   // 0x19C
    TFLOAT m_afTimes[MAX_CHARACTERS];              // 0x1AC
    TFLOAT m_afTimesLeft[MAX_CHARACTERS];          // 0x1BC
    TBOOL m_bBlackOnTrigger;                       // 0x1CC
};

#endif
