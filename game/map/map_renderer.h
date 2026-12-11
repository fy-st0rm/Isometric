#pragma once
#include "core.h"

namespace game {

class MapRenderer {
public:
  MapRenderer();
  ~MapRenderer();

public:
  void render(core::Renderer& renderer);

private:
  std::unique_ptr<core::SpriteSheet> m_ss;
};

}
