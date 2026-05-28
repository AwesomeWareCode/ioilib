#include <ioilib/renderer.hpp>

void Renderer::draw_line(Vec2 from, Vec2 to, Color color) {
  /* todo */
};
void Renderer::draw_circle(Vec2 point, float radius, Color color) {
  /* todo */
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
      {0, 1, 2, 2, 3, 0});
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
