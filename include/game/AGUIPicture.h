#ifndef GAME_AGUIPICTURE_H
#define GAME_AGUIPICTURE_H

#include "game/AGUIFadeAnimation.h"
#include "game/AGUIScaleAnimation.h"
#include "toshi/T2GUIPolygon.h"
#include "toshi/T2GUIRectangle.h"

// A picture that can fade and change its size (0x16C bytes). Code in
// game/AGUIPicture.cpp.
class AGUIPicture : public T2GUIRectangle {
public:
    AGUIPicture();
    virtual ~AGUIPicture();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void PlayFade(TBOOL a_bPlaying);
    void PlayScaling(TBOOL a_bPlaying);
    // The flags are AGUIText's.
    void SetAnimFlag(TUINT32 a_uiFlag, TBOOL a_bSet);
    void StartFade(const AAnimatedValueSettings &a_rcSettings, T2GUIElement *a_pElement);
    void StartScaling(const AAnimatedValueSettings &a_rcSettings, T2GUIElement *a_pElement);

    TBOOL HasAnimFlag(TUINT8 a_uiFlag) const TSTRIPPED;

    AGUIFadeAnimation m_oFade;    // 0x78
    AGUIScaleAnimation m_oScaling; // 0xF0
    TUINT8 m_uiAnimFlags;    // 0x168
};

inline TBOOL AGUIPicture::HasAnimFlag(TUINT8 a_uiFlag) const { return (m_uiAnimFlags & a_uiFlag) != 0; }

// A textured polygon that can (0x15C bytes). Code in game/AGUIPolygon.cpp.
class AGUIPolygon : public T2GUIPolygon {
public:
    AGUIPolygon();
    virtual ~AGUIPolygon();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);

    void PlayFade(TBOOL a_bPlaying);
    void PlayScaling(TBOOL a_bPlaying);
    void SetAnimFlag(TUINT32 a_uiFlag, TBOOL a_bSet);
    void StartScaling(const AAnimatedValueSettings &a_rcSettings, T2GUIElement *a_pElement);
    void SetAnimated(TBOOL a_bAnimated);
    void ResetFade();
    void ResetScaling();

    TBOOL HasAnimFlag(TUINT8 a_uiFlag) const TSTRIPPED;

    AGUIFadeAnimation m_oFade;    // 0x68
    AGUIScaleAnimation m_oScaling; // 0xE0
    TUINT8 m_uiAnimFlags;    // 0x158
};

inline TBOOL AGUIPolygon::HasAnimFlag(TUINT8 a_uiFlag) const { return (m_uiAnimFlags & a_uiFlag) != 0; }

#endif
