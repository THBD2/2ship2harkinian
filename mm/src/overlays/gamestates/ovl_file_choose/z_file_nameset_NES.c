/*
 * File: z_file_nameset_NES.c
 * Overlay: ovl_file_choose
 * Description: Entering name on a new file, selecting options from the options menu
 */

#include "prevent_bss_reordering.h"
#include "z_file_select.h"
#include "thb_keyboard.h"
#include "z64rumble.h"
#include "misc/title_static/title_static.h"
#include "overlays/ovl_file_choose/ovl_file_choose.h"
#include "BenPort.h"
#include "2s2h/BenGui/CosmeticEditor.h"

void FileSelect_DrawTexQuadI4(GraphicsContext* gfxCtx, TexturePtr texture, s16 point) {
    OPEN_DISPS(gfxCtx);

    gDPLoadTextureBlock_4b(POLY_OPA_DISP++, texture, G_IM_FMT_I, 16, 16, 0, G_TX_NOMIRROR | G_TX_CLAMP,
                           G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gSP1Quadrangle(POLY_OPA_DISP++, point, point + 2, point + 3, point + 1, 0);

    CLOSE_DISPS(gfxCtx);
}

void FileSelect_DrawMultiTexQuadI4(GraphicsContext* gfxCtx, TexturePtr texture1, TexturePtr texture2, s16 point) {
    OPEN_DISPS(gfxCtx);

    gDPLoadTextureBlock_4b(POLY_OPA_DISP++, texture1, G_IM_FMT_I, 16, 16, 0, G_TX_NOMIRROR | G_TX_WRAP,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPLoadMultiBlock_4b(POLY_OPA_DISP++, texture2, 0x0080, 1, G_IM_FMT_I, 16, 16, 0, G_TX_NOMIRROR | G_TX_WRAP,
                         G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gSP1Quadrangle(POLY_OPA_DISP++, point, point + 2, point + 3, point + 1, 0);

    CLOSE_DISPS(gfxCtx);
}

s16 D_80814280[] = {
    2, 3, 2, 2, 2, 2, 2, 2, 2, 2, 1, 2, 0, 1, 1, 2, 1, 1, 4, 2, 2, 2, 1, 1, 0, 2, 0, 1, 1, 1, 1, 1, 0,
    1, 1, 1, 2, 2, 2, 2, 2, 3, 2, 2, 4, 3, 2, 4, 1, 2, 2, 1, 1, 2, 2, 3, 2, 2, 0, 2, 2, 2, 0, 3, 1, 0,
};

// 2S2H [Port] - Add halfword from following array to avoid OOB access
s16 D_80814304[] = {
    1, 2, 0, 1, 1, 2, 1, 1, 4, 2, 2, 2, 1, 1, 0, 2, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 2, 2, 2, 2, 2, 3, 2,
    2, 4, 3, 2, 4, 1, 2, 2, 1, 1, 2, 2, 3, 2, 2, 0, 2, 2, 2, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 3, 0, 0
};

// 2S2H [Port] - Add halfword from following array to avoid OOB access
s16 D_80814384[] = {
    0, 1, 0, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 2, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, -94
};

s16 D_80814404[] = {
    -94, -96, -48, 0, 32, 64,
};

s16 D_80814410[] = {
    56, 44, 44, 28, 28, 44,
};

s16 D_8081441C[] = {
    72, -48, -48, -48, -48, -48,
};

/* The five rows share the vowel order a, aw, aa, e, ee, i, o, oo, ow, u, uw, y.
 * Last column: breve A, circumflex A/E/O, crossed D. Horned O/U live below the grid.
 * The stored bytes are independent of the currently displayed page.
 */
static u8 sThbViPage = 0;
static u8 sThbUpper = 0;
static u8 sThbKeys[2][67] = {
    {
        0x6D, 0x84, 0x89, 0x70, 0x91, 0x73, 0x75, 0x9C, 0xA2, 0x78, 0xAB, 0xB0, 0x83,
        0x6E, 0x85, 0x8A, 0x71, 0x92, 0x74, 0x76, 0x9D, 0xA3, 0x79, 0xAC, 0xB1, 0x6F,
        0x80, 0x86, 0x8B, 0x8E, 0x93, 0x96, 0x99, 0x9E, 0xA4, 0xA7, 0xAD, 0xB2, 0x72,
        0x81, 0x87, 0x8C, 0x8F, 0x94, 0x97, 0x9A, 0x9F, 0xA5, 0xA8, 0xAE, 0xB3, 0x77,
        0x82, 0x88, 0x8D, 0x90, 0x95, 0x98, 0x9B, 0xA0, 0xA6, 0xA9, 0xAF, 0xB4, 0xB5,
        0xA1, 0xAA,
    },
    {
        0x60, 0xBA, 0xBF, 0x63, 0xC7, 0x66, 0x68, 0xD2, 0xD8, 0x6B, 0xE1, 0xE6, 0xB9,
        0x61, 0xBB, 0xC0, 0x64, 0xC8, 0x67, 0x69, 0xD3, 0xD9, 0x6C, 0xE2, 0xE7, 0x62,
        0xB6, 0xBC, 0xC1, 0xC4, 0xC9, 0xCC, 0xCF, 0xD4, 0xDA, 0xDD, 0xE3, 0xE8, 0x65,
        0xB7, 0xBD, 0xC2, 0xC5, 0xCA, 0xCD, 0xD0, 0xD5, 0xDB, 0xDE, 0xE4, 0xE9, 0x6A,
        0xB8, 0xBE, 0xC3, 0xC6, 0xCB, 0xCE, 0xD1, 0xD6, 0xDC, 0xDF, 0xE5, 0xEA, 0xEB,
        0xD7, 0xE0,
    }
};

static u8 Thb_GridKey(s16 cell) {
    if ((cell < 0) || (cell >= 65)) {
        return THB_NAME_SPACE;
    }
    return sThbViPage ? sThbKeys[sThbUpper][cell] : D_808141F0[cell];
}

s16 Thb_NameInset(u8 key) {
    key = Thb_DisplayKey(key);
    if (key < ARRAY_COUNT(D_80814280)) {
        return D_80814280[key];
    }
    if (Thb_NameCode(key) == ' ') {
        return 0;
    }
    /* Narrow I with a tone needs extra padding. Native and custom banks
     * store their capital and lowercase groups in opposite orders. */
    if ((key == 0x73) || (key == 0x74) || (key == 0x66) || (key == 0x67) ||
        ((key >= 0x96) && (key <= 0x98)) || ((key >= 0xCC) && (key <= 0xCE))) {
        return 4;
    }
    if (THB_IS_TALL(key)) {
        return (key < 0xB6) ? 2 : 1;
    }
    return (key >= 0x6D) ? 2 : 1;
}

static s16 Thb_CellInset(s16 cell) {
    return sThbViPage ? Thb_NameInset(Thb_GridKey(cell)) : D_80814304[cell];
}

/* Preserve the baseline of a 16x16 letter. Extend the quad only for 16x24 I4.
 * Called once per freshly built quad. No cropping of tall accents into fontBuf.
 */
void Thb_FitNameQuad(Vtx* quad, u8 key) {
    s16 height;
    s16 top;

    key = Thb_DisplayKey(key);
    if (THB_IS_TALL(key)) {
        height = quad[0].v.ob[1] - quad[2].v.ob[1];
        top = quad[0].v.ob[1] + (height * THB_VN_TOP_PADDING + 8) / 16;
        quad[0].v.ob[1] = quad[1].v.ob[1] = top;
        quad[2].v.ob[1] = quad[3].v.ob[1] = top - height * THB_VN_HEIGHT / 16;
        quad[2].v.tc[1] = quad[3].v.tc[1] = THB_VN_HEIGHT << 5;
    }
}

void Thb_DrawNameKey(FileSelectState* this, u8 key, s16 point) {
    TexturePtr texture = Thb_NameTexture(&this->font, key);
    key = Thb_DisplayKey(key);

    if (!THB_IS_TALL(key)) {
        FileSelect_DrawTexQuadI4(this->state.gfxCtx, texture, point);
    } else {
        OPEN_DISPS(this->state.gfxCtx);
        gDPLoadTextureBlock_4b(POLY_OPA_DISP++, texture, G_IM_FMT_I, THB_VN_WIDTH, THB_VN_HEIGHT, 0,
                               G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK,
                               G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gSP1Quadrangle(POLY_OPA_DISP++, point, point + 2, point + 3, point + 1, 0);
        CLOSE_DISPS(this->state.gfxCtx);
    }
}

static void Thb_PutKey(FileSelectState* this, u8 key) {
    this->fileNames[this->buttonIndex][this->newFileNameCharCount] = (char)key;
    if (this->newFileNameCharCount < 7) {
        this->newFileNameCharCount++;
    }
    Audio_PlaySfx(NA_SE_SY_FSEL_DECIDE_S);
}

void FileSelect_SetKeyboardVtx(GameState* thisx) {
    FileSelectState* this = (FileSelectState*)thisx;
    s16 phi_t2;
    s16 phi_t0;
    s16 phi_t3;
    s16 phi_s1;
    s16 phi_t1;
    s16 phi_s2;

    this->keyboardVtx = GRAPH_ALLOC(this->state.gfxCtx, sizeof(Vtx) * 4 * 5 * 13);

    phi_s1 = 0x26;

    for (phi_t2 = 0, phi_s2 = 0, phi_t3 = 0; phi_s2 < 5; phi_s2++) {
        phi_t0 = -0x60;

        for (phi_t1 = 0; phi_t1 < 13; phi_t1++, phi_t3 += 4, phi_t2++) {
            this->keyboardVtx[phi_t3].v.ob[0] = this->keyboardVtx[phi_t3 + 2].v.ob[0] = Thb_CellInset(phi_t2) + phi_t0;

            this->keyboardVtx[phi_t3 + 1].v.ob[0] = this->keyboardVtx[phi_t3 + 3].v.ob[0] =
                Thb_CellInset(phi_t2) + phi_t0 + 12;

            this->keyboardVtx[phi_t3].v.ob[1] = this->keyboardVtx[phi_t3 + 1].v.ob[1] = phi_s1;

            this->keyboardVtx[phi_t3 + 2].v.ob[1] = this->keyboardVtx[phi_t3 + 3].v.ob[1] = phi_s1 - 12;

            this->keyboardVtx[phi_t3].v.ob[2] = this->keyboardVtx[phi_t3 + 1].v.ob[2] =
                this->keyboardVtx[phi_t3 + 2].v.ob[2] = this->keyboardVtx[phi_t3 + 3].v.ob[2] = 0;

            this->keyboardVtx[phi_t3].v.flag = this->keyboardVtx[phi_t3 + 1].v.flag =
                this->keyboardVtx[phi_t3 + 2].v.flag = this->keyboardVtx[phi_t3 + 3].v.flag = 0;

            this->keyboardVtx[phi_t3].v.tc[0] = this->keyboardVtx[phi_t3].v.tc[1] =
                this->keyboardVtx[phi_t3 + 1].v.tc[1] = this->keyboardVtx[phi_t3 + 2].v.tc[0] = 0;

            this->keyboardVtx[phi_t3 + 1].v.tc[0] = this->keyboardVtx[phi_t3 + 2].v.tc[1] =
                this->keyboardVtx[phi_t3 + 3].v.tc[0] = this->keyboardVtx[phi_t3 + 3].v.tc[1] = 16 << 5;

            this->keyboardVtx[phi_t3].v.cn[0] = this->keyboardVtx[phi_t3 + 1].v.cn[0] =
                this->keyboardVtx[phi_t3 + 2].v.cn[0] = this->keyboardVtx[phi_t3 + 3].v.cn[0] =
                    this->keyboardVtx[phi_t3].v.cn[1] = this->keyboardVtx[phi_t3 + 1].v.cn[1] =
                        this->keyboardVtx[phi_t3 + 2].v.cn[1] = this->keyboardVtx[phi_t3 + 3].v.cn[1] =
                            this->keyboardVtx[phi_t3].v.cn[2] = this->keyboardVtx[phi_t3 + 1].v.cn[2] =
                                this->keyboardVtx[phi_t3 + 2].v.cn[2] = this->keyboardVtx[phi_t3 + 3].v.cn[2] =
                                    this->keyboardVtx[phi_t3].v.cn[3] = this->keyboardVtx[phi_t3 + 1].v.cn[3] =
                                        this->keyboardVtx[phi_t3 + 2].v.cn[3] = this->keyboardVtx[phi_t3 + 3].v.cn[3] =
                                            255;

            Thb_FitNameQuad(&this->keyboardVtx[phi_t3], Thb_GridKey(phi_t2));
            phi_t0 += 0x10;
        }

        phi_s1 -= 0x10;
    }

    this->keyboard2Vtx = GRAPH_ALLOC(this->state.gfxCtx, sizeof(Vtx) * 24);

    for (phi_t1 = 0, phi_t3 = 0; phi_t3 < 6; phi_t3++, phi_t1 += 4) {

        this->keyboard2Vtx[phi_t1 + 0].v.ob[0] = this->keyboard2Vtx[phi_t1 + 2].v.ob[0] = D_80814404[phi_t3] + 1;

        this->keyboard2Vtx[phi_t1 + 1].v.ob[0] = this->keyboard2Vtx[phi_t1 + 3].v.ob[0] =
            this->keyboard2Vtx[phi_t1 + 0].v.ob[0] + D_80814410[phi_t3] - 2;

        this->keyboard2Vtx[phi_t1 + 0].v.ob[1] = this->keyboard2Vtx[phi_t1 + 1].v.ob[1] = D_8081441C[phi_t3] - 1;

        this->keyboard2Vtx[phi_t1 + 2].v.ob[1] = this->keyboard2Vtx[phi_t1 + 3].v.ob[1] =
            this->keyboard2Vtx[phi_t1 + 0].v.ob[1] - 0xE;

        this->keyboard2Vtx[phi_t1 + 0].v.ob[2] = this->keyboard2Vtx[phi_t1 + 1].v.ob[2] =
            this->keyboard2Vtx[phi_t1 + 2].v.ob[2] = this->keyboard2Vtx[phi_t1 + 3].v.ob[2] = 0;

        this->keyboard2Vtx[phi_t1 + 0].v.flag = this->keyboard2Vtx[phi_t1 + 1].v.flag =
            this->keyboard2Vtx[phi_t1 + 2].v.flag = this->keyboard2Vtx[phi_t1 + 3].v.flag = 0;

        this->keyboard2Vtx[phi_t1 + 0].v.tc[0] = this->keyboard2Vtx[phi_t1 + 0].v.tc[1] =
            this->keyboard2Vtx[phi_t1 + 1].v.tc[1] = this->keyboard2Vtx[phi_t1 + 2].v.tc[0] = 0;

        this->keyboard2Vtx[phi_t1 + 1].v.tc[0] = this->keyboard2Vtx[phi_t1 + 3].v.tc[0] = D_80814410[phi_t3] << 5;

        this->keyboard2Vtx[phi_t1 + 2].v.tc[1] = this->keyboard2Vtx[phi_t1 + 3].v.tc[1] = 16 << 5;

        this->keyboard2Vtx[phi_t1 + 0].v.cn[0] = this->keyboard2Vtx[phi_t1 + 1].v.cn[0] =
            this->keyboard2Vtx[phi_t1 + 2].v.cn[0] = this->keyboard2Vtx[phi_t1 + 3].v.cn[0] =
                this->keyboard2Vtx[phi_t1 + 0].v.cn[1] = this->keyboard2Vtx[phi_t1 + 1].v.cn[1] =
                    this->keyboard2Vtx[phi_t1 + 2].v.cn[1] = this->keyboard2Vtx[phi_t1 + 3].v.cn[1] =
                        this->keyboard2Vtx[phi_t1 + 0].v.cn[2] = this->keyboard2Vtx[phi_t1 + 1].v.cn[2] =
                            this->keyboard2Vtx[phi_t1 + 2].v.cn[2] = this->keyboard2Vtx[phi_t1 + 3].v.cn[2] =
                                this->keyboard2Vtx[phi_t1 + 0].v.cn[3] = this->keyboard2Vtx[phi_t1 + 1].v.cn[3] =
                                    this->keyboard2Vtx[phi_t1 + 2].v.cn[3] = this->keyboard2Vtx[phi_t1 + 3].v.cn[3] =
                                        255;
    }
}

TexturePtr sBackspaceEndTextures[] = {
    gFileSelBackspaceButtonTex,
    gFileSelENDButtonENGTex,
};

u16 sBackspaceEndWidths[] = { 28, 44 };

s16 D_80814434[] = {
    -30, -16, -6, 4, 14, 24, 34, 44, 54, -16, -16, 0,
};

s16 D_8081444C[] = {
    72, 69, 69, 69, 69, 69, 69, 69, 69, 69, 69, 0,
};

/**
 * Set vertices used by all elements of the name entry screen that are NOT the keyboard.
 * This includes the cursor highlight, the name entry plate and characters, and the buttons.
 */
void FileSelect_SetNameEntryVtx(GameState* thisx) {
    FileSelectState* this = (FileSelectState*)thisx;
    u8 temp;
    s16 var_s0;
    s16 var_t1;
    s16 sp108;

    OPEN_DISPS(this->state.gfxCtx);

    gDPPipeSync(POLY_OPA_DISP++);
    gDPSetCombineLERP(POLY_OPA_DISP++, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0, PRIMITIVE,
                      ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 255, 255, 255, this->titleAlpha[FS_TITLE_CUR]);

    gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 0);
    gSPVertex(POLY_OPA_DISP++, this->keyboard2Vtx, 24, 0);
    gDPLoadTextureBlock(POLY_OPA_DISP++, gFileSelNameENGTex, G_IM_FMT_IA, G_IM_SIZ_8b, 56, 16, 0,
                        G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD,
                        G_TX_NOLOD);
    gSP1Quadrangle(POLY_OPA_DISP++, 0, 2, 3, 1, 0);
    gDPPipeSync(POLY_OPA_DISP++);

    for (var_t1 = 0, var_s0 = 0x10; var_t1 < 2; var_t1++, var_s0 += 4) {
        gDPSetPrimColorOverride(POLY_OPA_DISP++, 0, 0, this->windowColor[0], this->windowColor[1], this->windowColor[2],
                                255, COSMETIC_ID("Menus.FilePlates"));
        gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 0);
        gDPLoadTextureBlock(POLY_OPA_DISP++, sBackspaceEndTextures[var_t1], G_IM_FMT_IA, G_IM_SIZ_16b,
                            sBackspaceEndWidths[var_t1], 16, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP,
                            G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gSP1Quadrangle(POLY_OPA_DISP++, var_s0, var_s0 + 2, var_s0 + 3, var_s0 + 1, 0);
    }

    this->nameEntryVtx = GRAPH_ALLOC(this->state.gfxCtx, 44 * sizeof(Vtx));

    for (var_s0 = 0, var_t1 = 0; var_t1 < 44; var_t1 += 4, var_s0++) {
        if ((var_s0 > 0) && (var_s0 < 9)) {
            temp = (u8)this->fileNames[this->buttonIndex][var_s0 - 1];

            this->nameEntryVtx[var_t1 + 0].v.ob[0] = this->nameEntryVtx[var_t1 + 2].v.ob[0] =
                D_80814434[var_s0] + this->nameEntryBoxPosX + Thb_NameInset(temp);

            this->nameEntryVtx[var_t1 + 1].v.ob[0] = this->nameEntryVtx[var_t1 + 3].v.ob[0] =
                this->nameEntryVtx[var_t1 + 0].v.ob[0] + 10;
        } else {
            this->nameEntryVtx[var_t1 + 0].v.ob[0] = this->nameEntryVtx[var_t1 + 2].v.ob[0] =
                D_80814434[var_s0] + this->nameEntryBoxPosX;

            this->nameEntryVtx[var_t1 + 1].v.ob[0] = this->nameEntryVtx[var_t1 + 3].v.ob[0] =
                this->nameEntryVtx[var_t1 + 0].v.ob[0] + 10;
        }

        this->nameEntryVtx[var_t1 + 0].v.ob[1] = this->nameEntryVtx[var_t1 + 1].v.ob[1] = D_8081444C[var_s0];

        this->nameEntryVtx[var_t1 + 2].v.ob[1] = this->nameEntryVtx[var_t1 + 3].v.ob[1] =
            this->nameEntryVtx[var_t1 + 0].v.ob[1] - 10;

        this->nameEntryVtx[var_t1 + 0].v.ob[2] = this->nameEntryVtx[var_t1 + 1].v.ob[2] =
            this->nameEntryVtx[var_t1 + 2].v.ob[2] = this->nameEntryVtx[var_t1 + 3].v.ob[2] = 0;

        this->nameEntryVtx[var_t1 + 0].v.flag = this->nameEntryVtx[var_t1 + 1].v.flag =
            this->nameEntryVtx[var_t1 + 2].v.flag = this->nameEntryVtx[var_t1 + 3].v.flag = 0;

        this->nameEntryVtx[var_t1 + 0].v.tc[0] = this->nameEntryVtx[var_t1 + 0].v.tc[1] =
            this->nameEntryVtx[var_t1 + 1].v.tc[1] = this->nameEntryVtx[var_t1 + 2].v.tc[0] = 0;

        this->nameEntryVtx[var_t1 + 1].v.tc[0] = this->nameEntryVtx[var_t1 + 2].v.tc[1] =
            this->nameEntryVtx[var_t1 + 3].v.tc[0] = this->nameEntryVtx[var_t1 + 3].v.tc[1] = 16 << 5;

        this->nameEntryVtx[var_t1 + 0].v.cn[0] = this->nameEntryVtx[var_t1 + 1].v.cn[0] =
            this->nameEntryVtx[var_t1 + 2].v.cn[0] = this->nameEntryVtx[var_t1 + 3].v.cn[0] =
                this->nameEntryVtx[var_t1 + 0].v.cn[1] = this->nameEntryVtx[var_t1 + 1].v.cn[1] =
                    this->nameEntryVtx[var_t1 + 2].v.cn[1] = this->nameEntryVtx[var_t1 + 3].v.cn[1] =
                        this->nameEntryVtx[var_t1 + 0].v.cn[2] = this->nameEntryVtx[var_t1 + 1].v.cn[2] =
                            this->nameEntryVtx[var_t1 + 2].v.cn[2] = this->nameEntryVtx[var_t1 + 3].v.cn[2] =
                                this->nameEntryVtx[var_t1 + 0].v.cn[3] = this->nameEntryVtx[var_t1 + 1].v.cn[3] =
                                    this->nameEntryVtx[var_t1 + 2].v.cn[3] = this->nameEntryVtx[var_t1 + 3].v.cn[3] =
                                        255;
    }

    this->nameEntryVtx[1].v.ob[0] = this->nameEntryVtx[3].v.ob[0] = this->nameEntryVtx[0].v.ob[0] + 0x6C;
    this->nameEntryVtx[2].v.ob[1] = this->nameEntryVtx[3].v.ob[1] = this->nameEntryVtx[0].v.ob[1] - 0x10;
    this->nameEntryVtx[1].v.tc[0] = this->nameEntryVtx[3].v.tc[0] = 108 << 5;

    gDPPipeSync(POLY_OPA_DISP++);
    gDPSetCombineLERP(POLY_OPA_DISP++, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0, PRIMITIVE,
                      ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetPrimColorOverride(POLY_OPA_DISP++, 0, 0, this->windowColor[0], this->windowColor[1], this->windowColor[2],
                            this->nameEntryBoxAlpha, COSMETIC_ID("Menus.FilePlates"));
    gSPVertex(POLY_OPA_DISP++, this->nameEntryVtx, 4, 0);

    gDPLoadTextureBlock(POLY_OPA_DISP++, gFileSelFileNameBoxTex, G_IM_FMT_IA, G_IM_SIZ_16b, 108, 16, 0,
                        G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD,
                        G_TX_NOLOD);
    gSP1Quadrangle(POLY_OPA_DISP++, 0, 2, 3, 1, 0);
    gDPPipeSync(POLY_OPA_DISP++);
    gDPSetCombineLERP(POLY_OPA_DISP++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0,
                      PRIMITIVE, 0);
    for (sp108 = 0; sp108 < 8; sp108++) {
        Thb_FitNameQuad(&this->nameEntryVtx[4 + 4 * sp108], (u8)this->fileNames[this->buttonIndex][sp108]);
    }
    gSPVertex(POLY_OPA_DISP++, this->nameEntryVtx + 4, 32, 0);
    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 255, 255, 255, this->nameEntryBoxAlpha);

    for (sp108 = 0, var_s0 = 0; var_s0 < 0x20; var_s0 += 4, sp108++) {
        Thb_DrawNameKey(this, (u8)this->fileNames[this->buttonIndex][sp108], var_s0);
    }

    this->nameEntryVtx[37].v.tc[0] = this->nameEntryVtx[38].v.tc[1] = this->nameEntryVtx[39].v.tc[0] =
        this->nameEntryVtx[39].v.tc[1] = this->nameEntryVtx[41].v.tc[0] = this->nameEntryVtx[42].v.tc[1] =
            this->nameEntryVtx[43].v.tc[0] = this->nameEntryVtx[43].v.tc[1] = 24 << 5;

    if ((this->kbdButton == FS_KBD_BTN_HIRA) || (this->kbdButton == FS_KBD_BTN_KATA) ||
        (this->kbdButton == FS_KBD_BTN_END)) {
        this->nameEntryVtx[41].v.tc[0] = this->nameEntryVtx[43].v.tc[0] = 56 << 5;
    } else if ((this->kbdButton == FS_KBD_BTN_ENG) || (this->kbdButton == FS_KBD_BTN_BACKSPACE)) {
        this->nameEntryVtx[41].v.tc[0] = this->nameEntryVtx[43].v.tc[0] = 40 << 5;
    }

    CLOSE_DISPS(this->state.gfxCtx);
}

void FileSelect_DrawKeyboard(GameState* thisx) {
    FileSelectState* this = (FileSelectState*)thisx;
    s16 i;
    s16 tmp;
    s16 vtx;

    OPEN_DISPS(this->state.gfxCtx);

    Gfx_SetupDL42_Opa(this->state.gfxCtx);
    gDPSetCycleType(POLY_OPA_DISP++, G_CYC_2CYCLE);
    gDPSetRenderMode(POLY_OPA_DISP++, G_RM_PASS, G_RM_XLU_SURF2);
    gDPSetCombineLERP(POLY_OPA_DISP++, 0, 0, 0, PRIMITIVE, TEXEL1, TEXEL0, PRIM_LOD_FRAC, TEXEL0, 0, 0, 0, COMBINED, 0,
                      0, 0, COMBINED);
    gDPSetPrimColor(POLY_OPA_DISP++, 0, this->charBgAlpha, 255, 255, 255, 255);

    for (i = 0, vtx = 0; vtx < 0x100; vtx += 32) {
        gSPVertex(POLY_OPA_DISP++, &this->keyboardVtx[vtx], 32, 0);

        for (tmp = 0; tmp < 32; i++, tmp += 4) {
            Thb_DrawNameKey(this, Thb_GridKey(i), tmp);
        }
    }

    gSPVertex(POLY_OPA_DISP++, &this->keyboardVtx[0x100], 4, 0);
    Thb_DrawNameKey(this, Thb_GridKey(i), 0);

    CLOSE_DISPS(this->state.gfxCtx);
}

/* Build a separate quad for the enlarged cursor. The RSP may still be reading
 * the regular keyboard vertices when the highlight is submitted. */
static void Thb_SetKeyQuad(FileSelectState* this, Vtx* q, s16 x, s16 y, s16 size, u8 key) {
    s16 i;

    for (i = 0; i < 4; i++) {
        q[i] = this->keyboardVtx[i];
        q[i].v.ob[0] = x + ((i & 1) ? size : 0);
        q[i].v.ob[1] = y - ((i & 2) ? size : 0);
        q[i].v.tc[0] = (i & 1) ? (16 << 5) : 0;
        q[i].v.tc[1] = (i & 2) ? (16 << 5) : 0;
    }
    Thb_FitNameQuad(q, key);
}

static void Thb_DrawHover(FileSelectState* this) {
    s16 cell = this->charIndex;
    u8 key = Thb_GridKey(cell);
    s16 x = this->keyboardVtx[cell * 4].v.ob[0] - 2;
    Vtx* q = GRAPH_ALLOC(this->state.gfxCtx, 4 * sizeof(Vtx));

    OPEN_DISPS(this->state.gfxCtx);
    x += sThbViPage ? Thb_NameInset(key) / 2 : D_80814384[cell];
    Thb_SetKeyQuad(this, q, x, 0x28 - this->kbdY * 16, 16, key);
    gSPVertex(POLY_OPA_DISP++, q, 4, 0);
    Thb_DrawNameKey(this, key, 0);
    CLOSE_DISPS(this->state.gfxCtx);
}

/* Three unused buttons on the US screen: R switches pages, followed by
 * horned O and U. L switches case. Use the same ordered font as the name. */
static void Thb_DrawSwitches(FileSelectState* this) {
    static u8 labels[2][8] = {
        { 0x1B, 0x1F, 0x12, 0x3E, 0, 0, 0x15, 0x24 }, /* R VI, L a */
        { 0x1B, 0x0A, 0x0B, 0x0C, 0, 0, 0x15, 0x0A }  /* R ABC, L A */
    };
    static s16 x[] = { -93, -80, -71, -62, -29, 10, 80, 93 };
    Vtx* q = GRAPH_ALLOC(this->state.gfxCtx, 32 * sizeof(Vtx));
    u8 keys[8];
    s16 i;
    s16 button;

    OPEN_DISPS(this->state.gfxCtx);
    for (i = 0; i < 8; i++) {
        keys[i] = labels[sThbViPage][i];
    }
    keys[4] = sThbKeys[sThbUpper][65];
    keys[5] = sThbKeys[sThbUpper][66];
    keys[7] = labels[sThbUpper][7];
    for (i = 0; i < 8; i++) {
        Thb_SetKeyQuad(this, &q[i * 4], x[i], (i >= 6) ? 70 : -50, 12, keys[i]);
    }
    gSPVertex(POLY_OPA_DISP++, q, 32, 0);
    for (i = 0; i < 8; i++) {
        button = (i < 4) ? 0 : i - 3;
        if (keys[i] != THB_NAME_SPACE) {
            gDPPipeSync(POLY_OPA_DISP++);
            if ((i < 6) && (button == this->kbdButton)) {
                gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 255, 255, 0, 255);
            } else if ((i == 0) || (i == 6)) {
                gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 128, 230, 255, 255);
            } else {
                gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 255, 255, 255, 255);
            }
            Thb_DrawNameKey(this, keys[i], i * 4);
        }
    }
    CLOSE_DISPS(this->state.gfxCtx);
}

