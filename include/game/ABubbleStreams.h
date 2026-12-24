#ifndef GAME_ABUBBLESTREAMS_H
#define GAME_ABUBBLESTREAMS_H

#include "toshi/TVector4.h"

class ABaseEntity;

// The streams of bubbles that ATurretBob squirts (0x24 bytes): each is a piece
// of a parabola that flies on. Code in game/ABubbleStreams.cpp.
class ABubbleStreams {
public:
    enum {
        NUM_STREAMS = 30,
        NO_STREAM = 255
    };

    // A stream (0x40 bytes).
    struct Stream {
        Stream() {}

        TVector4 m_vDirection; // 0x00
        TVector4 m_vStart;     // 0x10
        TFLOAT m_fFront;       // 0x20: how long the first bubble has flown
        TFLOAT m_fBack;        // 0x24: and the last one
        TFLOAT m_fHitTime;     // 0x28: when the front hits something
        TFLOAT m_fTimer;       // 0x2C: until it looks again what it will hit
        ABaseEntity *m_pHit;   // 0x30: what it hits, or TNULL
    };

    ABubbleStreams(ABaseEntity *a_pOwner, TFLOAT a_fSpeed, TFLOAT a_fGravity, TINT a_iDamage, TINT a_iRecoil);
    ~ABubbleStreams();

    // The index of a stream that has ended, or -1.
    TINT GetFreeStream();
    // Goes on with the stream, or starts another one if it turned.
    void Squirt(const TVector4 &a_rcFrom, const TVector4 &a_rcDirection);
    void StartStream(const TVector4 &a_rcFrom, const TVector4 &a_rcDirection);
    // Works out what a stream will hit, and when.
    void FindHit(Stream *a_pStream);
    void EndStream();
    void Update(TFLOAT a_fDeltaTime);

    ABaseEntity *m_pOwner; // 0x00
    TFLOAT m_fSpeed;       // 0x04
    TFLOAT m_fGravity;     // 0x08
    TINT m_iDamage;        // 0x0C
    TINT m_iRecoil;        // 0x10
    TBOOL m_bAllEnded;     // 0x14
    TINT m_iCurrent;       // 0x18: the one it squirts now, or NO_STREAM
    TINT m_iNumStreams;    // 0x1C
    Stream *m_pStreams;    // 0x20
};

#endif
