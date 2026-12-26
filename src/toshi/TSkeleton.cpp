// Unit 0x7F179638-0x7F17B6A8: Toshi's keyframe libraries, skeletons and
// animations (include/toshi/TSkeleton.h), as in Nicktoons Unite! but with the
// packed keys of OpenBarnyard's later version.

#include <new>
#include "toshi/TSkeleton.h"
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "toshi/TFile.h"
#include "toshi/TKernelInterface.h"

template <class T>
static inline const T &AnimMax(const T &a_rA, const T &a_rB)
{
    if (a_rA < a_rB)
        return a_rB;
    return a_rA;
}

template <class T>
static inline const T &AnimMin(const T &a_rA, const T &a_rB)
{
    if (a_rA > a_rB)
        return a_rB;
    return a_rA;
}

// The bones' matrices and states while TSkeletonInstance::UpdateState runs.
TMatrix44 g_aForwardMatrices[128];
TSkeletonBoneState g_aBoneStates[128];

// Decompress a key.
void UnpackQuaternion(const TAnimQuaternionKey *a_pKey, TQuaternion *a_pOut);
void UnpackQuaternion(const TAnimQuaternionKey *a_pKey, TQuaternion *a_pOut)
{
    a_pOut->x = a_pKey->x * (1.0f / 32767);
    a_pOut->y = a_pKey->y * (1.0f / 32767);
    a_pOut->z = a_pKey->z * (1.0f / 32767);
    a_pOut->w = a_pKey->w * (1.0f / 32767);
}

// The compressing functions the linker left out (their constants are in
// .rodata, TSTRIPPED in include/toshi/Defines.h; what they did is a guess).
TSTRIPPED void fn_7F179638_Compress(TAnimQuaternionKey *a_pOut, const TQuaternion *a_pQuat)
{
    a_pOut->x = (TINT16)(a_pQuat->x * 32767.0f);
}

// TKeyframeLibrary::ms_vTranslationScale. The original has it in .data, not
// built by the static initialiser, and TVector4 has constructors: so it is
// defined as plain data under the same name.
struct TSkeletonScaleData {
    TFLOAT x, y, z, w;
} s_vTranslationScale __asm__("_9TSkeleton.ms_vTranslationScale") = { 1.0f / 256, 1.0f / 256, 1.0f / 256, 0.0f };

void UnpackTranslation(const TAnimTranslationKey *a_pKey, TVector4 *a_pOut);
void UnpackTranslation(const TAnimTranslationKey *a_pKey, TVector4 *a_pOut)
{
    a_pOut->x = a_pKey->x * TKeyframeLibrary::ms_vTranslationScale.x;
    a_pOut->y = a_pKey->y * TKeyframeLibrary::ms_vTranslationScale.y;
    a_pOut->z = a_pKey->z * TKeyframeLibrary::ms_vTranslationScale.z;
    a_pOut->w = 1.0f;
}

TSTRIPPED void fn_7F1796F4_Compress(TAnimTranslationKey *a_pOut, const TVector4 *a_pVec)
{
    a_pOut->x = (TINT16)(a_pVec->x * 256.0f);
    if (a_pVec->y > 0.0f)
        a_pOut->y = 0;
}

TKeyframeLibrary::TKeyframeLibrary()
{
    m_iReferenceCount = 0;
    m_iNumTranslations = 0;
    m_iNumQuaternions = 0;
    m_iNumScales = 0;
    m_pTranslations = TNULL;
    m_pQuaternions = TNULL;
    m_pScales = TNULL;
}

TKeyframeLibrary *TKeyframeLibrary::CreateFromData(const TCHAR *a_szName, TINT a_iNumTranslations, TINT a_iNumQuaternions, TINT a_iNumScales, const TVector3 &a_rcSomeVector)
{
    TINT iTranslationSize = a_iNumTranslations * sizeof(TAnimTranslationKey);
    TINT iQuaternionSize = a_iNumQuaternions * sizeof(TAnimQuaternionKey);
    TKeyframeLibrary *pLibrary = new (TMalloc(sizeof(TKeyframeLibrary) + iTranslationSize + iQuaternionSize + a_iNumScales * sizeof(TFLOAT), TNULL, TNULL, -1)) TKeyframeLibrary;

    if (pLibrary == TNULL)
        return TNULL;

    pLibrary->SetName(a_szName);
    pLibrary->m_iReferenceCount = 0;
    pLibrary->m_SomeVector = a_rcSomeVector;
    pLibrary->m_iNumTranslations = a_iNumTranslations;
    pLibrary->m_iNumQuaternions = a_iNumQuaternions;
    pLibrary->m_iNumScales = a_iNumScales;
    TAnimTranslationKey *pTranslations = (TAnimTranslationKey *)(pLibrary + 1);
    TAnimQuaternionKey *pQuaternions = (TAnimQuaternionKey *)((TUINT8 *)pTranslations + iTranslationSize);
    pLibrary->m_pScales = (TFLOAT *)((TUINT8 *)pQuaternions + iQuaternionSize);
    pLibrary->m_pTranslations = pTranslations;
    pLibrary->m_pQuaternions = pQuaternions;
    return pLibrary;
}

