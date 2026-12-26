// A menu.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/AInputMap.h"
#include "game/GUICommon.h"
#include "game/PoolBlocks.h"
#include "game/SoundFunctions.h"
#include "game/AGUIButton.h"
#include "game/AGUIMenu.h"
#include "game/AGUISaveSlot.h"
#include "game/AGUIMenuEntry.h"
#include "game/AGUIText.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"

extern const TFLOAT g_fRepeatTime = 0.5f;

typedef T2Vector<AGUIFrame *, 10> Entries;
typedef T2Vector<T2GUIElement *, 10> Elements;

AGUIMenu::AGUIMenu()
    : AGUIFrame(TFALSE, TFALSE, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame), m_pMenuStyle(TNULL),
      m_iCurrent(0), m_fDelay(0.2f), m_iLastPressed(-1), m_iPressed(-1), m_bSounds(TTRUE), m_bLockUntilOpen(TFALSE),
      m_iState(STATE_Open), m_fTime(0.0f)
{
    Init();
}

AGUIMenu::AGUIMenu(const AGUIFrameStyle *a_pFrameStyle, const AGUIMenuStyle *a_pStyle)
    : AGUIFrame(TFALSE, TFALSE, a_pFrameStyle), m_pMenuStyle(a_pStyle), m_iCurrent(0), m_fDelay(0.2f),
      m_iLastPressed(-1), m_iPressed(-1), m_bSounds(TTRUE), m_bLockUntilOpen(TFALSE), m_iState(STATE_Open), m_fTime(0.0f)
{
    Init();
}

AGUIMenu::~AGUIMenu()
{
    RemoveAll();
}

void AGUIMenu::RemoveAll()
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

void AGUIMenu::Init()
{
    m_bUseSmallSections = TTRUE;
    InitAnimations();
    InitRotation();
    UpdateTransform();
}

void AGUIMenu::Release()
{
    for (Entries::Iterator it = m_aEntries.Begin(), itEnd = m_aEntries.End(); it != itEnd; ++it)
        it.Value()->Release();
    m_iLastPressed = -1;
    m_iPressed = -1;
}

void AGUIMenu::Tick(TFLOAT a_fDeltaTime)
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

AGUIButton *AGUIMenu::AddButton(const TWCHAR *a_wszText, const AGUIFrameStyle *a_pFrameStyle, const AGUIButtonStyle *a_pTextStyle)
{
    AGUIButton *pButton = new (g_apPoolBlocks[0]) AGUIButton(a_pFrameStyle, a_pTextStyle);
    pButton->SetText(a_wszText);
    m_aEntries.PushBack(pButton);
    m_aElements.PushBack(pButton);
    AddChildTail(pButton);
    return pButton;
}

AGUIText *AGUIMenu::AddText(const TWCHAR *a_wszText, const AGUITextStyle *a_pStyle)
{
    AGUIText *pText = new (g_apPoolBlocks[0]) AGUIText(a_pStyle);
    pText->ShowText(a_wszText, TTRUE);
    m_aElements.PushBack(pText);
    AddChildTail(pText);
    return pText;
}

AGUIMenuSlider *AGUIMenu::AddBar(const TWCHAR *a_wszLabel, const AGUISliderStyle *a_pBarStyle, const AGUIMenuSliderStyle *a_pNumberStyle, const AGUIMenuEntryStyle *a_pStyle)
{
    AGUIMenuSlider *pBar = new (g_apPoolBlocks[0]) AGUIMenuSlider(a_wszLabel, a_pBarStyle, a_pNumberStyle, a_pStyle);
    m_aEntries.PushBack(pBar);
    m_aElements.PushBack(pBar);
    AddChildTail(pBar);
    return pBar;
}

AGUIMenuChoice *AGUIMenu::AddChoice(const TWCHAR *a_wszLabel, TINT a_iNumVisible, const AGUIValueListStyle *a_pValueStyle, const AGUIMenuEntryStyle *a_pStyle)
{
    AGUIMenuChoice *pChoice = new (g_apPoolBlocks[0]) AGUIMenuChoice(a_wszLabel, a_iNumVisible, a_pValueStyle, a_pStyle);
    m_aEntries.PushBack(pChoice);
    m_aElements.PushBack(pChoice);
    AddChildTail(pChoice);
    return pChoice;
}

