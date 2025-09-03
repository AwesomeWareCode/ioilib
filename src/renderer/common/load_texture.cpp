#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"

void Renderer::draw_texture(Texture *texture, Rectangle source, Rectangle dest,
                            Color tint) {
  TextureOptions *opts = new TextureOptions(texture, source, dest, tint);
  draw_texture_opt(opts);
}