void TKeyframeLibrary::Delete()
{
    TFree(this);
}

void TKeyframeLibraryInstance::Destroy()
{
    if (m_pLibrary) {
        m_pLibrary->m_iReferenceCount--;
        m_pLibrary = TNULL;
    }
}

TKeyframeLibrary *TKeyframeLibraryInstance::CreateEx(TKeyframeLibrary *a_pLibrary, TINT a_iTKeyCount, TINT a_iQKeyCount, TINT a_iSKeyCount, TINT a_iTBaseIndex, TINT a_iQBaseIndex, TINT a_iSBaseIndex)
{
    TKeyframeLibrary *pOldLibrary = m_pLibrary;
    Destroy();
    m_pLibrary = a_pLibrary;
    if (a_pLibrary) {
        a_pLibrary->m_iReferenceCount++;
        m_iTKeyCount = a_iTKeyCount;
        m_iQKeyCount = a_iQKeyCount;
        m_iSKeyCount = a_iSKeyCount;
        m_iTBaseIndex = a_iTBaseIndex;
        m_iQBaseIndex = a_iQBaseIndex;
        m_iSBaseIndex = a_iSBaseIndex;
        m_pTranslations = m_pLibrary->m_pTranslations + a_iTBaseIndex;
        m_pQuaternions = m_pLibrary->m_pQuaternions + a_iQBaseIndex;
        m_pScales = m_pLibrary->m_pScales + a_iSBaseIndex;
    }
    return pOldLibrary;
}

TKeyframeLibraryManager::TKeyframeLibraryManager()
{
    m_iNumLibraries = 0;
}

TKeyframeLibraryManager::~TKeyframeLibraryManager()
{
    m_List.Clear();
}

TKeyframeLibrary *TKeyframeLibraryManager::LoadLibrary(TFile *a_pFile)
{
    struct {
        TUINT32 m_uiMagic;   // "LKPT"
        TUINT32 m_uiVersion; // 3
        TUINT32 m_uiSize;    // of what follows
    } oHeader;
    TKeyframeLibrary::FileHeader oInfo;
    struct {
        TINT m_iTranslationSize; // 6 bytes each,
        TINT m_iQuaternionSize;  // 8
        TINT m_iScaleSize;       // and 4
        TINT m_iDataSize;
    } oSizes;

    a_pFile->Read(&oHeader, sizeof(oHeader));
    a_pFile->Read(&oInfo, sizeof(oInfo));
    a_pFile->Read(&oSizes, sizeof(oSizes));
    TKeyframeLibrary *pLibrary = TKeyframeLibrary::CreateFromData(oInfo.m_szName, oInfo.m_iNumTranslations, oInfo.m_iNumQuaternions, oInfo.m_iNumScales, oInfo.m_SomeVector);
    a_pFile->Read(pLibrary + 1, oSizes.m_iDataSize);
    m_List.PushFront(pLibrary);
    return pLibrary;
}

TKeyframeLibrary *TKeyframeLibraryManager::LoadLibrary(const TCHAR *a_szFilePath)
{
    TFile *pFile = TFile::Create(a_szFilePath, TFILEMODE_READ);
    if (pFile == TNULL)
        return TNULL;

    TKeyframeLibrary *pLibrary = LoadLibrary(pFile);
    TFile::Destroy(pFile);
    m_iNumLibraries++;
    return pLibrary;
}

void TKeyframeLibraryManager::UnloadLibrary(TKeyframeLibrary *a_pLibrary)
{
    a_pLibrary->Remove();
    a_pLibrary->Delete();
    m_iNumLibraries--;
}

TKeyframeLibrary *TKeyframeLibraryManager::GetLibrary(const TCHAR *a_szName)
{
    for (TQList<TKeyframeLibrary>::Iterator it = m_List.Begin(), end = m_List.End(); it != end; ++it) {
        if (it->IsName(a_szName) == TTRUE)
            return it;
    }
    return TNULL;
}

