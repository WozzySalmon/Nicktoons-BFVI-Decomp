#ifndef TOSHI_TMODELSCENEOBJECT_H
#define TOSHI_TMODELSCENEOBJECT_H

#include "toshi/TTransformObject.h"

class TManagedModel;
class TModelInstance;

// A model instance placed in the world (0xE0 bytes), made by
// TManagedModel::CreateSceneObject: OpenBarnyard's TSceneObject (there with
// the transform at 0x8 and a byte for the flags). Here TSceneObject is
// another class (a TObject, toshi/TVertexPoolResourceInterface.cpp), so the name is ours. The code is in src/toshi/TModelSceneObject.cpp.
class TModelSceneObject {
public:
    enum FLAGS {
        FLAGS_SKELETON_UPDATE = 1,
        FLAGS_DISTANCE_CULLING = 2,
        FLAGS_OPACITY = 4,
        FLAGS_HAS_INSTANCE = 8
    };

    TModelSceneObject();
    ~TModelSceneObject();

    TBOOL Create(TManagedModel *a_pModelRef);
    void DestroyModelInstance();
    void Update(TFLOAT a_fDeltaTime);
    TBOOL RenderIfVisible();
    void Delete();
    // OpenBarnyard's TSceneObject::EnableDistanceCulling.
    void EnableDistanceCulling() { m_eFlags |= FLAGS_DISTANCE_CULLING; }
    // The distances the object fades out between (OpenBarnyard's
    // m_vFadeDistances), with the reciprocal of the fade range.
    void SetFadeDistances(TFLOAT a_fStart, TFLOAT a_fEnd)
    {
        m_fFadeEnd = a_fEnd;
        m_fFadeStart = a_fStart;
        m_fFadeRangeInv = 1.0f / (a_fEnd - a_fStart);
    }

    // Below 1 it is see-through. The flags go through a local:
    // ATerrainInterface::CreateModelInstance sets another flag after it, and the
    // compiler would otherwise join the two.
    void SetOpacity(TFLOAT a_fOpacity)
    {
        TUINT32 eFlags = m_eFlags;
        eFlags |= FLAGS_OPACITY;
        m_eFlags = eFlags;
        m_fOpacity = a_fOpacity;
    }

    TBOOL IsSkeletonUpdateEnabled() const
    {
        TBOOL bEnabled = TFALSE;
        if (m_eFlags & FLAGS_SKELETON_UPDATE)
            bEnabled = TTRUE;
        return bEnabled;
    }

    TManagedModel *m_pModelRef;         // 0x0
    TModelInstance *m_pModelInstance;   // 0x4
    TTransformObject m_TransformObject; // 0x10
    TUINT32 m_eFlags;                   // 0xC0
    TINT8 m_aTextureStages[4];          // 0xC4
    TUINT8 m_aTextureAlphas[4];         // 0xC8
    TFLOAT m_fFadeStart;                // 0xCC
    TFLOAT m_fFadeEnd;                  // 0xD0
    TFLOAT m_fFadeRangeInv;             // 0xD4
    TFLOAT m_fOpacity;                  // 0xD8
    TFLOAT m_fShadeCoeff;               // 0xDC
};

#endif
