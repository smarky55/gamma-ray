#include "EntityCollection.h"

using namespace gamma;

EntityCollection::EntityCollection(std::initializer_list<std::shared_ptr<Entity>> iList)
    : m_entities(iList) {
}

void EntityCollection::clear() {
  m_entities.clear();
}

void EntityCollection::push_back(const std::shared_ptr<Entity>& entity) {
  m_entities.push_back(entity);
}

size_t EntityCollection::size() const {
  return m_entities.size();
}

std::optional<Hit> EntityCollection::hit(const Ray& ray, double minT, double maxT) const {
  std::optional<Hit> result;
  for (const auto& entity : m_entities) {
    if (const auto hitResult = entity->hit(ray, minT, result ? result->t : maxT)) {
      result = hitResult;
    }
  }
  return result;
}
