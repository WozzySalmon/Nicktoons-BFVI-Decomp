#ifndef GAME_APICKUP_H
#define GAME_APICKUP_H

#include "game/ABaseEntity.h"
#include "game/TUnk7F0CB7D4.h"
#include "game/TUnk7F0CFlags.h"

class APlayerEntity;
class AEntityParams;

// Something the players can pick up (0x130 bytes): an entity with the
// animation part TUnk7F0CB7D4 at 0x90. Its virtual functions have the names
// of the overrides that were found first.
class APickup : public ABaseEntity, public TUnk7F0CB7D4 {
    TDECLARE_CLASS();

public:
    virtual ~APickup();

    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F13A360");
    virtual void OnLODChanging(TINT a_iUnk) __asm__("fn_7F13A444");
    virtual void Create() __asm__("fn_7F13B1FC");
    virtual void PostCreate() __asm__("fn_7F13A044");
    virtual void OnDataLoad() __asm__("fn_7F13B2C8");
    virtual void ProcessParams(AEntityParams *a_pProperties) __asm__("fn_7F139FEC");
    virtual void SetVisible(TBOOL a_bValue) __asm__("fn_7F13B2E0");
    virtual void SetPosition(const TVector4 &a_rVec) __asm__("fn_7F13A9E8");
    virtual AEntityModelComponent *GetModelComponent() __asm__("fn_7F13B5D0");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F13B018");
    virtual TUnk7F082750 *GetCollisionObject() __asm__("fn_7F13B5B8");
    virtual void SetBBox(TVector4 a_oVec) __asm__("fn_7F13A208");
    virtual TVector4 GetBasePosition() __asm__("fn_7F13A2A0");

    virtual void Unk7F13C81C() __asm__("fn_7F13AA98");
    virtual TINT Unk7F13CAF8() = 0;
    virtual void Unk7F13C7E8(ABaseEntity *a_pEntity, const TVector4 &a_rcVelocity) __asm__("fn_7F13AD08");
    virtual void Unk7F13C850() __asm__("fn_7F13B5C0");
    virtual void Unk7F13C6D4() __asm__("fn_7F139F20");
    virtual void Unk7F139FBC() __asm__("fn_7F139FBC");
    virtual void Unk7F13B160() __asm__("fn_7F13B160");
    virtual TINT Unk7F13B5C4() __asm__("fn_7F13B5C4");
    virtual void Unk7F13AD5C(TFLOAT a_fDeltaTime) __asm__("fn_7F13AD5C");
    virtual APlayerEntity *Unk7F13A920(TFLOAT a_fRange) __asm__("fn_7F13A920");

    void Unk7F13A94C() __asm__("fn_7F13A94C");

    TBOOL IsFlag4() const
    {
        TBOOL bFlag = TTRUE;
        if (!(((TUnk7F0CFlags *)m_pFlags)->m_uFlags & 4))
            bFlag = TFALSE;
        return bFlag;
    }

    TUINT8 m_aUnkA0[0x28];
    TFLOAT m_fUnkC8;       // 0xC8
    TINT m_iUnkCC;         // 0xCC
    TUINT8 m_aUnkD0[0x4];
    ABaseEntity *m_pUnkD4; // 0xD4
    TUINT8 m_aUnkD8[0x14];
    TUINT8 m_uiType;       // 0xEC: what Unk7F13CB74 gives for "PickupType"
    TUINT8 m_uiPlayer;     // 0xED: the index of the player who picked it up
    TUINT8 m_uiState;      // 0xEE
    TUINT8 m_uiUnkEF;
    TUINT8 m_uiUnkF0;      // 0xF0: flags
    TUINT8 m_aUnkF1[0x3F];
};

#endif
