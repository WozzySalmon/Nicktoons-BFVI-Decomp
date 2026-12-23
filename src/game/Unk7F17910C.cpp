// Unit 0x7F17910C-0x7F17B6A8: TSkeleton / TKeyframeLibrary / TAnimation,
// ported from Nicktoons Unite.

#include <new>
#include "toshi/TSkeleton.h"
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "toshi/TFile.h"
#include "toshi/TThread.h"
#include "toshi/TSingleton.h"
#include "toshi/TKernelInterface.h"

class TUnk7F2AF838;
class TUnk80196104 : public TSingleton<TUnk80196104> {
public:
    void Unk7F1794D0(TBOOL a_bFlag) __asm__("fn_7F1794D0");
    TBOOL Unk7F179514(TINT a_iUnk);

    void (*m_fnExit)();      // 0x4
    TUnk7F2AF838 *m_pThread; // 0x8
};

class TUnk7F2AF838 : public TThread {
public:
    TUnk7F2AF838();
    virtual ~TUnk7F2AF838();
    virtual void Main();
    void Start();
    TBOOL IsReset();

    TBOOL m_bPressed; // 0x330
    TBOOL m_bReset;   // 0x334
};

extern "C" {
TUINT fn_800137D8(TUINT a_uiArenaLo, TUINT a_uiArenaHi, TINT a_iMaxHeaps);
TINT fn_80013848(TUINT a_uiArenaLo, TUINT a_uiArenaHi);
TINT fn_800137C8(TINT a_iHeap);
TUINT fn_80013C14();
TUINT fn_80013C1C();
void fn_80013C2C(TUINT a_uiArenaLo);
TCHAR *fn_80007FF0(TCHAR *a_szBuffer, const TCHAR *a_szFormat, ...);
TBOOL fn_80018A2C();
}

static inline TWCHAR ToLower16(TWCHAR a_wcChar)
{
    return (a_wcChar >= 'A' && a_wcChar <= 'Z') ? a_wcChar + ('a' - 'A') : a_wcChar;
}

TINT fn_7F17910C(const TWCHAR *a_wszA, const TWCHAR *a_wszB, TUINT a_uiCount) __asm__("fn_7F17910C");
TINT fn_7F17910C(const TWCHAR *a_wszA, const TWCHAR *a_wszB, TUINT a_uiCount)
{
    TWCHAR wcA = ToLower16(*a_wszA);
    TWCHAR wcB = ToLower16(*a_wszB);
    if (a_uiCount == 0)
        return 0;
    while (wcA == wcB && wcA != 0) {
        wcA = ToLower16(*a_wszA++);
        wcB = ToLower16(*a_wszB++);
        if (a_uiCount-- == 0)
            return 0;
    }
    return wcA - wcB;
}

TINT fn_7F1791BC(const TWCHAR *a_wszA, const TWCHAR *a_wszB) __asm__("fn_7F1791BC");
TINT fn_7F1791BC(const TWCHAR *a_wszA, const TWCHAR *a_wszB)
{
    TWCHAR wcA = ToLower16(*a_wszA);
    TWCHAR wcB = ToLower16(*a_wszB);
    while (wcA == wcB && wcA != 0) {
        wcA = ToLower16(*a_wszA++);
        wcB = ToLower16(*a_wszB++);
    }
    return wcA - wcB;
}

TCHAR *fn_7F17923C(TINT a_iValue, TCHAR *a_szString, TINT a_iRadix) __asm__("fn_7F17923C");
TCHAR *fn_7F17923C(TINT a_iValue, TCHAR *a_szString, TINT a_iRadix)
{
    switch (a_iRadix) {
    case 8:
        fn_80007FF0(a_szString, "%o", a_iValue);
        break;
    case 10:
        fn_80007FF0(a_szString, "%d", a_iValue);
        break;
    case 16:
        fn_80007FF0(a_szString, "%x", a_iValue);
        break;
    }
    return a_szString;
}

