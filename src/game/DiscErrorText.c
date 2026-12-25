/* Unit 0x800420B8-0x800424B8 (main.dol): the messages of the disc error screen
 * and their text, in the console's built-in font. The file name is ours. */

#include "toshi/TGFX_GC.h"
#include "game/initvm.h"
#include "toshi/Defines.h"

typedef struct DiscErrorFont {
    OSFontHeader *m_pHeader;
    int m_iImageSize;
    void *m_pImage; /* one character */
} DiscErrorFont;

static void LoadCharacter(void);
static void DrawCharacter(int iX, int iY, int iS, int iT);

const char *g_aszDiscMessages[][NUM_DISC_MESSAGES] = {
    /* English */
    {
        "The Disc Cover is open.\n"
        "If you want to continue the game,\n"
        "please close the Disc Cover.",
        "Please insert the \"Nicktoons: Battle\n"
        "for Volcano Island\" Game Disc.",
        "Please insert the \"Nicktoons: Battle\n"
        "for Volcano Island\" Game Disc.",
        "The Game Disc could not be read.\n"
        "Please read the Nintendo GameCube\n"
        "Instruction Booklet for more information.",
        "An error has occurred.\n"
        "Turn the power off and refer to the\n"
        "Nintendo GameCube Instruction Booklet\n"
        "for further instructions.",
    },
    /* English (a copy; never used by this disc) */
    {
        "The Disc Cover is open.\n"
        "If you want to continue the game,\n"
        "please close the Disc Cover.",
        "Please insert the\n"
        "\"SpongeBob Squarepants and Friends: Unite!\"\n"
        "Game Disc.",
        "Please insert the\n"
        "\"SpongeBob Squarepants and Friends: Unite!\"\n"
        "Game Disc.",
        "The Game Disc could not be read.\n"
        "Please read the Nintendo GameCube\n"
        "Instruction Booklet for more information.",
        "An error has occurred.\n"
        "Turn the power off and refer to the\n"
        "Nintendo GameCube Instruction Booklet\n"
        "for further instructions.",
    },
    /* Dutch */
    {
        "De disc-deksel is open.\n"
        "Sluit de disc-deksel als je verder\n"
        "wilt spelen.",
        "Plaats de spel-disc met\n"
        "\"SpongeBob Squarepants en zijn vrienden:\n"
        "Samen staan ze sterk!\".",
        "Plaats de spel-disc met\n"
        "\"SpongeBob Squarepants en zijn vrienden:\n"
        "Samen staan ze sterk!\".",
        "De spel-disc kon niet worden gelezen.\n"
        "Lees de handleiding van de \n"
        "Nintendo GameCube voor meer informatie.\n",
        "Er is een fout opgetreden.\n"
        "Zet de Nintendo GameCube uit en\n"
        "raadpleeg de handleiding van de\n"
        "Nintendo GameCube voor nadere instructies.",
    },
    /* German */
    {
        "Der Disc-Deckel ist ge\366ffnet.\n"
        "Bitte den Disc-Deckel schlie\337en,\n"
        "um mit dem Spiel fortzufahren.",
        "Bitte legen Sie die\n"
        "\"SpongeBob Schwammkopf und seine\n"
        "Freunde: Durch dick und d\374nn!\"-Disc ein.",
        "Bitte legen Sie die\n"
        "\"SpongeBob Schwammkopf und seine\n"
        "Freunde: Durch dick und d\374nn!\"-Disc ein.",
        "Diese Game Disc kann nicht gelesen werden.\n"
        "Bitte lesen Sie die Bedienungsanleitung\n"
        "des Nintendo GameCube, um weitere\n"
        "Informationen zu erhalten.",
        "Ein Fehler ist aufgetreten.\n"
        "Bitte schalten Sie den Nintendo GameCube\n"
        "aus und lesen Sie die Bedienungsanleitung,\n"
        "um weitere Informationen zu erhalten.",
    },
    /* Italian */
    {
        "Il coperchio del disco \350 aperto.\n"
        "Se vuoi proseguire nel gioco,\n"
        "chiudi il coperchio del disco.",
        "Inserisci il disco di gioco\n"
        "\"SpongeBob e i suoi amici:\n"
        "Tutti per uno, uno per tutti!\".",
        "Inserisci il disco di gioco\n"
        "\"SpongeBob e i suoi amici:\n"
        "Tutti per uno, uno per tutti!\".",
        "Impossibile leggere il disco di gioco.\n"
        "Per ulteriori indicazioni consulta il manuale\n"
        "di istruzioni del Nintendo GameCube.",
        "Si \350 verificato un errore.\n"
        "Spegni e consulta il manuale di istruzioni del\n"
        "Nintendo GameCube per ulteriori indicazioni.",
    },
    /* Spanish */
    {
        "La tapa est\341 abierta.\n"
        "Si quieres seguir jugando,\n"
        "debes cerrar la tapa.",
        "Coloca el disco de\n"
        "\"Bob Esponja y Amigos: Unidos!\".",
        "Coloca el disco de\n"
        "\"Bob Esponja y Amigos: Unidos!\".",
        "No se puede leer el disco.\n"
        "Consulta el manual de instrucciones\n"
        "de Nintendo GameCube para obtener\n"
        "m\341s informaci\363n.",
        "Se ha producido un error.\n"
        "Apaga la consola y consulta el manual\n"
        "de instrucciones de Nintendo GameCube\n"
        "para obtener m\341s informaci\363n.",
    },
    /* French */
    {
        "Le couvercle est ouvert.\n"
        "Pour continuer \340 jouer,\n"
        "veuillez fermer le couvercle.",
        "Veuillez ins\351rer le disque \"Bob L'\351ponge et\n"
        "ses amis : Un pour tous, tous pour un !\"",
        "Veuillez ins\351rer le disque \"Bob L'\351ponge et\n"
        "ses amis : Un pour tous, tous pour un !\"",
        "La lecture du disque a \351chou\351.\n"
        "Veuillez vous r\351f\351rer au manuel\n"
        "d'instructions Nintendo GameCube\n"
        "pour de plus amples informations.",
        "Une erreur est survenue.\n"
        "Eteignez la console et r\351f\351rez-vous au\n"
        "manuel d'instructions Nintendo GameCube\n"
        "pour de plus amples informations.",
    },};

