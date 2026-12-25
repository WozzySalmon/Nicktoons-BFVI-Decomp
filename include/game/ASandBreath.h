#ifndef GAME_ASANDBREATH_H
#define GAME_ASANDBREATH_H

#include "game/AAttackMessage.h"
#include "game/AFXCompositionInstance.h"
#include "toshi/TNodeList.h"
#include "toshi/TVector4.h"

class ABaseEntity;
class APlayerEntity;
class ASandMonster;

// The sand that the sand monster breathes at the players in its second attack:
// the ones it hits are held in a pile of sand for a while (0xAF0 bytes). Code
// in game/ASandBreath.cpp.
class ASandBreath : public TNodeList<ASandBreath>::TNode {
public:
    enum { MAX_VICTIMS = 4 };

    enum STATE {
        STATE_None,
        STATE_Starting,
        STATE_Breathing,
        STATE_Stopped,
        STATE_Ending // while it still holds someone
    };

    // A player in the sand (0x280 bytes).
    struct Victim {
        Victim() : m_pPlayer(TNULL), m_fTime(-1.0f), m_fShakeTime(-1.0f) {}
        ~Victim()
        {
            if (m_pPlayer)
                m_pPlayer = TNULL;
        }

        APlayerEntity *m_pPlayer;       // 0x0
        TFLOAT m_fTime;                 // 0x4: until it is free
        TFLOAT m_fShakeTime;            // 0x8: until it can shake again
        AFXCompositionInstance m_oPile; // 0x10
        AFXCompositionInstance m_oShake; // 0xE0
        AFXCompositionInstance m_oFree; // 0x1B0
    };

    struct Unk34 {
        Unk34() : m_iUnused0(0), m_iUnused4(0) {}

        TINT m_iUnused0;
        TINT m_iUnused4;
    };

    ASandBreath(ASandMonster *a_pOwner);
    virtual ~ASandBreath();

    void Start(); // its start
    void BeginBreathing(); // the start is over
    void Stop(); // stops it at once
    void Update(TFLOAT a_fDeltaTime);
    // Holds the players that are near a_rcPosition.
    void CatchPlayers(const TVector4 &a_rcPosition, TFLOAT a_fRadius);
    // The one of what it holds to attack from a_rcPosition, or TNULL.
    APlayerEntity *GetClosestVictim(const TVector4 &a_rcPosition);
    // Whether it holds a player.
    TBOOL HasVictim();
    TBOOL IsEffectPlaying();
    TBOOL IsVictim(APlayerEntity *a_pPlayer);
    void UpdateVictims(TFLOAT a_fDeltaTime);
    void Release(Victim &a_rVictim);
    Victim *GetFreeVictim();
    TBOOL IsActive();

    ASandMonster *m_pOwner;         // 0xC
    TVector4 m_vPosition;           // 0x10
    TVector4 m_vUnused20;              // 0x20
    TINT m_eState;                  // 0x30
    Unk34 m_oUnused34;                 // 0x34
    Victim m_aVictims[MAX_VICTIMS]; // 0x40
    AAttackMessage m_oCatch;        // 0xA40
    AAttackMessage m_oRelease;      // 0xA90
    // 0xAE0: vtable
};

#endif