void fn_7F1792D0() __asm__("fn_7F1792D0");
void fn_7F1792D0()
{
    fn_80013C1C();
    fn_80013C14();
    TUINT uiArenaLo = fn_80013C1C();
    TUINT uiArenaHi = fn_80013C14();
    uiArenaLo = fn_800137D8(uiArenaLo, uiArenaHi, 1);
    fn_80013C2C(uiArenaLo);
    uiArenaLo = (uiArenaLo + 0x1F) & ~0x1F;
    uiArenaHi = uiArenaHi & ~0x1F;
    fn_800137C8(fn_80013848(uiArenaLo, uiArenaHi));
    fn_80013C2C(uiArenaHi);
}

void *fn_7F179344(TUINT a_uiSize) __asm__("fn_7F179344");
void *fn_7F179344(TUINT a_uiSize)
{
    return TMalloc(a_uiSize, TNULL, TNULL, -1);
}

void TUnk80196104::Unk7F1794D0(TBOOL a_bFlag)
{
    if (m_pThread->IsReset())
        m_fnExit();
}

TBOOL TUnk80196104::Unk7F179514(TINT a_iUnk)
{
    return m_pThread->IsReset();
}

TUnk7F2AF838::TUnk7F2AF838()
{
    m_bPressed = TFALSE;
    m_bReset = TFALSE;
}

TUnk7F2AF838::~TUnk7F2AF838()
{
}

void TUnk7F2AF838::Start()
{
    Create(0x3000, 0, 0);
}

TBOOL TUnk7F2AF838::IsReset()
{
    return m_bReset;
}

void TUnk7F2AF838::Main()
{
    while (!m_bReset) {
        if (m_bPressed) {
            if (!fn_80018A2C()) {
                m_bReset = TTRUE;
                break;
            }
        } else if (fn_80018A2C()) {
            m_bPressed = TTRUE;
        }
        TThread::Sleep(20);
    }
}

// TMath::FloorToInt and TQuaternion::Lerp (fast slerp)
TINT fn_7F169F80(TFLOAT a_fValue) __asm__("FloorToInt__5TMathf");
void fn_7F16E704(TQuaternion &a_rOut, const TQuaternion &a_rStart, const TQuaternion &a_rEnd, TFLOAT a_fProgress) __asm__("Nlerp__11TQuaternionR11TQuaternionRC11TQuaternionT2f");

template <class T>
static inline const T &AnimMax(const T &a_rA, const T &a_rB)
{
    if (!(a_rA >= a_rB))
        return a_rB;
    return a_rA;
}

template <class T>
static inline const T &AnimMin(const T &a_rA, const T &a_rB)
{
    if (!(a_rA <= a_rB))
        return a_rB;
    return a_rA;
}

TMatrix44 g_aForwardMatrices[128] __asm__("lbl_800D0220");

void fn_7F179638(const TAnimQuaternionKey *a_pKey, TQuaternion *a_pOut) __asm__("fn_7F179638");
void fn_7F179638(const TAnimQuaternionKey *a_pKey, TQuaternion *a_pOut)
{
    a_pOut->x = a_pKey->x * (1.0f / 32767);
    a_pOut->y = a_pKey->y * (1.0f / 32767);
    a_pOut->z = a_pKey->z * (1.0f / 32767);
    a_pOut->w = a_pKey->w * (1.0f / 32767);
}

struct TSkeletonScaleData {
    TFLOAT x, y, z, w;
} s_vTranslationScale __asm__("lbl_8007D630") = { 1.0f / 256, 1.0f / 256, 1.0f / 256, 0.0f };

