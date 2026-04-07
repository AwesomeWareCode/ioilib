#include "ioilib/renderer.hpp"
#include "ioilib/shader.hpp"
#include "ioilib/types.hpp"
#include <mutex>

#ifdef IOILIB_WEB
#define LOC(l)
#define BIND(l)
#define VERSION "#version 300 es"
#else
#define LOC(l) "layout(location = " #l ") "
#define BIND(l) "layout(binding = " #l ") "
#define VERSION "#version 450"
#endif

static char vertShader[] = VERSION R"VOGON(
precision mediump float;

)VOGON" LOC(0) R"VOGON( in vec3 inPosition;
)VOGON" LOC(1) R"VOGON( in vec4 inColor;
)VOGON" LOC(2) R"VOGON( in vec2 inTexCoord;
)VOGON" LOC(0) R"VOGON( out vec4 fragColor;
)VOGON" LOC(1) R"VOGON( out vec2 fragTexCoord;
)VOGON" BIND(2) R"VOGON( uniform ProjMatrixUBO {mat4 projMatrix;};
void main() {
    gl_Position = vec4(inPosition.xy, 0.5, 1.0) * projMatrix;
    fragColor = inColor;
    fragTexCoord = inTexCoord;
}
)VOGON";

static char fragShader[] = VERSION R"VOGON(
precision mediump float;

)VOGON" LOC(0) R"VOGON( out vec4 outColor;
)VOGON" LOC(0) R"VOGON( in vec4 fragColor;
)VOGON" LOC(1) R"VOGON( in vec2 fragTexCoord;
)VOGON" BIND(0) R"VOGON( uniform sampler2D texSampler;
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
  auto builder = ShaderBuilder();
  gShader = builder.build(r);
  gMutex.unlock();
  shaderGetFunc = get;
  return gShader;
};
static Shader *get(Renderer *r) { return gShader; };

Shader *Renderer::default_shader() { return shaderGetFunc(this); }
