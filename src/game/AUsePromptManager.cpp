// AUsePromptManager, the pictures of the button that uses an entity.
#define ACOLLISIONFUNCTOR_DEFINE_INLINES

#include <new>
#include "toshi/TEmptyName.h"
#include "game/ABaseEntity.h"
#include "game/ACollisionObject.h"
#include "game/AUsePromptManager.h"
#include "toshi/TMemory.h"

AUsePromptManager *AUsePromptManager::ms_pSingleton = TNULL;

// The button of each kind of use. (Not static: the original has it before
// MAX_PICTURES.)
extern const TINT s_aiButtons[1];
const TINT s_aiButtons[] = { 15 };

inline void AUsePrompt::Show(TINT a_iKind)
{
    m_oElement.Show();
    m_oElement.Init(s_aiButtons[a_iKind], 1.0f, 2);
}

const TINT AUsePromptManager::MAX_PICTURES = 50;

AUsePromptManager::AUsePromptManager()
{
    for (TINT i = 0; i < MAX_PICTURES; i++)
        m_oFree.PushBack(new AUsePrompt());
}

AUsePromptManager::~AUsePromptManager()
{
    m_oFree.DeleteAll();
    m_oInUse.DeleteAll();
}

void AUsePromptManager::Update(TFLOAT a_fDeltaTime)
{
    T2DList<AUsePrompt>::Iterator it = m_oInUse.Begin();
    T2DList<AUsePrompt>::Iterator itEnd = m_oInUse.End();
    for (; it != itEnd; ++it)
        it->Update(a_fDeltaTime);
}

AUsePrompt *AUsePromptManager::AddPicture(TINT a_iKind)
{
    if (m_oFree.Size() == 0)
        return TNULL;
    AUsePrompt *pPicture = m_oFree.PopBack();
    m_oInUse.InsertAfter(pPicture);
    pPicture->Show(a_iKind);
    return pPicture;
}

void AUsePromptManager::RemovePicture(AUsePrompt *a_pPicture)
{
    if (a_pPicture) {
        T2DList<AUsePrompt>::Iterator it = m_oInUse.Begin();
        T2DList<AUsePrompt>::Iterator itEnd = m_oInUse.End();
        for (; it != itEnd;) {
            AUsePrompt *pPicture = it;
            ++it;
            if (pPicture == a_pPicture) {
                pPicture->Hide();
                pPicture->Remove();
                m_oFree.InsertAfter(pPicture);
                return;
            }
        }
    }
}

TBOOL AUsePromptManager::Functor::HitIgnorableObject(ACollisionObject *a_pObject)
{
    if (!a_pObject || !a_pObject->GetOwner() || !a_pObject->GetOwner()->IsA(&ABaseEntity::ms_oClass))
        return TFALSE;
    return !((ABaseEntity *)a_pObject->GetOwner())->IsFlagged(AEntityFlags::FLAG_Visible);
}

// Left out by the linker; its constant is still there.
static TSTRIPPED TFLOAT AUsePromptManager_Stripped() { return -1.0f; }
