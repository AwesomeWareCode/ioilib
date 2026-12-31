#include "ioilib/shader.hpp"
#include "ioilib/types.hpp"
#include "ioilib/window.hpp"
#include <chrono>
#include <filesystem>
#include <ioilib/utils/panic.hpp>

// clang-format off
static const std::vector<std::array<uint8_t, 32>> spheres = {
    {{2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2}}, // 00
    {{2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2}}, // 01
    {{2,2,0,0,0,0,0,0,0,0,0,0,0,0,3,3,3,3,0,0,0,0,0,0,0,0,0,0,0,0,2,2}}, // 02
    {{2,2,0,0,0,0,0,0,0,0,0,0,0,0,3,3,3,3,0,0,0,0,0,0,0,0,0,0,0,0,2,2}}, // 03
    {{2,2,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,2,2}}, // 04
    {{2,2,0,0,1,1,1,1,0,1,1,0,0,0,3,3,3,3,0,0,0,1,1,0,1,1,1,1,0,0,2,2}}, // 05
    {{2,2,0,0,1,1,1,1,0,1,1,0,0,0,3,3,3,3,0,0,0,1,1,0,1,1,1,1,0,0,2,2}}, // 06
    {{2,2,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,2,2}}, // 07
    {{2,2,0,0,0,0,0,0,0,0,0,0,0,0,3,3,3,3,0,0,0,0,0,0,0,0,0,0,0,0,2,2}}, // 08
    {{2,2,0,0,0,0,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,0,0,0,0,0,0,0,0,0,2,2}}, // 09
    {{2,2,0,0,0,0,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,0,0,0,0,0,0,0,0,0,2,2}}, // 10
    {{2,2,0,3,1,3,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,0,0,0,3,1,3,0,0,0,2,2}}, // 11
    {{2,2,0,3,1,3,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,0,0,0,3,1,3,0,0,0,2,2}}, // 12
    {{2,2,0,3,1,3,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,0,0,0,3,1,3,0,0,0,2,2}}, // 13
    {{2,2,0,3,1,3,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,0,0,0,3,1,3,0,0,0,2,2}}, // 14
    {{2,2,0,3,1,3,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,0,0,0,3,1,3,0,0,0,2,2}}, // 15
    {{2,2,0,3,1,3,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,0,0,0,3,1,3,0,0,0,2,2}}, // 16
    {{2,2,0,3,1,3,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,0,0,0,3,1,3,0,0,0,2,2}}, // 17
    {{2,2,0,3,1,3,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,0,0,0,3,1,3,0,0,0,2,2}}, // 18
    {{2,2,0,3,1,3,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,0,0,0,3,1,3,0,0,0,2,2}}, // 19
    {{2,2,0,3,1,3,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,0,0,0,3,1,3,0,0,0,2,2}}, // 20
    {{2,2,0,0,0,0,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,0,0,0,0,0,0,0,0,0,2,2}}, // 21
    {{2,2,0,0,0,0,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,0,0,0,0,0,0,0,0,0,2,2}}, // 22
    {{2,2,0,0,0,0,0,0,0,0,0,0,0,0,3,3,3,3,0,0,0,0,0,0,0,0,0,0,0,0,2,2}}, // 23
    {{2,2,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,2,2}}, // 24
    {{2,2,0,0,1,1,1,1,0,1,1,0,0,0,3,3,3,3,0,0,0,1,1,0,1,1,1,1,0,0,2,2}}, // 25
    {{2,2,0,0,1,1,1,1,0,1,1,0,0,0,3,3,3,3,0,0,0,1,1,0,1,1,1,1,0,0,2,2}}, // 26
    {{2,2,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,2,2}}, // 27
    {{2,2,0,0,0,0,0,0,0,0,0,0,0,0,3,3,3,3,0,0,0,0,0,0,0,0,0,0,0,0,2,2}}, // 28
    {{2,2,0,0,0,0,0,0,0,0,0,0,0,0,3,3,3,3,0,0,0,0,0,0,0,0,0,0,0,0,2,2}}, // 29
    {{2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2}}, // 30
    {{2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2}}  // 31
};
// clang-format on

#if 0
static char fragShader[] = R"VOGON(#version 300 es
precision highp float;
precision highp int;

