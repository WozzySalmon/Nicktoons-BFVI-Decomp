#ifndef GAME_TUNK7F0A8F68_H
#define GAME_TUNK7F0A8F68_H

#include "toshi/Defines.h"

// A view of a GameCube TPL file (pictures) held in memory (TUnk7F24547C in
// Nicktoons Unite!): the save code reads the memory card file's icon and
// banner with it. The file has the offset of its image table at 8; the table
// has 8 bytes per picture (the offsets of its header and its palette's), and
// a picture's header has the offset of the data at 8. Code in
// game/Unk7F0A8F68.cpp.
class TUnk7F0A8F68 {
public:
    // The header of picture a_iImage (TNULL if there is none).
    void *GetImageHeader(TINT a_iImage);
    void *GetBase();
    void *GetImageTable();
    void *GetImageEntry(TINT a_iImage);
    // The file's address plus the offset at a_pOffset (TNULL for 0).
    void *Resolve(const TINT *a_pOffset);
    void *GetImageData(const void *a_pImageHeader);

    void *m_pFile; // 0x0
};

#endif
