#pragma once

#include "common.h"
#include "texture/texture.h"

namespace core {

using Frame  = glm::vec4;
using Frames = std::vector<Frame>;

class Sprite {
public:
  Sprite(const std::string& path, i32 rows, i32 cols);
  ~Sprite();

public:
  Texture* get_texture() { return m_texture.get(); }
  i32 row() const { return m_rows; }
  i32 col() const { return m_cols; }

public:
  // Extracts a vector of texture coordinates
  // at_row: At which row do you want to extract the frames from
  // column_start: Starting column number to do extraction
  // column_end: Ending column number to do extraction
  // NOTE(slok): column number starts from 0
  Frames extract_frames(i32 at_row, i32 column_start, i32 column_end);
  Frame  extract_frame(i32 row, i32 col);

  void bind();

private:
  std::shared_ptr<Texture> m_texture;
  i32 m_cols, m_rows;

  TextureFilter m_sprite_filter = {
    .min_filter = GL_NEAREST,
    .mag_filter = GL_NEAREST,
    .wrap_s = GL_CLAMP_TO_EDGE,
    .wrap_t = GL_CLAMP_TO_EDGE,
    .flip = true
  };
};

} // namespace core
