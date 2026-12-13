#pragma once

#include "core.h"

namespace game {

template<typename T>
class Map {
public:
  Map(u32 width, u32 height, u32 breadth);
  ~Map();

public:
  i32 get_index(glm::vec3 pos);
  T get_tile(glm::vec3 pos);
  void set_tile(T tile, glm::vec3 pos);

public:
  inline u32 width() const { return m_width; }
  inline u32 height() const { return m_height; }
  inline u32 breadth() const { return m_breadth; }

private:
  b8 valid_pos(glm::vec3 pos);

private:
  std::vector<T> m_tiles;
  u32 m_width, m_height, m_breadth;
};

}

#include "map.tpp"
