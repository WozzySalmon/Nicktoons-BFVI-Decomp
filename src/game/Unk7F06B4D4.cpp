// A menu.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/PoolBlocks.h"
#include "game/SoundFunctions.h"
#include "game/TUnk7F0683D0.h"
#include "game/TUnk7F06B4D4.h"
#include "game/TUnk7F06CE24.h"
#include "game/TUnk7F06E174.h"
#include "game/TUnk7F071B74.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"

typedef T2Vector<TUnk7F07347C *, 10> Entries;
typedef T2Vector<T2GUIElement *, 10> Elements;

TUnk7F06B4D4::TUnk7F06B4D4()
    : TUnk7F07347C(TFALSE, TFALSE, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374), m_pMenuStyle(TNULL),
      m_iCurrent(0), m_fDelay(0.2f), m_iLastPressed(-1), m_iPressed(-1), m_bSounds(TTRUE), m_bLockUntilOpen(TFALSE),
      m_iState(STATE_Open), m_fTime(0.0f)
{
    Init();
}

TUnk7F06B4D4::TUnk7F06B4D4(const TUnk7F07347CStyle *a_pFrameStyle, const TUnk7F06B4D4Style *a_pStyle)
    : TUnk7F07347C(TFALSE, TFALSE, a_pFrameStyle), m_pMenuStyle(a_pStyle), m_iCurrent(0), m_fDelay(0.2f),
      m_iLastPressed(-1), m_iPressed(-1), m_bSounds(TTRUE), m_bLockUntilOpen(TFALSE), m_iState(STATE_Open), m_fTime(0.0f)
{
    Init();
}

TUnk7F06B4D4::~TUnk7F06B4D4()
{
    RemoveAll();
}

void TUnk7F06B4D4::RemoveAll()
{
    for (Elements::Iterator it = m_aElements.Begin(), itEnd = m_aElements.End(); it != itEnd; ++it) {
        if (it.Value()) {
            it.Value()->RemoveSelf();
            delete it.Value();
            it.Value() = TNULL;
        }
    }
    m_aElements.Clear();
    m_aEntries.Clear();
}

void TUnk7F06B4D4::Init()
{
    m_bUseSmallSections = TTRUE;
    InitAnimations();
    InitRotation();
    UpdateTransform();
}

void TUnk7F06B4D4::Release()
{
    for (Entries::Iterator it = m_aEntries.Begin(), itEnd = m_aEntries.End(); it != itEnd; ++it)
        it.Value()->Release();
    m_iLastPressed = -1;
    m_iPressed = -1;
}

void TUnk7F06B4D4::Tick(TFLOAT a_fDeltaTime)
{
    TBOOL bPressed = TFALSE;
    TINT i = 0;
    for (Entries::Iterator it = m_aEntries.Begin(), itEnd = m_aEntries.End(); it != itEnd; ++it) {
        if (it.Value()->IsPressed() == TTRUE) {
            m_iLastPressed = i;
            bPressed = TTRUE;
            m_iPressed = i;
        }
        i++;
    }
    if (!bPressed)
        m_iPressed = -1;
    UpdateInput(a_fDeltaTime);
    UpdateAnimation(a_fDeltaTime);
    T2GUIElement::Tick(a_fDeltaTime);
}

TUnk7F0683D0 *TUnk7F06B4D4::AddButton(const TWCHAR *a_wszText, const TUnk7F07347CStyle *a_pFrameStyle, const TUnk7F0683D0Style *a_pTextStyle)
{
    TUnk7F0683D0 *pButton = new (g_apPoolBlocks[0]) TUnk7F0683D0(a_pFrameStyle, a_pTextStyle);
    pButton->SetText(a_wszText);
    m_aEntries.PushBack(pButton);
    m_aElements.PushBack(pButton);
    AddChildTail(pButton);
    return pButton;
}

TUnk7F071B74 *TUnk7F06B4D4::AddText(const TWCHAR *a_wszText, const TUnk7F071B74Style *a_pStyle)
{
    TUnk7F071B74 *pText = new (g_apPoolBlocks[0]) TUnk7F071B74(a_pStyle);
    pText->ShowText(a_wszText, TTRUE);
    m_aElements.PushBack(pText);
    AddChildTail(pText);
    return pText;
}

