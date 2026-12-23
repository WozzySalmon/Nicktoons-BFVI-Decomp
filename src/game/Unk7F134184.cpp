// Unit 0x7F134184-0x7F1344F4: APropMusic, which starts a piece of music when a player reaches it.
#include <new>
#include "toshi/TObject.h"
#include "game/AInvisibleEntity.h"
#include "game/APlayerEntity.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F0CFlags.h"
#include "game/TUnk801350BC.h"

class APropMusic : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropMusic();
    virtual ~APropMusic();

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);

    TINT Unk7F1343A0(ABaseEntity *a_pEntity);

    TINT m_iMusicID;     // 0xA0
    TBOOL m_bTriggered;  // 0xA4
    TBOOL m_bTriggerOnce; // 0xA8
    TUINT8 m_aUnkAC[0x4];
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

class TUnk7F014BB4 {
public:
    TINT Unk7F014E1C(TINT a_iIndex);
};

extern TUnk801350BC *lbl_801350BC __asm__("lbl_801350BC");

TUnk7F014BB4 *fn_7F016020() __asm__("fn_7F016020");
TINT fn_7F0158A8(const TCHAR *a_szName) __asm__("fn_7F0158A8");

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
    m_pUnk70->m_uFlags |= 0x4000;
}

APropMusic::~APropMusic() {}

void APropMusic::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    AInvisibleEntity::Unk7F0C23A4(a_pProperties);
    const TCHAR *szMusic;
    a_pProperties->Unk7F0C910C(&szMusic, "MusicID");
    a_pProperties->Unk7F0C8EF8(&m_bTriggerOnce, "TriggerOnce");
    TUnk7F014BB4 *pUnk = fn_7F016020();
    m_iMusicID = fn_7F0158A8(szMusic);
    pUnk->Unk7F014E1C(m_iMusicID);
}

void APropMusic::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (m_bTriggered == TTRUE && m_bTriggerOnce == TTRUE)
        return;
    if ((a_rPacket.m_iUnk0 == 3 && Unk7F1343A0(a_pEntity) == TTRUE) || a_rPacket.m_iUnk0 == 1) {
        TUnk801350BC *pMusic = lbl_801350BC;
        if (!pMusic->Unk7F0127EC(m_iMusicID))
            pMusic->Unk7F011FA0(m_iMusicID, 1.0f, 30.0f);
        m_bTriggered = TTRUE;
    }
}

// The number of the player a_pEntity is, or 0.
TINT APropMusic::Unk7F1343A0(ABaseEntity *a_pEntity)
{
    TINT iPlayer = 0;
    TObject *pObject = (TObject *)a_pEntity;
    if (pObject->IsA(&APlayerEntity::ms_oClass) == TTRUE)
        iPlayer = ((APlayerEntity *)pObject)->m_iUnk120;
    return iPlayer;
}

TFLOAT APropMusic::UnkStripped() { return -1.0f; }
