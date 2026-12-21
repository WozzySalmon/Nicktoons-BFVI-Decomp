// Unit 0x7F014BB4: Audio manager and its free wrapper helpers.
// Seeded with verified free wrapper functions; remaining functions still
// original bytes until matched.

#include <new>
#include "toshi/Defines.h"
#include "toshi/T2DList.h"
#include "toshi/T2Vector.h"

class TUnk801350D0 {
public:
    void Unk7F01AF7C(TINT a_iArg) __asm__("fn_7F01AF7C");
    TINT Unk7F01AFA0(TINT a_iArg) __asm__("fn_7F01AFA0");
    void Unk7F01B38C(TINT a_iArg) __asm__("fn_7F01B38C");
    void Unk7F01B4C8() __asm__("fn_7F01B4C8");

    TUINT8 m_aUnk00[0x7f38];
    TINT m_iUnk7F38;
};

extern TUnk801350D0 *lbl_801350D0 __asm__("lbl_801350D0");

TINT fn_7F015AA4(TINT a_iArg) __asm__("fn_7F015AA4");
void fn_7F015B5C(TINT a_iArg) __asm__("fn_7F015B5C");
void fn_7F015CA8(TINT a_iArg) __asm__("fn_7F015CA8");
void fn_7F016090() __asm__("fn_7F016090");

TINT fn_7F015AA4(TINT a_iArg)
{
    return lbl_801350D0->Unk7F01AFA0(a_iArg);
}

void fn_7F015B5C(TINT a_iArg)
{
    lbl_801350D0->Unk7F01AF7C(a_iArg);
}

void fn_7F015CA8(TINT a_iArg)
{
    lbl_801350D0->Unk7F01B38C(a_iArg);
}

void fn_7F016090()
{
    lbl_801350D0->Unk7F01B4C8();
}

TINT fn_7F015D4C() __asm__("fn_7F015D4C");

TINT fn_7F015D4C()
{
    return lbl_801350D0->m_iUnk7F38;
}

TINT fn_7F016018() __asm__("fn_7F016018");

TINT fn_7F016018()
{
    return 0x11;
}

// The sound data holder at the audio manager's 0x7b04.
class TUnk7F014BB4 {
public:
    void Unk7F014CA8();
};

void TUnk7F014BB4::Unk7F014CA8()
{
}

// The sound stream base whose vtable is lbl_80045C50.
class TUnk7F01F6B4 {
public:
    void Unk7F020064();
    void Unk7F020934();
};

void TUnk7F01F6B4::Unk7F020064()
{
}

void TUnk7F01F6B4::Unk7F020934()
{
}

class ASoundVoiceBuffer : public T2DList<ASoundVoiceBuffer>::Node {};
class ASoundStream : public T2DList<ASoundStream>::Node {};
class ASoundVoicePart : public T2DList<ASoundVoicePart>::Node {};
class ASoundVoice : public T2DList<ASoundVoice>::Node {};

template <>
TINT T2Vector<TINT, 12>::Size() const
{
    return m_iNumElements;
}

template <>
T2DList<ASoundVoiceBuffer>::Iterator T2DList<ASoundVoiceBuffer>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

template <>
ASoundStream *T2DList<ASoundStream>::Front() const
{
    return static_cast<ASoundStream *>(m_oRoot.m_pNext);
}

template <>
T2DList<ASoundStream>::Iterator T2DList<ASoundStream>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

template <>
T2DList<ASoundVoicePart>::Iterator T2DList<ASoundVoicePart>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

template <>
T2DList<ASoundVoice>::Iterator T2DList<ASoundVoice>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}
