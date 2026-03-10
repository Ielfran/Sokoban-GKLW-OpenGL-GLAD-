#include "level.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>

std::vector<LevelData> LEVELS;  // Changed to vector
int LEVEL_COUNT = 0;

static char* readLine(FILE* file)
{
    if (!file) return NULL;

    int capacity = 128;
    char* buffer = (char*)malloc(capacity);
    if (!buffer) return NULL;

    int pos = 0;
    int c;

    while ((c = fgetc(file)) != EOF && c != '\n') {
        if (pos + 1 >= capacity) {
            capacity *= 2;
            char* newBuffer = (char*)realloc(buffer, capacity);
            if (!newBuffer) {
                free(buffer);
                return NULL;
            }
            buffer = newBuffer;
        }
        buffer[pos++] = (char)c;
    }

    if (pos == 0 && c == EOF) {
        free(buffer);
        return NULL;
    }

    buffer[pos] = '\0';
    return buffer;
}

int loadLevelFromFile(const char* filename, LevelData* levelData)
{
    if (!filename || !levelData) return 0;

    FILE* file = NULL;
    if (fopen_s(&file, filename, "r") != 0 || !file) {  // Fixed: "r" instead of 'r'
        fprintf(stderr, "failed to open level file: %s\n", filename);
        return 0;
    }

    char** lines = NULL;
    int lineCount = 0;
    int maxWidth = 0;
    int capacity = 10;

    lines = (char**)malloc(sizeof(char*) * capacity);
    if (!lines) {
        fclose(file);
        return 0;
    }

    char* line;
    while ((line = readLine(file)) != NULL) {
        // Skip empty lines
        if (strlen(line) == 0) {
            free(line);
            continue;
        }
        
        // Resize array if needed
        if (lineCount >= capacity) {
            capacity *= 2;
            char** newLines = (char**)realloc(lines, sizeof(char*) * capacity);
            if (!newLines) {
                for (int i = 0; i < lineCount; i++) free(lines[i]);
                free(lines);
                fclose(file);
                return 0;
            }
            lines = newLines;
        }
        
        lines[lineCount] = line;
        
        int len = (int)strlen(line);
        if (len > maxWidth) maxWidth = len;
        
        lineCount++;
    }
    
    fclose(file);
    
    if (lineCount == 0) {
        fprintf(stderr, "Level file is empty: %s\n", filename);
        free(lines);
        return 0;
    }
    
    // Create level data
    int height = lineCount;
    int width = maxWidth;
    
    // Allocate array of strings for level data
    const char** levelArray = (const char**)malloc(sizeof(char*) * height);
    if (!levelArray) {
        for (int i = 0; i < lineCount; i++) free(lines[i]);
        free(lines);
        return 0;
    }
    
    // Pad each line to maxWidth with spaces
    for (int y = 0; y < height; y++) {
        char* paddedLine = (char*)malloc(width + 1);
        if (!paddedLine) {
            for (int i = 0; i < y; i++) free((void*)levelArray[i]);
            free(levelArray);
            for (int i = 0; i < lineCount; i++) free(lines[i]);
            free(lines);
            return 0;
        }
        
        // Copy original line
        strcpy_s(paddedLine, width + 1, lines[y]);
        
        // Pad with spaces
        for (int x = (int)strlen(lines[y]); x < width; x++) {
            paddedLine[x] = ' ';
        }
        paddedLine[width] = '\0';
        
        levelArray[y] = paddedLine;
    }
    
    // Free temporary lines
    for (int i = 0; i < lineCount; i++) free(lines[i]);
    free(lines);
    
    levelData->data = levelArray;
    levelData->width = width;
    levelData->height = height;
    
    printf("Loaded level from %s: %dx%d\n", filename, width, height);
    
    // Print the level for verification
    for (int y = 0; y < height; y++) {
        printf("%s\n", levelData->data[y]);
    }

    return 1;
}

void freeLevelData(LevelData* levelData)
{
    if (levelData && levelData->data) {
        for (int y = 0; y < levelData->height; y++) {
            free((void*)levelData->data[y]);
        }
        free((void*)levelData->data);
        levelData->data = NULL;
        levelData->width = 0;
        levelData->height = 0;    
    }
}

int loadAllLevels(const char* folderPath)
{
    cleanupLevels();

    int maxLevels = 20;
    std::vector<LevelData> tempLevels;  // Use vector instead of raw array
    
    for (int i = 1; i <= maxLevels; i++) {
        char filename[256];
        sprintf_s(filename, sizeof(filename), "%s/level%d.txt", folderPath, i);

        FILE* testFile = NULL;
        if (fopen_s(&testFile, filename, "r") == 0 && testFile) {
            fclose(testFile);
            
            LevelData levelData = {0};
            
            if (loadLevelFromFile(filename, &levelData)) {
                printf("Loaded level %d\n", i);
                tempLevels.push_back(levelData);
            }
        } else {
            // Stop if we don't find level1.txt
            if (i == 1) {
                fprintf(stderr, "No level files found in %s\n", folderPath);
                return 0;
            }
            break;
        }
    }
    
    if (tempLevels.empty()) {
        fprintf(stderr, "No levels loaded\n");
        return 0;
    }
    
    // Transfer to global LEVELS vector
    LEVELS = tempLevels;
    LEVEL_COUNT = (int)LEVELS.size();
    
    printf("Total levels loaded: %d\n", LEVEL_COUNT);
    return LEVEL_COUNT;
}

void cleanupLevels(void)
{
    for (LevelData& level : LEVELS) {
        freeLevelData(&level);
    }
    LEVELS.clear();
    LEVEL_COUNT = 0;
}
