#ifndef GAME_APROPCATAPULT_H
#define GAME_APROPCATAPULT_H

#include "toshi/TMatrix44.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"
#include "game/AProp.h"
#include "game/AFXCompositionInstance.h"
#include "toshi/T2GUIRectangle.h"

class AModelInstance;

// The defaults of a catapult's properties (AVisibleEntity::m_pUnk78's data).
struct APropCatapultData {
    const TCHAR *m_szName; // 0x0: the type's name, like "APropCatapult"; not read
    TFLOAT m_fHorizontalRange; // 0x4
    TINT m_iUnused08;          // 0x8: 5
    TFLOAT m_fHorizontalSpeed; // 0xC
    TFLOAT m_fUnused10;        // 0x10: 45; an older vertical range by its place
    TFLOAT m_fVerticalSpeed;   // 0x14
    TFLOAT m_afUnused18[6];    // 0x18: 5, 15, 25, 20, 22.5, 25
    TFLOAT m_fGravity;         // 0x30
    TFLOAT m_fCollisionRadius; // 0x34
    TFLOAT m_fReloadSpeed;     // 0x38
    TFLOAT m_fUnused3C;        // 0x3C: 2
    TFLOAT m_fUnused40;        // 0x40: 0
    TFLOAT m_fVerticalRangeMax; // 0x44
    TFLOAT m_fVerticalRangeMin; // 0x48
    TFLOAT m_fFireSpeed;       // 0x4C
};

inline APropCatapultData *CatapultData(const AVisibleEntity *a_pCatapult) { return (APropCatapultData *)a_pCatapult->m_pTypeData->m_pMain; }

class AUsePrompt;

// A catapult a player can climb into, aim and fire (0x370 bytes). Code in
// game/APropCatapult.cpp.
class APropCatapult : public AProp {
    TDECLARE_CLASS();

public:
    // UseData::m_eType
    enum {
        USE_Fire = 0,
        USE_Enter = 5,
        USE_Leave = 6
    };

    enum {
        NUM_AMMO = 3 // the ones it shows
    };

    enum STATE {
        STATE_Free,
        STATE_Loaded, // a player is in it
        STATE_Fire = 3
    };

    // The data of packet 20, between it and the player in it.
    struct UseData {
        UseData(TINT a_eType) : m_eType(a_eType) {}

        TINT m_eType; // USE_Fire: fire, or it fired
    };

    APropCatapult();
    virtual ~APropCatapult();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pParams);
    virtual void SetVisible(TBOOL a_bVisible);
    virtual void SetPosition(const TVector4 &a_rcPosition);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual TVector4 GetReactionForce(void *a_pUnused, ABaseEntity *a_pEntity);
    virtual void PreRenderUpdate();
    virtual TBOOL IsInteractable() { return TTRUE; }
    // Throws the player out.
    virtual void Release();
    virtual TFLOAT GetHorizontalRange() { return CatapultData(this)->m_fHorizontalRange; }
    virtual TFLOAT GetHorizontalSpeed() { return CatapultData(this)->m_fHorizontalSpeed; }
    virtual TFLOAT GetVerticalSpeed() { return CatapultData(this)->m_fVerticalSpeed; }
    virtual TFLOAT GetVerticalRangeMin() { return CatapultData(this)->m_fVerticalRangeMin; }
    virtual TFLOAT GetVerticalRangeMax() { return CatapultData(this)->m_fVerticalRangeMax; }
    virtual TFLOAT GetFireSpeed() { return CatapultData(this)->m_fFireSpeed; }
    virtual TFLOAT GetGravity() { return CatapultData(this)->m_fGravity; }
    virtual TFLOAT GetCollisionRadius() { return CatapultData(this)->m_fCollisionRadius; }
    virtual TFLOAT GetReloadSpeed() { return CatapultData(this)->m_fReloadSpeed; }
    virtual const TCHAR *GetAmmoModel() { return "ALL_coconuke.trb"; } // its string is in every file with this class
    virtual void UpdateAmmo(TFLOAT a_fDeltaTime);
    virtual void Fire();
    virtual void InitAmmo();

private:
    void UpdateAim(TFLOAT a_fDeltaTime);
    void MoveUser();
    void Explode();
    void PlayExplosion();
    // The next one of the ammunition.
    void NextAmmo();
    // Puts the crosshair where the shot would land.
    void UpdateCrosshair(TFLOAT a_fDeltaTime);
    // The button over it.
    void ShowIcon(TBOOL a_bShow);

public:
    TMatrix44 m_oStartMatrix;       // 0x140
    TFLOAT m_fHorizontalRange;      // 0x180
    TFLOAT m_fHorizontalSpeed;      // 0x184
    TFLOAT m_fVerticalSpeed;        // 0x188
    TFLOAT m_fVerticalRangeMin;     // 0x18C
    TFLOAT m_fVerticalRangeMax;     // 0x190
    TFLOAT m_fGravity;              // 0x194
    TFLOAT m_fCollisionRadius;      // 0x198
    TINT m_iPlayerNode;             // 0x19C
    TINT m_iCoconukeNode;           // 0x1A0
    AModelInstance *m_pBaseModel;   // 0x1A4
    AModelInstance *m_pAmmoModel;   // 0x1A8: the one in the catapult
    AModelInstance *m_apModels[NUM_AMMO]; // 0x1AC: the ones beside it
    TINT m_aiNodes[NUM_AMMO];       // 0x1B8
    TBOOL m_bDestroyable;           // 0x1C4: by an enemy
    TBOOL m_bHasExplosion;          // 0x1C8
    AFXCompositionInstance m_oExplosionFX; // 0x1D0
    ABaseEntity *m_pUser;           // 0x2A0: the player in it
    TBOOL m_bHasAmmo;               // 0x2A4
    TBOOL m_bOwnNodes;              // 0x2A8: the nodes are its own model's, not the base's
    TUINT8 m_aUnk2AC[0x4];
    TFLOAT m_fNoUseTime;            // 0x2B0: until it can be used again
    TVector2 m_vStick;              // 0x2B4: the player's, x turns it and y tilts it
    TFLOAT m_fHorizontalAngle;      // 0x2BC
    TFLOAT m_fVerticalAngle;        // 0x2C0
    TFLOAT m_fFireSpeed;            // 0x2C4
    TFLOAT m_fReload;               // 0x2C8: from 1 to 0 while the ammunition moves up
    TFLOAT m_fReloadSpeed;          // 0x2CC
    TVector4 m_vUserStart;          // 0x2D0: where the player was before
    TVector4 m_vTarget;             // 0x2E0
    T2GUIRectangle m_oCrosshair;      // 0x2F0
    TINT m_iCrosshair;              // 0x368: 1 or 2, for two players
    AUsePrompt *m_pIcon;          // 0x36C
};

#endif
