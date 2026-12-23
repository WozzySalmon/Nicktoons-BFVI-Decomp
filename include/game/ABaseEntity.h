#ifndef GAME_ABASEENTITY_H
#define GAME_ABASEENTITY_H

#include "game/AEntityIOPacket.h"
#include "game/TUnk7F0C7868.h"
#include "game/TUnk7F0CFlags.h"
#include "game/TUnk7F0C57D4Type.h"
#include "toshi/T2DList.h"
#include "game/TUnk7F0C57D4Type.h"
#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "toshi/T2Map.h"
#include "toshi/TVector4.h"

class AEntityParams;
class TUnk7F082750;
class APathfindingComponent;
class AEntityModelComponent;
class AEntityPoseController;
class AEntityStateComponent;
struct TUnk7F0C6A88Item;

class ABaseEntity : public TObject, public T2DList<ABaseEntity>::Node {
    TDECLARE_CLASS();

public:
    ABaseEntity() __asm__("fn_7F0C1E34");
    virtual ~ABaseEntity();

    virtual void Tick(TFLOAT a_fValue) __asm__("fn_7F0C210C");
    virtual void OnLODChanging(TINT a_iUnk) __asm__("OnLODChanging__11ABaseEntityi");
    virtual void Create() __asm__("fn_7F0C211C");
    virtual void PostCreate() __asm__("PostCreate__11ABaseEntity");
    virtual void Destroy() __asm__("Destroy__11ABaseEntity");
    virtual void OnDataLoad() __asm__("OnDataLoad__11ABaseEntity");
    virtual void ProcessParams(AEntityParams *a_pProperties) __asm__("fn_7F0C23A4");
    virtual TFLOAT GetAnimationSpeed() __asm__("fn_7F0C27FC");
    virtual void SetVisible(TBOOL a_bValue) __asm__("fn_7F0C2808");
    virtual void SetPosition(const TVector4 &a_rVec) __asm__("fn_7F0C2838");
    virtual void SetFacing(const TVector4 &a_rcFacing) __asm__("fn_7F0C2870");
    virtual void SetMatrix(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0C289C");
    // The entity's components: its model, ...
    virtual AEntityModelComponent *GetModelComponent() __asm__("GetModelComponent__11ABaseEntity");
    virtual AEntityPoseController *GetPoseController() __asm__("GetPoseController__11ABaseEntity");
    // The path finding (OpenToshi's GetPathfinding), or TNULL.
    virtual APathfindingComponent *GetPathfinding() __asm__("GetPathfinding__11ABaseEntity");
    virtual AEntityStateComponent *GetStateComponent() __asm__("GetStateComponent__11ABaseEntity");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual TVector4 GetReactionForce(void *a_pUnk, ABaseEntity *a_pEntity) __asm__("fn_7F0C293C");
    virtual void OnTouched(void *a_pEntity, void *a_pPosition, void *a_pNormal);
    virtual void PreRenderUpdate() __asm__("PreRenderUpdate__11ABaseEntity");
    virtual TUnk7F082750 *GetCollisionObject() __asm__("GetCollisionObject__11ABaseEntity");
    virtual TFLOAT GetStepUpHeight() __asm__("fn_7F0C297C");
    virtual TINT HandleFallenThroughWorld() __asm__("HandleFallenThroughWorld__11ABaseEntity");
    virtual void SetBBox(TVector4 a_oVec) __asm__("fn_7F0C2284");
    virtual TVector4 GetBasePosition() __asm__("fn_7F0C29C4");
    virtual TINT Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual TINT Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual TFLOAT Unk7F0C29A0() __asm__("fn_7F0C29A0");
    virtual TINT Unk7F0C29AC() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual TINT Unk7F0C29B4() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual TBOOL Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void OnLeaveState(TINT a_iState) __asm__("OnLeaveState__11ABaseEntityi");
    virtual void OnEnterState(TINT a_iState) __asm__("OnEnterState__11ABaseEntityi");

    TINT GetState() const TSTRIPPED;
    // How long it has been in the state.
    TFLOAT GetTimeInState() const TSTRIPPED;
    const TMatrix44 &GetTransform() const TSTRIPPED;
    const TVector4 &GetPosition() const TSTRIPPED;
    const TVector4 &GetHalfSize() const TSTRIPPED;
    // The entity's flags (their table is somewhere else). Read as a plain
    // number: through the struct ProDG schedules the code around it
    // differently from the original.
    TUINT GetFlags() const TSTRIPPED;
    TBOOL IsFlagged(TUINT a_uiFlag) const TSTRIPPED;
    void AddFlags(TUINT a_uiFlags) TSTRIPPED;
    // Whether it waits for an event (m_pUnk74).
    TBOOL HasUnlockEvent() const TSTRIPPED;
    // What its collision queries look for.
    TINT GetCollisionMask() const TSTRIPPED;
    // The data of its type; each class has its own layout.
    void *GetTypeData() const TSTRIPPED;
    // How detailed it is, by how far away it is: 0x200, 0x400 or 0x800.
    void SetLOD(TINT a_iLOD) TSTRIPPED;
    // Gives it an ID and enters it in the table.
    void SetID(TINT a_iID) TSTRIPPED;

    // Orders the entities' names (ignoring upper and lower case).
    struct NameComparator {
        static TINT Compare(const TString8 &a_rFirst, const TString8 &a_rSecond) { return a_rFirst.CompareNoCase(a_rSecond, -1); }
    };
    typedef T2Map<TString8, TINT, NameComparator> NameMap;

    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    void Unk7F0C2134(TINT a_iUnk) __asm__("fn_7F0C2134");
    // Whether the state's animations have ended.
    TBOOL Unk7F0C21CC() __asm__("fn_7F0C21CC");
    TBOOL Unk7F0C2228() __asm__("fn_7F0C2228");
    void Unk7F0C2360() __asm__("fn_7F0C2360");

    // The entities by their ID, and the IDs of the ones with a name.
    static ABaseEntity *sm_EntityHash[1024] __asm__("lbl_8007C5F8");
    static NameMap sm_oNameMap __asm__("lbl_800CD3E4");

    TINT16 m_iUnk0C; // the state
    TINT16 m_iUnk0E; // the ID
    TMatrix44 m_oMatrix;
    TVector4 m_oVec50;
    TINT m_iUnk60;
    TUINT m_uiSearch; // 0x64: the last search of the grid that found it
    TFLOAT m_fUnk68;
    TFLOAT m_fUnk6C; // how long it has been in the state
    TUnk7F0CFlags *m_pFlags;
    // The event that must have happened before it can be used.
    TString8 *m_pUnk74;
    TUnk7F0C57D4Type *m_pUnk78; // its type
    TUnk7F0C6A88Item *m_pGridItems; // the first of its places in the grid
    TUnk7F0C7868::Cube *m_pOctreeCube; // where it is in the octree
};

inline TINT ABaseEntity::GetState() const { return m_iUnk0C; }
inline TFLOAT ABaseEntity::GetTimeInState() const { return m_fUnk6C; }
inline const TMatrix44 &ABaseEntity::GetTransform() const { return m_oMatrix; }
inline const TVector4 &ABaseEntity::GetPosition() const { return GetTransform().GetTranslation(); }
inline const TVector4 &ABaseEntity::GetHalfSize() const { return m_oVec50; }
inline TUINT ABaseEntity::GetFlags() const { return *(TUINT *)m_pFlags; }
inline TBOOL ABaseEntity::IsFlagged(TUINT a_uiFlag) const { return (GetFlags() & a_uiFlag) != 0; }
inline void ABaseEntity::AddFlags(TUINT a_uiFlags) { *(TUINT *)m_pFlags |= a_uiFlags; }
inline TBOOL ABaseEntity::HasUnlockEvent() const { return m_pUnk74 != TNULL; }
inline void *ABaseEntity::GetTypeData() const { return m_pUnk78->m_pUnk14; }
inline TINT ABaseEntity::GetCollisionMask() const { return m_iUnk60; }
inline void ABaseEntity::SetLOD(TINT a_iLOD)
{
    if ((GetFlags() & 0xE00) != a_iLOD)
        OnLODChanging(a_iLOD);
    m_pFlags->m_uFlags &= ~0xE00;
    m_pFlags->m_uFlags |= a_iLOD | 0x1000;
}

inline void ABaseEntity::SetID(TINT a_iID)
{
    if (m_iUnk0E >= 0)
        sm_EntityHash[m_iUnk0E] = TNULL;
    m_iUnk0E = a_iID;
    sm_EntityHash[a_iID] = this;
}

// The inline virtual functions. The compiler writes them out in
// ABaseEntity's own file only, in this order; the last one can't be inside the
// class, or it would come between the others.
inline void ABaseEntity::OnLODChanging(TINT a_iLOD) {}
inline void ABaseEntity::PostCreate() {}
inline void ABaseEntity::OnDataLoad() {}
inline TFLOAT ABaseEntity::GetAnimationSpeed() { return 1.0f; }

inline void ABaseEntity::SetVisible(TBOOL a_bValue)
{
    if (a_bValue)
        m_pFlags->m_uFlags |= 0x4;
    else
        m_pFlags->m_uFlags &= ~0x4;
}

inline void ABaseEntity::SetPosition(const TVector4 &a_rcPosition)
{
    (TVector4 &)m_oMatrix.m_f41 = a_rcPosition;
    m_pFlags->m_uFlags |= 0x8000;
}

inline void ABaseEntity::SetFacing(const TVector4 &a_rcFacing)
{
    m_oMatrix.LookAtDirection(a_rcFacing, TVector4::VEC_NEGY);
}

inline void ABaseEntity::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    m_oMatrix = a_rcMatrix;
    m_pFlags->m_uFlags |= 0x8000;
}

