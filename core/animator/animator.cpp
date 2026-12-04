#include "animator.h"

namespace core {

Animator::Animator() {
  m_start_time = SDL_GetTicks();
}

Animator::~Animator() {
}

void Animator::add_animation(
  i32 id,
  f32 duration,
  b8 loop,
  const Frames& frames
) {
  m_animations.insert({id, {
    .id = id,
    .duration = duration,
    .curr_frame = 0,
    .loop = loop,
    .frames = frames,
  }});
}

Frame Animator::get_frame() {
  Animation* anim = &m_animations[m_curr_anim];

  f64 dt = SDL_GetTicks() - m_start_time;

  // Do Loop
  if (dt >= anim->duration && anim->loop) {
    m_start_time = SDL_GetTicks();
    dt = SDL_GetTicks() - m_start_time;
  }

  f64 frame_per_time = anim->frames.size() / anim->duration;
  anim->curr_frame = floor(frame_per_time * dt);

  // Handling the overflow
  if (anim->curr_frame >= anim->frames.size()) {
    anim->curr_frame = anim->frames.size() - 1;
  }

  return anim->frames[anim->curr_frame];
}

void Animator::switch_animation(i32 id) {
  panic(
    m_animations.find(id) != m_animations.end(),
    "Invalid animation id: %d", id
  );

  if (m_curr_anim == id) return;

  m_curr_anim = id;
  m_start_time = SDL_GetTicks();
  m_animations[m_curr_anim].curr_frame = 0;
}

} // namespace core
