#ifndef GAME_TUNK80135554_H
#define GAME_TUNK80135554_H

#include "toshi/TVector4.h"

// A path in the level's data: points with the numbers of the next ones.
struct TUnk80135554Node {
    TUINT8 m_aUnk00[0x30];
    TVector4 m_vUnk30; // 0x30: its position
};

struct TUnk80135554Point {
    TBOOL IsMarked() const
    {
        TBOOL bMarked = TFALSE;
        if (m_uiFlags & 1)
            bMarked = TTRUE;
        return bMarked;
    }
    // OpenToshi's.
    void ToggleFlag()
    {
        if (!IsMarked())
            m_uiFlags |= 1;
        else
            m_uiFlags &= ~1;
    }

    TUINT32 m_uiFlags;
    TUINT8 m_aUnk04[0x4];
    TUnk80135554Node *m_pUnk08;
    TUINT8 m_aUnk0C[0x4];
    TINT16 *m_pUnk10;
};

struct TUnk80135554Path {
    // The first marked point, or the first one.
    TINT FindStart() const
    {
        for (TINT i = 0; i < m_iCount; i++) {
            if (m_pPoints[i].m_uiFlags & 2)
                return i;
        }
        return 0;
    }

    TUnk80135554Point &GetPoint(TINT a_iIndex) const { return m_pPoints[a_iIndex]; }

    TINT m_iCount;
    TUnk80135554Point *m_pPoints;
};

struct TUnk80135554Data {
    TUINT8 m_aUnk00[0x4];
    TUnk80135554Path *m_pUnk04;
};

struct TUnk80135554 {
    ~TUnk80135554();

    TUnk80135554Path &GetPath(TINT a_iIndex) const { return m_pUnk08->m_pUnk04[a_iIndex]; }
    void ToggleFlag(TINT a_iPoint, TINT a_iPath) { GetPath(a_iPath).GetPoint(a_iPoint).ToggleFlag(); }

    TUINT8 m_aUnk00[0x8];
    TUnk80135554Data *m_pUnk08;
};

extern TUnk80135554 *lbl_80135554 __asm__("lbl_80135554");

#endif
