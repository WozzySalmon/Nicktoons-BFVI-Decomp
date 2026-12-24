// Unit 0x7F140ACC-0x7F140DF0: APickupSamPowerSuit, Sam's power suit.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/APickupSamPowerSuit.h"
#include "game/APlayerEntity.h"
#include "game/APickupData.h"
#include "game/APlayerManager.h"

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

inline TINT APickupSamPowerSuit::GetAmount() { return ((TPickupData *)GetTypeData())->m_iUnk08; }
inline TFLOAT APickupSamPowerSuit::GetFactor() { return lbl_801355B4->m_pData->m_fDamageFactor; }
inline const TCHAR *APickupSamPowerSuit::GetModelName() { return ((TPickupData *)GetTypeData())->m_szModel; }
inline TFLOAT APickupSamPowerSuit::GetDyingTime() { return ((TPickupData *)GetTypeData())->m_fUnk0C; }
inline TINT APickupSamPowerSuit::GetNumFlashes() { return ((TPickupData *)GetTypeData())->m_iUnk10; }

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
    APlayerEntity *apPlayers[4];
    APlayerManager::ms_pSingleton->GetCharacters(apPlayers);
    TFLOAT fRangeSq = a_fRange * a_fRange;
    for (TINT i = 0; i < 4; i++) {
        if (apPlayers[i] && apPlayers[i]->GetCharacter() == 4) {
            if (apPlayers[i]->m_bHuman != 0 && !apPlayers[i]->IsTrapped()) {
                if (TVector4::DistanceSq(m_oMatrix.GetTranslation(), apPlayers[i]->m_oMatrix.GetTranslation()) <= fRangeSq)
                    return apPlayers[i];
            }
        }
    }
    return TNULL;
}

TFLOAT APickupSamPowerSuit::UnkStripped() { return -1.0f; }
