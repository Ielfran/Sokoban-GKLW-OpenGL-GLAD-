#include <glad/glad.h>
#include "mesh.h"
#include <iostream>
#include <cstdio>

void generateVertices(const Grid& grid, std::vector<float>& vertices) {
    vertices.clear();

    if (grid.width == 0 || grid.height == 0 || grid.tiles == NULL) {
        printf("Warning: Cannot generate vertices - grid is empty\n");
        return;
    }

    float tileSize = 2.0f / grid.width;

    for (int y = 0; y < grid.height; ++y) {
        for (int x = 0; x < grid.width; ++x) {
            const Tile& tile = grid.tiles[y * grid.width + x];

            float r = tile.r, g = tile.g, b = tile.b;

            if (x == grid.playerX && y == grid.playerY) {
                r = 1.0f; g = 0.0f; b = 0.0f;
            }

            float left   = -1.0f + x * tileSize;
            float right  = left + tileSize;
            float bottom = -1.0f + y * tileSize;
            float top    = bottom + tileSize;

            // Bottom Left
            vertices.push_back(left);   vertices.push_back(bottom);
            vertices.push_back(r);      vertices.push_back(g); vertices.push_back(b);
            // Bottom Right
            vertices.push_back(right);  vertices.push_back(bottom);
            vertices.push_back(r);      vertices.push_back(g); vertices.push_back(b);
            // Top Right
            vertices.push_back(right);  vertices.push_back(top);
            vertices.push_back(r);      vertices.push_back(g); vertices.push_back(b);
            // Top Left
            vertices.push_back(left);   vertices.push_back(top);
            vertices.push_back(r);      vertices.push_back(g); vertices.push_back(b);
        }
    }
}

void generateIndices(const Grid& grid, std::vector<unsigned int>& indices) {
    indices.clear();

    if (grid.width == 0 || grid.height == 0) return;

    for (int i = 0; i < grid.width * grid.height; ++i) {
        int s = i * 4;
        indices.push_back(s);     indices.push_back(s + 1); indices.push_back(s + 2);
        indices.push_back(s);     indices.push_back(s + 2); indices.push_back(s + 3);
    }
}

void setupMesh(OpenGLBuffers& buffers, const Grid& grid) {
    // ---- Safe to call repeatedly: delete old buffers first ----
    if (buffers.VAO != 0) {
        glDeleteVertexArrays(1, &buffers.VAO);
        glDeleteBuffers(1, &buffers.VBO);
        glDeleteBuffers(1, &buffers.EBO);
        buffers.VAO = buffers.VBO = buffers.EBO = 0;
        buffers.count = 0;
    }

    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    generateVertices(grid, vertices);
    generateIndices(grid, indices);

    if (vertices.empty() || indices.empty()) {
        printf("Warning: setupMesh called with empty grid\n");
        return;
    }

    buffers.count = (int)indices.size();

    glGenVertexArrays(1, &buffers.VAO);
    glGenBuffers(1, &buffers.VBO);
    glGenBuffers(1, &buffers.EBO);

    glBindVertexArray(buffers.VAO);

    glBindBuffer(GL_ARRAY_BUFFER, buffers.VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffers.EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    printf("Mesh setup complete with %zu vertices, %d indices\n", vertices.size(), buffers.count);
}

void updateMesh(OpenGLBuffers& buffers, const Grid& grid) {
    if (grid.width == 0 || grid.height == 0 || grid.tiles == NULL) {
        printf("Warning: Cannot update mesh - grid is empty\n");
        return;
    }

    // Guard: if setupMesh hasn't been called yet, do it now
    if (buffers.VAO == 0) {
        printf("updateMesh: VAO not set up, calling setupMesh first\n");
        setupMesh(buffers, grid);
        return;
    }

    std::vector<float> vertices;
    generateVertices(grid, vertices);

    if (vertices.empty()) {
        printf("Warning: No vertices generated for mesh\n");
        return;
    }

    glBindBuffer(GL_ARRAY_BUFFER, buffers.VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, vertices.size() * sizeof(float), vertices.data());
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void renderMesh(const OpenGLBuffers& buffers) {
    if (buffers.VAO == 0 || buffers.count == 0) return;  // nothing to draw yet
    glBindVertexArray(buffers.VAO);
    glDrawElements(GL_TRIANGLES, buffers.count, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void cleanupMesh(OpenGLBuffers& buffers) {
    if (buffers.VAO != 0) {
        glDeleteVertexArrays(1, &buffers.VAO);
        glDeleteBuffers(1, &buffers.VBO);
        glDeleteBuffers(1, &buffers.EBO);
        buffers.VAO = buffers.VBO = buffers.EBO = 0;
        buffers.count = 0;
    }
}