void FileSelect_DrawNameEntry(GameState* thisx) {
    FileSelectState* this = (FileSelectState*)thisx;
    SramContext* sramCtx = &this->sramCtx;
    Input* input = CONTROLLER1(&this->state);
    s16 i;
    s16 tmp;
    u16 time;
    s16 validName;

    OPEN_DISPS(this->state.gfxCtx);

    FileSelect_SetKeyboardVtx(&this->state);
    FileSelect_SetNameEntryVtx(&this->state);
    FileSelect_PulsateCursor(&this->state);

    tmp = (this->newFileNameCharCount * 4) + 4;
    this->nameEntryVtx[36].v.ob[0] = this->nameEntryVtx[38].v.ob[0] = this->nameEntryVtx[tmp].v.ob[0] - 6;
    this->nameEntryVtx[37].v.ob[0] = this->nameEntryVtx[39].v.ob[0] = this->nameEntryVtx[36].v.ob[0] + 24;
    this->nameEntryVtx[36].v.ob[1] = this->nameEntryVtx[37].v.ob[1] = D_8081444C[1] + 7;
    this->nameEntryVtx[38].v.ob[1] = this->nameEntryVtx[39].v.ob[1] = this->nameEntryVtx[36].v.ob[1] - 24;

    if ((this->kbdButton == FS_KBD_BTN_HIRA) || (this->kbdButton == FS_KBD_BTN_KATA) ||
        (this->kbdButton == FS_KBD_BTN_END)) {
        this->nameEntryVtx[40].v.ob[0] = this->nameEntryVtx[42].v.ob[0] =
            this->keyboard2Vtx[(this->kbdX + 1) * 4].v.ob[0] - 4;
        this->nameEntryVtx[41].v.ob[0] = this->nameEntryVtx[43].v.ob[0] = this->nameEntryVtx[40].v.ob[0] + 52;
        this->nameEntryVtx[40].v.ob[1] = this->nameEntryVtx[41].v.ob[1] =
            this->keyboard2Vtx[(this->kbdX + 1) * 4].v.ob[1] + 4;
    } else if ((this->kbdButton == FS_KBD_BTN_ENG) || (this->kbdButton == FS_KBD_BTN_BACKSPACE)) {
        this->nameEntryVtx[40].v.ob[0] = this->nameEntryVtx[42].v.ob[0] =
            this->keyboard2Vtx[(this->kbdX + 1) * 4].v.ob[0] - 4;
        this->nameEntryVtx[41].v.ob[0] = this->nameEntryVtx[43].v.ob[0] = this->nameEntryVtx[40].v.ob[0] + 40;
        this->nameEntryVtx[40].v.ob[1] = this->nameEntryVtx[41].v.ob[1] =
            this->keyboard2Vtx[(this->kbdX + 1) * 4].v.ob[1] + 4;
    } else {
        this->nameEntryVtx[40].v.ob[0] = this->nameEntryVtx[42].v.ob[0] =
            this->keyboardVtx[this->charIndex * 4].v.ob[0] - Thb_CellInset(this->charIndex) - 6;
        this->nameEntryVtx[41].v.ob[0] = this->nameEntryVtx[43].v.ob[0] = this->nameEntryVtx[40].v.ob[0] + 24;
        this->nameEntryVtx[40].v.ob[1] = this->nameEntryVtx[41].v.ob[1] =
            0x26 - this->kbdY * 16 + 6;
    }

    this->nameEntryVtx[42].v.ob[1] = this->nameEntryVtx[43].v.ob[1] = this->nameEntryVtx[40].v.ob[1] - 24;

    gSPVertex(POLY_OPA_DISP++, &this->nameEntryVtx[36], 8, 0);
    gDPPipeSync(POLY_OPA_DISP++);
    gDPSetCombineLERP(POLY_OPA_DISP++, 1, 0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0, 1, 0, PRIMITIVE, 0, TEXEL0, 0,
                      PRIMITIVE, 0);
    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, this->highlightColor[0], this->highlightColor[1], this->highlightColor[2],
                    this->highlightColor[3]);

    gDPLoadTextureBlock(POLY_OPA_DISP++, gFileSelCharHighlightTex, G_IM_FMT_I, G_IM_SIZ_8b, 24, 24, 0,
                        G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD,
                        G_TX_NOLOD);

    gSP1Quadrangle(POLY_OPA_DISP++, 0, 2, 3, 1, 0);

    if ((this->kbdButton == FS_KBD_BTN_HIRA) || (this->kbdButton == FS_KBD_BTN_KATA) ||
        (this->kbdButton == FS_KBD_BTN_END)) {
        gDPLoadTextureBlock(POLY_OPA_DISP++, gFileSelMediumButtonHighlightTex, G_IM_FMT_I, G_IM_SIZ_8b, 56, 24, 0,
                            G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD,
                            G_TX_NOLOD);
    } else if ((this->kbdButton == FS_KBD_BTN_ENG) || (this->kbdButton == FS_KBD_BTN_BACKSPACE)) {
        gDPLoadTextureBlock(POLY_OPA_DISP++, gFileSelSmallButtonHighlightTex, G_IM_FMT_I, G_IM_SIZ_8b, 40, 24, 0,
                            G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD,
                            G_TX_NOLOD);
    }

    gSP1Quadrangle(POLY_OPA_DISP++, 4, 6, 7, 5, 0);

    FileSelect_DrawKeyboard(&this->state);
    gDPPipeSync(POLY_OPA_DISP++);
    Gfx_SetupDL42_Opa(this->state.gfxCtx);

    gDPSetCombineLERP(POLY_OPA_DISP++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0,
                      PRIMITIVE, 0);
    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 255, 255, 255, 255);

    if (ThbVi_Enabled()) {
        Thb_DrawSwitches(this);
    }
    if (this->configMode == CM_NAME_ENTRY) {
        if (ThbVi_Enabled() && CHECK_BTN_ALL(input->press.button, BTN_R)) {
            sThbViPage ^= 1;
            Audio_PlaySfx(NA_SE_SY_FSEL_CURSOR);
        } else if (ThbVi_Enabled() && CHECK_BTN_ALL(input->press.button, BTN_L)) {
            sThbUpper ^= 1;
            Audio_PlaySfx(NA_SE_SY_FSEL_CURSOR);
        } else if (CHECK_BTN_ALL(input->press.button, BTN_START)) {
            Audio_PlaySfx(NA_SE_SY_FSEL_DECIDE_L);
            // place cursor on END button
            this->kbdY = 5;
            this->kbdX = 4;
            this->kbdButton = FS_KBD_BTN_END;
        } else if (CHECK_BTN_ALL(input->press.button, BTN_B)) {
            if ((this->newFileNameCharCount == 7) && (this->fileNames[this->buttonIndex][7] != 0x3E)) {

                for (i = this->newFileNameCharCount; i < 7; i++) {
                    this->fileNames[this->buttonIndex][i] = this->fileNames[this->buttonIndex][i + 1];
                }

                this->fileNames[this->buttonIndex][i] = 0x3E;
                Audio_PlaySfx(NA_SE_SY_FSEL_CLOSE);
            } else {
                this->newFileNameCharCount--;

                if (this->newFileNameCharCount < 0) {
                    this->newFileNameCharCount = 0;
                    this->configMode = CM_NAME_ENTRY_TO_MAIN;
                    Audio_PlaySfx(NA_SE_SY_FSEL_CLOSE);
                } else {
                    for (i = this->newFileNameCharCount; i < 7; i++) {
                        this->fileNames[this->buttonIndex][i] = this->fileNames[this->buttonIndex][i + 1];
                    }

                    this->fileNames[this->buttonIndex][i] = 0x3E;
                    Audio_PlaySfx(NA_SE_SY_FSEL_CLOSE);
                }
            }
        } else {
            if (this->charPage <= FS_CHAR_PAGE_ENG) {
                if (this->kbdY != 5) {
                    // draw the character the cursor is hovering over in yellow
                    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 255, 255, 0, 255);

                    Thb_DrawHover(this);
                    if (CHECK_BTN_ALL(input->press.button, BTN_A)) {
                        Thb_PutKey(this, Thb_GridKey(this->charIndex));
                    }
                } else if (CHECK_BTN_ALL(input->press.button, BTN_A)) {
                    if (ThbVi_Enabled() && this->kbdButton == 0) {
                        sThbViPage ^= 1;
                        Audio_PlaySfx(NA_SE_SY_FSEL_CURSOR);
                    } else if (ThbVi_Enabled() && ((this->kbdButton == 1) || (this->kbdButton == 2))) {
                        Thb_PutKey(this, sThbKeys[sThbUpper][64 + this->kbdButton]);
                    } else {
                        if (this->kbdButton == FS_KBD_BTN_BACKSPACE) {
                            if ((this->newFileNameCharCount == 7) && (this->fileNames[this->buttonIndex][7] != 0x3E)) {

                                for (i = this->newFileNameCharCount; i < 7; i++) {
                                    this->fileNames[this->buttonIndex][i] = this->fileNames[this->buttonIndex][i + 1];
                                }

                                this->fileNames[this->buttonIndex][i] = 0x3E;
                                Audio_PlaySfx(NA_SE_SY_FSEL_CLOSE);
                            } else {
                                this->newFileNameCharCount--;

                                if (this->newFileNameCharCount < 0) {
                                    this->newFileNameCharCount = 0;
                                }

                                for (i = this->newFileNameCharCount; i < 7; i++) {
                                    this->fileNames[this->buttonIndex][i] = this->fileNames[this->buttonIndex][i + 1];
                                }

                                this->fileNames[this->buttonIndex][i] = 0x3E;
                                Audio_PlaySfx(NA_SE_SY_FSEL_CLOSE);
                            }
                        } else if (this->kbdButton == FS_KBD_BTN_END) {
                            validName = false;

                            for (i = 0; i < 8; i++) {
                                if (this->fileNames[this->buttonIndex][i] != 0x3E) {
                                    validName = true;
                                    break;
                                }
                            }

                            if (validName) {
                                Audio_PlaySfx(NA_SE_SY_FSEL_DECIDE_L);
                                gSaveContext.fileNum = this->buttonIndex;
                                time = CURRENT_TIME;
                                Sram_InitSave(this, sramCtx);
                                gSaveContext.save.time = time;

                                if (!gSaveContext.flashSaveAvailable) {
                                    this->configMode = CM_NAME_ENTRY_TO_MAIN;
                                } else {
                                    Sram_SetFlashPagesDefault(
                                        sramCtx, gFlashSaveStartPages[this->buttonIndex * FLASH_SAVE_MAIN_MULTIPLIER],
                                        gFlashSpecialSaveNumPages[this->buttonIndex * FLASH_SAVE_MAIN_MULTIPLIER]);
                                    Sram_StartWriteToFlashDefault(sramCtx);
                                    this->configMode = CM_NAME_ENTRY_WAIT_FOR_FLASH_SAVE;
                                }

                                this->nameBoxAlpha[this->buttonIndex] = this->nameAlpha[this->buttonIndex] = 200;
                                this->connectorAlpha[this->buttonIndex] = 255;
                                Rumble_Request(300.0f, 180, 20, 100);
                            } else {
                                Audio_PlaySfx(NA_SE_SY_FSEL_ERROR);
                            }
                        }
                    }
                }

                if (CHECK_BTN_ALL(input->press.button, BTN_CRIGHT)) {
                    Audio_PlaySfx(NA_SE_SY_FSEL_CURSOR);
                    this->newFileNameCharCount++;

                    if (this->newFileNameCharCount > 7) {
                        this->newFileNameCharCount = 7;
                    }
                } else if (CHECK_BTN_ALL(input->press.button, BTN_CLEFT)) {
                    Audio_PlaySfx(NA_SE_SY_FSEL_CURSOR);
                    this->newFileNameCharCount--;

                    if (this->newFileNameCharCount < 0) {
                        this->newFileNameCharCount = 0;
                    }
                }
            }
        }
    }

    gDPPipeSync(POLY_OPA_DISP++);
    gDPSetCombineMode(POLY_OPA_DISP++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);

    CLOSE_DISPS(this->state.gfxCtx);
}

