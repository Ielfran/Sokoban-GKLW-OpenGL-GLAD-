#pragma once
#include <glad/glad.h>
#include <vector>
#include "grid.h"

struct Mesh {
  unsigned int VAO;
  unsigned int VBO;
  unsigned int EBO;
  int count; 
};

void setupMesh(OpenGLBuffers& buffers, const Grid& grid);
void updateMesh(OpenGLBuffers& buffers, const Grid& grid);
void renderMesh(const OpenGLBuffers& buffers);
void cleanupMesh(OpenGLBuffers& buffers);
