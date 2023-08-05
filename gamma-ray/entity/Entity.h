#pragma once

#include <ray/Hit.h>
#include <ray/Ray.h>

#include <optional>

namespace gamma {
class Entity {
 public:
  virtual ~Entity() = default;
  [[nodiscard]] virtual std::optional<Hit> hit(const Ray& ray, double minT, double maxT) const = 0;
};

}  // namespace gamma
