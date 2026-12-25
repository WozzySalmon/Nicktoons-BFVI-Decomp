// Unit 0x7F01C6B8-0x7F01F6B4: the reverb's presets
// (include/game/ASoundReverb.h).
#include <new>
#include "game/ASoundReverb.h"

// FMOD's functions for the two auxiliary channels.
TBOOL FMOD_StartReverb(TINT a_iAux, TFLOAT a_fDecayTime, TFLOAT a_fReflectionsDelay, TFLOAT a_fReverbDelay,
                  TFLOAT a_fModulationTime, TFLOAT a_fModulationDepth) __asm__("fn_7F1B0ED0");
TBOOL FMOD_StopReverb(TINT a_iAux) __asm__("fn_7F1B0D88");

// The reverbs of the first PlayStation, from FMOD's header.
#define FSOUND_PRESET_PSX_OFF { 1, 0.0f, 0.0f, 0, 0, 0, 0.01f, 0.0f, 0.0f, 0, 0.0f, { 0.0f, 0.0f, 0.0f }, 0, 0.0f, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0xF }
#define FSOUND_PRESET_PSX_ROOM { 2, 0.0f, 0.0f, 0, 0, 0, 0.4f, 0.0f, 0.0f, 0, 0.002f, { 0.0f, 0.0f, 0.0f }, 0, 0.5f, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0xF }
#define FSOUND_PRESET_PSX_STUDIOA { 8, 0.0f, 0.0f, 0, 0, 0, 2.91f, 0.0f, 0.0f, 0, 0.015f, { 0.0f, 0.0f, 0.0f }, 0, 0.5f, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0xF }
#define FSOUND_PRESET_PSX_STUDIOB { 9, 0.0f, 0.0f, 0, 0, 0, 7.24f, 0.0f, 0.0f, 0, 0.02f, { 0.0f, 0.0f, 0.0f }, 0, 0.5f, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0xF }
#define FSOUND_PRESET_PSX_STUDIOC { 10, 0.0f, 0.0f, 0, 0, 0, 1.49f, 0.0f, 0.0f, 0, 0.007f, { 0.0f, 0.0f, 0.0f }, 0, 0.5f, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0xF }
#define FSOUND_PRESET_PSX_HALL { 3, 0.0f, 0.0f, 0, 0, 0, 3.92f, 0.0f, 0.0f, 0, 0.02f, { 0.0f, 0.0f, 0.0f }, 0, 0.5f, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0xF }
#define FSOUND_PRESET_PSX_SPACE { 4, 0.0f, 0.0f, 0, 0, 0, 1.49f, 0.0f, 0.0f, 0, 0.179f, { 0.0f, 0.0f, 0.0f }, 0, 0.5f, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0xF }
#define FSOUND_PRESET_PSX_ECHO { 6, 0.0f, 0.0f, 0, 0, 0, 1.49f, 0.0f, 0.0f, 0, 0.3f, { 0.0f, 0.0f, 0.0f }, 0, 0.5f, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0xF }
#define FSOUND_PRESET_PSX_DELAY { 7, 0.0f, 0.0f, 0, 0, 0, 4.32f, 0.0f, 0.0f, 0, 0.02f, { 0.0f, 0.0f, 0.0f }, 0, 0.5f, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0xF }
#define FSOUND_PRESET_PSX_PIPE { 5, 0.0f, 0.0f, 0, 0, 0, 2.81f, 0.0f, 0.0f, 0, 0.014f, { 0.0f, 0.0f, 0.0f }, 0, 0.5f, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0xF }

void ASoundReverb::AddPresets()
{
    {
        FSOUND_REVERB_PROPERTIES oProperties = FSOUND_PRESET_PSX_OFF;
        m_oPresets.Add(PRESET_Off, oProperties);
    }
    {
        FSOUND_REVERB_PROPERTIES oProperties = FSOUND_PRESET_PSX_ROOM;
        m_oPresets.Add(PRESET_Room, oProperties);
    }
    {
        FSOUND_REVERB_PROPERTIES oProperties = FSOUND_PRESET_PSX_STUDIOA;
        m_oPresets.Add(PRESET_StudioA, oProperties);
    }
    {
        FSOUND_REVERB_PROPERTIES oProperties = FSOUND_PRESET_PSX_STUDIOB;
        m_oPresets.Add(PRESET_StudioB, oProperties);
    }
    {
        FSOUND_REVERB_PROPERTIES oProperties = FSOUND_PRESET_PSX_STUDIOC;
        m_oPresets.Add(PRESET_StudioC, oProperties);
    }
    {
        FSOUND_REVERB_PROPERTIES oProperties = FSOUND_PRESET_PSX_HALL;
        m_oPresets.Add(PRESET_Hall, oProperties);
    }
    {
        FSOUND_REVERB_PROPERTIES oProperties = FSOUND_PRESET_PSX_SPACE;
        m_oPresets.Add(PRESET_Space, oProperties);
    }
    {
        FSOUND_REVERB_PROPERTIES oProperties = FSOUND_PRESET_PSX_ECHO;
        m_oPresets.Add(PRESET_Echo, oProperties);
    }
    {
        FSOUND_REVERB_PROPERTIES oProperties = FSOUND_PRESET_PSX_DELAY;
        m_oPresets.Add(PRESET_Delay, oProperties);
    }
    {
        FSOUND_REVERB_PROPERTIES oProperties = FSOUND_PRESET_PSX_PIPE;
        m_oPresets.Add(PRESET_Pipe, oProperties);
    }
}

TBOOL ASoundReverb::ApplyPreset(TINT a_iOn, TINT a_iPreset)
{
    TBOOL bResult = TFALSE;
    if (a_iOn == 1 && a_iPreset != PRESET_Off) {
        FSOUND_REVERB_PROPERTIES oProperties = m_oPresets.Find(ReverbPreset(a_iPreset))->m_oProperties;
        bResult = FMOD_StartReverb(0, oProperties.DecayTime, oProperties.ReflectionsDelay, oProperties.ReverbDelay,
                              oProperties.ModulationTime, oProperties.ModulationDepth) != 0;
        bResult = (bResult | FMOD_StartReverb(1, oProperties.DecayTime, oProperties.ReflectionsDelay, oProperties.ReverbDelay,
                                         oProperties.ModulationTime, oProperties.ModulationDepth)) != 0;
    } else {
        bResult = FMOD_StopReverb(0) != 0;
        bResult = (bResult | (FMOD_StopReverb(1) != 0)) != 0;
    }
    return bResult;
}
