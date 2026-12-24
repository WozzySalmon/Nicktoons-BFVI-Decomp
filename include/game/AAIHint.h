#ifndef GAME_AAIHINT_H
#define GAME_AAIHINT_H

#include "game/AEntityIOPacket.h"
#include "game/AInvisibleEntity.h"
#include "toshi/TString8.h"

struct AWaypointDataPath;

// A place that tells enemies or the companion what to do. Code in
// game/Unk7F145D7C.cpp.
class AAIHint : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    // m_uiFlags
    enum {
        Flag_Condition1 = 0x1,
        Flag_Condition2 = 0x2,
        Flag_Affects0 = 0x4,
        Flag_Affects1 = 0x8,
        Flag_FacePlayer = 0x10,
        Flag_FaceRandom = 0x20,
        Flag_FaceAngle = 0x40,
        Flag_ScheduleIdle = 0x80,
        Flag_UseOnce = 0x100,
        Flag_Animation = 0x200,
        Flag_RepeatAnimation = 0x400
    };

    AAIHint();
    virtual ~AAIHint();
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pProps);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);

    const TCHAR *GetAnimation() const;
    void Unk7F1460D4();
    const TVector4 &GetPosition();

    TBOOL IsFlagged(TUINT32 a_uiFlag) const TSTRIPPED;

    TUINT32 m_uiFlags;         // 0xA0
    TFLOAT m_fFaceAngle;       // 0xA4
    AWaypointDataPath *m_pPath; // 0xA8
    TString8 m_strAnimation;   // 0xAC
    TFLOAT m_fRepeatDelay;     // 0xB8
};

inline TBOOL AAIHint::IsFlagged(TUINT32 a_uiFlag) const
{
    TBOOL bSet = TFALSE;
    if (m_uiFlags & a_uiFlag)
        bSet = TTRUE;
    return bSet;
}

#endif
