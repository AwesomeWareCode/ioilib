#pragma once

#include <ioilib/types.hpp>

// A Vertex is exactly what you think it is.
// Since our engine doesn't do 3D, and we only need it for shaders, we define it
// here.
struct VertexBase {
  alignas(16) Vec3 pos = Vec3(0, 0, 0);
  alignas(16) Color color = Color::from_rgb(1, 1, 1, 1);
  alignas(16) Vec2 tex_coord = Vec2(0, 0);
};
