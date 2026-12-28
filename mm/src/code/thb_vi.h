#ifndef THB_VI_H
#define THB_VI_H

/* Include after global.h. A decoded marker occupies one text position.
 * Its second byte is kept out of the command stream, including ID zero. */
#define THB_ESCAPE 0xBC
#define THB_COUNT 108

#ifdef __cplusplus
extern "C" {
#endif
int ThbVi_Enabled(void);
TexturePtr ThbVi_Texture(u8 id);
u8 ThbVi_Width(u8 id);
void ThbVi_Draw(PlayState* play, u8 id, Gfx** gfxP);
#ifdef __cplusplus
}
#endif

#endif