/**
 * Fade in the name entry box and slide it to the center of the screen from the right side.
 * After the name entry box is in place, init the keyboard/cursor and change modes.
 * Update function for `CM_START_NAME_ENTRY`
 */
void FileSelect_StartNameEntry(GameState* thisx) {
    FileSelectState* this = (FileSelectState*)thisx;

    sThbViPage = 0;
    sThbUpper = 0;
    this->nameEntryBoxAlpha += 25;

    if (this->nameEntryBoxAlpha >= 255) {
        this->nameEntryBoxAlpha = 255;
    }

    this->nameEntryBoxPosX -= 30;

    if (this->nameEntryBoxPosX <= 0) {
        this->nameEntryBoxPosX = 0;
        this->nameEntryBoxAlpha = 255;
        this->kbdX = 0;
        this->kbdY = 0;
        this->kbdButton = FS_KBD_BTN_NONE;
        this->charIndex = 0;
        this->configMode = CM_NAME_ENTRY;
    }
}

/**
 * Update the keyboard cursor and play sound effects at the appropriate times.
 * There are many special cases for warping the cursor depending on where
 * the cursor currently is.
 * Update function for `CM_NAME_ENTRY`
 */
void FileSelect_UpdateKeyboardCursor(GameState* thisx) {
    FileSelectState* this = (FileSelectState*)thisx;
    static u8 buttonForColumn[] = { 0, 0, 0, 1, 1, 1, 2, 2, 3, 3, 4, 4, 4 };
    s16 dx = (this->stickAdjX > 30) - (this->stickAdjX < -30);
    s16 dy = (this->stickAdjY < -30) - (this->stickAdjY > 30);
    s16 columns = (this->kbdY == 5) ? 5 : 13;
    s16 button;

    if (dx || dy) {
        Audio_PlaySfx(NA_SE_SY_FSEL_CURSOR);
    }
    if (!ThbVi_Enabled() && this->kbdY == 5) {
        this->kbdX = 3 + (this->kbdX - 3 + dx + 2) % 2;
    } else {
        this->kbdX = (this->kbdX + dx + columns) % columns;
    }
    if (dy) {
        if (this->kbdY == 5) {
            this->kbdX = this->unk_2451E[this->kbdX];
        }
        this->kbdY = (this->kbdY + dy + 6) % 6;
        if (this->kbdY == 5) {
            if (!ThbVi_Enabled() && this->kbdX < 8) {
                this->kbdY = (dy > 0) ? 0 : 4;
            } else {
                button = buttonForColumn[this->kbdX];
                this->unk_2451E[button] = this->kbdX;
                this->kbdX = button;
            }
        }
    }
    if (this->kbdY == 5) {
        this->kbdButton = this->kbdX;
    } else {
        this->kbdButton = FS_KBD_BTN_NONE;
        this->charIndex = this->kbdY * 13 + this->kbdX;
    }
}

