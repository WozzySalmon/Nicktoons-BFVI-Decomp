#ifndef GAME_AENTITYTOUCH_H
#define GAME_AENTITYTOUCH_H

#include "toshi/TVector4.h"

// What packets 3 and 4 carry: something has touched something.
struct AEntityTouch {
    AEntityTouch(const TVector4 &a_rcPosition) : m_vPosition(a_rcPosition), m_szGroup(TNULL) {}

    TVector4 m_vPosition;    // 0x0
    TVector4 m_vNormal;      // 0x10
    const TCHAR *m_szGroup;  // 0x20: the collision group that was hit, or TNULL
};

#endif
