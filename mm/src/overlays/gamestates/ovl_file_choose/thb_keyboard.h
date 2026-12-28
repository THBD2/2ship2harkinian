#ifndef THB_KEYBOARD_H
#define THB_KEYBOARD_H

#include "z_file_select.h"
#include "src/code/thb_name.h"

s16 Thb_NameInset(u8 key);
void Thb_FitNameQuad(Vtx* quad, u8 key);
void Thb_DrawNameKey(FileSelectState* this, u8 key, s16 point);

#endif