AGUIMenuList *AGUIMenu::AddList(const TWCHAR *a_wszLabel, TINT a_iNumVisible, const AGUIValueListStyle *a_pValueStyle, const AGUIMenuEntryStyle *a_pStyle)
{
    AGUIMenuList *pList = new (g_apPoolBlocks[0]) AGUIMenuList(a_wszLabel, a_iNumVisible, a_pValueStyle, a_pStyle);
    m_aEntries.PushBack(pList);
    m_aElements.PushBack(pList);
    AddChildTail(pList);
    return pList;
}

AGUISaveSlot *AGUIMenu::AddSaveSlot(TINT a_iNumber, ASaveSlot *a_pSlot, const TWCHAR *a_wszEmpty, TBOOL a_bNewGame)
{
    AGUISaveSlot *pSlot = new (g_apPoolBlocks[0]) AGUISaveSlot(a_iNumber, a_pSlot, a_wszEmpty, a_bNewGame);
    m_aEntries.PushBack(pSlot);
    m_aElements.PushBack(pSlot);
    AddChildTail(pSlot);
    return pSlot;
}

void AGUIMenu::Layout(TINT a_iCurrent)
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
        it.Value()->SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_MIDDLECENTER);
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

void AGUIMenu::SetCurrent(TINT a_iCurrent)
{
    m_iCurrent = a_iCurrent;
    MarkCurrent();
}

void AGUIMenu::SetEnabled(TBOOL a_bEnabled)
{
    for (Entries::Iterator it = m_aEntries.Begin(), itEnd = m_aEntries.End(); it != itEnd; ++it)
        it.Value()->SetEnabled(a_bEnabled);
    if (a_bEnabled)
        MarkCurrent();
    m_bEnabled = a_bEnabled;
}

void AGUIMenu::SetLocked(TBOOL a_bLocked)
{
    for (Entries::Iterator it = m_aEntries.Begin(), itEnd = m_aEntries.End(); it != itEnd; ++it)
        it.Value()->SetLocked(a_bLocked);
}

void AGUIMenu::LockUntilOpen(TBOOL a_bLock)
{
    m_bLockUntilOpen = a_bLock;
    SetLocked(a_bLock);
}

void AGUIMenu::SelectEntry(TINT a_iEntry, TBOOL a_bSelect)
{
    AGUIFrame *pEntry = GetEntry(a_iEntry);
    if (a_bSelect == TTRUE) {
        pEntry->Select();
        m_iCurrent = a_iEntry;
    } else {
        pEntry->Deselect();
    }
}

AGUIFrame *AGUIMenu::GetEntry(TINT a_iEntry)
{
    Entries::Iterator it = m_aEntries.Begin(), itEnd = m_aEntries.End();
    for (TINT i = 0; it != itEnd; ++it, i++) {
        if (a_iEntry == i)
            return it.Value();
    }
    return TNULL;
}

void AGUIMenu::MarkCurrent()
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

