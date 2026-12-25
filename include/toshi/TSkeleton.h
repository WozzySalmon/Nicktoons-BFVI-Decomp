#ifndef TOSHI_TSKELETON_H
#define TOSHI_TSKELETON_H

#include "toshi/Defines.h"
#include "toshi/TQList.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "toshi/TKeyframeLibraryManager.h"

class TFile;
class TSkeleton;
class TSkeletonInstance;

struct TAnimQuaternionKey {
    TINT16 x, y, z, w;
};
struct TAnimTranslationKey {
    TINT16 x, y, z;
};

// The name of a keyframe library, sequence or bone, with its length (0x20
// bytes). The class has a made-up name.
class TSkeletonName {
public:
    enum { MAXLENGTH = 30 };

    void Set(const TCHAR *a_szName, TINT a_iLength);
    TBOOL IsEqual(const TCHAR *a_szName, TINT a_iLength)
    {
        return m_iLength == (TUINT8)a_iLength ? TStringManager::String8CompareNoCase(m_szName, a_szName, a_iLength) == 0 : TFALSE;
    }

    TUINT8 m_iLength;   // 0x0
    TCHAR m_szName[31]; // 0x1
};

class TKeyframeLibrary : public TQList<TKeyframeLibrary>::TNode {
public:
    // A library's description in its file (OpenBarnyard's TTRBHeader).
    struct FileHeader {
        TCHAR m_szName[16];      // 0x0
        TVector3 m_SomeVector;   // 0x10
        TINT m_iNumTranslations; // 0x1C
        TINT m_iNumQuaternions;  // 0x20
        TINT m_iNumScales;       // 0x24
    };

    TBOOL IsName(const TCHAR *a_szName)
    {
        TUINT8 uiLength = TStringManager::String8Length(a_szName);
        return m_Name.m_iLength == uiLength ? TStringManager::String8CompareNoCase(m_Name.m_szName, a_szName, m_Name.m_iLength) == 0 : TFALSE;
    }

    TKeyframeLibrary();

    static TKeyframeLibrary *CreateFromData(const TCHAR *a_szName, TINT a_iNumTranslations, TINT a_iNumQuaternions, TINT a_iNumScales, const TVector3 &a_rcSomeVector);
    void Delete();

    void SetName(const TCHAR *a_szName) { m_Name.Set(a_szName, TStringManager::String8Length(a_szName)); }

    static TVector4 ms_vTranslationScale __asm__("_9TSkeleton.ms_vTranslationScale");

    TSkeletonName m_Name;                 // 0x8
    TVector3 m_SomeVector;                // 0x28
    TINT m_iReferenceCount;               // 0x34
    TINT m_iNumTranslations;              // 0x38
    TINT m_iNumQuaternions;               // 0x3C
    TINT m_iNumScales;                    // 0x40
    TINT m_iTranslationSize;              // 0x44
    TINT m_iQuaternionSize;               // 0x48
    TINT m_iScaleSize;                    // 0x4C
    TAnimTranslationKey *m_pTranslations; // 0x50
    TAnimQuaternionKey *m_pQuaternions;   // 0x54
    TFLOAT *m_pScales;                    // 0x58
};

class TKeyframeLibraryInstance {
public:
    TKeyframeLibrary *CreateEx(TKeyframeLibrary *a_pLibrary, TINT a_iTKeyCount, TINT a_iQKeyCount, TINT a_iSKeyCount, TINT a_iTBaseIndex, TINT a_iQBaseIndex, TINT a_iSBaseIndex);
    void Destroy();

    TKeyframeLibrary *m_pLibrary;         // 0x0
    TINT m_iTBaseIndex;                   // 0x4
    TINT m_iQBaseIndex;                   // 0x8
    TINT m_iSBaseIndex;                   // 0xC
    TINT m_iTKeyCount;                    // 0x10
    TINT m_iQKeyCount;                    // 0x14
    TINT m_iSKeyCount;                    // 0x18
    TAnimTranslationKey *m_pTranslations; // 0x1C
    TAnimQuaternionKey *m_pQuaternions;   // 0x20
    TFLOAT *m_pScales;                    // 0x24
};

// A bone's keys in a sequence, as in OpenBarnyard: each key is its time
// (0-65535 over the sequence's length), its quaternion's index and, if the
// translation is animated, its translation's index.
class TSkeletonSequenceBone {
public:
    TFLOAT GetKeyPair(TUINT16 a_uiTime, TUINT16 &a_rCurrentKey, TUINT16 &a_rLerpFromIndex, TUINT16 &a_rLerpToIndex);

