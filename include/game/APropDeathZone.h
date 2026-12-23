#ifndef GAME_APROPDEATHZONE_H
#define GAME_APROPDEATHZONE_H

#include "game/AInvisibleEntity.h"
#include "toshi/T2DList.h"

class AEntityParams;
class APlayerEntity;

// Where players fall to their death. Code in game/Unk7F11F360.cpp.
class APropDeathZone : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    enum {
        FLAG_HasRespawnPoint = 0x1,
        FLAG_Active = 0x2,
    };

    // A player that fell in (0x18 bytes).
    class Victim : public T2DList<Victim>::Node {
    public:
        enum {
            STATE_Waiting = 0,
            STATE_Respawned = 1,
        };

        // DeleteAll tests for TNULL only with a destructor.
        ~Victim() {}

        APlayerEntity *m_pPlayer; // 0x8
        TINT m_eState;            // 0xC
        TFLOAT m_fRespawnTime;    // 0x10: until the player is back
        TFLOAT m_fForgetTime;     // 0x14: until the player can fall in again
    };

    // Its type's data.
    struct Data {
        TINT m_iUnk0;
        TFLOAT m_fRespawnTime; // 0x4
        TFLOAT m_fForgetTime;  // 0x8
    };

    APropDeathZone() __asm__("fn_7F11F3D0");
    virtual ~APropDeathZone();

    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F11FA34");
    virtual void PostCreate() __asm__("fn_7F11F5AC");
    virtual void ProcessParams(AEntityParams *a_pProperties) __asm__("fn_7F11F4A0");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F11F6E8");

    // The two states of a victim.
    void UpdateWaiting(Victim *a_pVictim, TFLOAT a_fDeltaTime) __asm__("fn_7F11FB28");
    void UpdateRespawned(Victim *a_pVictim, TFLOAT a_fDeltaTime) __asm__("fn_7F11FE2C");
    void FreeVictims() __asm__("fn_7F11FE88");
    TBOOL IsZoneFlag(TUINT a_uiFlag) const TSTRIPPED;
    void SetActive(TBOOL a_bActive) TSTRIPPED;

    // Makes the first free victims, and frees them.
    static void CreateVictims() __asm__("fn_7F11FED8");
    static void DeleteVictims() __asm__("fn_7F11FF30");
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    static T2DList<Victim> ms_oFreeVictims __asm__("lbl_801362C4");

    T2DList<Victim> m_oVictims;                // 0xA0
    TVector4 m_vRespawnPoint;                  // 0xB0
    TUINT m_uiZoneFlags;                       // 0xC0
    const TCHAR *m_szLevelCompleteDependency;  // 0xC4
    const TCHAR *m_szLevelEndDependency;       // 0xC8
};

#endif
