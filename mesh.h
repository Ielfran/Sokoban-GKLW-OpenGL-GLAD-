#pragma once
#include <glad/glad.h>
#include <vector>
#include "grid.h"
#include "types.h"

void generateVertices(const Grid* grid, float** vertices, int* vertexCount);
void generateIndices(const Grid* grid, unsigned int** indices, int* indexCount);
void setupMesh(OpenGLBuffers& buffers, const Grid& grid);
void updateMesh(OpenGLBuffers& buffers, const Grid& grid);
void renderMesh(const OpenGLBuffers& buffers);
void cleanupMesh(OpenGLBuffers& buffers);
