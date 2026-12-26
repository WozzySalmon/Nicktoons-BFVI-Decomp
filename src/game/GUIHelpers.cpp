// Small functions for the GUI's elements.
#include <new>
#include "toshi/TEmptyName.h"
#include "toshi/TMath.h"
#include "toshi/T2GUIFont.h"
#include "game/GUIHelpers.h"
#include "toshi/T2GUIElement.h"
#include "toshi/T2GUIPolygon.h"
#include "toshi/TMathConstants.h"


void GetElementColour(T2GUIElement *a_pElement, TFLOAT &a_rfR, TFLOAT &a_rfG, TFLOAT &a_rfB, TFLOAT &a_rfA)
{
    UnpackColour(a_pElement->m_uiColour, a_rfR, a_rfG, a_rfB, a_rfA);
}

void UnpackColour(TUINT32 a_uiColour, TFLOAT &a_rfR, TFLOAT &a_rfG, TFLOAT &a_rfB, TFLOAT &a_rfA)
{
    a_rfR = (TFLOAT)(TINT)(a_uiColour >> 24) / 255.0f;
    a_rfG = (TFLOAT)(TINT)((a_uiColour >> 16) & 0xFF) / 255.0f;
    a_rfB = (TFLOAT)(TINT)((a_uiColour >> 8) & 0xFF) / 255.0f;
    a_rfA = (TFLOAT)(TINT)(a_uiColour & 0xFF) / 255.0f;
}

// Removed by the linker: only its 255.0f is left.
TUINT32 PackGrey(TFLOAT a_fValue) TSTRIPPED;
TUINT32 PackGrey(TFLOAT a_fValue)
{
    return PackColour(a_fValue, a_fValue, a_fValue, a_fValue);
}

void SetElementRGB(T2GUIElement *a_pElement, TFLOAT a_fR, TFLOAT a_fG, TFLOAT a_fB)
{
    TFLOAT fR, fG, fB, fA;
    GetElementColour(a_pElement, fR, fG, fB, fA);
    a_pElement->SetColour(PackColour(a_fR, a_fG, a_fB, fA));
}

TFLOAT GetColourDistance(TUINT32 a_uiColour1, TUINT32 a_uiColour2)
{
    TINT iR = (a_uiColour1 >> 24) - (a_uiColour2 >> 24);
    TINT iG = ((a_uiColour1 >> 16) & 0xFF) - ((a_uiColour2 >> 16) & 0xFF);
    TINT iB = ((a_uiColour1 >> 8) & 0xFF) - ((a_uiColour2 >> 8) & 0xFF);
    TFLOAT fR = __builtin_abs(iR) / 255.0f;
    TFLOAT fG = __builtin_abs(iG) / 255.0f;
    TFLOAT fB = __builtin_abs(iB) / 255.0f;
    return TMath::Max(fR, fG, fB);
}

TBOOL StepColour(TUINT32 a_uiColour, TUINT32 a_uiTarget, TUINT32 &a_ruiOut, TBOOL a_bAlpha, TFLOAT a_fStep)
{
    TFLOAT fR = (TFLOAT)(TINT)(a_uiColour >> 24) / 255.0f;
    TFLOAT fG = (TFLOAT)(TINT)((a_uiColour >> 16) & 0xFF) / 255.0f;
    TFLOAT fB = (TFLOAT)(TINT)((a_uiColour >> 8) & 0xFF) / 255.0f;
    TFLOAT fA = (TFLOAT)(TINT)(a_uiColour & 0xFF) / 255.0f;
    TFLOAT fTargetR = (TFLOAT)(TINT)(a_uiTarget >> 24) / 255.0f;
    TFLOAT fTargetG = (TFLOAT)(TINT)((a_uiTarget >> 16) & 0xFF) / 255.0f;
    TFLOAT fTargetB = (TFLOAT)(TINT)((a_uiTarget >> 8) & 0xFF) / 255.0f;
    TFLOAT fTargetA = (TFLOAT)(TINT)(a_uiTarget & 0xFF) / 255.0f;
    if (!(fR <= fTargetR)) {
        fR -= a_fStep;
        TMath::Clip(fR, fTargetR, g_fMaxFloat);
    } else {
        fR += a_fStep;
        TMath::Clip(fR, 0.0f, fTargetR);
    }
    if (!(fG <= fTargetG)) {
        fG -= a_fStep;
        TMath::Clip(fG, fTargetG, g_fMaxFloat);
    } else {
        fG += a_fStep;
        TMath::Clip(fG, 0.0f, fTargetG);
    }
    if (!(fB <= fTargetB)) {
        fB -= a_fStep;
        TMath::Clip(fB, fTargetB, g_fMaxFloat);
    } else {
        fB += a_fStep;
        TMath::Clip(fB, 0.0f, fTargetB);
    }
    if (a_bAlpha == TTRUE) {
        if (!(fA <= fTargetA)) {
            fA -= a_fStep;
            TMath::Clip(fA, fTargetA, g_fMaxFloat);
        } else {
            fA += a_fStep;
            TMath::Clip(fA, 0.0f, fTargetA);
        }
    }
    a_ruiOut = PackColour(fR, fG, fB, fA);
    if (a_bAlpha == TTRUE) {
        if (a_ruiOut == a_uiTarget)
            return TTRUE;
    } else if (fR == fTargetR && fG == fTargetG && fB == fTargetB) {
        return TTRUE;
    }
    return TFALSE;
}

