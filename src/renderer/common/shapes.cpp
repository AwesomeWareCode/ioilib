#include <cmath>
#include <ioilib/renderer.hpp>
#include <ioilib/utils/print.hpp>

void Renderer::draw_line(Vec2 from, Vec2 to, Color color) {
  /* todo */
};
void Renderer::draw_circle(Vec2 point, float radius, Color color) {
  float sx = std::sin(0) * radius;
  float sy = std::cos(0) * radius;
  float th = acosf(2 * powf(1 - 0.5 / radius, 2) - 1);

  for (int i = 0; i < 360; i++) {
    float x = std::sin(i) * radius;
    float y = std::cos(i) * radius;
    float x2 = std::sin(i + th) * radius;
    float y2 = std::cos(i + th) * radius;

    draw_polygon(
        std::vector<Renderer::PolygonDrawPoint>{
            Renderer::PolygonDrawPoint{.vec = Vec2(point.x + x, point.y + y),
                                       .color = color},
            Renderer::PolygonDrawPoint{.vec = Vec2(point.x + x2, point.y + y2),
                                       .color = color},
            Renderer::PolygonDrawPoint{.vec = Vec2(point.x, point.y),
                                       .color = color},
        },
        {0, 1, 2});
  }
};
void Renderer::draw_rectangle(Rectangle bounds, Color color) {
  draw_polygon(
      std::vector<Renderer::PolygonDrawPoint>{
          Renderer::PolygonDrawPoint{.vec = Vec2(bounds.x, bounds.y),
                                     .color = color},
          Renderer::PolygonDrawPoint{
              .vec = Vec2(bounds.x + bounds.width, bounds.y), .color = color},
          Renderer::PolygonDrawPoint{
              .vec = Vec2(bounds.x, bounds.y + bounds.height), .color = color},
          Renderer::PolygonDrawPoint{
              .vec = Vec2(bounds.x + bounds.width, bounds.y + bounds.height),
              .color = color},
      },
      {0, 1, 3, 2, 3, 0});
};
void Renderer::draw_triangle(Vec2 point_a, Vec2 point_b, Vec2 point_c,
                             Color color) {
  draw_polygon(
      std::vector<Renderer::PolygonDrawPoint>{
          Renderer::PolygonDrawPoint{.vec = point_a, .color = color},
          Renderer::PolygonDrawPoint{.vec = point_b, .color = color},
          Renderer::PolygonDrawPoint{.vec = point_c, .color = color},
      },
      {0, 1, 2});
};

void Renderer::draw_polygon(std::vector<PolygonDrawPoint> vecs,
                            std::vector<uint16_t> indices) {
  TextureOptions opts = TextureOptions();
  opts.texture = nullptr;
  opts.source = Rectangle(0, 0, 32, 32);
  opts.dest = Rectangle(0, 0, 32, 32);
  opts.tint = Color::white();
  opts.vecs = new std::vector(vecs);
  opts.indices = new std::vector(indices);

  draw_texture_opt(opts);
}
