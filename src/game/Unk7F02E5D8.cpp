// Unit 0x7F02E5D8-0x7F02EB14: AScriptedCamera (include/game/AScriptedCamera.h).
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "game/AModelInstance.h"

class AModelInstance;
class TSkeletonInstance;
class TAnimation;

class ACamera : public TObject {
    TDECLARE_CLASS();

public:
    ACamera() __asm__("__7ACamera");
    virtual ~ACamera();
    virtual void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F029068");
    virtual void Unk7F029BF0() __asm__("fn_7F029BF0");
    virtual TBOOL Unk7F029BF4() __asm__("fn_7F029BF4");
    void SetMatrix(const TMatrix44 &a_rcMatrix) __asm__("fn_7F029530");

    TUINT8 m_aUnk[0x2fc];
};

class TModelSub44 {
public:
    TUINT8 m_aUnk[0x34];
    TUINT8 m_uiUnk34;
};

class TModelAnimInterface {
public:
    TSkeletonInstance *m_pSkeleton;
};

class TSkeletonInstance {
public:
    TUINT8 m_aUnk[0xC];
    TUINT16 m_uiUnk0C;
    TUINT16 m_uiUnk0E;
};

extern void *lbl_80135124;
extern const TFLOAT lbl_80136CB0;

TBOOL fn_7F025ECC(void *a_pManager, const TCHAR *a_szName) __asm__("fn_7F025ECC");
AModelInstance *fn_7F025B30(void *a_pManager, const TCHAR *a_szName, TINT a_iFlags) __asm__("fn_7F025B30");
void fn_7F025DB0(void *a_pManager, AModelInstance *a_pModel) __asm__("fn_7F025DB0");
TINT fn_7F0269B4(AModelInstance *a_pModel, const TCHAR *a_szBone) __asm__("fn_7F0269B4");
void fn_7F0267A0(AModelInstance *a_pModel, TFLOAT a_fDeltaTime) __asm__("fn_7F0267A0");
TINT fn_7F028700(TModelAnimInterface *a_pAnim, const TCHAR *a_szName) __asm__("fn_7F028700");
TAnimation *fn_7F028614(TModelAnimInterface *a_pAnim, TINT16 a_iSequence, TFLOAT a_fTime, TFLOAT a_fBlendIn, TFLOAT a_fBlendOut) __asm__("fn_7F028614");
TBOOL fn_7F0286CC(TModelAnimInterface *a_pAnim, TINT16 a_iSequence) __asm__("fn_7F0286CC");
TBOOL fn_7F028888(TModelAnimInterface *a_pAnim, TINT16 a_iSequence) __asm__("fn_7F028888");
void fn_7F02885C(TModelAnimInterface *a_pAnim, TFLOAT a_fTime) __asm__("fn_7F02885C");
void fn_7F17A6B0(TSkeletonInstance *a_pSkeleton, TBOOL a_bFlag) __asm__("fn_7F17A6B0");
TMatrix44 *fn_7F17AF60(TSkeletonInstance *a_pSkeleton, TINT a_iBone) __asm__("fn_7F17AF60");
void fn_7F16CFA4(TMatrix44 *a_pMatrix, TFLOAT a_fAngle) __asm__("Unk7F2932B8__9TMatrix44f");
void fn_7F029068(ACamera *a_pCamera, TFLOAT a_fDeltaTime) __asm__("fn_7F029068");

class AScriptedCamera : public ACamera {
    TDECLARE_CLASS();

public:
    AScriptedCamera();
    virtual ~AScriptedCamera();

    TBOOL InitialiseActor(const TCHAR *a_szFileName);
    void DeinitialiseActor();
    virtual void Update(TFLOAT a_fDeltaTime);
    TBOOL PlayAnimation(const TCHAR *a_szName);
    TBOOL IsAnimating();
    void StopAnimation();
    // Removed by the linker; only their 0.0f are left.
    TFLOAT UnkStripped1() TSTRIPPED;
    TFLOAT UnkStripped2() TSTRIPPED;
    TFLOAT UnkStripped3() TSTRIPPED;

    AModelInstance *m_pModelInstance; // 0x300
    TBOOL m_bUnk304;                  // 0x304
    TINT m_iBone;                     // 0x308
    TINT m_iSequence;                 // 0x30C
    TFLOAT m_fUnk310;                 // 0x310
    TAnimation *m_pAnimation;         // 0x314
    TUINT8 m_aUnk318[8];              // 0x318
};