void fn_7F1796F4(const TAnimTranslationKey *a_pKey, TVector4 *a_pOut) __asm__("fn_7F1796F4");
void fn_7F1796F4(const TAnimTranslationKey *a_pKey, TVector4 *a_pOut)
{
    a_pOut->x = a_pKey->x * TKeyframeLibrary::ms_vTranslationScale.x;
    a_pOut->y = a_pKey->y * TKeyframeLibrary::ms_vTranslationScale.y;
    a_pOut->z = a_pKey->z * TKeyframeLibrary::ms_vTranslationScale.z;
    a_pOut->w = 1.0f;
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

inline void TKeyframeLibrary::SetName(const TCHAR *a_szName)
{
    m_iNameLength = TStringManager::String8Length(a_szName);
    if (m_iNameLength > 0x1C)
        TUtil::Log("[ERROR] %s is to long, needs to be less then %d characters\n", a_szName, 0x1C);
    TStringManager::String8Copy(m_szName, a_szName, -1);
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
        TUINT32 m_aUnk[3];
    } oHeader;
    struct {
        TCHAR m_szName[16];
        TVector3 m_SomeVector;
        TINT m_iNumTranslations;
        TINT m_iNumQuaternions;
        TINT m_iNumScales;
    } oInfo;
    struct {
        TINT m_aUnk[3];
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
    TINT iBonesSize = sizeof(TSkeletonInstanceBone) * iAutoBoneCount + sizeof(TSkeletonInstance);
    TINT iAnimationSize = ((iAutoBoneCount << 1) + sizeof(TAnimation) + 3) & ~3;
    TINT iInstanceSize = iBonesSize + iAnimationSize * m_iAnimationMaxCount;
    void *pMem = TMalloc(iInstanceSize, TNULL, TNULL, -1);
    if (pMem == TNULL)
        return TNULL;
    TSkeletonInstance *pInstance = new (pMem) TSkeletonInstance(this, iInstanceSize);
    pInstance->m_pBones = (TSkeletonInstanceBone *)(pInstance + 1);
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
        if (GetBone(i)->IsName(a_szBoneName, a_iLength) == TTRUE)
            return i;
    }
    return -1;
}

