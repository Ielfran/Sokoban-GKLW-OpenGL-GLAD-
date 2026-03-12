#ifndef TEXT_H
#define TEXT_H

#include "ft2build.h"
#include FT_FREETYPE_H

/* ================= CHARACTER STRUCT ================= */
typedef struct {
    unsigned int textureID;
    int width;
    int height;
    int bearingX;
    int bearingY;
    unsigned int advance;
} Character;

/* ================= TEXT FUNCTIONS ================= */
int Text_Init(const char* fontPath);
void Text_Cleanup(void);
void Text_Render(const char* text, float x, float y, float scale, const float color[3]);

#endif // TEXT_H