TSkeletonInstance *TSkeleton::CreateInstance(TBOOL a_bSetBasePose)
{
    TINT iAutoBoneCount = GetAutoBoneCount();
    TINT iBonesSize = sizeof(TMatrix44) * iAutoBoneCount + sizeof(TSkeletonInstance);
    TINT iAnimationSize = ((iAutoBoneCount << 1) + sizeof(TAnimation) + 3) & ~3;
    TINT iInstanceSize = iBonesSize + iAnimationSize * m_iAnimationMaxCount;
    void *pMem = TMalloc(iInstanceSize, TNULL, TNULL, -1);
    if (pMem == TNULL)
        return TNULL;
    TSkeletonInstance *pInstance = new (pMem) TSkeletonInstance(this, iInstanceSize);
    pInstance->m_pBones = (TMatrix44 *)(pInstance + 1);
    pInstance->m_pAnimations = (TAnimation *)(pInstance->m_pBones + iAutoBoneCount);
    pInstance->m_iLastUpdateTimeFrame = 0;
    pInstance->m_fTotalWeight = 0.0f;
    pInstance->m_iLastUpdateStateFrame = 0;
    TAnimation *pAnimation = pInstance->m_pAnimations;
    for (TINT i = 0; i < m_iAnimationMaxCount; i++) {
        pAnimation->m_pNext = pAnimation;
        pAnimation->m_pPrev = pAnimation;
        pAnimation->m_eFlags = 0;
        pInstance->m_FreeAnimations.PushFront(pAnimation);
        pAnimation = (TAnimation *)((TUINT8 *)pAnimation + iAnimationSize);
    }
    if (a_bSetBasePose == TTRUE)
        pInstance->SetStateFromBasePose();
    m_iInstanceCount++;
    return pInstance;
}

TINT TSkeleton::GetBoneID(const TCHAR *a_szBoneName, TINT a_iLength)
{
    if (a_iLength == 0)
        a_iLength = TStringManager::String8Length(a_szBoneName);

    for (TINT i = 0; i < m_iBoneCount; i++) {
        if (GetBone(i)->m_Name.IsEqual(a_szBoneName, a_iLength) == TTRUE)
            return i;
    }
    return -1;
}

TINT TSkeleton::GetSequenceID(const TCHAR *a_szSequenceName, TINT a_iLength)
{
    if (a_iLength == 0)
        a_iLength = TStringManager::String8Length(a_szSequenceName);

    for (TINT i = 0; i < m_iSequenceCount; i++) {
        if (GetSequence(i)->m_Name.IsEqual(a_szSequenceName, a_iLength) == TTRUE)
            return i;
    }
    return -1;
}

// Functions the linker left out here (their constants are in .rodata): the
// first is like OpenBarnyard's TSkeleton::GetBoneLocalTransform, but what
// they did is a guess.
TSTRIPPED void TSkeleton_GetBoneLocalPosition(TSkeleton *a_pSkeleton, TINT a_iBone, TINT a_iSequence, TFLOAT a_fTime, TVector4 &a_rOutPosition)
{
    TSkeletonSequence *pSequence = a_pSkeleton->GetSequence(a_iSequence);
    if (a_fTime < 0.0f)
        return;
    TUINT16 iCurrentKey = 0;
    TUINT16 iFromKey;
    TUINT16 iToKey;
    pSequence->GetBone(a_iBone)->GetKeyPair((TUINT16)(a_fTime / pSequence->m_fDuration * 65535.0f), iCurrentKey, iFromKey, iToKey);
    a_rOutPosition.w = 1.0f;
}

void TSkeletonInstance::Delete()
{
    m_pSkeleton->m_iInstanceCount--;
    TFree(this);
}

TAnimation *TSkeletonInstance::AddAnimation(TINT16 a_iSequenceIndex, TFLOAT a_fDestWeight, TFLOAT a_fBlendInSpeed)
{
    return AddAnimationFull(a_iSequenceIndex, a_fDestWeight, a_fBlendInSpeed, 0.0f, 0);
}

TAnimation *TSkeletonInstance::AddAnimationFull(TINT16 a_iSequenceIndex, TFLOAT a_fDestWeight, TFLOAT a_fBlendInSpeed, TFLOAT a_fBlendOutSpeed, TUINT32 a_uiFlags)
{
    TSkeleton *pSkeleton = m_pSkeleton;
    if (a_iSequenceIndex >= pSkeleton->m_iSequenceCount)
        return TNULL;

    TAnimation *pAnimation = GetAnimation(a_iSequenceIndex);
    if (pAnimation == TNULL) {
        if (m_FreeAnimations.m_oRoot.m_pNext != &m_FreeAnimations.m_oRoot)
            pAnimation = m_FreeAnimations.m_oRoot.m_pNext;

        if (pAnimation == TNULL) {
            TQList<TAnimation>::Iterator it;
            TQList<TAnimation>::Iterator end;
            if (m_BaseAnimations.m_oRoot.m_pNext != &m_BaseAnimations.m_oRoot) {
                it = m_BaseAnimations.Begin();
                end = m_BaseAnimations.End();
            } else {
                it = m_OverlayAnimations.Begin();
                end = m_OverlayAnimations.End();
            }
            pAnimation = it++;
            for (; it != end; ++it) {
                if (it->m_fWeight < pAnimation->m_fWeight)
                    pAnimation = it;
            }
            pAnimation->RemoveAnimation(0.0f);
        }

        pAnimation->Remove();
        if (pSkeleton->GetSequence(a_iSequenceIndex)->IsOverlay()) {
            m_OverlayAnimations.Push(pAnimation);
            m_iOverlayAnimationCount++;
        } else {
            m_BaseAnimations.Push(pAnimation);
            m_iBaseAnimationCount++;
        }
    }

    pAnimation->m_iSeqID = a_iSequenceIndex;
    a_fDestWeight = AnimMax(a_fDestWeight, 0.0f);
    a_fDestWeight = AnimMin(a_fDestWeight, 1.0f);
    TUINT16 eFlags = a_uiFlags;
    pAnimation->m_eFlags = eFlags | TAnimation::Flags_Active;
    pAnimation->m_iUnused10 = 0;
    pAnimation->m_fSpeed = 1.0f;
    pAnimation->m_fWeight = 0.0f;
    pAnimation->m_fDestWeight = a_fDestWeight;
    pAnimation->m_fBlendOutSpeed = a_fBlendOutSpeed;
    pAnimation->m_fTotalTime = 0.0f;
    pAnimation->m_fSeqTime = 0.0f;
    pAnimation->m_fBlendInSpeed = a_fBlendInSpeed;

    if (a_fBlendInSpeed > 0.0f) {
        pAnimation->m_eState = TAnimation::STATE_BLENDING_IN;
    } else {
        pAnimation->m_fWeight = pAnimation->m_fDestWeight;
        pAnimation->m_eState = TAnimation::STATE_PLAYING;
    }

    TUtil::MemSet(pAnimation->GetBones(), 0, m_pSkeleton->GetAutoBoneCount() * sizeof(TUINT16));
    pAnimation->m_pSkeletonInstance = this;
    return pAnimation;
}

