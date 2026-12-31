#include <ioilib/renderer.hpp>
#include <ioilib/shader.hpp>
#include <ioilib/types.hpp>
#include <mutex>
#include <unordered_map>

#if defined(IOILIB_WEB) || defined(IOILIB_USE_WGPU)
static char vertShader[] = R"VOGON(#version 450

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec4 inColor;
layout(location = 2) in vec2 inTexCoord;
layout(location = 0) out vec4 fragColor;
layout(location = 1) out vec2 fragTexCoord;
layout(binding = 2) uniform ProjMatrixUBO {mat4 projMatrix;};
void main() {
    gl_Position = vec4(inPosition.xy, 0.5, 1.0) * projMatrix;
    fragColor = inColor;
    fragTexCoord = inTexCoord;
}
)VOGON";

static char fragShader[] = R"VOGON(#version 450

layout(location = 0) out vec4 outColor;
layout(location = 0) in vec4 fragColor;
layout(location = 1) in vec2 fragTexCoord;
layout(set = 0, binding = 0) uniform texture2D tex;
layout(set = 0, binding = 1) uniform sampler samp;
void main() {
    vec2 texCoord = fragTexCoord;
    outColor = texture(sampler2D(tex, samp), texCoord) * fragColor;
}
)VOGON";
#else
static char vertShader[] = R"VOGON(#version 450

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec4 inColor;
layout(location = 2) in vec2 inTexCoord;
layout(location = 0) out vec4 fragColor;
layout(location = 1) out vec2 fragTexCoord;
layout(binding = 2) uniform ProjMatrixUBO {mat4 projMatrix;};
void main() {
    gl_Position = vec4(inPosition.xy, 0.5, 1.0) * projMatrix;
    fragColor = inColor;
    fragTexCoord = inTexCoord;
}
)VOGON";

static char fragShader[] = R"VOGON(#version 450

layout(location = 0) out vec4 outColor;
layout(location = 0) in vec4 fragColor;
layout(location = 1) in vec2 fragTexCoord;
layout(binding = 0) uniform sampler2D texSampler;
void main() {
    vec2 texCoord = fragTexCoord;
    outColor = texture(texSampler, texCoord) * fragColor;
}
)VOGON";
#endif

static std::unordered_map<Renderer *, Shader *> gShaders;
static std::mutex gMutex;

std::string Shader::default_frag() { return fragShader; }
std::string Shader::default_vert() { return vertShader; }

Shader *Renderer::default_shader() {
  std::lock_guard<std::mutex> lock(gMutex);
  auto it = gShaders.find(this);
  if (it != gShaders.end()) {
    return it->second;
  }
  auto builder = ShaderBuilder();
  auto shader = builder.build(this);
  gShaders[this] = shader;
  return shader;
}
