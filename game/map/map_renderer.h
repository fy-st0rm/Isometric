#pragma once
#include "core.h"
#include "map.h"

namespace game {

class MapRenderer {
public:
  MapRenderer();
  ~MapRenderer();

public:
  void render(core::Renderer& renderer);

private:
  std::unique_ptr<core::SpriteSheet> m_ss;
  std::unique_ptr<Map<i32>> m_map;
};

}
