#ifndef GAME_APROPTRIGGERCONSTANTENEMY_H
#define GAME_APROPTRIGGERCONSTANTENEMY_H

#include "game/APropTriggerEnemyGroup.h"

class APropGenerator;

// An enemy group that never ends: an APropGenerator linked to it fires the
// enemies to the starts of the paths (0x290 bytes). Code in
// game/APropTriggerConstantEnemy.cpp.
class APropTriggerConstantEnemy : public APropTriggerEnemyGroup {
    TDECLARE_CLASS();

public:
    enum { MAX_PATHS = 10 };

    APropTriggerConstantEnemy();
    virtual ~APropTriggerConstantEnemy();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void PostCreate();
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual void Trigger();
    virtual void ReleaseEnemy(AEnemy *a_pEnemy);

    // A path that wasn't used since all of them were used.
    AWaypointDataPath *PickPath();
    // The generator's ooze has landed there.
    void OnLanded(const TVector4 &a_rcPosition);
    TINT GetEnemyType(TINT a_iEnemy) TSTRIPPED;
    // Which kind of enemies these are, or -1 for several.
    TINT GetEnemyKind() TSTRIPPED;
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TINT m_iNumAlive;              // 0x230
    TINT m_iNumPaths;              // 0x234
    APropGenerator *m_pGenerator;  // 0x238
    T2Array<TINT, MAX_PATHS> m_aiPaths; // 0x23C
    TINT m_iNumFreePaths;          // 0x264
    T2Array<TBOOL, MAX_PATHS> m_abPathUsed; // 0x268
};

#endif