    TUINT16 *GetKey(TUINT16 a_uiIndex) const { return (TUINT16 *)(m_pKeys + a_uiIndex * m_uiKeySize); }
    TBOOL IsTranslateAnimated() const { return m_eFlags & 1; }
    TBOOL IsOverlayAnimated() const { return m_eFlags & 2; }

    TUINT8 m_eFlags;    // 0x0: 1 = translate animated
    TUINT8 m_uiKeySize; // 0x1: in bytes
    TUINT16 m_iNumKeys; // 0x2
    TUINT8 *m_pKeys;    // 0x4
};

class TSkeletonSequence {
public:
    TBOOL IsOverlay() const { return m_eFlags & 1; }
    TFLOAT GetDuration() const { return m_fDuration; }
    TSkeletonSequenceBone *GetBone(TINT a_iBone) const { return &m_pSeqBones[a_iBone]; }

    TSkeletonName m_Name;               // 0x0
    TUINT16 m_eFlags;                   // 0x20: 1 = overlay
    TUINT16 m_eMode;                    // 0x22: 0 looped
    TINT m_iNumUsedBones;               // 0x24
    TFLOAT m_fDuration;                 // 0x28
    TSkeletonSequenceBone *m_pSeqBones; // 0x2C
};

class TSkeletonBone {
public:
    TQuaternion m_Rotation;   // 0x0
    TMatrix44 m_Transform;    // 0x10
    TMatrix44 m_TransformInv; // 0x50
    TSkeletonName m_Name;     // 0x90
    TINT16 m_iParentBone;     // 0xB0: -1 for a root bone
    TVector3 m_Position;      // 0xB4
};

class TSkeleton {
public:
    TINT GetAutoBoneCount() const { return (TINT16)(m_iBoneCount - m_iManualBoneCount); }
    TSkeletonBone *GetBone(TINT a_iBone) { return &m_pBones[a_iBone]; }
    TSkeletonSequence *GetSequence(TINT a_iSequence) { return &m_pSequences[a_iSequence]; }

    TBOOL Relocate(void *a_pOrigin);
    void Delete();
    TSkeletonInstance *CreateInstance(TBOOL a_bSetBasePose);
    TINT GetBoneID(const TCHAR *a_szBoneName, TINT a_iLength);
    TINT GetSequenceID(const TCHAR *a_szSequenceName, TINT a_iLength);

    TINT16 m_iBoneCount;                           // 0x0
    TINT16 m_iManualBoneCount;                     // 0x2
    TINT16 m_iSequenceCount;                       // 0x4
    TINT16 m_iAnimationMaxCount;                   // 0x6
    TINT16 m_iInstanceCount;                       // 0x8
    TKeyframeLibraryInstance m_KeyLibraryInstance; // 0xC
    TSkeletonBone *m_pBones;                       // 0x34
    TSkeletonSequence *m_pSequences;               // 0x38
};

// The rotation and position of a bone while TSkeletonInstance::UpdateState
// blends the animations; only the final matrix stays in the instance.
struct TSkeletonBoneState {
    TQuaternion m_Rotation; // 0x0
    TVector3 m_Position;    // 0x10
    TINT m_iUnused1C;          // 0x1C
};

class TAnimation : public TQList<TAnimation>::TNode {
public:
    void SetMatrix(const TMatrix44 &a_rcMatrix) __asm__("SetMatrix__14AModelInstanceRC9TMatrix44");
    TINT GetNode(const TCHAR *a_szName) __asm__("GetNode__14AModelInstancePCc");
    void GetBoneMatrix(TINT a_iNode, TMatrix44 *a_pMatrix) __asm__("GetBoneMatrix__14AModelInstanceiP9TMatrix44");
    enum {
        Flags_Active = 1,
        Flags_Managed = 2,
        Flags_UpdateStateOnRemove = 8,
    };
    enum {
        STATE_BLENDING_IN,
        STATE_PLAYING,
        STATE_BLENDING_OUT,
    };

    TAnimation() { m_eFlags = 0; }

    TSkeletonInstance *GetSkeletonInstance() const { return m_pSkeletonInstance; }
    TINT GetSequence() const { return m_iSeqID; }
    TFLOAT GetSpeed() const { return m_fSpeed; }
    TFLOAT GetTotalTime() const { return m_fTotalTime; }
    TFLOAT GetSeqTime() const { return m_fSeqTime; }

    TSkeletonSequence *GetSequencePtr() const;
    // How long its sequence is.
    TFLOAT GetDuration() const;

