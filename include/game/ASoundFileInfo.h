#ifndef GAME_ASOUNDFILEINFO_H
#define GAME_ASOUNDFILEINFO_H

#include "toshi/TFile.h"

// Where a sound file is on the disc.
struct ASoundFileInfo : public TNativeFileInfo {
    ASoundFileInfo()
    {
        Offset = 0;
        Length = 0;
    }
};

#endif
