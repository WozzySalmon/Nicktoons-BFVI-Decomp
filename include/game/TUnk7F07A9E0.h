#ifndef GAME_TUNK7F07A9E0_H
#define GAME_TUNK7F07A9E0_H

#include "game/TUnk7F18BD34.h"
#include "game/TUnk7F18D968.h"
#include "toshi/T2DList.h"

class ABaseEntity;

// An icon above an entity (0xD4 bytes), at the edge of the screen when it is
// off it. Code in game/Unk7F07A9E0.cpp.
class TUnk7F07A9E0 : public TUnk7F18BD34, public T2DList<TUnk7F07A9E0>::Node {
public:
    TUnk7F07A9E0();
    virtual ~TUnk7F07A9E0();
    virtual void Update(TFLOAT a_fDeltaTime);

    void Unk7F07AAEC(ABaseEntity *a_pOwner);
    void SetIcon(const TCHAR *a_szName);
    void UpdateShape();
    void UpdatePosition();
    // Turns it towards a side or corner of the screen.
    void Turn(TINT a_iRegion);

    TUnk7F18D968 m_oPicture; // 0x5C
    ABaseEntity *m_pOwner;   // 0xC4
    TFLOAT m_fPictureWidth;  // 0xC8
    TFLOAT m_fPictureHeight; // 0xCC
    TBOOL m_bTurns;          // 0xD0
};

#endif
