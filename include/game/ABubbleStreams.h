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

        // Whether Bob squirts in another direction than this stream's.
        TBOOL HasTurned(const TVector4 &a_rcDirection) const { return TVector4::DotProduct3(m_vDirection, a_rcDirection) < 0.99f; }
        // Bob still squirts: the last bubble is at the nozzle.
        void KeepBackAtNozzle() { m_fBack = 0.0f; }
        void LimitFront()
        {
            if (m_fFront > 3.0f)
                m_fFront = 3.0f;
        }
        // TTRUE when it's time to look again what the stream will hit.
        TBOOL UpdateTimer(TFLOAT a_fDeltaTime)
        {
            m_fTimer -= a_fDeltaTime;
            return m_fTimer < 0.0f;
        }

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

    // The inline functions here and in Stream are guesses. FindHit's registers depend
    // on how many constants the compiler has seen before it, and these make up the 9
    // that are missing without them. The original's may have come from other inline
    // functions or headers (docs/prodg/regs_loads_stores.md, "Two hoisted constants").
    void ClearStream(TINT a_iStream)
    {
        m_pStreams[a_iStream].m_fFront = 0.0f;
        m_pStreams[a_iStream].m_fBack = 3.0f;
    }
    void StartHitTests(TINT a_iStream)
    {
        m_pStreams[a_iStream].m_fBack = 0.0f;
        FindHit(&m_pStreams[a_iStream]);
    }
    // How far apart in time FindHit looks along the path.
    static TFLOAT GetStepTime() { return 0.25f; }
    // When a sweep that ends at a_fTime hits something after a_fDistance of a_fLength.
    static TFLOAT GetHitTime(TFLOAT a_fTime, TFLOAT a_fStepTime, TFLOAT a_fDistance, TFLOAT a_fLength)
    {
        return a_fTime - (1.0f - a_fDistance / a_fLength) * a_fStepTime;
    }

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
