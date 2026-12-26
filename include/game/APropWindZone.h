#ifndef GAME_APROPWINDZONE_H
#define GAME_APROPWINDZONE_H

#include "game/AInvisibleEntity.h"
#include "game/ATriggerUtil.h"
#include "toshi/T2DList.h"

class APlayerEntity;

// The data of the APropWindZone.
struct APropWindZoneData {
    const TCHAR *m_szName; // 0x0: the type's name, like "APropWindZone"; not read
    TFLOAT m_fAcceleration1; // 0x04
    TFLOAT m_fMaxSpeed1;     // 0x08
    TFLOAT m_fAcceleration0; // 0x0C
    TFLOAT m_fMaxSpeed0;     // 0x10
};

// A box with wind that blows the players along (0xD0 bytes); it can go on and
// off by itself. Code in game/APropWindZone.cpp.
class APropWindZone : public AInvisibleEntity, public ATriggerUtil {
    TDECLARE_CLASS();

public:
    enum { NUM_VICTIMS = 4 };

    // A player in the wind (0x30 bytes).
    class Victim : public T2DList<Victim>::Node {
    public:
        Victim() {}
        // Empty, but it makes DeleteAll test each for TNULL.
        ~Victim() {}

        TBOOL m_bTouched;         // 0x08: it still touches the box
        TVector4 m_vWind;         // 0x10: how fast the wind moves it now
        TFLOAT m_fLastSpeedY;     // 0x20
        APlayerEntity *m_pPlayer; // 0x24
    };

    // What it tells a player with packet 26.
    struct Wind {
        TBOOL m_bAtEnd; // the player is near the end of the box
        TINT m_aiUnused4[3]; // not set
    };

    APropWindZone();
    virtual ~APropWindZone();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void SetPosition(const TVector4 &a_rcPosition);
    virtual void SetMatrix(const TMatrix44 &a_rcMatrix);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual TVector4 GetReactionForce(void *a_pUnused, ABaseEntity *a_pEntity);
    virtual TVector4 GetBasePosition();

    static void InitialiseStatic();
    static void AddFreeVictims() TSTRIPPED;
    static void DeinitialiseStatic();
    void SetWindOn(TBOOL a_bOn);
    // The kind of wind for a player, and how it blows.
    TINT GetWindType(APlayerEntity *a_pPlayer);
    TFLOAT GetAcceleration(TINT a_iType);
    TFLOAT GetMaxSpeed(TINT a_iType);

    APropWindZoneData *GetData() const TSTRIPPED;

    static T2DList<Victim> ms_oFreeVictims;

    TINT m_iType;               // 0xB0
    TBOOL m_bWindOn;            // 0xB4
    TBOOL m_bBlowing;           // 0xB8
    TFLOAT m_fTimer;            // 0xBC: until it changes that
    TFLOAT m_fOnDuration;       // 0xC0: 0 or less: it always blows
    TFLOAT m_fOffDuration;      // 0xC4
    T2DList<Victim> m_oVictims; // 0xC8
};

inline APropWindZoneData *APropWindZone::GetData() const { return (APropWindZoneData *)GetTypeData(); }

#endif
