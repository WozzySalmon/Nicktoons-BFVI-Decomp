#ifndef GAME_ATRBRESOURCEFACTORY_H
#define GAME_ATRBRESOURCEFACTORY_H

#include "game/TUnkSingletonBase.h"
#include "game/ATRBResource.h"
#include "toshi/TStack.h"

// The shared TRB files, by name (OpenToshi's; 0x20C bytes). Code in
// game/Unk7F0CB4CC.cpp.
class ATRBResourceFactory : public TUnkSingletonBase<ATRBResourceFactory> {
public:
    typedef TStack<ATRBResource *, 128> Files;

    ATRBResourceFactory();
    virtual ~ATRBResourceFactory();

    // The resource with this name, loaded, or TNULL.
    ATRBResource *Imp_GetResource(const TCHAR *a_szName);
    // One user less: without any the file is closed.
    void DestroyResource(ATRBResource *a_pResource);

    // The resource with this name; it is made if there is none.
    template <class T>
    ATRBResource *GetResource(const TCHAR *a_szName, const TCHAR *a_szPath)
    {
        ATRBResource *pResource = Imp_GetResource(a_szName);
        if (!pResource) {
            pResource = new T(a_szName, a_szPath);
            pResource->Reload();
            m_oFiles.Push(pResource);
        }
        pResource->m_iUsers++;
        return pResource;
    }

    static ATRBResourceFactory *ms_pSingleton __asm__("lbl_80135550");

    Files m_oFiles; // 0x4
};

#endif
