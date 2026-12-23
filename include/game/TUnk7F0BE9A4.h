#ifndef GAME_TUNK7F0BE9A4_H
#define GAME_TUNK7F0BE9A4_H

#include "game/TUnk7F0C4B38.h"
#include "toshi/T2DList.h"
#include "toshi/TVector4.h"

class AVisibleEntity;
class TObject;
class TUnk7F082750;
struct AIMoveGoal_t;

// An AI character's ground motor (OpenToshi's AGndMotorComponent), 0x400
// bytes. Code in game/Unk7F0BE9A4.cpp (partly written).
class TUnk7F0BE9A4 : public TUnk7F0C4B38, public T2DList<TUnk7F0BE9A4>::Node {
public:
    TUnk7F0BE9A4(void *a_pOwner) __asm__("fn_7F0BE9A4");
    virtual ~TUnk7F0BE9A4();

    // Can a character stand on the object (OpenToshi's
    // IsStandableCollisionObject)?
    static TBOOL Unk7F0C1964(TUnk7F082750 *a_pObject, const TVector4 &a_rcUnk) __asm__("fn_7F0C1964");
    void StopImmediate() __asm__("fn_7F0C08B0");
    TINT MoveToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime, TINT a_eMoveType) __asm__("fn_7F0C10C0");
    TBOOL Unk7F0BF3E0(TFLOAT a_fUnk) __asm__("fn_7F0BF3E0");
    void Unk7F0BF408(TFLOAT a_fDelta) __asm__("fn_7F0BF408");
    void Unk7F0C0690(TFLOAT a_fDelta) __asm__("fn_7F0C0690");
    void Unk7F0C1148(const TVector4 &a_rcVec) __asm__("fn_7F0C1148");
    void Unk7F0C1170(const TVector4 &a_rcVec) __asm__("fn_7F0C1170");
    // The gravity (OpenToshi's GetGravity).
    TFLOAT Unk7F0C1214() __asm__("fn_7F0C1214");
    void Unk7F0C11A0(const TVector4 &a_rcDirection, TBOOL a_bNormalise, TFLOAT a_fUnk2B0, TFLOAT a_fUnk2B4) __asm__("fn_7F0C11A0");
    void Unk7F0C000C(const TVector4 &a_rcVec) __asm__("fn_7F0C000C");

    // Not while the motor moves the entity.
    const TVector4 &GetVelocity() const { return m_oVec30; }
    void SetFacing(const TVector4 &a_rcFacing) { m_oVec290 = a_rcFacing; }
    TFLOAT GetCurrentSpeed() const { return m_fUnk280; }
    const TVector4 &GetDesiredFacing() const { return m_oVec2A0; }

    // m_iUnk3F4
    enum {
        FLAG_WantsTurn = 0x20, // waits for a turn (TUnk80135548)
        FLAG_HasTurn = 0x40
    };
    TBOOL IsFlagged(TUINT a_uiFlag) const { return (m_iUnk3F4 & a_uiFlag) != 0; }

    TUINT8 m_aUnk14[0xC]; // 0x14
    TVector4 m_oVec20 __attribute__((aligned(16))); // 0x20
    TVector4 m_oVec30;
    TFLOAT m_fUnk40; // 0x40
    TUINT8 m_aUnk44[4];
    TINT m_iUnk48;
    TFLOAT m_fUnk4C;
    TUINT8 m_aUnk50[0x10];
    TObject *m_pGroundObject; // 0x60: what it stands on
    TUINT8 m_aUnk64[0x21C];
    TFLOAT m_fUnk280;     // 0x280: the current speed
    TUINT8 m_aUnk284[0xc];
    TVector4 m_oVec290;
    TVector4 m_oVec2A0;   // 0x2A0: the desired facing
    TFLOAT m_fUnk2B0;
    TFLOAT m_fUnk2B4;
    TUINT8 m_aUnk2B8[0x110];
    TFLOAT m_fUnk3C8;
    TUINT8 m_aUnk3CC[4];
    TVector4 m_oVec3D0;
    TVector4 m_oVec3E0;
    TFLOAT m_fUnk3F0;
    TINT m_iUnk3F4;
    // The ground's surface (OpenToshi's TCollisionSurface).
    struct Surface {
        TINT m_iUnk00;
        TINT m_iType; // 0x4
    } *m_pSurface; // 0x3F8
    TUINT8 m_aUnk3FC[4];
};

#endif
