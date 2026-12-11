#pragma once

#include "common.h"
#include "spritesheet/frame.h"

namespace core {

struct Animation {
  i32 id;
  f32 duration;     // NOTE(slok): Duration is in ms
  i32 curr_frame;
  b8 loop;
  Frames frames;
};

class Animator {
public:
  Animator();
  ~Animator();

public:
  void add_animation(
    i32 id,
    f32 duration,
    b8 loop,
    const Frames& frames
  );
  Frame get_frame();
  void switch_animation(i32 id);

private:
  i32 m_curr_anim;
  f64 m_start_time;
  std::unordered_map<i32, Animation> m_animations;
};

} // namespace core
