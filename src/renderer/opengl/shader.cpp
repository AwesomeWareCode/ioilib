#include "glad/glad_funcs_web.h"

#include "glad/glad.h"
#include "opengl.hpp"
#include <ioilib/utils/panic.hpp>

Shader *GLRenderer::shader_from_builder(class ShaderBuilder *builder) {
  auto glshader = new GLShader();
  int success = 0;
  char infoLog[512];

  glshader->vert = glCreateShader(GL_VERTEX_SHADER);
  auto vertsource = builder->mVertShader.c_str();
#ifdef IOILIB_WEB
  glShaderSource(glshader->vert, vertsource);
#else
  glShaderSource(glshader->vert, 1, &vertsource, NULL);
#endif
  glCompileShader(glshader->vert);
#ifndef IOILIB_WEB
  glGetShaderiv(glshader->vert, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(glshader->vert, 512, NULL, infoLog);
    panic("Vertex Shader Compilation failed:\n{}", infoLog);
  };
#else
  glGetShaderParameter(glshader->vert, GL_COMPILE_STATUS);
  if (!success) {
    glGetShaderInfoLog(glshader->vert, 512, NULL, infoLog);
    panic("Vertex Shader Compilation failed: {} {}", success, infoLog);
  };
#endif

  glshader->frag = glCreateShader(GL_FRAGMENT_SHADER);
  auto fragsource = builder->mFragShader.c_str();
#ifdef IOILIB_WEB
  glShaderSource(glshader->frag, fragsource);
#else
  glShaderSource(glshader->frag, 1, &fragsource, NULL);
#endif
  glCompileShader(glshader->frag);
#ifndef IOILIB_WEB
  glGetShaderiv(glshader->frag, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(glshader->frag, 512, NULL, infoLog);
    panic("Fragment Shader Compilation failed:\n{}", infoLog);
  };
#else
  success = glGetShaderParameter(glshader->frag, GL_COMPILE_STATUS);
  if (!success) {
    glGetShaderInfoLog(glshader->frag, 512, NULL, infoLog);
    panic("Shader Linkage failed: {}", infoLog);
  }
#endif
  glshader->program = glCreateProgram();

  glAttachShader(glshader->program, glshader->vert);
  glAttachShader(glshader->program, glshader->frag);

  glLinkProgram(glshader->program);
#ifndef IOILIB_WEB
  glGetProgramiv(glshader->program, GL_LINK_STATUS, &success);
  if (!success) {
    glGetProgramInfoLog(glshader->program, 512, NULL, infoLog);
    panic("Shader Linkage failed:\n{}", infoLog);
  }
#else
  success = glGetProgramParameter(glshader->program, GL_LINK_STATUS);
  if (!success) {
    glGetProgramInfoLog(glshader->program, 512, NULL, infoLog);
    panic("Shader Linkage failed:\n{}", infoLog);
  }
#endif

  glDeleteShader(glshader->vert);
  glDeleteShader(glshader->frag);

  glUseProgram(glshader->program);
  glUniform1i(0, 0);

  return glshader;
};
