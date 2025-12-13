#include "ioilib/renderer.hpp"
#include "ioilib/shader.hpp"

ShaderBuilder::ShaderBuilder() {};
ShaderBuilder &ShaderBuilder::vert_shader(std::string val) {
  this->mVertShader = val;
  return *this;
};
ShaderBuilder &ShaderBuilder::frag_shader(std::string val) {
  this->mFragShader = val;
  return *this;
};
ShaderBuilder &ShaderBuilder::variable(Variable value) {
  this->mVariables.push_back(value);
  return *this;
};

IOILIB_EXPORT Shader *ShaderBuilder::build(Renderer *renderer) {
  if (mFragShader.empty()) {
    mFragShader = Shader::default_frag();
  }
  if (mVertShader.empty()) {
    mVertShader = Shader::default_vert();
  }
  return renderer->shader_from_builder(*this);
};
