// Unit 0x7F139820-0x7F139C48: APropPlayerTeleport, which moves both players to two marked places.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/APlayerEntity.h"
#include "game/APropTrigger.h"
#include "game/TUnk7F069E78.h"

class APropPlayerTeleport : public APropTrigger {
    TDECLARE_CLASS();

public:
    APropPlayerTeleport();
    virtual ~APropPlayerTeleport();

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual TINT Unk7F129278(void *a_pObject);
    virtual void Unk7F128DD8();

    TVector4 m_avDestinations[2]; // 0x130
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

// A path in the level's data: points with the numbers of the next ones.
struct TUnk80135554Node {
    TUINT8 m_aUnk00[0x30];
    TVector4 m_vUnk30; // 0x30: its position
};

struct TUnk80135554Point {
    TUINT32 m_uiFlags;
    TUINT8 m_aUnk04[0x4];
    TUnk80135554Node *m_pUnk08;
    TUINT8 m_aUnk0C[0x4];
    TINT16 *m_pUnk10;
};

struct TUnk80135554Path {
    // The first marked point, or the first one.
    TINT FindStart() const
    {
        for (TINT i = 0; i < m_iCount; i++) {
            if (m_pPoints[i].m_uiFlags & 2)
                return i;
        }
        return 0;
    }

    TUnk80135554Point &GetPoint(TINT a_iIndex) const { return m_pPoints[a_iIndex]; }

    TINT m_iCount;
    TUnk80135554Point *m_pPoints;
};

struct TUnk80135554Data {
    TUINT8 m_aUnk00[0x4];
    TUnk80135554Path *m_pUnk04;
};

struct TUnk80135554 {
    TUINT8 m_aUnk00[0x8];
    TUnk80135554Data *m_pUnk08;
};

struct TUnk7F10E2B8Slot {
    TUINT8 m_aUnk00[0x10];
    APlayerEntity *m_pPlayer; // 0x10
};

class TUnk8013558C {
public:
    TUnk7F10E2B8Slot *Unk7F10E2B8(TINT a_iIndex) __asm__("fn_7F10E2B8");
};

extern TUnk80135554 *lbl_80135554 __asm__("lbl_80135554");
extern TUnk8013558C *lbl_8013558C __asm__("lbl_8013558C");

void fn_7F0C08B0(void *a_pUnk) __asm__("fn_7F0C08B0");

TClass *APropPlayerTeleport::GetClass() const { return &ms_oClass; }
TObject *APropPlayerTeleport::CreateTObject() { return (TObject *)new APropPlayerTeleport(); }
TObject *APropPlayerTeleport::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropPlayerTeleport(); }
void APropPlayerTeleport::InitialiseClass() {}
void APropPlayerTeleport::DeinitialiseClass() {}
TClass APropPlayerTeleport::ms_oClass("APropPlayerTeleport", &APropTrigger::ms_oClass, APropPlayerTeleport::CreateTObject, APropPlayerTeleport::CreateTObjectInPlace,
                       APropPlayerTeleport::InitialiseClass, APropPlayerTeleport::DeinitialiseClass, 0x10000,
                       sizeof(APropPlayerTeleport), 16);

APropPlayerTeleport::APropPlayerTeleport() {}

APropPlayerTeleport::~APropPlayerTeleport() {}

// The first marked point of the path is one place, the point after it the other.
void APropPlayerTeleport::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    APropTrigger::Unk7F0C23A4(a_pProperties);

    TUnk80135554Path &rPath = lbl_80135554->m_pUnk08->m_pUnk04[a_pProperties->m_pPairs[0].m_iUnk0];
    TUnk80135554Point &rPoint = rPath.GetPoint(rPath.FindStart());
    TUnk80135554Point &rNext = rPath.GetPoint(rPoint.m_pUnk10[0]);
    m_avDestinations[0] = rPoint.m_pUnk08->m_vUnk30;
    m_avDestinations[1] = rNext.m_pUnk08->m_vUnk30;
}

void APropPlayerTeleport::Unk7F128DD8()
{
    APropTrigger::Unk7F128DD8();
    TUnk7F10E2B8Slot *pSlot1 = lbl_8013558C->Unk7F10E2B8(0);
    TUnk7F10E2B8Slot *pSlot2 = lbl_8013558C->Unk7F10E2B8(1);
    if (pSlot1) {
        APlayerEntity *pPlayer = pSlot1->m_pPlayer;
        if (pPlayer) {
            pPlayer->Unk12(m_avDestinations[0]);
            fn_7F0C08B0(pPlayer->Unk40());
        }
    }
    if (pSlot2) {
        APlayerEntity *pPlayer = pSlot2->m_pPlayer;
        if (pPlayer) {
            pPlayer->Unk12(m_avDestinations[1]);
            fn_7F0C08B0(pPlayer->Unk40());
        }
    }
}

TINT APropPlayerTeleport::Unk7F129278(void *a_pObject)
{
    APlayerEntity *pPlayer = (APlayerEntity *)a_pObject;
    if (pPlayer && (pPlayer->m_pUnk70->m_uFlags & 0x10) && pPlayer->m_iUnk120 != 0)
        return TTRUE;
    return APropTrigger::Unk7F129278(a_pObject);
}

TFLOAT APropPlayerTeleport::UnkStripped() { return -1.0f; }