/**
 * Update and wait for the save to flash to complete.
 * Update function for `CM_NAME_ENTRY_WAIT_FOR_FLASH_SAVE`
 */
void FileSelect_NameEntryWaitForFlashSave(GameState* thisx) {
    FileSelectState* this = (FileSelectState*)thisx;
    SramContext* sramCtx = &this->sramCtx;

    Sram_UpdateWriteToFlashDefault(sramCtx);

    if (sramCtx->status == 0) {
        this->configMode = CM_NAME_ENTRY_TO_MAIN;
    }
}

/**
 * This function is mostly a copy paste of `FileSelect_StartNameEntry`.
 * The name entry box fades and slides in even though it is not visible.
 * After this is complete, change to the options config mode.
 * Update function for `CM_START_OPTIONS`
 */
void FileSelect_StartOptions(GameState* thisx) {
    FileSelectState* this = (FileSelectState*)thisx;

    sThbViPage = 0;
    sThbUpper = 0;
    this->nameEntryBoxAlpha += 25;

    if (this->nameEntryBoxAlpha >= 255) {
        this->nameEntryBoxAlpha = 255;
    }

    this->nameEntryBoxPosX -= 30;

    if (this->nameEntryBoxPosX <= 0) {
        this->nameEntryBoxPosX = 0;
        this->nameEntryBoxAlpha = 255;
        this->configMode = CM_OPTIONS_MENU;
    }
}

