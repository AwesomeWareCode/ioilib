#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include <mutex>
#include <string>

extern std::string vertShader;

std::string fragShaderFont =
    "#version 450\n"
    "layout(location = 0) out vec4 outColor;\n"
    "layout(location = 0) in vec3 fragColor;\n"
    "layout(location = 1) in vec2 fragTexCoord;\n"
    "layout(binding = 0) uniform sampler2D texSampler;\n"
    "void main() {\n"
    "  vec2 texCoord = fragTexCoord;\n"
    "  outColor = texture(texSampler, texCoord).rrrr;\n"
    "}\n";

Shader *gShaderFS;
std::mutex gMutexFS;

Shader *init_and_get_fs(Renderer *);
Shader *get_fs(Renderer *);

typedef Shader *(*shaderGetFuncSig)(Renderer *);
shaderGetFuncSig shaderGetFuncFS = init_and_get_fs;

Shader *default_shader_font(Renderer *r) { return shaderGetFuncFS(r); }

Shader *init_and_get_fs(Renderer *r) {
  gMutexFS.lock();
  gShaderFS = r->load_shader(vertShader, fragShaderFont);
  gMutexFS.unlock();
  return gShaderFS;
};
Shader *get_fs(Renderer *r) { return gShaderFS; };