void TSkeletonInstance::RemoveAnimation(TAnimation *a_pAnimation, TFLOAT a_fBlendOutSpeed)
{
    if (a_pAnimation == TNULL)
        return;

    if (a_fBlendOutSpeed > 0.0f) {
        a_pAnimation->m_fBlendOutSpeed = a_fBlendOutSpeed;
        a_pAnimation->m_fDestWeight = 0.0f;
        a_pAnimation->m_eState = TAnimation::STATE_BLENDING_OUT;
    } else if (a_pAnimation->m_eFlags & TAnimation::Flags_UpdateStateOnRemove) {
        a_pAnimation->SetUpdateStateOnRemove(TFALSE);
        a_pAnimation->m_fWeight = 1.0f;
        a_pAnimation->m_eState = TAnimation::STATE_BLENDING_OUT;
        a_pAnimation->m_fBlendOutSpeed = 1.0f;
        m_eFlags |= FLAGS_UPDATE_STATE;
    } else {
        if (a_pAnimation->GetSequencePtr()->IsOverlay())
            m_iOverlayAnimationCount--;
        else
            m_iBaseAnimationCount--;

        a_pAnimation->m_eFlags = 0;
        a_pAnimation->Remove();
        m_FreeAnimations.PushFront(a_pAnimation);
    }
}

void TSkeletonInstance::RemoveAllAnimations(TFLOAT a_fBlendOutSpeed)
{
    if (a_fBlendOutSpeed > 0.0f) {
        TQList<TAnimation>::Iterator it = m_BaseAnimations.Begin();
        TAnimation *pAnimation;
        while (it != m_BaseAnimations.End()) {
            pAnimation = it;
            ++it;
            RemoveAnimation(pAnimation, a_fBlendOutSpeed);
        }
        it = m_OverlayAnimations.Begin();
        while (it != m_OverlayAnimations.End()) {
            pAnimation = it;
            ++it;
            RemoveAnimation(pAnimation, a_fBlendOutSpeed);
        }
    } else {
        TAnimation *pAnimation;
        while ((pAnimation = m_BaseAnimations.Head()) != TNULL)
            RemoveAnimation(pAnimation, 0.0f);
        while ((pAnimation = m_OverlayAnimations.Head()) != TNULL)
            RemoveAnimation(pAnimation, 0.0f);
    }
}

TAnimation *TSkeletonInstance::GetAnimation(TINT16 a_iSeqId)
{
    {
        for (TQList<TAnimation>::Iterator it = m_BaseAnimations.Begin(), end = m_BaseAnimations.End(); it != end; ++it) {
            if (it->m_iSeqID == a_iSeqId)
                return it;
        }
    }
    {
        for (TQList<TAnimation>::Iterator it = m_OverlayAnimations.Begin(), end = m_OverlayAnimations.End(); it != end; ++it) {
            if (it->m_iSeqID == a_iSeqId)
                return it;
        }
    }

    return TNULL;
}