static DiscErrorFont s_oFont = { NULL, 0, NULL };

void InitDiscErrorFont(void)
{
    u32 uiFontSize;
    u32 uiTempSize;
    u8 *pTemp;

    if (OSGetFontEncode() == OS_FONT_ENCODE_SJIS) {
        uiFontSize = OS_FONT_SIZE_SJIS;
        uiTempSize = OS_FONT_ROM_SIZE_SJIS;
    } else {
        uiFontSize = OS_FONT_SIZE_ANSI;
        uiTempSize = OS_FONT_ROM_SIZE_ANSI;
    }

    s_oFont.m_pHeader = (OSFontHeader *)OSRoundUp32B(OSGetArenaLo());
    pTemp = (u8 *)s_oFont.m_pHeader + uiFontSize;
    pTemp = (u8 *)OSRoundUp32B(pTemp);
    OSSetArenaLo(pTemp + uiTempSize);
    OSInitFont(s_oFont.m_pHeader, pTemp);

    /* The unpacked font's memory is used for the character's picture. */
    s_oFont.m_iImageSize = (s_oFont.m_pHeader->cellWidth * s_oFont.m_pHeader->cellHeight) >> 1;
    s_oFont.m_pImage = pTemp;
    OSSetArenaLo(pTemp + OSRoundUp32B(s_oFont.m_iImageSize));
}

void InitDiscErrorText(void)
{
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 0);
}

/* Draws the text and returns the width of its last line. */
int DrawDiscErrorText(int iX, int iY, const char *szText)
{
    int iLineX = 0;
    int iLineY = 0;
    u32 uiWidth;

    while (*szText) {
        if (*szText == '\n') {
            szText++;
            iLineX = 0;
            iLineY += s_oFont.m_pHeader->cellHeight;
        } else {
            GXDrawDone();
            memset(s_oFont.m_pImage, 0, s_oFont.m_iImageSize);
            szText = OSGetFontTexture(szText, s_oFont.m_pImage, 0, s_oFont.m_pHeader->cellWidth / 4, &uiWidth);
            DCFlushRange(s_oFont.m_pImage, s_oFont.m_iImageSize);
            GXInvalidateTexAll();
            LoadCharacter();
            DrawCharacter(iX + iLineX, iY + iLineY, 0, 0);
            iLineX += uiWidth;
        }
    }
    return iLineX;
}

/* The linker left a function out here; only its 0.0f is left. What it did is a
 * guess. */
f32 GetDiscErrorTextDepth(void) TSTRIPPED;
f32 GetDiscErrorTextDepth(void)
{
    return 0.0f;
}

static void LoadCharacter(void)
{
    Mtx mTexture;
    GXTexObj oTexture;

    GXInitTexObj(&oTexture, s_oFont.m_pImage, s_oFont.m_pHeader->cellWidth, s_oFont.m_pHeader->cellHeight, s_oFont.m_pHeader->sheetFormat,
                 GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&oTexture, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&oTexture, GX_TEXMAP0);

    MTXScale(mTexture, 1.0f / s_oFont.m_pHeader->cellWidth, 1.0f / s_oFont.m_pHeader->cellHeight, 1.0f);
    GXLoadTexMtxImm(mTexture, GX_TEXMTX0, GX_MTX2x4);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
}

static void DrawCharacter(int iX, int iY, int iS, int iT)
{
    u16 uiWidth = s_oFont.m_pHeader->cellWidth;
    u16 uiHeight = s_oFont.m_pHeader->cellHeight;
    s16 iX1 = iX;
    s16 iY1 = iY;
    s16 iX2 = uiWidth + iX1;
    s16 iY2 = uiHeight + iY1;
    s16 iS1 = iS;
    s16 iT1 = iT;
    s16 iS2 = uiWidth + iS;
    s16 iT2 = uiHeight + iT;

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(iX1, iY1, 0);
    GXTexCoord2s16(iS1, iT1);
    GXPosition3s16(iX2, iY1, 0);
    GXTexCoord2s16(iS2, iT1);
    GXPosition3s16(iX2, iY2, 0);
    GXTexCoord2s16(iS2, iT2);
    GXPosition3s16(iX1, iY2, 0);
    GXTexCoord2s16(iS1, iT2);
    GXEnd();
}
