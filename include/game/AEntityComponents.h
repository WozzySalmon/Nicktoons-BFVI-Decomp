#ifndef GAME_AENTITYCOMPONENTS_H
#define GAME_AENTITYCOMPONENTS_H

#include "game/AEntityComponent.h"
#include "game/AEntityModelComponent.h"

class AAnimationPose;
class AAnimationPoseList;
class AFXCompositionInstance;
class TMatrix44;
class TTRB;

// The other components of a visible entity, OpenToshi's.

// Plays the pose or animation of the entity's state (0x24 bytes): follows its
// state and starts what the pose map ("Main") has for it. Code in
// game/AEntityPoseController.cpp.
class AEntityPoseController : public AEntityComponent {
public:
    enum POSETYPE {
        POSETYPE_Anim,
        POSETYPE_Pose,
        POSETYPE_None
    };

    // What a state plays (0x10 bytes).
    struct StatePose {
        TINT m_iPose;             // 0x0: a pose, < 0 for an animation
        TFLOAT m_fMult;           // 0x4: the speed
        TINT m_iAnim;             // 0x8: found when it is first used
        const TCHAR *m_szAnimName; // 0xC
    };

    struct PoseMap {
        TINT m_iNumStates;     // 0x0
        StatePose *m_pStates;  // 0x4
    };

    AEntityPoseController(ABaseEntity *a_pEntity, AAnimationPoseList *a_pPoseInformation);
    virtual ~AEntityPoseController();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void SetPoseForState(TINT a_iCurState, TINT a_iNewState);
    TINT GetPoseForState(TINT a_iState, TINT &a_rOutID, TFLOAT &a_rOutMult);
    // How long the animation of a state is.
    TFLOAT GetPoseLength(TINT a_iState);
    void SetStateDirty();
    // Forgets what is playing, so that the next state starts its pose anew.
    void SetNoBlend(TBOOL a_bNoBlend) TSTRIPPED;
    void ClearPose() TSTRIPPED;

    TINT m_iCurrentState;                   // 0xC: the state the pose was set for
    TINT m_iCurrentPose;                    // 0x10
    TINT m_iCurrentAnim;                    // 0x14
    AAnimationPoseList *m_pPoseInformation; // 0x18
    TTRB *m_pPoseMap;                       // 0x1C
    TBOOL m_bNoBlend;                       // 0x20
};

inline void AEntityPoseController::SetNoBlend(TBOOL a_bNoBlend) { m_bNoBlend = a_bNoBlend; }
inline void AEntityPoseController::ClearPose()
{
    m_iCurrentAnim = -1;
    m_iCurrentPose = -1;
}

// The lengths of an entity's states and how long their animations blend (0x10
// bytes). Code in game/AEntityStateComponent.cpp.
class AEntityStateComponent : public AEntityComponent {
public:
    struct BlendTime {
        TINT m_iNewState; // 0x0
        TFLOAT m_fTime;   // 0x4
    };

    struct StateData {
        TFLOAT m_fLength;           // 0x0
        BlendTime *m_pBlendTimes;   // 0x4: from this state to others
        TINT m_iNumBlendTimes;      // 0x8
        TFLOAT m_fDefaultBlendTime; // 0xC
    };

    struct Header {
        StateData *m_pData; // 0x0
    };

    AEntityStateComponent(ABaseEntity *a_pEntity);
    virtual ~AEntityStateComponent();

    TFLOAT GetStateLength(TINT a_iState);
    TFLOAT GetStateAnimBlendTime(TINT a_iCurState, TINT a_iNewState);

    TTRB *m_pStateData; // 0xC
};

// Plays the effects of the breakpoints in a model's animations (0x7C bytes).
// Code in game/AFXBreakpointComponent.cpp.
class AFXBreakpointComponent : public AEntityComponent {
public:
    enum {
        MAX_ACTIVE_FX = 5,
        MAX_ATTACHED_FX = 10
    };

    // m_uiFlags
    enum {
        FXFLAG_Attached = 0x1, // follows the bone
        FXFLAG_Climbing = 0x2, // only for a kind of thing to climb
        FXFLAG_NoRotation = 0x4,
        FXFLAG_Surface = 0x8,  // only for a kind of ground
        FXFLAG_Decal = 0x10    // on the ground
    };

    // A breakpoint (0x18 bytes).
    struct FX {
        TINT16 m_iAnimationID;      // 0x0
        TINT16 m_iIndex;            // 0x2: in m_pCompositions
        const TCHAR *m_szAnimation; // 0x4
        TFLOAT m_fTime;             // 0x8
        const TCHAR *m_szComposition; // 0xC
        TINT m_iBone;               // 0x10: -1: where the owner is
        TUINT16 m_uiFlags;          // 0x14
        TINT16 m_iVariant;          // 0x16
    };

    // The "Main" symbol, or one with the model's name.
    struct Data {
        TINT m_iNumFX; // 0x0
        FX *m_pFX;     // 0x4
    };

    struct AttachedFX {
        AttachedFX() : m_pFX(TNULL), m_pComposition(TNULL) {}

        FX *m_pFX;                              // 0x0
        AFXCompositionInstance *m_pComposition; // 0x4
    };

    AFXBreakpointComponent(ABaseEntity *a_pEntity);
    virtual ~AFXBreakpointComponent();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void ResetComponent();
    virtual void SetVisible(TBOOL a_bVisible);

    void Initialize(const TCHAR *a_szModelName);
    void TriggerBreakpoint(FX *a_pFX);
    void UpdateBoneAttachedFX();
    // Turns a_rMatrix to the ground under it.
    void ComputeDecalMatrix(TMatrix44 &a_rMatrix);

    TTRB *m_pTRB;                            // 0xC
    AFXCompositionInstance *m_pCompositions; // 0x10: one for each FX
    Data *m_pData;                           // 0x14
    FX *m_apActiveFX[MAX_ACTIVE_FX];         // 0x18
    AttachedFX m_aAttached[MAX_ATTACHED_FX]; // 0x2C
};

#endif