void TSkeletonInstance::UpdateTime(TFLOAT a_fDeltaTime)
{
    TBOOL bBaseEmpty = m_BaseAnimations.IsEmpty();
    if (bBaseEmpty == TTRUE && m_OverlayAnimations.IsEmpty())
        return;
    if (m_iLastUpdateTimeFrame == TKernelInterface::GetSingleton()->m_uiNumFrames)
        return;

    m_iLastUpdateTimeFrame = TKernelInterface::GetSingleton()->m_uiNumFrames;

    TAnimation *pAnimation;
    {
        TQList<TAnimation>::Iterator it = m_BaseAnimations.Begin(), end = m_BaseAnimations.End();
        m_fTotalWeight = 0.0f;
        if (!bBaseEmpty) {
            do {
                pAnimation = it;
                ++it;
                if (pAnimation->UpdateTime(a_fDeltaTime) == TTRUE)
                    m_fTotalWeight += pAnimation->m_fWeight;
            } while (it != end);
        }
    }
    {
        for (TQList<TAnimation>::Iterator it = m_OverlayAnimations.Begin(), end = m_OverlayAnimations.End(); it != end;) {
            pAnimation = it;
            ++it;
            pAnimation->UpdateTime(a_fDeltaTime);
        }
    }

    if (m_eFlags & FLAGS_UPDATE_STATE) {
        m_eFlags &= ~FLAGS_UPDATE_STATE;
        UpdateState(TFALSE);
    }
}

