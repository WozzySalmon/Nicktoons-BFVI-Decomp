#ifndef GAME_TUNK7F0703CC_H
#define GAME_TUNK7F0703CC_H

#include "game/TUnk7F06F378.h"
#include "game/TUnk7F070970.h"
#include "game/T2GUIPolygon.h"
#include "game/T2GUIRectangle.h"

// A picture that can fade and change its size (0x16C bytes). Code in
// game/Unk7F0703CC.cpp.
class TUnk7F0703CC : public T2GUIRectangle {
public:
    TUnk7F0703CC();
    virtual ~TUnk7F0703CC();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void PlayFade(TBOOL a_bPlaying);
    void PlayScaling(TBOOL a_bPlaying);
    // The flags are TUnk7F071B74's.
    void SetFlag168(TUINT32 a_uiFlag, TBOOL a_bSet);
    void StartFade(const TUnk7F0676F4 &a_rcSettings, T2GUIElement *a_pElement);
    void StartScaling(const TUnk7F0676F4 &a_rcSettings, T2GUIElement *a_pElement);

    TBOOL IsFlag168(TUINT8 a_uiFlag) const TSTRIPPED;

    TUnk7F06F378 m_oFade;    // 0x78
    TUnk7F070970 m_oScaling; // 0xF0
    TUINT8 m_uiFlags168;     // 0x168
};

inline TBOOL TUnk7F0703CC::IsFlag168(TUINT8 a_uiFlag) const { return (m_uiFlags168 & a_uiFlag) != 0; }

// A textured polygon that can (0x15C bytes). Code in game/Unk7F07016C.cpp.
class TUnk7F0701C0 : public T2GUIPolygon {
public:
    TUnk7F0701C0();
    virtual ~TUnk7F0701C0();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);

    void PlayFade(TBOOL a_bPlaying);
    void PlayScaling(TBOOL a_bPlaying);
    void SetFlag158(TUINT32 a_uiFlag, TBOOL a_bSet);
    void StartScaling(const TUnk7F0676F4 &a_rcSettings, T2GUIElement *a_pElement);
    void SetAnimated(TBOOL a_bAnimated);
    void ResetFade();
    void ResetScaling();

    TBOOL IsFlag158(TUINT8 a_uiFlag) const TSTRIPPED;

    TUnk7F06F378 m_oFade;    // 0x68
    TUnk7F070970 m_oScaling; // 0xE0
    TUINT8 m_uiFlags158;     // 0x158
};

inline TBOOL TUnk7F0701C0::IsFlag158(TUINT8 a_uiFlag) const { return (m_uiFlags158 & a_uiFlag) != 0; }

#endif
