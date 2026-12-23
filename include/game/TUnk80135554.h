#ifndef GAME_TUNK80135554_H
#define GAME_TUNK80135554_H

#include "toshi/TVector4.h"

// A path in the level's data: points with the numbers of the next ones.
class TTRB;
class TUnk7F005200;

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
    TFLOAT m_fWaitTime; // 0x4: how long a platform waits there; negative: until it gets a packet
    TUnk80135554Node *m_pUnk08;
    TINT m_iNumNext;
    // The points after it.
    struct Next {
        TINT16 m_iPoint; // its number
        TINT16 m_iUnk02;
    };
    Next *m_pNext;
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
    // The same, not inline.
    TUnk80135554Point *Unk7F126654(TINT a_iIndex);

    TINT m_iCount;
    TUnk80135554Point *m_pPoints;
};

struct TUnk80135554Data {
    TUINT8 m_aUnk00[0x4];
    TUnk80135554Path *m_pUnk04;
};

// Loads the paths of a level and keeps them (0x10 bytes). Code in
// game/Unk7F0CC468.cpp.
struct TUnk80135554 {
    TUnk80135554(const TCHAR *a_szFileName);
    ~TUnk80135554();

    // Whether the file is loaded now.
    TBOOL Update();

    TUnk80135554Path &GetPath(TINT a_iIndex) const { return m_pUnk08->m_pUnk04[a_iIndex]; }
    void ToggleFlag(TINT a_iPoint, TINT a_iPath) { GetPath(a_iPath).GetPoint(a_iPoint).ToggleFlag(); }

    TUINT8 m_aUnk00[0x4];
    TUnk7F005200 *m_pJob;       // 0x4: while it is loading
    TUnk80135554Data *m_pUnk08;
    TTRB *m_pTRB;               // 0xC
};

extern TUnk80135554 *lbl_80135554 __asm__("lbl_80135554");

#endif