void TSkeletonInstance::UpdateState(TBOOL a_bForceUpdate)
{
    if (!a_bForceUpdate) {
        TINT iFrame = TKernelInterface::GetSingleton()->m_uiNumFrames;
        if (m_iLastUpdateStateFrame == iFrame)
            return;
    }

    m_iLastUpdateStateFrame = TKernelInterface::GetSingleton()->m_uiNumFrames;

    TQuaternion rotation;
    TVector4 position;
    TMatrix44 boneTransform;
    TFLOAT fWeightTotalRatio = 0.0f;
    TQList<TAnimation>::Iterator itBaseBegin = m_BaseAnimations.Begin(), itBaseEnd = m_BaseAnimations.End();
    TQList<TAnimation>::Iterator itOverlayBegin = m_OverlayAnimations.Begin(), itOverlayEnd = m_OverlayAnimations.End();
    TQList<TAnimation>::Iterator it;
    TQuaternion quatFrom;
    TQuaternion quatTo;
    TVector4 transFrom;
    TVector4 transTo;
    TUINT16 iLerpFromIndex;
    TUINT16 iLerpToIndex;
    TSkeletonBone *pBone;
    TSkeletonSequence *pSeq;
    TSkeletonSequenceBone *pSeqBone;
    TUINT16 *pFromKey;
    TUINT16 *pToKey;
    TAnimation *pAnim;
    TFLOAT fLerpProgress;
    const TAnimQuaternionKey *pFromQuat;
    const TAnimQuaternionKey *pToQuat;
    const TAnimTranslationKey *pFromTrans;
    const TAnimTranslationKey *pToTrans;

    TINT i;
    TINT iBoneCount;
    TFLOAT fOneOverTotalWeight;
    if (m_fTotalWeight > 1.0f)
        fOneOverTotalWeight = 1.0f / m_fTotalWeight;
    else
        fOneOverTotalWeight = 1.0f;

    TKeyframeLibraryInstance &rKeyLibrary = m_pSkeleton->m_KeyLibraryInstance;
    const TVector3 &rScale = rKeyLibrary.m_pLibrary->m_SomeVector;
    TKeyframeLibrary::ms_vTranslationScale.Set(rScale.x, rScale.y, rScale.z, 0.0f);

    iBoneCount = m_pSkeleton->GetAutoBoneCount();
    for (i = 0; i < iBoneCount; i++) {
        TSkeletonBoneState &rBoneState = g_aBoneStates[i];
        pBone = m_pSkeleton->GetBone(i);
        TBOOL bHasBase = TFALSE;

        for (it = itBaseBegin; it != itBaseEnd; ++it) {
            pAnim = it;
            pSeq = m_pSkeleton->GetSequence(pAnim->m_iSeqID);
            pSeqBone = pSeq->GetBone(i);
            fLerpProgress = pSeqBone->GetKeyPair((TUINT16)(pAnim->m_fSeqTime / pSeq->m_fDuration * 65535.0f), *pAnim->GetBone(i), iLerpFromIndex, iLerpToIndex);
            TFLOAT fWeightRatio = pAnim->m_fWeight * fOneOverTotalWeight;

            if (fWeightRatio > 0.0f && pSeqBone->m_iNumKeys != 0) {
                pFromKey = pSeqBone->GetKey(iLerpFromIndex);
                pToKey = pSeqBone->GetKey(iLerpToIndex);
                pFromQuat = &rKeyLibrary.m_pQuaternions[pFromKey[1]];
                pToQuat = &rKeyLibrary.m_pQuaternions[pToKey[1]];

                if (it == itBaseBegin) {
                    bHasBase = TTRUE;
                    fWeightTotalRatio = fWeightRatio;
                    UnpackQuaternion(pFromQuat, &quatFrom);
                    UnpackQuaternion(pToQuat, &quatTo);
                    rBoneState.m_Rotation.Nlerp(quatFrom, quatTo, fLerpProgress);

                    if (pSeqBone->IsTranslateAnimated()) {
                        pFromTrans = &rKeyLibrary.m_pTranslations[pFromKey[2]];
                        pToTrans = &rKeyLibrary.m_pTranslations[pToKey[2]];
                        UnpackTranslation(pFromTrans, &transFrom);
                        UnpackTranslation(pToTrans, &transTo);
                        rBoneState.m_Position.Lerp(transFrom.AsVector3(), transTo.AsVector3(), fLerpProgress);
                    } else {
                        rBoneState.m_Position = pBone->m_Position;
                    }
                } else {
                    UnpackQuaternion(pFromQuat, &quatFrom);
                    UnpackQuaternion(pToQuat, &quatTo);
                    rotation.Nlerp(quatFrom, quatTo, fLerpProgress);

                    if (pSeqBone->IsTranslateAnimated()) {
                        pFromTrans = &rKeyLibrary.m_pTranslations[pFromKey[2]];
                        pToTrans = &rKeyLibrary.m_pTranslations[pToKey[2]];
                        UnpackTranslation(pFromTrans, &transFrom);
                        UnpackTranslation(pToTrans, &transTo);
                        position.Lerp3(transFrom, transTo, fLerpProgress);
                    }

                    TFLOAT fRatio = fWeightRatio / (fWeightTotalRatio + fWeightRatio);
                    fWeightTotalRatio += fWeightRatio;
                    rBoneState.m_Rotation.Nlerp(rotation, fRatio);

                    if (pSeqBone->IsTranslateAnimated())
                        rBoneState.m_Position.Lerp(position.AsVector3(), fRatio);
                    else
                        rBoneState.m_Position = pBone->m_Position;
                }
            }
        }

        for (it = itOverlayBegin; it != itOverlayEnd; ++it) {
            pAnim = it;
            if (pAnim->m_fWeight != 0.0f) {
                pSeq = m_pSkeleton->GetSequence(pAnim->m_iSeqID);
                pSeqBone = pSeq->GetBone(i);

                if (!pSeqBone->IsOverlayAnimated() && pSeqBone->m_iNumKeys != 0) {
                    fLerpProgress = pSeqBone->GetKeyPair((TUINT16)(pAnim->m_fSeqTime / pSeq->m_fDuration * 65535.0f), *pAnim->GetBone(i), iLerpFromIndex, iLerpToIndex);
                    pFromKey = pSeqBone->GetKey(iLerpFromIndex);
                    pToKey = pSeqBone->GetKey(iLerpToIndex);
                    pFromQuat = &rKeyLibrary.m_pQuaternions[pFromKey[1]];
                    pToQuat = &rKeyLibrary.m_pQuaternions[pToKey[1]];

                    UnpackQuaternion(pFromQuat, &quatFrom);
                    UnpackQuaternion(pToQuat, &quatTo);
                    rotation.Nlerp(quatFrom, quatTo, fLerpProgress);
                    rBoneState.m_Rotation.Nlerp(rotation, pAnim->m_fWeight);

                    if (pSeqBone->IsTranslateAnimated()) {
                        pFromTrans = &rKeyLibrary.m_pTranslations[pFromKey[2]];
                        pToTrans = &rKeyLibrary.m_pTranslations[pToKey[2]];
                        UnpackTranslation(pFromTrans, &transFrom);
                        UnpackTranslation(pToTrans, &transTo);
                        position.Lerp3(transFrom, transTo, fLerpProgress);
                        rBoneState.m_Position.Lerp(position.AsVector3(), pAnim->m_fWeight);
                    } else {
                        rBoneState.m_Position = pBone->m_Position;
                    }
                }
            }
        }

        if (!bHasBase) {
            rBoneState.m_Rotation = pBone->m_Rotation;
            rBoneState.m_Position = pBone->m_Position;
        }
    }

    iBoneCount = m_pSkeleton->GetAutoBoneCount();
    for (i = 0; i < iBoneCount; i++) {
        TMatrix44 &rTransform = m_pBones[i];
        pBone = m_pSkeleton->GetBone(i);
        TMatrix44 &rMatrix = g_aForwardMatrices[i];
        TSkeletonBoneState &rBoneState = g_aBoneStates[i];
        TINT iParentBone = pBone->m_iParentBone;

        if (iParentBone == -1) {
            rMatrix.SetFromQuaternion(rBoneState.m_Rotation);
            rMatrix.GetTranslation3() = rBoneState.m_Position;
        } else {
            boneTransform.SetFromQuaternion(rBoneState.m_Rotation);
            boneTransform.GetTranslation3() = rBoneState.m_Position;
            rMatrix.Multiply(g_aForwardMatrices[iParentBone], boneTransform);
        }

        rTransform.Multiply(rMatrix, pBone->m_TransformInv);
    }
}

void TSkeletonInstance::SetStateFromBasePose()
{
    for (TINT i = 0; i < m_pSkeleton->GetAutoBoneCount(); i++)
        m_pBones[i].Identity();
}

