#include "mesh.h"
#include <glad/glad.h>
#include <iostream>

void generateVertices(const Grid& grid, std::vector<float>& vertices) {
    vertices.clear();
    
    float tileSize = 2.0f / grid.width; // Use the width for simplicity (square grid)
    
    for (int y = 0; y < grid.height; ++y) {
        for (int x = 0; x < grid.width; ++x) {
            Tile tile = grid.tiles[y * grid.width + x];

			if (x == grid.playerX && y == grid.playerY) {
                tile.r = 1.0f;
                tile.g = 0.0f;
                tile.b = 0.0f;
            }

			
            float left = -1.0f + x * tileSize;
            float right = left + tileSize;
            float bottom = -1.0f + y * tileSize;
            float top = bottom + tileSize;
            
            // Push the vertices for the current tile
            vertices.push_back(left);  vertices.push_back(bottom);  vertices.push_back(tile.r); vertices.push_back(tile.g); vertices.push_back(tile.b); // Bottom Left
            vertices.push_back(right); vertices.push_back(bottom);  vertices.push_back(tile.r); vertices.push_back(tile.g); vertices.push_back(tile.b); // Bottom Right
            vertices.push_back(right); vertices.push_back(top);     vertices.push_back(tile.r); vertices.push_back(tile.g); vertices.push_back(tile.b); // Top Right
            vertices.push_back(left);  vertices.push_back(top);     vertices.push_back(tile.r); vertices.push_back(tile.g); vertices.push_back(tile.b); // Top Left
        }
    }
}

void generateIndices(const Grid& grid, std::vector<unsigned int>& indices) {
    indices.clear();
    
    // Generate indices for each tile
    for (int i = 0; i < grid.width * grid.height; ++i) {
        int startIdx = i * 4;
        
        indices.push_back(startIdx);       // Bottom left
        indices.push_back(startIdx + 1);   // Bottom right
        indices.push_back(startIdx + 2);   // Top right
        
        indices.push_back(startIdx);       // Bottom left
        indices.push_back(startIdx + 2);   // Top right
        indices.push_back(startIdx + 3);   // Top left
    }
}

void setupMesh(OpenGLBuffers& buffers, const Grid& grid) {
    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    generateVertices(grid, vertices);
    generateIndices(grid, indices);

    buffers.count = indices.size();

    glGenVertexArrays(1, &buffers.VAO);
    glGenBuffers(1, &buffers.VBO);
    glGenBuffers(1, &buffers.EBO);

    glBindVertexArray(buffers.VAO);

    // VBO: Vertex buffer for positions and colors
    glBindBuffer(GL_ARRAY_BUFFER, buffers.VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_DYNAMIC_DRAW);

    // EBO: Element buffer for indices
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffers.EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    // Position attribute
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Color attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void updateMesh(OpenGLBuffers& buffers, const Grid& grid) {
    std::vector<float> vertices;
    generateVertices(grid, vertices);

    glBindBuffer(GL_ARRAY_BUFFER, buffers.VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, vertices.size() * sizeof(float), vertices.data());
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void renderMesh(const OpenGLBuffers& buffers) {
    glBindVertexArray(buffers.VAO);
    glDrawElements(GL_TRIANGLES, buffers.count, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void cleanupMesh(OpenGLBuffers& buffers) {
    glDeleteVertexArrays(1, &buffers.VAO);
    glDeleteBuffers(1, &buffers.VBO);
    glDeleteBuffers(1, &buffers.EBO);
}
