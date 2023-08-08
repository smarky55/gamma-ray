#include "EntityCollection.h"

using namespace gamma;

EntityCollection::EntityCollection(std::initializer_list<std::shared_ptr<Entity>> iList)
    : m_entities(iList) {
  for (const auto& entity : iList) {
    m_boundingBox = AABB(m_boundingBox, entity->boundingBox());
  }
}

void EntityCollection::clear() {
  m_entities.clear();
}

void EntityCollection::push_back(const std::shared_ptr<Entity>& entity) {
  m_entities.push_back(entity);
  m_boundingBox = AABB(m_boundingBox, entity->boundingBox());
}

size_t EntityCollection::size() const {
  return m_entities.size();
}

std::optional<Hit> EntityCollection::hit(const Ray& ray, const Interval& tInterval) const {
  std::optional<Hit> result;
  for (const auto& entity : m_entities) {
    if (const auto hitResult =
            entity->hit(ray, result ? Interval{tInterval.min, result->t} : tInterval)) {
      result = hitResult;
    }
  }
  return result;
}

AABB EntityCollection::boundingBox() const {
  return m_boundingBox;
}