TMatrix44 &TSkeletonInstance::GetBoneTransformCurrent(TINT a_iBone, TMatrix44 &a_rOutTransform)
{
    if (a_iBone < m_pSkeleton->GetAutoBoneCount())
        a_rOutTransform.Multiply(m_pBones[a_iBone], m_pSkeleton->GetBone(a_iBone)->m_Transform);
    else
        a_rOutTransform = m_pSkeleton->GetBone(a_iBone)->m_Transform;

    return a_rOutTransform;
}

const TMatrix44 &TSkeletonInstance::GetBoneTransformCurrent(TINT a_iBone)
{
    static TMatrix44 s_Transform;
    return GetBoneTransformCurrent(a_iBone, s_Transform);
}

TINT TSkeletonInstance::GetBoneID(const TCHAR *a_szBoneName)
{
    return m_pSkeleton->GetBoneID(a_szBoneName, 0);
}

// A key time as a part of the sequence (0-1).
static inline TFLOAT KeyTimeToFloat(TUINT16 a_uiTime)
{
    return a_uiTime * (1.0f / 65535);
}

TFLOAT TSkeletonSequenceBone::GetKeyPair(TUINT16 a_uiTime, TUINT16 &a_rCurrentKey, TUINT16 &a_rLerpFromIndex, TUINT16 &a_rLerpToIndex)
{
    TUINT16 iIndex;
    TFLOAT fProgress;

    if (a_uiTime <= *GetKey(0)) {
        a_rCurrentKey = 0;
        a_rLerpFromIndex = 0;
        a_rLerpToIndex = 0;
        return 0.0f;
    }

    TINT iLastKey = m_iNumKeys - 1;
    if (a_uiTime >= *GetKey(iLastKey)) {
        fProgress = 0.0f;
        a_rCurrentKey = iLastKey;
        a_rLerpFromIndex = iLastKey;
        a_rLerpToIndex = a_rCurrentKey;
        return fProgress;
    }

    TUINT16 uiCurrentKeyTime = *GetKey(a_rCurrentKey);
    if (a_uiTime > uiCurrentKeyTime) {
        iIndex = a_rCurrentKey + 1;

        while (a_uiTime >= *GetKey(iIndex))
            a_rCurrentKey = iIndex++;

        a_rLerpFromIndex = a_rCurrentKey;
        a_rLerpToIndex = iIndex;
        fProgress = KeyTimeToFloat(a_uiTime - *GetKey(a_rLerpFromIndex)) / KeyTimeToFloat(*GetKey(a_rLerpToIndex) - *GetKey(a_rLerpFromIndex));
    } else if (a_uiTime < uiCurrentKeyTime) {
        iIndex = a_rCurrentKey - 1;

        while (a_uiTime <= *GetKey(iIndex))
            a_rCurrentKey = iIndex--;

        a_rLerpFromIndex = iIndex;
        a_rLerpToIndex = a_rCurrentKey;
        fProgress = KeyTimeToFloat(a_uiTime - *GetKey(a_rLerpFromIndex)) / KeyTimeToFloat(*GetKey(a_rLerpToIndex) - *GetKey(a_rLerpFromIndex));
    } else {
        a_rLerpFromIndex = a_rCurrentKey;
        fProgress = 0.0f;
        a_rLerpToIndex = a_rCurrentKey;
    }

    return fProgress;
}

TSTRIPPED TBOOL TSkeletonSequenceBone_Stripped(TFLOAT a_fValue)
{
    return a_fValue > 0.0f;
}

TBOOL TAnimation::UpdateTime(TFLOAT a_fDeltaTime)
{
    TBOOL bResult = TTRUE;
    TSkeletonSequence *pSequence = GetSequencePtr();
    TFLOAT fDelta = a_fDeltaTime * m_fSpeed;
    m_fTotalTime += __builtin_fabsf(fDelta);
    m_fSeqTime += fDelta;

    if (pSequence->m_eMode == 0 && !(m_eFlags & Flags_Managed)) {
        if (m_fSpeed < 0.0f && m_fSeqTime < 0.0f) {
            m_fSeqTime = pSequence->m_fDuration;
        } else if (m_fSeqTime >= pSequence->GetDuration()) {
            m_fSeqTime -= TMath::FloorToInt(m_fSeqTime / pSequence->m_fDuration) * pSequence->m_fDuration;
            TINT iCount = m_pSkeletonInstance->m_pSkeleton->GetAutoBoneCount();
            for (TINT i = 0; i < iCount; i++)
                GetBones()[i] = 0;
        }
    } else {
        if (m_fSeqTime < 0.0f && m_fSpeed < 0.0f)
            m_fSeqTime = pSequence->m_fDuration;
        if (m_fSeqTime < 0.0f)
            m_fSeqTime = 0.0f;
        else if (m_fSeqTime > pSequence->m_fDuration)
            m_fSeqTime = pSequence->m_fDuration;
    }

    switch (m_eState) {
    case STATE_BLENDING_IN:
        if (m_fBlendInSpeed == 0.0f)
            m_fWeight = m_fDestWeight;
        else
            m_fWeight += a_fDeltaTime * (1.0f / m_fBlendInSpeed);
        if (m_fWeight >= m_fDestWeight) {
            m_fWeight = m_fDestWeight;
            m_eState = STATE_PLAYING;
        }
        break;
    case STATE_PLAYING:
        if ((m_eFlags & Flags_Managed) && m_fTotalTime >= pSequence->m_fDuration)
            m_eState = STATE_BLENDING_OUT;
        break;
    case STATE_BLENDING_OUT:
        if (m_fBlendOutSpeed == 0.0f)
            m_fWeight = -1.0f;
        else
            m_fWeight -= a_fDeltaTime * (1.0f / m_fBlendOutSpeed);
        if (m_fWeight <= 0.0f) {
            bResult = (m_eFlags >> 3) & 1;
            m_pSkeletonInstance->RemoveAnimation(this, 0.0f);
        }
        break;
    }
    return bResult;
}

