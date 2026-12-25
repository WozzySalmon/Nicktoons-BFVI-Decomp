#ifndef GAME_AMODELINSTANCE_H
#define GAME_AMODELINSTANCE_H

#include "toshi/T2DList.h"
#include "toshi/TVector4.h"

class TMatrix44;
class TModelAnimInterface;
class AModel;
class ASoundBreakpointComponent;
class ACollisionModelInstance;
class ABreakpointComponent;
class TModelSceneObject;

// A model in the world (0x70 bytes): the scene object that draws it, its
// animations, its collision meshes and its light. Code in
// game/AModelInstance.cpp.
class AModelInstance : public T2DList<AModelInstance>::Node {
public:
    // m_uiFlags
    enum {
        FLAG_Visible = 0x1,
        FLAG_FacesCamera = 0x2,
        FLAG_OwnLight = 0x4,    // m_uiLightColour and m_vLightDirection
        FLAG_OwnAmbient = 0x8,  // m_uiAmbientColour
        FLAG_RenderOnLoadingScreen = 0x10,
        FLAG_WorldShader = 0x20,
        FLAG_SkinShader = 0x40,
        FLAG_FindShader = 0x100, // which of the two it is
        FLAG_OtherMaterial = 0x200,
        FLAG_NoAnimation = 0x800,
        FLAG_CanRender = 0x1000,
        FLAG_DrawnLater = 0x2000
    };

    AModelInstance(AModel *a_pModel, TBOOL a_bSounds);
    virtual ~AModelInstance();

    void SetUseOwnLight(TBOOL a_bFlag);
    void SetUseOwnAmbient(TBOOL a_bFlag);
    void GetMatrix(TMatrix44 &a_rOut);
    // Draws it.
    void Render();
    void UpdateAnimation(TFLOAT a_fDeltaTime);
    void Update(TFLOAT a_fDeltaTime) TSTRIPPED;
    void SetPosition(const TVector4 &a_rcPosition);
    void GetPosition(TVector4 &a_rvPosition);
    // Turns it to the camera, if it is one of those.
    void UpdateFacing();
    // Removed by the linker: only its 0.0f is left.
    TBOOL HasFacingAngle() const TSTRIPPED;
    void FaceCamera();
    void SetLightDirection(const TVector4 &a_rcDirection);
    void SetLightColour(TUINT32 a_uiColour);
    void SetAmbientColour(TUINT32 a_uiColour);
    TBOOL CullAndRender(TModelSceneObject *a_pSceneObject);
    // Give the renderer the model's own light, or the world's.
    void ApplyOwnLight();
    void ApplyWorldLight();
    void ApplyOwnAmbient();
    void ApplyWorldAmbient();
    void SetMatrix(const TMatrix44 &a_rcMatrix);
    TINT GetNode(const TCHAR *a_szBone);
    // A bone's matrix in the model, and in the world.
    void GetScaledBoneTransform(TINT a_iNode, TMatrix44 *a_pMatrix);
    void GetBoneMatrix(TINT a_iNode, TMatrix44 *a_pMatrix);
    // Takes the scene object, and deletes it.
    void SetSceneObject(TModelSceneObject *a_pSceneObject);
    void ReleaseSceneObject();
    void SetVisible(TBOOL a_bVisible) TSTRIPPED;
    TBOOL IsVisible() const TSTRIPPED;
    TBOOL IsFlagged(TUINT a_uiFlag) const TSTRIPPED;
    TBOOL IsRenderable() const TSTRIPPED;

    TUINT32 m_uiLightColour;        // 0x8
    TUINT32 m_uiAmbientColour;      // 0xC
    TVector4 m_vFacing;             // 0x10: the axis it turns around, or none
    TVector4 m_vScale;              // 0x20 (w 1.0f)
    TVector4 m_vLightDirection;     // 0x30
    TFLOAT m_fFacingAngle;          // 0x40
    AModel *m_pModel;          // 0x44
    TModelAnimInterface *m_pAnimInterface;  // 0x48
    TModelSceneObject *m_pSceneObject;         // 0x4C
    ACollisionModelInstance *m_pCollisionInstance;         // 0x50
    ASoundBreakpointComponent *m_pSoundBreakpoints;         // 0x54
    ABreakpointComponent *m_pBreakpoints;         // 0x58
    TUINT16 m_uiFlags;              // 0x5C
};

inline void AModelInstance::Update(TFLOAT a_fDeltaTime)
{
    if (m_pSceneObject != TNULL)
        UpdateAnimation(a_fDeltaTime);
}

inline void AModelInstance::SetVisible(TBOOL a_bVisible)
{
    if (a_bVisible)
        m_uiFlags |= FLAG_Visible;
    else
        m_uiFlags &= ~FLAG_Visible;
}

// The same scale on all axes. Not a member: AModelInstance.cpp, which has a copy
// of every inline member's constants, has none for this 1.0f.
inline void SetScale(AModelInstance *a_pInstance, TFLOAT a_fScale) { a_pInstance->m_vScale.Set(a_fScale, a_fScale, a_fScale, 1.0f); }
inline TBOOL AModelInstance::IsFlagged(TUINT a_uiFlag) const { return (m_uiFlags & a_uiFlag) != 0; }
inline TBOOL AModelInstance::IsVisible() const { return IsFlagged(FLAG_Visible); }
inline TBOOL AModelInstance::IsRenderable() const { return m_pSceneObject != TNULL && IsFlagged(FLAG_Visible) && IsFlagged(FLAG_CanRender); }

#endif
