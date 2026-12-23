#ifndef GAME_TUNK7F05FBD0_H
#define GAME_TUNK7F05FBD0_H

#include "game/TUnk7F008A70.h"
#include "game/TUnk7F05E8C0.h"
#include "game/TUnk7F05F168.h"
#include "game/TUnk7F0694B0.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F07347C.h"
#include "toshi/T2Array.h"

// What is on the cheat screen (0x9C88 bytes). Code in game/Unk7F05FBD0.cpp.
class TUnk7F05FBD0 : public TUnk7F18BD34 {
public:
    enum {
        NUM_PROMPTS = 5,
        PROMPT_Accept = 3
    };

    TUnk7F05FBD0();
    virtual ~TUnk7F05FBD0();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void Init();

    TBOOL IsAccepted() const TSTRIPPED;

    TUnk7F071B74 m_oTitle;                        // 0x54
    TUnk7F07347C m_oBox;                          // 0x1C8
    TUnk7F05F4C0 m_oKeys;                         // 0x2A0
    TUnk7F05E8C0 m_oCode;                         // 0x2AD0
    TUnk7F008A70 m_oInput;                        // 0x3D28
    T2Array<TUnk7F0694B0, NUM_PROMPTS> m_aPrompts; // 0x3D48
    TBOOL m_bAccepted;                            // 0x9C84
};

inline TBOOL TUnk7F05FBD0::IsAccepted() const { return m_bAccepted; }

#endif
