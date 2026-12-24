#ifndef GAME_ASOUNDBREAKPOINTCOMPONENT_H
#define GAME_ASOUNDBREAKPOINTCOMPONENT_H

#include "toshi/T2Vector.h"

class AModelInstance;
class ATRBResource;

// Plays the sounds of a model's animations (OpenToshi's; 0x58 bytes). They are
// in data/Sound/soundBreakpoints.trb. Code in game/ASoundBreakpointComponent.cpp.
class ASoundBreakpointComponent {
public:
    enum {
        MAX_SOUNDS = 5
    };

    // A sound of an animation (0x1C bytes).
    struct Breakpoint {
        TFLOAT m_fTime;        // 0x00: when it starts, a part of the animation's length
        TBOOL m_bRepeats;      // 0x04: not only the first time a looped one plays
        TBOOL m_bSurface;      // 0x08: it depends on the ground
        const TCHAR *m_szName; // 0x0C
        TINT m_iSound;         // 0x10: its number
        TBOOL m_bFollows;      // 0x14: it moves with the model
        TBOOL m_bStops;        // 0x18: when the animation does
    };

    // An animation (0x10 bytes).
    struct Entry {
        TINT m_iNumBreakpoints;     // 0x0
        Breakpoint *m_pBreakpoints; // 0x4
        TINT m_iSequence;           // 0x8: its number, or -1
        const TCHAR *m_szName;      // 0xC
    };

    // A model (0xC bytes).
    struct Table {
        TINT m_iNumEntries;    // 0x0
        Entry *m_pEntries;     // 0x4
        const TCHAR *m_szName; // 0x8
    };

    // "Main"
    struct Data {
        TINT m_iNumTables; // 0x0
        Table *m_pTables;  // 0x4
    };

    // A sound that is followed or stopped later (0xC bytes).
    struct Sound {
        Sound();
        Sound(TINT a_iBreakpoint, TINT a_iEntry, TINT a_iVoice);

        TINT m_iBreakpoint; // 0x0
        TINT m_iEntry;      // 0x4
        TINT m_iVoice;      // 0x8
    };

    typedef T2Vector<Sound, MAX_SOUNDS> Sounds;

    ASoundBreakpointComponent(AModelInstance *a_pModel);
    virtual ~ASoundBreakpointComponent();

    // Finds the model's table and the numbers of its sounds.
    void FindTable();
    // Loads the sounds.
    void LoadSounds();
    // Finds the numbers of the animations.
    void PatchAnimIDs();
    void Update();
    // Moves the sounds of a breakpoint.
    void UpdateTrackingSounds(TINT a_iEntry, TINT a_iBreakpoint);
    void UpdateTrackingSounds(TINT a_iEntry, TINT a_iBreakpoint, TINT a_iIndex);
    // Is no sound with this number playing?
    TBOOL CheckSound(TINT a_iSound);

    AModelInstance *m_pModel;  // 0x00
    TINT m_iSurface;           // 0x04: the kind of ground it is on, for the footsteps
    ATRBResource *m_pResource; // 0x08
    Table *m_pTable;           // 0x0C: or TNULL
    Sounds m_oSounds;          // 0x10
    // vtable at 0x50
};

#endif
