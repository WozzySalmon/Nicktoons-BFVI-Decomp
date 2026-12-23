#ifndef TOSHI_TCOMPRESS_H
#define TOSHI_TCOMPRESS_H

#include "toshi/Defines.h"

class TFile;

// Toshi's compression (as in OpenBarnyard; only the unpacking is in the game).
// Code in game/Unk7F18FCB0.cpp.
class TCompress {
public:
    enum {
        ERROR_OK = 0,
        ERROR_WRONG_MAGIC = -1,
        ERROR_WRONG_VERSION = -2,
        ERROR_WRONG_SIZE = -3,
        ERROR_WRONG_HEADERSIZE = -4,
    };

    struct Header {
        TUINT32 m_uiMagic;          // 0x0: "BTEC", its bytes reversed
        TUINT32 m_uiVersion;        // 0x4: 1.2
        TUINT32 m_uiCompressedSize; // 0x8
        TUINT32 m_uiSize;           // 0xC
    };

    // Reads the header; puts the file back if it isn't one.
    static TINT GetHeader(TFile *a_pFile, Header &a_rHeader) __asm__("fn_7F18FE78");
    // Unpacks the file into a_pBuffer and returns the size, or an error.
    static TINT Decompress(TFile *a_pFile, Header *a_pHeader, TUINT8 *a_pBuffer, TUINT32 a_uiSize) __asm__("fn_7F18FF50");
    // Reads what to do next: a_ruiSize bytes from the file (a_rbNoOffset), or
    // from a_riOffset bytes back in the output. Returns the bytes read.
    static TINT GetCommand(TFile *a_pFile, TBOOL &a_rbNoOffset, TINT &a_riSize, TINT &a_riOffset) __asm__("fn_7F19004C");
};

#endif
