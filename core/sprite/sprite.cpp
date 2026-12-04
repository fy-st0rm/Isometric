#include "sprite.h"

namespace core {

Sprite::Sprite(const std::string& path, i32 rows, i32 cols)
  : m_rows(rows), m_cols(cols) {
  m_texture = std::make_shared<Texture>(path, m_sprite_filter);
}

Sprite::~Sprite() {
}

Frames Sprite::extract_frames(i32 at_row, i32 column_start, i32 column_end) {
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

Frame Sprite::extract_frame(i32 row, i32 col) {
  return {
    (f32) col / m_cols,
    (f32) row / m_rows,
    1.0f / m_cols,
    1.0f / m_rows
  };
}

void Sprite::bind() {
  m_texture->bind();
}

} // namespace core
