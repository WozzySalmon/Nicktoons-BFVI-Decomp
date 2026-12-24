#ifndef GAME_T2GUITEXTURESECTIONMANAGER_H
#define GAME_T2GUITEXTURESECTIONMANAGER_H

#include "toshi/TTRB.h"

class T2GUIMaterial;

// A named part of a texture (0x3C bytes), as in OpenBarnyard.
struct T2GUITextureSection {
    TFLOAT GetWidth() const { return m_iRight - m_iLeft; }
    TFLOAT GetHeight() const { return m_iBottom - m_iTop; }

    const TCHAR *m_szName;        // 0x0
    const TCHAR *m_szTextureFile; // 0x4
    TINT m_iLeft;                 // 0x8
    TINT m_iTop;                  // 0xC
    TINT m_iRight;                // 0x10
    TINT m_iBottom;               // 0x14
    T2GUIMaterial *m_pMaterial;   // 0x18
    TFLOAT m_afUV[8];             // 0x1C: the corners, clockwise from the top left
};

// The table of the GUI's texture sections, as in OpenBarnyard. Code in
// game/T2GUITextureSectionManager.cpp.
class T2GUITextureSectionManager {
public:
    struct TRBHeader {
        T2GUITextureSection *m_pSections; // 0x0
        TINT m_iNumSections;              // 0x4
    };

    // Loads the file (data/gui/texsec.trb) and makes the materials.
    static TBOOL Open(const TCHAR *a_szFileName);
    static void Close();
    static T2GUITextureSection *GetTextureSection(const TCHAR *a_szSectionName);
    static void CreateMaterials();
    static void DestroyMaterials();
    static void UpdateMaterials();

    static TTRB *g_trb __asm__("lbl_80135768");
    static TRBHeader *g_defblock __asm__("lbl_8013576C");
    static T2GUITextureSection *g_sections __asm__("lbl_80135770");
};

#endif
