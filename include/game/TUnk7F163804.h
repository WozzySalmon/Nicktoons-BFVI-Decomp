#ifndef GAME_TUNK7F163804_H
#define GAME_TUNK7F163804_H

#include "game/AAttackMessage.h"
#include "game/AFXCompositionInstance.h"
#include "toshi/TNodeList.h"
#include "toshi/TVector4.h"

class ABaseEntity;
class APlayerEntity;
class ASandMonster;

// The sand that the sand monster breathes at the players in its second attack:
// the ones it hits are held in a pile of sand for a while (0xAF0 bytes). Code
// in game/Unk7F163754.cpp.
class TUnk7F163804 : public TNodeList<TUnk7F163804>::TNode {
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
        Unk34() : m_iUnk0(0), m_iUnk4(0) {}

        TINT m_iUnk0;
        TINT m_iUnk4;
    };

    TUnk7F163804(ASandMonster *a_pOwner);
    virtual ~TUnk7F163804();

    void Unk7F1639E0(); // its start
    void Unk7F1639F8(); // its end
    void Unk7F163B80(); // stops it at once
    void Unk7F163BA0(TFLOAT a_fDeltaTime);
    // Holds the players that are near a_rcPosition.
    void CatchPlayers(const TVector4 &a_rcPosition, TFLOAT a_fRadius);
    // The one of what it holds to attack from a_rcPosition, or TNULL.
    APlayerEntity *Unk7F164048(const TVector4 &a_rcPosition);
    // Whether it holds a player.
    TBOOL Unk7F1640E8();
    TBOOL IsEffectPlaying();
    TBOOL IsVictim(APlayerEntity *a_pPlayer);
    void UpdateVictims(TFLOAT a_fDeltaTime);
    void Release(Victim &a_rVictim);
    Victim *GetFreeVictim();
    TBOOL Unk7F164524();

    ASandMonster *m_pOwner;         // 0xC
    TVector4 m_vPosition;           // 0x10
    TVector4 m_vUnk20;              // 0x20
    TINT m_eState;                  // 0x30
    Unk34 m_oUnk34;                 // 0x34
    Victim m_aVictims[MAX_VICTIMS]; // 0x40
    AAttackMessage m_oCatch;        // 0xA40
    AAttackMessage m_oRelease;      // 0xA90
    // 0xAE0: vtable
};

#endif
