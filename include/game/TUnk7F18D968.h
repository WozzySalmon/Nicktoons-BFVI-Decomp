#ifndef GAME_TUNK7F18D968_H
#define GAME_TUNK7F18D968_H

#include "toshi/TVector2.h"
#include "game/TUnk7F18BD34.h"

class T2GUIMaterial;

// A GUI element that draws a textured polygon (a triangle strip) from a list of
// points (0x68 bytes; TUnk7F2AE338 in Nicktoons Unite!). Code in
// game/Unk7F18D968.cpp.
class TUnk7F18D968 : public TUnk7F18BD34 {
public:
    TUnk7F18D968();
    virtual ~TUnk7F18D968();
    virtual void Render();
    // The size of the points' box, worked out at the first call.
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual TBOOL IsPointInside(const TFLOAT *a_pfPoint);

    // Allocates a_iCount points and texture coordinates.
    void Unk7F18DA20(TINT a_iCount);

    void SetMaterial(T2GUIMaterial *a_pMaterial) TSTRIPPED;
    TVector2 *GetPoints() TSTRIPPED;

    T2GUIMaterial *m_pMaterial; // 0x54
    TINT m_iNumPoints;          // 0x58
    TVector2 *m_pPoints;        // 0x5C
    TVector2 *m_pUVs;           // 0x60
    TBOOL m_bHasDimensions;     // 0x64
};

inline TVector2 *TUnk7F18D968::GetPoints() { return m_pPoints; }
inline void TUnk7F18D968::SetMaterial(T2GUIMaterial *a_pMaterial) { m_pMaterial = a_pMaterial; }

#endif