u8 sSelectedSetting;
// bss padding
s32 D_80814E94;
s32 D_80814E98;
s32 D_80814E9C;
s32 D_80814EA0;

/**
 * Update the cursor and appropriate settings for the options menu.
 * If the player presses B, write the selected options to the SRAM header
 * and set config mode to rotate back to the main menu.
 * Update function for `CM_OPTIONS_MENU`
 */
void FileSelect_UpdateOptionsMenu(GameState* thisx) {
    FileSelectState* this = (FileSelectState*)thisx;
    SramContext* sramCtx = &this->sramCtx;
    Input* input = CONTROLLER1(&this->state);

    if (CHECK_BTN_ALL(input->press.button, BTN_B)) {
        Audio_PlaySfx(NA_SE_SY_FSEL_DECIDE_L);
        Sram_WriteSaveOptionsToBuffer(sramCtx);

        if (!gSaveContext.flashSaveAvailable) {
            this->configMode = CM_OPTIONS_TO_MAIN;
        } else {
            Sram_SetFlashPagesDefault(sramCtx, gFlashSaveStartPages[FLASH_SAVE_SRAM_HEADER],
                                      gFlashSpecialSaveNumPages[FLASH_SAVE_SRAM_HEADER]);
            Sram_StartWriteToFlashDefault(sramCtx);
            this->configMode = CM_OPTIONS_WAIT_FOR_FLASH_SAVE;
        }
        Audio_SetFileSelectSettings(gSaveContext.options.audioSetting);
        return;
    }

    if (this->stickAdjX < -30) {
        Audio_PlaySfx(NA_SE_SY_FSEL_CURSOR);

        if (sSelectedSetting == FS_SETTING_AUDIO) {
            gSaveContext.options.audioSetting--;

            // because audio setting is unsigned, can't check for < 0
            if (gSaveContext.options.audioSetting > 0xF0) {
                gSaveContext.options.audioSetting = SAVE_AUDIO_SURROUND;
            }
        } else {
            gSaveContext.options.zTargetSetting ^= 1;
        }
    } else if (this->stickAdjX > 30) {
        Audio_PlaySfx(NA_SE_SY_FSEL_CURSOR);

        if (sSelectedSetting == FS_SETTING_AUDIO) {
            gSaveContext.options.audioSetting++;
            if (gSaveContext.options.audioSetting > SAVE_AUDIO_SURROUND) {
                gSaveContext.options.audioSetting = SAVE_AUDIO_STEREO;
            }
        } else {
            gSaveContext.options.zTargetSetting ^= 1;
        }
    }

    if ((this->stickAdjY < -30) || (this->stickAdjY > 30)) {
        Audio_PlaySfx(NA_SE_SY_FSEL_CURSOR);
        sSelectedSetting ^= 1;
        return;
    }
    if (CHECK_BTN_ALL(input->press.button, BTN_A)) {
        Audio_PlaySfx(NA_SE_SY_FSEL_DECIDE_L);
        sSelectedSetting ^= 1;
    }
}

