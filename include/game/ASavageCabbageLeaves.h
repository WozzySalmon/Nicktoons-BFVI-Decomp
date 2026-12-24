#ifndef GAME_ASAVAGECABBAGELEAVES_H
#define GAME_ASAVAGECABBAGELEAVES_H

#include "game/ABaseEntity.h"
#include "game/TUnk7F1648D0.h"

class ASavageCabbage;

// One of the three rings of leaves around the savage cabbage (0x150 bytes).
// Code in game/Unk7F0F758C.cpp.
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
    virtual void SetPosition(const TVector4 &a_rcPosition) __asm__("Unk7F0F7C00__20ASavageCabbageLeavesRC8TVector4");
    virtual void SetMatrix(const TMatrix44 &a_rcMatrix);
    virtual void PreRenderUpdate();
    virtual ACollisionObject *GetCollisionObject() { return m_pCollision; }
    virtual void SetBBox(TVector4 a_vHalfSize) __asm__("Unk7F0F7CD4__20ASavageCabbageLeavesG8TVector4");
    virtual void OnLeaveState(TINT a_iState) __asm__("Unk7F0F8058__20ASavageCabbageLeaves");
    virtual void OnEnterState(TINT a_iState);
    // Which ring: 0 is the inner one.
    virtual void CreateRing(TINT a_iRing) __asm__("Unk7F0F7738__20ASavageCabbageLeavesi");

    // The next step of opening.
    void OpenMore();
    void Close() __asm__("Unk7F0F7ECC__20ASavageCabbageLeaves");
    void Shake() __asm__("Unk7F0F7EFC__20ASavageCabbageLeaves");
    void StopShaking() __asm__("Unk7F0F7F20__20ASavageCabbageLeaves");
    void Munch() __asm__("Unk7F0F7F50__20ASavageCabbageLeaves");
    void StopMunching() __asm__("Unk7F0F7F74__20ASavageCabbageLeaves");

private:
    void UpdateState(TFLOAT a_fDeltaTime);

    TINT m_aiAnimations[NUM_STATES]; // 0x90
    ASavageCabbage *m_pOwner;        // 0xB8
    TINT m_iRing;                    // 0xBC
    AEntityModelComponent *m_pModel; // 0xC0
    ACollisionObject *m_pCollision;      // 0xC4
    TUnk7F1648D0 m_oFX;              // 0xC8
};

#endif
