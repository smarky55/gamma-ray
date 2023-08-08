#pragma once

#include <ray/AABB.h>
#include <ray/Hit.h>

#include <optional>


namespace gamma {
class Entity {
 public:
  virtual ~Entity() = default;
  [[nodiscard]] virtual std::optional<Hit> hit(const Ray& ray, const Interval& tInterval) const = 0;

  [[nodiscard]] virtual AABB boundingBox() const = 0;
};

}  // namespace gamma
