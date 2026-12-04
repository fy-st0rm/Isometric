#pragma once

#include "common.h"

namespace core {


// The entity is defined as 32 bit unsigned integer
using Entity = u32;

// To identify an invalid entity we use the max number for unisigned integer
static u32 INVALID_ENT_ID = std::numeric_limits<u32>::max();

enum class EntityStatus {
  FREE,
  TAKEN,
};


// Interface for the component pool
// Basically exists only for polymorphism to store component pools together
class IPool {
public:
  virtual ~IPool() = default;
  virtual void remove(Entity e) = 0;
  virtual bool has(Entity e)    = 0;
};

// A generic pool system that holds the components for a given entity
// This pool is going to **own** the components and in the **stack**
// Handles all the functionality required to do to the components
template<typename T>
class ComponentPool : public IPool {
public:
  ComponentPool(i32 max_entities)
   : m_links(max_entities, INVALID_ENT_ID) {
  }

  ~ComponentPool() {
  }

public:
  i32 size() const {
    return m_entities.size();
  }

  Entity entity_at(i32 index) const {
    panic(index < m_entities.size(), "Out of bound index");
    return m_entities[index];
  }

  T& component_at(i32 index) {
    panic(index < m_components.size(), "Out of bound index");
    return m_components[index];
  }

  auto begin() { return m_components.begin(); }
  auto end()   { return m_components.end();   }

  auto begin() const { return m_components.begin(); }
  auto end()   const { return m_components.end();   }

public:
  void add(Entity e, T comp) {
    panic(m_links[e] == INVALID_ENT_ID, "Entity already has this component");

    m_entities.push_back(e);
    m_components.push_back(comp);
    m_links[e] = m_components.size() - 1;
  }

  void remove(Entity e) {
    panic(m_links[e] != INVALID_ENT_ID, "Entity doesnt have this component");

    u32 idx = m_links[e];
    u32 last_idx = m_entities.size() - 1;

    // Bring the last element to the desired index
    m_components[idx] = m_components[last_idx];
    m_entities[idx] = m_entities[last_idx];
    m_links[m_entities[idx]] = idx;

    // Remove the last element
    m_components.pop_back();
    m_entities.pop_back();
    m_links[e] = INVALID_ENT_ID;
  }

  T& get(Entity e) {
    panic(has(e), "Entity %d doesnt have this component", e);

    return m_components[m_links[e]];
  }

  b8 has(Entity e) {
    return m_links[e] != INVALID_ENT_ID;
  }

private:

  /*
   *
   * links      [ _, 0, 1    ]      <- links[entity_id] => index to components
   * entities   [ 1,  2,     ]
   * components [ A1, A2     ]
   *
   * NOTE(slok): the index of components and related entity is going to be same
   */

  std::vector<T> m_components;        // Stores the component data
  std::vector<Entity> m_entities;     // Stores the entity of that component
  std::vector<u32> m_links;           // Stores the index to component from entity
};


// Entity Component System
//  Manages the world of entities and
//  also is responsible for the management of the component pools
class ECS {
public:
  ECS(i32 max_entities);
  ~ECS();


  // Entity related functions
public:
  Entity create();
  void destroy(Entity ent);
  b8 exists(Entity ent);


  // Component related functions
public:
  template<typename T>
  ComponentPool<T>& get_pool() {
    size_t type_id = get_type_id<T>();

    if (type_id >= m_pools.size()) {
      m_pools.resize(type_id + 5);
    }

    if (!m_pools[type_id]) {
      m_pools[type_id] = std::make_unique<ComponentPool<T>>(m_max_entities);
    }

    return *static_cast<ComponentPool<T>*>(m_pools[type_id].get());
  }

  template<typename T>
  void add_component(Entity ent, T comp) {
    get_pool<T>().add(ent, comp);
  }

  template<typename T>
  void remove_component(Entity ent) {
    get_pool<T>().remove(ent);
  }

  template<typename T>
  T& get_component(Entity ent) {
    return get_pool<T>().get(ent);
  }

  template<typename T>
  b8 has_component(Entity ent) {
    return get_pool<T>().has(ent);
  }

  // A query function that can be used to query the entities with its components
  // Example usage:
  //   ecs.query<Transform, Collision>([](Entity e, Transform& t, Collision& c) {
  //     ... do something
  //   });
  template<typename... Components, typename Func>
  void query(Func&& func) {
    using First = std::tuple_element_t<0, std::tuple<Components...>>;
    auto& first_pool = get_pool<First>();

    for (i32 i = 0; i < first_pool.size(); i++) {
      Entity e = first_pool.entity_at(i);

      if ((get_pool<Components>().has(e) && ...)) {
        func(e, get_pool<Components>().get(e)...);
      }
    }
  }

private:
  inline size_t get_unique_type_id() {
    static size_t last_id = 0;
    return last_id++;
  }

  template<typename T>
  size_t get_type_id() {
    static size_t type_id = get_unique_type_id();
    return type_id;
  }

private:
  i32 m_max_entities;

  Entity m_ent = 0;                         // Used to generate new entity ids
  std::vector<Entity> m_free_entities;      // Keeps track of free entity ids
  std::vector<EntityStatus> m_entities;     // Keeps all the created entity with its state (FREE/TAKEN)

  std::vector<std::unique_ptr<IPool>> m_pools;
};

} // namespace core
