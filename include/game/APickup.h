#ifndef GAME_APICKUP_H
#define GAME_APICKUP_H

#include "game/ABaseEntity.h"
#include "game/AShadow.h"
#include "game/ATriggerUtil.h"
#include "game/TUnk7F0CFlags.h"

class APlayerEntity;
class AEntityParams;

// Something the players can pick up (OpenToshi's; 0x130 bytes): a model, a
// shadow and a box; it flies to a player that comes near. Code in
// game/Unk7F139C48.cpp.
class APickup : public ABaseEntity, public ATriggerUtil {
    TDECLARE_CLASS();

public:
    enum PICKUPSTATE {
        PICKUPSTATE_Idle,
        PICKUPSTATE_Collected,
        PICKUPSTATE_Dropping,
        PICKUPSTATE_Fading,
        PICKUPSTATE_Respawning
    };

    // m_uiPickupFlags
    enum {
        PICKUPFLAG_Disabled = 0x1,
        PICKUPFLAG_CollectFar = 0x2, // collected when it is far away
        PICKUPFLAG_NoEffect = 0x8,
        PICKUPFLAG_NoMesh = 0x10
    };

    // Nothing uses a_iUnused (APickupSolid gives 0).
    APickup(TINT a_iPickupType, TBOOL a_bShadow, TINT a_iUnused);
    virtual ~APickup();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLODChanging(TINT a_iLOD);
    virtual void Create();
    virtual void PostCreate();
    virtual void OnDataLoad();
    virtual void ProcessParams(AEntityParams *a_pParams);
    virtual void SetVisible(TBOOL a_bVisible);
    virtual void SetPosition(const TVector4 &a_rcPosition);
    virtual AEntityModelComponent *GetModelComponent();
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual ACollisionObject *GetCollisionObject();
    virtual void SetBBox(TVector4 a_vHalfSize);
    virtual TVector4 GetBasePosition();

    virtual void OnCollected();
    // How much of something it is.
    virtual TINT GetAmount() = 0;
    virtual void Drop(ABaseEntity *a_pDropper, const TVector4 &a_rcVelocity);
    virtual void OnDropFinished();
    virtual void Show();
    virtual void Hide();
    virtual void SetDisabled(TBOOL a_bDisabled);
    virtual const TCHAR *GetModelName();
    virtual void UpdateDrop(TFLOAT a_fDeltaTime);
    // The player it flies to.
    virtual APlayerEntity *FindPlayer(TFLOAT a_fRangeSq);

    // What a player gets.
    struct CollectData {
        // With a destructor it is in memory from its declaration on (the order
        // of Collect's stack).
        ~CollectData() {}
        void Set(TINT a_iPickupType, TINT a_iAmount)
        {
            m_iPickupType = a_iPickupType;
            m_iAmount = a_iAmount;
        }

        TINT m_iPickupType; // 0x0
        TINT m_iAmount;     // 0x4
    };

    // Whether it hasn't been picked up.
    TBOOL IsThere() const TSTRIPPED;
    void DeleteCollision();
    void LoadModel();
    void InitCollision();
    void Render();
    void UpdateRespawn(TFLOAT a_fDeltaTime);
    // Looks for a player, or flies to it.
    void UpdateMagnet(TFLOAT a_fDeltaTime);
    // It has reached the player.
    void ReachPlayer();
    // Hides it, and waits to respawn or removes it.
    void Despawn();
    void Collect(ABaseEntity *a_pCollector);
    void CreateCollision();
    // It fell into a death zone.
    void Splash();
    void SetPickupType(TINT a_iPickupType, TBOOL a_bLoadModel);

    static TFLOAT ms_fRangeSq __asm__("lbl_801355A8");
    static TINT ms_iNextRotationIndex __asm__("lbl_801355AC");

    TVector4 m_vVelocity;          // 0xA0
    TVector4 m_vSpawnPosition;     // 0xB0
    TFLOAT m_fRespawnTime;         // 0xC0: -1 if it doesn't
    TFLOAT m_fRespawnTimer;        // 0xC4
    TFLOAT m_fAlpha;               // 0xC8
    TINT m_iSound;                 // 0xCC: a playing sound
    APlayerEntity *m_pPlayer;      // 0xD0: the one it flies to
    ABaseEntity *m_pIgnoredEntity; // 0xD4: what dropped it
    ACollisionObject *m_pCollision;    // 0xD8
    TFLOAT m_fSpeed;               // 0xDC
    TFLOAT m_fSearchTimer;         // 0xE0: until it looks for a player again
    TINT m_iModel;                 // 0xE4: of AInstanceRenderer
    TFLOAT m_fDelay;               // 0xE8: until it can look for a player
    TUINT8 m_uiPickupType;         // 0xEC
    TUINT8 m_uiPlayer;             // 0xED: the index of m_pPlayer
    TUINT8 m_uiPickupState;        // 0xEE: PICKUPSTATE
    TUINT8 m_uiRotationIndex;      // 0xEF
    TUINT8 m_uiPickupFlags;        // 0xF0
    TUINT8 m_aUnkF1[0xF];
    AShadow m_oShadow;        // 0x100
};

inline TBOOL APickup::IsThere() const
{
    TBOOL bThere = TFALSE;
    if (m_uiPickupState != PICKUPSTATE_Respawning && m_uiPickupState != PICKUPSTATE_Collected)
        bThere = TTRUE;
    return bThere;
}

#endif
