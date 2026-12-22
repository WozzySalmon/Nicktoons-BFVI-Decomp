#ifndef TOSHI_TRENDERINTERFACE_H
#define TOSHI_TRENDERINTERFACE_H

#include "toshi/Defines.h"
#include "toshi/TTransformObject.h"

class TClass;
class TRenderContext;
class TResource;

// The Toshi renderer (only the members decompiled units use so far; the full
// class is in src/game/Unk7F17CE28.cpp). Its one instance is in lbl_80136944.
class TRenderInterface {
public:
    TResource *CreateResource(const TClass *a_pClass, const TCHAR *a_szName, TResource *a_pParent)
        __asm__("fn_7F17EC9C");
    void DestroyResource(TResource *a_pResource) __asm__("fn_7F17EDC8");
    TResource *GetSystemResource(TINT a_eResource) __asm__("fn_7F17F1C0");
    TRenderContext *GetCurrentContext() __asm__("fn_7F17F1D0");
    void FlushDyingResources() __asm__("fn_7F17EEDC");

    static TRenderInterface *GetSingleton() { return ms_pSingleton; }

    TUINT8 m_aUnk00[0x180];      // 0x000
    TMatrixStack m_oMatrixStack; // 0x180

    static TRenderInterface *ms_pSingleton __asm__("lbl_80136944");
    void ConnectDefaultViewportHandlers(void *a_pViewport) __asm__("ConnectDefaultViewportHandlers__16TRenderInterfacePv");
    TBOOL DestroyDisplay() __asm__("fn_7F17EBD4");
    TBOOL Update(TFLOAT a_fDeltaTime) __asm__("fn_7F17EBE4");
    void DestroyResourceRecurse(TResource *a_pResource) __asm__("fn_7F17EE34");
    void DestroyDyingResources(TResource *a_pResource) __asm__("fn_7F17EF34");
    void DeleteResourceRecurse(TResource *a_pResource) __asm__("fn_7F17EFFC");
    void DeleteResourceAtomic(TResource *a_pResource) __asm__("fn_7F17F04C");
};

#endif