TUnk7F06EA74 *TUnk7F06B4D4::AddBar(const TWCHAR *a_wszLabel, const TUnk7F071360Style *a_pBarStyle, const TUnk7F06EA74Style *a_pNumberStyle, const TUnk7F06E174Style *a_pStyle)
{
    TUnk7F06EA74 *pBar = new (g_apPoolBlocks[0]) TUnk7F06EA74(a_wszLabel, a_pBarStyle, a_pNumberStyle, a_pStyle);
    m_aEntries.PushBack(pBar);
    m_aElements.PushBack(pBar);
    AddChildTail(pBar);
    return pBar;
}

TUnk7F06DE8C *TUnk7F06B4D4::AddChoice(const TWCHAR *a_wszLabel, TINT a_iNumVisible, const TUnk7F06A4D8Style *a_pValueStyle, const TUnk7F06E174Style *a_pStyle)
{
    TUnk7F06DE8C *pChoice = new (g_apPoolBlocks[0]) TUnk7F06DE8C(a_wszLabel, a_iNumVisible, a_pValueStyle, a_pStyle);
    m_aEntries.PushBack(pChoice);
    m_aElements.PushBack(pChoice);
    AddChildTail(pChoice);
    return pChoice;
}

TUnk7F06F088 *TUnk7F06B4D4::AddList(const TWCHAR *a_wszLabel, TINT a_iNumVisible, const TUnk7F06A4D8Style *a_pValueStyle, const TUnk7F06E174Style *a_pStyle)
{
    TUnk7F06F088 *pList = new (g_apPoolBlocks[0]) TUnk7F06F088(a_wszLabel, a_iNumVisible, a_pValueStyle, a_pStyle);
    m_aEntries.PushBack(pList);
    m_aElements.PushBack(pList);
    AddChildTail(pList);
    return pList;
}

TUnk7F06CE24 *TUnk7F06B4D4::AddSaveSlot(TINT a_iNumber, TUnk7F0A7C28Record *a_pSlot, const TWCHAR *a_wszEmpty, TBOOL a_bUnk)
{
    TUnk7F06CE24 *pSlot = new (g_apPoolBlocks[0]) TUnk7F06CE24(a_iNumber, a_pSlot, a_wszEmpty, a_bUnk);
    m_aEntries.PushBack(pSlot);
    m_aElements.PushBack(pSlot);
    AddChildTail(pSlot);
    return pSlot;
}

void TUnk7F06B4D4::Layout(TINT a_iCurrent)
{
    if (a_iCurrent != -1) {
        m_iCurrent = a_iCurrent;
        PlaySound(SOUND_Open);
    }
    TFLOAT fMaxWidth = 0.0f;
    TFLOAT fY = 0.0f;
    if (m_pMenuStyle)
        fY = m_pMenuStyle->m_fTop;
    for (Elements::Iterator it = m_aElements.Begin(), itEnd = m_aElements.End(); it != itEnd; ++it) {
        TFLOAT fWidth, fHeight;
        it.Value()->GetDimensions(fWidth, fHeight);
        fY += fHeight * 0.5f;
        it.Value()->m_oTransform.SetTranslation(0.0f, fY);
        it.Value()->SetAnchors(1, 4);
        fMaxWidth = TMath::Max(fWidth, fMaxWidth);
        fY += fHeight * 0.5f;
        if (m_pMenuStyle)
            fY += m_pMenuStyle->m_fGap;
    }
    if (m_pMenuStyle) {
        fY -= m_pMenuStyle->m_fGap;
        fY += m_pMenuStyle->m_fBottom;
        fMaxWidth += m_pMenuStyle->m_fMargin;
    }
    SetDimensions(fMaxWidth, fY);
    if (a_iCurrent != -1)
        MarkCurrent();
}

void TUnk7F06B4D4::SetCurrent(TINT a_iCurrent)
{
    m_iCurrent = a_iCurrent;
    MarkCurrent();
}

void TUnk7F06B4D4::SetEnabled(TBOOL a_bEnabled)
{
    for (Entries::Iterator it = m_aEntries.Begin(), itEnd = m_aEntries.End(); it != itEnd; ++it)
        it.Value()->SetEnabled(a_bEnabled);
    if (a_bEnabled)
        MarkCurrent();
    m_bEnabled = a_bEnabled;
}

void TUnk7F06B4D4::SetLocked(TBOOL a_bLocked)
{
    for (Entries::Iterator it = m_aEntries.Begin(), itEnd = m_aEntries.End(); it != itEnd; ++it)
        it.Value()->SetLocked(a_bLocked);
}

