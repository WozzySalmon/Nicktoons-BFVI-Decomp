#ifndef GAME_APICKUPPARROTFEATHER_H
#define GAME_APICKUPPARROTFEATHER_H

#include "game/APickupSolid.h"

// The type's data (APickup::GetTypeData) of both feathers.
struct TParrotFeatherData {
    const TCHAR *m_szName; // 0x0: the type's name, like "APickupParrotFeather"; not read
    const TCHAR *m_szModel;
    TINT m_iAmount;
    TFLOAT m_fDyingTime;
    TINT m_iNumFlashes;
    TFLOAT m_fLifeTime; // 0x14: how long a feather that landed stays
};

// A feather that sways down to the ground.
class APickupParrotFeather : public APickupSolid {
    TDECLARE_CLASS();

public:
    APickupParrotFeather();
    APickupParrotFeather(TINT a_iKind);

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Drop(ABaseEntity *a_pEntity, const TVector4 &a_rcVelocity);
    virtual void UpdateDrop(TFLOAT a_fDeltaTime);
    virtual void SetOrigin(const TVector4 &a_rcOrigin) { m_vOrigin = a_rcOrigin; }
    virtual TINT GetAmount() { return ((TParrotFeatherData *)GetTypeData())->m_iAmount; }
    virtual const TCHAR *GetModelName() { return ((TParrotFeatherData *)GetTypeData())->m_szModel; }
    virtual TFLOAT GetDyingTime() { return ((TParrotFeatherData *)GetTypeData())->m_fDyingTime; }
    virtual TINT GetNumFlashes() { return ((TParrotFeatherData *)GetTypeData())->m_iNumFlashes; }
    virtual TFLOAT GetLifeTime() { return ((TParrotFeatherData *)GetTypeData())->m_fLifeTime; }

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TFLOAT m_fUnused140;       // 0x140
    TVector4 m_vOrigin;     // 0x150: where it fell from
    TFLOAT m_fSwayX;        // 0x160
    TFLOAT m_fSwayZ;        // 0x164
    TFLOAT m_fSwayTime;     // 0x168: from 0 to 1 and back
    TBOOL m_bSwayBack;      // 0x16C
    TFLOAT m_fSwaySpeed;    // 0x170
    TFLOAT m_fTimeLeft;     // 0x174
};

#endif
