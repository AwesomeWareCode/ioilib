
#include "opengl.hpp"
#include <ioilib/utils/panic.hpp>

Shader *GLRenderer::shader_from_builder(class ShaderBuilder *builder) {
  auto glshader = new GLShader();
  int success = 0;
  char infoLog[512];

  glshader->vert = glCreateShader(GL_VERTEX_SHADER);
  auto vertsource = builder->mVertShader.c_str();
  glShaderSource(glshader->vert, 1, &vertsource, NULL);
  glCompileShader(glshader->vert);
  glGetShaderiv(glshader->vert, GL_COMPILE_STATUS, &success);
  if (!success) {
    printf("vert failure\n");
    glGetShaderInfoLog(glshader->vert, 512, NULL, infoLog);
    panic("Vertex Shader Compilation failed:\n{}", infoLog);
  };

  glshader->frag = glCreateShader(GL_FRAGMENT_SHADER);
  auto fragsource = builder->mFragShader.c_str();

  glShaderSource(glshader->frag, 1, &fragsource, NULL);
  glCompileShader(glshader->frag);
  glGetShaderiv(glshader->frag, GL_COMPILE_STATUS, &success);
  if (!success) {
    printf("frag failure\n");
    glGetShaderInfoLog(glshader->frag, 512, NULL, infoLog);
    panic("Fragment Shader Compilation failed:\n{}", infoLog);
  };

  glshader->program = glCreateProgram();

  glAttachShader(glshader->program, glshader->vert);
  glAttachShader(glshader->program, glshader->frag);

  glBindAttribLocation(glshader->program, 0, "inPosition");
  glBindAttribLocation(glshader->program, 1, "inColor");
  glBindAttribLocation(glshader->program, 2, "inTexCoord");
  glLinkProgram(glshader->program);
  glGetProgramiv(glshader->program, GL_LINK_STATUS, &success);
  if (!success) {
    glGetProgramInfoLog(glshader->program, 512, NULL, infoLog);
    panic("Shader Linkage failed:\n{}", infoLog);
  }

  glDeleteShader(glshader->vert);
  glDeleteShader(glshader->frag);

  glUseProgram(glshader->program);
  glUniform1i(0, 0);

  return glshader;
};
