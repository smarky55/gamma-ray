#pragma once

#include <entity/Entity.h>

#include <memory>
#include <vector>

namespace gamma {
class EntityCollection : public Entity {
 public:
  EntityCollection() = default;
  EntityCollection(std::initializer_list<std::shared_ptr<Entity>> iList);

  void clear();

  void push_back(const std::shared_ptr<Entity>& entity);

  [[nodiscard]] size_t size() const;

  [[nodiscard]] std::optional<Hit> hit(const Ray& ray, double minT, double maxT) const override;

private:
  std::vector<std::shared_ptr<Entity>> m_entities;
};

}  // namespace gamma
