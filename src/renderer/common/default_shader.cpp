#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include <mutex>

std::string vertShader = "#version 450\n"
                         "layout(location = 0) in vec2 inPosition;\n"
                         "layout(location = 1) in vec3 inColor;\n"
                         "layout(location = 2) in vec2 inTexCoord;\n"
                         "layout(location = 0) out vec3 fragColor;\n"
                         "layout(location = 1) out vec2 fragTexCoord;\n"
                         "void main() {\n"
                         "  gl_Position = vec4(inPosition, 0.0, 1.0);\n"
                         "  fragColor = inColor;\n"
                         "  fragTexCoord = inTexCoord;\n"
                         "}";

std::string fragShader = "#version 450\n"
                         "layout(location = 0) out vec4 outColor;\n"
                         "layout(location = 0) in vec3 fragColor;\n"
                         "layout(location = 1) in vec2 fragTexCoord;\n"
                         "layout(binding = 0) uniform sampler2D texSampler;\n"
                         "void main() {\n"
                         "  vec2 texCoord = fragTexCoord;\n"
                         "  outColor = texture(texSampler, texCoord);\n"
                         "}\n";

Shader *gShader;
std::mutex gMutex;

Shader *init_and_get(Renderer *);
Shader *get(Renderer *);

typedef Shader *(*shaderGetFuncSig)(Renderer *);
shaderGetFuncSig shaderGetFunc = init_and_get;

Shader *Renderer::default_shader() { return shaderGetFunc(this); }

Shader *init_and_get(Renderer *r) {
  gMutex.lock();
  gShader = r->load_shader(vertShader, fragShader);
  gMutex.unlock();
  return gShader;
};
Shader *get(Renderer *r) { 
  gMutex.lock();
  Shader * s = gShader;
  gMutex.unlock();
  return s; 
};
