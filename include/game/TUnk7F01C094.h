#ifndef GAME_TUNK7F01C094_H
#define GAME_TUNK7F01C094_H

#include "game/TUnk7F18DF4C.h"
#include "toshi/T2DynamicVector.h"

// A list of sounds on the screen, with how many there are and what they take
// (0x6DDC bytes). Code in game/Unk7F01C094.cpp.
class TUnk7F01C094 : public TUnk7F18BD34 {
public:
    enum {
        NUM_ROWS = 20
    };

    // A sound of the list (0x208 bytes).
    struct Entry {
        ~Entry() {}

        TWCHAR m_wszName[0x100]; // 0x0
        TFLOAT m_fValue;         // 0x200
        TINT m_iUnk204;          // 0x204
    };

    // A text with its buffer (0x27C bytes).
    struct Text {
        TUnk7F18DF4C m_oText;      // 0x0
        TWCHAR m_wszBuffer[0x100]; // 0x7C
    };

    TUnk7F01C094();
    virtual ~TUnk7F01C094();
    virtual void Tick(TFLOAT a_fDeltaTime);

    // Takes all the texts out of the element.
    void RemoveTexts();

    T2DynamicVector<Entry> m_oEntries; // 0x54
    TFLOAT m_fTextTimer;               // 0x6C: until the texts are made again
    TFLOAT m_fMemoryTimer;             // 0x70: the same for the memory's
    TINT m_iSoftwareChannels;          // 0x74
    TINT m_iSoftwareSounds;            // 0x78
    TINT m_iHardwareChannels;          // 0x7C
    TINT m_iHardwareSounds;            // 0x80
    TINT m_iSounds2D;                  // 0x84
    TINT m_iSounds3D;                  // 0x88
    Text m_aNames[NUM_ROWS];           // 0x8C
    Text m_aValues[NUM_ROWS];          // 0x323C
    Text m_oCount;                     // 0x63EC
    Text m_oChannels;                  // 0x6668
    Text m_oMemory;                    // 0x68E4
    Text m_oSounds;                    // 0x6B60
};

#endif