/**
 * Update and wait for the save to flash to complete.
 * Update function for `CM_OPTIONS_WAIT_FOR_FLASH_SAVE`
 */
void FileSelect_OptionsWaitForFlashSave(GameState* thisx) {
    FileSelectState* this = (FileSelectState*)thisx;
    SramContext* sramCtx = &this->sramCtx;

    Sram_UpdateWriteToFlashDefault(sramCtx);

    if (sramCtx->status == 0) {
        this->configMode = CM_OPTIONS_TO_MAIN;
    }
}

typedef struct {
    /* 0x0 */ TexturePtr texture;
    /* 0x4 */ u16 width;
    /* 0x6 */ u16 height;
} OptionsMenuTextureInfo; // size = 0x8

OptionsMenuTextureInfo gOptionsMenuHeaders[] = {
    { gFileSelOptionsENGTex, 128, 16 },          { gFileSelSoundENGTex, 64, 16 },
    { gFileSelTargetingENGTex, 64, 16 },         { gFileSelCheckBrightnessENGTex, 96, 16 },
    { gFileSelDolbySurroundLogoENGTex, 48, 17 },
};

OptionsMenuTextureInfo gOptionsMenuHeadersIA4[] = {
    { gFileSelOptionsIA4ENGTex, 128, 16 },       { gFileSelSoundIA4ENGTex, 64, 16 },
    { gFileSelTargetingIA4ENGTex, 64, 16 },      { gFileSelCheckBrightnessIA4ENGTex, 96, 16 },
    { gFileSelDolbySurroundLogoENGTex, 48, 17 },
};

OptionsMenuTextureInfo gOptionsMenuSettings[] = {
    { gFileSelStereoENGTex, 48, 16 },   { gFileSelMonoENGTex, 48, 16 },   { gFileSelHeadsetENGTex, 48, 16 },
    { gFileSelSurroundENGTex, 48, 16 }, { gFileSelSwitchENGTex, 48, 16 }, { gFileSelHoldENGTex, 48, 16 },
};

OptionsMenuTextureInfo gOptionsMenuSettingsIA4[] = {
    { gFileSelStereoIA4ENGTex, 48, 16 },   { gFileSelMonoIA4ENGTex, 48, 16 },   { gFileSelHeadsetIA4ENGTex, 48, 16 },
    { gFileSelSurroundIA4ENGTex, 48, 16 }, { gFileSelSwitchIA4ENGTex, 48, 16 }, { gFileSelHoldIA4ENGTex, 48, 16 },
};

