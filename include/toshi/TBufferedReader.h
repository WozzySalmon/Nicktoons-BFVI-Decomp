#ifndef TOSHI_TBUFFEREDREADER_H
#define TOSHI_TBUFFEREDREADER_H

#include "toshi/Defines.h"

// A buffered reader (0x30 bytes) over callbacks that read and seek the real
// file: TNativeFile reads the disc through it. It could also write, but nothing
// does. Code in toshi/TBufferedReader.cpp.
class TBufferedReader {
public:
    enum MODE {
        MODE_READ,
        MODE_WRITE,
        MODE_CLOSED,
    };

    // Reads a_iSize bytes into a_pBuffer and returns the count read.
    typedef TINT (*t_ReadFunc)(void *a_pBuffer, TINT a_iSize, void *a_pUserData);
    typedef TINT (*t_WriteFunc)(void *a_pBuffer, TINT a_iSize, void *a_pUserData);
    // Moves the real file's position (a_iOrigin 0: set, 1: from the current
    // position).
    typedef void (*t_SeekFunc)(TINT a_iOrigin, TINT a_iOffset, void *a_pUserData);

    // Allocates a buffer of a_iSize bytes aligned to a_iAlignment.
    TBufferedReader(TINT a_iSize, TINT a_iAlignment);
    ~TBufferedReader();

    void SetCallbacks(t_ReadFunc a_fnRead, t_SeekFunc a_fnSeek)
    {
        m_fnRead = a_fnRead;
        m_fnSeek = a_fnSeek;
    }

    void Open(TINT a_eMode, TINT a_iFileSize, void *a_pUserData);
    void Close();
    TINT Read(void *a_pBuffer, TINT a_iSize);
    TINT Tell();
    void Seek(TINT a_iOrigin, TINT a_iOffset);

    void *m_pBuffer;       // 0x0
    TINT m_iBufferSize;    // 0x4
    TINT m_iAlignment;     // 0x8
    TINT m_iFileSize;      // 0xC
    TINT m_iBufferPos;     // 0x10
    TINT m_iFilePos;       // 0x14: where the real file is
    TINT m_iPosition;      // 0x18: where the reader is
    TINT m_eMode;          // 0x1C
    void *m_pUserData;     // 0x20
    t_WriteFunc m_fnWrite; // 0x24
    t_ReadFunc m_fnRead;   // 0x28
    t_SeekFunc m_fnSeek;   // 0x2C
};

#endif
