#include "ioilib/renderer.hpp"
#include "ioilib/shader.hpp"
#include "ioilib/types.hpp"
#include <cstdio>
#include <mutex>

static char vertShader[] = "#version 450\n"
                           "layout(location = 0) in vec3 inPosition;\n"
                           "layout(location = 1) in vec3 inColor;\n"
                           "layout(location = 2) in vec2 inTexCoord;\n"
                           "layout(location = 0) out vec3 fragColor;\n"
                           "layout(location = 1) out vec2 fragTexCoord;\n"
                           "void main() {\n"
                           "  gl_Position = vec4(inPosition.xy, 0.5, 1.0);\n"
                           "  fragColor = inColor;\n"
                           "  fragTexCoord = inTexCoord;\n"
                           "}";

static char fragShader[] =
    "#version 450\n"
    "layout(location = 0) out vec4 outColor;\n"
    "layout(location = 0) in vec3 fragColor;\n"
    "layout(location = 1) in vec2 fragTexCoord;\n"
    "layout(binding = 0) uniform sampler2D texSampler;\n"
    "void main() {\n"
    "  vec2 texCoord = fragTexCoord;\n"
    "  outColor = texture(texSampler, texCoord) * vec4(fragColor, 1.0); \n"
    "}\n";

static Shader *gShader;
static std::mutex gMutex;

static Shader *init_and_get(Renderer *);
static Shader *get(Renderer *);

typedef Shader *(*shaderGetFuncSig)(Renderer *);
static shaderGetFuncSig shaderGetFunc = init_and_get;

static Shader *init_and_get(Renderer *r) {
  gMutex.lock();
  gShader =
      ShaderBuilder().vert_shader(vertShader).frag_shader(fragShader).build(r);
  memset((void *)vertShader, 0, sizeof(vertShader));
  memset((void *)fragShader, 0, sizeof(fragShader));
  gMutex.unlock();
  shaderGetFunc = get;
  return gShader;
};
static Shader *get(Renderer *r) { return gShader; };

Shader *Renderer::default_shader() { return shaderGetFunc(this); }
