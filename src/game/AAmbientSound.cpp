// Unit 0x7F14584C-0x7F145D7C: AAmbientSound, a sound that is heard near its place.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/ABaseEntity.h"
#include "game/ACameraManager.h"
#include "game/AEntityFlags.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityParams.h"
#include "game/SoundFunctions.h"

class AAmbientSound : public ABaseEntity {
    TDECLARE_CLASS();

public:
    virtual ~AAmbientSound();
    AAmbientSound();

    virtual void Tick(TFLOAT a_fDelta);
    virtual void OnLODChanging(TINT a_iLOD);
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket);

    TINT m_iSoundID;
    TINT m_iHandle;
    TBOOL m_bOn;
};

TClass *AAmbientSound::GetClass() const { return &ms_oClass; }
TObject *AAmbientSound::CreateTObject() { return (TObject *)new AAmbientSound(); }
TObject *AAmbientSound::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAmbientSound(); }
void AAmbientSound::InitialiseClass() {}
void AAmbientSound::DeinitialiseClass() {}
TClass AAmbientSound::ms_oClass("AAmbientSound", &ABaseEntity::ms_oClass, AAmbientSound::CreateTObject, AAmbientSound::CreateTObjectInPlace,
                       AAmbientSound::InitialiseClass, AAmbientSound::DeinitialiseClass, 0x0,
                       sizeof(AAmbientSound), 16);

AAmbientSound::AAmbientSound()
    : m_iSoundID(-1), m_iHandle(-1), m_bOn(TTRUE)
{
    m_pFlags->m_uFlags |= 0x4000;
}

AAmbientSound::~AAmbientSound() {}

void AAmbientSound::PostCreate()
{
    SetBBox(TVector4(0.05f, 0.05f, 0.05f, 1.0f));
}

void AAmbientSound::ProcessParams(AEntityParams *a_pProperties)
{
    ABaseEntity::ProcessParams(a_pProperties);
    const TCHAR *szSoundID;
    a_pProperties->GetString(&szSoundID, "SoundID");
    m_iSoundID = FindSound(szSoundID);
    a_pProperties->GetBool(&m_bOn, "On");
}

void AAmbientSound::Tick(TFLOAT a_fDelta)
{
    static const TFLOAT s_fMaxDistanceSq = 2500.0f;

    ABaseEntity::Tick(a_fDelta);
    ACamera *pCamera = ACameraManager::ms_pSingleton->GetCurrentCamera();
    if (TVector4::DistanceSq(pCamera->m_oMatrix.m_mMatrix.GetTranslation(), GetPosition()) > s_fMaxDistanceSq) {
        StopSound(m_iHandle, 0.0f);
        m_iHandle = -1;
        m_pFlags->m_uFlags |= 0x4000;
        m_pFlags->m_uFlags &= ~0x100;
    }
}

void AAmbientSound::OnLODChanging(TINT a_iLOD)
{
    if (m_bOn != 0 && a_iLOD != 0x200 && m_iHandle < 0) {
        m_iHandle = PlaySoundAtPosition(m_iSoundID, GetPosition(), -1, -1.0f);
        if (m_iHandle >= 0) {
            m_pFlags->m_uFlags &= ~0x4000;
            m_pFlags->m_uFlags |= 0x100;
        }
    }
}

void AAmbientSound::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket)
{
    TINT iEvent = a_rPacket.m_iMessage;
    if (iEvent == 1) {
        if (m_bOn != 0 && m_iHandle >= 0) {
            StopSound(m_iHandle, 0.0f);
                m_iHandle = -1;
                m_pFlags->m_uFlags |= 0x4000;
                m_pFlags->m_uFlags &= ~0x100;
        } else if (m_bOn == 0 && (m_pFlags->m_uFlags & 0xE00) != 0x200) {
            m_iHandle = PlaySoundAtPosition(m_iSoundID, GetPosition(), -1, -1.0f);
            if (m_iHandle >= 0) {
                m_pFlags->m_uFlags &= ~0x4000;
                m_pFlags->m_uFlags |= 0x100;
            }
        }
        if (m_bOn != 0)
            m_bOn = TFALSE;
        else if (m_iHandle >= 0)
            m_bOn = TTRUE;
    } else if (iEvent == 0xB) {
        if (m_bOn != 0 && m_iHandle >= 0) {
            StopSound(m_iHandle, 0.0f);
            m_iHandle = -1;
            m_pFlags->m_uFlags |= 0x4000;
            m_pFlags->m_uFlags &= ~0x100;
            m_bOn = TFALSE;
        }
    }
}
