#ifndef GAME_TUNK7F081788_H
#define GAME_TUNK7F081788_H

#include "toshi/Defines.h"
#include "toshi/T2Vector.h"
#include "toshi/TVector4.h"

class TModel;
class TModelCollisionData;
class TUnk7F081F48;

// One collision mesh of a model (0x30 bytes; TUnk7F06741C in Nicktoons
// Unite!). Its tests take the list (TUnk7F081F48) of the instance they are for.
// Code in game/Unk7F07DE98.cpp.
class TUnk7F07E208 {
public:
    TUnk7F07E208() __asm__("fn_7F07E208");

    TBOOL Unk7F07E4F0(TINT a_iMesh, TModel *a_pModel) __asm__("fn_7F07E4F0");
    void Reset() __asm__("fn_7F07ECAC");
    TBOOL Unk7F07ECB8(TUnk7F081F48 *a_pList, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5) __asm__("fn_7F07ECB8");
    TBOOL Unk7F07F01C(TUnk7F081F48 *a_pList, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_7F07F01C");
    TBOOL Unk7F07F25C(TUnk7F081F48 *a_pList, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5) __asm__("fn_7F07F25C");
    void Unk7F07F940(TUnk7F081F48 *a_pList, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_7F07F940");
    TBOOL Unk7F07FC6C(TUnk7F081F48 *a_pList, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_7F07FC6C");
    TBOOL Unk7F080414(TUnk7F081F48 *a_pList, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5, TFLOAT a_f1, TINT a_i6,
                      TINT a_i7, TINT a_i8) __asm__("fn_7F080414");
    TBOOL Unk7F080D24(TUnk7F081F48 *a_pList, TINT a_i1, TFLOAT a_f1, TINT a_i2, TINT a_i3, TINT a_i4, TFLOAT a_f2, TINT a_i5,
                      TINT a_i6, TINT a_i7) __asm__("fn_7F080D24");
    // The mesh's vertices and triangles.
    TModelCollisionData *Unk7F081608();

    TUINT8 m_aUnk00[0x14];
    TModel *m_pModel; // 0x14
    TINT m_iMesh;     // 0x18
    void *m_pUnk1C;   // 0x1C
    TUINT8 m_aUnk20[4];

    virtual ~TUnk7F07E208(); // the vtable pointer is at 0x24
    TUINT8 m_aUnk28[8];
};

// The collision meshes of a model (0x94 bytes; TUnk7F067434 in Unite).
class TUnk7F081788 : public T2Vector<TUnk7F07E208 *, 32> {
public:
    TUnk7F081788();
    virtual ~TUnk7F081788();

    // Makes the meshes of a_pModel.
    TBOOL Unk7F08184C(TModel *a_pModel) __asm__("fn_7F08184C");
    TUnk7F07E208 **GetMeshes() TSTRIPPED;

    TModel *m_pModel;   // 0x84
    TINT m_iNumMeshes;  // 0x88: the ones most tests look at
    TINT m_iFirstMesh;  // 0x8C: where the ray test starts
};

inline TUnk7F07E208 **TUnk7F081788::GetMeshes()
{
    return m_aItems;
}

// A triangle a ray hit (0x14 bytes).
struct TUnk7F081930Item {
    TUnk7F081930Item() : m_pList(TNULL), m_iMesh(-1), m_iTriangle(-1), m_fDistance(-1.0f), m_pOwner(TNULL) {}

    TUnk7F081F48 *m_pList; // 0x0
    TINT m_iMesh;          // 0x4
    TINT m_iTriangle;      // 0x8
    TFLOAT m_fDistance;    // 0xC
    void *m_pOwner;        // 0x10: the owner of the collision object
};

typedef T2Vector<TUnk7F081930Item, 256> TUnk7F081930Items;

#endif