// Removed by the linker: only its numbers are left.
TUINT32 ScaleColour(TUINT32 a_uiColour, TFLOAT a_fScale) TSTRIPPED;
TUINT32 ScaleColour(TUINT32 a_uiColour, TFLOAT a_fScale)
{
    TFLOAT fR = (TFLOAT)(TINT)(a_uiColour >> 24) / 255.0f;
    TFLOAT fG = (TFLOAT)(TINT)((a_uiColour >> 16) & 0xFF) / 255.0f;
    TFLOAT fB = (TFLOAT)(TINT)((a_uiColour >> 8) & 0xFF) / 255.0f;
    TFLOAT fA = (TFLOAT)(TINT)(a_uiColour & 0xFF) / 255.0f;
    return PackColour(fR * a_fScale, fG * a_fScale, fB * a_fScale, fA);
}

void SetElementScale(T2GUIElement *a_pElement, TFLOAT a_fScale)
{
    T2GUITransform &rTransform = a_pElement->GetTransform();
    TFLOAT fX, fY;
    rTransform.GetTranslation(fX, fY);
    rTransform.SetIdentity();
    rTransform.Scale(a_fScale, a_fScale);
    rTransform.SetTranslation(fX, fY);
}

void SetElementScale(T2GUIElement *a_pElement, TFLOAT a_fScaleX, TFLOAT a_fScaleY)
{
    T2GUITransform &rTransform = a_pElement->GetTransform();
    TFLOAT fX, fY;
    rTransform.GetTranslation(fX, fY);
    rTransform.SetIdentity();
    rTransform.Scale(a_fScaleX, a_fScaleY);
    rTransform.SetTranslation(fX, fY);
}

void MirrorPicture(T2GUIPolygon *a_pPicture)
{
    TVector2 *pUVs = a_pPicture->m_pUVs;
    TVector2 avUVs[4];
    avUVs[0] = pUVs[1];
    avUVs[1] = pUVs[0];
    avUVs[2] = pUVs[3];
    avUVs[3] = pUVs[2];
    for (TINT i = 0; i < 4; i++)
        pUVs[i] = avUVs[i];
}

TBOOL IsPictureMirrored(T2GUIPolygon *a_pPicture)
{
    TVector2 *pUVs = a_pPicture->m_pUVs;
    return pUVs[0].x > pUVs[1].x;
}

#define IS_SPACE(C) ((((C)&0xFF) - 9 <= 4u || ((C)&0xFF) == 0x20) && ((C)&~0xFF) == 0)

TFLOAT GetLongestLineWidth(const TWCHAR *a_wszText, T2GUIFont *a_pFont, TFLOAT a_fMaxWidth, TFLOAT a_fScale)
{
    T2GUIFontDef *pFontDef = a_pFont->m_pFontDef;
    TFLOAT fLongest = 0.0f;
    TFLOAT fBreakWidth = 0.0f;
    if (a_wszText && a_pFont) {
        do {
            while (*a_wszText != 0 && IS_SPACE(*a_wszText) && *a_wszText != '\n')
                a_wszText++;
            if (*a_wszText == '\n') {
                a_wszText++;
            } else {
                if (*a_wszText == 0)
                    break;
                TFLOAT fWidth = 0.0f;
                const TWCHAR *pBreak = TNULL;
                for (;;) {
                    TUINT uiChar = *a_wszText;
                    if (uiChar >= pFontDef->m_uiMinCharacter && uiChar <= pFontDef->m_uiMaxCharacter) {
                        T2GUIFontDefCharacterData *pData =
                            &pFontDef->m_pCharactersData[pFontDef->m_pCharactersMap[uiChar - pFontDef->m_uiMinCharacter]];
                        if (pData)
                            fWidth += (pData->m_iLeftPadding + pData->m_uiCharWidth + pData->m_iRightPadding +
                                       pFontDef->m_iLetterSpacing) *
                                      a_fScale;
                    }
                    if (*a_wszText == '\n') {
                        pBreak = a_wszText;
                        fBreakWidth = fWidth;
                        a_wszText++;
                        break;
                    }
                    if (IS_SPACE(*a_wszText)) {
                        pBreak = a_wszText;
                        fBreakWidth = fWidth;
                    }
                    a_wszText++;
                    if (*a_wszText == 0)
                        break;
                    if (fWidth > a_fMaxWidth)
                        break;
                }
                if (*a_wszText == 0) {
                    fBreakWidth = fWidth;
                } else if (pBreak) {
                    a_wszText = pBreak;
                    if (fBreakWidth > fLongest)
                        fLongest = fBreakWidth;
                }
            }
        } while (*a_wszText != 0);
        if (fBreakWidth > fLongest)
            fLongest = fBreakWidth;
    }
    return fLongest;
}

void AddChildRight(T2GUIElement *a_pParent, T2GUIElement *a_pChild, TFLOAT a_fGap, TFLOAT a_fScale)
{
    TFLOAT fWidth, fHeight;
    a_pChild->GetDimensions(fWidth, fHeight);
    TFLOAT fParentWidth, fParentHeight;
    a_pParent->GetDimensions(fParentWidth, fParentHeight);
    SetElementScale(a_pChild, a_fScale);
    fWidth *= a_fScale;
    fHeight *= a_fScale;
    a_pChild->SetDimensions(fWidth, fHeight);
    a_pChild->SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
    a_pChild->GetTransform().SetTranslation(fParentWidth + a_fGap, 0.0f);
    a_pParent->AddChildTail(a_pChild);
    a_pParent->SetDimensions(fParentWidth + fWidth + a_fGap, TMath::Max(fHeight, fParentHeight));
}
