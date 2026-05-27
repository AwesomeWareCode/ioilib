use crate::gen_wrapper;

gen_wrapper!(il_shader, Shader, "Shader");

/*class ShaderBuilder {
  std::string mVertShader = "";
  std::string mFragShader = "";
  std::vector<Variable> mVariables;

  friend class VulkanRenderer;
  friend class GLRenderer;

public:
  IOILIB_EXPORT ShaderBuilder();
  IOILIB_EXPORT ShaderBuilder &vert_shader(std::string);
  IOILIB_EXPORT ShaderBuilder &frag_shader(std::string);
  IOILIB_EXPORT ShaderBuilder &variable(Variable value);

  IOILIB_EXPORT Shader *build(Renderer *renderer);
};

// Shader
class Shader {
public:
  IOILIB_EXPORT static std::string default_vert();
  IOILIB_EXPORT static std::string default_frag();
};
 */
