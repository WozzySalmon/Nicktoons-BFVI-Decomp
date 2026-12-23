// Unit 0x7F140ACC-0x7F140DF0: APickupSamPowerSuit, Sam's power suit.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/APickupSolid.h"
#include "game/APlayerEntity.h"
#include "game/APickupData.h"

// The type's data (APickup::GetTypeData).
struct TPickupData {
    TINT m_iUnk00;
    const TCHAR *m_szModel;
    TINT m_iUnk08;
    TFLOAT m_fUnk0C;
    TINT m_iUnk10;
    TINT m_iUnk14;
};

extern APickupData *lbl_801355B4 __asm__("lbl_801355B4");

class APickupSamPowerSuit : public APickupSolid {
    TDECLARE_CLASS();

public:
    APickupSamPowerSuit();

    virtual APlayerEntity *FindPlayer(TFLOAT a_fRange);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
    virtual TINT GetAmount() { return ((TPickupData *)GetTypeData())->m_iUnk08; }
    virtual TFLOAT Unk7F140394() { return lbl_801355B4->m_pData->m_fUnk94; }
    virtual const TCHAR *GetModelName() { return ((TPickupData *)GetTypeData())->m_szModel; }
    virtual TFLOAT GetDyingTime() { return ((TPickupData *)GetTypeData())->m_fUnk0C; }
    virtual TINT GetNumFlashes() { return ((TPickupData *)GetTypeData())->m_iUnk10; }
};

class TUnk8013558C {
public:
    void Unk7F10E480(APlayerEntity **a_ppOut) __asm__("Unk7F10E480__12TUnk8013558CPP13APlayerEntity");
};

extern TUnk8013558C *lbl_8013558C __asm__("lbl_8013558C");

TClass *APickupSamPowerSuit::GetClass() const { return &ms_oClass; }
TObject *APickupSamPowerSuit::CreateTObject() { return (TObject *)(ABaseEntity *)new APickupSamPowerSuit(); }
TObject *APickupSamPowerSuit::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)(ABaseEntity *)new (a_pPtr) APickupSamPowerSuit(); }
void APickupSamPowerSuit::InitialiseClass() {}
void APickupSamPowerSuit::DeinitialiseClass() {}
TClass APickupSamPowerSuit::ms_oClass("APickupSamPowerSuit", &APickupSolid::ms_oClass, APickupSamPowerSuit::CreateTObject, APickupSamPowerSuit::CreateTObjectInPlace,
                       APickupSamPowerSuit::InitialiseClass, APickupSamPowerSuit::DeinitialiseClass, 0x10000,
                       sizeof(APickupSamPowerSuit), 16);

APickupSamPowerSuit::APickupSamPowerSuit()
    : APickupSolid(19, 0, 0.0f)
{
    m_iSound = 8;
}

APlayerEntity *APickupSamPowerSuit::FindPlayer(TFLOAT a_fRange)
{
    TFLOAT fRangeSq = a_fRange * a_fRange;
    APlayerEntity *apPlayers[4];
    lbl_8013558C->Unk7F10E480(apPlayers);
    for (TINT i = 0; i < 4; i++) {
        if (apPlayers[i] && apPlayers[i]->GetCharacter() == 4 && apPlayers[i]->m_iUnk120 != 0 && !apPlayers[i]->IsTrapped()) {
            if (TVector4::DistanceSq(m_oMatrix.GetTranslation(), apPlayers[i]->m_oMatrix.GetTranslation()) <= fRangeSq)
                return apPlayers[i];
        }
    }
    return TNULL;
}

TFLOAT APickupSamPowerSuit::UnkStripped() { return -1.0f; }
