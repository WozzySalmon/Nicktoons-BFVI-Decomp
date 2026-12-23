#ifndef GAME_TUNK80135120_H
#define GAME_TUNK80135120_H

#include "game/TUnkSingletonBase.h"
#include "toshi/TStack.h"

class AAnimationPoseList;
class TModelSub44;
class TUnk7F024C54;

// The object at lbl_80135120, which has the entity types' animations (0x20C
// bytes). Code in game/Unk7F024474.cpp.
class TUnk80135120 : public TUnkSingletonBase<TUnk80135120> {
public:
    TUnk80135120() __asm__("fn_7F024C54");
    virtual ~TUnk80135120();

    void Unk7F024E84() __asm__("fn_7F024E84");

    AAnimationPoseList *Unk7F024D3C(const TCHAR *a_szType, TModelSub44 *a_pUnk) __asm__("fn_7F024D3C");

    static TUnk80135120 *ms_pSingleton __asm__("lbl_80135120");

    TStack<TUnk7F024C54 *, 128> m_oUnk04; // 0x4
};

extern TUnk80135120 *lbl_80135120 __asm__("lbl_80135120");

#endif
