// TParticleKeyframe colour keyframe code (game/Unk7F0A2C98).

#include <new>
#include "toshi/Defines.h"
#include "toshi/TArray.h"
#include "toshi/TMath.h"
#include "toshi/TRandom.h"

extern TINT lbl_80135344 __asm__("lbl_80135344");
extern TINT lbl_80135348 __asm__("lbl_80135348");
extern TINT lbl_8013534C __asm__("lbl_8013534C");
extern TINT lbl_80135350 __asm__("lbl_80135350");

template <class T>
struct TBufferHash;

template <>
struct TBufferHash<TFLOAT> {
    static TINT GetShift() { return lbl_80135344; }
    static TINT GetMask() { return lbl_80135348; }
};

template <>
struct TBufferHash<TUINT32> {
    static TINT GetShift() { return lbl_8013534C; }
    static TINT GetMask() { return lbl_80135350; }
};

template <class T, TINT BUFSIZE>
class TSharedBuffer {
public:
    class TNode {
    public:
        T &GetElement(TINT a_iIndex) { return m_aElements[a_iIndex]; }

        T m_aElements[BUFSIZE];
    };

    T &At(TINT a_iIndex)
    {
        TINT iSubIndex = a_iIndex & TBufferHash<T>::GetMask();
        TINT iMainIndex = a_iIndex >> TBufferHash<T>::GetShift();
        return m_oArray[iMainIndex]->GetElement(iSubIndex);
    }

    TArray<TNode *> m_oArray;
};

class TGenericParticles;

class TGenericParticlesSettings {
public:
    static TUINT32 ConvertColourToSKUColour(TUINT32 a_uiColour) __asm__("fn_7F09E480");
};

class TParticleKeyframe {
public:
    struct TRBHeader {
        TUINT m_uiUnk00;
        TUINT16 m_uiEasing;
        TINT16 m_iLoopType;
        TUINT m_eType;
        TFLOAT m_fTime;
        TUINT m_uiSize;
        TUINT m_uiUnk14;
    };

    struct ColourData : TRBHeader {
        TUINT32 m_uiColour;
    };

    typedef void (*t_StartFn)(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey);
    typedef void (*t_UpdateFn)(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, void *a_pState);
    typedef void (*t_UpdateParticleFn)(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TINT a_iParticle);

    static void SetPrevKey(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey) __asm__("fn_7F0A2CF4");
    static void DefaultUpdate(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, void *a_pState) __asm__("fn_7F0A2CF0");

    TFLOAT Ease(TFLOAT a_fT) const __asm__("fn_7F0A2AD8");
    TUINT32 GetColour(TGenericParticles *a_pParticles, TINT a_iParticle) __asm__("fn_7F0A2D74");

    TRBHeader *m_pData;                    // 0x00
    TParticleKeyframe *m_pPrev;            // 0x04
    t_StartFn m_fnStart;                   // 0x08
    t_UpdateFn m_fnUpdate;                 // 0x0C
    t_UpdateParticleFn m_fnUpdateParticle; // 0x10
};

class TParticleKeyframeColour {
public:
    static void Link(TParticleKeyframe *a_pKey) __asm__("fn_7F0A2C98");
    static void UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TINT a_iParticle) __asm__("fn_7F0A2CFC");
};

class TGenericParticles {
public:
    TUINT8 m_aUnk00[0x60];
    TSharedBuffer<TFLOAT, 32> m_afLife;            // 0x60
    TUINT8 m_aUnk70[0x40];
    TSharedBuffer<TUINT32, 32> m_auiColour;        // 0xB0
    TSharedBuffer<TUINT32, 32> m_apCurColourKey;   // 0xC0
};

void TParticleKeyframeColour::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = TParticleKeyframe::SetPrevKey;
    a_pKey->m_fnUpdate = TParticleKeyframe::DefaultUpdate;
    a_pKey->m_fnUpdateParticle = UpdateParticle;
    TParticleKeyframe::ColourData *pData = (TParticleKeyframe::ColourData *)a_pKey->m_pData;
    pData->m_uiColour = TGenericParticlesSettings::ConvertColourToSKUColour(pData->m_uiColour);
}

void TParticleKeyframe::DefaultUpdate(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, void *a_pState)
{
}

void TParticleKeyframe::SetPrevKey(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey)
{
    a_pKey->m_pPrev = a_pPrevKey;
}

void TParticleKeyframeColour::UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TINT a_iParticle)
{
    TParticleKeyframe *pCurKey = (TParticleKeyframe *)a_pParticles->m_apCurColourKey.At(a_iParticle);

    if (pCurKey == a_pKey)
        return;

    if (pCurKey != TNULL && pCurKey->m_pData != TNULL)
    {
        TParticleKeyframe::ColourData *pData = (TParticleKeyframe::ColourData *)pCurKey->m_pData;
        a_pParticles->m_auiColour.At(a_iParticle) = pData->m_uiColour;
    }

    a_pParticles->m_apCurColourKey.At(a_iParticle) = (TUINT32)a_pKey;
}

TUINT32 TParticleKeyframe::GetColour(TGenericParticles *a_pParticles, TINT a_iParticle)
{
    TFLOAT fT = a_pParticles->m_afLife.At(a_iParticle);
    TParticleKeyframe::TRBHeader *pData = m_pData;

    if (m_pPrev != TNULL) {
        TFLOAT fPrevTime = ((TParticleKeyframe::TRBHeader *)m_pPrev->m_pData)->m_fTime;
        fT = fT - fPrevTime;
        fT = fT / (pData->m_fTime - fPrevTime);
    } else {
        fT = fT / pData->m_fTime;
    }

    TMath::Clip(fT, 0.0f, 1.0f);
    fT = Ease(fT);

    TINT iT = (TINT)(fT * 255.0f);
    TUINT32 uiColour = a_pParticles->m_auiColour.At(a_iParticle);
    TUINT32 uiTo = ((TParticleKeyframe::ColourData *)m_pData)->m_uiColour;

    TUINT uiB = uiColour & 0xFF;
    TUINT uiG = (uiColour >> 8) & 0xFF;
    TUINT uiR = (uiColour >> 16) & 0xFF;
    TUINT uiA = uiColour >> 24;

    return ((TINT((uiTo & 0xFF) - uiB) * iT >> 8) + uiB & 0xFF) |
           (((TINT(((uiTo >> 8) & 0xFF) - uiG) * iT >> 8) + uiG & 0xFF) << 8) |
           (((TINT(((uiTo >> 16) & 0xFF) - uiR) * iT >> 8) + uiR & 0xFF) << 16) |
           (((TINT((uiTo >> 24) - uiA) * iT >> 8) + uiA) * 0x1000000);
}

TRandom lbl_800CD19C;
