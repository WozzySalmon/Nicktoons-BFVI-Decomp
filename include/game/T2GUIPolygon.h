#ifndef GAME_T2GUIPOLYGON_H
#define GAME_T2GUIPOLYGON_H

#include "toshi/TVector2.h"
#include "game/T2GUIElement.h"

class T2GUIMaterial;

// A GUI element that draws a textured polygon (a triangle strip) from a list of
// points (0x68 bytes; TUnk7F2AE338 in Nicktoons Unite!). Code in
// game/T2GUIPolygon.cpp.
class T2GUIPolygon : public T2GUIElement {
public:
    T2GUIPolygon();
    virtual ~T2GUIPolygon();
    virtual void Render();
    // The size of the points' box, worked out at the first call.
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual TBOOL IsPointInside(const TFLOAT *a_pfPoint);

    // Allocates a_iCount points and texture coordinates.
    void CreateBuffers(TINT a_iCount);

    void SetMaterial(T2GUIMaterial *a_pMaterial) TSTRIPPED;
    TVector2 *GetPoints() TSTRIPPED;

    T2GUIMaterial *m_pMaterial; // 0x54
    TINT m_iNumPoints;          // 0x58
    TVector2 *m_pPoints;        // 0x5C
    TVector2 *m_pUVs;           // 0x60
    TBOOL m_bHasDimensions;     // 0x64
};

inline TVector2 *T2GUIPolygon::GetPoints() { return m_pPoints; }
inline void T2GUIPolygon::SetMaterial(T2GUIMaterial *a_pMaterial) { m_pMaterial = a_pMaterial; }

#endif