    TBOOL UpdateTime(TFLOAT a_fDeltaTime);
    TBOOL IsFinishing(TFLOAT a_fDeltaTime) const;
    TBOOL SetUpdateStateOnRemove(TBOOL a_bUpdateState);
    void RemoveAnimation(TFLOAT a_fBlendOutSpeed);
    TFLOAT SetWeight(TFLOAT a_fWeight);
    TFLOAT SetDestWeight(TFLOAT a_fDestWeight, TFLOAT a_fBlendInSpeed);
    TFLOAT SetTime(TFLOAT a_fTime);

    TUINT16 *GetBones() { return (TUINT16 *)(this + 1); }
    TUINT16 *GetBone(TINT a_iIndex) { return &((TUINT16 *)(this + 1))[a_iIndex]; }

    TSkeletonInstance *m_pSkeletonInstance; // 0x8
    TINT16 m_iSeqID;                        // 0xC
    TUINT16 m_eFlags;                       // 0xE
    TINT16 m_iUnused10;                         // 0x10
    TINT m_eState;                          // 0x14
    TFLOAT m_fSpeed;                        // 0x18
    TFLOAT m_fWeight;                       // 0x1C
    TFLOAT m_fDestWeight;                   // 0x20
    TFLOAT m_fTotalTime;                    // 0x24
    TFLOAT m_fSeqTime;                      // 0x28
    TFLOAT m_fBlendInSpeed;                 // 0x2C
    TFLOAT m_fBlendOutSpeed;                // 0x30
};

class TSkeletonInstance {
public:
    enum {
        FLAGS_UPDATE_STATE = 1,
    };

    TSkeletonInstance(TSkeleton *a_pSkeleton, TUINT32 a_iSize)
        : m_eFlags(0), m_iSize(a_iSize), m_pSkeleton(a_pSkeleton), m_iBaseAnimationCount(m_iOverlayAnimationCount = 0)
    {
    }

    void Delete();

    TSkeleton *GetSkeleton() const { return m_pSkeleton; }

    TAnimation *AddAnimation(TINT16 a_iSequenceIndex, TFLOAT a_fDestWeight, TFLOAT a_fBlendInSpeed);
    TAnimation *AddManagedAnimation(TINT16 a_iSequenceIndex, TFLOAT a_fDestWeight, TFLOAT a_fBlendInSpeed, TFLOAT a_fBlendOutSpeed);
    TAnimation *AddAnimationFull(TINT16 a_iSequenceIndex, TFLOAT a_fDestWeight, TFLOAT a_fBlendInSpeed, TFLOAT a_fBlendOutSpeed, TUINT32 a_uiFlags);
    void RemoveAnimation(TAnimation *a_pAnimation, TFLOAT a_fBlendOutSpeed);
    void RemoveAllAnimations(TFLOAT a_fBlendOutSpeed);
    TAnimation *GetAnimation(TINT16 a_iSeqId);
    TINT GetAnimationCount() const { return m_iBaseAnimationCount + m_iOverlayAnimationCount; }
    void UpdateTime(TFLOAT a_fDeltaTime);
    void UpdateState(TBOOL a_bForceUpdate);
    void SetStateFromBasePose();
    TMatrix44 &GetBoneTransformCurrent(TINT a_iBone, TMatrix44 &a_rOutTransform);
    const TMatrix44 &GetBoneTransformCurrent(TINT a_iBone);
    TINT GetBoneID(const TCHAR *a_szBoneName);

    TUINT32 m_eFlags;                       // 0x0
    TUINT32 m_iSize;                        // 0x4
    TSkeleton *m_pSkeleton;                 // 0x8
    TUINT16 m_iBaseAnimationCount;          // 0xC
    TUINT16 m_iOverlayAnimationCount;       // 0xE
    TQList<TAnimation> m_BaseAnimations;    // 0x10
    TQList<TAnimation> m_OverlayAnimations; // 0x18
    TQList<TAnimation> m_FreeAnimations;    // 0x20
    TMatrix44 *m_pBones;                    // 0x28
    TAnimation *m_pAnimations;              // 0x2C
    TFLOAT m_fTotalWeight;                  // 0x30
    TINT m_iLastUpdateTimeFrame;            // 0x34
    TINT m_iLastUpdateStateFrame;           // 0x38
    TINT m_iUnused3C;                          // 0x3C
};

inline TFLOAT TAnimation::GetDuration() const
{
    TINT iSequence = m_iSeqID;
    return m_pSkeletonInstance->m_pSkeleton->GetSequence(iSequence)->GetDuration();
}

inline TSkeletonSequence *TAnimation::GetSequencePtr() const
{
    return m_pSkeletonInstance->m_pSkeleton->GetSequence(m_iSeqID);
}

#endif
