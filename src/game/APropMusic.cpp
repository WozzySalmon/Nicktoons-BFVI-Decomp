// Unit 0x7F134184-0x7F1344F4: APropMusic, which starts a piece of music when a player reaches it.
#include <new>
#include "toshi/TObject.h"
#include "game/AInvisibleEntity.h"
#include "game/APlayerEntity.h"
#include "game/AEntityParams.h"
#include "game/AEntityFlags.h"
#include "game/AMusicManager.h"
#include "game/ASoundManager.h"

class APropMusic : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropMusic();
    virtual ~APropMusic();

    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);

    TINT GetPlayerNumber(ABaseEntity *a_pEntity);

    TINT m_iMusicID;     // 0xA0
    TBOOL m_bTriggered;  // 0xA4
    TBOOL m_bTriggerOnce; // 0xA8
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};


ASoundData *GetSoundData() __asm__("GetSoundData__Fv");
TINT FindSound(const TCHAR *a_szName) __asm__("FindSound__FPCc");

TClass *APropMusic::GetClass() const { return &ms_oClass; }
TObject *APropMusic::CreateTObject() { return (TObject *)new APropMusic(); }
TObject *APropMusic::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropMusic(); }
void APropMusic::InitialiseClass() {}
void APropMusic::DeinitialiseClass() {}
TClass APropMusic::ms_oClass("APropMusic", &AInvisibleEntity::ms_oClass, APropMusic::CreateTObject, APropMusic::CreateTObjectInPlace,
                       APropMusic::InitialiseClass, APropMusic::DeinitialiseClass, 0x10000,
                       sizeof(APropMusic), 16);

APropMusic::APropMusic()
    : m_iMusicID(-1), m_bTriggered(TFALSE)
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Asleep;
}

APropMusic::~APropMusic() {}

void APropMusic::ProcessParams(AEntityParams *a_pProperties)
{
    AInvisibleEntity::ProcessParams(a_pProperties);
    const TCHAR *szMusic;
    a_pProperties->GetValue(&szMusic, "MusicID");
    a_pProperties->GetBoolValue(&m_bTriggerOnce, "TriggerOnce");
    ASoundData *pSounds = GetSoundData();
    m_iMusicID = FindSound(szMusic);
    pSounds->GetCategory(m_iMusicID);
}

void APropMusic::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (m_bTriggered == TTRUE && m_bTriggerOnce == TTRUE)
        return;
    if ((a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_Touched && GetPlayerNumber(a_pEntity) == TTRUE) || a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_Trigger) {
        AMusicManager *pMusic = AMusicManager::ms_pSingleton;
        if (!pMusic->IsTrackPlaying(m_iMusicID))
            pMusic->QueuePlay(m_iMusicID, 1.0f, 30.0f);
        m_bTriggered = TTRUE;
    }
}

// The number of the player a_pEntity is, or 0.
TINT APropMusic::GetPlayerNumber(ABaseEntity *a_pEntity)
{
    TINT iPlayer = 0;
    TObject *pObject = (TObject *)a_pEntity;
    if (pObject->IsA(&APlayerEntity::ms_oClass) == TTRUE)
        iPlayer = ((APlayerEntity *)pObject)->m_bHuman;
    return iPlayer;
}

TFLOAT APropMusic::UnkStripped() { return -1.0f; }
