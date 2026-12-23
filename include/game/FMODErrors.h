#ifndef GAME_FMODERRORS_H
#define GAME_FMODERRORS_H

#include "toshi/Defines.h"

// What FMOD's fmod_errors.h has: the text for each error. Nothing in the game
// calls it any more, so only its strings are left (see TSTRIPPED).
static const TCHAR *FMOD_ErrorString(TINT a_iError) TSTRIPPED;
static const TCHAR *FMOD_ErrorString(TINT a_iError)
{
    switch (a_iError) {
    case 0:
        return "No errors";
    case 1:
        return "Cannot call this command after FSOUND_Init.  Call FSOUND_Close first.";
    case 2:
        return "This command failed because FSOUND_Init was not called";
    case 3:
        return "Playing the sound failed.";
    case 4:
        return "Error initializing output device.";
    case 5:
        return "The output device is already in use and cannot be reused.";
    case 6:
        return "Soundcard does not support the features needed for this soundsystem (16bit stereo output)";
    case 7:
        return "Error setting cooperative level for hardware.";
    case 8:
        return "Error creating hardware sound buffer.";
    case 9:
        return "File not found";
    case 10:
        return "Unknown file format";
    case 11:
        return "Error loading file";
    case 12:
        return "Not enough memory ";
    case 13:
        return "The version number of this file format is not supported";
    case 14:
        return "An invalid parameter was passed to this function";
    case 15:
        return "Tried to use an EAX command on a non EAX enabled channel or output.";
    case 16:
        return "Failed to allocate a new channel";
    case 17:
        return "Recording not supported on this device";
    case 18:
        return "Required Mediaplayer codec is not installed";
    default:
        return "Unknown error";
    }
}

#endif