inline AEntityModelComponent *ABaseEntity::GetModelComponent() { return TNULL; }
inline AEntityPoseController *ABaseEntity::GetPoseController() { return TNULL; }
inline APathfindingComponent *ABaseEntity::GetPathfinding() { return TNULL; }
inline AEntityStateComponent *ABaseEntity::GetStateComponent() { return TNULL; }
inline void ABaseEntity::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) {}
inline TVector4 ABaseEntity::GetReactionForce(void *a_pUnk, ABaseEntity *a_pEntity) { return TVector4::VEC_ZERO; }
inline void ABaseEntity::OnTouched(void *a_pEntity, void *a_pPosition, void *a_pNormal) {}
inline void ABaseEntity::PreRenderUpdate() {}
inline TUnk7F082750 *ABaseEntity::GetCollisionObject() { return TNULL; }
inline TFLOAT ABaseEntity::GetStepUpHeight() { return 0.3f; }
inline TINT ABaseEntity::HandleFallenThroughWorld() { return 0; }
inline TINT ABaseEntity::Unk7F0C2990() { return 0; }
inline TINT ABaseEntity::Unk7F0C2998() { return 1; }
inline TFLOAT ABaseEntity::Unk7F0C29A0() { return 2.5f; }
inline TINT ABaseEntity::Unk7F0C29AC() { return 0; }
inline TINT ABaseEntity::Unk7F0C29B4() { return 1; }
inline void ABaseEntity::OnLeaveState(TINT a_iState) {}
inline void ABaseEntity::OnEnterState(TINT a_iState) {}

inline TVector4 ABaseEntity::GetBasePosition()
{
    TVector4 vPosition = GetPosition();
    vPosition.y -= m_oVec50.y;
    return vPosition;
}

#endif
