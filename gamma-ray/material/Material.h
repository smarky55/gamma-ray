#pragma once

#include <optional>

#include <ray/Ray.h>

namespace gamma {
class Hit;

struct Scatter {
  Ray ray;
  Colour attenuation;
};

class Material {
 public:
  virtual ~Material() = default;
  [[nodiscard]] virtual std::optional<Scatter> scatter(const Ray& inRay, const Hit& hit) const = 0;
};

}  // namespace gamma
