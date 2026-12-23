#ifndef GAME_TUNK7F086D6C_H
#define GAME_TUNK7F086D6C_H

#include "toshi/T2DList.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"

// Code in game/Unk7F086C1C.cpp.

// A texture, by name.
struct TUnk7F086EB4Texture {
    void *m_pUnk00;   // 0x0
    void *m_pTexture; // 0x4
};

// The textures of a TRB file (".ttl").
class TUnk7F087270 : public T2GenericDList::Node {
public:
    TUnk7F087270() __asm__("fn_7F087270");
    ~TUnk7F087270();
    TBOOL Unk7F0873FC(TTRB *a_pTRB) __asm__("fn_7F0873FC");

    TString8 m_oStr08;
    TINT m_iUnk14;
    TUINT8 m_aUnk18[8];
    TTRB m_oUnk20;
};

class TUnk7F086FC8List {
public:
    void Unk7F086FC8() __asm__("fn_7F086FC8");
    T2GenericDList::Node *Unk7F086F94();
    void Unk7F08701C(T2GenericDList::Node *a_pNode);

    T2GenericDList::Node m_oRoot;
};

// The loaded texture files (0xC bytes).
class TUnk7F086D6C {
public:
    TUnk7F086D6C() __asm__("fn_7F086D6C");

    void Unk7F086DB0();
    // Adds the textures of a TRB; TNULL when it has none.
    TUnk7F087270 *Unk7F086DD4(TTRB *a_pTRB, const TCHAR *a_szName);
    // Removes and deletes them.
    void Unk7F086E68(TUnk7F087270 *a_pTextures) __asm__("fn_7F086E68");
    TUnk7F086EB4Texture *FindTexture(const TCHAR *a_szName, void *a_pUnk1, void *a_pUnk2) __asm__("fn_7F086EB4");

    TUINT8 m_aUnk00[4];
    TUnk7F086FC8List m_oUnk04;
};

extern TUnk7F086D6C *lbl_801352B8;

#endif
