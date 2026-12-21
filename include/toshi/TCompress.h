#ifndef TOSHI_TCOMPRESS_H
#define TOSHI_TCOMPRESS_H

#include "toshi/Defines.h"

class TFile;

class TCompress {
public:
    struct Header {
        TUINT32 m_uiMagic;          // 0x0
        TUINT32 m_uiVersion;        // 0x4
        TUINT32 m_uiCompressedSize; // 0x8
        TUINT32 m_uiSize;           // 0xC
    };

    static TINT GetHeader(TFile *a_pFile, Header &a_rHeader) __asm__("fn_7F18FE78");
    static TINT Decompress(TFile *a_pFile, Header *a_pHeader, TUINT8 *a_pBuffer, TUINT32 a_uiSize) __asm__("fn_7F18FF50");
};

#endif
