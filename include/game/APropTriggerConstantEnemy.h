#ifndef GAME_APROPTRIGGERCONSTANTENEMY_H
#define GAME_APROPTRIGGERCONSTANTENEMY_H

#include "game/APropTriggerEnemyGroup.h"

class APropGenerator;

// An enemy group that never ends: an APropGenerator linked to it fires the
// enemies to the starts of the paths (0x290 bytes). Code in
// game/Unk7F137578.cpp.
class APropTriggerConstantEnemy : public APropTriggerEnemyGroup {
    TDECLARE_CLASS();

public:
    enum { MAX_PATHS = 10 };

    APropTriggerConstantEnemy() __asm__("fn_7F1375E8");
    virtual ~APropTriggerConstantEnemy();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime) __asm__("fn_7F1378A8");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties) __asm__("fn_7F13767C");
    virtual void Unk7F0C27F4() __asm__("fn_7F1376F8");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F137C68");
    virtual void Trigger() __asm__("fn_7F137D2C");
    virtual void ReleaseEnemy(AEnemy *a_pEnemy) __asm__("fn_7F137B84");

    // A path that wasn't used since all of them were used.
    TUnk80135554Path *PickPath() __asm__("fn_7F137A78");
    // The generator's ooze has landed there.
    void OnLanded(const TVector4 &a_rcPosition) __asm__("fn_7F137BBC");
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
