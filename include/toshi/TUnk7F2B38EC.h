#ifndef TOSHI_TUNK7F2B38EC_H
#define TOSHI_TUNK7F2B38EC_H

#include "toshi/Defines.h"
#include "toshi/TMemory.h"

class TUnk7F2B38EC;

class TUnk7F2B3908 {
public:
    TUnk7F2B38EC *m_pNext; // 0x0
    TUnk7F2B38EC *m_pPrev; // 0x4
    TUINT8 *m_pData;       // 0x8
    TUINT32 m_uiUnk0C;     // 0xC
    TUINT32 m_uiSize;      // 0x10
    TUINT32 m_uiFlags;     // 0x14
};

class TUnk7F2B38EC : public TUnk7F2B3908 {
public:
    TUnk7F2B38EC();
    virtual void *Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void *Unk18() = 0;
    virtual void Unk20();
    virtual void Unk28();
    virtual ~TUnk7F2B38EC();

    void Unk7F2B3968();
};

class TUnk7F2B39D4 : public TUnk7F2B38EC {
public:
    TUnk7F2B39D4(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag);
    virtual ~TUnk7F2B39D4();

    virtual void *Unk08();
    virtual void Unk10();
    virtual void *Unk18();
};

class TUnk7F2B3B28 : public TUnk7F2B38EC {
public:
    TUnk7F2B3B28(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag);
    virtual ~TUnk7F2B3B28();

    virtual void *Unk08();
    virtual void Unk10();
    virtual void *Unk18();
    virtual void Unk20();
    virtual void Unk28();

    TINT16 m_uiNumBuffers; // 0x1C
    TINT16 m_uiCurrent;    // 0x1E
    struct Buffer {
        TUINT8 *m_pData; // 0x0
        TUINT32 m_uiPad; // 0x4
    };
    Buffer m_aBuffers[2]; // 0x20
};

class TUnk7F2B3DA0 : public TUnk7F2B38EC {
public:
    TUnk7F2B3DA0(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag);
    virtual ~TUnk7F2B3DA0();

    virtual void *Unk08();
    virtual void Unk10();
    virtual void *Unk18();
    virtual void Unk20();
    virtual void Unk28();

    TUINT32 m_uiUnk1C; // 0x1C
    TUINT32 m_uiUnk20; // 0x20
};

#endif