layout(location = 0) out vec4 outColor;

in vec4 fragColor;
in vec2 fragTexCoord;

layout(std140) uniform UniformBufferObject {
    float timer;
} ubo;

vec3 permute(vec3 x) { return mod(((x*34.0)+1.0)*x, 289.0); }

float snoise(vec2 v){
  const vec4 C = vec4(0.211324865405187, 0.366025403784439,
           -0.577350269189626, 0.024390243902439);
  vec2 i  = floor(v + dot(v, C.yy) );
  vec2 x0 = v -   i + dot(i, C.xx);
  vec2 i1;
  i1 = (x0.x > x0.y) ? vec2(1.0, 0.0) : vec2(0.0, 1.0);
  vec4 x12 = x0.xyxy + C.xxzz;
  x12.xy -= i1;
  i = mod(i, 289.0);
  vec3 p = permute( permute( i.y + vec3(0.0, i1.y, 1.0 ))
  + i.x + vec3(0.0, i1.x, 1.0 ));
  vec3 m = max(0.5 - vec3(dot(x0,x0), dot(x12.xy,x12.xy),
    dot(x12.zw,x12.zw)), 0.0);
  m = m*m ;
  m = m*m ;
  vec3 x = 2.0 * fract(p * C.www) - 1.0;
  vec3 h = abs(x) - 0.5;
  vec3 ox = floor(x + 0.5);
  vec3 a0 = x - ox;
  m *= 1.79284291400159 - 0.85373472095314 * ( a0*a0 + h*h );
  vec3 g;
  g.x  = a0.x  * x0.x  + h.x  * x0.y;
  g.yz = a0.yz * x12.xz + h.yz * x12.yw;
  return 130.0 * dot(m, g);
}

void main() {
    vec2 texCoord = fragTexCoord;
    float red = snoise((texCoord*1.)+vec2(ubo.timer,ubo.timer));
    float green = snoise((texCoord*2.)+vec2(ubo.timer,ubo.timer));
    float blue = snoise((texCoord*4.)+vec2(ubo.timer,ubo.timer));
    outColor = vec4(red,green,blue,1);
}
)VOGON";
#else
static char fragShader[] = R"VOGON(
#version 450
layout(location = 0) out vec4 outColor;
layout(location = 0) in vec4 fragColor;
layout(location = 1) in vec2 fragTexCoord;

layout(binding = 1) uniform UniformBufferObject {
    double timer;
} ubo;

vec3 permute(vec3 x) { return mod(((x*34.0)+1.0)*x, 289.0); }

float snoise(vec2 v){
  const vec4 C = vec4(0.211324865405187, 0.366025403784439,
           -0.577350269189626, 0.024390243902439);
  vec2 i  = floor(v + dot(v, C.yy) );
  vec2 x0 = v -   i + dot(i, C.xx);
  vec2 i1;
  i1 = (x0.x > x0.y) ? vec2(1.0, 0.0) : vec2(0.0, 1.0);
  vec4 x12 = x0.xyxy + C.xxzz;
  x12.xy -= i1;
  i = mod(i, 289.0);
  vec3 p = permute( permute( i.y + vec3(0.0, i1.y, 1.0 ))
  + i.x + vec3(0.0, i1.x, 1.0 ));
  vec3 m = max(0.5 - vec3(dot(x0,x0), dot(x12.xy,x12.xy),
    dot(x12.zw,x12.zw)), 0.0);
  m = m*m ;
  m = m*m ;
  vec3 x = 2.0 * fract(p * C.www) - 1.0;
  vec3 h = abs(x) - 0.5;
  vec3 ox = floor(x + 0.5);
  vec3 a0 = x - ox;
  m *= 1.79284291400159 - 0.85373472095314 * ( a0*a0 + h*h );
  vec3 g;
  g.x  = a0.x  * x0.x  + h.x  * x0.y;
  g.yz = a0.yz * x12.xz + h.yz * x12.yw;
  return 130.0 * dot(m, g);
}

