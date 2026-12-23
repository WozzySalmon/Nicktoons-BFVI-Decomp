// Unit 0x7F139820-0x7F139C48: APropPlayerTeleport, which moves both players to two marked places.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/APlayerEntity.h"
#include "game/APropTrigger.h"
#include "game/AEntityParams.h"
#include "game/TUnk80135554.h"
#include "game/TUnk8013558C.h"

class APropPlayerTeleport : public APropTrigger {
    TDECLARE_CLASS();

public:
    APropPlayerTeleport();
    virtual ~APropPlayerTeleport();

    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual TBOOL CanObjectTrigger(TObject *a_pObject);
    virtual void Trigger();

    TVector4 m_avDestinations[2]; // 0x130
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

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
void APropPlayerTeleport::ProcessParams(AEntityParams *a_pProperties)
{
    APropTrigger::ProcessParams(a_pProperties);

    TUnk80135554Path &rPath = lbl_80135554->m_pUnk08->m_pUnk04[a_pProperties->m_pPairs[0].m_iUnk0];
    TUnk80135554Point &rPoint = rPath.GetPoint(rPath.FindStart());
    TUnk80135554Point &rNext = rPath.GetPoint(rPoint.m_pNext[0].m_iPoint);
    m_avDestinations[0] = rPoint.m_pUnk08->m_vUnk30;
    m_avDestinations[1] = rNext.m_pUnk08->m_vUnk30;
}

void APropPlayerTeleport::Trigger()
{
    APropTrigger::Trigger();
    TUnk7F10E2B8Player *pSlot1 = lbl_8013558C->Unk7F10E2B8(0);
    TUnk7F10E2B8Player *pSlot2 = lbl_8013558C->Unk7F10E2B8(1);
    if (pSlot1) {
        APlayerEntity *pPlayer = pSlot1->m_pPlayer;
        if (pPlayer) {
            pPlayer->SetPosition(m_avDestinations[0]);
            fn_7F0C08B0(pPlayer->GetMotor());
        }
    }
    if (pSlot2) {
        APlayerEntity *pPlayer = pSlot2->m_pPlayer;
        if (pPlayer) {
            pPlayer->SetPosition(m_avDestinations[1]);
            fn_7F0C08B0(pPlayer->GetMotor());
        }
    }
}

TBOOL APropPlayerTeleport::CanObjectTrigger(TObject *a_pObject)
{
    APlayerEntity *pPlayer = (APlayerEntity *)a_pObject;
    if (pPlayer && (pPlayer->GetFlags() & 0x10) && pPlayer->m_iUnk120 != 0)
        return TTRUE;
    return APropTrigger::CanObjectTrigger(a_pObject);
}

TFLOAT APropPlayerTeleport::UnkStripped() { return -1.0f; }