void TUnk7F06B4D4::LockUntilOpen(TBOOL a_bLock)
{
    m_bLockUntilOpen = a_bLock;
    SetLocked(a_bLock);
}

void TUnk7F06B4D4::SelectEntry(TINT a_iEntry, TBOOL a_bSelect)
{
    TUnk7F07347C *pEntry = GetEntry(a_iEntry);
    if (a_bSelect == TTRUE) {
        pEntry->Select();
        m_iCurrent = a_iEntry;
    } else {
        pEntry->Deselect();
    }
}

TUnk7F07347C *TUnk7F06B4D4::GetEntry(TINT a_iEntry)
{
    Entries::Iterator it = m_aEntries.Begin(), itEnd = m_aEntries.End();
    for (TINT i = 0; it != itEnd; ++it, i++) {
        if (a_iEntry == i)
            return it.Value();
    }
    return TNULL;
}

void TUnk7F06B4D4::MarkCurrent()
{
    TINT iNumEntries = m_aEntries.Size();
    if (iNumEntries != 0) {
        for (TINT i = 0; i < iNumEntries; i++) {
            if (m_aEntries.At(i)->m_bEnabled)
                SelectEntry(i, TFALSE);
        }
        if (m_aEntries.At(m_iCurrent)->m_bEnabled == TTRUE) {
            SelectEntry(m_iCurrent, TTRUE);
        } else {
            for (TINT i = 0; i < iNumEntries; i++) {
                if (m_aEntries.At(i)->m_bEnabled) {
                    SelectEntry(i, TTRUE);
                    break;
                }
            }
        }
    }
}

void TUnk7F06B4D4::UpdateInput(TFLOAT a_fDeltaTime)
{
    if (m_bEnabled && IsReady()) {
        if (m_fDelay > 0.0f) {
            m_fDelay -= a_fDeltaTime;
        } else {
            AInputManager2 *pInput = AInputManager2::ms_pSingleton;
            if (pInput->GetButtonDown(2) == TTRUE) {
                TINT iOld = m_iCurrent;
                TUnk7F07347C *pEntry;
                do {
                    m_iCurrent--;
                    TMath::Wrap(m_iCurrent, 0, TMath::Max(0, m_aEntries.Size() - 1));
                    pEntry = GetEntry(m_iCurrent);
                } while (pEntry && !pEntry->m_bEnabled && m_iCurrent != iOld);
                if (m_iCurrent != iOld) {
                    m_fDelay = 0.2f;
                    MarkCurrent();
                    PlaySound(SOUND_Move);
                }
            } else if (pInput->GetButtonDown(3) == TTRUE) {
                TINT iOld = m_iCurrent;
                TUnk7F07347C *pEntry;
                do {
                    m_iCurrent++;
                    TMath::Wrap(m_iCurrent, 0, TMath::Max(0, m_aEntries.Size() - 1));
                    pEntry = GetEntry(m_iCurrent);
                } while (pEntry && !pEntry->m_bEnabled && m_iCurrent != iOld);
                if (m_iCurrent != iOld) {
                    m_fDelay = 0.2f;
                    MarkCurrent();
                    PlaySound(SOUND_Move);
                }
            }
        }
    }
}

void TUnk7F06B4D4::PlayBackSound()
{
    PlaySound(SOUND_Back);
}

void TUnk7F06B4D4::SetMenuStyle(const TUnk7F06B4D4Style *a_pStyle)
{
    m_pMenuStyle = a_pStyle;
    Layout(-1);
}

void TUnk7F06B4D4::SetStyles(const TUnk7F07347CStyle *a_pFrameStyle, const TUnk7F07347CStyle *a_pEntryFrameStyle, const TUnk7F06B4D4Style *a_pStyle)
{
    SetStyle(a_pFrameStyle);
    for (Entries::Iterator it = m_aEntries.Begin(), itEnd = m_aEntries.End(); it != itEnd; ++it)
        it.Value()->SetStyle(a_pEntryFrameStyle);
    SetMenuStyle(a_pStyle);
}

void TUnk7F06B4D4::PlaySound(TINT a_iSound)
{
    if (m_bSounds == TTRUE)
        ::PlaySound(a_iSound, -1);
}

