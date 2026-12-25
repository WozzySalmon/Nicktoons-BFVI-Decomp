// Unit 0x7F14584C-0x7F145D7C: AAmbientSound.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/AEntityIOPacket.h"

class AEntityParams;

class TUnkCamera {
public:
    TUINT8 m_aUnk40[0x40];
    TVector4 m_vPosition;
};

extern void *g_pCameraManager __asm__("_t10TSingleton1Z14ACameraManager.ms_pSingleton");

TINT FindSound(void *a_pName) __asm__("FindSound__FPCc");
TINT PlaySoundAtPosition(TINT a_iSound, const TVector4 &a_rcPosition, TINT a_iUnk, TFLOAT a_fUnk) __asm__("PlaySoundAtPosition__FiRC8TVector4if");
void StopSound(TINT a_iSound, TFLOAT a_fUnk) __asm__("StopSound__Fif");
TUnkCamera *fn_7F029DBC(void *a_pManager) __asm__("GetCurrentCamera__14ACameraManager");
TFLOAT fn_7F1726F4(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2) __asm__("DistanceSq__8TVector4RC8TVector4T1");
TBOOL fn_7F0C91C0(void *a_pProperties, void **a_ppOut, const TCHAR *a_szName) __asm__("GetString__13AEntityParamsPPCcPCc");
TBOOL fn_7F0C90CC(void *a_pProperties, TBOOL &a_rbOut, const TCHAR *a_szName) __asm__("GetBool__13AEntityParamsPiPCc");

class ABaseEntity : public TObject {
    TDECLARE_CLASS();

public:
    ABaseEntity() __asm__("__11ABaseEntity");
    virtual ~ABaseEntity();

    virtual void Tick(TFLOAT a_fDelta) __asm__("Tick__11ABaseEntityf");
    virtual void OnLODChanging(TINT a_iLOD) __asm__("OnLODChanging__11ABaseEntityi");
    virtual void Create() __asm__("Create__11ABaseEntity");
    virtual void PostCreate() __asm__("PostCreate__11ABaseEntity");
    virtual void Destroy() __asm__("Destroy__11ABaseEntity");
    virtual void OnDataLoad() __asm__("OnDataLoad__11ABaseEntity");
    virtual void ProcessParams(AEntityParams *a_pProperties) __asm__("ProcessParams__11ABaseEntityP13AEntityParams");
    virtual TFLOAT GetAnimationSpeed() __asm__("GetAnimationSpeed__11ABaseEntity");
    virtual void SetVisible(TBOOL a_bOn) __asm__("SetVisible__11ABaseEntityi");
    virtual void SetPosition(const TVector4 &a_rcVec) __asm__("SetPosition__11ABaseEntityRC8TVector4");
    virtual void SetFacing(void *a_pOut) __asm__("SetFacing__11ABaseEntityRC8TVector4");
    virtual void SetMatrix(const void *a_pIn) __asm__("SetMatrix__11ABaseEntityRC9TMatrix44");
    virtual TINT GetModelComponent() __asm__("GetModelComponent__11ABaseEntity");
    virtual TINT GetPoseController() __asm__("GetPoseController__11ABaseEntity");
    virtual TINT GetPathfinding() __asm__("GetPathfinding__11ABaseEntity");
    virtual TINT GetStateComponent() __asm__("GetStateComponent__11ABaseEntity");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void GetReactionForce(void *a_pOut) __asm__("GetReactionForce__11ABaseEntityPvP11ABaseEntity");
    virtual void OnTouched() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void PreRenderUpdate() __asm__("PreRenderUpdate__11ABaseEntity");
    virtual TBOOL GetCollisionObject() __asm__("GetCollisionObject__11ABaseEntity");
    virtual TFLOAT GetStepUpHeight() __asm__("GetStepUpHeight__11ABaseEntity");
    virtual TBOOL HandleFallenThroughWorld() __asm__("HandleFallenThroughWorld__11ABaseEntity");
    virtual void SetBBox(const TVector4 &a_rcVec) __asm__("SetBBox__11ABaseEntityG8TVector4");
    virtual void GetBasePosition(void *a_pOut) __asm__("GetBasePosition__11ABaseEntity");
    virtual TINT fn_7F0C2990() __asm__("IsInteractable__11ABaseEntity");
    virtual TINT fn_7F0C2998() __asm__("GetInteractionPriority__11ABaseEntity");
    virtual void fn_7F0C29A0() __asm__("GetInteractionRadius__11ABaseEntity");
    virtual void fn_7F0C29AC() __asm__("IsTargetable__11ABaseEntity");
    virtual void fn_7F0C29B4() __asm__("GetTargettingPriority__11ABaseEntity");
    virtual TBOOL DoLevelEvent() __asm__("DoLevelEvent__11ABaseEntity");
    virtual TFLOAT OnLeaveState() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void OnEnterState() __asm__("OnEnterState__11ABaseEntityi");

    TUINT8 m_aUnk04[0x3c];
    TVector4 m_vPosition;
    TUINT8 m_aUnk50[0x20];
    TUINT32 *m_puiFlags;
    TUINT8 m_aUnk74[0x1c];
};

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
    *m_puiFlags |= 0x4000;
}

AAmbientSound::~AAmbientSound() {}

void AAmbientSound::PostCreate()
{
    TVector4 oPosition(0.05f, 0.05f, 0.05f, 1.0f);
    SetBBox(oPosition);
}

void AAmbientSound::ProcessParams(AEntityParams *a_pProperties)
{
    ABaseEntity::ProcessParams(a_pProperties);
    void *pSoundID;
    fn_7F0C91C0(a_pProperties, &pSoundID, "SoundID");
    m_iSoundID = FindSound(pSoundID);
    fn_7F0C90CC(a_pProperties, m_bOn, "On");
}

void AAmbientSound::Tick(TFLOAT a_fDelta)
{
    static const TFLOAT s_fMaxDistanceSq = 2500.0f;

    ABaseEntity::Tick(a_fDelta);
    TUnkCamera *pCamera = fn_7F029DBC(g_pCameraManager);
    if (fn_7F1726F4(pCamera->m_vPosition, m_vPosition) > s_fMaxDistanceSq) {
        StopSound(m_iHandle, 0.0f);
        m_iHandle = -1;
        *m_puiFlags |= 0x4000;
        *m_puiFlags &= ~0x100;
    }
}

void AAmbientSound::OnLODChanging(TINT a_iLOD)
{
    if (m_bOn != 0 && a_iLOD != 0x200 && m_iHandle < 0) {
        m_iHandle = PlaySoundAtPosition(m_iSoundID, m_vPosition, -1, -1.0f);
        if (m_iHandle >= 0) {
            *m_puiFlags &= ~0x4000;
            *m_puiFlags |= 0x100;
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
                *m_puiFlags |= 0x4000;
                *m_puiFlags &= ~0x100;
        } else if (m_bOn == 0 && (*m_puiFlags & 0xE00) != 0x200) {
            m_iHandle = PlaySoundAtPosition(m_iSoundID, m_vPosition, -1, -1.0f);
            if (m_iHandle >= 0) {
                *m_puiFlags &= ~0x4000;
                *m_puiFlags |= 0x100;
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
            *m_puiFlags |= 0x4000;
            *m_puiFlags &= ~0x100;
            m_bOn = TFALSE;
        }
    }
}
