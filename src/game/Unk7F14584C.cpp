// Unit 0x7F14584C-0x7F145D7C: AAmbientSound.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/AEntityIOPacket.h"

class TUnkCamera {
public:
    TUINT8 m_aUnk40[0x40];
    TVector4 m_vPosition;
};

extern void *lbl_80135134;

TINT fn_7F0158A8(void *a_pName) __asm__("fn_7F0158A8");
TINT fn_7F0159FC(TINT a_iSound, const TVector4 &a_rcPosition, TINT a_iUnk, TFLOAT a_fUnk)
    __asm__("fn_7F0159FC");
void fn_7F015B04(TINT a_iSound, TFLOAT a_fUnk) __asm__("fn_7F015B04");
TUnkCamera *fn_7F029DBC(void *a_pManager) __asm__("Unk7F029DBC__12TUnk80135134");
TFLOAT fn_7F1726F4(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2) __asm__("DistanceSq__8TVector4RC8TVector4T1");
TBOOL fn_7F0C91C0(void *a_pProperties, void **a_ppOut, const TCHAR *a_szName)
    __asm__("fn_7F0C91C0");
TBOOL fn_7F0C90CC(void *a_pProperties, TBOOL &a_rbOut, const TCHAR *a_szName)
    __asm__("fn_7F0C90CC");

class ABaseEntity : public TObject {
    TDECLARE_CLASS();

public:
    ABaseEntity() __asm__("fn_7F0C1E34");
    virtual ~ABaseEntity();

    virtual void fn_7F0C210C(TFLOAT a_fDelta) __asm__("fn_7F0C210C");
    virtual void OnLODChanging(TINT a_iLOD) __asm__("OnLODChanging__11ABaseEntityi");
    virtual void fn_7F0C211C() __asm__("fn_7F0C211C");
    virtual void PostCreate() __asm__("PostCreate__11ABaseEntity");
    virtual void fn_7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void fn_7F0C27F8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void fn_7F0C23A4(void *a_pProperties) __asm__("fn_7F0C23A4");
    virtual TFLOAT fn_7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void fn_7F0C2808(TBOOL a_bOn) __asm__("fn_7F0C2808");
    virtual void fn_7F0C2838(const TVector4 &a_rcVec) __asm__("fn_7F0C2838");
    virtual void fn_7F0C2870(void *a_pOut) __asm__("fn_7F0C2870");
    virtual void fn_7F0C289C(const void *a_pIn) __asm__("fn_7F0C289C");
    virtual TINT fn_7F0C2918() __asm__("GetModelComponent__11ABaseEntity");
    virtual TINT fn_7F0C2920() __asm__("GetPoseController__11ABaseEntity");
    virtual TINT fn_7F0C2928() __asm__("GetPathfinding__11ABaseEntity");
    virtual TINT fn_7F0C2930() __asm__("GetStateComponent__11ABaseEntity");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void fn_7F0C293C(void *a_pOut) __asm__("fn_7F0C293C");
    virtual void fn_7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void fn_7F0C2970() __asm__("PreRenderUpdate__11ABaseEntity");
    virtual TBOOL fn_7F0C2974() __asm__("GetCollisionObject__11ABaseEntity");
    virtual TFLOAT fn_7F0C297C() __asm__("fn_7F0C297C");
    virtual TBOOL fn_7F0C2988() __asm__("HandleFallenThroughWorld__11ABaseEntity");
    virtual void fn_7F0C2284(const TVector4 &a_rcVec) __asm__("fn_7F0C2284");
    virtual void fn_7F0C29C4(void *a_pOut) __asm__("fn_7F0C29C4");
    virtual TINT fn_7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual TINT fn_7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void fn_7F0C29A0() __asm__("fn_7F0C29A0");
    virtual void fn_7F0C29AC() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void fn_7F0C29B4() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual TBOOL fn_7F0C22DC() __asm__("fn_7F0C22DC");
    virtual TFLOAT fn_7F0C29BC() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void fn_7F0C29C0() __asm__("OnEnterState__11ABaseEntityi");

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

    virtual void fn_7F0C210C(TFLOAT a_fDelta);
    virtual void OnLODChanging(TINT a_iLOD);
    virtual void PostCreate();
    virtual void fn_7F0C23A4(void *a_pProperties);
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
    fn_7F0C2284(oPosition);
}

void AAmbientSound::fn_7F0C23A4(void *a_pProperties)
{
    ABaseEntity::fn_7F0C23A4(a_pProperties);
    void *pSoundID;
    fn_7F0C91C0(a_pProperties, &pSoundID, "SoundID");
    m_iSoundID = fn_7F0158A8(pSoundID);
    fn_7F0C90CC(a_pProperties, m_bOn, "On");
}

void AAmbientSound::fn_7F0C210C(TFLOAT a_fDelta)
{
    static const TFLOAT s_fMaxDistanceSq = 2500.0f;

    ABaseEntity::fn_7F0C210C(a_fDelta);
    TUnkCamera *pCamera = fn_7F029DBC(lbl_80135134);
    if (fn_7F1726F4(pCamera->m_vPosition, m_vPosition) > s_fMaxDistanceSq) {
        fn_7F015B04(m_iHandle, 0.0f);
        m_iHandle = -1;
        *m_puiFlags |= 0x4000;
        *m_puiFlags &= ~0x100;
    }
}

void AAmbientSound::OnLODChanging(TINT a_iLOD)
{
    if (m_bOn != 0 && a_iLOD != 0x200 && m_iHandle < 0) {
        m_iHandle = fn_7F0159FC(m_iSoundID, m_vPosition, -1, -1.0f);
        if (m_iHandle >= 0) {
            *m_puiFlags &= ~0x4000;
            *m_puiFlags |= 0x100;
        }
    }
}

void AAmbientSound::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket)
{
    TINT iEvent = a_rPacket.m_iUnk0;
    if (iEvent == 1) {
        if (m_bOn != 0 && m_iHandle >= 0) {
            fn_7F015B04(m_iHandle, 0.0f);
                m_iHandle = -1;
                *m_puiFlags |= 0x4000;
                *m_puiFlags &= ~0x100;
        } else if (m_bOn == 0 && (*m_puiFlags & 0xE00) != 0x200) {
            m_iHandle = fn_7F0159FC(m_iSoundID, m_vPosition, -1, -1.0f);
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
            fn_7F015B04(m_iHandle, 0.0f);
            m_iHandle = -1;
            *m_puiFlags |= 0x4000;
            *m_puiFlags &= ~0x100;
            m_bOn = TFALSE;
        }
    }
}
