#ifndef GAME_ASOUNDREVERB_H
#define GAME_ASOUNDREVERB_H

#include "toshi/TSortedArray.h"

// FMOD's reverb settings (0x78 bytes; FSOUND_REVERB_PROPERTIES in FMOD 3.7).
struct FSOUND_REVERB_PROPERTIES {
    TUINT Environment;         // 0x0
    TFLOAT EnvSize;            // 0x4
    TFLOAT EnvDiffusion;       // 0x8
    TINT Room;                 // 0xC
    TINT RoomHF;               // 0x10
    TINT RoomLF;               // 0x14
    TFLOAT DecayTime;          // 0x18
    TFLOAT DecayHFRatio;       // 0x1C
    TFLOAT DecayLFRatio;       // 0x20
    TINT Reflections;          // 0x24
    TFLOAT ReflectionsDelay;   // 0x28
    TFLOAT ReflectionsPan[3];  // 0x2C
    TINT Reverb;               // 0x38
    TFLOAT ReverbDelay;        // 0x3C
    TFLOAT ReverbPan[3];       // 0x40
    TFLOAT EchoTime;           // 0x4C
    TFLOAT EchoDepth;          // 0x50
    TFLOAT ModulationTime;     // 0x54
    TFLOAT ModulationDepth;    // 0x58
    TFLOAT AirAbsorptionHF;    // 0x5C
    TFLOAT HFReference;        // 0x60
    TFLOAT LFReference;        // 0x64
    TFLOAT RoomRolloffFactor;  // 0x68
    TFLOAT Diffusion;          // 0x6C
    TFLOAT Density;            // 0x70
    TUINT Flags;               // 0x74
};

// A reverb and its number (0x7C bytes).
struct ReverbPreset {
    ReverbPreset() {}
    ReverbPreset(TINT a_iPreset) : m_iPreset(a_iPreset) {}
    ReverbPreset(TINT a_iPreset, const FSOUND_REVERB_PROPERTIES &a_rcProperties)
        : m_iPreset(a_iPreset), m_oProperties(a_rcProperties)
    {
    }
    ~ReverbPreset() {}

    ReverbPreset &operator=(const ReverbPreset &a_rcOther)
    {
        m_iPreset = a_rcOther.m_iPreset;
        m_oProperties = a_rcOther.m_oProperties;
        return *this;
    }

    TINT m_iPreset;                         // 0x0
    FSOUND_REVERB_PROPERTIES m_oProperties; // 0x4
};

struct ReverbPresetSortResults {
    TINT operator()(const ReverbPreset &a_rcA, const ReverbPreset &a_rcB) const { return a_rcA.m_iPreset - a_rcB.m_iPreset; }
};

// The presets, in the order of their numbers.
class ReverbPresetArray : public TSortedArray<ReverbPreset, ReverbPresetSortResults> {
public:
    ReverbPresetArray(TINT a_iGrowSize, TINT a_iSize) : TSortedArray<ReverbPreset, ReverbPresetSortResults>(a_iGrowSize, a_iSize) {}

    void Add(TINT a_iPreset, const FSOUND_REVERB_PROPERTIES &a_rcProperties) TSTRIPPED;
};

inline void ReverbPresetArray::Add(TINT a_iPreset, const FSOUND_REVERB_PROPERTIES &a_rcProperties)
{
    TBOOL bNotUnique = TFALSE;
    ReverbPreset oPreset(a_iPreset, a_rcProperties);
    Insert(FindInsertionPoint(oPreset, bNotUnique), oPreset);
}

// The sound manager's reverb (0x18 bytes). Code in game/ASoundReverb.cpp and
// game/ASoundReverbPresets.cpp.
class ASoundReverb {
public:
    enum {
        PRESET_Off,
        PRESET_Room,
        PRESET_StudioA,
        PRESET_StudioB,
        PRESET_StudioC,
        PRESET_Hall,
        PRESET_Space,
        PRESET_Echo,
        PRESET_Delay,
        PRESET_Pipe
    };

    ASoundReverb();
    virtual ~ASoundReverb();

    // Turns reverb a_iPreset on (a_iOn 1) or the reverb off.
    TBOOL SetReverb(TINT a_iOn, TINT a_iPreset);

    // Fills the array with the presets.
    void AddPresets();
    TBOOL ApplyPreset(TINT a_iOn, TINT a_iPreset);

    ReverbPresetArray m_oPresets; // 0x0
    TINT m_iPreset;                // 0x10: the current one
};

#endif