// Functions the linker left out (their constants are in .rodata), as in
// OpenBarnyard: TAnimation::IsFinishing, ChangeToManaged and, further down,
// SetDestWeight.
TSTRIPPED TBOOL TAnimation_IsFinishing(const TAnimation *a_pAnimation, TFLOAT a_fDeltaTime)
{
    if (!(a_pAnimation->m_eFlags & TAnimation::Flags_Managed) || a_pAnimation->m_eState != TAnimation::STATE_BLENDING_OUT)
        return TFALSE;
    if (a_pAnimation->m_fBlendOutSpeed == 0.0f)
        return TTRUE;
    return a_pAnimation->m_fWeight - 1.0f / a_pAnimation->m_fBlendOutSpeed * a_fDeltaTime <= 0.0f;
}

TSTRIPPED void TAnimation_ChangeToManaged(TAnimation *a_pAnimation, TFLOAT a_fBlendOutSpeed)
{
    TFLOAT fDuration = a_pAnimation->GetSequencePtr()->m_fDuration;
    a_pAnimation->m_eFlags |= TAnimation::Flags_Managed;
    a_pAnimation->m_fBlendOutSpeed = a_fBlendOutSpeed;
    a_pAnimation->m_fSeqTime = a_pAnimation->m_fSeqTime - TMath::FloorToInt(a_pAnimation->m_fSeqTime / fDuration) * fDuration;
    a_pAnimation->m_fTotalTime = a_pAnimation->m_fSeqTime;
}

TBOOL TAnimation::SetUpdateStateOnRemove(TBOOL a_bUpdateState)
{
    TBOOL bOld = (m_eFlags >> 3) & 1;
    m_eFlags = m_eFlags & ~Flags_UpdateStateOnRemove;
    m_eFlags = m_eFlags | ((a_bUpdateState == TTRUE) ? Flags_UpdateStateOnRemove : 0);
    return bOld;
}

void TAnimation::RemoveAnimation(TFLOAT a_fBlendOutSpeed)
{
    if (m_pSkeletonInstance)
        m_pSkeletonInstance->RemoveAnimation(this, a_fBlendOutSpeed);
}

TSTRIPPED TFLOAT TAnimation_SetDestWeight(TAnimation *a_pAnimation, TFLOAT a_fDestWeight, TFLOAT a_fBlendInSpeed)
{
    TFLOAT fOldValue = a_pAnimation->m_fDestWeight;
    a_pAnimation->m_fDestWeight = a_fDestWeight;
    a_pAnimation->m_fBlendInSpeed = a_fBlendInSpeed;
    if (a_fBlendInSpeed > 0.0f) {
        a_pAnimation->m_eState = TAnimation::STATE_BLENDING_IN;
    } else {
        a_pAnimation->m_fWeight = a_fDestWeight;
        a_pAnimation->m_eState = TAnimation::STATE_PLAYING;
    }
    return fOldValue;
}

TFLOAT TAnimation::SetTime(TFLOAT a_fTime)
{
    TFLOAT fOldTime = m_fTotalTime;
    TSkeletonSequence *pSequence = GetSequencePtr();
    m_fTotalTime = a_fTime;
    m_fSeqTime = a_fTime;

    if (pSequence->m_eMode == 0 && !(m_eFlags & Flags_Managed)) {
        m_fSeqTime -= TMath::FloorToInt(a_fTime / pSequence->m_fDuration) * pSequence->m_fDuration;
    } else if (m_fSeqTime < 0.0f) {
        m_fSeqTime = 0.0f;
    } else if (m_fSeqTime > pSequence->m_fDuration) {
        m_fSeqTime = pSequence->m_fDuration;
    }

    m_eState = STATE_PLAYING;
    return fOldTime;
}

void TSkeletonName::Set(const TCHAR *a_szName, TINT a_iLength)
{
    m_iLength = a_iLength;
    if (m_iLength > MAXLENGTH)
        TUtil::Log("[ERROR] %s is to long, needs to be less then %d characters\n", a_szName, MAXLENGTH);
    TStringManager::String8Copy(m_szName, a_szName, -1);
}
