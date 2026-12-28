#ifndef THB_NAME_H
#define THB_NAME_H

#include "thb_vi.h"
#define THB_VN_COUNT THB_COUNT
#define THB_VN_WIDTH 16
#define THB_VN_HEIGHT 24
#define THB_VN_TOP_PADDING 6

/* File names are eight ordered-font bytes, not encoded message strings.
 * Keep these values stable across releases. Slots 0..91 are reserved for vanilla.
 * Slots 96..121 are built-in accented letters. Slots 128..235 use the THB bank.
 */
#define THB_NAME_SPACE 0x3E
#define THB_NAME_NATIVE 0x60
#define THB_NAME_TALL 0x80
#define THB_IS_TALL(k) (((u8)(k) >= THB_NAME_TALL) && ((u8)(k) < THB_NAME_TALL + THB_VN_COUNT))
#define THB_CODE_TALL 0x100
#define THB_NAME_DASH 0x3F

static inline u8 Thb_DisplayKey(u8 key) {
    return (THB_IS_TALL(key) && !ThbVi_Enabled()) ? THB_NAME_DASH : key;
}

void Thb_LoadNameFont(Font* font);
u16 Thb_NameCode(u8 key);
TexturePtr Thb_NameTexture(Font* font, u8 key);

#endif
