#include <glad/glad.h>
#include "graphics.h"
#include "text.h"

static int virtualWidth = 800;
static int virtualHeight = 600;
static int actualWidth = 800;
static int actualHeight = 600;

void Graphics_Init2D(int width, int height) {
    actualWidth = width;
    actualHeight = height;
    
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    
    // Maintain aspect ratio while fitting virtual resolution
    float aspectRatio = (float)virtualWidth / (float)virtualHeight;
    float windowAspect = (float)width / (float)height;
    
    if (windowAspect > aspectRatio) {
        // Window is wider than virtual - add black bars on sides
        float scale = (float)height / (float)virtualHeight;
        float viewportWidth = virtualWidth * scale;
        float offset = (width - viewportWidth) / 2.0f;
        glViewport((int)offset, 0, (int)viewportWidth, height);
    } else {
        // Window is taller than virtual - add black bars on top/bottom
        float scale = (float)width / (float)virtualWidth;
        float viewportHeight = virtualHeight * scale;
        float offset = (height - viewportHeight) / 2.0f;
        glViewport(0, (int)offset, width, (int)viewportHeight);
    }
    
    // Set up orthographic projection with virtual resolution
    glOrtho(0, virtualWidth, 0, virtualHeight, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Helper to convert actual mouse coordinates to virtual coordinates
void Graphics_ScreenToVirtual(int screenX, int screenY, int* virtualX, int* virtualY) {
    float aspectRatio = (float)virtualWidth / (float)virtualHeight;
    float windowAspect = (float)actualWidth / (float)actualHeight;
    
    if (windowAspect > aspectRatio) {
        // Window is wider
        float scale = (float)actualHeight / (float)virtualHeight;
        float viewportWidth = virtualWidth * scale;
        float offset = (actualWidth - viewportWidth) / 2.0f;
        
        *virtualX = (int)((screenX - offset) / scale);
        *virtualY = (int)(screenY / scale);
    } else {
        // Window is taller
        float scale = (float)actualWidth / (float)virtualWidth;
        float viewportHeight = virtualHeight * scale;
        float offset = (actualHeight - viewportHeight) / 2.0f;
        
        *virtualX = (int)(screenX / scale);
        *virtualY = (int)((screenY - offset) / scale);
    }
    
    // Clamp to virtual resolution bounds
    if (*virtualX < 0) *virtualX = 0;
    if (*virtualX > virtualWidth) *virtualX = virtualWidth;
    if (*virtualY < 0) *virtualY = 0;
    if (*virtualY > virtualHeight) *virtualY = virtualHeight;
}

void Graphics_DrawRect(float x, float y, float w, float h, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

void Graphics_DrawRectOutline(float x, float y, float w, float h, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

void Graphics_DrawText(const char* text, float x, float y, float scale, float r, float g, float b) {
    Text_Render(text, x, y, scale, (float[]){r, g, b});
}
