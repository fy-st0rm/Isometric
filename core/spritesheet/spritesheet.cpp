#include "spritesheet.h"

namespace core {

SpriteSheet::SpriteSheet(const std::string& path, i32 rows, i32 cols)
  : m_rows(rows), m_cols(cols) {
  m_texture = std::make_unique<Texture>(path, m_sprite_filter);
}

SpriteSheet::~SpriteSheet() {
}

Frames SpriteSheet::extract_frames(i32 at_row, i32 column_start, i32 column_end) {
  Frames frames;

  for (i32 i = column_start; i <= column_end; i++) {
    f32 x = (f32) i      / m_cols;
    f32 y = (f32) at_row / m_rows;
    f32 z = 1.0f         / m_cols;
    f32 w = 1.0f         / m_rows;
    frames.push_back({x, y, z, w});
  }

  return frames;
}

Frame SpriteSheet::extract_frame(i32 row, i32 col) {
  return {
    (f32) col / m_cols,
    (f32) row / m_rows,
    1.0f / m_cols,
    1.0f / m_rows
  };
}

void SpriteSheet::bind() {
  m_texture->bind();
}

void SpriteSheet::unbind() {
  m_texture->unbind();
}

} // namespace core
