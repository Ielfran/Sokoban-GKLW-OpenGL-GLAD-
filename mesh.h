#pragma once
#include <glad/glad.h>
#include <vector>
#include "grid.h"
#include "types.h"

void setupMesh(OpenGLBuffers& buffers, const Grid& grid);
void updateMesh(OpenGLBuffers& buffers, const Grid& grid);
void renderMesh(const OpenGLBuffers& buffers);
void cleanupMesh(OpenGLBuffers& buffers);
