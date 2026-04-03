#include "ioilib/renderer.hpp"
#include "ioilib/shader.hpp"
#include "ioilib/types.hpp"
#include <cstdio>
#include <mutex>

static char vertShader[] = R"VOGON(
#version 450
layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec4 inColor;
layout(location = 2) in vec2 inTexCoord;
layout(location = 0) out vec4 fragColor;
layout(location = 1) out vec2 fragTexCoord;
layout(binding = 2) uniform UniformBufferObject {mat4 projMatrix;} ubo;
void main() {
    gl_Position = vec4(inPosition.xy, 0.5, 1.0) * ubo.projMatrix;
    fragColor = inColor;
    fragTexCoord = inTexCoord;
}
)VOGON";

static char fragShader[] = R"VOGON(
#version 450
layout(location = 0) out vec4 outColor;
layout(location = 0) in vec4 fragColor;
layout(location = 1) in vec2 fragTexCoord;
layout(binding = 0) uniform sampler2D texSampler;
void main() {
    vec2 texCoord = fragTexCoord;
    outColor = texture(texSampler, texCoord) * fragColor;
}
)VOGON";

static Shader *gShader;
static std::mutex gMutex;

static Shader *init_and_get(Renderer *);
static Shader *get(Renderer *);

typedef Shader *(*shaderGetFuncSig)(Renderer *);
static shaderGetFuncSig shaderGetFunc = init_and_get;

std::string Shader::default_frag() { return fragShader; }
std::string Shader::default_vert() { return vertShader; }

static Shader *init_and_get(Renderer *r) {
  gMutex.lock();
  gShader = ShaderBuilder().build(r);
  gMutex.unlock();
  shaderGetFunc = get;
  return gShader;
};
static Shader *get(Renderer *r) { return gShader; };

Shader *Renderer::default_shader() { return shaderGetFunc(this); }