void AGUIMenu::UpdateInput(TFLOAT a_fDeltaTime)
{
    if (m_bEnabled && IsReady()) {
        if (m_fDelay > 0.0f) {
            m_fDelay -= a_fDeltaTime;
        } else {
            AInputManager2 *pInput = AInputManager2::ms_pSingleton;
            if (pInput->GetButtonDown(AInputMap::ACTION_Up) == TTRUE) {
                TINT iOld = m_iCurrent;
                AGUIFrame *pEntry;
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
            } else if (pInput->GetButtonDown(AInputMap::ACTION_Down) == TTRUE) {
                TINT iOld = m_iCurrent;
                AGUIFrame *pEntry;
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

void AGUIMenu::PlayBackSound()
{
    PlaySound(SOUND_Back);
}

void AGUIMenu::SetMenuStyle(const AGUIMenuStyle *a_pStyle)
{
    m_pMenuStyle = a_pStyle;
    Layout(-1);
}

void AGUIMenu::SetStyles(const AGUIFrameStyle *a_pFrameStyle, const AGUIFrameStyle *a_pEntryFrameStyle, const AGUIMenuStyle *a_pStyle)
{
    SetStyle(a_pFrameStyle);
    for (Entries::Iterator it = m_aEntries.Begin(), itEnd = m_aEntries.End(); it != itEnd; ++it)
        it.Value()->SetStyle(a_pEntryFrameStyle);
    SetMenuStyle(a_pStyle);
}

void AGUIMenu::PlaySound(TINT a_iSound)
{
    if (m_bSounds == TTRUE)
        ::PlaySound(a_iSound, -1);
}

void AGUIMenu::SetState(TINT a_iState)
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

void AGUIMenu::InitAnimations()
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    AAnimatedValueSettings oShort;
    oShort.m_iHasStopValue = 1;
    oShort.m_iMode = 0;
    oShort.m_fMax = pData->m_fMenuOpenShort;
    oShort.m_fPeriod = pData->m_fMenuOpenShortPeriod;
    oShort.m_fMin = pData->m_fMenuOpenShortMin;
    oShort.m_fStartValue = pData->m_fMenuOpenShortMin;
    oShort.m_fStopValue = pData->m_fMenuOpenShortEnd;
    oShort.m_iCount = 2;
    m_oShortSide.SetSettings(oShort);
    AAnimatedValueSettings oLong;
    oLong.m_iHasStopValue = 1;
    oLong.m_iMode = 0;
    oLong.m_fMax = pData->m_fMenuOpenLong;
    oLong.m_fPeriod = pData->m_fMenuOpenLongPeriod;
    oLong.m_fMin = pData->m_fMenuOpenLongMin;
    oLong.m_fStartValue = pData->m_fMenuOpenLongMin;
    oLong.m_fStopValue = pData->m_fMenuOpenLongEnd;
    oLong.m_iCount = 2;
    m_oLongSide.SetSettings(oLong);
}

void AGUIMenu::UpdateAnimation(TFLOAT a_fDeltaTime)
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    m_fTime += a_fDeltaTime;
    m_oTransform.SetIdentity();
    m_oRotation.Update(a_fDeltaTime);
    m_oShortSide.Update(a_fDeltaTime);
    m_oLongSide.Update(a_fDeltaTime);
    switch (m_iState) {
    case STATE_Closed:
        UpdateTransform();
        if (m_fTime > pData->m_fMenuOpenTime + pData->m_fMenuClosedTime)
            SetState(STATE_Animate);
        break;
    case STATE_Opening:
        if (m_fTime > pData->m_fMenuOpenTime)
            SetState(STATE_Closed);
        // falls through
    case STATE_Animate:
        UpdateTransform();
        if (m_oShortSide.IsFinished() && m_oLongSide.IsFinished())
            SetState(STATE_Open);
        break;
    }
}

void AGUIMenu::UpdateTransform()
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    if (fWidth <= fHeight)
        m_oTransform.Scale(m_oShortSide.GetValue(), m_oLongSide.GetValue());
    else
        m_oTransform.Scale(m_oLongSide.GetValue(), m_oShortSide.GetValue());
}

void AGUIMenu::SetAlpha(TFLOAT a_fAlpha)
{
    TINT iNumElements = m_aElements.Size();
    for (TINT i = 0; i < iNumElements; i++)
        m_aElements.At(i)->SetAlpha(a_fAlpha);
    AGUIFrame::SetAlpha(a_fAlpha);
}

void AGUIMenu::InitRotation()
{
    m_oRotation.AddElement(this);
}

TBOOL AGUIMenu::IsPressed()
{
    TBOOL bPressed = TFALSE;
    if (IsReady() == TTRUE && m_iPressed != -1)
        bPressed = TTRUE;
    return bPressed;
}

TBOOL AGUIMenu::IsReady()
{
    if (m_bLockUntilOpen == TTRUE)
        return m_iState == STATE_Open;
    return m_iState == STATE_Open || m_iState == STATE_Animate;
}
