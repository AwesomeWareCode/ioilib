#include "ioilib/renderer.hpp"
#include "ioilib/shader.hpp"
#include "ioilib/types.hpp"
#include <cstdio>
#include <mutex>

static char vertShader[] = R"VOGON(
struct VIn {
    @location(0) pos: vec3<f32>,
    @location(1) col: vec4<f32>,
    @location(2) texCoord: vec2<f32>,
}
struct VOut {
    @location(0) color: vec4<f32>,
    @location(1) texCoord: vec2<f32>,
    @builtin(position) position: vec4<f32>,
}
@group(0) @binding(0)
var tex_Sampler: sampler;

@group(0) @binding(1)
var tex: texture_2d<f32>;

@vertex fn vert(in: VIn) -> VOut {
    return VOut(in.col, in.texCoord, vec4<f32>(in.pos.xy, 0.5, 1.0));
}

@fragment fn frag(in: VOut) -> @location(0) vec4<f32> {
    return textureSample(tex, tex_Sampler, in.texCoord) * in.color;
}

)VOGON";

static Shader *gShader;
static std::mutex gMutex;

static Shader *init_and_get(Renderer *);
static Shader *get(Renderer *);

typedef Shader *(*shaderGetFuncSig)(Renderer *);
static shaderGetFuncSig shaderGetFunc = init_and_get;

std::string Shader::default_frag() { return vertShader; }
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
