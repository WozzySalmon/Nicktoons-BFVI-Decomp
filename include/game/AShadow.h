#ifndef GAME_ASHADOW_H
#define GAME_ASHADOW_H

#include "toshi/TVector4.h"

class ACollisionObject;

// The shadow under a character or a pickup (0x30 bytes): a flat model on the
// ground, found with a ray that isn't cast every frame. Code in
// game/AShadow.cpp.
class AShadow {
public:
    enum {
        FLAG_UPDATE = 1,   // look for the ground
        FLAG_VISIBLE = 2,
        FLAG_HIDDEN = 4,   // while the enemy fades
        FLAG_ON_GROUND = 8
    };

    enum {
        MAX_SHADOWS = 16,
        MAX_RAYS = 4 // in one frame
    };

    // a_iType: which model and colour (0 is a real shadow). a_fUnk isn't used.
    AShadow(TINT a_iType, TFLOAT a_fUnused);
    ~AShadow();
    // Puts it below the object, if it isn't hidden.
    void Update(const TVector4 &a_rcPosition, ACollisionObject *a_pObject, TBOOL a_bUpdate);
    void UpdateVisibility(const TVector4 &a_rcPosition, ACollisionObject *a_pObject, TBOOL a_bUpdate);
    void FindGround(const TVector4 &a_rcPosition, ACollisionObject *a_pObject);
    // Adds the models of the shadows of this frame.
    static void DrawAll();

    static AShadow *ms_apShadows[MAX_SHADOWS]; // of this frame

    void SetVisible(TBOOL a_bOn)
    {
        if (a_bOn)
            m_ucFlags |= 2;
        else
            m_ucFlags &= ~2;
    }

    void SetHidden(TBOOL a_bOn)
    {
        if (a_bOn)
            m_ucFlags |= 4;
        else
            m_ucFlags &= ~4;
    }

    TVector4 m_vPosition; // 0x0
    TFLOAT m_fNormalX;    // 0x10: the ground's normal
    TFLOAT m_fNormalY;    // 0x14
    TFLOAT m_fNormalZ;    // 0x18
    TFLOAT m_fOpacity;    // 0x1C
    TINT16 m_iModel;      // 0x20: its model
    TUINT8 m_ucFlags;     // 0x22
    TUINT8 m_uiFrames;    // 0x23: until the next ray
    TUINT8 m_uiType;      // 0x24
};

#endif
