#include <glad/glad.h>
#define GLFW_INCLUDE_NONE
#include "utility.h"
#include "shader.h"
#include <stdio.h>
#include <stdlib.h>

static char* load_file(const char* path)
{
    if (path == NULL)
        return NULL;

    FILE* file = NULL;

    if (fopen_s(&file, path, "rb") != 0 || file == NULL)
        return NULL;

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return NULL;
    }

    long size = ftell(file);
    if (size < 0) {
        fclose(file);
        return NULL;
    }
    rewind(file);
    char* buffer = (char*)malloc((size_t)size + 1);
    if (buffer == NULL) {
        fclose(file);
        return NULL;
    }
    size_t bytes_read = fread(buffer, 1, (size_t)size, file);
    if (bytes_read != (size_t)size) {
        free(buffer);
        fclose(file);
        return NULL;
    }
    buffer[size] = '\0';
    fclose(file);
    return buffer;
}

static GLuint compile(GLenum type, const char* src)
{
  GLuint s = glCreateShader(type);
  glShaderSource(s, 1, &src, NULL);
  glCompileShader(s);
  return s;
}

ShaderProgram shader_create(const char* vsPath, const char* fsPath)
{
  char* vsSrc = load_file(vsPath);
  if (!vsSrc) {
      fprintf(stderr, "Failed to load vertex shader: %s\n", vsPath);
      exit(EXIT_FAILURE);
  }

  char* fsSrc = load_file(fsPath);
  if (!fsSrc) {
      fprintf(stderr, "Failed to load fragment shader: %s\n", fsPath);
      free(vsSrc);
      exit(EXIT_FAILURE);
  }
  GLuint vs = compile(GL_VERTEX_SHADER, vsSrc);
  GLuint fs = compile(GL_FRAGMENT_SHADER, fsSrc);

  ShaderProgram p;
  p.id = glCreateProgram();
  glAttachShader(p.id, vs);
  glAttachShader(p.id, fs);
  glLinkProgram(p.id);
  
  checkCompileErrors(p.id, 1);

  glDeleteShader(vs);
  glDeleteShader(fs);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  free(vsSrc);
  free(fsSrc);
  return p;
}

void shader_use(ShaderProgram s)
{
  glUseProgram(s.id);
}

void shader_set_float(ShaderProgram s, const char* name, float v)
{
  glUniform1f(glGetUniformLocation(s.id, name), v);
}

void shader_destroy(ShaderProgram* s)
{
  glDeleteProgram(s->id);
}
