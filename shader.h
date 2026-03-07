#ifndef SHADER_H
#define SHADER_H

#include <stdint.h>

typedef struct {
    unsigned int id;
} ShaderProgram;

ShaderProgram shader_create(const char* vsPath, const char* fsPath);
void shader_use(ShaderProgram s);
void shader_set_float(ShaderProgram s, const char* name, float v);
void shader_destroy(ShaderProgram* s);

#endif
