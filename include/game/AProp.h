#ifndef GAME_APROP_H
#define GAME_APROP_H

#include "game/AVisibleEntity.h"
#include "game/TUnk7F0CB7D4.h"

class TAnimation;
class TUnk7F082750;

// The base of the level's props (0x140 bytes).
class AProp : public AVisibleEntity, public TUnk7F0CB7D4 {
    TDECLARE_CLASS();

public:
    AProp() __asm__("__5AProp");
    virtual ~AProp();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime) __asm__("Unk7F0CB0C4__5APropf");
    virtual void Unk7F0C211C() __asm__("Unk7F0CAA60__5AProp");
    virtual void Unk7F0C27F4() __asm__("Unk7F0CAAF0__5AProp");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties) __asm__("fn_7F0CAA80");
    virtual void Unk7F0C2838(const TVector4 &a_rcVec) __asm__("fn_7F0CAD70");
    virtual void Unk7F0C289C(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0CAF30");
    virtual TUnk7F082750 *Unk7F0C2974() __asm__("Unk7F0CB45C__5AProp");
    virtual void Unk7F0C2284(TVector4 a_oVec) __asm__("Unk7F0CACCC__5APropG8TVector4");
    virtual TVector4 Unk7F0C29C4() __asm__("fn_7F0CAEA8");
    virtual TINT Unk7F0C29B4() __asm__("Unk7F0CB46C__5AProp");
    virtual const TCHAR *GetModelName() __asm__("Unk7F0CB464__5AProp");
    // Gives the prop a mesh, the first time.
    virtual void Unk7F0CAB14(const TCHAR *a_szMesh) __asm__("fn_7F0CAB14");

    TINT Unk7F0CB0E4(const TCHAR *a_szName) __asm__("fn_7F0CB0E4");
    // Plays an animation from a_fStart on (-1: from its end).
    TAnimation *Unk7F0CB134(TINT a_iAnim, TFLOAT a_fStart, TFLOAT a_fTime, TFLOAT a_fBlendIn, TFLOAT a_fUnk) __asm__("fn_7F0CB134");
    // Whether that animation has ended; it then stops it.
    TBOOL Unk7F0CB23C(TINT a_iAnim) __asm__("fn_7F0CB23C");
    void Unk7F0CB2E0() __asm__("fn_7F0CB2E0");
    // The animation played last while it is under way, or TNULL.
    TAnimation *Unk7F0CB328() __asm__("fn_7F0CB328");
    // Makes the collision object, from the model's meshes if it has any.
    void Unk7F0CAB64() __asm__("fn_7F0CAB64");

    TUINT8 m_aUnk128[0x8];
    const TCHAR *m_szMesh;       // 0x130: only while the mesh is loaded
    TINT m_iUnk134;              // 0x134: the animation played last
    TUnk7F082750 *m_pUnk138;     // 0x138: its collision object
    TINT m_iUnk13c;              // 0x13C: 1 when it has its mesh
};

#endif
