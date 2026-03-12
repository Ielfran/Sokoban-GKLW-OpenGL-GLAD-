#ifndef GRAPHICS_H
#define GRAPHICS_H

// Initialize 2D orthographic projection 
void Graphics_Init2D(int width, int height);

// Draw a rectangle
void Graphics_DrawRect(float x, float y, float w, float h, float r, float g, float b);

// Draw a rectangle outline
void Graphics_DrawRectOutline(float x, float y, float w, float h, float r, float g, float b);

// Draw text (wrapper)
void Graphics_DrawText(const char* text, float x, float y, float scale, float r, float g, float b);


#endif
