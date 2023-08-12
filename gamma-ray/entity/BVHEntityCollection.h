#pragma once

#include <algorithm>
#include <vector>
#include <entity/Entity.h>

#include "Util.h"

namespace gamma {

class BVHEntityCollection : public Entity {
 public:
  BVHEntityCollection() = default;
  BVHEntityCollection(std::initializer_list<std::shared_ptr<Entity>> iList);
  template <std::random_access_iterator IterT>
  BVHEntityCollection(IterT begin, IterT end);

  [[nodiscard]] std::optional<Hit> hit(const Ray& ray, const Interval& tInterval) const override;
  [[nodiscard]] AABB boundingBox() const override;

 private:
  static bool compareX(const std::shared_ptr<Entity>& left, const std::shared_ptr<Entity>& right);
  static bool compareY(const std::shared_ptr<Entity>& left, const std::shared_ptr<Entity>& right);
  static bool compareZ(const std::shared_ptr<Entity>& left, const std::shared_ptr<Entity>& right);

  std::shared_ptr<Entity> m_left;
  std::shared_ptr<Entity> m_right;
  AABB m_boundingBox;
};
}  // namespace gamma