void FileSelect_DrawOptionsImpl_NES_GC(GameState* thisx) {
    static s16 sCursorPrimRed = 255;
    static s16 sCursorPrimGreen = 255;
    static s16 sCursorPrimBlue = 255;
    static s16 sCursorEnvRed = 0;
    static s16 sCursorEnvGreen = 0;
    static s16 sCursorEnvBlue = 0;
    static s16 sCursorPulseDir = 1;
    static s16 sCursorFlashTimer = 20;
    static s16 sCursorPrimColors[][3] = {
        { 255, 255, 255 },
        { 0, 255, 255 },
    };
    static s16 sCursorEnvColors[][3] = {
        { 0, 0, 0 },
        { 0, 150, 150 },
    };
    FileSelectState* this = (FileSelectState*)thisx;
    s16 cursorRedStep;
    s16 cursorGreenStep;
    s16 cursorBlueStep;
    s16 i;
    s16 j;
    s16 vtx;

    OPEN_DISPS(this->state.gfxCtx);

    cursorRedStep = ABS_ALT(sCursorPrimRed - sCursorPrimColors[sCursorPulseDir][0]) / sCursorFlashTimer;
    cursorGreenStep = ABS_ALT(sCursorPrimGreen - sCursorPrimColors[sCursorPulseDir][1]) / sCursorFlashTimer;
    cursorBlueStep = ABS_ALT(sCursorPrimBlue - sCursorPrimColors[sCursorPulseDir][2]) / sCursorFlashTimer;

    if (sCursorPrimRed >= sCursorPrimColors[sCursorPulseDir][0]) {
        sCursorPrimRed -= cursorRedStep;
    } else {
        sCursorPrimRed += cursorRedStep;
    }

    if (sCursorPrimGreen >= sCursorPrimColors[sCursorPulseDir][1]) {
        sCursorPrimGreen -= cursorGreenStep;
    } else {
        sCursorPrimGreen += cursorGreenStep;
    }

    if (sCursorPrimBlue >= sCursorPrimColors[sCursorPulseDir][2]) {
        sCursorPrimBlue -= cursorBlueStep;
    } else {
        sCursorPrimBlue += cursorBlueStep;
    }

    cursorRedStep = ABS_ALT(sCursorEnvRed - sCursorEnvColors[sCursorPulseDir][0]) / sCursorFlashTimer;
    cursorGreenStep = ABS_ALT(sCursorEnvGreen - sCursorEnvColors[sCursorPulseDir][1]) / sCursorFlashTimer;
    cursorBlueStep = ABS_ALT(sCursorEnvBlue - sCursorEnvColors[sCursorPulseDir][2]) / sCursorFlashTimer;

    if (sCursorEnvRed >= sCursorEnvColors[sCursorPulseDir][0]) {
        sCursorEnvRed -= cursorRedStep;
    } else {
        sCursorEnvRed += cursorRedStep;
    }

    if (sCursorEnvGreen >= sCursorEnvColors[sCursorPulseDir][1]) {
        sCursorEnvGreen -= cursorGreenStep;
    } else {
        sCursorEnvGreen += cursorGreenStep;
    }

    if (sCursorEnvBlue >= sCursorEnvColors[sCursorPulseDir][2]) {
        sCursorEnvBlue -= cursorBlueStep;
    } else {
        sCursorEnvBlue += cursorBlueStep;
    }

    if (--sCursorFlashTimer == 0) {
        sCursorPrimRed = sCursorPrimColors[sCursorPulseDir][0];
        sCursorPrimGreen = sCursorPrimColors[sCursorPulseDir][1];
        sCursorPrimBlue = sCursorPrimColors[sCursorPulseDir][2];

        sCursorEnvRed = sCursorEnvColors[sCursorPulseDir][0];
        sCursorEnvGreen = sCursorEnvColors[sCursorPulseDir][1];
        sCursorEnvBlue = sCursorEnvColors[sCursorPulseDir][2];

        sCursorFlashTimer = 20;

        if (++sCursorPulseDir > 1) {
            sCursorPulseDir = 0;
        }
    }

    // blue divider lines
    gDPPipeSync(POLY_OPA_DISP++);
    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 0, 255, 255, this->titleAlpha[FS_TITLE_CUR]);
    gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 0);

    gDPLoadTextureBlock_4b(POLY_OPA_DISP++, gFileSelOptionsDividerTex, G_IM_FMT_IA, 256, 2, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD,
                           G_TX_NOLOD);

    Matrix_Push();
    Matrix_Translate(0.0f, 0.1f, 0.0f, MTXMODE_APPLY);
    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, this->state.gfxCtx);
    gSPVertex(POLY_OPA_DISP++, gOptionsDividerVtx, 12, 0);
    gSP1Quadrangle(POLY_OPA_DISP++, 0, 2, 3, 1, 0);
    Matrix_Pop();

    Matrix_Push();
    Matrix_Translate(0.0f, 0.2f, 0.0f, MTXMODE_APPLY);
    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, this->state.gfxCtx);
    gSP1Quadrangle(POLY_OPA_DISP++, 4, 6, 7, 5, 0);
    Matrix_Pop();

    Matrix_Push();
    Matrix_Translate(0.0f, 0.4f, 0.0f, MTXMODE_APPLY);
    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, this->state.gfxCtx);
    gSP1Quadrangle(POLY_OPA_DISP++, 8, 10, 11, 9, 0);
    Matrix_Pop();

    gSPVertex(POLY_OPA_DISP++, D_80813DF0, 20, 0);
    gDPPipeSync(POLY_OPA_DISP++);
    gDPSetCombineLERP(POLY_OPA_DISP++, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0, PRIMITIVE,
                      ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 255, 255, 255, this->titleAlpha[FS_TITLE_CUR]);
    gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);

    for (i = 0, vtx = 0; i < 5; i++, vtx += 4) {
        gDPPipeSync(POLY_OPA_DISP++);
        if (i == 4) {
            if (gSaveContext.options.audioSetting == SAVE_AUDIO_SURROUND) {
                gDPSetEnvColor(POLY_OPA_DISP++, 255, 255, 255, 255);
            } else {
                gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 0, 0, 0, this->titleAlpha[FS_TITLE_CUR]);
                gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
            }

            gDPLoadTextureBlock(POLY_OPA_DISP++, gOptionsMenuHeadersIA4[i].texture, G_IM_FMT_IA, G_IM_SIZ_8b,
                                gOptionsMenuHeadersIA4[i].width, gOptionsMenuHeadersIA4[i].height, 0,
                                G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK,
                                G_TX_NOLOD, G_TX_NOLOD);
        } else {
            gDPLoadTextureBlock_4b(POLY_OPA_DISP++, gOptionsMenuHeadersIA4[i].texture, G_IM_FMT_IA,
                                   gOptionsMenuHeadersIA4[i].width, gOptionsMenuHeadersIA4[i].height, 0,
                                   G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK,
                                   G_TX_NOLOD, G_TX_NOLOD);
        }
        gSP1Quadrangle(POLY_OPA_DISP++, vtx, vtx + 2, vtx + 3, vtx + 1, 0);
    }

    gDPPipeSync(POLY_OPA_DISP++);
    gDPSetCombineLERP(POLY_OPA_DISP++, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0, PRIMITIVE,
                      ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0);

    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 255, 255, 255, this->titleAlpha[FS_TITLE_CUR]);
    gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
    gSPVertex(POLY_OPA_DISP++, D_80813F30, 24, 0);

    for (i = 0, vtx = 0; i < 4; i++, vtx += 4) {
        gDPPipeSync(POLY_OPA_DISP++);
        if (i == gSaveContext.options.audioSetting) {
            if (sSelectedSetting == FS_SETTING_AUDIO) {
                gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, sCursorPrimRed, sCursorPrimGreen, sCursorPrimBlue,
                                this->titleAlpha[FS_TITLE_CUR]);
                gDPSetEnvColor(POLY_OPA_DISP++, sCursorEnvRed, sCursorEnvGreen, sCursorEnvBlue, 255);
            } else {
                gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 255, 255, 255, this->titleAlpha[FS_TITLE_CUR]);
                gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
            }
        } else {
            gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 120, 120, 120, this->titleAlpha[FS_TITLE_CUR]);
            gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
        }

        gDPLoadTextureBlock_4b(POLY_OPA_DISP++, gOptionsMenuSettingsIA4[i].texture, G_IM_FMT_IA,
                               gOptionsMenuSettingsIA4[i].width, gOptionsMenuSettingsIA4[i].height, 0,
                               G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK,
                               G_TX_NOLOD, G_TX_NOLOD);
        gSP1Quadrangle(POLY_OPA_DISP++, vtx, vtx + 2, vtx + 3, vtx + 1, 0);
    }

    for (; i < 6; i++, vtx += 4) {
        gDPPipeSync(POLY_OPA_DISP++);

        if (i == (gSaveContext.options.zTargetSetting + 4)) {
            if (sSelectedSetting == FS_SETTING_ZTARGET) {
                gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, sCursorPrimRed, sCursorPrimGreen, sCursorPrimBlue,
                                this->titleAlpha[FS_TITLE_CUR]);
                gDPSetEnvColor(POLY_OPA_DISP++, sCursorEnvRed, sCursorEnvGreen, sCursorEnvBlue, 255);
            } else {
                gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 255, 255, 255, this->titleAlpha[FS_TITLE_CUR]);
                gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
            }
        } else {
            gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 120, 120, 120, this->titleAlpha[FS_TITLE_CUR]);
            gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
        }

        gDPLoadTextureBlock_4b(POLY_OPA_DISP++, gOptionsMenuSettingsIA4[i].texture, G_IM_FMT_IA,
                               gOptionsMenuSettingsIA4[i].width, gOptionsMenuSettingsIA4[i].height, 0,
                               G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK,
                               G_TX_NOLOD, G_TX_NOLOD);
        gSP1Quadrangle(POLY_OPA_DISP++, vtx, vtx + 2, vtx + 3, vtx + 1, 0);
    }

    vtx = 0;
    gDPPipeSync(POLY_OPA_DISP++);
    // check brightness bars
    gSPVertex(POLY_OPA_DISP++, D_80813EB0_ce0, 8, 0);
    gDPLoadTextureBlock_4b(POLY_OPA_DISP++, gFileSelBrightnessCheckTex, G_IM_FMT_IA, 96, 16, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD,
                           G_TX_NOLOD);
    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 55, 55, 55, this->titleAlpha[FS_TITLE_CUR]);
    gDPSetEnvColor(POLY_OPA_DISP++, 40, 40, 40, 255);
    gSP1Quadrangle(POLY_OPA_DISP++, vtx, vtx + 2, vtx + 3, vtx + 1, 0);

    vtx += 4;

    gDPPipeSync(POLY_OPA_DISP++);
    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 30, 30, 30, this->titleAlpha[FS_TITLE_CUR]);
    gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
    gSP1Quadrangle(POLY_OPA_DISP++, vtx, vtx + 2, vtx + 3, vtx + 1, 0);

    CLOSE_DISPS(this->state.gfxCtx);
}

