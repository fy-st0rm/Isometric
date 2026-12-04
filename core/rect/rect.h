#pragma once

#include "common.h"

namespace core {

class Rect {
public:
  f32 x, y, w, h;

public:
  Rect() {}
  Rect(const glm::vec4& r, b8 collidable = true)
    : x(r.x), y(r.y), w(r.z), h(r.w), m_collidable(collidable)
    {}
  ~Rect() {};

  b8 intersect(const Rect& r) const;            // Does comparision with <
  b8 intersect_inclusive(const Rect& r) const;  // Does comparision with <=
  b8 intersect_point(const glm::vec2& p) const;
  void resolve_x(const Rect& rect, const glm::vec2& movement);
  void resolve_y(const Rect& rect, const glm::vec2& movement);

  b8 intersect_at_left()  const { return m_left;  }
  b8 intersect_at_right() const { return m_right; }
  b8 intersect_at_up()    const { return m_up;    }
  b8 intersect_at_down()  const { return m_down;  }

  void set_collidable(b8 c) { m_collidable = c; }
  b8 is_collidable() const { return m_collidable; }

private:
  b8 m_left, m_right, m_up, m_down;
  b8 m_collidable = true;
};

} // namespace core
