#include "ecs.h"

namespace core {

ECS::ECS(i32 max_entities)
  : m_max_entities(max_entities), m_entities(max_entities, EntityStatus::TAKEN) {
}

ECS::~ECS() {
}

Entity ECS::create() {
  if (!m_free_entities.empty()) {
    Entity e = m_free_entities.back();
    m_free_entities.pop_back();
    m_entities[e] = EntityStatus::TAKEN;
    return e;
  }

  Entity e = m_ent++;

  if (e >= m_entities.size()) {
    m_entities.push_back(EntityStatus::TAKEN);
  } else {
    m_entities[e] = EntityStatus::TAKEN;
  }

  return e;
}

void ECS::destroy(Entity ent) {
  panic(exists(ent), "Cannot delete an invalid entity: %d", ent);

  // Remove all the components
  for (auto& pool : m_pools) {
    if (pool && pool->has(ent)) {
      pool->remove(ent);
    }
  }

  m_entities[ent] = EntityStatus::FREE;
  m_free_entities.push_back(ent);
}

b8 ECS::exists(Entity ent) {
  return ent < m_entities.size() && m_entities[ent] == EntityStatus::TAKEN;
}

} // namespace core
