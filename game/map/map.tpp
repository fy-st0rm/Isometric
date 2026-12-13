#include "map.h"

namespace game {

template<typename T>
Map<T>::Map(u32 width, u32 height, u32 breadth)
  : m_width(width), m_height(height), m_breadth(breadth) {
  m_tiles.resize(width * height * breadth);
}

template<typename T>
Map<T>::~Map() {
}

template<typename T>
i32 Map<T>::get_index(glm::vec3 pos) {
  return pos.y * (m_breadth * m_width) + pos.z * m_width + pos.x;
}

template<typename T>
b8 Map<T>::valid_pos(glm::vec3 pos) {
  return (
    (0 <= pos.x && pos.x < m_width) &&
    (0 <= pos.y && pos.y < m_height) &&
    (0 <= pos.z && pos.z < m_breadth)
  );
}

template<typename T>
T Map<T>::get_tile(glm::vec3 pos) {
  panic(valid_pos(pos), "Invalid position provided");
  return m_tiles[get_index(pos)];
}

template<typename T>
void Map<T>::set_tile(T tile, glm::vec3 pos) {
  panic(valid_pos(pos), "Invalid position provided");
  m_tiles[get_index(pos)] = tile;
}

}