void TUnk7F06B4D4::SetState(TINT a_iState)
{
    m_iState = a_iState;
    switch (a_iState) {
    case STATE_Animate:
        m_oShortSide.SetPlaying(TTRUE, TFALSE);
        m_oLongSide.SetPlaying(TTRUE, TFALSE);
        break;
    case STATE_Closed:
        m_oShortSide.SetPlaying(TFALSE, TFALSE);
        m_oLongSide.SetPlaying(TFALSE, TFALSE);
        break;
    case STATE_Opening:
        m_oShortSide.Reset();
        m_oLongSide.Reset();
        m_oShortSide.SetPlaying(TTRUE, TFALSE);
        m_oLongSide.SetPlaying(TTRUE, TFALSE);
        m_oRotation.Reset();
        m_oRotation.SetPlaying(TTRUE);
        UpdateAnimation(0.0f);
        break;
    case STATE_Open:
        m_oShortSide.SetPlaying(TFALSE, TFALSE);
        m_oLongSide.SetPlaying(TFALSE, TFALSE);
        if (m_bLockUntilOpen == TTRUE) {
            Release();
            SetLocked(TFALSE);
        }
        break;
    default:
        m_oShortSide.SetPlaying(TFALSE, TFALSE);
        m_oLongSide.SetPlaying(TFALSE, TFALSE);
        break;
    }
}

void TUnk7F06B4D4::InitAnimations()
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pUnk58;
    TUnk7F0676F4 oShort;
    oShort.m_iUnk0C = 1;
    oShort.m_iUnk18 = 0;
    oShort.m_fUnk00 = pData->m_fUnk5C8;
    oShort.m_fUnk14 = pData->m_fUnk5D4;
    oShort.m_fUnk04 = pData->m_fUnk5CC;
    oShort.m_fUnk10 = pData->m_fUnk5CC;
    oShort.m_fUnk08 = pData->m_fUnk5D0;
    oShort.m_iUnk1C = 2;
    m_oShortSide.SetSettings(oShort);
    TUnk7F0676F4 oLong;
    oLong.m_iUnk0C = 1;
    oLong.m_iUnk18 = 0;
    oLong.m_fUnk00 = pData->m_fUnk5D8;
    oLong.m_fUnk14 = pData->m_fUnk5E4;
    oLong.m_fUnk04 = pData->m_fUnk5DC;
    oLong.m_fUnk10 = pData->m_fUnk5DC;
    oLong.m_fUnk08 = pData->m_fUnk5E0;
    oLong.m_iUnk1C = 2;
    m_oLongSide.SetSettings(oLong);
}

void TUnk7F06B4D4::UpdateAnimation(TFLOAT a_fDeltaTime)
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pUnk58;
    m_fTime += a_fDeltaTime;
    m_oTransform.SetIdentity();
    m_oRotation.Update(a_fDeltaTime);
    m_oShortSide.Update(a_fDeltaTime);
    m_oLongSide.Update(a_fDeltaTime);
    switch (m_iState) {
    case STATE_Closed:
        UpdateTransform();
        if (m_fTime > pData->m_fUnk764 + pData->m_fUnk760)
            SetState(STATE_Animate);
        break;
    case STATE_Opening:
        if (m_fTime > pData->m_fUnk764)
            SetState(STATE_Closed);
        // falls through
    case STATE_Animate:
        UpdateTransform();
        if (m_oShortSide.IsFinished() && m_oLongSide.IsFinished())
            SetState(STATE_Open);
        break;
    }
}

void TUnk7F06B4D4::UpdateTransform()
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    if (fWidth <= fHeight)
        m_oTransform.Scale(m_oShortSide.GetValue(), m_oLongSide.GetValue());
    else
        m_oTransform.Scale(m_oLongSide.GetValue(), m_oShortSide.GetValue());
}

void TUnk7F06B4D4::SetAlpha(TFLOAT a_fAlpha)
{
    TINT iNumElements = m_aElements.Size();
    for (TINT i = 0; i < iNumElements; i++)
        m_aElements.At(i)->SetAlpha(a_fAlpha);
    TUnk7F07347C::SetAlpha(a_fAlpha);
}

void TUnk7F06B4D4::InitRotation()
{
    m_oRotation.AddElement(this);
}

TBOOL TUnk7F06B4D4::IsPressed()
{
    TBOOL bPressed = TFALSE;
    if (IsReady() == TTRUE && m_iPressed != -1)
        bPressed = TTRUE;
    return bPressed;
}

TBOOL TUnk7F06B4D4::IsReady()
{
    if (m_bLockUntilOpen == TTRUE)
        return m_iState == STATE_Open;
    return m_iState == STATE_Open || m_iState == STATE_Animate;
}