void main() {
    vec2 texCoord = fragTexCoord;
    float red = snoise((texCoord*1.)+vec2(ubo.timer,ubo.timer));
    float green = snoise((texCoord*2.)+vec2(ubo.timer,ubo.timer));
    float blue = snoise((texCoord*4.)+vec2(ubo.timer,ubo.timer));
    outColor = vec4(red,green,blue,1);
}
)VOGON";
#endif

int main(int argc, char **argv) {
  static float bgTimer = 0.0;
  static float textTimer = 0.0;
  static auto cameraX = 0, cameraY = 0;

  static auto win =
      WindowBuilder::init().width(640).height(480).resizable().build(
          "ioilib test");

  static auto renderer = win->get_renderer(0);
  renderer->set_shader(renderer->default_shader());

  static auto framebuffer = renderer->load_texture_blank(640, 480);

  static auto background = renderer->load_texture_blank(640, 480);
  background->set_shader(ShaderBuilder()
                             .frag_shader(fragShader)
                             .variable(&bgTimer)
                             .build(renderer));

  std::filesystem::path assetsDir;
  if (std::filesystem::exists("assets")) {
    assetsDir = "assets";
  } else if (std::filesystem::exists(std::filesystem::path("..") / "assets")) {
    assetsDir = std::filesystem::path("..") / "assets";
  } else if (std::filesystem::exists(
                 std::filesystem::path("ioilib_test_program") / "assets")) {
    assetsDir = std::filesystem::path("ioilib_test_program") / "assets";
  } else if (std::filesystem::exists(
                 std::filesystem::path("..") /
                 std::filesystem::path("ioilib_test_program") / "assets")) {
    assetsDir = std::filesystem::path("..") /
                std::filesystem::path("ioilib_test_program") / "assets";
  } else {
    panic("neither assets, ../assets, ioilib_test_program/assets, or "
          "ioilib_test_program/assets found");
  }

  auto sphereTex = renderer->load_texture((assetsDir / "spheres.png").string());
  static auto texOptions = Renderer::TextureOptions{
      .texture = sphereTex,
      .source = sphereTex->bounding_box(),
      .dest = Rectangle(0, 0, 32, 32),
      .tint = Color::white(),
      .flippedX = false,
      .flippedY = false,
      .origin = Vec2(0, 0),
      .rotation = 0.0,
  };
  texOptions.source.height = 32;

#ifndef IOILIB_WEB
  auto audio_context = AudioContext::create();
  auto audio =
      audio_context->load_sound_from_file(assetsDir / "layover.mp3", 2, 44100);
  audio.play();

#endif

  static auto time = std::chrono::system_clock::now();

  win->loop([]() {
    win->prepare();

    auto curTime = std::chrono::system_clock::now();
#ifdef IOILIB_WEB
    if ((curTime - time).count() >= 10000) {
#else
    if ((curTime - time).count() >= 10000000) {
#endif
      cameraY += 1;
      cameraX += 1;
#ifdef IOILIB_WEB
      bgTimer += 0.1;
#else
      bgTimer -= 0.001;
#endif
      time = std::chrono::system_clock::now();
    }

    renderer->begin_rendering();

    /* for testing sake */
    renderer->clear_background(Color::red());

    renderer->draw_texture(background, background->bounding_box(),
                           background->bounding_box(), Color::white());

    for (int y = 0; y < 480; y++) {
      for (int x = 0; x < 640; x++) {
        texOptions.dest.x = (x * 32) - cameraY;
        texOptions.dest.y = (y * 32) - cameraX;

        if (texOptions.dest.x < -32 || texOptions.dest.x >= 640 + 32) {
          continue;
        }
        if (texOptions.dest.y < -32 || texOptions.dest.y >= 480 + 32) {
          continue;
        }

        int _y = y % 32;
        int _x = x % 32;

        if (_y >= spheres.size()) {
          _y = spheres.size() - 1;
        }

        bool doDraw = true;

        switch (spheres.at(_y).at(_x)) {
        case 1:
          texOptions.source.y = 0;
          break;
        case 2:
          texOptions.source.y = 32;
          break;
        case 3:
          texOptions.source.y = 64;
          break;
        default:
          doDraw = false;
        };

        if (doDraw) {
          renderer->draw_texture_opt(texOptions);
        }
      }
    }

    renderer->end_rendering();

    win->finish();
  });
}
