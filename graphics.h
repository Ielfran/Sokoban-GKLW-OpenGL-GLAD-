#ifndef GRAPHICS_H
#define GRAPHICS_H

// Initialize 2D orthographic projection 
void Graphics_Init2D(int width, int height);

// Draw a rectangle (uses virtual coordinates)
void Graphics_DrawRect(float x, float y, float w, float h, float r, float g, float b);

// Draw a rectangle outline (uses virtual coordinates)
void Graphics_DrawRectOutline(float x, float y, float w, float h, float r, float g, float b);

// Draw text (wrapper) (uses virtual coordinates)
void Graphics_DrawText(const char* text, float x, float y, float scale, float r, float g, float b);

// Convert screen coordinates to virtual coordinates
void Graphics_ScreenToVirtual(int screenX, int screenY, int* virtualX, int* virtualY);

#endif