TINT TSkeleton::GetSequenceID(const TCHAR *a_szSequenceName, TINT a_iLength)
{
    if (a_iLength == 0)
        a_iLength = TStringManager::String8Length(a_szSequenceName);

    for (TINT i = 0; i < m_iSequenceCount; i++) {
        if (m_ppSequences[i]->IsName(a_szSequenceName, a_iLength) == TTRUE)
            return i;
    }
    return -1;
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

        if (pAnimation == &m_FreeAnimations.m_oRoot) {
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
                if (!(it->m_fWeight >= pAnimation->m_fWeight))
                    pAnimation = it;
            }
            pAnimation->RemoveAnimation(0.0f);
        }

        pAnimation->Remove();
        if (pSkeleton->m_ppSequences[a_iSequenceIndex]->IsOverlay()) {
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
    pAnimation->m_iUnk3 = 0;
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

    if (!(a_fBlendOutSpeed <= 0.0f)) {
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
    if (!(a_fBlendOutSpeed <= 0.0f)) {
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

void TSkeletonInstance::UpdateState(TBOOL a_bUnk)
{
    if (m_BaseAnimations.IsEmpty() && m_OverlayAnimations.IsEmpty())
        return;
    if (m_iLastUpdateStateFrame == TKernelInterface::GetSingleton()->m_uiNumFrames)
        return;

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
    TINT iLerpFromIndex;
    TINT iLerpToIndex;
    TSkeletonSequence *pSeq;
    TSkeletonSequenceBone *pSeqBone;
    TSkeletonSequenceBone::Key *pFromKey;
    TSkeletonSequenceBone::Key *pToKey;
    TAnimation *pAnim;
    TFLOAT fLerpProgress;
    const TAnimQuaternionKey *pFromQuat;
    const TAnimQuaternionKey *pToQuat;
    const TAnimTranslationKey *pFromTrans;
    const TAnimTranslationKey *pToTrans;

    TFLOAT fOneOverTotalWeight;
    if (m_fTotalWeight > 1.0f)
        fOneOverTotalWeight = 1.0f / m_fTotalWeight;
    else
        fOneOverTotalWeight = 1.0f;

    TKeyframeLibraryInstance &rKeyLibrary = m_pSkeleton->m_KeyLibraryInstance;
    const TVector3 &rScale = rKeyLibrary.m_pLibrary->m_SomeVector;
    TKeyframeLibrary::ms_vTranslationScale.Set(rScale.x, rScale.y, rScale.z, 0.0f);

    TINT iBoneCount = m_pSkeleton->GetAutoBoneCount();
    for (TINT i = 0; i < iBoneCount; i++) {
        TMatrix44 &rMatrix = g_aForwardMatrices[i];
        TSkeletonInstanceBone &rBoneState = m_pBones[i];
        TSkeletonBone *pBone = m_pSkeleton->GetBone(i);

        for (it = itBaseBegin; it != itBaseEnd; ++it) {
            pAnim = it;
            pSeq = m_pSkeleton->m_ppSequences[pAnim->m_iSeqID];
            pSeqBone = pSeq->m_apBones[i];
            fLerpProgress = pSeqBone->GetKeyPair(pAnim->m_fSeqTime, *pAnim->GetBone(i), iLerpFromIndex, iLerpToIndex);
            TFLOAT fWeightRatio = pAnim->m_fWeight * fOneOverTotalWeight;

            if (fWeightRatio > 0.0f && pSeqBone->m_iNumKeys != 0) {
                pFromKey = pSeqBone->GetKey(iLerpFromIndex);
                pToKey = pSeqBone->GetKey(iLerpToIndex);
                pFromQuat = &rKeyLibrary.m_pQuaternions[pFromKey->m_uiQuaternion];
                pToQuat = &rKeyLibrary.m_pQuaternions[pToKey->m_uiQuaternion];

                if (it == itBaseBegin) {
                    fWeightTotalRatio = fWeightRatio;
                    fn_7F179638(pFromQuat, &quatFrom);
                    fn_7F179638(pToQuat, &quatTo);
                    fn_7F16E704(rBoneState.m_Rotation, quatFrom, quatTo, fLerpProgress);

                    if (pSeqBone->m_eFlags & 1) {
                        pFromTrans = &rKeyLibrary.m_pTranslations[pFromKey->m_uiTranslation];
                        pToTrans = &rKeyLibrary.m_pTranslations[pToKey->m_uiTranslation];
                        fn_7F1796F4(pFromTrans, &transFrom);
                        fn_7F1796F4(pToTrans, &transTo);
                        rBoneState.m_Position.Lerp(transFrom.AsVector3(), transTo.AsVector3(), fLerpProgress);
                    } else {
                        rBoneState.m_Position = pBone->m_Position;
                    }
                } else {
                    fn_7F179638(pFromQuat, &quatFrom);
                    fn_7F179638(pToQuat, &quatTo);
                    fn_7F16E704(rotation, quatFrom, quatTo, fLerpProgress);

                    if (pSeqBone->m_eFlags & 1) {
                        pFromTrans = &rKeyLibrary.m_pTranslations[pFromKey->m_uiTranslation];
                        pToTrans = &rKeyLibrary.m_pTranslations[pToKey->m_uiTranslation];
                        fn_7F1796F4(pFromTrans, &transFrom);
                        fn_7F1796F4(pToTrans, &transTo);
                        position.Lerp3(transFrom, transTo, fLerpProgress);
                    }

                    TFLOAT fRatio = fWeightRatio / (fWeightTotalRatio + fWeightRatio);
                    fWeightTotalRatio += fWeightRatio;
                    fn_7F16E704(rBoneState.m_Rotation, rBoneState.m_Rotation, rotation, fRatio);

                    if (pSeqBone->m_eFlags & 1)
                        rBoneState.m_Position.Lerp(position.AsVector3(), fRatio);
                    else
                        rBoneState.m_Position = pBone->m_Position;
                }
            }
        }

        for (it = itOverlayBegin; it != itOverlayEnd; ++it) {
            pAnim = it;
            if (pAnim->m_fWeight != 0.0f) {
                pSeq = m_pSkeleton->m_ppSequences[pAnim->m_iSeqID];
                pSeqBone = pSeq->m_apBones[i];

                if (!(pSeqBone->m_eFlags & 2) && pSeqBone->m_iNumKeys != 0) {
                    fLerpProgress = pSeqBone->GetKeyPair(pAnim->m_fSeqTime, *pAnim->GetBone(i), iLerpFromIndex, iLerpToIndex);
                    pFromKey = pSeqBone->GetKey(iLerpFromIndex);
                    pToKey = pSeqBone->GetKey(iLerpToIndex);
                    pFromQuat = &rKeyLibrary.m_pQuaternions[pFromKey->m_uiQuaternion];
                    pToQuat = &rKeyLibrary.m_pQuaternions[pToKey->m_uiQuaternion];

                    fn_7F179638(pFromQuat, &quatFrom);
                    fn_7F179638(pToQuat, &quatTo);
                    fn_7F16E704(rotation, quatFrom, quatTo, fLerpProgress);
                    fn_7F16E704(rBoneState.m_Rotation, rBoneState.m_Rotation, rotation, pAnim->m_fWeight);

                    if (pSeqBone->m_eFlags & 1) {
                        pFromTrans = &rKeyLibrary.m_pTranslations[pFromKey->m_uiTranslation];
                        pToTrans = &rKeyLibrary.m_pTranslations[pToKey->m_uiTranslation];
                        fn_7F1796F4(pFromTrans, &transFrom);
                        fn_7F1796F4(pToTrans, &transTo);
                        position.Lerp3(transFrom, transTo, fLerpProgress);
                        rBoneState.m_Position.Lerp(position.AsVector3(), pAnim->m_fWeight);
                    } else {
                        rBoneState.m_Position = pBone->m_Position;
                    }
                }
            }
        }

        if (pBone->m_iParentBone == -1) {
            rMatrix.SetFromQuaternion(rBoneState.m_Rotation);
            rMatrix.GetTranslation3() = rBoneState.m_Position;
        } else {
            boneTransform.SetFromQuaternion(rBoneState.m_Rotation);
            boneTransform.GetTranslation3() = rBoneState.m_Position;
            rMatrix.Multiply(g_aForwardMatrices[pBone->m_iParentBone], boneTransform);
        }

        rBoneState.m_Transform.Multiply(rMatrix, pBone->m_TransformInv);
    }
}

void TSkeletonInstance::SetStateFromBasePose()
{
    for (TINT i = 0; i < m_pSkeleton->GetAutoBoneCount(); i++) {
        TSkeletonBone &rSkelBone = m_pSkeleton->m_pBones[i];
        TSkeletonInstanceBone &rBone = m_pBones[i];
        rBone.m_Rotation = rSkelBone.m_Rotation;
        rBone.m_Position = rSkelBone.m_Position;
        rBone.m_Transform.Identity();
    }
}

TMatrix44 &TSkeletonInstance::GetBoneTransformCurrent(TINT a_iBone, TMatrix44 &a_rOutTransform)
{
    if (a_iBone < m_pSkeleton->GetAutoBoneCount())
        a_rOutTransform.Multiply(m_pBones[a_iBone].m_Transform, m_pSkeleton->GetBone(a_iBone)->m_Transform);
    else
        a_rOutTransform = m_pSkeleton->GetBone(a_iBone)->m_Transform;

    return a_rOutTransform;
}

TINT TSkeletonInstance::GetBoneID(const TCHAR *a_szBoneName)
{
    return m_pSkeleton->GetBoneID(a_szBoneName, 0);
}

TFLOAT TSkeletonSequenceBone::GetKeyPair(TFLOAT a_fTime, TUINT16 &a_rCurrentKey, TINT &a_rLerpFromIndex, TINT &a_rLerpToIndex)
{
    TINT iCurrentKey;
    TFLOAT fCurrentKeyTime;
    TINT iIndex;
    TFLOAT fProgress;

    if (a_fTime <= m_aKeys[0].m_fTime) {
        fProgress = 0.0f;
        a_rCurrentKey = 0;
        a_rLerpFromIndex = 0;
        a_rLerpToIndex = 0;
        return fProgress;
    }

    if (a_fTime >= m_aKeys[m_iNumKeys - 1].m_fTime) {
        fProgress = 0.0f;
        a_rCurrentKey = m_iNumKeys - 1;
        a_rLerpFromIndex = a_rCurrentKey;
        a_rLerpToIndex = a_rCurrentKey;
        return fProgress;
    }

    iCurrentKey = a_rCurrentKey;
    fCurrentKeyTime = m_aKeys[iCurrentKey].m_fTime;

    if (a_fTime > fCurrentKeyTime) {
        iIndex = iCurrentKey + 1;

        while (a_fTime >= m_aKeys[iIndex].m_fTime)
            a_rCurrentKey = iIndex++;

        a_rLerpFromIndex = a_rCurrentKey;
        a_rLerpToIndex = iIndex;
        fProgress = (a_fTime - m_aKeys[a_rLerpFromIndex].m_fTime) /
                    (m_aKeys[a_rLerpToIndex].m_fTime - m_aKeys[a_rLerpFromIndex].m_fTime);
    } else if (a_fTime < fCurrentKeyTime) {
        iIndex = iCurrentKey - 1;

        while (a_fTime <= m_aKeys[iIndex].m_fTime)
            a_rCurrentKey = iIndex--;

        a_rLerpFromIndex = iIndex;
        a_rLerpToIndex = a_rCurrentKey;
        fProgress = (a_fTime - m_aKeys[a_rLerpFromIndex].m_fTime) /
                    (m_aKeys[a_rLerpToIndex].m_fTime - m_aKeys[a_rLerpFromIndex].m_fTime);
    } else {
        fProgress = 0.0f;
        a_rLerpFromIndex = iCurrentKey;
        a_rLerpToIndex = a_rCurrentKey;
    }

    return fProgress;
}

TBOOL TAnimation::UpdateTime(TFLOAT a_fDeltaTime)
{
    TBOOL bResult = TTRUE;
    TSkeletonSequence *pSequence = GetSequencePtr();
    TFLOAT fDelta = a_fDeltaTime * m_fSpeed;
    m_fTotalTime += __builtin_fabsf(fDelta);
    m_fSeqTime += fDelta;

    if (pSequence->m_eMode == 0 && !(m_eFlags & Flags_Managed)) {
        if (!(m_fSpeed >= 0.0f) && !(m_fSeqTime >= 0.0f)) {
            m_fSeqTime = pSequence->m_fDuration;
        } else if (!(m_fSeqTime < pSequence->GetDuration())) {
            m_fSeqTime -= fn_7F169F80(m_fSeqTime / pSequence->m_fDuration) * pSequence->m_fDuration;
            TINT iCount = m_pSkeletonInstance->m_pSkeleton->GetAutoBoneCount();
            for (TINT i = 0; i < iCount; i++)
                GetBones()[i] = 0;
        }
    } else {
        if (!(m_fSeqTime >= 0.0f) && !(m_fSpeed >= 0.0f))
            m_fSeqTime = pSequence->m_fDuration;
        if (!(m_fSeqTime >= 0.0f))
            m_fSeqTime = 0.0f;
        else if (!(m_fSeqTime <= pSequence->m_fDuration))
            m_fSeqTime = pSequence->m_fDuration;
    }

    switch (m_eState) {
    case STATE_BLENDING_IN:
        if (m_fBlendInSpeed == 0.0f)
            m_fWeight = m_fDestWeight;
        else
            m_fWeight += a_fDeltaTime * (1.0f / m_fBlendInSpeed);
        if (!(m_fWeight < m_fDestWeight)) {
            m_fWeight = m_fDestWeight;
            m_eState = STATE_PLAYING;
        }
        break;
    case STATE_PLAYING:
        if ((m_eFlags & Flags_Managed) && !(m_fTotalTime < pSequence->m_fDuration))
            m_eState = STATE_BLENDING_OUT;
        break;
    case STATE_BLENDING_OUT:
        if (m_fBlendOutSpeed == 0.0f)
            m_fWeight = -1.0f;
        else
            m_fWeight -= a_fDeltaTime * (1.0f / m_fBlendOutSpeed);
        if (!(m_fWeight > 0.0f)) {
            bResult = (m_eFlags >> 3) & 1;
            m_pSkeletonInstance->RemoveAnimation(this, 0.0f);
        }
        break;
    }
    return bResult;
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

TFLOAT TAnimation::SetTime(TFLOAT a_fTime)
{
    TFLOAT fOldTime = m_fTotalTime;
    TSkeletonSequence *pSequence = GetSequencePtr();
    m_fTotalTime = a_fTime;
    m_fSeqTime = a_fTime;

    if (pSequence->m_eMode == 0 && !(m_eFlags & Flags_Managed)) {
        m_fSeqTime -= fn_7F169F80(a_fTime / pSequence->m_fDuration) * pSequence->m_fDuration;
    } else if (m_fSeqTime < 0.0f) {
        m_fSeqTime = 0.0f;
    } else if (!(m_fSeqTime <= pSequence->m_fDuration)) {
        m_fSeqTime = pSequence->m_fDuration;
    }

    m_eState = STATE_PLAYING;
    return fOldTime;
}
