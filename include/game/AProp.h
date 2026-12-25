#ifndef GAME_APROP_H
#define GAME_APROP_H

#include "game/AVisibleEntity.h"
#include "game/ATriggerUtil.h"

class TAnimation;
class ACollisionObject;

// The base of the level's props (0x140 bytes).
class AProp : public AVisibleEntity, public ATriggerUtil {
    TDECLARE_CLASS();

public:
    AProp() __asm__("__5AProp");
    virtual ~AProp();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Create();
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void SetPosition(const TVector4 &a_rcVec);
    virtual void SetMatrix(const TMatrix44 &a_rcMatrix);
    virtual ACollisionObject *GetCollisionObject();
    virtual void SetBBox(TVector4 a_oVec);
    virtual TVector4 GetBasePosition();
    virtual TINT GetTargettingPriority();
    virtual const TCHAR *GetModelName();
    // Gives the prop a mesh, the first time.
    virtual void SetMesh(const TCHAR *a_szMesh);

    TINT CreateManualAnimation(const TCHAR *a_szName);
    // Plays an animation from a_fStart on (-1: from its end).
    TAnimation *AddManualAnimation(TINT a_iAnim, TFLOAT a_fStart, TFLOAT a_fTime, TFLOAT a_fBlendIn, TFLOAT a_fBlendOut);
    // Whether that animation has ended; it then stops it.
    TBOOL IsManualAnimationFinished(TINT a_iAnim);
    void KillManualAllAnimations();
    // The animation played last while it is under way, or TNULL.
    TAnimation *GetPlayingManualAnimation();
    // Makes the collision object, from the model's meshes if it has any.
    void CreateCollisionObject();

    const TCHAR *m_szMesh;       // 0x130: only while the mesh is loaded
    TINT m_iLastAnimation;              // 0x134: the animation played last
    ACollisionObject *m_pCollisionObject;     // 0x138: its collision object
    TINT m_iHasMesh;              // 0x13C: 1 when it has its mesh
};

#endif
