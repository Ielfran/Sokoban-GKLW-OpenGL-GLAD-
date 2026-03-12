#include <glad/glad.h>
#include "utility.h"
#include <iostream>

void checkCompileErrors(unsigned int shader, int type) {
    int success;
    char infoLog[1024];
    
    if (type == 1) { // Program
        glGetProgramiv(shader, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(shader, 1024, NULL, infoLog);
            std::cerr << "ERROR::PROGRAM_LINKING_ERROR\n" << infoLog << std::endl;
        }
    } else { // Shader
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(shader, 1024, NULL, infoLog);
            std::cerr << "ERROR::SHADER_COMPILATION_ERROR\n" << infoLog << std::endl;
        }
    }
}