void FileSelect_DrawOptionsImpl(GameState* thisx) {
    static s16 sCursorPrimRed = 255;
    static s16 sCursorPrimGreen = 255;
    static s16 sCursorPrimBlue = 255;
    static s16 sCursorEnvRed = 0;
    static s16 sCursorEnvGreen = 0;
    static s16 sCursorEnvBlue = 0;
    static s16 sCursorPulseDir = 1;
    static s16 sCursorFlashTimer = 20;
    static s16 sCursorPrimColors[][3] = {
        { 255, 255, 255 },
        { 0, 255, 255 },
    };
    static s16 sCursorEnvColors[][3] = {
        { 0, 0, 0 },
        { 0, 150, 150 },
    };
    FileSelectState* this = (FileSelectState*)thisx;
    s16 cursorRedStep;
    s16 cursorGreenStep;
    s16 cursorBlueStep;
    s16 i;
    s16 j;
    s16 vtx;

    // #region 2S2H [GC US Support]
    if (ResourceMgr_GetGameVersion(0) == MM_NTSC_US_GC) {
        FileSelect_DrawOptionsImpl_NES_GC(thisx);
        return;
    }
    // #endregion

    OPEN_DISPS(this->state.gfxCtx);

    cursorRedStep = ABS_ALT(sCursorPrimRed - sCursorPrimColors[sCursorPulseDir][0]) / sCursorFlashTimer;
    cursorGreenStep = ABS_ALT(sCursorPrimGreen - sCursorPrimColors[sCursorPulseDir][1]) / sCursorFlashTimer;
    cursorBlueStep = ABS_ALT(sCursorPrimBlue - sCursorPrimColors[sCursorPulseDir][2]) / sCursorFlashTimer;

    if (sCursorPrimRed >= sCursorPrimColors[sCursorPulseDir][0]) {
        sCursorPrimRed -= cursorRedStep;
    } else {
        sCursorPrimRed += cursorRedStep;
    }

    if (sCursorPrimGreen >= sCursorPrimColors[sCursorPulseDir][1]) {
        sCursorPrimGreen -= cursorGreenStep;
    } else {
        sCursorPrimGreen += cursorGreenStep;
    }

    if (sCursorPrimBlue >= sCursorPrimColors[sCursorPulseDir][2]) {
        sCursorPrimBlue -= cursorBlueStep;
    } else {
        sCursorPrimBlue += cursorBlueStep;
    }

    cursorRedStep = ABS_ALT(sCursorEnvRed - sCursorEnvColors[sCursorPulseDir][0]) / sCursorFlashTimer;
    cursorGreenStep = ABS_ALT(sCursorEnvGreen - sCursorEnvColors[sCursorPulseDir][1]) / sCursorFlashTimer;
    cursorBlueStep = ABS_ALT(sCursorEnvBlue - sCursorEnvColors[sCursorPulseDir][2]) / sCursorFlashTimer;

    if (sCursorEnvRed >= sCursorEnvColors[sCursorPulseDir][0]) {
        sCursorEnvRed -= cursorRedStep;
    } else {
        sCursorEnvRed += cursorRedStep;
    }

    if (sCursorEnvGreen >= sCursorEnvColors[sCursorPulseDir][1]) {
        sCursorEnvGreen -= cursorGreenStep;
    } else {
        sCursorEnvGreen += cursorGreenStep;
    }

    if (sCursorEnvBlue >= sCursorEnvColors[sCursorPulseDir][2]) {
        sCursorEnvBlue -= cursorBlueStep;
    } else {
        sCursorEnvBlue += cursorBlueStep;
    }

    if (--sCursorFlashTimer == 0) {
        sCursorPrimRed = sCursorPrimColors[sCursorPulseDir][0];
        sCursorPrimGreen = sCursorPrimColors[sCursorPulseDir][1];
        sCursorPrimBlue = sCursorPrimColors[sCursorPulseDir][2];

        sCursorEnvRed = sCursorEnvColors[sCursorPulseDir][0];
        sCursorEnvGreen = sCursorEnvColors[sCursorPulseDir][1];
        sCursorEnvBlue = sCursorEnvColors[sCursorPulseDir][2];

        sCursorFlashTimer = 20;

        if (++sCursorPulseDir > 1) {
            sCursorPulseDir = 0;
        }
    }

    // blue divider lines
    gDPPipeSync(POLY_OPA_DISP++);
    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 0, 255, 255, this->titleAlpha[FS_TITLE_CUR]);
    gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 0);

    gDPLoadTextureBlock_4b(POLY_OPA_DISP++, gFileSelOptionsDividerTex, G_IM_FMT_IA, 256, 2, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD,
                           G_TX_NOLOD);

    Matrix_Push();
    Matrix_Translate(0.0f, 0.1f, 0.0f, MTXMODE_APPLY);
    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, this->state.gfxCtx);
    gSPVertex(POLY_OPA_DISP++, gOptionsDividerTopVtx, 4, 0);
    gSP1Quadrangle(POLY_OPA_DISP++, 0, 2, 3, 1, 0);
    Matrix_Pop();

    Matrix_Push();
    Matrix_Translate(0.0f, 0.2f, 0.0f, MTXMODE_APPLY);
    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, this->state.gfxCtx);
    gSPVertex(POLY_OPA_DISP++, gOptionsDividerMiddleVtx, 4, 0);
    gSP1Quadrangle(POLY_OPA_DISP++, 0, 2, 3, 1, 0);
    Matrix_Pop();

    Matrix_Push();
    Matrix_Translate(0.0f, 0.4f, 0.0f, MTXMODE_APPLY);
    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, this->state.gfxCtx);
    gSPVertex(POLY_OPA_DISP++, gOptionsDividerBottomVtx, 4, 0);
    gSP1Quadrangle(POLY_OPA_DISP++, 0, 2, 3, 1, 0);
    Matrix_Pop();

    gSPVertex(POLY_OPA_DISP++, D_80813DF0, 32, 0);
    gDPPipeSync(POLY_OPA_DISP++);
    gDPSetCombineLERP(POLY_OPA_DISP++, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0, PRIMITIVE,
                      ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 255, 255, 255, this->titleAlpha[FS_TITLE_CUR]);
    gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);

    for (i = 0, vtx = 0; i < 5; i++, vtx += 4) {
        if (i == 4) {
            gDPPipeSync(POLY_OPA_DISP++);
            if (gSaveContext.options.audioSetting == SAVE_AUDIO_SURROUND) {
                gDPSetEnvColor(POLY_OPA_DISP++, 255, 255, 255, 255);
            } else {
                gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 0, 0, 0, this->titleAlpha[FS_TITLE_CUR]);
                gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
            }
        }

        gDPLoadTextureBlock(POLY_OPA_DISP++, gOptionsMenuHeaders[i].texture, G_IM_FMT_IA, G_IM_SIZ_8b,
                            gOptionsMenuHeaders[i].width, gOptionsMenuHeaders[i].height, 0, G_TX_NOMIRROR | G_TX_WRAP,
                            G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gSP1Quadrangle(POLY_OPA_DISP++, vtx, vtx + 2, vtx + 3, vtx + 1, 0);
    }

    gDPPipeSync(POLY_OPA_DISP++);
    gDPSetCombineLERP(POLY_OPA_DISP++, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0, PRIMITIVE,
                      ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0);

    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 255, 255, 255, this->titleAlpha[FS_TITLE_CUR]);
    gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
    gSPVertex(POLY_OPA_DISP++, D_80813F30, 32, 0);

    for (i = 0, vtx = 0; i < 4; i++, vtx += 4) {
        gDPPipeSync(POLY_OPA_DISP++);
        if (i == gSaveContext.options.audioSetting) {
            if (sSelectedSetting == FS_SETTING_AUDIO) {
                gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, sCursorPrimRed, sCursorPrimGreen, sCursorPrimBlue,
                                this->titleAlpha[FS_TITLE_CUR]);
                gDPSetEnvColor(POLY_OPA_DISP++, sCursorEnvRed, sCursorEnvGreen, sCursorEnvBlue, 255);
            } else {
                gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 255, 255, 255, this->titleAlpha[FS_TITLE_CUR]);
                gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
            }
        } else {
            gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 120, 120, 120, this->titleAlpha[FS_TITLE_CUR]);
            gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
        }

        gDPLoadTextureBlock(POLY_OPA_DISP++, gOptionsMenuSettings[i].texture, G_IM_FMT_IA, G_IM_SIZ_8b,
                            gOptionsMenuSettings[i].width, gOptionsMenuHeaders[i].height, 0, G_TX_NOMIRROR | G_TX_WRAP,
                            G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gSP1Quadrangle(POLY_OPA_DISP++, vtx, vtx + 2, vtx + 3, vtx + 1, 0);
    }

    for (; i < 6; i++, vtx += 4) {
        gDPPipeSync(POLY_OPA_DISP++);

        if (i == (gSaveContext.options.zTargetSetting + 4)) {
            if (sSelectedSetting == FS_SETTING_ZTARGET) {
                gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, sCursorPrimRed, sCursorPrimGreen, sCursorPrimBlue,
                                this->titleAlpha[FS_TITLE_CUR]);
                gDPSetEnvColor(POLY_OPA_DISP++, sCursorEnvRed, sCursorEnvGreen, sCursorEnvBlue, 255);
            } else {
                gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 255, 255, 255, this->titleAlpha[FS_TITLE_CUR]);
                gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
            }
        } else {
            gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 120, 120, 120, this->titleAlpha[FS_TITLE_CUR]);
            gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
        }

        //! @bug the gOptionsMenuHeaders usage here will produce an OoB read for i == 5. It reads the first element of
        //! `gOptionsMenuSettings`
        // 2S2H [Port] Use `gOptionsMenuSettings` instead for correct height values matching textures
        gDPLoadTextureBlock(POLY_OPA_DISP++, gOptionsMenuSettings[i].texture, G_IM_FMT_IA, G_IM_SIZ_8b,
                            gOptionsMenuSettings[i].width, gOptionsMenuSettings[i].height, 0, G_TX_NOMIRROR | G_TX_WRAP,
                            G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gSP1Quadrangle(POLY_OPA_DISP++, vtx, vtx + 2, vtx + 3, vtx + 1, 0);
    }

    gDPPipeSync(POLY_OPA_DISP++);

    // check brightness bars
    gDPLoadTextureBlock_4b(POLY_OPA_DISP++, gFileSelBrightnessCheckTex, G_IM_FMT_IA, 96, 16, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD,
                           G_TX_NOLOD);
    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 55, 55, 55, this->titleAlpha[FS_TITLE_CUR]);
    gDPSetEnvColor(POLY_OPA_DISP++, 40, 40, 40, 255);
    gSP1Quadrangle(POLY_OPA_DISP++, vtx, vtx + 2, vtx + 3, vtx + 1, 0);

    vtx += 4;

    gDPPipeSync(POLY_OPA_DISP++);
    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 30, 30, 30, this->titleAlpha[FS_TITLE_CUR]);
    gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
    gSP1Quadrangle(POLY_OPA_DISP++, vtx, vtx + 2, vtx + 3, vtx + 1, 0);

    CLOSE_DISPS(this->state.gfxCtx);
}

void FileSelect_DrawOptions(GameState* thisx) {
    FileSelect_DrawOptionsImpl(thisx);
}
