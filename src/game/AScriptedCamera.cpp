// Unit 0x7F02E5D8-0x7F02EB14: AScriptedCamera (include/game/AScriptedCamera.h).
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TSkeleton.h"
#include "toshi/TModelAnimInterface.h"
#include "game/AScriptedCamera.h"
#include "game/AModelInstance.h"
#include "game/AModelFactory.h"
#include "toshi/TMathConstants.h"


TINT AModelInstance_GetNode(AModelInstance *a_pModel, const TCHAR *a_szBone) __asm__("GetNode__14AModelInstancePCc");
void UpdateAnimation(AModelInstance *a_pModel, TFLOAT a_fDeltaTime) __asm__("UpdateAnimation__14AModelInstancef");
TINT TModelAnimInterface_GetAnimID(TModelAnimInterface *a_pAnim, const TCHAR *a_szName) __asm__("GetAnimID__19TModelAnimInterfacePCc");
TAnimation *TModelAnimInterface_AddAnim(TModelAnimInterface *a_pAnim, TINT16 a_iSequence, TFLOAT a_fTime, TFLOAT a_fBlendIn, TFLOAT a_fBlendOut) __asm__("AddAnim__19TModelAnimInterfacesfff");
TBOOL GetAnimation(TModelAnimInterface *a_pAnim, TINT16 a_iSequence) __asm__("GetAnimation__19TModelAnimInterfaces");
void TModelAnimInterface_StopAllAnims(TModelAnimInterface *a_pAnim, TFLOAT a_fTime) __asm__("StopAllAnims__19TModelAnimInterfacef");
void TMatrix44_RotateY2(TMatrix44 *a_pMatrix, TFLOAT a_fAngle) __asm__("RotateY2__9TMatrix44f");
void ACamera_Update(ACamera *a_pCamera, TFLOAT a_fDeltaTime) __asm__("Update__7ACameraf");

TClass *AScriptedCamera::GetClass() const { return &ms_oClass; }
TObject *AScriptedCamera::CreateTObject() { return (TObject *)new AScriptedCamera(); }
TObject *AScriptedCamera::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AScriptedCamera(); }
void AScriptedCamera::InitialiseClass() {}
void AScriptedCamera::DeinitialiseClass() {}

AScriptedCamera::AScriptedCamera()
    : ACamera(), m_pModelInstance(TNULL), m_bLoaded(TFALSE), m_iBone(-1), m_iSequence(-1),
      m_fAnimationTime(0.0f), m_pAnimation(TNULL)
{
}

AScriptedCamera::~AScriptedCamera()
{
    DeinitialiseActor();
}

TBOOL AScriptedCamera::InitialiseActor(const TCHAR *a_szFileName)
{
    if (AModelFactory::ms_pSingleton->HasModel(a_szFileName)) {
        m_pModelInstance = AModelFactory::ms_pSingleton->CreateInstance(a_szFileName, 1);
        m_bLoaded = m_pModelInstance->m_pModel->IsLoaded();
        m_iBone = AModelInstance_GetNode(m_pModelInstance, "ss_cam_pos");
    }
    return m_bLoaded;
}

void AScriptedCamera::DeinitialiseActor()
{
    if (m_pModelInstance != TNULL) {
        AModelFactory::ms_pSingleton->DestroyInstance(m_pModelInstance);
        m_pModelInstance = TNULL;
    }
}

void AScriptedCamera::Update(TFLOAT a_fDeltaTime)
{
    if (m_bLoaded) {
        if (m_pModelInstance->m_pSceneObject != TNULL)
            UpdateAnimation(m_pModelInstance, a_fDeltaTime);

        if (IsAnimating()) {
            m_fAnimationTime += a_fDeltaTime;

            TSkeletonInstance *pSkeleton = m_pModelInstance->m_pAnimInterface->m_pSkeleton;
            if (pSkeleton->GetAnimationCount() != 0)
                pSkeleton->UpdateState(TFALSE);

            pSkeleton = m_pModelInstance->m_pAnimInterface->m_pSkeleton;
            TMatrix44 mMatrix = pSkeleton->GetBoneTransformCurrent(m_iBone);
            TMatrix44_RotateY2(&mMatrix, g_fHalfPi);
            SetMatrix(mMatrix);

            if (m_pModelInstance->m_pAnimInterface->IsAnimationFinished((TINT16)m_iSequence))
                StopAnimation();
        }
    }
    ACamera_Update(this, a_fDeltaTime);
}

TBOOL AScriptedCamera::PlayAnimation(const TCHAR *a_szName)
{
    m_iSequence = TModelAnimInterface_GetAnimID(m_pModelInstance->m_pAnimInterface, a_szName);
    if (m_iSequence == -1)
        return TFALSE;

    m_pAnimation = TModelAnimInterface_AddAnim(m_pModelInstance->m_pAnimInterface, (TINT16)m_iSequence, 0.0f, 1.0f, 1.0f);
    if (m_pAnimation != TNULL) {
        m_fAnimationTime = 0.0f;
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AScriptedCamera::IsAnimating()
{
    if (m_iSequence == -1)
        return TFALSE;

    return GetAnimation(m_pModelInstance->m_pAnimInterface, (TINT16)m_iSequence) != 0;
}

TFLOAT AScriptedCamera::UnkStripped1() { return 0.0f; }
TFLOAT AScriptedCamera::UnkStripped2() { return 0.0f; }

void AScriptedCamera::StopAnimation()
{
    TModelAnimInterface_StopAllAnims(m_pModelInstance->m_pAnimInterface, 0.0f);
    m_pAnimation = TNULL;
}

inline TFLOAT AScriptedCamera::UnkStripped3() { return 0.0f; }

TClass AScriptedCamera::ms_oClass("AScriptedCamera", &TObject::ms_oClass, AScriptedCamera::CreateTObject, AScriptedCamera::CreateTObjectInPlace,
                       AScriptedCamera::InitialiseClass, AScriptedCamera::DeinitialiseClass, 0x10000,
                       sizeof(AScriptedCamera), 16);
