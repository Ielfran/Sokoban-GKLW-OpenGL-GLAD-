#include <glad/glad.h>
#include "graphics.h"
#include "text.h"

// Virtual (logical) resolution — must match the resolution used in Menu_Init
// and must be square to match the 800x800 window.
static const int VIRTUAL_WIDTH  = 800;
static const int VIRTUAL_HEIGHT = 800;

// Actual framebuffer size — updated every call to Graphics_Init2D
static int actualWidth  = 800;
static int actualHeight = 800;

// Cached viewport parameters so ScreenToVirtual can use them without
// recomputing (they are set by the most recent Graphics_Init2D call).
static float vpOffsetX = 0.0f;
static float vpOffsetY = 0.0f;
static float vpWidth   = 800.0f;
static float vpHeight  = 800.0f;

void Graphics_Init2D(int width, int height)
{
    actualWidth  = width;
    actualHeight = height;

    float aspectRatio  = (float)VIRTUAL_WIDTH  / (float)VIRTUAL_HEIGHT;
    float windowAspect = (float)width / (float)height;

    if (windowAspect > aspectRatio) {
        // Window is wider — letterbox on left & right
        vpHeight  = (float)height;
        vpWidth   = vpHeight * aspectRatio;
        vpOffsetX = ((float)width - vpWidth) * 0.5f;
        vpOffsetY = 0.0f;
    } else {
        // Window is taller — letterbox on top & bottom
        vpWidth   = (float)width;
        vpHeight  = vpWidth / aspectRatio;
        vpOffsetX = 0.0f;
        vpOffsetY = ((float)height - vpHeight) * 0.5f;
    }

    glViewport((int)vpOffsetX, (int)vpOffsetY, (int)vpWidth, (int)vpHeight);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, VIRTUAL_WIDTH, 0, VIRTUAL_HEIGHT, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void Graphics_ScreenToVirtual(int screenX, int screenY, int* virtualX, int* virtualY)
{
    // screenY from GLFW is top-left origin; OpenGL viewport is bottom-left origin.
    int flippedY = actualHeight - screenY;

    *virtualX = (int)(((float)(screenX  - vpOffsetX)) / vpWidth  * VIRTUAL_WIDTH);
    *virtualY = (int)(((float)(flippedY - vpOffsetY)) / vpHeight * VIRTUAL_HEIGHT);

    // Clamp to virtual bounds
    if (*virtualX < 0)            *virtualX = 0;
    if (*virtualX > VIRTUAL_WIDTH)  *virtualX = VIRTUAL_WIDTH;
    if (*virtualY < 0)            *virtualY = 0;
    if (*virtualY > VIRTUAL_HEIGHT) *virtualY = VIRTUAL_HEIGHT;
}

void Graphics_DrawRect(float x, float y, float w, float h, float r, float g, float b)
{
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x,     y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x,     y + h);
    glEnd();
}

void Graphics_DrawRectOutline(float x, float y, float w, float h, float r, float g, float b)
{
    glColor3f(r, g, b);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x,     y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x,     y + h);
    glEnd();
}

void Graphics_DrawText(const char* text, float x, float y, float scale, float r, float g, float b)
{
    Text_Render(text, x, y, scale, (float[]){r, g, b});
}
