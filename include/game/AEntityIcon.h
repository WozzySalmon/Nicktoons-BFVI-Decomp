#ifndef GAME_AENTITYICON_H
#define GAME_AENTITYICON_H

#include "toshi/T2GUIElement.h"
#include "toshi/T2GUIPolygon.h"
#include "toshi/T2DList.h"

class ABaseEntity;

// An icon above an entity (0xD4 bytes), at the edge of the screen when it is
// off it. Code in game/AEntityIcon.cpp.
class AEntityIcon : public T2GUIElement, public T2DList<AEntityIcon>::Node {
public:
    AEntityIcon();
    virtual ~AEntityIcon();
    virtual void Update(TFLOAT a_fDeltaTime);

    void SetOwner(ABaseEntity *a_pOwner);
    void SetIcon(const TCHAR *a_szName);
    void UpdateShape();
    void UpdatePosition();
    // Turns it towards a side or corner of the screen.
    void Turn(TINT a_iRegion);

    T2GUIPolygon m_oPicture; // 0x5C
    ABaseEntity *m_pOwner;   // 0xC4
    TFLOAT m_fPictureWidth;  // 0xC8
    TFLOAT m_fPictureHeight; // 0xCC
    TBOOL m_bTurns;          // 0xD0
};

#endif
