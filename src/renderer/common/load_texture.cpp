#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"

void Renderer::draw_texture(Texture *texture, Rectangle source, Rectangle dest,
                            Color tint) {
  TextureOptions *opts = new TextureOptions();
  opts->texture = texture;
  opts->source = source;
  opts->dest = dest;
  opts->tint = tint;
  opts->mTemporary = true;

  draw_texture_opt(opts);
}