TClass *AScriptedCamera::GetClass() const { return &ms_oClass; }
TObject *AScriptedCamera::CreateTObject() { return (TObject *)new AScriptedCamera(); }
TObject *AScriptedCamera::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AScriptedCamera(); }
void AScriptedCamera::InitialiseClass() {}
void AScriptedCamera::DeinitialiseClass() {}

AScriptedCamera::AScriptedCamera()
    : ACamera(), m_pModelInstance(TNULL), m_bUnk304(TFALSE), m_iBone(-1), m_iSequence(-1),
      m_fUnk310(0.0f), m_pAnimation(TNULL)
{
}

AScriptedCamera::~AScriptedCamera()
{
    DeinitialiseActor();
}

TBOOL AScriptedCamera::InitialiseActor(const TCHAR *a_szFileName)
{
    if (fn_7F025ECC(lbl_80135124, a_szFileName)) {
        m_pModelInstance = fn_7F025B30(lbl_80135124, a_szFileName, 1);
        m_bUnk304 = (m_pModelInstance->m_pUnk44->m_uiUnk34 >> 1) & 1;
        m_iBone = fn_7F0269B4(m_pModelInstance, "ss_cam_pos");
    }
    return m_bUnk304;
}

void AScriptedCamera::DeinitialiseActor()
{
    if (m_pModelInstance != TNULL) {
        fn_7F025DB0(lbl_80135124, m_pModelInstance);
        m_pModelInstance = TNULL;
    }
}

void AScriptedCamera::Update(TFLOAT a_fDeltaTime)
{
    if (m_bUnk304) {
        if (m_pModelInstance->m_pUnk4C != TNULL)
            fn_7F0267A0(m_pModelInstance, a_fDeltaTime);

        if (IsAnimating()) {
            m_fUnk310 += a_fDeltaTime;

            TSkeletonInstance *pSkeleton = m_pModelInstance->m_pUnk48->m_pSkeleton;
            if (pSkeleton->m_uiUnk0C + pSkeleton->m_uiUnk0E != 0)
                fn_7F17A6B0(pSkeleton, TFALSE);

            pSkeleton = m_pModelInstance->m_pUnk48->m_pSkeleton;
            TMatrix44 mMatrix = *fn_7F17AF60(pSkeleton, m_iBone);
            fn_7F16CFA4(&mMatrix, lbl_80136CB0);
            SetMatrix(mMatrix);

            if (fn_7F028888(m_pModelInstance->m_pUnk48, (TINT16)m_iSequence))
                StopAnimation();
        }
    }
    fn_7F029068(this, a_fDeltaTime);
}

TBOOL AScriptedCamera::PlayAnimation(const TCHAR *a_szName)
{
    m_iSequence = fn_7F028700(m_pModelInstance->m_pUnk48, a_szName);
    if (m_iSequence == -1)
        return TFALSE;

    m_pAnimation = fn_7F028614(m_pModelInstance->m_pUnk48, (TINT16)m_iSequence, 0.0f, 1.0f, 1.0f);
    if (m_pAnimation != TNULL) {
        m_fUnk310 = 0.0f;
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AScriptedCamera::IsAnimating()
{
    if (m_iSequence == -1)
        return TFALSE;

    return fn_7F0286CC(m_pModelInstance->m_pUnk48, (TINT16)m_iSequence) != 0;
}

TFLOAT AScriptedCamera::UnkStripped1() { return 0.0f; }
TFLOAT AScriptedCamera::UnkStripped2() { return 0.0f; }

void AScriptedCamera::StopAnimation()
{
    fn_7F02885C(m_pModelInstance->m_pUnk48, 0.0f);
    m_pAnimation = TNULL;
}

inline TFLOAT AScriptedCamera::UnkStripped3() { return 0.0f; }

TClass AScriptedCamera::ms_oClass("AScriptedCamera", &TObject::ms_oClass, AScriptedCamera::CreateTObject, AScriptedCamera::CreateTObjectInPlace,
                       AScriptedCamera::InitialiseClass, AScriptedCamera::DeinitialiseClass, 0x10000,
                       sizeof(AScriptedCamera), 16);
