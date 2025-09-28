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
ShaderBuilder &ShaderBuilder::variable(std::string key, Variable value) {
  this->mVariables.insert_or_assign(key, value);
  return *this;
};

IOILIB_EXPORT Shader *ShaderBuilder::build(Renderer *renderer) {
  return renderer->shader_from_builder(*this);
};
