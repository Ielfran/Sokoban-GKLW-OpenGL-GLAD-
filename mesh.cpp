#include <glad/glad.h>
#include "mesh.h"
#include <iostream>
#include <cstdio>  // For printf

void generateVertices(const Grid& grid, std::vector<float>& vertices) {
    vertices.clear();
    
    if (grid.width == 0 || grid.height == 0 || grid.tiles == NULL) {
        printf("Warning: Cannot generate vertices - grid is empty\n");
        return;
    }
    
    float tileSize = 2.0f / grid.width; // Use the width for simplicity (square grid)
    
    for (int y = 0; y < grid.height; ++y) {
        for (int x = 0; x < grid.width; ++x) {
            // Get the tile from the grid (use const reference to avoid copy)
            const Tile& tile = grid.tiles[y * grid.width + x];
            
            // Start with the tile's actual color
            float r = tile.r;
            float g = tile.g;
            float b = tile.b;
            
            // Override color for player position
            if (x == grid.playerX && y == grid.playerY) {
                r = 1.0f;  // Red for player
                g = 0.0f;
                b = 0.0f;
            }
            
            float left = -1.0f + x * tileSize;
            float right = left + tileSize;
            float bottom = -1.0f + y * tileSize;
            float top = bottom + tileSize;
            
            // Push the vertices for the current tile
            // Bottom Left
            vertices.push_back(left);  vertices.push_back(bottom);  
            vertices.push_back(r); vertices.push_back(g); vertices.push_back(b);
            
            // Bottom Right
            vertices.push_back(right); vertices.push_back(bottom);  
            vertices.push_back(r); vertices.push_back(g); vertices.push_back(b);
            
            // Top Right
            vertices.push_back(right); vertices.push_back(top);     
            vertices.push_back(r); vertices.push_back(g); vertices.push_back(b);
            
            // Top Left
            vertices.push_back(left);  vertices.push_back(top);     
            vertices.push_back(r); vertices.push_back(g); vertices.push_back(b);
        }
    }
}

void generateIndices(const Grid& grid, std::vector<unsigned int>& indices) {
    indices.clear();
    
    if (grid.width == 0 || grid.height == 0) {
        return;
    }
    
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
    
    printf("Mesh setup complete with %zu vertices, %d indices\n", vertices.size(), buffers.count);
}

void updateMesh(OpenGLBuffers& buffers, const Grid& grid) {
    if (grid.width == 0 || grid.height == 0 || grid.tiles == NULL) {
        printf("Warning: Cannot update mesh - grid is empty\n");
        return;
    }
    
    std::vector<float> vertices;
    generateVertices(grid, vertices);
    
    if (vertices.empty()) {
        printf("Warning: No vertices generated for mesh\n");
        return;
    }
    
    // Debug: Print player position to confirm updates
    static int updateCount = 0;
    updateCount++;
    if (updateCount % 10 == 0) {
        printf("Updating mesh #%d: player at (%d,%d), %zu vertices\n", 
               updateCount, grid.playerX, grid.playerY, vertices.size());
    }
    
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
