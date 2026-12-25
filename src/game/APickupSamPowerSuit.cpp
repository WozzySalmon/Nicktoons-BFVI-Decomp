// Unit 0x7F140ACC-0x7F140DF0: APickupSamPowerSuit, Sam's power suit.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/APickupSamPowerSuit.h"
#include "game/APlayerEntity.h"
#include "game/APickupData.h"
#include "game/APlayerManager.h"
#include "game/APickupTypeData.h"
#include "game/APickupTypes.h"


inline TINT APickupSamPowerSuit::GetAmount() { return ((APickupTypeData *)GetTypeData())->m_iAmount; }
inline TFLOAT APickupSamPowerSuit::GetFactor() { return APickupData::ms_pSingleton->m_pData->m_fDamageFactor; }
inline const TCHAR *APickupSamPowerSuit::GetModelName() { return ((APickupTypeData *)GetTypeData())->m_szModel; }
inline TFLOAT APickupSamPowerSuit::GetDyingTime() { return ((APickupTypeData *)GetTypeData())->m_fDyingTime; }
inline TINT APickupSamPowerSuit::GetNumFlashes() { return ((APickupTypeData *)GetTypeData())->m_iNumFlashes; }

TClass *APickupSamPowerSuit::GetClass() const { return &ms_oClass; }
TObject *APickupSamPowerSuit::CreateTObject() { return (TObject *)(ABaseEntity *)new APickupSamPowerSuit(); }
TObject *APickupSamPowerSuit::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)(ABaseEntity *)new (a_pPtr) APickupSamPowerSuit(); }
void APickupSamPowerSuit::InitialiseClass() {}
void APickupSamPowerSuit::DeinitialiseClass() {}
TClass APickupSamPowerSuit::ms_oClass("APickupSamPowerSuit", &APickupSolid::ms_oClass, APickupSamPowerSuit::CreateTObject, APickupSamPowerSuit::CreateTObjectInPlace,
                       APickupSamPowerSuit::InitialiseClass, APickupSamPowerSuit::DeinitialiseClass, 0x10000,
                       sizeof(APickupSamPowerSuit), 16);

APickupSamPowerSuit::APickupSamPowerSuit()
    : APickupSolid(PICKUPTYPE_SamPowerSuit, 0, 0.0f)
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
