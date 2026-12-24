#ifndef GAME_ASAVAGECABBAGELEAVES_H
#define GAME_ASAVAGECABBAGELEAVES_H

#include "game/ABaseEntity.h"
#include "game/AModelFXBreakpointComponent.h"

class ASavageCabbage;

// One of the three rings of leaves around the savage cabbage (0x150 bytes).
// Code in game/ASavageCabbageLeaves.cpp.
class ASavageCabbageLeaves : public ABaseEntity {
    TDECLARE_CLASS();

public:
    // The states; each has an animation.
    enum STATE {
        STATE_Open30,
        STATE_Open30Loop,
        STATE_Open60,
        STATE_Open60Loop,
        STATE_Open100,
        STATE_Open100Loop,
        STATE_Closing,
        STATE_Closed,
        STATE_Shake,
        STATE_Munch,
        NUM_STATES
    };

    ASavageCabbageLeaves(ASavageCabbage *a_pOwner = TNULL);
    virtual ~ASavageCabbageLeaves();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void SetVisible(TBOOL a_bVisible);
    virtual void SetPosition(const TVector4 &a_rcPosition);
    virtual void SetMatrix(const TMatrix44 &a_rcMatrix);
    virtual void PreRenderUpdate();
    virtual ACollisionObject *GetCollisionObject() { return m_pCollision; }
    virtual void SetBBox(TVector4 a_vHalfSize);
    virtual void OnLeaveState(TINT a_iState);
    virtual void OnEnterState(TINT a_iState);
    // Which ring: 0 is the inner one.
    virtual void CreateRing(TINT a_iRing);

    // The next step of opening.
    void OpenMore();
    void Close();
    void Shake();
    void StopShaking();
    void Munch();
    void StopMunching();

private:
    void UpdateState(TFLOAT a_fDeltaTime);

    TINT m_aiAnimations[NUM_STATES]; // 0x90
    ASavageCabbage *m_pOwner;        // 0xB8
    TINT m_iRing;                    // 0xBC
    AEntityModelComponent *m_pModel; // 0xC0
    ACollisionObject *m_pCollision;      // 0xC4
    AModelFXBreakpointComponent m_oFX;              // 0xC8
};

#endif
